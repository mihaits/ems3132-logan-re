# E3 port findings — scope h (E3 0x1373F0–0x13B967)

Files: `re/e3/fn_docs/b31.md`–`b34.md` (153 functions), `re/e3/names/e3_h.json`, `re/e3/ledger/explained_e3_h.tsv`.
E2 counterpart: 0x136A32–0x13AE29 (start / after-start / restart fuel, NV clear, DTC lamp, OS task bodies, IAT /
coolant conditioning, fuel-injection core). All addresses are E3 unless marked E2.

## 1. Functional differences E3 vs E2

| What | E3 where | Effect | Conf |
| --- | --- | --- | --- |
| After-start per-cylinder **spark** trim split into two sets by idle closed-loop flag FD26.7 (E2 FD2C.4) | `ign_afterstart_weight_update` 0x1376A2 (+20 insns at 0x1376F2); cal 0x1A83..0x1A8A (E2 0x1B44..0x1B47) | different trim with/without idle closed loop; all 8 bytes = 0 → no effect with this calibration | high |
| Class-0x40 start per-cylinder **fuel** trim split into two sets by FD26.7 | `inj_calc_cyl_pulses` 0x13A692 (+22 insns at 0x13A838); cal 0x1D27..0x1D2E (E2 0x1DE5..0x1DE8) | as above; all 0x80 (×1.0) → no effect | high |
| Start classifier: new exit to class 0x60 when cal 0x1BED ≠ 0 and FD6E.10 (E2 FD72.10) | `fuel_start_classify` 0x137982 | cal 0x1BED = 0 → inactive | high |
| Start classifier: FD40.12 (class-0x40 arm) has new gates: [(FD68.11 clear and cal 0x13B.3) or cal 0x13B.3 clear], [(RAM 0xE0C6.4 and immo bit 0) or 0xE0C6.4 clear], not (FD26.7 and start time > curve 0x3314 − cal word 0x337A) | 0x137982 (+53/−22 insns) | narrower arming of the class-0x40 trims; with cal 0x13B = 0xC6 the FD68.11 gate is bypassed | med |
| Coolant-window flag removed (E2 FD6A.7, cal 0x1D1A/0x1D1B, set by `crank_stall_timeout_init`/`crank_stall_coolant_flags`, read by `inj_calc_prime` to suppress priming) | 0x1395EE, 0x13964C, 0x139DEA; the two cal bytes are gone | E2 window was empty (0/0), flag never set → no behaviour change | high |
| `diag_capture_180deg` / `diag_capture_4ms` (E2 0x13C6A0 / 0x13C6E8, dormant RAM capture) no longer called; replaced by new functions gated by **FD56.2** (E2 FD5A.13, development / measurement-mode flag set at init) | task15 0x139148 and task13 0x1391F8 → 0x120F8E; task9 0x139276 → 0x120FAA, 0x120EE8 (round-robin 0xBFEE mod 4, gate FDCC.10/.7); task1 0x1394FC → 0x120FBE | measurement / DAQ-style rasters (per-TDC, 4 ms, 100 ms) via 0x11CACA; inactive while FD56.2 clear | med (mechanism), low (purpose) |
| Task14 adds a call to new 0x12F7A4 (0xF78E = high byte of 0xE686, or 0xFF when FD8C.9) | `os_task14_cc0` 0x1391EE | part of new E3 module 0x12F7A4..0x12FE8E (other scope); purpose not resolved | med (call), low (purpose) |
| OS task table extended: 0x1395E0 (empty) referenced 16× at 0x1106EE..0x11072D after two extra entries (0x11BDB4, 0x120ED2) | task far-pointer table 0x1106AE.. | more task slots in E3; OS-scope agent to confirm | med |
| Power-relay helpers moved into this range | 0x1381EC `pwr_relay_mode_init`, 0x1381F8 `out_main_relay_hold`, 0x138206 `pwr_relay_mode_set`, 0x13820E `diag_event_counter_bump` (E2 0x12FEF4..0x12FF71) | relocation only; bytes identical except call targets | high |

All other functions are relocation-only (RAM, flag bits, cal offsets, program-data tables moved; code identical),
including the remaining `changed` rows of `fn_status.tsv`: their diffs are operand relocations, missing Ghidra
disassembly, wrong function matches or identical immediates.

## 2. Sensor scaling / units (units section, logger)

**No scaling change.** Every ADC conversion descriptor was compared field by field (limits, offset, gain,
multipliers, flags, k, curve and axis bytes): all identical. Only addresses and RAM moved.

| Sensor | E2 desc → E3 desc (prog 0x11xxxx) | E2 ADC RAM → E3 | E2 result RAM → E3 |
| --- | --- | --- | --- |
| IAT ch11 (cal 0x13D.1 = 1 → alt desc) | 0x5FE2/0x6036 → 0x62CC/0x6320 | 0xF982 → 0xF99E | `sens_iat` 0xE224 → 0xE252; conv 0xE227 → 0xE255 |
| Coolant ch6 | 0x6048 → 0x6332; curve cal 0x2E68 → 0x33D2, axis 0x2E24 → 0x338E | 0xF98C → 0xF9A8 | `sens_coolant` 0xE225 → 0xE253; conv 0xE226 → 0xE254; /320 value 0xE22B → 0xE259 |
| TPS ch4 | 0x607C → 0x6366 | 0xF990 → 0xF9AC | `sens_tps` 0xE26D → 0xE29B |
| MAP ch9 | 0x6094 → 0x637E | 0xF986 → 0xF9A2 | `sens_map` 0xE26C → 0xE29A |
| Battery ch8 / key ch13 | 0x60B2/0x60C2 → 0x639C/0x63AC | 0xF988 → 0xF9A4 | 0xE56C → 0xE59E (V·2048) |
| O2 ch7/ch5 (+alt) | 0x5E4A/0x5E5C/0x5E6E → 0x6134/0x6146/0x6158 | 0xF98A/0xF98E → 0xF9A6/0xF9AA | — |
| ch0/1 feedback | 0x5E88/0x5E9E/0x5EB4 → 0x6172/0x6188/0x619E | — | — |
| A/C pressure ch10 | 0x53CE → 0x56B0 | 0xF984 → 0xF9A0 | — |

