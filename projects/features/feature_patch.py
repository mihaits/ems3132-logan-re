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
--modes 4: --modes 3 plus the launch-rpm setting on the tachometer (5 presses; README "Launch rpm setting"): RAM
launch rpm 0xE5B6 read by the coil blocks, fuel limit 0xE5B8 read by fuel_cut_logic 0x129CB4 / 0x129CBE, CC23 / P8.7
tach drive with its ISR on vector 0x37.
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
FIXTURES = {2: os.path.join(HERE, "feature_ghidra.s"), 3: os.path.join(HERE, "feature3_ghidra.s"),
            4: os.path.join(HERE, "feature4_ghidra.s")}
# --modes 4 = --modes 3 plus the launch-rpm setting shown on the tachometer (README "Launch rpm setting")
SET, RPM_SET, FUEL_LIM, HALF, CAND, STAB, IDLE = 0xE5B5, 0xE5B6, 0xE5B8, 0xE5BA, 0xE5BC, 0xE5BD, 0xE5BE
SET_PRESSES = 5
RPM_MIN, RPM_STEP, RPM_STEPS = 2500, 100, 25      # 2500 .. 5000 rpm
PEDAL_REST, PEDAL_PER_STEP, PEDAL_HYST = 16, 6, 3 # E26E (throttle above learned closed, raw): rest below 16
HOLD_TICKS, SHOW_TICKS, IDLE_TICKS = 250, 250, 1250   # 2 s steady saves, 2 s shown afterwards, 10 s at rest leaves
TACH_K = 3750000                                  # T8 ticks (4 us) per half period x rpm: f = rpm / 30 Hz
T8, CC23, CCM5, CC23IC = 0xF052, 0xFE6E, 0xFF24, 0xF16E
CC23IC_ON = 0x52                                  # IE, ILVL 4, GLVL 2 (a pair no other source uses)
VEC_CC23, VEC_STOCK = 0x1102EC, bytes.fromhex("fa11ec02")      # vector 0x37: JMPS self (never enabled)
FUEL_SITES = ((0x129CB4, "42f44227", "cmp r4,cal 0x2742 -> cmp r4,0xE5B8"),
              (0x129CBE, "f2f44227", "mov r4,cal 0x2742 -> mov r4,0xE5B8"))
