#!/usr/bin/env python3
"""Level-2 RAM-loader payload for the E2 boot loader: a tiny interactive flash reader at RAM 0xE014.

How it gets there (boot services, all need the level-2 grant FD0A.8 from 27 FD / 27 FE):
  3D 00 00 AM AL N <N bytes>   kwp_write_ram 0x1258: write <= 48 bytes into RAM 0xE000-0xE1FF -> 7D
  31 FA 00                     kwp_checksum_routine 0x0E06: 'MT' at 0xE012, crc16_a001(init = word 0xE012,
                               [far ptr 0xE004/0xE006 .. word 0xE008]) == word 0xE000 -> 71 FA 01, then
                               post-response job 2 (0x13E8: jmps 0xE014) runs the payload
RAM image:  E000 CRC | E002 0 | E004 start offset, E006 start segment | E008 end offset | E00A..E011 0 |
            E012 'M' 'T' | E014 code

The payload (C166, hand-assembled from encodings taken from the E2 boot code itself):
  - turns off the ASC0 interrupt enables, sends "OK", then loops on 5-byte commands from the tester:
      'R' seg hi lo n   -> A5 seg hi lo n, n data bytes (n = 0 means 256) read with EXTS from seg:hi lo,
                           then the 16-bit sum of the data bytes, low byte first
      'X' x x x x       -> software reset (SRST); the ECU restarts normally
  - like the boot's own K-line driver, the receiver is off (S0CON.REN = 0) while it transmits, and each byte
    waits for end-of-transmission (S0TIC.IR), so the ECU never hears its own echo
  - the watchdog is serviced in every wait loop
It only reads (no flash write routine is called), so a fault ends in a watchdog reset, not a write.

  python3 -I l2_payload.py             # print the RAM image, the 3D frames and the 31 FA request
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
BASE = 0xE000
CODE = 0xE014
LIMIT = 0xE200

# SFRs (C167CR) and their bit offsets (bitoff = 0x80 + (sfr - 0xFF00) / 2)
S0TBUF, S0RBUF = 0xFEB0, 0xFEB2
BO_S0TIC, BO_S0RIC, BO_S0CON = 0xB6, 0xB7, 0xD8      # 0xFF6C, 0xFF6E, 0xFFB0
CC = {"UC": 0x0, "EQ": 0x2, "NE": 0x3}
BYTE_REG = {"RL%d" % i: 2 * i for i in range(8)} | {"RH%d" % i: 2 * i + 1 for i in range(8)}


def crc16_a001(data, crc):
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


class Asm:
    """Two-pass: every instruction has a fixed size, so labels resolve after one sizing pass."""
    def __init__(self, org):
        self.org, self.items, self.labels = org, [], {}

    def label(self, name):
        self.items.append(("label", name))

    def emit(self, size, fn, text):
        self.items.append(("ins", size, fn, text))

    def assemble(self):
        pc = self.org
        for it in self.items:
            if it[0] == "label":
                self.labels[it[1]] = pc
            else:
                pc += it[1]
        out, pc, listing = bytearray(), self.org, []
        for it in self.items:
            if it[0] == "label":
                listing.append("%s:" % it[1])
                continue
            _, size, fn, text = it
            b = bytes(fn(pc))
            assert len(b) == size, text
            listing.append("  %04X: %-12s %s" % (pc, b.hex(" "), text))
            out += b
            pc += size
        return bytes(out), listing

    def rel(self, pc, size, target):
        d = (self.labels[target] - (pc + size)) // 2
        assert -128 <= d <= 127 and (self.labels[target] - (pc + size)) % 2 == 0, target
        return d & 0xFF

    # --- instructions (encoding source in the E2 boot code noted per form) ---
    def bclr(self, bo, q): self.emit(2, lambda pc: [q << 4 | 0x0E, bo], "bclr %02X.%d" % (bo, q))      # 7e b6 @212e
    def bset(self, bo, q): self.emit(2, lambda pc: [q << 4 | 0x0F, bo], "bset %02X.%d" % (bo, q))      # 4f d8 @1dea
    def jnb(self, bo, q, t): self.emit(4, lambda pc: [0x9A, bo, self.rel(pc, 4, t), q << 4], "jnb %02X.%d,%s" % (bo, q, t))  # 12423c
    def jmpr(self, cc, t): self.emit(2, lambda pc: [CC[cc] << 4 | 0x0D, self.rel(pc, 2, t)], "jmpr cc_%s,%s" % (cc, t))  # 3d 0d @41c
    def callr(self, t): self.emit(2, lambda pc: [0xBB, self.rel(pc, 2, t)], "callr %s" % t)            # bb b3 @7ca
    def ret(self): self.emit(2, lambda pc: [0xCB, 0x00], "ret")
    def srvwdt(self): self.emit(4, lambda pc: [0xA7, 0x58, 0xA7, 0xA7], "srvwdt")                     # @1b48
    def srst(self): self.emit(4, lambda pc: [0xB7, 0x48, 0xB7, 0xB7], "srst")                         # @19ee
    def mov_rr(self, n, m): self.emit(2, lambda pc: [0xF0, n << 4 | m], "mov r%d,r%d" % (n, m))       # f0 4c @47c
    def mov_ri(self, n, v): self.emit(4, lambda pc: [0xE6, 0xF0 | n, v & 0xFF, v >> 8], "mov r%d,#%04X" % (n, v))  # e6 f4 @4ae
    def mov_mr(self, mem, n): self.emit(4, lambda pc: [0xF6, 0xF0 | n, mem & 0xFF, mem >> 8], "mov %04X,r%d" % (mem, n))  # f6 f4 b0 fe @21be
    def movb_rm(self, rb, mem): self.emit(4, lambda pc: [0xF3, 0xF0 | BYTE_REG[rb], mem & 0xFF, mem >> 8], "movb %s,%04X" % (rb, mem))  # f3 f8 b2 fe @3452
    def movb_r_ind(self, rb, m): self.emit(2, lambda pc: [0xA9, BYTE_REG[rb] << 4 | m], "movb %s,[r%d]" % (rb, m))  # a9 64 @4e2
    def movb_rr(self, d, s): self.emit(2, lambda pc: [0xF1, BYTE_REG[d] << 4 | BYTE_REG[s]], "movb %s,%s" % (d, s))  # f1 a9 @18c4
    def movbz(self, n, rb): self.emit(2, lambda pc: [0xC0, BYTE_REG[rb] << 4 | n], "movbz r%d,%s" % (n, rb))  # c0 c4 @6d8
    def add_rr(self, n, m): self.emit(2, lambda pc: [0x00, n << 4 | m], "add r%d,r%d" % (n, m))      # 00 54 @6dc
    def add_i3(self, n, v): self.emit(2, lambda pc: [0x08, n << 4 | v], "add r%d,#%d" % (n, v))      # 08 41 @536
    def addc_i3(self, n, v): self.emit(2, lambda pc: [0x18, n << 4 | v], "addc r%d,#%d" % (n, v))    # 18 50 @4ec
    def sub_i3(self, n, v): self.emit(2, lambda pc: [0x28, n << 4 | v], "sub r%d,#%d" % (n, v))      # 28 41 @12c2
    def cmp_i3(self, n, v): self.emit(2, lambda pc: [0x48, n << 4 | v], "cmp r%d,#%d" % (n, v))      # 48 41 @628
    def cmp_ri(self, n, v): self.emit(4, lambda pc: [0x46, 0xF0 | n, v & 0xFF, v >> 8], "cmp r%d,#%04X" % (n, v))  # 46 f9 @602
    def shl_i(self, n, v): self.emit(2, lambda pc: [0x5C, v << 4 | n], "shl r%d,#%d" % (n, v))       # 5c 84 @18c6
    def or_rr(self, n, m): self.emit(2, lambda pc: [0x70, n << 4 | m], "or r%d,r%d" % (n, m))        # 70 45 @8ec
    def exts1(self, m): self.emit(2, lambda pc: [0xDC, m], "exts r%d,#1" % m)                         # dc 05 @4e0


def build():
    a = Asm(CODE)
    a.label("start")
    a.bclr(BO_S0TIC, 6)                 # S0TIC.IE off: no transmit interrupt
    a.bclr(BO_S0RIC, 6)                 # S0RIC.IE off
    a.bclr(BO_S0CON, 4)                 # receiver off while we talk
    a.mov_ri(4, ord("O")); a.callr("tx")
    a.mov_ri(4, ord("K")); a.callr("tx")
    a.label("cmd")
    a.bclr(BO_S0RIC, 7)                 # drop anything stale, then listen
    a.movb_rm("RL4", S0RBUF)
    a.bset(BO_S0CON, 4)
    a.callr("rx"); a.movbz(8, "RL4")    # r8 = command
    a.callr("rx"); a.movbz(9, "RL4")    # r9 = segment
    a.callr("rx"); a.movbz(10, "RL4")   # r10 = address high byte
    a.callr("rx"); a.movbz(11, "RL4")   # r11 = address low byte
    a.callr("rx"); a.movbz(12, "RL4")   # r12 = count (0 = 256)
    a.bclr(BO_S0CON, 4)                 # receiver off: we transmit next
    a.cmp_ri(8, ord("X")); a.jmpr("EQ", "quit")
    a.cmp_ri(8, ord("R")); a.jmpr("NE", "cmd")
    a.mov_rr(6, 10); a.shl_i(6, 8); a.or_rr(6, 11)     # r6 = address
    a.mov_rr(7, 9)                                       # r7 = segment
    a.mov_ri(13, 0)                                      # r13 = sum
    a.mov_ri(4, 0xA5); a.callr("tx")                     # header: A5 seg hi lo n
    a.mov_rr(4, 9); a.callr("tx")
    a.mov_rr(4, 10); a.callr("tx")
    a.mov_rr(4, 11); a.callr("tx")
    a.mov_rr(4, 12); a.callr("tx")
    a.cmp_i3(12, 0); a.jmpr("NE", "data")
    a.mov_ri(12, 0x100)
    a.label("data")
    a.exts1(7); a.movb_r_ind("RL4", 6)                  # RL4 = byte at r7:r6
    a.movbz(4, "RL4"); a.add_rr(13, 4)
    a.callr("tx")
    a.add_i3(6, 1); a.addc_i3(7, 0)
    a.sub_i3(12, 1); a.jmpr("NE", "data")
    a.mov_rr(4, 13); a.callr("tx")                       # sum low byte
    a.mov_rr(4, 13); a.movb_rr("RL4", "RH4"); a.callr("tx")   # sum high byte
    a.jmpr("UC", "cmd")
    a.label("quit")
    a.srst()
    a.label("tx")                                        # send low byte of r4, wait for end of transmission
    a.bclr(BO_S0TIC, 7)
    a.mov_mr(S0TBUF, 4)
    a.label("tx_wait")
    a.srvwdt()
    a.jnb(BO_S0TIC, 7, "tx_wait")
    a.ret()
    a.label("rx")                                        # wait for a byte, return it in RL4
    a.srvwdt()
    a.jnb(BO_S0RIC, 7, "rx")
    a.bclr(BO_S0RIC, 7)
    a.movb_rm("RL4", S0RBUF)
    a.ret()
    return a.assemble()


def ram_image():
    """Full RAM image E000..end: header + code, with the 'MT' CRC the 31 FA handler checks."""
    code, listing = build()
    end = CODE + len(code) - 1
    assert end < LIMIT, "payload too large"
    hdr = bytearray(0x14)
    struct.pack_into("<HHHH", hdr, 4, CODE, 0, end, 0)     # start offset, start segment, end offset
    hdr[0x12:0x14] = b"MT"
    init = int.from_bytes(b"MT", "little")
    struct.pack_into("<H", hdr, 0, crc16_a001(code, init))
    return bytes(hdr) + code, listing


def frames(chunk=48):
    """3D requests that load the RAM image, then the 31 FA run request."""
    img, _ = ram_image()
    out = []
    for off in range(0, len(img), chunk):
        part = img[off:off + chunk]
        addr = BASE + off
        out.append(bytes([0x3D, 0x00, 0x00, addr >> 8, addr & 0xFF, len(part)]) + part)
    out.append(bytes([0x31, 0xFA, 0x00]))
    return out


FIXTURE = os.path.join(HERE, "l2_payload_ghidra.s")


def ghidra_fixture():
    """Disassemble the RAM image with Ghidra (scratch project, base 0xE000) and write FIXTURE."""
    import subprocess, tempfile
    img, _ = ram_image()
    with tempfile.TemporaryDirectory() as tmp:
        binf = os.path.join(tmp, "payload_ram")
        open(binf, "wb").write(img)
        gh = os.environ.get("GHIDRA_HOME", os.path.expanduser("~/tools/ghidra_12.2_PUBLIC"))
        env = dict(os.environ)
        env.setdefault("JAVA_HOME", os.path.expanduser("~/tools/jdk-25.0.5.1+2"))
        env["PATH"] = os.path.join(env["JAVA_HOME"], "bin") + os.pathsep + env["PATH"]
        n = len(build()[1])
        out = subprocess.run([os.path.join(gh, "support", "analyzeHeadless"), tmp, "tmp", "-import", binf,
                              "-loader", "BinaryLoader", "-loader-baseAddr", "0xE000",
                              "-processor", "C166:CS:LE:16:default", "-noanalysis",
                              "-scriptPath", os.path.join(ROOT, "re", "tools", "ghidra"),
                              "-postScript", "Disasm.java", "%x" % CODE, str(n)],
                             env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 00e" in l]
    with open(FIXTURE, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the l2_payload.py RAM image, base 0xE000 - the independent decode the\n"
                "# self-test runs. Regenerate after any payload change: python3 -I l2_payload.py --ghidra-fixture\n")
        f.write("\n".join(l for l in lines if "??" not in l) + "\n")
    print("wrote %s (%d instructions)" % (FIXTURE, len(lines)))


def selftest():
    """Offline end to end in the boot-code emulator: level-2 unlock, 3D download, 31 FA, then the payload
    (as decoded by Ghidra) serving read commands over a simulated K-line."""
    sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
    import emu_boot as eb
    import ems3132_keygen_lvl2 as kg2
    ok = True

    def check(cond, text):
        nonlocal ok
        ok &= bool(cond)
        print("[%s] %s" % ("+" if cond else "-", text))

    img, _ = ram_image()
    fixture = [l for l in open(FIXTURE) if l[:6].isalnum() and l.startswith("00e")]
    fixture_addrs = [int(l[:6], 16) for l in fixture]
    code, listing = build()
    own_addrs = [int(l.split(":")[0], 16) for l in listing if l.startswith("  ")]
    check(fixture_addrs == own_addrs, "Ghidra fixture matches the current payload layout (%d instructions)"
          % len(own_addrs))

    e = eb.ecu(); eb.boot_state(e)
    seed = eb.request_seed(e, 0xFD, 0x2345)[2:6]
    r, flags, marker = eb.send_key(e, 0xFE, kg2.key_from_seed(seed))
    check(r[:2] == b"\x67\xfe" and flags & 0x100 and not marker, "level 2 granted (27 FD seed %s -> 67 FE)" % seed.hex(" "))
    good = True
    for f in frames()[:-1]:
        e.mem[0xFC1D:0xFC1D + len(f)] = f
        e.w8(0xFC5C, len(f))
        e.call(0x1258)
        good &= e.mem[0xFC1D] == 0x7D
    check(good and bytes(e.mem[BASE:BASE + len(img)]) == img, "%d x 3D accepted (7D), RAM E000-%04X = payload image"
          % (len(frames()) - 1, BASE + len(img) - 1))
    e.mem[0xFC1D:0xFC20] = bytes([0x31, 0xFA, 0x00]); e.w8(0xFC5C, 3)
    e.call(0x0E06)
    check(bytes(e.mem[0xFC1D:0xFC20]) == b"\x71\xfa\x01" and e.r16(0xFCB2) == 2,
          "31 FA 00 -> %s, post-response job %d (run E014)" % (bytes(e.mem[0xFC1D:0xFC20]).hex(" "), e.r16(0xFCB2)))

    prog = dict(e.prog)
    for l in fixture:
        m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l.strip())
        prog[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    addrs = sorted(prog)
    e.prog, e.nxt = prog, {a: b for a, b in zip(addrs, addrs[1:])}
    reqs = [(0x00, 0x3DA2, 2), (0x10, 0x3DA2, 2), (0x10, 0x8000, 0), (0x10, 0x0010, 4), (0x13, 0xFFF0, 16)]
    for seg, a, n in reqs:
        e.rx_queue += [ord("R"), seg, a >> 8, a & 0xFF, n]
    e.rx_queue += [ord("X"), 0, 0, 0, 0]
    try:
        e.call(0x0624)
        check(False, "payload did not end with SRST")
    except eb.SoftwareReset:
        pass
    out = bytes(e.tx_out)
    check(out[:2] == b"OK", "payload start: %r" % out[:2])
    pos, good = 2, True
    for seg, a, n in reqs:
        cnt = n or 256
        hdr, data, s = out[pos:pos + 5], out[pos + 5:pos + 5 + cnt], out[pos + 5 + cnt:pos + 7 + cnt]
        phys = seg << 16 | a
        want = bytes(e.mem[phys:phys + cnt])
        ok1 = hdr == bytes([0xA5, seg, a >> 8, a & 0xFF, n]) and data == want and \
            int.from_bytes(s, "little") == sum(data) & 0xFFFF
        good &= ok1
        print("    R %02X:%04X n=%3d -> %s%s" % (seg, a, cnt, data[:8].hex(" "), " ..." if cnt > 8 else ""))
        pos += 7 + cnt
    check(good and pos == len(out), "all %d reads framed, data = memory, sums OK; X -> SRST" % len(reqs))
    return ok


if __name__ == "__main__":
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--selftest", action="store_true", help="offline end-to-end test in the boot-code emulator")
    ap.add_argument("--ghidra-fixture", action="store_true", help="regenerate l2_payload_ghidra.s with Ghidra")
    a = ap.parse_args()
    if a.ghidra_fixture:
        ghidra_fixture()
    elif a.selftest:
        sys.exit(0 if selftest() else 1)
    else:
        img, listing = ram_image()
        print("\n".join(listing))
        print("RAM image %d bytes (E000-%04X), CRC word %s" % (len(img), BASE + len(img) - 1, img[:2].hex(" ")))
        for f in frames():
            print(f.hex(" "))
