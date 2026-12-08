# Timing-retard patch design — the car (E2 code + calibration 8200483739), analysis only, nothing flashed

Target: the owner's ECU, **E2 program code S110140011A** (byte-identical to `firmware/extracted/logan16_S110140011A_E2_full.bin`
in the whole read window) **with calibration 8200483739**. "Car" values are read from
`../dumper_flasher/dumps/car_8200483739.bin`; the read window is cal 0x005E-0x2DFF and program 0x1104F0-0x13FFFF,
anything else is marked **not read**. Sources: `../../re/e2/subsys/ignition.md` §1, §2.1, §2.3, §2.5;
`../../re/e2/subsys/sensors_idle_ac.md` §1, §2, §4.3; `../../re/e2/ERRATA.md`; `../../re/e3/subsys/diag_comm_boot.md`
§4.2 (E2 column); `../dumper_flasher/CAR_VS_E2.md`. The E3 version of this design and why parts of it do not port:
§7. Build script: [build_nitrous.py](build_nitrous.py).

## 1. Patch point

In `ign_final_advance` 0x12B8B4 (task 0x13866A), inside the per-cylinder loop, r9 holds the advance of one
cylinder: E380 (mode/correction sum of 0x12BAA0), minus the knock retard E12C[cyl] in run mode (`sub r9,r4` at
0x12B952). The 22 bytes 0x12B954-0x12B969 then implement the cal 0x0353 fixed-advance override (bits 0 and 1:
r9 = MAP byte E26F); 0x12B96A starts the 0..255 clamp, 0x12B982 stores E0FB[cyl]. The override is dead in the car's
calibration, so the bytes can be replaced in place without a trampoline; no jump elsewhere in the function targets
0x12B956-0x12B969 (the loop's jumps go to 0x12B954 and 0x12B96A, both kept).

| Item | Car (E2 code + cal 8200483739) | Conf / how verified |
| --- | --- | --- |
| Function | `ign_final_advance` 0x12B8B4 | high: `q.py --ver e2 fn 12b8b4 asm` |
| Patch range | **0x12B954-0x12B969** (file 0x2B954, 22 bytes) | high: disassembly |
| Original bytes | `c2 f4 53 03 68 41 2d 07 c2 f4 53 03 68 42 2d 03 f3 f8 6f e2 c0 89` | high: equal in the E2 image and the car dump (all 22 bytes read) |
| Original meaning | if cal 0x0353 bit 0 and bit 1: r9 = E26F | high |
| Jump target after the patch | 0x12B96A `cmp r9,#0xff` (`46 f9 ff 00`) | high |
| Per-cylinder output | E0FB..E0FE; E100 = next cylinder's value (OBD PID 0x0E, torque model E101..E106) | high (ignition.md §2.3) |
| cal 0x0353 in the car | **0x00** (read) | high |
| Spare cal for N | **cal 0x0D1F** (0x0D1F..0x0D22 all 0 in the car, read). Only reader: 0x12B934 `movb RL5,[r4+#0xd1f]`, reached only when cal 0x0350 bits 4, 3 and 2 are set; cal 0x0350 = **0x00** in the car (read). No other reference in the decompiled code (`q.py --ver e2 grep`, xref) | high |
| `movbz r4,<N>` | **`C2 F4 1F 0D`** (same form as `movbz r4,0x353` = `c2 f4 53 03`, DPP0 = calibration page) | high |
| Alt-map / mode flags not to use as arm bit | FD50.0 (map 0x07BB + 2nd rev limit), FD50.8 / FD50.9 (alt maps 0x0450/0x05B8, 0x0923), FD26.6 (map 0x0504) | high (ignition.md §2.1) |

**Keep cal 0x0353 = 0.** The patch removes the reader of bits 0+1 in `ign_final_advance`, but in the E2 code bit 0
(and bit 2) are also read by four other functions (xref cal 0x108353):

| Reader | Bits | Effect when set |
| --- | --- | --- |
| `fan_output` 0x126330 | 0 | skips `lamp_coolant_output` 0x126372 |
| `ign_run_state_reset` 0x129642 | 0 | FD60.9 / FD60.8 handling |
| `engine_run_gate` 0x1296FC | 0, 2 | FD22.4 from FD06.10; FD22.7 from FDCA.12 |
| `aux_output_fdb4_9_gate` 0x12FDEE | 0 | skips the MIL lamp driver 0x12FE4A |

(high: disassembly). Do not use cal 0x0353 as an enable byte.

## 2. Patch variants (all fit in the 22 bytes, jump target 0x12B96A)

Every encoding below was checked against an instruction of the same form in the E2 image: `jnb 0xffc0.6`
0x13B9A8 `9a e0 31 60`, `jnb 0xffc0.7` 0x1177E0 `9a e0 02 70`, `mov r13,0xf984` 0x120CDC `f2 fd 84 f9`,
`and r13,#0x3ff` 0x120CE0 `66 fd ff 03`, `cmp r9,#0xff` 0x12B96A `46 f9 ff 00`, `jmpr cc_C` 0x12B8D4 `8d 24`,
`jmpr cc_UC` 0x12B974 `0d 05`, `sub r9,r4` 0x12B952 `20 94` (high). `build_nitrous.py` assembles exactly these and
asserts that every jump lands on 0x12B96A. Still disassemble the final image before any use.

**Variant A — digital arm bit:**
```
12b954: 9A QQ 09 q0     jnb  <armed bit>, 0x12b96a   ; QQ = bit-addressable word, q = bit number
12b958: C2 F4 1F 0D     movbz r4, 0x0D1F             ; N steps of 0.375 deg (cal 0x0D1F)
12b95c: 20 94           sub  r9, r4
12b95e: 0D 05           jmpr cc_UC, 0x12b96a
12b960: CC 00 x5        nop (10 bytes)
```
P2.7 debounced (FDB6.7, inverted, retard while the pin is pulled low): `9A 5B 09 70`. P2.7 raw (0xFFC0.7, retard
while high): `9A E0 09 70`. Use `8A` (jb) instead of `9A` to invert the polarity. Bit offsets: RAM 0xFD00-0xFDFE →
(addr − 0xFD00)/2; SFR 0xFF00-0xFFDE → 0x80 + (addr − 0xFF00)/2 (P2 = 0xFFC0 → 0xE0).

**Variant B — pin 18 voltage read directly:**
```
12b954: F2 F4 84 F9     mov  r4, 0xF984              ; ADC ch10 (pin 18, A/C pressure) scan slot
12b958: 66 F4 FF 03     and  r4, #0x03FF             ; 10-bit result (bits 12-15 hold the channel number)
12b95c: 46 F4 TT TT     cmp  r4, #T                  ; T = 0x0347 = 4.10 V (T = V/5 * 1023)
12b960: 8D 04           jmpr cc_ULT, 0x12b96a        ; below threshold: no retard
12b962: C2 F4 1F 0D     movbz r4, 0x0D1F
12b966: 20 94           sub  r9, r4
12b968: CC 00           nop
```
**ch10 is 0xF984 in the car's code, not E3's 0xF9A0.** ADC channel n is at 0xF998 − 2n (PEC scan restarted every
1 ms tick by `isr_cc26_tick_1ms` 0x11614C); 0xF9A0 in the E2 code is a T1 snapshot written by the same ISR, so the
E3 bytes would compare a timer value (high: `sensors_idle_ac.md` §1.1, `ac_pressure_read` 0x120CCA reads
`0xF984 & 0x3FF`). Spare channels: ch14 0xF97C, ch15 0xF97A (no reader, high). The patch runs once per cylinder per
call of 0x12B8B4; the stock A/C code (`ac_pressure_read` 0x120CCA) stays untouched.

**Effect (both variants):** E0FB..E0FE and E100 (OBD PID 0x0E; LID 0xA4 byte 15 `adv`) drop by N while armed; the
clamp floors at raw 0 (−23°). The patch acts in every ignition mode (crank / run / idle); knock retard is
subtracted on top, in run mode only (0x12B93E-0x12B952). E100 also feeds the torque/efficiency history E101..E106
(read by 0x135C52), which sees the retard as lost spark efficiency (med). N is chosen in §5.

## 3. Arming input options (E2 code, car calibration)

| Option | Facts (E2 code; car values read) | Patch | Verdict |
| --- | --- | --- | --- |
| **Pin 18 / ADC ch10 (0xF984)**, relay to a fixed 4.3-4.5 V | Stock code reads ch10 only once the A/C has been on since key-on: cal 0x0342 bit 1 = 1 (car 0x72, read) and FDD2.0 (`ac_pressure_read` 0x120CCA, high). Fault id 0x13 below 0.15 V / above 4.75 V (cal 0x2524/0x2526 = 1966/62258 ×1/64, car = E2, read) through `dtc2_set_clear_fault` 0x12A1A4; its OBD forwarding entry prog 0x111100[0x13] = 0xFF in the E2 image and the car dump, so no P-code and no MIL (high). Compressor cut ≥ 3.86 V (cal 0x24EA = 280), fan stages 1.63 / 2.94 / 3.20 V (cal 0x2512/0x2514/0x2516 = 110/210/230), all = E2 in the car (read) | Variant B, T = 4.10 V | **recommended**: no unknown wiring (pin 18 = AN10: confirm by continuity, med). Side effect only if the A/C was used since key-on: compressor cut, fan stage 3, A/C idle-up flag FD6C.13 (sensors_idle_ac.md §2.6, med) |
| **P2.7** (debounced **FDB6.7**, inverted; mask 0x3A8 in `io_debounce_p2_inputs` 0x117F58) | CC7 capture input of the alternative A/C PWM request, used only with cal 0x0340 bit 5 = 1; car cal 0x0340 = 0x02 (read) → unused. FDB6.7 has no reader (bit-level search of the E2 disassembly: readers of FDB6 use bits 3, 5, 8, 9 only); the raw pin is read only by `isr_cc7_pwm_capture` 0x11778C | Variant A, `9A 5B 09 70` (FDB6.7) or `9A E0 09 70` (P2.7 raw) | good if a connector pin is wired to P2.7 — **unknown** (continuity check). Med (ERRATA row "P2.7") |
| ADC ch14 / ch15 (0xF97C / 0xF97A) | never read (high) | Variant B with 0xF97C / 0xF97A (`--arm adc14/adc15`) | only if a connector pin exists (unknown) |
| P2.4 | no reader of FFC0.4 in the E2 code, not in the debounce mask (FDB6.4 never written); a CC4 capture ISR 0x116C6A exists (`q_io.md` §4, low). The E3 consumer `vss_aux_plausibility` 0x13D20A does not exist in this code (its E2 counterpart 0x13C530 reads no P2 pin) | Variant A, `9A E0 09 40` (raw) | possible, low: pin mode and connector pin unknown |
| P2.5 / P2.8 / ADC ch12 | drive FD6C.1 (FD50.0 gate, 2nd rev limit), FD6C.3, FD26.6 (base map 0x0504) | — | avoid |
| Flag words FD50.0 / FD50.8 / FD26.6 | alternative spark/fuel maps, knock-learn freeze, 2nd rev limit | — | never |

## 4. Checksums — does a patch raise a fault or the MIL?

The boot block's background checker `cks_bg_verify_step` 0x2810 runs from the application's idle loop, started once
per key-on by `dtc2_cycle_maturation` 0x12A060 (fc78 = 0x1000 at 0x12A08C). Three chained CRC-16/A001 checks:

| Check | Range | Stamp | Init | Fault id | In the car dump | Touched |
| --- | --- | --- | --- | --- | --- | --- |
| Boot | 0x0000-0x36BD | 0x3EF4 (E2 0x2716) | word 0x3FE6 "A0" | 0x38 | **not read** | no |
| Program | 0x110210-0x13FFFF (segment table 0x110012: 3 ranges, the 2nd ends 0x12FFFF) | **0x110010** (E2 0x2FBA) | word 0x110070 "F0" = 0x3046 | **0x37** | stamp, init word, segment table **not read** (header 0x11000E-0x1104EF); program body read, = E2 | **yes** |
| Calibration | 0x10805E-0x10FFCF | **descriptor cal 0x7FE0** = {CRC, 1, 0x10805E, 0x10FFCF} (E2 CRC 0xF5FF) | cal word 0x005A (E2 0x3046) | **0x36** | descriptor, init word and cal 0x2E00-0x7FCF **not read** | **yes** (N at cal 0x0D1F) |

Verified on the E2 image: program CRC 0x2FBA and calibration CRC 0xF5FF recomputed = stored (high). Pointer table
0x11043A.. = {0x110010, 0x110070, 0x003FE6, …, 0x10FFE0, 0x10805A} (E2 image; not read in the car). The car's own
calibration stamp is unknown until a complete read; on the reconstructed image it does not verify (E2 tail with the
car's head). `build_nitrous.py` therefore refuses to make a flashable image from anything but a complete,
stamp-consistent read.

**What a patched image with stale stamps does (E2 code):**

| Consequence | Evidence | Conf |
| --- | --- | --- |
| Start-up is **not** blocked; only cal 0x7FF2 ∈ 0xF0..0xFE gates the application (E2 0xF0; car **not read**, but the car starts) | `boot_check_programmed` 0x2C54 (same in E2/E3) | high |
| The report call-back 0x12A5C2 (misnamed `tps_selftest_debounce`) posts fault 0x37 (program) and 0x36 (calibration) through `dtc2_set_clear_fault_simple` 0x12A2DE: pending FD98.1 / FD98.2, latch FDE2.1 / FDE2.2 (table prog 0x112132 → byte 4, masks prog 0x11216E = 2 / 4), plus FD24.0 / FD24.1; ids 0x36-0x38 are excluded from the freeze frame | decompiled 0x12A5C2, 0x12A2DE; tables in the car dump | high |
| No hardware-variant override: E3's "fault 0x36 ignored on variant B (FD56.2)" is E3-only (fdiff 0x12A1C8), so fault 0x36 is always reported in the car | `fdiff.py 12a1c8` | high |
| **No OBD P-code and no MIL request.** 0x12A2DE does not call `dtc_report_fault` 0x13462E; the forwarding table prog 0x111100 holds 0xFF for 0x36/0x37/0x38 (car dump, read). `dtc_update_mil` 0x134820 builds the MIL request FD3E.8 from the OBD pending words and the mask cal 0x295C (+ cal 0x0342 bit 5 with FD6C.9) | code + table bytes | high |
| The car's MIL driver is **enabled** (cal 0x033E bit 6 = 1, E2 0) and its MIL mask cal 0x295C covers nearly every OBD fault (CAR_VS_E2.md). This changes nothing for 0x36/0x37 (never forwarded to OBD) | car cal bytes | high |
| `dtc2_status_rollup` 0x12A3E4 sets **FD70.5** (`diag_lamp_status`, E3 FD6C.5) while any of FD98.0-4 / FD96.0-2 is set. Non-immobilizer readers of FD70 use bits 9-14 only (fan, coolant lamp, pump relay, Mode 01 MIL bit 10, MIL driver); FD24.0/.1 have no reader outside the CRC code. Immobilizer functions also read FD70 (bit 0x10 telltale, 0x100 blink; `re/e2/subsys/immo_full.md`); they were **not** examined for this patch | xref FD70 + bit-level disassembly search | high (no MIL) / **open** (immobilizer side) |
| Visible to a tester: LID 0xA0 byte 6 (FD70 low byte), LID 0x92 bytes 14/15 (FDE2, FD98); boot routine `31 82` reports program / calibration bad; Mode 09 CVN (= calibration CRC accumulator 0xFC7E) changes with any calibration change, even with a correct stamp | `re/e2/questions/q_kwp_app.md` (LID 0xA0, 0x92); ERRATA rows 46, 120 | med (byte positions) / high |

**Answer:** stale stamps light no MIL and store no P-code (high), but set self-test faults 0x37 and 0x36 and FD70.5
every key-on; the immobilizer side is not analysed. **Recommendation:** recompute both stamps (what
`build_nitrous.py` does): program word 0x110010 over 0x110210-0x13FFFF with init word 0x110070, and the first word of
the descriptor at cal 0x7FE0 over 0x10805E-0x10FFCF with init cal word 0x005A, both CRC-16/A001 — **from a complete
read of the car**, because both ranges include bytes not yet read. Check on the bench that LID 0xA0 byte 6 bit 5
and LID 0x92 bytes 14/15 bits 1-2 stay clear a minute after key-on. What the flashing tool expects is separate
(`../dumper_flasher/TOOLING_FEASIBILITY.md` §3).

## 5. Knock, spark baseline and retard sizing (the car's calibration)

**Knock (E2 code; all knock calibration in the car = E2, read):**
- Dynamic retard E140[cyl]: step from tables cal 0x135A (load < 193: 3..13 raw) / 0x13AB (≥ 193: 3..18 raw =
  up to 6.75° per event), cap cal 0x141A = 30 raw = **11.25°**, recovery cal 0x12CC = 2 raw (0.75°) per step.
  High-load zone FD2C.F: load E26B > cal 0x1406 (255 below RPM row 6, 161 from 1600 rpm up).
- **Adaptive retard is on in the car** (cal 0x0338 bit 0 = 1, car 0xC5): each knock in the high-load zone adds 3
  raw to E7F4..E7F7 (backed-up NV RAM: it survives key-off), cap cal 0x1426 = 12 (4.5°) or cal 0x1424 = 19 (7.1°)
  when ≥ 2 cylinders have learned values. Applied E12C = E140 + adaptive (saturating add, no other cap): up to
  **18.4°** per cylinder. The learned maximum E12B is LID 0xA9 byte 13 (`knock_adapt_max`) and also enriches the
  open-loop target above 3008 rpm (cal 0x15D6 = 90 × E12B, `lam_calc_ol_target` 0x13062A, med).
- **Lock-out:** knock with E140 ≥ cal 0x1428 = 27 (10.1°) in the high-load zone sets the cylinder in E148: its
  dynamic and adaptive retard are replaced by fixed **cal 0x034F = 14 raw (5.25°)** until reset. Under nitrous this
  can *reduce* the retard of a knocking cylinder — size N so that the engine does not rely on knock control.
- E3's knock (octane) adaptation (cal 0x0137, LID 0xAA byte 12) does not exist in this code (high: absent from
  the E2 image; the logger marks F78E absent for `--ver e2`).

**Spark baseline.** deg BTDC = 0.375·raw − 23 (ignition.md §1; zero point ±1°, timing light). The live base map
is cal 0x039C (20 rpm × 9 load, axes cal 0x2550 / prog 0x5ADB), all 180 bytes read. At load ≤ 96 it equals E2;
at load ≥ 128 the car is more advanced. Full-load columns in and around the 3000-5500 rpm spray window:

| rpm | car load 224 / 255 (°) | E2 224 / 255 (°) | car − E2 (°) | car − 6.0° (N 16) at 224 / 255 |
| --- | --- | --- | --- | --- |
| 2900 | 23.5 / 17.1 | 17.5 / 10.4 | +6.0 / +6.8 | 17.5 / 11.1 |
| 3200 | 20.9 / 18.6 | 17.9 / 13.0 | +3.0 / +5.6 | 14.9 / 12.6 |
| 3500 | 20.1 / 17.9 | 16.4 / 14.9 | +3.8 / +3.0 | 14.1 / 11.9 |
| 3900 | 19.4 / 20.1 | 14.5 / 16.0 | +4.9 / +4.1 | 13.4 / 14.1 |
| 4200 | 19.0 / 17.9 | 16.4 / 17.1 | +2.6 / +0.8 | 13.0 / 11.9 |
| 4450 | 20.9 / 19.0 | 19.0 / 19.0 | +1.9 / 0.0 | 14.9 / 13.0 |
| 4900 | 25.4 / 26.5 | 21.6 / 20.5 | +3.8 / +6.0 | 19.4 / 20.5 |
| 5301 | 26.9 / 26.9 | 21.6 / 19.8 | +5.2 / +7.1 | 20.9 / 20.9 |
| 6001 | 32.5 / 31.4 | 29.1 / 27.6 | +3.4 / +3.8 | 26.5 / 25.4 |

Excess over E2 in 3200-5301 rpm at load 224/255: **0..+7.1°, mean +3.7°** (high: computed from the dump). It is
largest at 2900, 4900 and 5300 rpm and near zero at 4200-4450 rpm, so a single N cannot track it.

**Retard sizing (re-derived for the car; design judgement, med):**

| Shot | Rule of thumb on the car's own map | Plus the mean excess over E2 (+3.7°) | **Start value** |
| --- | --- | --- | --- |
| 25 hp | 1.5° (N 4) | 5.2° | **N 14 = 5.25°** |
| 35 hp | 2° (N 5-6) | 5.7° | **N 16 = 6.0°** (script default) |
| 50 hp | 3-4° (N 8-11) | 6.7-7.7° | **N 19-20 = 7.1-7.5°**, not below N 11 (4.1°) |

Reasoning: the original plan's 2° / 3-4° were sized against a stock map assumed to be E2-like; the car's map runs
on average 3.7° more under full load (probably calibrated for 95 RON, CAR_VS_E2.md), so the margin to knock under
nitrous is smaller by about that much. Start with the conservative column and step N down only while
`knock_adapt_max` (LID 0xA9 byte 13) stays 0, `adv` (LID 0xA4 byte 15) shows exactly N·0.375° less while armed, and
the plugs are clean. With N 16, 4900-5300 rpm still run up to 3.1° more than "E2 − 2°", and 4200-4450 rpm 3.2-4.0° less
(safe side, hotter exhaust). If the high-rpm cells matter, a calibration-only trim of map cal 0x039C at
4900-5301 rpm, load 224-255, back towards E2's values (−3..−7°) removes the peak for every WOT pull, armed or not.

**FD26.6 / map 0x0504.** The car enables the ch12 map switch (cal 0x0338 bit 2 = 1, same as E2): while FD26.6 is
set the base map is cal 0x0504 (car = E2, read), which at full load in 3200-5300 rpm is up to 7.5° *less* advanced
than the car's 0x039C (e.g. 3500 rpm: 15.6 / 12.2° vs 20.1 / 17.9°), except 4200-4450 rpm at load 224 (up to 1.1°
more). The input behind ch12 (2.25 V threshold) is
unknown. If FD26.6 is set on the car, the N above errs on the safe side. Check with the logger: logged base advance
against both maps at a steady full-load point (med).

