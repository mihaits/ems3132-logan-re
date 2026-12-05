# E3 port findings, scope g (E3 0x130800-0x1373EF)

Scope: lambda leaf functions, downstream O2 trim, O2 sensor read/diagnosis, O2 heaters, transient load
model, crank-speed back end (b27); idle decel, actuator test, monitor framework, catalyst monitor (b28);
DTC framework and OBD readout (b29); OBD monitors (b30). 195 E3 functions: 119 identical, 71 changed,
5 new, 0 E2-only. All addresses are E3 unless marked E2. Bit numbers are decimal.

## Summary: what Euro 3 adds in this range

Most of the Euro 3 behaviour is switched on by **calibration**. The code that uses it was already in
E2 and is the same in E3.

| Feature | E2 | E3 | Where | Conf |
|---|---|---|---|---|
| Downstream O2 trim (rear PI loop shifting the upstream switch point) | off (cal 0x335 = 0x80, bit 3 clear) | **on** (cal 0x132 = 0x88) | 0x131036-0x1313D4, used in 0x13094C | high |
| Downstream O2 heater | never driven (cal 0x33E bit 1 = 0) | **driven** (cal 0x13B = 0xC6, bit 1) | 0x13198A branch 0x131B8E, 0x131ECE | high |
| Downstream O2 sensor diagnosis (high, low, no lean response in overrun; fault id 0x11) | thresholds disabled (0xFF/0x00) | **enabled** (cal 0x15B0 = 0xF6, 0x15B2 = 0x02, 0x15B3/4 = 0x25, 0x15B6 = 1) | 0x13143A | high |
| OBD monitor enable mask → FD70 | cal 0x343 = 0x00 (all off) | **cal 0x140 = 0xA2**: O2 sensor (bit 7), catalyst (bit 5), misfire (bit 1) on; fuel system (0), mon A (4), mon E (6) off | 0x1330E6 | high |
| Catalyst monitor (fault id 0x20 → P0420) | present, never enabled | runs; result 0xE688/0xE68A/0xE70F; readiness FDD2.14 via new counter 0xE710 | 0x1337B4, 0x1341A2 | high |
| Pending DTCs (mode 07), distance and warm-ups since clear (PID 0x31/0x30), readiness-by-counter, Mode 06 records | absent | new code (see b29/b30 tables) | 0x134F78, 0x13573E-0x1358A8, 0x135008, 0x134964, 0x135D16, 0x136006, 0x13656A, 0x137178 | high |

