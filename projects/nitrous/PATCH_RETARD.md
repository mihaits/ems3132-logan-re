# Timing-retard patch design — E3 (analysis only, nothing flashed)

Target: the owner's ECU, **E3 software S110140023A** (cal 8201010375). E2 (S110140011A) values are kept as a
reference column. Sources: `../../re/e3/port/findings_f.md` §1 (E3 patch point), `../../re/e3/subsys/ignition.md`
§2.3 (final per-cylinder advance), §2.5 (knock control), §4 (patch analysis); checksums
`../../re/e3/subsys/diag_comm_boot.md` §4 and `../../re/e3/questions/q_os_rest.md` §1; inputs
`../../re/e3/questions/q_io.md` §2, §4 and `../../re/e3/subsys/sensors_idle_ac.md` §2.

## 1. Patch point

`ign_final_advance` 0x12B4BE (E2 0x12B8B4) is identical to E2 after relocation; the patch sits at the same offset
(+0xA0). Inside the per-cylinder loop, r9 holds the signed advance after the knock-retard subtract (`sub r9,r4`
at 0x12B55C) and before the 0..255 clamp (0x12B574), in every mode (crank / run / idle). The 22 bytes there
implement the cal 0x0150 fixed-advance override, which is dead in this calibration (cal 0x0150 = 0), so they can be
replaced in place without a trampoline. Relative jumps around it are unchanged. (high)

| Item | **E3 (S110140023A)** | E2 (S110140011A) |
| --- | --- | --- |
| Function | `ign_final_advance` 0x12B4BE | 0x12B8B4 |
| Patch range | **0x12B55E–0x12B573** (file 0x2B55E, 22 bytes) | 0x12B954–0x12B969 |
| Original bytes | `c2 f4 50 01 68 41 2d 07 c2 f4 50 01 68 42 2d 03 f3 f8 9d e2 c0 89` (checked in the image) | `c2 f4 53 03 68 41 2d 07 c2 f4 53 03 68 42 2d 03 f3 f8 6f e2 c0 89` |
| Original meaning | if cal 0x0150 bits 0 and 1: r9 = E29D (MAP byte) | cal 0x0353, E26F |
| Next instruction (jump target) | 0x12B574 `cmp r9,#0xff` (clamp) | 0x12B96A |
| Per-cylinder output | `ign_adv_cyl` E114..E117, `ign_adv_next` E119 (OBD PID 0x0E) | E0FB..E0FE, E100 |
| Spare cal for N | **cal 0x0B1C..0x0B1F** (all 0; read only in mode 2 = cal 0x014D bits 4+2, and cal 0x014D = 0) | cal 0x0D1F..0x0D22 |
| `movbz r4,<N>` | **`C2 F4 1C 0B`** | `C2 F4 1F 0D` |
| Alt-map flags not to use as arm bit | **FD4A.12 / FD4C.4 / FD20.9** | FD50.0 / FD50.8 / FD26.6 |
| Knock limit fallback | cal 0x014C = 14 (5.25°) + (0x80 − map 0x13B1 = 0x80) → same 5.25° | cal 0x034F = 14 |

**Keep cal 0x0150 = 0.** The patch removes the only reader of bits 0+1 inside `ign_final_advance`, but bit 0 is also
read elsewhere: it disables the lamp/MIL output path (`aux_output_fdb4_9_gate` 0x12FEA0) and the coolant-lamp call in
`fan_output` 0x11FEEE (`ignition.md` §4, high). Do not use cal 0x0150 as an enable byte.

## 2. Patch sketches (E3 addresses; all fit in the 22 bytes, jump target 0x12B574)

Instruction encodings were checked against instructions of the same form in the E3 image (`jb` 0x12B4D2
`8a 0d 29 10`, `mov r4,mem` 0x12B54C `f2 f4 ..`, `cmp r9,#imm16` 0x12B574 `46 f9 ..`, `and r4,#0x3ff` 0x117996
`66 f4 ff 03`, `jmpr cc_C` 0x12B4DE `8d ..`, `sub r9,r4` 0x12B55C `20 94`). Still assemble and disassemble the final
bytes (`python -I re/tools/q.py fn 12b4be asm` on the patched image) before any use.

