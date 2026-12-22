#!/usr/bin/env python3
"""Tachometer drive test: does port pin P8.7 drive the rev counter (ECU pin 70 -> cluster black pin 21)?

A level-2 RAM routine, no flash write. Same session as l2_dump.py: 27 FD / 27 FE (level 2, one seed request per
power-on), 3D 00 writes the routine into RAM 0xE000-0xE1FF, 31 FA 00 checks its 'MT' CRC and runs it at 0xE014
(re/e2/FIRMWARE.md §13.2). The routine:

  FCB0 = 1 (running); P8.7 = 0, DP8.7 = 1 (output; the other P8 pins are not touched)
  for rpm in STEPS: toggle P8.7 every 3750000/rpm T1 ticks for HOLD_S seconds (2 pulses per crank revolution,
                    the pattern crank_segment_180 makes: re/e2/subsys/crank_isr.md §8)
  P8.7 = 0, FCB0 = 2, ret -> boot loop (31 81 01 then answers 71 81 02)

Timing comes from T1, which the boot runs free at fCPU/64 = 4 us with reload 0 (boot_t1_init 0x3384:
T1REL = 0, T01CON.hi = 0x43). The watchdog is serviced in the wait loop. While it runs (STEPS x HOLD_S seconds)
the boot does not answer. Afterwards the ECU stays in the boot loader: ignition off ~30 s.

  python3 -I projects/features/tach_test.py --listing          # listing, RAM image, 3D frames
  python3 -I projects/features/tach_test.py --ghidra-fixture   # regenerate tach_test_ghidra.s
  python3 -I projects/features/tach_test.py --test             # boot-code emulator: whole session, toggle timing
  python3 -I projects/features/tach_test.py --port kkl:/dev/ttyUSB0   # on the car: ignition on, engine off
"""
import os
import re
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DF = os.path.join(ROOT, "projects", "dumper_flasher")
sys.path.insert(0, DF)
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
import l2_cal_erase as ce            # noqa: E402
import l2_payload as pl              # noqa: E402

BASE, ENTRY, LIMIT = 0xE000, 0xE014, 0xE200
STEPS = (1000, 2000, 3000, 4000, 5000, 1000)
HOLD_S = 2.0
T1 = 0xFE52
P8_BO, DP8_BO = 0xEA, 0xEB           # bit offsets of P8 0xFFD4 and DP8 0xFFD6 (SFR range 0x80 + (a - 0xFF00) / 2; 7e ea @0x113AD0)
TICK_US = 4
FIXTURE = os.path.join(HERE, "tach_test_ghidra.s")
CC = dict(pl.CC, C=0x8)              # cc_C = cc_ULT


def half_ticks(rpm):
    """T1 ticks per half period: f = rpm / 30 Hz (2 pulses per revolution)."""
    return round(1e6 / TICK_US / (2 * rpm / 30))


def halves(rpm):
    return round(HOLD_S * 2 * rpm / 30)


class Asm(ce.Asm):
    def mov_rm(self, n, mem): self.emit(4, lambda pc: [0xF2, 0xF0 | n, mem & 0xFF, mem >> 8], "mov r%d,%04X" % (n, mem))  # f2 f4 52 fe @3296
    def sub_rr(self, n, m): self.emit(2, lambda pc: [0x20, n << 4 | m], "sub r%d,r%d" % (n, m))
    def cmp_rr(self, n, m): self.emit(2, lambda pc: [0x40, n << 4 | m], "cmp r%d,r%d" % (n, m))
    def jmpr(self, cc, t): self.emit(2, lambda pc: [CC[cc] << 4 | 0x0D, self.rel(pc, 2, t)], "jmpr cc_%s,%s" % (cc, t))
    def jb(self, bo, q, t): self.emit(4, lambda pc: [0x8A, bo, self.rel(pc, 4, t), q << 4], "jb %02X.%d,%s" % (bo, q, t))


def build():
    a = Asm(ENTRY)
    a.movb_ri(ce.RL4, 1); a.movb_mr(0xFCB0, ce.RL4)          # status: running
    a.bclr(P8_BO, 7); a.bset(DP8_BO, 7)                       # P8.7 low, then output
    for i, rpm in enumerate(STEPS):
        a.mov_ri(6, half_ticks(rpm)); a.mov_ri(7, halves(rpm)); a.callr("run")
    a.bclr(P8_BO, 7)
    a.movb_ri(ce.RL4, 2); a.movb_mr(0xFCB0, ce.RL4)          # status: done
    a.ret()
    # run: r6 = half period (T1 ticks), r7 = number of half periods
    a.label("run")
    a.mov_rm(4, T1)                                           # r4 = start of this half period
    a.label("half")
    a.label("wait")
    a.srvwdt()
    a.mov_rm(3, T1); a.sub_rr(3, 4); a.cmp_rr(3, 6)
    a.jmpr("C", "wait")                                       # elapsed < half (unsigned, wraps with T1)
    a.add_rr(4, 6)                                            # next deadline from the last one: no drift
    a.jb(P8_BO, 7, "low")
    a.bset(P8_BO, 7); a.jmpr("UC", "next")
    a.label("low")
    a.bclr(P8_BO, 7)
    a.label("next")
    a.sub_i3(7, 1); a.jmpr("NE", "half")
    a.ret()
    return a.assemble()


