#!/usr/bin/env python3
"""Pedal-gesture feature switch for the two-step (README §2): build, decode, test and apply the program patch.

  python3 -I projects/features/feature_patch.py --listing                    # the assembled routines
  python3 -I projects/features/feature_patch.py --ghidra-fixture             # regenerate feature_ghidra.s (needs Ghidra)
  python3 -I projects/features/feature_patch.py --test                       # emulator test from the Ghidra decode
  python3 -I projects/features/feature_patch.py --in IMG --out OUT [--fill-like CAR_IMG]   # apply to a two-step image
  add --modes 3 to any of these: fuel -> spark -> off instead of two-step on/off (README "Three modes")

What it changes (all in program sector 0x30000, E2 addresses):
  0x13BA1C  trigger  `bmov FD6C.1,FD6C.6` (two-step --trigger wot) -> `calls TRIG`: TRIG copies FD6C.6 to FD6C.1, clears
            it while the two-step is switched off (feature byte bit 0), and ends with `bmov FD6C.1,FD6C.1` so the N flag
            the following `jmpr cc_NN` 0x13BA20 tests equals the final trigger bit; `rets` keeps the flags.
  0x1388AA  task 7 phase 3 `calls 0x128F94` -> `calls HOOK`: HOOK runs the gesture state machine every 8 ms and ends
            with `jmps 0x128F94`, so the original call still runs (0x128F94 is the dormant PI controller, its output
            reaches only an empty hook, FIRMWARE §6).
  0x13F000  TRIG + HOOK in erased flash nothing reads (sector 0x30000 fill 0x13EA08-0x13FFF9).
Gesture (HOOK): with rpm E444 = 0 and ignition on (FD6C.7), each new full-throttle press (FD6C.6 rising) counts; 2 s
(250 × 8 ms) after the last release the count is evaluated: 3 presses toggle the two-step. Any rpm or ignition off
resets the count and needs a release first. Answer: the ECU's own actuator test on the MIL (`diag_act_start` 0x132834
with the IO-control descriptor of LID 0x94, prog 0x5F1E): 2 blinks = two-step on, 1 blink = off (1 s on, 1 s off;
the test refuses to run with the engine turning; --blink-ms sets the MIL descriptor cal 0x17B4 on / off times, default
250 ms, which the `30 94` lamp test then uses too). State: RAM 0xE5B0-0xE5B4 {magic A5, feature byte, count, timer,
previous WOT}, inside the DDLI read window, not NVM, cleared on the first pass when the magic is missing; the feature
byte starts at 0 = two-step on at every ignition-on.
--modes 3: the feature byte is a mode, 0 fuel cut / 1 spark cut / 2 off (0 at every ignition-on); a gesture steps it,
the MIL answers mode + 1 blinks; TRIG clears the trigger only in mode 2; both coil-ISR spark-cut blocks of
`build_two_step.py --cut spark` (0x114EF0, 0x11549C) are rebuilt with a mode check so they skip only in mode 1.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "dumper_flasher"))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
import l2_payload as pl              # noqa: E402

MODES = 2                            # 2: two-step on/off (on the car 2026-12-20); 3: fuel -> spark -> off (--modes 3)
FIXTURES = {2: os.path.join(HERE, "feature_ghidra.s"), 3: os.path.join(HERE, "feature3_ghidra.s")}
CODE = 0x13F000                      # TRIG, then HOOK
TRIG_SITE, TRIG_STOCK, TRIG_WOT = 0x13BA1C, bytes.fromhex("4a5b3651"), bytes.fromhex("4a363661")
HOOK_SITE, HOOK_STOCK = 0x1388AA, bytes.fromhex("da12948f")
PI_CTRL = 0x128F94                   # the call HOOK hands over to
ACT_START, MIL_DESC = 0x132834, 0x5F1E
RAM = 0xE5B0
MAGIC, FEAT, CNT, TMR, PREV = RAM, RAM + 1, RAM + 2, RAM + 3, RAM + 4
WINDOW = 250                         # 8 ms ticks after the last release
MIL_TIMING = 0x8000 + 0x17B4         # cal descriptor of LID 0x94: {flags, on ticks, off ticks, max cycles}, 8 ms ticks
MIL_TIMING_STOCK = bytes.fromhex("007d7d0a")
PRESSES = 3
BO_FD6C, GPR_R4 = 0x36, 0xF4         # bit offsets
BR = pl.BYTE_REG
CC = {"UC": 0x0, "EQ": 0x2, "NE": 0x3, "NC": 0x9}
BO_FD50 = 0x28
# --modes 3: both coil-ISR spark-cut blocks of `build_two_step.py --cut spark` get a mode check (spark only in mode 1).
# Per coil: block start, CCx compare `cmp CCx,ref`, state compare `cmp rN,[state]`, `bset FD62.b`, skip `jmpa`
# (the encodings of build_two_step.SPARK_CUT, projects/two_step/spark_cut_ghidra.s).
COILS = {"A": (0x114EF0, "4241 30f9", "42f7 1a46", "df31", "ea00 5c53"),
         "B": (0x11549C, "4242 3ef9", "42f8 2846", "ef31", "ea00 0859")}
BLOCK = 88


class Asm(pl.Asm):
    """pl.Asm plus the forms this routine needs; every encoding is checked by Ghidra's decode (--ghidra-fixture)."""
    def lab(self, t): return self.labels[t]
    def movb_rm(self, rb, mem): self.emit(4, lambda pc: [0xF3, 0xF0 | BR[rb], mem & 0xFF, mem >> 8], "movb %s,%04X" % (rb, mem))
    def movb_mr(self, mem, rb): self.emit(4, lambda pc: [0xF7, 0xF0 | BR[rb], mem & 0xFF, mem >> 8], "movb %04X,%s" % (mem, rb))
    def movb_i4(self, rb, v): self.emit(2, lambda pc: [0xE1, v << 4 | BR[rb]], "movb %s,#%d" % (rb, v))
    def movb_i8(self, rb, v): self.emit(4, lambda pc: [0xE7, 0xF0 | BR[rb], v, 0x00], "movb %s,#%02X" % (rb, v))
    def cmpb_i8(self, rb, v): self.emit(4, lambda pc: [0x47, 0xF0 | BR[rb], v, 0x00], "cmpb %s,#%02X" % (rb, v))
    def addb_i3(self, rb, v): self.emit(2, lambda pc: [0x09, BR[rb] << 4 | v], "addb %s,#%d" % (rb, v))
    def subb_i3(self, rb, v): self.emit(2, lambda pc: [0x29, BR[rb] << 4 | v], "subb %s,#%d" % (rb, v))
    def xorb_i3(self, rb, v): self.emit(2, lambda pc: [0x59, BR[rb] << 4 | v], "xorb %s,#%d" % (rb, v))
    def mov_rm(self, n, mem): self.emit(4, lambda pc: [0xF2, 0xF0 | n, mem & 0xFF, mem >> 8], "mov r%d,%04X" % (n, mem))
    def jb(self, bo, q, t): self.emit(4, lambda pc: [0x8A, bo, self.rel(pc, 4, t), q << 4], "jb %02X.%d,%s" % (bo, q, t))
    def jmpr(self, cc, t): self.emit(2, lambda pc: [CC[cc] << 4 | 0x0D, self.rel(pc, 2, t)], "jmpr cc_%s,%s" % (cc, t))
    def bmov(self, dbo, dq, sbo, sq): self.emit(4, lambda pc: [0x4A, sbo, dbo, sq << 4 | dq], "bmov %02X.%d,%02X.%d" % (dbo, dq, sbo, sq))  # 4a 5b 36 51 @13ba1c
    def calls(self, a): self.emit(4, lambda pc: [0xDA, a >> 16 & 0xFF, a & 0xFF, a >> 8 & 0xFF], "calls %06X" % a)
    def jmps(self, a): self.emit(4, lambda pc: [0xFA, a >> 16 & 0xFF, a & 0xFF, a >> 8 & 0xFF], "jmps %06X" % a)
    def rets(self): self.emit(2, lambda pc: [0xDB, 0x00], "rets")
    def raw(self, h, text): b = bytes.fromhex(h); self.emit(len(b), lambda pc: list(b), text)
    def cmpb_i3(self, rb, v): self.emit(2, lambda pc: [0x49, BR[rb] << 4 | v], "cmpb %s,#%d" % (rb, v))
    def movb_rr(self, d, s): self.emit(2, lambda pc: [0xF1, BR[d] << 4 | BR[s]], "movb %s,%s" % (d, s))
    def size(self): return sum(it[1] for it in self.items if it[0] == "ins")