**Variant A — digital arm bit (port pin or debounced flag):**
```
12b55e: 9A QQ 09 q0     jnb  <armed bit>, 0x12b574   ; rel 9 words; QQ = bit offset, q = bit number
12b562: C2 F4 1C 0B     movbz r4, 0x0B1C             ; N steps of 0.375 deg (cal 0x0B1C)
12b566: 20 94           sub  r9, r4
12b568: 0D 05           jmpr cc_UC, 0x12b574
12b56a: CC 00 x5        nop (10 bytes)
```
Use `8A` (jb) instead of `9A` (jnb) to invert the polarity.

**Variant B — pin 18 voltage read directly (no second patch needed):**
```
12b55e: F2 F4 A0 F9     mov  r4, 0xF9A0              ; ADC ch10 (pin 18, A/C pressure) scan word
12b562: 66 F4 FF 03     and  r4, #0x03FF             ; 10-bit result (as ac_pressure_read 0x11EE42 does)
12b566: 46 F4 TT TT     cmp  r4, #T                  ; e.g. T = 0x0347 (4.10 V)
12b56a: 8D 04           jmpr cc_ULT, 0x12b574        ; below threshold: no retard
12b56c: C2 F4 1C 0B     movbz r4, 0x0B1C
12b570: 20 94           sub  r9, r4
12b572: CC 00           nop
```
This replaces E2's two-patch plan (retard + a patch in the A/C read routine 0x120CCA): the retard code reads the ADC
itself, so the stock A/C logic (`ac_pressure_read` 0x11EE2C, E2 0x120CCA) stays untouched. It runs once per cylinder
per call; the 1 ms ADC scan keeps 0xF9A0 fresh. Threshold T = V/5·1023.