**Not a spark map: cal 0x086F.** CAR_VS_E2.md lists 0x086F (output E0BE) as a second spark map 0.8-8.6° lower in the
car. In the E2 code E0BE is read only by `fuel_calc_base` 0x13A586 (E54C = q·(256 + 2·E0BE)/256) and
`diag_model_load` 0x133E1E (xref, high); it does not reach the spark path. It plays no part in retard sizing.

## 6. Alternatives

- Run-mode only, base map only: before the clamp at 0x1270D4 in `ign_base_advance_calc` 0x126F76. Does not cover
  idle/crank and changes E0BF, which also feeds the torque model. Less clean.
- N as an immediate instead of cal 0x0D1F (`sub r9,#N`, 4 bytes): the calibration stays untouched and only the
  program stamp changes, but N then needs a code rebuild. Not used; the calibration CRC has to be handled for any
  calibration tuning anyway.
- No patch: a permanent 2-4° WOT retard above 3000 rpm in base map **cal 0x039C** — calibration only, but it changes
  the calibration CRC (fault 0x36 unless the descriptor at cal 0x7FE0 is updated from a complete read).

## 7. E3 → car (E2) mapping used for this port

"E3" is the earlier target (S110140023A, cal 8201010375). How each item was verified in the E2 code:
fdiff = `python3 -I re/tools/fdiff.py <e3>`; asm = `q.py --ver e2 fn <e2> asm`; dump = byte read in the car dump.