def build():
    a = Asm(CODE)
    # ---- TRIG: replaces `bmov FD6C.1,FD6C.6` at 0x13BA1C (uses r4: the code after it reloads RL4 before any use)
    a.label("trig")
    a.bmov(BO_FD6C, 1, BO_FD6C, 6)                      # FD6C.1 = full throttle (the WOT trigger)
    if MODES == 2:
        a.movb_rm("RL4", FEAT); a.jnb(GPR_R4, 0, "keep")    # feature byte bit 0 = two-step switched off
    else:
        a.movb_rm("RL4", FEAT); a.cmpb_i3("RL4", 2); a.jmpr("NE", "keep")   # mode 2 = two-step off
    a.bclr(BO_FD6C, 1)
    a.label("keep")
    a.bmov(BO_FD6C, 1, BO_FD6C, 1)                      # N = FD6C.1 for `jmpr cc_NN` at 0x13BA20
    a.rets()
    # ---- HOOK: every 8 ms (task 7 phase 3), then on to 0x128F94; uses r4, r5, r12, r13 (scratch in this code base)
    a.label("hook")
    a.movb_rm("RL4", MAGIC); a.cmpb_i8("RL4", 0xA5); a.jmpr("EQ", "ready")
    a.movb_i4("RL4", 0)
    for m in (FEAT, CNT, TMR):
        a.movb_mr(m, "RL4")
    a.movb_i4("RL4", 1); a.movb_mr(PREV, "RL4")         # a pedal held at power-up must be released first
    a.movb_i8("RL4", 0xA5); a.movb_mr(MAGIC, "RL4")
    a.label("ready")
    a.mov_rm(4, 0xE444); a.jmpr("NE", "reset")         # engine turning
    a.jnb(BO_FD6C, 7, "reset")                          # ignition off
    a.movb_rm("RL4", PREV)
    a.jnb(BO_FD6C, 6, "released")
    a.jb(GPR_R4, 0, "held")                             # still the same press
    a.movb_rm("RL5", CNT); a.addb_i3("RL5", 1); a.movb_mr(CNT, "RL5")
    a.label("held")
    a.movb_i4("RL4", 1); a.movb_mr(PREV, "RL4")
    a.movb_i8("RL4", WINDOW); a.movb_mr(TMR, "RL4")     # the window starts again at every release
    a.jmpr("UC", "tail")
    a.label("released")
    a.movb_i4("RL4", 0); a.movb_mr(PREV, "RL4")
    a.movb_rm("RL4", TMR); a.jmpr("EQ", "tail")         # nothing pending
    a.subb_i3("RL4", 1); a.movb_mr(TMR, "RL4"); a.jmpr("NE", "tail")
    a.movb_rm("RL4", CNT); a.movb_i4("RL5", 0); a.movb_mr(CNT, "RL5")
    a.cmpb_i8("RL4", PRESSES); a.jmpr("NE", "tail")
    if MODES == 2:
        a.movb_rm("RL4", FEAT); a.xorb_i3("RL4", 1); a.movb_mr(FEAT, "RL4")
        a.movb_i4("RL5", 2)                             # two-step on: 2 blinks
        a.jnb(GPR_R4, 0, "blink")
        a.movb_i4("RL5", 1)                             # off: 1 blink
    else:
        a.movb_rm("RL4", FEAT); a.addb_i3("RL4", 1); a.cmpb_i3("RL4", 3); a.jmpr("NE", "store")
        a.movb_i4("RL4", 0)                             # fuel -> spark -> off -> fuel
        a.label("store")
        a.movb_mr(FEAT, "RL4")
        a.movb_rr("RL5", "RL4"); a.addb_i3("RL5", 1)    # blinks = mode + 1: 1 fuel, 2 spark, 3 off
    a.label("blink")
    a.mov_ri(12, MIL_DESC); a.movbz(13, "RL5")
    a.calls(ACT_START)                                  # MIL actuator test, as `30 94 00 <n>`
    a.jmpr("UC", "tail")
    a.label("reset")
    a.movb_i4("RL4", 0); a.movb_mr(CNT, "RL4"); a.movb_mr(TMR, "RL4")
    a.movb_i4("RL4", 1); a.movb_mr(PREV, "RL4")
    a.label("tail")
    a.jmps(PI_CTRL)
    code, listing = a.assemble()
    return code, listing, a.labels