**Effect (both variants):** E114..E117 and E119 (OBD PID 0x0E, LID 0xA4/0xAA byte `adv`) are all reduced by N;
the clamp floors at raw 0 (−23°). Knock retard stays active on top. Choose N in cal 0x0B1C (e.g. 11 = 4.1°,
16 = 6°: the owner's tuning decision; see §5 for why E3 may want more than E2).

## 3. Arming input options, re-checked for E3 (`q_io.md` §2, §4; `sensors_idle_ac.md` §2)

| Option | E3 facts | Patch | Verdict |
| --- | --- | --- | --- |
| **Pin 18 / ADC ch10 (0xF9A0)**, relay to a fixed 4.3–4.5 V | Stock code reads ch10 only after the A/C has been on once since key-on (cal 0x013F bit 1 = 1 and FDD2.0). Fault limits 0.15 / 4.75 V (cal 0x2A42/0x2A44, fault id 0x13 through `dtc2_set_clear_fault` 0x129DAA; its OBD forwarding entry prog 0x111100[0x13] = 0xFF, so no P-code / MIL, med-high). Compressor cut ≥ 3.86 V; E3 fan stages 1.63 / **2.55 / 3.33 V** (cal 0x2A30.. = 110/180/240; E2 110/210/230) | Variant B | **recommended**: no unknown wiring, pin known from the A/C code (pin 18 = AN10, confirm by continuity). Side effect only if the A/C was used since key-on: compressor cut + fan high (wanted at WOT) |
| **P2.7** (debounced `io_p2_debounced` **FDB8.7**, inverted) | E3 analysis: P2.7 is the CC7 capture input of the *alternative A/C PWM request*, used only when cal 0x013D bit 5 = 1 (E3 0x02 → unused). FDB8.7 is sampled every 4 ms (mask 0x3A8, bits 7/8 inverted) and has **no reader** (xref) | Variant A, `9A 5C 09 70` (jnb FDB8.7: retard while the pin is pulled low) or `9A E0 09 70` (jnb P2.7 raw, active high) | good if a connector pin is wired to P2.7 — **unknown** (continuity check) |
| ADC ch14 / ch15 (0xF998 / 0xF996) | No reader in E3 (high) | Variant B with 0xF998/0xF996 | only if a connector pin exists for them (unknown) |
| P2.4 | E3 has a consumer (`vss_aux_plausibility` 0x13D20A, low) | — | avoid (E2 called it unused) |
| P2.5 / P2.8 / ADC ch12 | drive FD68.1 (map gate), FD68.3, FD20.9 (alt spark map 0x0301) | — | avoid |
| Flag words FD4A.12 / FD4C.4 / FD20.9 | alternative spark/fuel maps, knock-learn freeze, diagnostics | — | never |

Bit offsets for `jb/jnb`: RAM 0xFD00–0xFDFE → (addr − 0xFD00)/2; SFR 0xFF00–0xFFDE → 0x80 + (addr − 0xFF00)/2
(P2 0xFFC0 → 0xE0). E3 flag words moved against E2 (e.g. P2 debounce FDB6 → FDB8); port SFRs did not.

## 4. Checksums in E3 — does a patch raise a fault or the MIL?

The boot block's background checker `cks_bg_verify_step` 0x2810 runs in the application's idle loop, started once
per key-on (`dtc2_cycle_maturation` 0x129C66 writes fc78 = 0x1000). Three chained CRC-16/A001 checks:

| Check | Range | Stamp (E3, recomputed here: match) | Init | Fault id | Touched by this patch |
| --- | --- | --- | --- | --- | --- |
| Boot | 0x0000–0x36BD | 0x3EF4 = 0x3229 | 0x3041 | 0x38 | no |
| Program | 0x110210–0x11FFFF, 0x120000–0x12FFFB, 0x130000–0x13FFFF | **0x110010 = 0xBDFB** (E2 0x2FBA) | 0x3334 ("43" at 0x110070) | **0x37** | **yes** (0x12B55E) |
| Calibration | 0x10805E–0x10F7DF | **descriptor cal 0x77F0 = {0x7E7B, 1, 0x10805E, 0x10F7DF}** (E2 cal 0x7FE0 {0xF5FF, …, 0x10FFCF}) | 0x3334 (cal 0x005A "43") | **0x36** | **yes** (N at cal 0x0B1C) |

Both E3 stamps were recomputed from the image with the reference loop of `diag_comm_boot.md` §4.2: program 0xBDFB,
calibration 0x7E7B — they match (high). cal 0x7FF0/0x7FF2 lie outside the E3 calibration range.

**What a patched image with stale stamps does (evidence: `q.py fn 129ee4`, `fn 129fea`, `xref fd94 fde2 fd6c`):**

| Consequence | Evidence | Conf |
| --- | --- | --- |
| Start-up is **not** blocked; only cal 0x7FF2 ∈ 0xF0..0xFE gates the application (E3 = 0xF0) | `boot_check_programmed` 0x2C54 | high |
| The report call-back 0x12A1C8 posts fault 0x37 (program) and, if N was written, 0x36 (calibration) through `dtc2_set_clear_fault_simple` 0x129EE4: it ORs bits FD94.1 / FD94.2 and latch FDE2.1 / FDE2.2; ids 0x36–0x38 are excluded from the freeze-frame capture | decompiled 0x129EE4; table 0x11241C/0x112458 → word FD94/FDE2, masks 4/2/1 | high |
| **No OBD P-code and no MIL request.** 0x129EE4 does not call `dtc_report_fault` 0x134AFC; the second-engine forwarding table prog 0x111100 holds 0xFF for ids 0x36/0x37/0x38; the MIL request (`dtc_update_mil` 0x134D40 → FD38.15 → MIL driver `aux_output_fdb4_9` 0x12FEFC → FD6C.10) is built only from the OBD MIL page & cal 0x2EC4 | code + table bytes | high |
| `dtc2_status_rollup` 0x129FEA sets **FD6C.5** (`diag_lamp_status` bit 5) while any of FD94.0–4 / FD92.0–2 is set. No non-immobilizer reader of FD6C.5: fan, coolant lamp, pump relay, Mode 01 and the MIL driver test bits 9, 10, 12, 13, 14 only. FD6C is also read by immobilizer functions, which are quarantined and were **not** examined | xref FD6C | high (no MIL) / **open** (immobilizer side) |
| Visible to a tester: LID 0xA0 byte 7 (FD6C), LID 0x92 (FD94, FDE2); boot routine `31 82` reports "program bad" / "calibration bad"; Mode 09 CVN (= calibration CRC accumulator 0xFC7E) changes whenever the calibration changes, even with a correct stamp | q_kwp_app §4.2, §9.4; diag_comm_boot §4.2 | high |
| On hardware variant B (FD56.2, calibration-RAM board) fault 0x36 is forced to "passed"; 0x37 is not | 0x12A224 | high |

**Answer:** a retard patch with stale stamps does **not** light the OBD MIL and stores no P-code in E3 (high), but it
sets the Renault-side self-test faults 0x37 (and 0x36 with a changed N) and FD6C.5 every key-on; whether the
quarantined immobilizer code reacts to FD6C.5 is not analysed. **Recommendation:** recompute both stamps (program
word 0x110010 and the first word of the descriptor at cal 0x77F0) with CRC-16/A001, init 0x3334, over the ranges
above; this removes the faults, keeps `31 82` passing and avoids depending on the open point. Check on the bench with
LID 0xA0 / 0x92 that FD6C.5 and FD94.0–2 stay clear after the check has run (a minute after key-on).
What the flashing tool expects is separate (`../dumper_flasher/TOOLING_FEASIBILITY.md` §3).

## 5. Knock and spark interaction (E3)

- Knock retard per cylinder E15D: step from tables cal 0x1157 / 0x11A8 (**max 10 / 13 raw**, E2 13 / 18), cap
  cal 0x1217 = 30 raw = 11.25°, recovery 0.75° per step. Detection zone "high load" FD28.4 uses cal 0x1203, **lowered
  in E3 at the top three RPM rows (143 / 125 / 107, E2 161)**.
- **Lock-out:** knock with E15D ≥ 27 (10.1°) in the high-load zone sets the cylinder in `knk_limit_mask` E165: its
  retard is replaced by cal 0x014C = 14 raw (5.25°) until `knk_reset`. Under nitrous this can *reduce* the retard
  of a knocking cylinder — consider a larger fixed N rather than relying on knock control.
- **New E3 knock (octane) adaptation:** 15 `knk_oct_*` functions, gated by cal 0x0137 bit 5. **cal 0x0137 = 0x00 and
  its tables are neutral → off**; the applied retard equals E2. LID 0xAA byte 12 (F78E) reads 0x00 (0xFF on a
  knock-sensor fault). Leave it off: enabling it would add a learned per-cylinder retard that a patch cannot predict.
- **E3 base map cal 0x0199 has +2.3..+8.6° more advance at high load than E2 0x039C** (+11..+26 raw at load
  128..160 above 3900 rpm) — the same N removes less margin than on E2. Start from the E3 map values
  (`../../re/e3/tables/TABLES.md`, map 0x0199) when choosing N.
- Logged verification: `adv` in LID 0xA4/0xAA (E114, cyl index 0) must drop by N·0.375° while armed; per-cylinder
  E115..E117 are not exposed by a static LID.

## 6. Alternatives

- Run-mode only, base map only: before the clamp in `ign_base_advance_calc` 0x126B92 (E2 0x126F76). Does not cover
  idle/crank and changes E0D8, which also feeds the torque model. Less clean.
- No patch: a permanent 2–4° WOT retard above 3000 rpm in base map **cal 0x0199** (E2 0x039C) — calibration only, but
  still changes the calibration CRC (fault 0x36 unless the descriptor at cal 0x77F0 is updated).
