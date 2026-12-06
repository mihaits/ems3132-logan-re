# Nitrous: what the car's firmware means for the plan (design only)

Target: the car's ECU = **E2 program code S110140011A + calibration 8200483739** (`../dumper_flasher/CAR_VS_E2.md`).
Addresses are E2 (`../../re/e2/`); values are the car's, read from the K-line dump (cal 0x005E-0x2DFF, program
0x1104F0-0x13FFFF), or marked "not read". Details and evidence: [PATCH_RETARD.md](PATCH_RETARD.md); the E3→E2
mapping is its §7.

1. **Retard patch point: 0x12B954-0x12B969**, 22 bytes inside `ign_final_advance` 0x12B8B4 (high). The original
   bytes implement the cal 0x0353 fixed-advance override, dead in the car (cal 0x0353 = 0x00, read), so they can be
   replaced in place. At that point r9 = each cylinder's advance after knock retard, before the 0..255 clamp, in
   crank, run and idle modes. N lives in spare **cal 0x0D1F** (0 in the car; read only when cal 0x0350 bits 4/3/2
   are set, cal 0x0350 = 0x00), loaded by `movbz r4,0x0D1F` = `C2 F4 1F 0D`. The retard shows up in OBD PID 0x0E and
   in LID 0xA4 byte 15 `adv` (E0FB, logger `--ver e2`). Variants: PATCH_RETARD.md §2; build:
   [build_nitrous.py](build_nitrous.py).
2. **Keep cal 0x0353 = 0**: bit 0 is also read by `fan_output` 0x126330, `ign_run_state_reset` 0x129642,
   `engine_run_gate` 0x1296FC and the MIL gate 0x12FDEE (high).
3. **Arming input** (`../../re/e2/subsys/sensors_idle_ac.md` §1-§2, `../../re/e2/questions/q_io.md` §4):
   (a) **pin 18 / ADC ch10 = 0xF984** (not E3's 0xF9A0, which in this code is a timer snapshot), read directly by
   the patch (variant B); stock A/C code sees the override voltage only once the A/C has been on since key-on
   (compressor cut, fan stage 3, no MIL: fault 0x13 is not forwarded to OBD); (b) **P2.7**, debounced FDB6.7 (no
   reader; option cal 0x0340 bit 5 = 0 in the car), clean **if** a connector pin is wired to it (continuity check);
   (c) unused ADC ch14 0xF97C / ch15 0xF97A (same caveat); (d) P2.4: no reader in this code, pin mode unknown (low).
   Never FD50.0 / FD50.8 / FD26.6.
4. **Fuel**: the fuel-cut rev limiter is 6000 rpm (cal 0x2744, = E2, read). Full-load lambda curve cal 0x15AE:
   the car has 128 at 600-3200 rpm (E2 150), identical to E2 from 3500 rpm (166/171/197/208/245/245/255).
   **The low-rpm change has no effect:** `lam_calc_ol_target` 0x13062A uses the curve only where it exceeds
   cal 0x1555 = 153, and at full throttle (FD6C.6) raises the target to at least cal 0x1558 = 187 (both = E2, read),
   so 128 and 150 give the same target (high, code). The wet kit brings its own fuel; levers if needed: curve
   cal 0x15AE above 3500 rpm and the WOT floor cal 0x1558 (`../../re/e2/subsys/fuel.md`). Map cal 0x086F (E0BE) is
   a fuel factor (`fuel_calc_base` 0x13A586), not a spark map.
5. **Spark baseline**: the car's base map cal 0x039C is +0..+7.1° (mean +3.7°) more advanced than E2's at load
   224-255 in 3200-5300 rpm. Re-derived start values: N 14 (25 hp), N 16 (35 hp), N 19-20 (50 hp)
   (PATCH_RETARD.md §5). If FD26.6 is set (ch12 input, enabled in the car) the base map is cal 0x0504, mostly less
   advanced: the same N then errs on the safe side.
6. **Knock** (car = E2 calibration): dynamic retard up to 11.25°, plus the **adaptive retard, on in the car**
   (cal 0x0338 bit 0), up to 4.5° / 7.1° and stored in NV RAM: up to 18.4° per cylinder. Lock-out to a fixed 5.25°
   (cal 0x034F) after heavy knock in the high-load zone. E3's octane adaptation does not exist in this code. Watch
   `adv` (LID 0xA4) and `knock_adapt_max` (LID 0xA9 byte 13, E12B) in the logger.
7. **Checksums**: start gate cal 0x7FF2 ∈ 0xF0..0xFE only (not read; the car starts). The background CRC check sets
   faults 0x37 (program stamp 0x110010) and 0x36 (calibration descriptor cal 0x7FE0, CRC over 0x10805E-0x10FFCF)
   for stale stamps: **no MIL, no P-code** (high), but FD98.1/.2, FDE2.1/.2 and FD70.5 are set; the immobilizer
   side is not analysed. Recompute both stamps (CRC-16/A001; init words 0x110070 and cal 0x005A). Both stamps and
   parts of both ranges are **not read** yet, so a flashable image needs a complete read first. No hardware-variant
   override of fault 0x36 in this code (E3 only).
8. **Before any patch**: complete read of the car's ECU, build from it with `build_nitrous.py`, disassemble and check
   the bytes, bench-test on a spare ECU with the E2 code, keep the car's full read. Nothing has been flashed from this
   work.
