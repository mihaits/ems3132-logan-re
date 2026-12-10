#!/usr/bin/env python3
"""Level-2 RAM payload: erase ONLY the calibration sector (file 0x8000-0xFFFF), keep the EEPROM area.

Why: the boot loader's own erase (31 81 81/82 -> job 0x1368) always erases calibration AND the EEPROM-emulation
sectors 0x4000-0x7FFF (adaptations, fault history, counters, immobilizer pairing). This payload runs the same steps
as that job for group 0 only, then returns to the boot loop, so the boot's own services finish the job:
34 81 writes, 31 82 CRC check, 35 80 read-back, 34 83 programming record (re/e2/FIRMWARE.md 13.2).

What it does (each step is the boot erase job 0x1368's own instruction, same encoding):
  FCB0 = 1 (erase status: running); FD0A.2/.3 = 0, FD0A.4 = 1         as 0x1368-0x1372
  FCD2/FCD3 = F0 5A (the flash write key the boot checks)              as 0x1374-0x1380 (fed from 31 81's F0 5A)
  boot_flash_erase_group(0) 0x07E0: blank check, cal 0x7FF2 := 0, erase sector 0x8000-0xFFFF
  ok:   FD0A.2 = 1 (calibration erased), FD0A.1 = 1 (level-1 grant: 34 81 / 31 82 / 35 80 / 34 83), FCB0 = 2
  fail: cal 0x7FF2 := 0 again, FCB0 = 4                                as 0x13D2-0x13E6
  ret -> boot_post_response_action 0x0624 -> boot loop (31 81 01 reads FCB0)
Never touched: EEPROM sectors (group 1), program sectors (group 2: FD0A.3 stays 0, so 34 82 is refused), boot block.

--program builds the program variant (l2_prog_erase): after group 0, the boot job's own group-2 step
(0x13A0-0x13B2 for `31 81 82`, without its FD0A.7 condition): boot_flash_erase_group(2) erases the three program
sectors 0x10000-0x3FFFF, then FD0A.3 = 1 (34 82 may write); on failure cal 0x7FF2 := 0, FCB0 = 8 (as 0x13B4-0x13C8).
The calibration is always erased first, so cal 0x7FF2 is invalid before any program byte is touched: an interrupted
session powers up in the boot loader. Still never touched: EEPROM sectors and the boot block.

Layout: the boot's flash primitives (0x269C erase, 0x24CC program) copy their own RAM routine to 0xE000-0xE137 and
zero it afterwards, so the payload's code lives at 0xE140 and only a jump sits at the 31 FA entry 0xE014.
RAM image: E000 CRC | E004 start, E006 seg 0 | E008 end | E012 'MT' | E014 jmps 0,E140 | zero pad | E140 code.

  python3 -I l2_cal_erase.py [--program]                    # listing, RAM image, 3D frames
  python3 -I l2_cal_erase.py [--program] --ghidra-fixture   # regenerate l2_cal_erase_ghidra.s / l2_prog_erase_ghidra.s
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import l2_payload as pl              # noqa: E402

BASE, ENTRY, MAIN, LIMIT = 0xE000, 0xE014, 0xE140, 0xE200
WIPED = (0xE000, 0xE138)             # [start, end) zeroed by the boot flash primitives
FIXTURE = os.path.join(HERE, "l2_cal_erase_ghidra.s")
FIXTURE_PROG = os.path.join(HERE, "l2_prog_erase_ghidra.s")


def fixture(program=False):
    return FIXTURE_PROG if program else FIXTURE
RL4, RL5 = 8, 10                     # byte register numbers
FD0A_BO = 0x05                       # bit offset of 0xFD0A in the bit-addressable area


class Asm(pl.Asm):
    # encodings as in the E2 boot erase job 0x1368-0x13E8 (bytes noted per form)
    def jmps(self, seg, t): self.emit(4, lambda pc: [0xFA, seg, self.labels[t] & 0xFF, self.labels[t] >> 8], "jmps %02X,%s" % (seg, t))  # fa 00 14 e0 @13e8
    def movb_ri(self, rb, v): self.emit(2, lambda pc: [0xE1, v << 4 | rb], "movb RL%d,#%d" % (rb // 2, v))       # e1 18 @1368
    def movb_mr(self, mem, rb): self.emit(4, lambda pc: [0xF7, 0xF0 | rb, mem & 0xFF, mem >> 8], "movb %04X,RL%d" % (mem, rb // 2))  # f7 f8 b0 fc @136a
    def mov_ri4(self, n, v): self.emit(2, lambda pc: [0xE0, v << 4 | n], "mov r%d,#%d" % (n, v))               # e0 0c @1384
    def calla(self, a): self.emit(4, lambda pc: [0xCA, 0x00, a & 0xFF, a >> 8], "calla cc_UC,%04X" % a)       # ca 00 e0 07 @1386
    def cmpb_i(self, rb, v): self.emit(2, lambda pc: [0x49, rb << 4 | v], "cmpb RL%d,#%d" % (rb // 2, v))      # 49 80 @138a
    def ret(self): self.emit(2, lambda pc: [0xCB, 0x00], "ret")                                               # cb 00 @13b2
    def pad_to(self, addr):
        self.items.append(("pad", addr))

    def assemble(self):
        pc, labels = self.org, self.labels
        for it in self.items:
            if it[0] == "label":
                labels[it[1]] = pc
            elif it[0] == "pad":
                assert pc <= it[1]
                pc = it[1]
            else:
                pc += it[1]
        out, pc, listing = bytearray(), self.org, []
        for it in self.items:
            if it[0] == "label":
                listing.append("%s:" % it[1])
            elif it[0] == "pad":
                out += bytes(it[1] - pc)
                pc = it[1]
            else:
                b = bytes(it[2](pc))
                assert len(b) == it[1], it[3]
                listing.append("  %04X: %-12s %s" % (pc, b.hex(" "), it[3]))
                out += b
                pc += it[1]
        return bytes(out), listing


def build(program=False):
    a = Asm(ENTRY)
    a.jmps(0x00, "main")                 # the 31 FA entry; everything below 0xE138 is wiped by the erase
    a.pad_to(MAIN)
    a.label("main")
    a.movb_ri(RL4, 1); a.movb_mr(0xFCB0, RL4)          # erase status: running
    a.bclr(FD0A_BO, 2); a.bclr(FD0A_BO, 3); a.bset(FD0A_BO, 4)
    a.mov_ri(4, 0x5AF0); a.mov_mr(0xFCD2, 4)           # flash write key FCD2 = F0, FCD3 = 5A
    a.mov_ri4(12, 0); a.calla(0x07E0)                  # boot_flash_erase_group(0): calibration sector only
    a.cmpb_i(RL4, 0); a.jmpr("EQ", "fail")
    a.bset(FD0A_BO, 2)                                 # calibration erased: 34 81 may write
    if program:                                        # the boot job's group-2 step (0x13A0-0x13AA)
        a.mov_ri4(12, 2); a.calla(0x07E0)              # boot_flash_erase_group(2): program 0x10000-0x3FFFF
        a.cmpb_i(RL4, 0); a.jmpr("EQ", "pfail")
        a.bset(FD0A_BO, 3)                             # program erased: 34 82 may write
    a.bset(FD0A_BO, 1)                                 # level-1 grant for 34 81 / 31 82 / 35 80 / 34 83
    a.movb_ri(RL4, 2); a.movb_mr(0xFCB0, RL4)
    a.ret()
    a.label("fail")
    a.mov_ri(12, 0xFFF2); a.mov_ri(13, 0x10); a.mov_ri4(14, 0); a.calla(0x0732)   # cal 0x7FF2 := 0
    a.movb_ri(RL4, 4); a.movb_mr(0xFCB0, RL4)
    a.ret()
    if program:                                        # as 0x13B4-0x13C8: program erase failed
        a.label("pfail")
        a.mov_ri(12, 0xFFF2); a.mov_ri(13, 0x10); a.mov_ri4(14, 0); a.calla(0x0732)
        a.movb_ri(RL4, 8); a.movb_mr(0xFCB0, RL4)
        a.ret()
    return a.assemble()


def ram_image(program=False):
    code, listing = build(program)
    end = ENTRY + len(code) - 1
    assert end < LIMIT, "payload too large"
    hdr = bytearray(0x14)
    struct.pack_into("<HHHH", hdr, 4, ENTRY, 0, end, 0)
    hdr[0x12:0x14] = b"MT"
    struct.pack_into("<H", hdr, 0, pl.crc16_a001(code, int.from_bytes(b"MT", "little")))
    return bytes(hdr) + code, listing


def frames(chunk=48, program=False):
    img, _ = ram_image(program)
    out = []
    for off in range(0, len(img), chunk):
        part, addr = img[off:off + chunk], BASE + off
        out.append(bytes([0x3D, 0x00, 0x00, addr >> 8, addr & 0xFF, len(part)]) + part)
    return out + [bytes([0x31, 0xFA, 0x00])]


def code_addrs(program=False):
    return [int(l.split(":")[0], 16) for l in build(program)[1] if l.startswith("  ")]


def ghidra_fixture(program=False):
    """Disassemble the RAM image with Ghidra (base 0xE000) at the entry and at MAIN; write the fixture."""
    import subprocess, tempfile
    img, _ = ram_image(program)
    n_main = sum(1 for x in code_addrs(program) if x >= MAIN)
    with tempfile.TemporaryDirectory() as tmp:
        binf = os.path.join(tmp, "payload_ram")
        open(binf, "wb").write(img)
        gh = os.environ.get("GHIDRA_HOME", os.path.expanduser("~/tools/ghidra_12.2_PUBLIC"))
        env = dict(os.environ)
        env.setdefault("JAVA_HOME", os.path.expanduser("~/tools/jdk-25.0.5.1+2"))
        env["PATH"] = os.path.join(env["JAVA_HOME"], "bin") + os.pathsep + env["PATH"]
        out = subprocess.run([os.path.join(gh, "support", "analyzeHeadless"), tmp, "tmp", "-import", binf,
                              "-loader", "BinaryLoader", "-loader-baseAddr", "0xE000",
                              "-processor", "C166:CS:LE:16:default", "-noanalysis",
                              "-scriptPath", os.path.join(pl.ROOT, "re", "tools", "ghidra"),
                              "-postScript", "Disasm.java", "%x" % ENTRY, "1",
                              "-postScript", "Disasm.java", "%x" % MAIN, str(n_main)],
                             env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 00e" in l]
    flag = " --program" if program else ""
    with open(fixture(program), "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the l2_cal_erase.py%s RAM image, base 0xE000 - the independent decode\n"
                "# the flasher self-test runs. Regenerate after any payload change: python3 -I l2_cal_erase.py%s --ghidra-fixture\n"
                % (flag, flag))
        f.write("\n".join(l for l in lines if "??" not in l) + "\n")
    print("wrote %s (%d instructions)" % (fixture(program), len(lines)))


if __name__ == "__main__":
    prog = "--program" in sys.argv
    if "--ghidra-fixture" in sys.argv:
        ghidra_fixture(prog)
    else:
        img, listing = ram_image(prog)
        print("\n".join(listing))
        print("RAM image %d bytes (E000-%04X), CRC word %s" % (len(img), BASE + len(img) - 1, img[:2].hex(" ")))
        for f in frames(program=prog):
            print(f.hex(" "))
