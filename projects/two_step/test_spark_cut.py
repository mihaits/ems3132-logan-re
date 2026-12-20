#!/usr/bin/env python3
"""Offline test of the --cut spark coil blocks: run both patched blocks of an image in the C166 emulator
(../security_verifier/emu_boot.py) from Ghidra's independent decode (spark_cut_ghidra.s) and check every case.

  python3 -I projects/two_step/test_spark_cut.py IMG                    # IMG built with --cut spark
  python3 -I projects/two_step/test_spark_cut.py --ghidra-fixture IMG   # regenerate spark_cut_ghidra.s from IMG

The fixture records the bytes it decoded; the test refuses an image whose blocks differ from them. Cases per coil
(README §5): no skip with the launch flag FD50.0 clear, at or below the limit (cal word 0x23E2), at another tooth
(CCx != the anchor compare F930 / F93E) or in another state (r7 / r8 != the word at 0x461A / 0x4628, the stock checks);
skip (jump to the stock end-of-cycle state 0x11535C / 0x115908) and FD62.13 / FD62.14 set above the limit at the
anchor tooth in state 0. The ISR runs in its own register bank (scxt CP,#0xFA5A at 0x114E86), so r0 is scratch.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
FIXTURE = os.path.join(HERE, "spark_cut_ghidra.s")
COILS = {"A": dict(start=0x114EF0, done=0x114F48, skip=0x11535C, cc=0xFE82, ref=0xF930, reg=7, state=0x461A, bit=13),
         "B": dict(start=0x11549C, done=0x1154F4, skip=0x115908, cc=0xFE84, ref=0xF93E, reg=8, state=0x4628, bit=14)}
BLOCK = 88


def load_fixture():
    prog, want = {}, {}
    for l in open(FIXTURE):
        m = re.match(r"# bytes 0x([0-9A-F]{6}): ([0-9a-f]+)", l)
        if m:
            want[int(m.group(1), 16)] = bytes.fromhex(m.group(2))
        m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l.strip())
        if m:
            prog[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    return prog, want


def ghidra_fixture(img_path):
    import subprocess, tempfile
    img = open(img_path, "rb").read()
    gh = os.environ.get("GHIDRA_HOME", os.path.expanduser("~/tools/ghidra_12.2_PUBLIC"))
    env = dict(os.environ)
    env.setdefault("JAVA_HOME", os.path.expanduser("~/tools/jdk-25.0.5.1+2"))
    env["PATH"] = os.path.join(env["JAVA_HOME"], "bin") + os.pathsep + env["PATH"]
    with tempfile.TemporaryDirectory() as tmp:
        binf = os.path.join(tmp, "img")
        open(binf, "wb").write(img)
        args = [os.path.join(gh, "support", "analyzeHeadless"), tmp, "tmp", "-import", binf, "-loader", "BinaryLoader",
                "-loader-baseAddr", "0x100000", "-processor", "C166:CS:LE:16:default", "-noanalysis",
                "-scriptPath", os.path.join(ROOT, "re", "tools", "ghidra")]
        for c in COILS.values():
            args += ["-postScript", "Disasm.java", "%x" % c["start"], "20"]
        out = subprocess.run(args, env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 1" in l]
    with open(FIXTURE, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the --cut spark coil blocks, image base 0x100000 - the independent "
                "decode\n# test_spark_cut.py runs. Regenerate after any change to the blocks: python3 -I "
                "test_spark_cut.py --ghidra-fixture IMG\n")
        for c in COILS.values():
            o = c["start"] - 0x100000
            f.write("# bytes 0x%06X: %s\n" % (c["start"], img[o:o + BLOCK].hex()))
        f.write("\n".join(lines) + "\n")
    print("wrote %s (%d instructions)" % (FIXTURE, len(lines)))


def run(img, prog, nxt, c, fd50, rpm, cc_match=True, state_match=True):
    import emu_boot as eb
    e = eb.Emu(img, dict(prog), dict(nxt))
    e.w16(0xFE10, 0xFA5A)                                # the ISR's register bank
    e.w16(0xFD50, 0x80 | fd50)
    e.w16(0xE438, rpm)
    e.w16(c["ref"], 0x1234)
    e.w16(c["cc"], 0x1234 if cc_match else 0x4321)
    st = e.r16(e.phys(c["state"]))                       # cmp rN,0x461A: the word AT that address (stock check)
    e.sgpr(c["reg"], st if state_match else st ^ 0x0101)
    e.w16(0xFD62, 0)
    out = []
    e.hooks[c["done"]] = lambda: out.append("spark")
    e.hooks[c["skip"]] = lambda: out.append("SKIP")
    e.call(c["start"])
    return out[0], e.r16(0xFD62)


def main():
    if "--ghidra-fixture" in sys.argv:
        return ghidra_fixture(sys.argv[-1])
    img = open(sys.argv[1], "rb").read()
    prog, want = load_fixture()
    for start, b in want.items():
        o = start - 0x100000
        if img[o:o + BLOCK] != b:
            sys.exit("[-] block 0x%06X of the image differs from the decoded fixture: regenerate it" % start)
    addrs = sorted(prog)
    nxt = {a: b for a, b in zip(addrs, addrs[1:])}
    limit = img[0x8000 + 0x23E2] | img[0x8000 + 0x23E3] << 8
    print("blocks equal the fixture; cal 0x23E2 spark-cut limit = %d rpm" % limit)
    cases = [("limit off (FD50.0 = 0), rpm 5000", 0, 5000, True, True, "spark"),
             ("active, rpm 3400", 1, min(3400, limit - 100), True, True, "spark"),
             ("active, rpm = limit", 1, limit, True, True, "spark"),
             ("active, rpm limit + 1, anchor tooth, state 0", 1, limit + 1, True, True, "SKIP"),
             ("active, rpm 6000, anchor tooth, state 0", 1, 6000, True, True, "SKIP"),
             ("active, rpm 6000, another tooth", 1, 6000, False, True, "spark"),
             ("active, rpm 6000, another state", 1, 6000, True, False, "spark")]
    ok = True
    for coil, c in COILS.items():
        for name, fd50, rpm, ccm, stm, exp in cases:
            got, fd62 = run(img, prog, nxt, c, fd50, rpm, ccm, stm)
            good = got == exp and fd62 == ((1 << c["bit"]) if exp == "SKIP" else 0)
            ok &= good
            print("[%s] coil %s: %-46s -> %-5s FD62 = %04X" % ("+" if good else "-", coil, name, got, fd62))
    print("ALL PASS" if ok else "FAILED")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