## b27 / b28 (0x130800-0x133EC9)

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| Downstream O2 trim block moved | E2 0x12F9BC-0x12FD99 → E3 0x131036-0x1313D3 (after `lam_clamp`) | code identical; block now sits inside scope g. The E3 draft `b26.md` still holds the ported sections for these addresses (another agent's file); the reviewed sections are in `b27.md` | high |
| Rear-trim enable | cal 0x132 bit 3 (`fuel_options`) read by 0x13137C, 0x131272 | E2 0x80 → E3 0x88: rear trim active in E3; all rear-trim calibration (cal 0x1547-0x15A7, 0x2DC0-0x2DE1) unchanged | high |
| Downstream heater enable | cal 0x13B bit 1, 0x13198A at 0x131B8E | E2 0x84 → E3 0xC6 (bits 1 and 6 added; bit 6 user not in this scope) | high |
| Downstream O2 diagnosis enabled | 0x13143A; cal 0x15B0-0x15B6 | see table in b27 0x13143A; also upstream symptom bytes cal 0x15BF-0x15C1 0xFF → 0x20/0x01/0x20 | high |
| O2 ADC descriptors relocated | 0x13143A (0x6134/0x6146/0x6158), 0x13198A (0x6172/0x6188/0x619E) | E2 0x5E4A/0x5E5C/0x5E6E, 0x5E88/0x5E9E/0x5EB4; relocation only | high |
| Heater pin drivers relocated | called from 0x131948, 0x13198A: E3 0x11FF96 / 0x11FFB2 | E2 `lam_heater1_drive` 0x12FD9A / `lam_heater2_drive` 0x12FDB6. `func_map.tsv` pairs 0x11FF96 with the E2 pump hook 0x128E66 (wrong; E3 name `pump_handler_powerdown2` is wrong) and lists 0x11FFB2 as new | high |
| Math helpers relocated, `func_map` wrong | 0x131F94 calls 0x13F4B2 (= E2 `lib_mul_u16_q12_sat` 0x13E83A), 0x132368 calls 0x13F4C6 (= E2 `lib_mul_u16_q15_sat` 0x13E84E) | `func_map` pairs them with 0x13F496 / 0x13F4AA; 0x13F4B2/0x13F4C6 are listed as new | high |
| Monitor enable mask | cal 0x140 → FD70.0/.1/.4/.5/.6/.7 in 0x1330E6 | see summary; FD70 bit → reader: .7 0x1364FA, .5 0x1340BA, .1 0x136D7E, .0 0x135FA4, .4 0x135C16, .6 0x1373F4 | high |
| Catalyst result byte moved, readiness counter added | 0x133784, 0x1337B4: E2 0xE68B → E3 0xE70F; new clear of 0xE710 | NVM layout change | high |
| Catalyst reset re-arms new latch | 0x133E3E adds `bclr FD36.13` | once-per-reset catalyst readiness evaluation (0x1341A2) | high |
| Monitor reset far pointers follow moved code | 0x1336D2 | E3 0x13597C / 0x136256 / 0x133E3E / 0x1372B4 | high |
| Actuator test bits relocated | 0x132CB8-0x133088 | E2 FD5E/FD60/FD62 → E3 FD58/FD5A/FD5C; E2 FDB4/FDB0 → E3 FDB6/FDB2; jump tables DPP 0x5620/0x5638/0x5650/0x5668 (E2 0x533E/0x5356/0x536E/0x5386) | high |
| Lambda bias curves raised | cal 0x14A2, 0x14AB (0x13094C) | E2 [100..68] / [100..60] → E3 [115..100] / [120..90] | high |
| Full-load delay curve | cal 0x151C (0x130812) | E2 [0,0,0,64,64,29,4,3,0] → E3 [0,0,0,64,64,64,33,3,0] | high |
| Load lead-gain curves | cal 0x1610, 0x1619, scalar 0x166E (0x131F94) | lower values in E3 (see b27) | high |
| Catalyst monitor curves | cal 0x172E, 0x173F (0x1337B4) | E3 values changed (see b28); scalars cal 0x171F-0x172C unchanged | high |
| "changed" status with no real change | 0x13094C, 0x130D80, 0x131052, 0x1326C6 (0x7FFF constants); 0x132420 (MDH immediate 0x393); 0x132FCA, 0x133088 (PWMCON mask 0x77F7) | fdiff artefacts: the translator treats immediates as addresses | high |

### Calibration-structure changes (b27/b28)
- Option bytes: E2 0x33x/0x34x → E3 −0x203 (0x335 → 0x132, 0x336 → 0x133, 0x338 → 0x135, 0x33B → 0x138,
  0x33E → 0x13B, 0x33F → 0x13C, 0x340 → 0x13D, 0x341 → 0x13E, 0x343 → 0x140, 0x34E → 0x14B, 0x351 → 0x14E).
- Lambda/load/crank scalars and curves: E2 0x15xx-0x17xx → E3 −0xC2 (e.g. 0x15DD → 0x151B, 0x175C → 0x169A).
- Word constants: E2 0x28xx → E3 +0x568 (e.g. 0x280A → 0x2D72, 0x28AC → 0x2E14).
- The b27 draft had several of these wrong (0x2F72/0x2F74/0x2F78/0x3006/0x3008/0x300A/0x3014-0x301C, cal 0x335/
  0x336/0x33F/0x340/0x34E/0x351 quoted as E3); all corrected in `b27.md`.

### Ghidra export gaps (ledger, all now explained as code in `explained_e3_g.tsv`)
| File range | Content |
|---|---|
| 0x32D46-0x32DD1 | body of `diag_act_force_off` 0x132D46 |
| 0x32E56-0x32FA3 | body of `diag_act_restore` 0x132E56 |
| 0x34232-0x34273 | `diag_clear_sensor_window` 0x134232 + head of `diag_model_load` |
| 0x35970-0x359B3 | `diag_mon_a_reset` aliases + reset + head of `diag_mon_a_run` |
| 0x35D0A-0x35D4B | `lam_adapt_reset` aliases + head of `lam_adapt_run` |

## b29 (0x133ECA-0x13596D): DTC framework, OBD readout

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| New OBD pending-DTC list (mode $07): add on first detection, prune when monitor passed, paged read | 0x13573E add (from dtc_report_fault 0x134C7C), 0x1357F8 prune (from dtc_monitor 0x134A4A), 0x1358A8 pass test, 0x134F78 read (from mode-07 handler 0x124158, resp 0x47); RAM 0xE69A[10] codes, 0xE742 count, 0xE743[3][10] ids | Euro 3 pending codes; up to 10 DTC codes, 3 internal faults per code; only faults with cal 0x1843[id*3] != 0 | high |
| New distance since codes cleared (PID 0x31) | 0x135008 (0x135082-0x1350AE); 0xE694 (NVM area), accum 0xE4D8 (zeroed in 0x13491A) | km counter independent of MIL, cleared by clear-codes 0x13486A | high |
| New warm-ups since codes cleared (PID 0x30) | dtc_monitor 0x134A4E; 0xE717 | +1 per dtc_monitor run with FD3A.7 (warm-up seen), sat 0xFF; read by mode-01 handler 0x123D54 | med |
| New readiness-force counter | dtc_monitor 0x134A60-0x134AB0; 0xE741, cal 0x18B6 | adds cal 0x18B6 per cycle unless FD34.15; at 0xFF sets FDD4.11/.0/.5, FDD2.14, FDD4.6. cal 0x18B6 = 0 → inert | high |
| Catalyst readiness gated by result | 0x1341A2; FD36.13 latch, FD74.13 (fail), 0xE710, cal 0x18A3 (=3) | E2 set FDD2.14 every pass; E3: once per reset, immediately on pass, after counter 0xE710 reaches 0xFF on fail | high |
| Clear-codes now also on init mode 2 | 0x13486A | E2 mode 2 only cleared FDD4.0; E3 does full DTC clear in modes 0/2/3/5, plus new counters/list | high |
| dtc_report_fault restructured | 0x134AFC | functionally same except pending-list call | med |
| Readiness bit meanings (from PID 0x01 builder 0x123A52, outside b29) | FDD4.0 components, FDD4.5 fuel system, FDD4.11 misfire, FDD2.14 catalyst, FDD4.6 O2 sensor; supported masks cal 0xDE = 0x05, 0xDF = 0x21 | misfire+components and catalyst+O2 sensor monitors reported supported; fuel system not | med |
| dtc_monitor runs once per drive cycle | os_worker_list_b 0x12C4AC called only by pwr_state_machine state 1→2 (0x128834) | heal counter 0xE722 (reload cal 0x18B2 = 37) counts warm-up cycles | med |

Calibration-structure changes (relocations): debounce cfg cal 0x1905→0x1843, MIL mask cal 0x295C→0x2EC4,
DTC code table cal 0x2912→0x2E7A, O2 code variants cal 0x2956..0x2968→0x2EBE/0x2EC0/0x2ECC/0x2ECE/0x2ED0,
ac_option_bits cal 0x342→0x13F, warm-up cals 0x1975-0x1977→0x18B3-0x18B5, heal reload 0x1974→0x18B2,
diag_model_load rpm min 0x1812→0x1750; flash fault-mask table 0x1121E6→0x1124D0 (0x111178/0x1111C2/0x11119D unchanged).

Export gaps: Ghidra did not disassemble 0x134232-0x134273 (diag_clear_sensor_window + head of diag_model_load,
decoded by hand, identical to E2) nor the body of diag_mode03_read_dtc 0x123F08 (calls 0x134E4A at 0x123F22).

Unresolved: writer/meaning of FD34.15; physical meaning of the 0xE4A4 slew model; whether os_worker_list_b
runs strictly once per cycle (car test: 0xE717 increments by one per warm drive).

## b30 (0x13596E-0x1373EF): OBD monitors

| What | Where (E3) | Effect | Confidence |
|---|---|---|---|
| Readiness by counter (new): on first completion per cycle, pass sets readiness at once; fail adds `dtc_debounce_cfg` byte 0 (cal 0x1843+3*id) to a counter, readiness set at 0xFF | 0x135EE4 (fuel system, E761, FDD4.5), 0x13620C (monitor C, E764, FDD4.6), 0x136C70 (misfire, E766/E767, FDD4.11) | OBD readiness can complete even after failed runs (id 0x1E: +3, 0x22: +3, 0x23: +1, 0x24: +0) | high |
| Edge latches for readiness, re-armed by the monitor resets | FD3C.2 (0x135F86), FD3C.11 (0x136256), FD40.1 (0x136E3A) | once-per-cycle readiness evaluation | high |
| Mode 06 TID 0x84 record (new): E6AE value = lam_factor_mean, E6B0 = cal 0x2F18, E6B2 = cal 0x2F1A | written in `lam_adapt_run` 0x135F64; reset in 0x135CE0; read by `diag_mode06_test_results` 0x123F7E | fuel-system test result visible to scan tool | high |
| Mode 06 TID 0x83 misfire count (new): E6B4 += 1 per misfire segment (FD3C.13), sat 0xFFFF | 0x136D1E; cleared by new fn 0x137178 and 0x13652A | misfire test value | med |
| New function `diag_misfire_m06_count_reset` | 0x137178 (called from `diag_mon_d_run` 0x1365C2) | clears E6B4 when FD1C.0 && FD40.2; FD40.2 = FD1A.15 | high (action), low (trigger meaning) |
| Mode 06 TID 0x81 bytes moved | E762/E763 (E2 0xE6BB/0xE6BC) | relocation only | high |
| Readiness-clear handlers extended | 0x135CE0 (+E761, Mode06 record), 0x135FD6 (+E764), 0x13652A (code 2 now clears all misfire bits; +E766/E767/E6B4) | DTC-clear also clears new counters/results | high |
| Monitor identities via P-code table cal 0x2E7A (id = table index; status word 0x111178[id]=3 → FD9E) | | | high |
| - monitor C 0x136006 = upstream O2 sensor ageing (mean switch period E1F3 vs load curve 0x18EA) + rear-trim offset E426 window | id 0x1E → P0130 | | med (meaning), high (code) |
| - misfire 0x13656A | ids 0x23/0x22 → P0301/P0302 slots, P0300-P0304 by FDD4.7-.10 | | high |
| - fuel system `lam_adapt_run` 0x135D16 | id 0x24 → no P-code (0xFFFF) | only test 1 (mean lambda 0x5DC0..0x9C40 with adaptations in range) active with E3 cal | high |
| - monitor A 0x135994 (lambda shift between two ignition/torque-mode phases) | id 0x21 → no P-code | disabled: cal 0x18B7 = 0xFF | high (disabled) |
| - monitor E 0x13719C (intrusive enrichment via FD40.3 → `fuel_corr_e352` 0x129020 / `fuel_calc_enrich` 0x13B542; counts O2-lean passes) | id 0x1F → no P-code | disabled: cal 0x32C4 = 0xFFFF, 0x1A63 = 0xFF | high (disabled) |
| Catalyst monitor is not in b30 | `diag_catmon_task` 0x1337B4 (b28), id 0x20 → P0420, readiness FDD2.14, Mode06 TID 0x82 | — | high |
| Earlier E2 doc error | 0x135994 | monitor A does report (id 0x21) in both images; E2 note "no DTC report" was wrong | high |
| `lam_adapt_run` exit paths | 0x135D9A.. jump to common exit 0x135F80 | structural only | high |

Unresolved:
- Countdown timers E025-E028, E03C/E03D, E072/E073, E068 are not decremented in the monitor code; decrementing routine not found.
- Physical purpose of monitors A and E (both disabled, no P-code).
- Event codes 2/3/5 of the readiness-clear handlers (0 = DTC clear likely).
- FD1A.15 / FD1C.0 meanings (0x137178).
- Function 0x135F86 is exported as `lam_adapt_reset_2` (doc uses that name; E2 doc called it lam_adapt_reset).

## Unresolved (scope g, b27/b28)
- Which downstream-sensor check in 0x13143A (FD2C.14 high, FD2C.15 low, FD2E.0 no lean response) maps to
  which P-code: `dtc2_set_clear_fault` 0x129DAA uses a different id space from the `dtc_report_fault` P-code
  table cal 0x2E7A, so id 0x11 → P-code was not resolved here.
- Meaning of cal 0x13B bit 6 (new in E3); its reader is outside this scope.
- Exact quantity measured by the catalyst monitor 0x1337B4 (oxygen-storage via downstream-O2 response is the
  likely reading, med).
- Car checks: `lam_rear_trim` 0xE424 should leave 0 in warm closed loop (RPM byte > 0x21, load byte > 0x24);
  downstream heater output FD6E.4 should toggle after the delay 0xE440; `diag_catmon_result` 0xE70F
  non-zero after a completed catalyst test.

## Addendum (completeness check of b27-b30, agent c/g/i)

Items in b27-b30 that the tables above did not list, verified against the code and both calibrations:

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| **DTC confirmation enabled by calibration** | `dtc_confirm` 0x13533C, test at 0x135362-0x135370 (E2 0x134D86-0x134D94); `dtc_debounce_cfg`.+0 = cal 0x1843+3·id (E2 0x1905+3·id) | E2: +0 = 0 for every id 0x00-0x24, so `dtc_confirm` always takes the clear path (0x13546E: clear the fault's bit in the 0xFDE6 and 0xFDE4 pages, free the slot); no fault is confirmed/stored and no MIL is requested through this function. E3: +0 = 3 for most ids, 2 for 0x04/0x05, 1 for 0x23 (26 ids); still 0 for 0x08, 0x0C, 0x14-0x16, 0x19, 0x1B, 0x1C, 0x1F, 0x21, 0x24. The same byte gates the mode-07 pending list and the readiness counters (above) | high (code, values), med (count = one report per cycle) |
| **MIL mask widened** | `dtc_mil_mask` cal 0x2EC4 (E2 0x295C), read by `dtc_confirm` 0x1353A2 | words E2 0xC10D / 0x1F03 / 0x9F01 / 0x087F → E3 0xFFEF / 0xDFFF / 0xDF35 / 0xACFF: most confirmed faults now request the MIL (FD38.15 / FD3A.9). The "relocation" entry above covers only the address | high (values), med (per-bit fault mapping not tabulated) |
| `dtc_debounce_cfg` id 0x05 counter step | cal 0x1854 (E2 0x1916) | +2 byte 0xFF → 0x56 | high |
| **Misfire long-window threshold lowered** | `diag_mon_d_run` 0x13656A, cal word 0x2F4A (E2 0x29E2) | 125 → 85 (id 0x22 report threshold for the long counting window E4EA/E4EC); cal 0x2F44-0x2F48 unchanged | high (value), med (unit: misfire segments per window) |
| `diag_warmup_latch` | 0x134AC0 | `jb FDD4.0` added before the write: FDD4.0 is only written when not already set; no functional change | high |
| Actuator-test case bodies | `diag_act_force_on` cases 0x132CCE-0x132D3C, `diag_act_save_state` cases 0x132DEA-0x132E4A (24 entries) | "changed" only because the E3 export lists the jump-table bodies as functions while E2 keeps them inside 0x1328DA / 0x1329F6; instruction-by-instruction identical after `bit_map.tsv` (each section has its E3 vs E2 line) | high |
| `diag_model_load`, `dtc_count_stored`, monitor reset aliases 0x135970/0x135976/0x135D0A/0x135D10 | — | relocation only / export gap (already explained in the b29/b30 sections) | high |

Unresolved addendum: whether E2 stored OBD faults by any other path than `dtc_confirm` (the separate fault memory
`dtc2_set_clear_fault` 0x129DAA, outside scope g, is the likely KWP fault store); on the car, an E3 fault should
appear in mode 03 only after 1-3 drive cycles of detection.