BO_P8 = 0xEA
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
CC = {"UC": 0x0, "EQ": 0x2, "NE": 0x3, "C": 0x8, "NC": 0x9, "ULE": 0xF, "UGT": 0xE}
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
    def jmpa(self, cc, t): self.emit(4, lambda pc: [0xEA, CC[cc] << 4, self.labels[t] & 0xFF, self.labels[t] >> 8 & 0xFF], "jmpa cc_%s,%s" % (cc, t))  # ea 00 5c 53
    def mov_mr(self, mem, n): self.emit(4, lambda pc: [0xF6, 0xF0 | n, mem & 0xFF, mem >> 8], "mov %04X,r%d" % (mem, n))
    def add_rm(self, n, mem): self.emit(4, lambda pc: [0x02, 0xF0 | n, mem & 0xFF, mem >> 8], "add r%d,%04X" % (n, mem))
    def add_mr(self, mem, n): self.emit(4, lambda pc: [0x04, 0xF0 | n, mem & 0xFF, mem >> 8], "add %04X,r%d" % (mem, n))
    def add_ri(self, n, v): self.emit(4, lambda pc: [0x06, 0xF0 | n, v & 0xFF, v >> 8], "add r%d,#%04X" % (n, v))
    def sub_ri(self, n, v): self.emit(4, lambda pc: [0x26, 0xF0 | n, v & 0xFF, v >> 8], "sub r%d,#%04X" % (n, v))
    def cmp_ri(self, n, v): self.emit(4, lambda pc: [0x46, 0xF0 | n, v & 0xFF, v >> 8], "cmp r%d,#%04X" % (n, v))
    def mulu(self, n, m): self.emit(2, lambda pc: [0x1B, n << 4 | m], "mulu r%d,r%d" % (n, m))        # 1b 52 @126e68
    def divu(self, n): self.emit(2, lambda pc: [0x5B, n << 4 | n], "divu r%d" % n)                    # 4b = signed div
    def divlu(self, n): self.emit(2, lambda pc: [0x7B, n << 4 | n], "divlu r%d" % n)                  # 7b 44 @126e54
    def mov_mi(self, mem, v):                     # via r5 is not needed: `mov reg,#data16` for SFRs (e6 06 03 00 @126e4c)
        self.emit(4, lambda pc: [0xE6, (mem - 0xFE00) // 2, v & 0xFF, v >> 8], "mov %04X,#%04X" % (mem, v))
    def extr1(self): self.emit(2, lambda pc: [0xD1, 0x80], "extr #1")                                  # d1 80 @116d4c
    def bfldl(self, reg, mask, val): self.emit(4, lambda pc: [0x0A, reg, mask, val], "bfldl %02X,#%02X,#%02X" % (reg, mask, val))  # 0a b6 3f 22
    def bfldh(self, reg, mask, val): self.emit(4, lambda pc: [0x1A, reg, val, mask], "bfldh %02X,#%02X,#%02X" % (reg, mask, val))  # 1a 92 08 07
    def calll(self, t): self.emit(4, lambda pc: [0xCA, 0x00, self.labels[t] & 0xFF, self.labels[t] >> 8 & 0xFF], "calla cc_UC,%s" % t)  # ca 00 e0 07 @1386
    def mov_ri4(self, n, v): self.emit(2, lambda pc: [0xE0, v << 4 | n], "mov r%d,#%d" % (n, v))       # e0 0c @1384
    def cmp_rr(self, n, m): self.emit(2, lambda pc: [0x40, n << 4 | m], "cmp r%d,r%d" % (n, m))
    def push(self, n): self.emit(2, lambda pc: [0xEC, 0xF0 | n], "push r%d" % n)
    def pop(self, n): self.emit(2, lambda pc: [0xFC, 0xF0 | n], "pop r%d" % n)
    def reti(self): self.emit(2, lambda pc: [0xFB, 0x88], "reti")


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
    if MODES == 4:
        a.movb_i4("RL4", 0); a.movb_mr(SET, "RL4")
        a.raw("d700 1000", "exts #0x10,#1"); a.raw("f2f4 e2a3", "mov r4,0xA3E2 (cal 0x23E2: launch rpm default)")
        a.mov_mr(RPM_SET, 4)
    a.movb_i8("RL4", 0xA5); a.movb_mr(MAGIC, "RL4")
    a.label("ready")
    if MODES == 4:
        a.mov_rm(4, RPM_SET)                            # fuel-cut limit: launch rpm (mode 0), + 100 in spark mode
        a.movb_rm("RL5", FEAT); a.cmpb_i3("RL5", 1); a.jmpr("NE", "flim")
        a.add_ri(4, 100)
        a.label("flim")
        a.mov_mr(FUEL_LIM, 4)
        a.movb_rm("RL4", SET); a.jmpr("EQ", "gesture")
        a.jmpa("UC", "setmode")
        a.label("gesture")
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
    if MODES == 4:
        a.cmpb_i8("RL4", SET_PRESSES); a.jmpr("NE", "notset")
        a.jmpa("UC", "enterset")
        a.label("notset")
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
    if MODES == 4:
        rpm_set_code(a)
    code, listing = a.assemble()
    return code, listing, a.labels


def rpm_set_code(a):
    """--modes 4: the launch-rpm setting (entered from the gesture with SET_PRESSES presses) and the CC23 ISR."""
    # ---- helpers
    a.label("div6")                                     # r4 = min(r4 / 6, 25)
    a.mov_mr(0xFE0E, 4); a.mov_ri(5, PEDAL_PER_STEP); a.divu(5); a.mov_rm(4, 0xFE0E)
    a.label("clamp")
    a.cmp_ri(4, RPM_STEPS); a.jmpr("ULE", "cl")
    a.mov_ri(4, RPM_STEPS)
    a.label("cl")
    a.ret()
    a.label("half")                                     # HALF = 3750000 / (2500 + 100 x CAND)
    a.movb_rm("RL4", CAND); a.movbz(4, "RL4"); a.mov_ri(5, RPM_STEP); a.mulu(4, 5); a.mov_rm(4, 0xFE0E)
    a.add_ri(4, RPM_MIN)
    a.mov_mi(0xFE0C, TACH_K >> 16); a.mov_mi(0xFE0E, TACH_K & 0xFFFF); a.divlu(4)
    a.mov_rm(4, 0xFE0E); a.mov_mr(HALF, 4)
    a.ret()
    a.label("enterset")
    a.mov_rm(4, RPM_SET); a.sub_ri(4, RPM_MIN); a.jmpr("NC", "es1")
    a.mov_ri4(4, 0)
    a.label("es1")
    a.mov_mr(0xFE0E, 4); a.mov_ri(5, RPM_STEP); a.divu(5); a.mov_rm(4, 0xFE0E)   # index = (rpm - 2500) / 100
    a.calll("clamp")
    a.movb_mr(CAND, "RL4")
    a.movb_i4("RL4", 1); a.movb_mr(SET, "RL4")
    a.movb_i4("RL4", 0); a.movb_mr(STAB, "RL4")
    a.mov_ri4(4, 0); a.mov_mr(IDLE, 4)
    a.calll("half")
    a.mov_rm(4, T8); a.add_rm(4, HALF); a.mov_mr(CC23, 4)                       # first edge one half period ahead
    a.extr1(); a.bfldl(0xB7, 0xFF, CC23IC_ON)                                    # CC23IC (ESFR 0xF16E)
    a.bfldh(0x92, 0xF0, 0xD0)                                                    # CCM5: CC23 compare mode 1 on T8
    a.jmpa("UC", "tail")
    # ---- set mode, every 8 ms
    a.label("setmode")
    a.mov_rm(4, 0xE444); a.jmpr("NE", "setexit")       # engine turning
    a.jnb(BO_FD6C, 7, "setexit")                        # ignition off
    a.movb_rm("RL4", SET); a.cmpb_i3("RL4", 2); a.jmpr("NE", "selecting")
    a.movb_rm("RL4", STAB); a.subb_i3("RL4", 1); a.movb_mr(STAB, "RL4")         # showing the saved value
    a.jmpr("EQ", "setexit")
    a.jmpa("UC", "tail")
    a.label("selecting")
    a.movb_rm("RL4", 0xE26E); a.movbz(4, "RL4")
    a.cmp_ri(4, PEDAL_REST); a.jmpr("NC", "pressed")
    a.mov_rm(5, IDLE); a.add_i3(5, 1); a.mov_mr(IDLE, 5)                        # at rest: count, keep the value
    a.cmp_ri(5, IDLE_TICKS); a.jmpr("NC", "setexit")
    a.movb_i4("RL5", 0); a.movb_mr(STAB, "RL5")
    a.jmpa("UC", "tail")
    a.label("pressed")
    a.mov_ri4(5, 0); a.mov_mr(IDLE, 5)
    a.sub_ri(4, PEDAL_REST); a.mov_rr(12, 4)            # r12 = pedal above rest
    a.add_ri(4, PEDAL_HYST); a.calll("div6"); a.movb_rm("RL5", CAND)
    a.movbz(13, "RL5"); a.cmp_rr(13, 4); a.jmpr("UGT", "move")                  # candidate above the upper band
    a.mov_rr(4, 12); a.sub_ri(4, PEDAL_HYST); a.jmpr("NC", "lo")
    a.mov_ri4(4, 0)
    a.label("lo")
    a.calll("div6"); a.cmp_rr(13, 4); a.jmpr("C", "move")                       # below the lower band
    a.movb_rm("RL4", STAB); a.addb_i3("RL4", 1); a.movb_mr(STAB, "RL4")        # same value: steady time
    a.cmpb_i8("RL4", HOLD_TICKS); a.jmpr("C", "settail")
    a.mov_rr(4, 13); a.mov_ri(5, RPM_STEP); a.mulu(4, 5); a.mov_rm(4, 0xFE0E)  # r13 = candidate (div6 uses r5)
    a.add_ri(4, RPM_MIN); a.mov_mr(RPM_SET, 4)                                   # saved: the launch rpm
    a.movb_i4("RL4", 2); a.movb_mr(SET, "RL4")
    a.movb_i8("RL4", SHOW_TICKS); a.movb_mr(STAB, "RL4")
    a.label("settail")
    a.jmpa("UC", "tail")
    a.label("move")
    a.mov_rr(4, 12); a.calll("div6"); a.movb_mr(CAND, "RL4")
    a.movb_i4("RL4", 0); a.movb_mr(STAB, "RL4")
    a.calll("half")
    a.jmpa("UC", "tail")
    a.label("setexit")
    a.bfldh(0x92, 0xF0, 0x00)                                                    # CC23 off
    a.extr1(); a.bfldl(0xB7, 0xFF, 0x00)                                         # CC23IC: IE and IR clear
    a.bclr(BO_P8, 7)                                                             # tach line low
    a.movb_i4("RL4", 0); a.movb_mr(SET, "RL4")
    a.jmpa("UC", "tail")
    # ---- CC23 interrupt: P8.7 toggled by the compare hardware; set the next edge
    a.label("isr")
    a.push(4); a.mov_rm(4, HALF); a.add_mr(CC23, 4); a.pop(4)
    a.reti()


def coil_block(coil):
    """--modes 3: the launch spark-cut block of one coil ISR with the mode check (skip only in mode 1)."""
    start, cmp_cc, cmp_state, bset, jmpa = COILS[coil]
    a = Asm(start)
    a.jnb(BO_FD50, 0, "done")                           # launch flag FD50.0 off -> normal spark
    a.movb_rm("RL0", FEAT); a.cmpb_i3("RL0", 1); a.jmpr("NE", "done")   # not spark mode -> normal spark
    if MODES == 4:
        a.raw("f2f0 b6e5", "mov r0,0xE5B6 (launch rpm, RAM)")
    else:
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
    if MODES >= 3:
        old = spark_blocks_two_step()
        for coil in "AB":
            coils.append((COILS[coil][0] - 0x100000, (old[coil],), coil_block(coil)[0],
                          "coil %s ISR spark-cut block: skip only in mode 1 (spark), mode byte 0xE5B1" % coil
                          + (", limit RAM 0xE5B6" if MODES == 4 else "")))
    if MODES == 4:
        isr = lab["isr"]
        coils.append((VEC_CC23 - 0x100000, (VEC_STOCK,), bytes([0xFA, isr >> 16 & 0xFF, isr & 0xFF, isr >> 8 & 0xFF]),
                      "vector 0x37 CC23INT: jmps ISR (tach drive edges)"))
        for site, old_h, what in FUEL_SITES:
            new = bytes.fromhex(old_h[:4] + "b8e5")
            coils.append((site - 0x100000, (bytes.fromhex(old_h),), new, "second (launch) fuel limit: " + what))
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
                             sum((["-postScript", "Disasm.java", "%x" % COILS[c][0], "14"] for c in "AB" if MODES >= 3), []) +
                             sum((["-postScript", "Disasm.java", "%x" % a, "1"] for a in
                                  ([VEC_CC23] + [x[0] for x in FUEL_SITES] if MODES == 4 else [])), []),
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
        extend_emu(self.e)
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


def extend_emu(e):
    """Forms emu_boot.py does not run (it is shared with the flasher self-test, so it stays unchanged): extr (Ghidra
    already prints the ESFR address), bfldl / bfldh, push / pop (a separate stack), reti (= ret)."""
    base, saved = e.step, []

    def step(mn, ops, npc, stack):
        args = [o.strip() for o in ops.split(",")] if ops else []
        if mn == "extr":
            return None
        if mn in ("bfldl", "bfldh"):
            a, m, d = int(args[0], 16), int(args[1].lstrip("#"), 16), int(args[2].lstrip("#"), 16)
            sh = 8 if mn == "bfldh" else 0
            e.w16(a, (e.r16(a) & ~(m << sh)) | (d & m) << sh)
            return None
        if mn == "push":
            saved.append(e.gpr(int(args[0][1:])))
            return None
        if mn == "pop":
            e.sgpr(int(args[0][1:]), saved.pop())
            return None
        if mn == "reti":
            return stack.pop()
        return base(mn, ops, npc, stack)
    e.step = step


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
    if MODES == 4:
        return selftest3(prog, check) and selftest4(prog, check) and ok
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


def selftest4(prog, check):
    """--modes 4: the launch-rpm setting, the tach drive (CC23 + ISR) and the RAM limits read by the coil blocks and
    the fuel-cut code."""
    car = Car(prog)
    e = car.e
    res = []

    def chk(c, t):
        res.append(bool(c)); check(c, t)
    e.w16(0x8000 + 0x23E2 + 0x100000 - 0x100000, 0)          # (cal lives in the image; Car wrote SPARK_LIMIT there)
    e.mem[0x108000 + 0x23E2:0x108000 + 0x23E4] = (3500).to_bytes(2, "little")
    car.tick(1, key=1, wot=0, rpm=0)
    chk(e.r16(RPM_SET) == 3500 and e.r16(FUEL_LIM) == 3500 and e.r8(SET) == 0,
        "power-up: launch rpm = cal 0x23E2 (3500), fuel limit 3500 in mode 0, set mode off")

    def ccm():
        return e.r16(CCM5) >> 12 & 0xF

    def setpedal(raw, n):
        e.w8(0xE26E, raw)
        car.tick(n, wot=1 if raw > 158 else 0)
    press(car, 5)
    car.tick(WINDOW + 5, wot=0)
    half = e.r16(HALF)
    chk(e.r8(SET) == 1 and e.r8(CAND) == 10 and half == round(TACH_K / 3500) // 1 and ccm() == 0xD and
        e.r16(CC23IC) & 0xFF == CC23IC_ON, "5 presses: set mode, tach shows 3500 (HALF %d = %d Hz), CC23 compare mode 1 "
        "on T8, CC23IC 0x%02X" % (half, round(250000 / half / 2), e.r16(CC23IC) & 0xFF))
    cc = e.r16(CC23)
    e.call(build()[2]["isr"])
    chk(e.r16(CC23) == (cc + half) & 0xFFFF and e.gpr(4) == e.gpr(4), "CC23 ISR: next edge one half period later")
    # pedal to 4000: index 15 -> pedal above rest 90..95
    setpedal(16 + 92, 1)
    chk(e.r8(CAND) == 15 and e.r16(HALF) == TACH_K // 4000 and e.r8(SET) == 1,
        "pedal at 4000: tach follows (HALF %d)" % e.r16(HALF))
    setpedal(16 + 92 + 3, 100); setpedal(16 + 92 - 3, 100)
    chk(e.r8(CAND) == 15, "pedal wobble of +-3 counts keeps 4000 (hysteresis)")
    setpedal(16 + 92, HOLD_TICKS - 200 + 5)
    chk(e.r8(SET) == 2 and e.r16(RPM_SET) == 4000, "held 2 s: saved, launch rpm 4000")
    setpedal(0, SHOW_TICKS + 2)
    chk(e.r8(SET) == 0 and ccm() == 0 and e.r16(CC23IC) & 0xFF == 0 and not e.r16(0xFFD4) >> 7 & 1,
        "2 s later: tach off (CC23 disabled, CC23IC 0, P8.7 low)")
    car.tick(1, wot=0)
    chk(e.r16(FUEL_LIM) == 4000, "fuel limit follows: 4000 in mode 0")
    press(car, 3); car.tick(WINDOW + 5, wot=0)
    chk(e.r8(FEAT) == 1 and e.r16(FUEL_LIM) == 4100, "mode 1 spark: spark limit 4000, fuel backstop 4100")
    for coil in "AB":
        a, _ = car.coil(coil, 1, 4000); b, _ = car.coil(coil, 1, 4001)
        chk(a == "spark" and b == "SKIP", "coil %s reads the RAM limit: 4000 spark, 4001 skip" % coil)
    # rest timeout and engine start
    press(car, 5); car.tick(WINDOW + 5, wot=0)
    setpedal(16 + 6 * 20, 50)                                # moves to 4500, not held long enough
    setpedal(0, IDLE_TICKS + 2)
    chk(e.r8(SET) == 0 and e.r16(RPM_SET) == 4000, "10 s at rest: leaves without saving (still 4000)")
    press(car, 5); car.tick(WINDOW + 5, wot=0)
    setpedal(185, 10)
    chk(e.r8(CAND) == RPM_STEPS, "pedal floored: 5000 (top of the range)")
    car.tick(1, wot=0, rpm=300)
    chk(e.r8(SET) == 0 and ccm() == 0 and e.r16(RPM_SET) == 4000, "engine cranking: set mode left at once, unchanged")
    car.tick(1, wot=0, rpm=0)
    e.w8(MAGIC, 0)
    car.tick(1)
    chk(e.r16(RPM_SET) == 3500, "next ignition-on (RAM magic lost): back to the calibration default 3500")
    for site, old_h, _ in FUEL_SITES:
        new = [n for o, _, n, _ in patch_bytes() if o == site - 0x100000][0]
        chk(prog[site][1].endswith("0xe5b8"), "0x%06X decodes to `%s %s`" % (site, prog[site][0], prog[site][1]))
    chk(prog[VEC_CC23] == ("jmps", "0x%x" % build()[2]["isr"]), "vector 0x37 -> ISR 0x%06X" % build()[2]["isr"])
    print("ALL PASS" if all(res) else "FAILED")
    return all(res)


def main():
    global MODES
    if "--modes" in sys.argv:
        MODES = int(sys.argv[sys.argv.index("--modes") + 1])
        assert MODES in (2, 3, 4)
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
    ap.add_argument("--modes", type=int, choices=(2, 3, 4), default=2, help="2: two-step on/off; 3: fuel -> spark -> off "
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