def coil_block(coil):
    """--modes 3: the launch spark-cut block of one coil ISR with the mode check (skip only in mode 1)."""
    start, cmp_cc, cmp_state, bset, jmpa = COILS[coil]
    a = Asm(start)
    a.jnb(BO_FD50, 0, "done")                           # launch flag FD50.0 off -> normal spark
    a.movb_rm("RL0", FEAT); a.cmpb_i3("RL0", 1); a.jmpr("NE", "done")   # not spark mode -> normal spark
    a.raw("d700 1000", "exts #0x10,#1"); a.raw("f2f0 e2a3", "mov r0,0xA3E2 (cal 0x23E2)")
    a.raw("42f0 38e4", "cmp r0,0xE438"); a.jmpr("NC", "done")          # rpm <= limit -> normal spark
    a.raw(cmp_cc, "cmp CCx,anchor"); a.jmpr("NE", "done")
    a.raw(cmp_state, "cmp rN,[state]"); a.jmpr("NE", "done")
    a.raw(bset, "bset FD62.13/14"); a.raw(jmpa, "jmpa skip (stock end-of-cycle state)")
    while a.size() < BLOCK:
        a.raw("cc00", "nop")
    a.label("done")
    code, listing = a.assemble()
    assert len(code) == BLOCK
    return code, listing