| Item | E3 | **Car (E2)** | Conf | Verified by |
| --- | --- | --- | --- | --- |
| `ign_final_advance` | 0x12B4BE | **0x12B8B4** | high | fdiff: identical after address translation |
| Patch range | 0x12B55E-0x12B573 | **0x12B954-0x12B969** | high | asm; 22 bytes equal in E2 image and car dump |
| Knock subtract `sub r9,r4` / clamp | 0x12B55C / 0x12B574 | **0x12B952 / 0x12B96A** | high | asm |
| Override option byte | cal 0x0150 | **cal 0x0353** (car 0x00) | high | asm 0x12B954; dump |
| Final-mode option byte | cal 0x014D | **cal 0x0350** (car 0x00) | high | asm 0x12B8BE; dump |
| Spare N byte | cal 0x0B1C..0x0B1F | **cal 0x0D1F..0x0D22** (car 0) | high | asm 0x12B934 (only reader); dump |
| `movbz r4,N` | `C2 F4 1C 0B` | **`C2 F4 1F 0D`** | high | encoding of 0x12B954 |
| MAP byte in override | E29D | **E26F** | high | asm 0x12B964 |
| Per-cylinder advance / next cyl | E114..E117 / E119 | **E0FB..E0FE / E100** | high | asm 0x12B982, 0x12B9A6 |
| Knock retard applied / limit mask | E15D / E165 | **E12C / E148** (dynamic E140) | high | asm 0x12B94C; ignition.md §2.5 |
| Knock step tables / cap | cal 0x1157 / 0x11A8, 0x1217 | **cal 0x135A / 0x13AB, 0x141A** (car = E2) | high | ignition.md §2.5; dump |
| Lock-out retard | cal 0x014C + octane map term | **cal 0x034F = 14**, no octane term | high | `lam_calc_ol_target`/`knk_retard_control` readers of 0x10834F; dump |
| Knock (octane) adaptation | cal 0x0137 (off) | **absent**; E2 adaptive retard E7F4.. **on** (cal 0x0338 bit 0) | high | E2 code; dump |
| Pin 18 ADC slot | 0xF9A0 | **0xF984** (0xF9A0 = T1 snapshot in E2) | high | fdiff 0x11EE2C ↔ 0x120CCA; sensors_idle_ac.md §1.1 |
| ADC ch14 / ch15 | 0xF998 / 0xF996 | **0xF97C / 0xF97A** (no reader) | high | xref |
| A/C pressure read | 0x11EE2C | **0x120CCA** | high | fdiff |
| A/C sensor option / used-since-key-on | cal 0x013F.1 / FDD2.0 | **cal 0x0342.1 (car 0x72) / FDD2.0** | high | asm 0x120CCC, 0x120CD4; dump |
| A/C fault limits / fan stages | cal 0x2A42/0x2A44 / 0x2A30.. (110/180/240) | **cal 0x2524/0x2526 / 0x2512.. (110/210/230)** | high | sensors_idle_ac.md §2.2; dump |
| Fault setter / OBD forwarding | 0x129DAA / prog 0x111100 | **0x12A1A4 / prog 0x111100** (0x13: 0xFF) | high | fdiff; dump |
| P2.7 debounced bit | FDB8.7 | **FDB6.7** (`9A 5B 09 70`) | high | bit-level search: no reader |
| P2.7 option | cal 0x013D bit 5 | **cal 0x0340 bit 5** (car 0x02 → off) | med | ERRATA row "P2.7"; dump |
| P2.4 | consumer 0x13D20A → avoid | **no reader** (E2 0x13C530 reads no P2 pin) | med | fdiff 0x13D20A; xref FFC0 |
| Alt-map flags | FD4A.12 / FD4C.4 / FD20.9 | **FD50.0 / FD50.8 / FD26.6** | high | E3 names `port` fields; ignition.md §2.1 |
| Base spark map | cal 0x0199 | **cal 0x039C** (car values, §5) | high | TABLES.md; dump |
| Rev limiter | cal 0x2C62 | **cal 0x2744 = 6000** (car = E2) | high | dump |
| Full-load lambda curve | cal 0x14EC | **cal 0x15AE** (car: 128 at 600-3200 rpm, = E2 from 3500) | high | dump; see FIRMWARE_NOTES.md item 4 |
| CRC report call-back | 0x12A1C8 | **0x12A5C2** (no variant-B override) | high | fdiff |
| Simple fault setter / roll-up / MIL update / lamp driver | 0x129EE4 / 0x129FEA / 0x134D40 / 0x12FEFC | **0x12A2DE / 0x12A3E4 / 0x134820 / 0x12FE4A** | high | fdiff (identical) |
| Fault 0x36/0x37 bits | FD94.2/.1, FDE2.2/.1 | **FD98.2/.1, FDE2.2/.1**, flags FD24.1/.0 | high | tables prog 0x112132 / 0x11216E |
| CRC roll-up lamp bit | FD6C.5 | **FD70.5** (E2 FD6C.5 = closed throttle) | high | 0x12A3E4 |
| CRC start | 0x129C66 | **0x12A060** (fc78 write 0x12A08C) | high | fdiff; ERRATA |
| Program stamp / init | 0x110010 = 0xBDFB / "43" | **0x110010 (E2 0x2FBA) / "F0" 0x3046**, range to 0x13FFFF | high (E2 image) / not read (car) | recomputed |
| Calibration descriptor | cal 0x77F0, to 0x10F7DF | **cal 0x7FE0, to 0x10FFCF** | high (E2 image) / not read (car) | recomputed |
| Board variant B / CCP on CAN2 | E3 open decision | **not in the E2 code** — dropped | high | diag_comm_boot.md §6-§7 ("new in E3") |
| Logger `adv` | LID 0xA4/0xAA, E114 | **LID 0xA4 byte 15, E0FB** (`--ver e2`) | high | LOGGER_DESIGN.md |
| Self-test visibility | LID 0xA0 byte 7, LID 0x92 | **LID 0xA0 byte 6 (FD70), LID 0x92 bytes 14/15 (FDE2/FD98)** | med | q_kwp_app.md (E2) |

What does not port from the E3 design: the 0xF9A0 ADC address (would read a timer), the variant-B fault override and
CCP, the E3 knock adaptation, the "P2.4 has a consumer" warning, and the E3 cal offsets of N, the stamps and all
thresholds. The design itself (in-place replacement of the dead override, N in a spare cal byte, pin-18 read in the
patch) ports unchanged.
