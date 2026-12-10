#!/usr/bin/env python3
"""Level-2 RAM payload for the minimal flash session: one routine, one op byte, no programming record.

flash_write.py (default mode) downloads this routine with 3D and runs it with 31 FA 00 up to three times per
session, each time with a different op byte (the byte is part of the downloaded image, so the 'MT' CRC covers it):

  op 0x00  grant       FD0A.1 = 1 (level-1: 35 80 read, 31 82 check). Nothing erased. Used to read the patch sites
                       of the program on the chip before deciding which sectors to erase.
  op bit0  erase cal   as l2_cal_erase.py: boot_flash_erase_group(0) 0x07E0 (cal 0x7FF2 := 0, erase 0x8000-0xFFFF),
                       FD0A.2 = 1; failure -> cal 0x7FF2 := 0, FCB0 = 4
  op bit1-3            after the calibration (never without it): erase program sector 1/2/3 (0x10000/0x20000/0x30000)
                       one by one, exactly as boot_flash_region_erase 0x2D1A does for group 2 (FCD0/FCD1 = 65 AC,
                       calls 0x27FC with r12:r13 = sector, result FD06.1), FD0A.3 = 1; failure -> FCB0 = 8
  op bit4  mark        only if FD0A.5 (31 82 passed): cal 0x7FF2 := F0 with the boot's own byte write 0x0732, then
                       FD0A.5 = 0 and the write key FCD2/FCD3 cleared - the steps of boot_mark_programmed 0x07BC,
                       which 34 83 calls after writing the record. No record is written. FD0A.5 clear -> FCB0 = 4,
                       nothing written.
  every path ends with FD0A.1 = 1 and FCB0 = 2 (read by 31 81 01 -> 71 81 02) unless it failed.

The calibration is always erased before any program sector, so cal 0x7FF2 is invalid (FF) before a program byte is
touched, and only the mark op makes it valid again, after the boot's own CRC check passed. An interrupted session
powers up in the boot loader. Never touched: boot block, EEPROM area, programming records.

Layout as l2_cal_erase.py: jmps at the 31 FA entry 0xE014, code at 0xE140 (the flash primitives wipe 0xE000-0xE137),
code at 0xE138 (the flash
primitives wipe 0xE000-0xE137), the op byte right after the code.

  python3 -I l2_flash_ops.py [--op 0x1B]        # listing, RAM image, 3D frames
  python3 -I l2_flash_ops.py --ghidra-fixture   # regenerate l2_flash_ops_ghidra.s
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import l2_cal_erase as ce            # noqa: E402
import l2_payload as pl              # noqa: E402

BASE, ENTRY, LIMIT = ce.BASE, ce.ENTRY, ce.LIMIT
MAIN = 0xE138                        # first byte above the range the flash primitives wipe
FIXTURE = os.path.join(HERE, "l2_flash_ops_ghidra.s")
RL4 = ce.RL4
FD06_BO, FD0A_BO, R4_BO = 0x03, 0x05, 0xF4          # bit offsets: 0xFD06, 0xFD0A, GPR r4
OP_GRANT, OP_CAL, OP_MARK = 0x00, 0x01, 0x10
SECTOR_BIT = {0x10000: 0x02, 0x20000: 0x04, 0x30000: 0x08}


class Asm(ce.Asm):
    def calls(self, seg, a): self.emit(4, lambda pc: [0xDA, seg, a & 0xFF, a >> 8], "calls %02X,%04X" % (seg, a))  # da 00 fc 27 @2d38
    def byte(self, v): self.emit(1, lambda pc: [v], "db %02X" % v)
    def movb_op(self): self.emit(4, lambda pc: [0xF3, 0xF0 | pl.BYTE_REG["RL4"], self.labels["op"] & 0xFF,
                                                 self.labels["op"] >> 8], "movb RL4,op")   # f3 f8 b2 fe @3452


def build(op=OP_GRANT):
    a = Asm(ENTRY)
    a.jmps(0x00, "main")
    a.pad_to(MAIN)
    a.label("main")
    a.movb_ri(RL4, 1); a.movb_mr(0xFCB0, RL4)                  # status: running
    a.movb_op(); a.jnb(R4_BO, 4, "not_mark")
    # -- mark: the steps of boot_mark_programmed 0x07BC without the record
    a.jnb(FD0A_BO, 5, "refused")                               # 31 82 has not passed: nothing written
    a.callr("key")
    a.mov_ri(14, 0xF0); a.callr("set7ff2")                     # cal 0x7FF2 := F0
    a.bclr(FD0A_BO, 5)
    a.mov_ri4(4, 0); a.mov_mr(0xFCD2, 4)                       # key cleared, as 0x07CE-0x07D2
    a.jmpr("UC", "done")
    a.label("not_mark")
    a.movb_op(); a.jnb(R4_BO, 0, "done")                       # op 0: grant only
    # -- calibration erase: l2_cal_erase.py's steps
    a.bclr(FD0A_BO, 2); a.bclr(FD0A_BO, 3); a.bset(FD0A_BO, 4)
    a.callr("key")
    a.mov_ri4(12, 0); a.calla(0x07E0)                          # cal 0x7FF2 := 0, erase 0x8000-0xFFFF
    a.cmpb_i(RL4, 0); a.jmpr("EQ", "cfail")
    a.bset(FD0A_BO, 2)
    # -- program sectors, each as boot_flash_region_erase 0x2D1A does for group 2
    for seg in (1, 2, 3):
        a.movb_op(); a.jnb(R4_BO, seg, "skip%d" % seg)
        a.mov_ri4(13, seg); a.callr("esec")
        a.jnb(FD06_BO, 1, "pfail")                             # FD06.1: erase verified
        a.bset(FD0A_BO, 3)
        a.label("skip%d" % seg)
    a.label("done")
    a.bset(FD0A_BO, 1)                                         # level-1 grant: 34 8x / 31 82 / 35 80
    a.movb_ri(RL4, 2)
    a.label("status")
    a.movb_mr(0xFCB0, RL4)
    a.ret()
    a.label("refused")                                         # mark without a passed check: 0x7FF2 untouched
    a.movb_ri(RL4, 4); a.jmpr("UC", "status")
    a.label("cfail")                                           # as 0x13D2-0x13E6
    a.mov_ri4(14, 0); a.callr("set7ff2"); a.movb_ri(RL4, 4); a.jmpr("UC", "status")
    a.label("pfail")                                           # as 0x13B4-0x13C8
    a.mov_ri4(14, 0); a.callr("set7ff2"); a.movb_ri(RL4, 8); a.jmpr("UC", "status")
    a.label("key")                                             # flash write key FCD2 = F0, FCD3 = 5A
    a.mov_ri(4, 0x5AF0); a.mov_mr(0xFCD2, 4)
    a.ret()
    a.label("set7ff2")                                         # boot_flash_write_byte(0x10FFF2, r14)
    a.mov_ri(12, 0xFFF2); a.mov_ri(13, 0x10); a.calla(0x0732)
    a.ret()
    a.label("esec")                                            # erase program sector r13 (0x2D1E-0x2D3C)
    a.mov_ri(4, 0xAC65); a.mov_mr(0xFCD0, 4)                   # unlock magic FCD0 = 65, FCD1 = AC
    a.callr("key")
    a.mov_ri4(12, 0); a.calls(0x00, 0x27FC)
    a.ret()
    a.label("op")
    a.byte(op)
    return a.assemble()


def ram_image(op=OP_GRANT):
    code, listing = build(op)
    end = ENTRY + len(code) - 1
    assert end < LIMIT, "payload too large (ends 0x%04X)" % end
    hdr = bytearray(0x14)
    struct.pack_into("<HHHH", hdr, 4, ENTRY, 0, end, 0)
    hdr[0x12:0x14] = b"MT"
    struct.pack_into("<H", hdr, 0, pl.crc16_a001(code, int.from_bytes(b"MT", "little")))
    return bytes(hdr) + code, listing


def frames(op=OP_GRANT, chunk=48):
    img, _ = ram_image(op)
    out = []
    for off in range(0, len(img), chunk):
        part, addr = img[off:off + chunk], BASE + off
        out.append(bytes([0x3D, 0x00, 0x00, addr >> 8, addr & 0xFF, len(part)]) + part)
    return out + [bytes([0x31, 0xFA, 0x00])]


def code_addrs():
    return [int(l.split(":")[0], 16) for l in build()[1] if l.startswith("  ") and "db " not in l]


def op_addr():
    a = [l for l in build()[1] if "db " in l][0]
    return int(a.split(":")[0], 16)


def ghidra_fixture():
    """Disassemble the RAM image with Ghidra (base 0xE000) at the entry and at MAIN; write the fixture."""
    import subprocess, tempfile
    img, _ = ram_image()
    n_main = sum(1 for x in code_addrs() if x >= MAIN)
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
    with open(FIXTURE, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the l2_flash_ops.py RAM image, base 0xE000 - the independent decode\n"
                "# the flasher self-test runs. Regenerate after any payload change: python3 -I l2_flash_ops.py --ghidra-fixture\n")
        f.write("\n".join(l for l in lines if "??" not in l) + "\n")
    print("wrote %s (%d instructions)" % (FIXTURE, len(lines)))


if __name__ == "__main__":
    if "--ghidra-fixture" in sys.argv:
        ghidra_fixture()
    else:
        op = int(sys.argv[sys.argv.index("--op") + 1], 0) if "--op" in sys.argv else OP_GRANT
        img, listing = ram_image(op)
        print("\n".join(listing))
        print("RAM image %d bytes (E000-%04X), CRC word %s, op %02X at %04X" % (len(img), BASE + len(img) - 1,
                                                                            img[:2].hex(" "), op, op_addr()))
        for f in frames(op):
            print(f.hex(" "))