def spark_blocks_two_step():
    """The 88-byte blocks `build_two_step.py --cut spark` writes, per coil (the bytes --modes 3 replaces)."""
    import importlib.util
    spec = importlib.util.spec_from_file_location("bts", os.path.join(ROOT, "projects", "two_step", "build_two_step.py"))
    bts = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(bts)
    return {coil: new for off, coil, _, new in bts.SPARK_CUT}


def patch_bytes():
    """[(file offset, old bytes allowed, new bytes, meaning)]"""
    code, _, lab = build()
    coils = []
    if MODES == 3:
        old = spark_blocks_two_step()
        for coil in "AB":
            coils.append((COILS[coil][0] - 0x100000, (old[coil],), coil_block(coil)[0],
                          "coil %s ISR spark-cut block: skip only in mode 1 (spark), mode byte 0xE5B1" % coil))
    return coils + [
        (TRIG_SITE - 0x100000, (TRIG_WOT,), bytes([0xDA, lab["trig"] >> 16 & 0xFF, lab["trig"] & 0xFF, lab["trig"] >> 8 & 0xFF]),
         "two-step trigger: calls TRIG (WOT trigger gated by the feature byte)"),
        (HOOK_SITE - 0x100000, (HOOK_STOCK,), bytes([0xDA, lab["hook"] >> 16 & 0xFF, lab["hook"] & 0xFF, lab["hook"] >> 8 & 0xFF]),
         "task 7 phase 3: calls HOOK (pedal gesture), which jumps on to 0x128F94"),
        (CODE - 0x100000, (b"\xff" * len(code),), code, "feature code TRIG + HOOK (%d bytes, erased flash before)" % len(code)),
    ]