- ADC result block moved +0x1C (E2 0xF97A..0xF998 → E3 0xF996..0xF9B4); descriptors moved +0x2EA (A/C +0x2E2).
- Temperature formula unchanged: value = (curve − 4800)/200, T(°C) ≈ 0.625·value − 40. Limp values identical
  (E2 0x1D10..0x1D15 → E3 0x1C54..0x1C59): IAT clamp 144 (50 °C), IAT default 96 (20 °C), coolant warm-up target
  208 (90 °C), coolant default 96, step 0x7A, hold 8.
- Stall-timeout battery threshold cal 0x3414 = 0x4400 (8.5 V, `adc_ubatt` 0xE598), unchanged.

## 3. Calibration-structure / value changes in scope

| Item | E2 | E3 | Note |
| --- | --- | --- | --- |
| IAT spark correction curve | cal 0x1CFE pts 9..16: 118,115,113,113,113,113,113,113 | cal 0x1C42: 116,111,108,107,107,107,107,107 | 2–6 counts more retard at high IAT; pts 0..8 equal |
| `fuel_options` | cal 0x335 = 0x80 | cal 0x132 = 0x88 | bit3 newly set (user outside scope) |
| `ign_altmode_enable` | cal 0x33E = 0x84 | cal 0x13B = 0xC6 | bits 1 and 6 newly set; bit3 (new start gate) clear |
| Spark trim table | 4 B 0x1B44 | 8 B 0x1A83..0x1A8A | all zero |
| Start fuel trim table | 4 B 0x1DE5 | 8 B 0x1D27..0x1D2E | all 0x80 |
| New cals | — | 0x1BED (byte, 0), 0x337A (word) | start classifier |
| Removed cals | 0x1D1A/0x1D1B | — | coolant window |
| Gauge model block | 0x1D1C..0x1D49 | 0x1C5E..0x1C8B | identical values |

## 4. Errors in E2 docs / port data (for other owners)

- func_map / fn_status: E3 0x1381EC/0x1381F8/0x138206 are E2 0x12FEF4/0x12FF00/0x12FF0E; E3 0x13826A/0x13827A/0x13828A
  are E2 0x13778C/0x13779C/0x1377AC. E3 0x13826A is **not** `crank_phase_state_reset`; that function (E2 0x13DDDC) is
  at **E3 0x13EA16** (`FUN_13EA16`). The `0x13826a crank_phase_state_reset` section in `re/e3/fn_docs/b38.md` and the
  `b38.json` entry are wrong. E3 0x12FFF8 named `pwr_relay_mode_set` (0 callers) cannot be that function.
- `re/e3/fn_docs/b26.md` keeps a `0x13820e diag_event_counter_bump` section; the function is documented in b31.md.
- E2 0x13E84E `lib_mul_u16_q15_sat` = **E3 0x13F4C6** (byte-identical), not 0x13F4AA.
- E3 0x1395E2 is `os_job_dummy` (job table 0x110772), not `os_stub_ret_b` (b38.json).
- E2 doc errors fixed in the E3 text: "FD24.4" is FD24.2 (mask 4) in `fuel_afterstart_idle_*`; aux-mode MAP hysteresis
  cal "0x2CE1" is 0x1CE1; the `dtc_scan_and_latch` "cal 0x2201+i gate" is a DPP artifact (RAM array 0xE22F+i);
  `inj_pw_common` is E2 0xE532 / E3 0xE564 (E2 doc said 0xE536); E2 b33 had no sections for 0x138B18/0x138B78/
  0x138BF4/0x138CD6 (added for E3 0x13962E/0x139674/0x1396F0/0x1397D2).
- Ghidra export has no instructions for 0x1381D6..0x138217 and 0x138D50..0x138D93; checked on raw bytes (ledger h).

## 5. Not resolved statically

- FD56.2 meaning and when it is set (0x118756: `0xF108 & 6 == 0`); purpose of the 0x120EE8/0x120F8E/0x120FAA/0x120FBE
  lists and of RAM 0xBFEE/0xF80E/0x10BF1C.. (likely calibration-tool DAQ on development hardware).
- Purpose of new module 0x12F7A4.. called from task14 (0xE686 → 0xF78E).
- Physical meaning of FD6E.10, FD68.11 and RAM 0xE0C6.4 used by the new start-classifier gates.
- Carried from E2: what 0xE50E of the lamp sequencing machine drives (b31), aux-mode actuator (FD6C.11 / FDB2.3),
  P2.8 ramp actuator (0xE516 / FD76.3), FD14.3 pair-split purpose.
