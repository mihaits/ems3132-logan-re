#!/usr/bin/env python3
"""Pedal-gesture feature switch for the two-step (README §2): build, decode, test and apply the program patch.

  python3 -I projects/features/feature_patch.py --listing                    # the assembled routines
  python3 -I projects/features/feature_patch.py --ghidra-fixture             # regenerate feature_ghidra.s (needs Ghidra)
  python3 -I projects/features/feature_patch.py --test                       # emulator test from the Ghidra decode
  python3 -I projects/features/feature_patch.py --in IMG --out OUT [--fill-like CAR_IMG]   # apply to a two-step image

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
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "dumper_flasher"))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
import l2_payload as pl              # noqa: E402

FIXTURE = os.path.join(HERE, "feature_ghidra.s")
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
CC = {"UC": 0x0, "EQ": 0x2, "NE": 0x3}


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


def build():
    a = Asm(CODE)
    # ---- TRIG: replaces `bmov FD6C.1,FD6C.6` at 0x13BA1C (uses r4: the code after it reloads RL4 before any use)
    a.label("trig")
    a.bmov(BO_FD6C, 1, BO_FD6C, 6)                      # FD6C.1 = full throttle (the WOT trigger)
    a.movb_rm("RL4", FEAT); a.jnb(GPR_R4, 0, "keep")    # feature byte bit 0 = two-step switched off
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
    a.movb_rm("RL4", FEAT); a.xorb_i3("RL4", 1); a.movb_mr(FEAT, "RL4")
    a.movb_i4("RL5", 2)                                 # two-step on: 2 blinks
    a.jnb(GPR_R4, 0, "blink")
    a.movb_i4("RL5", 1)                                 # off: 1 blink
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


def patch_bytes():
    """[(file offset, old bytes allowed, new bytes, meaning)]"""
    code, _, lab = build()
    return [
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
                              "-postScript", "Disasm.java", "%x" % HOOK_SITE, "1"],
                             env=env, capture_output=True, text=True).stdout
    lines = [l.split("Disasm.java> ", 1)[1].replace(" (GhidraScript)", "").rstrip()
             for l in out.splitlines() if "Disasm.java> 1" in l]
    code = build()[0]
    with open(FIXTURE, "w") as f:
        f.write("# Ghidra (C166 module) disassembly of the feature patch, image base 0x100000 - the independent decode\n"
                "# feature_patch.py --test runs. Regenerate after any change: python3 -I feature_patch.py --ghidra-fixture\n"
                "# bytes 0x%06X: %s\n" % (CODE, code.hex()))
        f.write("\n".join(lines) + "\n")
    print("wrote %s (%d instructions)" % (FIXTURE, len(lines)))


def load_fixture():
    prog, want = {}, None
    for l in open(FIXTURE):
        m = re.match(r"# bytes 0x([0-9A-F]{6}): ([0-9a-f]+)", l)
        if m:
            want = bytes.fromhex(m.group(2))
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


def press(car, times, hold=10, gap=25):
    for _ in range(times):
        car.tick(hold, wot=1)
        car.tick(gap, wot=0)


def selftest():
    prog, want = load_fixture()
    code = build()[0]
    ok = True

    def check(c, t):
        nonlocal ok
        ok &= bool(c)
        print("[%s] %s" % ("+" if c else "-", t))

    check(want == code, "the assembled code equals the bytes Ghidra decoded (%d bytes)" % len(code))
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


def main():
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
               "output": os.path.abspath(a.out), "options": {"feature_switch": "pedal gesture, 3 presses, MIL answer"},
               "patches": patches}, open(js, "w"), indent=1)
    print("%s: program sectors vs input %s; stamps program %04X calibration %04X" %
          (a.out, [hex(s) for s in it.changed_sectors(img, base)], st[1][0], st[2][0]))
    for p in patches:
        print("  %-16s %4d B  %s" % (p["address"], p["bytes"], p["meaning"]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