def apply(img, blink_ms=250):
    out = []
    ticks = max(1, min(255, round(blink_ms / 8)))
    cur = bytes(img[MIL_TIMING:MIL_TIMING + 4])
    if cur[0] != 0x00 or cur[3] != 0x0A:
        raise SystemExit("cal 0x17B4: %s found, expected 00 xx xx 0A" % cur.hex(" "))
    new = bytes([0x00, ticks, ticks, 0x0A])
    if new != cur:
        img[MIL_TIMING:MIL_TIMING + 4] = new
        out.append({"file": "0x%05X" % MIL_TIMING, "address": "cal 0x17B4", "bytes": 4, "old": cur.hex(),
                    "new": new.hex(), "meaning": "MIL actuator-test timing: %d ms on, %d ms off (stock 1000 / 1000)"
                    % (ticks * 8, ticks * 8)})
    for off, olds, new, what in patch_bytes():
        cur = bytes(img[off:off + len(new)])
        if cur not in olds:
            raise SystemExit("0x%06X: %s found, expected %s (%s)" % (off + 0x100000, cur.hex(" "),
                             " or ".join(o.hex(" ")[:47] for o in olds), what))
        img[off:off + len(new)] = new
        out.append({"file": "0x%05X" % off, "address": "prog 0x%06X" % (off + 0x100000), "bytes": len(new),
                    "old": cur.hex(), "new": new.hex(), "meaning": what})
    return out


# ---------------------------------------------------------------- Ghidra decode + emulator test