def ram_image():
    code, listing = build()
    end = ENTRY + len(code) - 1
    assert end < LIMIT, "routine too large (ends 0x%04X)" % end
    hdr = bytearray(0x14)
    struct.pack_into("<HHHH", hdr, 4, ENTRY, 0, end, 0)
    hdr[0x12:0x14] = b"MT"
    struct.pack_into("<H", hdr, 0, pl.crc16_a001(code, int.from_bytes(b"MT", "little")))
    return bytes(hdr) + code, listing


def frames(chunk=48):
    img, _ = ram_image()
    out = []
    for off in range(0, len(img), chunk):
        part, addr = img[off:off + chunk], BASE + off
        out.append(bytes([0x3D, 0x00, 0x00, addr >> 8, addr & 0xFF, len(part)]) + part)
    return out + [bytes([0x31, 0xFA, 0x00])]


def code_addrs():
    return [int(l.split(":")[0], 16) for l in build()[1] if l.startswith("  ")]


def ghidra_fixture():
    import subprocess, tempfile
    img, _ = ram_image()
    with tempfile.TemporaryDirectory() as tmp:
        binf = os.path.join(tmp, "tach_ram")
        open(binf, "wb").write(img)
        gh = os.environ.get("GHIDRA_HOME", os.path.expanduser("~/tools/ghidra_12.2_PUBLIC"))
        env = dict(os.environ)
        env.setdefault("JAVA_HOME", os.path.expanduser("~/tools/jdk-25.0.5.1+2"))
        env["PATH"] = os.path.join(env["JAVA_HOME"], "bin") + os.pathsep + env["PATH"]
        out = subprocess.run([os.path.join(gh, "support", "analyzeHeadless"), tmp, "tmp", "-import", binf,
                              "-loader", "BinaryLoader", "-loader-baseAddr", "0xE000",
                              "-processor", "C166:CS:LE:16:default", "-noanalysis",
                              "-scriptPath", os.path.join(ROOT, "re", "tools", "ghidra"),
                              "-postScript", "Disasm.java", "%x" % ENTRY, str(len(code_addrs()))],
                             env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 00e" in l]
    with open(FIXTURE, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the tach_test.py RAM image, base 0xE000 - the independent decode\n"
                "# tach_test.py --test runs. Regenerate after any change: python3 -I tach_test.py --ghidra-fixture\n")
        f.write("\n".join(lines) + "\n")
    print("wrote %s (%d instructions)" % (FIXTURE, len(lines)))


def load_fixture():
    prog = {}
    for l in open(FIXTURE):
        m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l.strip())
        if m:
            prog[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    return prog


# ---------------------------------------------------------------- emulator test

def selftest():
    """The whole session in the boot-code emulator, as flash_write.py --emulate runs its own: unlock (l2_dump.unlock,
    the boot's real seed/key code), 3D frames through the boot dispatcher, 31 FA 00 -> the boot's post-response job
    runs the routine from Ghidra's decode while the test advances T1; then 31 81 01."""
    import flash_write as fw
    import l2_dump as ld
    import ems3132_keygen as kg
    ok = True

    def check(c, t):
        nonlocal ok
        ok &= bool(c)
        print("[%s] %s" % ("+" if c else "-", t))

    prog = load_fixture()
    check(sorted(prog) == code_addrs(), "Ghidra decodes %d instructions at the addresses the assembler placed them"
          % len(prog))
    chip = bytearray(open(fw.REFERENCE, "rb").read())
    chip[0x3D74:0x3DA4] = kg.CAR_PROGREC0
    sim = fw.FlashSim(chip, fixture=FIXTURE)
    e = sim.e
    e.w16(0xFFD6, 0x0021)                               # DP8 as the engine program leaves it, minus P8.7
    saved = ld.log
    ld.log = lambda m: None
    try:
        granted = ld.unlock(sim, time.monotonic() + 5)[0]
    finally:
        ld.log = saved
    check(granted, "level 2 granted (27 FD / 27 FE through the boot's own code)")
    for f in frames()[:-1]:
        r = sim.send(list(f))
        check(r[:1] == b"\x7d", "3D %02X%02X (%d bytes) -> 7D" % (f[3], f[4], f[5]))
    img, _ = ram_image()
    check(bytes(e.mem[BASE:BASE + len(img)]) == img, "RAM 0xE000-0x%04X holds the image" % (BASE + len(img) - 1))
    t, edges, last = [0], [], [0]
    T1_PER_INSN = 2                                     # T1 advances 2 ticks (8 us) per emulated instruction
    tick0 = e.uart_tick

    def tick():                                         # runs before every instruction (Emu.call)
        tick0()
        t[0] += T1_PER_INSN
        e.w16(T1, t[0] & 0xFFFF)
        b = e.r16(0xFFD4) >> 7 & 1
        if b != last[0]:
            edges.append(t[0]); last[0] = b
    e.uart_tick = tick
    e.w16(T1, 0)
    r = sim.send([0x31, 0xFA, 0x00])
    e.uart_tick = tick0
    check(r[:3] == b"\x71\xfa\x01", "31 FA 00 -> 71 FA 01 ('MT' CRC accepted), routine ran in the post-response job")
    check(e.r16(0xFFD6) & 0xA1 == 0xA1, "DP8.7 set; DP8.0 / DP8.5 unchanged")
    check(e.r16(0xFFD4) >> 7 & 1 == 0, "end: P8.7 low")
    r = sim.send([0x31, 0x81, 0x01])
    check(r[:3] == b"\x71\x81\x02", "31 81 01 -> 71 81 02 (FCB0 = 2): back in the boot loop")
    want = sum(halves(x) for x in STEPS)
    check(len(edges) == want + want % 2, "%d P8.7 edges: %d planned toggles%s" %
          (len(edges), want, " + the final clear" if want % 2 else ""))
    i = 0
    for rpm in STEPS:
        n = halves(rpm)
        seg = edges[i:i + n]
        i += n
        per = (seg[-1] - seg[0]) / (n - 1) * 2 * TICK_US / 1e6               # s per period
        hz = 1 / per
        dur = (seg[-1] - seg[0]) * TICK_US / 1e6
        check(abs(hz * 30 - rpm) / rpm < 0.01 and abs(dur - HOLD_S) < 0.1,
              "step %4d rpm: %.2f Hz = %.0f rpm on the tach, %.2f s" % (rpm, hz, hz * 30, dur))
    print("ALL PASS" if ok else "FAILED")
    return ok


# ---------------------------------------------------------------- car

def car(port):
    import l2_dump as ld
    total = len(STEPS) * HOLD_S
    ld.ALLOWED_SIDS = {0x10, 0x21, 0x27, 0x31, 0x3D, 0x82}    # this tool's requests only (no flash service)
    link = ld.KLine(port)                                   # ld.unlock connects (5-baud wake-up) and retries
    try:
        granted = ld.unlock(link, time.monotonic() + 120)[0]   # seed constant from 21 F1 first, one key at most
        if not granted:
            print("level 2 not granted: nothing downloaded")
            return 1
        for f in frames()[:-1]:
            r = link.send(list(f), timeout=1.5)
            if r[:1] != b"\x7d":
                raise IOError("3D %02X%02X refused: %s" % (f[3], f[4], r.hex(" ")))
        r = link.send([0x31, 0xFA, 0x00], timeout=1.5)
        if r[:3] != b"\x71\xfa\x01":
            raise IOError("31 FA 00: %s" % r.hex(" "))
        print("running: watch the rev counter, %s rpm, %.0f s each (%.0f s)" %
              (" -> ".join(str(s) for s in STEPS), HOLD_S, total))
        for s in STEPS:
            print("  now %d rpm" % s, flush=True)
            time.sleep(HOLD_S)
        time.sleep(1.0)
        for _ in range(5):
            r = link.send([0x31, 0x81, 0x01], timeout=1.5)
            if r[:3] == b"\x71\x81\x02":
                print("routine finished (71 81 02). ECU stays in the boot loader: ignition off ~30 s.")
                return 0
            time.sleep(1.0)
        print("no 71 81 02 after the run (last %s); ignition off ~30 s." % (r.hex(" ") if r else "none"))
        return 1
    finally:
        link.close()


def main():
    if "--ghidra-fixture" in sys.argv:
        return ghidra_fixture()
    if "--test" in sys.argv:
        return 0 if selftest() else 1
    if "--port" in sys.argv:
        return car(sys.argv[sys.argv.index("--port") + 1])
    img, listing = ram_image()
    print("\n".join(listing))
    for rpm in STEPS:
        print("  %4d rpm: %.2f Hz, half period %d T1 ticks, %d half periods" %
              (rpm, rpm / 30, half_ticks(rpm), halves(rpm)))
    print("RAM image %d bytes (E000-%04X), CRC word %s" % (len(img), BASE + len(img) - 1, img[:2].hex(" ")))
    for f in frames():
        print(f.hex(" "))
    return 0


if __name__ == "__main__":
    sys.exit(main())