def ghidra_fixture(img_path=None):
    import subprocess, tempfile
    img = bytearray(open(img_path, "rb").read()) if img_path else bytearray(b"\xff" * 0x40000)
    for off, _, new, _ in patch_bytes():
        img[off:off + len(new)] = new
    n = sum(1 for l in build()[1] if l.startswith("  "))
    gh = os.environ.get("GHIDRA_HOME", os.path.expanduser("~/tools/ghidra_12.2_PUBLIC"))
    env = dict(os.environ)
    env.setdefault("JAVA_HOME", os.path.expanduser("~/tools/jdk-25.0.5.1+2"))
    env["PATH"] = os.path.join(env["JAVA_HOME"], "bin") + os.pathsep + env["PATH"]
    with tempfile.TemporaryDirectory() as tmp:
        binf = os.path.join(tmp, "img")
        open(binf, "wb").write(img)
        out = subprocess.run([os.path.join(gh, "support", "analyzeHeadless"), tmp, "tmp", "-import", binf, "-loader",
                              "BinaryLoader", "-loader-baseAddr", "0x100000", "-processor", "C166:CS:LE:16:default",
                              "-noanalysis", "-scriptPath", os.path.join(ROOT, "re", "tools", "ghidra"),
                              "-postScript", "Disasm.java", "%x" % CODE, str(n),
                              "-postScript", "Disasm.java", "%x" % TRIG_SITE, "1",
                              "-postScript", "Disasm.java", "%x" % HOOK_SITE, "1"] +
                             sum((["-postScript", "Disasm.java", "%x" % COILS[c][0], "14"] for c in "AB" if MODES == 3), []),
                             env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 1" in l]
    fixture = FIXTURES[MODES]
    with open(fixture, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the feature patch (--modes %d), image base 0x100000 - the independent\n"
                "# decode feature_patch.py --test runs. Regenerate after any change: python3 -I feature_patch.py --modes %d "
                "--ghidra-fixture\n" % (MODES, MODES))
        for off, _, new, _ in patch_bytes():
            if len(new) > 4:
                f.write("# bytes 0x%06X: %s\n" % (off + 0x100000, new.hex()))
        f.write("\n".join(lines) + "\n")
    print("wrote %s (%d instructions)" % (fixture, len(lines)))


def load_fixture():
    prog, want = {}, {}
    for l in open(FIXTURES[MODES]):
        m = re.match(r"# bytes 0x([0-9A-F]{6}): ([0-9a-f]+)", l)
        if m:
            want[int(m.group(1), 16)] = bytes.fromhex(m.group(2))
        m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l.strip())
        if m:
            prog[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    return prog, want


class Car:
    """The emulated ECU around HOOK / TRIG: RAM, the flags they read, and the calls they make."""
    def __init__(self, prog):
        import emu_boot as eb
        img = bytearray(b"\xff" * 0x40000)
        for off, _, new, _ in patch_bytes():
            img[off:off + len(new)] = new
        img[0x8000 + 0x23E2:0x8000 + 0x23E4] = SPARK_LIMIT.to_bytes(2, "little")   # cal word: spark-cut rpm
        addrs = sorted(prog)
        self.e = eb.Emu(bytes(img), dict(prog), {a: b for a, b in zip(addrs, addrs[1:])})
        self.blinks, self.pi_calls = [], 0
        e = self.e
        e.w16(0xFE10, 0xFC00)                               # some register bank
        for a in range(RAM, RAM + 5):
            e.w8(a, 0x5A)                                    # power-up garbage
        e.hooks[ACT_START] = lambda: self.blinks.append((e.gpr(12), e.gpr(13) & 0xFF))
        e.hooks[PI_CTRL] = self._pi

    def _pi(self):
        self.pi_calls += 1

    def flags(self, key=1, wot=0, rpm=0):
        fd6c = self.e.r16(0xFD6C) & ~((1 << 7) | (1 << 6))
        self.e.w16(0xFD6C, fd6c | key << 7 | wot << 6)
        self.e.w16(0xE444, rpm)

    def tick(self, n=1, **kw):
        if kw:
            self.flags(**kw)
        for _ in range(n):
            self.e.call(build()[2]["hook"])

    def trig(self, wot):
        self.flags(wot=wot)
        e = self.e
        e.w16(0xFD6C, e.r16(0xFD6C) & ~2)
        e.call(build()[2]["trig"])
        return (e.r16(0xFD6C) >> 1) & 1                     # FD6C.1 (the N flag: e.flags()[emu_boot.F_N])

    def feat(self):
        return self.e.r8(FEAT)

    def coil(self, coil, fd50, rpm, anchor=True, state=True):
        """Run one gated coil block (--modes 3) like test_spark_cut.py: 'SKIP' or 'spark'."""
        e = self.e
        start = COILS[coil][0]
        cc, ref = (0xFE82, 0xF930) if coil == "A" else (0xFE84, 0xF93E)
        reg, st_addr = (7, 0x461A) if coil == "A" else (8, 0x4628)
        cp = e.r16(0xFE10)
        e.w16(0xFE10, 0xFA5A)                               # the coil ISR's register bank
        e.w16(0xFD50, 0x80 | fd50)
        e.w16(0xE438, rpm)
        e.w16(ref, 0x1234); e.w16(cc, 0x1234 if anchor else 0x4321)
        st = e.r16(e.phys(st_addr))
        e.sgpr(reg, st if state else st ^ 0x0101)
        e.w16(0xFD62, 0)
        out = []
        done, skip = start + BLOCK, (0x11535C if coil == "A" else 0x115908)
        e.hooks[done] = lambda: out.append("spark")
        e.hooks[skip] = lambda: out.append("SKIP")
        e.call(start)
        del e.hooks[done], e.hooks[skip]
        e.w16(0xFE10, cp)
        return out[0], e.r16(0xFD62)


def press(car, times, hold=10, gap=25):
    for _ in range(times):
        car.tick(hold, wot=1)
        car.tick(gap, wot=0)


SPARK_LIMIT = 3400                   # cal 0x23E2 in the test image (--modes 3)


def selftest():
    prog, want = load_fixture()
    ok = True

    def check(c, t):
        nonlocal ok
        ok &= bool(c)
        print("[%s] %s" % ("+" if c else "-", t))

    big = {off + 0x100000: new for off, _, new, _ in patch_bytes() if len(new) > 4}
    check(want == big, "the assembled code equals the bytes Ghidra decoded (%s)"
          % ", ".join("0x%06X %d B" % (a, len(b)) for a, b in sorted(big.items())))
    if MODES == 3:
        return selftest3(prog, check) and ok
    import emu_boot as eb
    nflag = eb.F_N
    car = Car(prog)
    car.tick(1, key=1, wot=0, rpm=0)
    check(car.e.r8(MAGIC) == 0xA5 and car.feat() == 0 and car.pi_calls == 1,
          "first pass: garbage state cleared (magic A5, feature byte 0 = two-step on); 0x128F94 still called")
    t = car.trig(1)
    check(t == 1, "two-step on: full throttle sets the trigger FD6C.1")
    press(car, 3)
    car.tick(WINDOW + 5, wot=0)
    check(car.feat() == 1 and car.blinks == [(MIL_DESC, 1)], "3 presses, 2 s quiet: two-step off, MIL actuator test "
          "with 1 blink (%s)" % car.blinks)
    t = car.trig(1)
    check(t == 0 and not car.e.flags()[nflag], "two-step off: full throttle leaves FD6C.1 = 0 and N = 0 (the "
          "`jmpr cc_NN` at 0x13BA20 sees no trigger)")
    press(car, 3)
    car.tick(WINDOW + 5, wot=0)
    check(car.feat() == 0 and car.blinks[-1] == (MIL_DESC, 2), "3 presses again: two-step on, 2 blinks")
    t = car.trig(1)
    check(t == 1 and car.e.flags()[nflag], "two-step on: FD6C.1 = 1 and N = 1")
    t = car.trig(0)
    check(t == 0 and not car.e.flags()[nflag], "no full throttle: FD6C.1 = 0, N = 0")
    nb = len(car.blinks)
    press(car, 2)
    car.tick(WINDOW + 5, wot=0)
    press(car, 4)
    car.tick(WINDOW + 5, wot=0)
    check(car.feat() == 0 and len(car.blinks) == nb, "2 or 4 presses: no change, no blink")
    press(car, 2)
    car.tick(5, wot=0, rpm=800)                         # engine starts mid-gesture
    press(car, 1)
    car.tick(WINDOW + 5, wot=0, rpm=0)
    check(car.feat() == 0 and len(car.blinks) == nb, "engine running resets the count (2 + 1 presses around a start: "
          "no toggle)")
    car.tick(10, wot=1, rpm=800)
    press(car, 3)
    car.tick(WINDOW + 5, wot=0, rpm=800)
    check(car.feat() == 0 and len(car.blinks) == nb, "engine running: presses ignored")
    car.tick(10, wot=1, rpm=0)                          # pedal already down when the engine stops
    car.tick(5, wot=1)
    press(car, 2)
    car.tick(WINDOW + 5, wot=0)
    check(car.feat() == 0 and len(car.blinks) == nb, "a press held across the reset is not counted (held + 2 = no toggle)")
    press(car, 3)
    car.tick(5, wot=0, key=0)
    car.tick(WINDOW + 5, wot=0, key=1)
    check(car.feat() == 0 and len(car.blinks) == nb, "ignition off mid-window resets")
    print("ALL PASS" if ok else "FAILED")
    return ok


def selftest3(prog, check):
    """--modes 3: fuel (0) -> spark (1) -> off (2) -> fuel; blinks = mode + 1; trigger off only in mode 2; the coil
    blocks skip only in mode 1."""
    import emu_boot as eb
    nflag = eb.F_N
    car = Car(prog)
    res = []

    def chk(c, t):
        res.append(bool(c)); check(c, t)

    car.tick(1, key=1, wot=0, rpm=0)
    chk(car.e.r8(MAGIC) == 0xA5 and car.feat() == 0 and car.pi_calls == 1,
        "first pass: state cleared, mode 0 = fuel cut (two-step on); 0x128F94 still called")

    def mode_checks(mode, name):
        t = car.trig(1)
        n = car.e.flags()[nflag]
        on = mode != 2
        chk(t == int(on) and bool(n) == on, "%s: full throttle -> FD6C.1 = %d, N = %d" % (name, t, n))
        for coil in "AB":
            got, fd62 = car.coil(coil, 1, SPARK_LIMIT + 200)
            want = "SKIP" if mode == 1 else "spark"
            bit = 13 if coil == "A" else 14
            chk(got == want and fd62 == ((1 << bit) if want == "SKIP" else 0),
                "%s: coil %s above the spark limit with FD50.0 -> %s" % (name, coil, got))

    mode_checks(0, "mode 0 fuel")
    for mode, name in ((1, "mode 1 spark"), (2, "mode 2 off"), (0, "mode 0 fuel")):
        press(car, 3)
        car.tick(WINDOW + 5, wot=0)
        chk(car.feat() == mode and car.blinks[-1] == (MIL_DESC, mode + 1),
            "3 presses -> %s, MIL %d blink(s)" % (name, mode + 1))
        mode_checks(mode, name)
    # spark mode details: the stock checks still guard the skip
    press(car, 3)
    car.tick(WINDOW + 5, wot=0)
    for coil in "AB":
        cases = [(0, SPARK_LIMIT + 200, True, True, "spark", "FD50.0 clear"),
                 (1, SPARK_LIMIT, True, True, "spark", "rpm = limit"),
                 (1, SPARK_LIMIT + 1, True, True, "SKIP", "rpm = limit + 1"),
                 (1, 6000, False, True, "spark", "another tooth"),
                 (1, 6000, True, False, "spark", "another state")]
        for fd50, rpm, anc, stt, want, what in cases:
            got, _ = car.coil(coil, fd50, rpm, anc, stt)
            chk(got == want, "mode 1 spark, coil %s, %s -> %s" % (coil, what, got))
    nb = len(car.blinks)
    press(car, 2)
    car.tick(WINDOW + 5, wot=0)
    press(car, 3)
    car.tick(5, wot=0, rpm=900)
    car.tick(WINDOW + 5, wot=0, rpm=0)
    chk(car.feat() == 1 and len(car.blinks) == nb, "2 presses, or 3 cut by an engine start: no change, no blink")
    print("ALL PASS" if all(res) else "FAILED")
    return all(res)


def main():
    global MODES
    if "--modes" in sys.argv:
        MODES = int(sys.argv[sys.argv.index("--modes") + 1])
        assert MODES in (2, 3)
    if "--listing" in sys.argv:
        code, listing, lab = build()
        print("\n".join(listing))
        print("%d bytes at 0x%06X; TRIG 0x%06X, HOOK 0x%06X" % (len(code), CODE, lab["trig"], lab["hook"]))
        return 0
    if "--ghidra-fixture" in sys.argv:
        return ghidra_fixture()
    if "--test" in sys.argv:
        return 0 if selftest() else 1
    import argparse, json
    sys.path.insert(0, os.path.join(ROOT, "projects", "dumper_flasher"))
    import image_tools as it
    import l2_dump as ld
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--in", dest="inp", required=True, help="a two-step image with --trigger wot")
    ap.add_argument("--out", required=True)
    ap.add_argument("--fill-like", help="the image on the car (keeps an unchanged program sector as on the chip)")
    ap.add_argument("--blink-ms", type=int, default=250, help="MIL blink on / off time (8 ms steps, stock 1000)")
    ap.add_argument("--modes", type=int, choices=(2, 3), default=2, help="2: two-step on/off; 3: fuel -> spark -> off "
                    "(input built with build_two_step.py --cut spark)")
    a = ap.parse_args()
    img = bytearray(open(a.inp, "rb").read())
    base = bytes(img)
    ref = bytearray(open(os.path.join(ROOT, "projects", "dumper_flasher", "dumps", "car_8200483739_full.bin"), "rb").read())
    patches = apply(img, a.blink_ms)
    it.fix_cal_stamp(img)
    like = bytearray(open(a.fill_like, "rb").read()) if a.fill_like else None
    fill = it.keep_program_stamp(img, ref, like)
    if fill is not None:
        patches.append({"file": "0x%05X" % fill, "address": "prog 0x%06X" % (fill + 0x100000), "bytes": 2,
                        "old": base[fill:fill + 2].hex(), "new": bytes(img[fill:fill + 2]).hex(),
                        "meaning": "program CRC fill word: program stamp keeps its value"})
    st = ld.stamps(img)
    assert st[1][0] == st[1][1] and st[2][0] == st[2][1], "stamps do not verify"
    open(a.out, "wb").write(img)
    js = os.path.splitext(a.out)[0] + "_patches" + ".json"
    json.dump({"tool": "projects/features/feature_patch.py", "input": os.path.abspath(a.inp),
               "output": os.path.abspath(a.out), "options": {"feature_switch": "pedal gesture, 3 presses, MIL answer",
                                                             "modes": MODES},
               "patches": patches}, open(js, "w"), indent=1)
    print("%s: program sectors vs input %s; stamps program %04X calibration %04X" %
          (a.out, [hex(s) for s in it.changed_sectors(img, base)], st[1][0], st[2][0]))
    for p in patches:
        print("  %-16s %4d B  %s" % (p["address"], p["bytes"], p["meaning"]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
