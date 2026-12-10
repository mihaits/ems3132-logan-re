# EMS3132 K7M (S110140011A, 8200488276) calibration tables

Extracted 4 Dec 2026 from the free stock full flash `firmware/extracted/logan16_S110140011A_E2_full.bin` (Logan 1.6 8V, E2, with A/C). Every table here was found by following the code that reads it, not by pattern guessing. **266 tables** (45 maps, 221 curves) and **1388 scalar constants**.

Addresses are E2-specific. The E3/E4 calibrations are laid out differently, and the car's own read must be re-extracted with the same scripts before anything is changed.

## Files

| File | Content |
| --- | --- |
| `TABLES.md` | This document |
| `csv/<addr>.csv` | One table per file, axes in the first row/column (RPM axes converted to rpm) |
| `scalars.csv` | Every scalar constant the code reads directly, with value and the functions using it |
| `tables.json` | Machine-readable: all tables, axes, inputs, call sites |
| `units.json` | Value scaling of every table, computed axis inputs, what each table does, with the evidence (traced from the reading code 2026-12-10); shown as "Values" here and in the tuner app (`projects/tuner/`) |
| `e2_calls.tsv`, `e2_indirect.tsv`, `e2_calrefs.tsv` | Raw call/reference lists from Ghidra |
| `extract_tables.py`, `coverage.py`, `gen_docs.py` | Re-run on another image to regenerate everything |

## How the code reads tables

- **Addresses.** Code addresses calibration data through DPP0 = page 0x42 (physical 0x108000), so a 16-bit address 0x0000-0x3FFF is the calibration offset; in the 256 KB file add 0x8000. Addresses 0x4000-0x7FFF are program flash (DPP1, file offset 0x10000 + addr - 0x4000).
- **Breakpoint axes.** `0x13E372` (byte row axis), `0x13E416` (word row axis), `0x13E576` (byte, index only) and `0x13E3C2` (byte column axis) search an axis stored as `[N][v0..vN-1]` and leave index and fraction in RAM (0xF686-0xF688, 0xF78E-0xF794). Data lookups `0x13E464`/`0x13E480` (1D byte/word), `0x13E49A`/`0x13E4E8` (2D byte/word) and `0x13E59C` (1D word, no interpolation) then take only the data pointer. Maps are row-major, rows x columns, no header.
- **Shared RPM axis.** Function `0x1270FA` searches the 20-point word axis at 0x2550 with RPM x8 and saves the result; every `row_restore` (0x13DB24) reuses it. Points: 600, 750, 848, 1000, 1200, 1400, 1600, 1900, 2100, 2250, 2450, 2900, 3200, 3500, 3900, 4200, 4450, 4900, 5301, 6001 rpm.
- **Equidistant axes.** `0x13DA38` (1D) and `0x13DA78` (2D) use a step byte instead of breakpoints (steps at prog 0x5AC2 = 32, 0x5AC3 = 16, 0x5AC7/0x5ACB/0x5ACD = row/col pairs). Points = 255/step + 2, 0..255.
- **Indirect tables.** 0x13A2B8 picks 5x5 maps through pointer arrays at prog 0x605A/0x6068 by coolant band; 0x13062A picks 0x15AE/0x15C2; 0x13AA00 indexes 0x2089 by the saved RPM row; 0x12D574 picks 0x1178/0x1181/0x118A/0x1193 by state; filter descriptors 0x5FE2/0x6036/0x6048 carry curve pointers. All are included.

Coverage of the calibration: table data and axes 8.8 KB, scalars 1.6 KB. About 1.5 KB of non-filler bytes are not yet explained (ID block at 0x0000, zero blocks 0x0060-0x02B0, and short runs at 0x12DA, 0x142A, 0x16F2, 0x1788, 0x1905, 0x235C, 0x2912). Those are reached through descriptors not yet traced.

## Input variables

| RAM | Meaning | How it is derived | Confidence |
| --- | --- | --- | --- |
| `0xe43e` | RPM x8 (word) | rpm = raw / 8. Written by 0x132042 from the crank period. | high |
| `0xe438` | RPM (word) | rpm = raw. | high |
| `0xe169` | RPM / 32 (byte) | rpm = raw x 32. | high |
| `0xe16a` | RPM zoom (byte) | clamp(2 x rpm/32 - 50): rpm = (raw + 50) x 16, about 800-4880 rpm. | high |
| `0xe232` | RPM zoom 2 (byte) | clamp(3 x rpm/32 - 60). | high |
| `0xe26c` | Engine load (byte) | High byte of the filtered A/D channel at 0xF986 (filter descriptor 0x6094). The main load signal, most likely MAP. | medium |
| `0xe26b` | Engine load, corrected (byte) | 0xE26C + offset 0xE7F8, saturated at 255. | medium |
| `0xf76d` | Load sensor raw / 4 (byte) | Same A/D channel as 0xE26C (0xF986), unfiltered, 10-bit >> 2. | medium |
| `0xe164` | Load for transients (byte) | Copy of 0xE26C in steady state, recomputed during transients (0x131BB6). | low |
| `0xe163` | Air charge (byte) | 0xE434 / cal 0x16AB, clamped (0x131BB6). | low |
| `0xe225` | Coolant temperature (byte) | A/D 0xF98C -> filter 0x6048 -> curve 0x2E68 -> ramp (0x138CD6). Most-read variable. | medium |
| `0xe224` | Intake air temperature (byte) | A/D 0xF982 -> thermistor curves 0x5FA0/0x5FF4 (0x138BF4). | medium |
| `0xe1e3` | Coolant at start (byte) | Latched copy of 0xE225 (0x136F84). | medium |
| `0xe2bf` | Coolant at start, rescaled (byte) | clamp(2 x 0xE1E3 - 64). | medium |
| `0xe1ea` | Time since start /16 (byte) | Counter 0xE4E2 >> 4 (0x136CE0). | medium |
| `0xe1eb` | Time since start /32 (byte) | Counter 0xE4E2 >> 5 (0x136CE0). | medium |
| `0xe260` | After-start timer (byte) | 0xE55A / cal 0x2016 (0x13A82C). | low |
| `0xe1ce` | Air-mass related (byte) | High byte of a product computed in 0x135C52. | low |
| `0xe1cf` | 0xE43A scaled (byte) | 0x135C52. | low |
| `0xe1bb` | Air charge snapshot (byte) | Copy of 0xE163 under a condition (0x135452). | low |
| `0xe078` | Mode target (byte) | Chosen from cal 0x293/0x294 or 0xE07B by state flags (0x120290). | low |
| `0xe566` | Ramp-limited value (word) | 0x13B730. | low |
| `0xe26e` | Idle-related target (byte) | From curve 0x2271 (RPM) or 0xE26D (0x13B560). | low |
| `[0xf982]` | A/D raw 0xF982 (word) | Input of the air-temperature filter descriptors. | medium |
| `[0xf98c]` | A/D raw 0xF98C (10-bit) | Input of the coolant filter descriptor 0x6048. | medium |

Inputs shown as `RLx` or `(…)` are computed inside the calling function and are not yet named.

## Ignition logic (function 0x126F76, output 0xE0BF)

```
rows = RPM (axis 0x2550), columns = load 0xE26C (axis prog 0x5ADB: 0,32,…,255)
E0BE = FD50.9 ? MAP_0923 : MAP_086F
base = FD50.0 ? MAP_07BB                       (dormant: option 0x33A.7 = 0)
     : FD50.8 ? (FD26.6 ? MAP_05B8 : MAP_0450)  (FD50.8 set by the probable knock logic)
     :          (FD26.6 ? MAP_0504 : MAP_039C)  (normal: MAP_039C)
base += CURVE_066C(RPM)          if FD6C.6 && FD2E.B && !FD50.0
a = EQ2D_0680 or EQ2D_06D1 (coolant-at-start > cal 0x345) - 128   (RPM zoom x scaled load)
b = EQ2D_0722(coolant, load) - 128                                (0 if FD50.0)
E0BF = clamp(base + ((255-E1E5)*b + E1E5*a)/255, 0, 255)
```

Raw units are not yet confirmed. The live maps span 58-170, which fits about 0.375-0.5 deg/bit with an offset; check against a timing light or live data before changing anything. **Correction to the earlier notes:** the 32 KB analysis took 0x05B8 (E3) = 0x07BB (E2) for the main spark map. It is the dormant FD50.0 map; the live base map is 0x039C (E2).

**Superseded (see re/e2/subsys/ignition.md):** 0x126F76 only computes the *base* advance. The final per-cylinder advance is built in 0x12B8B4/0x12BAA0, and 0x12B954-0x12B969 is a dead fixed-advance override. 0xE0BE / maps 0x086F, 0x0923 are the VE (fuel) factor, not ignition. FD50.8/.9 are a staged alternate-map switch (disabled), not knock. FD50.0 is a gear-dependent map switch driven by P2.5 and the RPM/speed ratio 0xE282.


## Table index

| Cal addr | File offset | Type | Size | Cell | Rows (input) | Columns (input) | Group | Notes | Values |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [0x02EE](#t02ee) | 0x082EE | 1D | 9 | byte | computed in function (`RL6`) |  | `obd_pid04_baro_curve` (low) |  | raw × 0.0078125 factor |
| [0x02F7](#t02f7) | 0x082F7 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `obd_pid04_fullload_flow_curve` (final) |  | raw air-flow counts |
| [0x032B](#t032b) | 0x0832B | 1D | 9 | byte | computed in function (`RL7`) |  | `crank_phase_dmap_max` (final) |  | raw × 0.359375 kPa |
| [0x037F](#t037f) | 0x0837F | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_purge_factor_rate_rpm` (final) |  | raw × 0.00390625 factor |
| [0x039C](#t039c) | 0x0839C | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map` (high) | Base spark advance, flags FD50.8=0 / FD26.6=0 (the normal case). | raw × 0.375 − 23 deg BTDC |
| [0x0450](#t0450) | 0x08450 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_alt` (high) | Base spark advance, FD50.8=1 / FD26.6=0. Constant 63 everywhere (placeholder). | raw × 0.375 − 23 deg BTDC |
| [0x0504](#t0504) | 0x08504 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_lpg` (final) | Base spark advance, FD50.8=0 / FD26.6=1. | raw × 0.375 − 23 deg BTDC |
| [0x05B8](#t05b8) | 0x085B8 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_alt_lpg` (final) | Base spark advance, FD50.8=1 (knock flagged) / FD26.6=1. | raw × 0.375 − 23 deg BTDC |
| [0x066C](#t066c) | 0x0866C | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `ign_wot_add_curve` (final) | Additive spark correction over RPM, when FD6C.6 && FD2E.B && !FD50.0. | raw × 0.375 deg |
| [0x0680](#t0680) | 0x08680 | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map` (med) | Signed spark correction (value-128), RPM-zoom 0xE16A x scaled load; used when coolant-at-start > cal 0x345 (0 here, so practically always). | (raw − 128) × 0.375 deg |
| [0x06D1](#t06d1) | 0x086D1 | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map_cold` (med) | Same as 0x0680, used when coolant-at-start <= cal 0x345. | (raw − 128) × 0.375 deg |
| [0x0722](#t0722) | 0x08722 | 2D | 17x9 | byte | Coolant temperature (byte) `0xe225` | Engine load (byte) `0xe26c` | `ign_warmup_corr_map` (final) | Signed spark correction (value-128) over coolant x load; blended with 0x0680 by 0xE1E5; forced 0 when FD50.0. | (raw − 128) × 0.375 deg |
| [0x07BB](#t07bb) | 0x087BB | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_gear` (final) | Base spark advance used only when FD50.0 is set. FD50.0 needs option bit 0x33A.7, which is 0 here: dormant. Values 1-42, not in the same range as the live maps. | raw × 0.375 − 23 deg BTDC |
| [0x086F](#t086f) | 0x0886F | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `fuel_ve_map` (high) | Output 0xE0BE (RPM x load), computed in the spark function when FD50.9=0 but read only by `fuel_calc_base` 0x13A586 and `diag_model_load` 0x133E1E: a fuel/load table (ERRATA). | raw × 0.00390625 + 0.5 factor |
| [0x0923](#t0923) | 0x08923 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `fuel_ve_map_alt` (med) | As 0x086F, used when FD50.9=1. | raw × 0.00390625 + 0.5 factor |
| [0x09E6](#t09e6) | 0x089E6 | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `ign_adv_offset_map` (low) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg |
| [0x0A3A](#t0a3a) | 0x08A3A | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `fuel_corr_e352_map` (low) | Constant 0 (placeholder or unused feature). | raw × 0.0078125 + 1 factor |
| [0x0A8C](#t0a8c) | 0x08A8C | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `fuel_corr_e352_rate` (low) | Constant 8 (placeholder or unused feature). | raw × 0.00390625 factor/16ms |
| [0x0A9B](#t0a9b) | 0x08A9B | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `ign_pictl_tps_max_curve` (final) | Constant 0 (placeholder or unused feature). | raw × 0.392157 % throttle (E26E units) |
| [0x0AAC](#t0aac) | 0x08AAC | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `ign_altmode_load_map` (low) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0AFD](#t0afd) | 0x08AFD | 1D | 9 | byte | `0xe0c6` (unidentified) |  | `ign_pictl_ff_curve` (final) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0B08](#t0b08) | 0x08B08 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_pictl_p_gain_pos` (final) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0B11](#t0b11) | 0x08B11 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_pictl_p_gain_neg` (final) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0B1A](#t0b1a) | 0x08B1A | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_pictl_i_gain_pos` (final) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0B23](#t0b23) | 0x08B23 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_pictl_i_gain_neg` (final) | Constant 0 (placeholder or unused feature). | raw counts |
| [0x0B31](#t0b31) | 0x08B31 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `ign_firstsync_crank_timer_curve` (med) |  | raw counts |
| [0x0B3B](#t0b3b) | 0x08B3B | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_cut_inhibit_after_start` (med) | Constant 10 (placeholder or unused feature). | raw × 1.024 s |
| [0x0B5C](#t0b5c) | 0x08B5C | 1D | 9 | byte | Coolant at start (byte) `0xe1e3` |  | `fuel_revlim_cold_timer` (low) | Constant 0 (placeholder or unused feature). | raw × 4.096 s |
| [0x0B66](#t0b66) | 0x08B66 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh_spark_gain` (final) |  | raw × 0.359375 kPa/deg |
| [0x0B7A](#t0b7a) | 0x08B7A | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh` (med) |  | raw × 0.359375 + 10 kPa |
| [0x0B8E](#t0b8e) | 0x08B8E | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh_alt` (med) | Constant 0 (placeholder or unused feature). | raw × 0.359375 + 10 kPa |
| [0x0C2E](#t0c2e) | 0x08C2E | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `extmod_base_map` (low) | Constant 0 (placeholder or unused feature). |  |
| [0x0CE2](#t0ce2) | 0x08CE2 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `extmod_loss_curve` (low) | Constant 0 (placeholder or unused feature). |  |
| [0x0CF6](#t0cf6) | 0x08CF6 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `extmod_baro_curve` (low) | Constant 0 (placeholder or unused feature). |  |
| [0x0D2F](#t0d2f) | 0x08D2F | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_torqred_map_type8` (final) |  | raw × 0.375 − 23 deg BTDC |
| [0x0DE3](#t0de3) | 0x08DE3 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_torqred_map_type4` (final) |  | raw × 0.375 − 23 deg BTDC |
| [0x0E98](#t0e98) | 0x08E98 | 1D | 4 | byte | RPM (word) `0xe438` |  | `dwell_rpm_factor` (high) | Constant 128 (placeholder or unused feature). | raw × 0.0078125 factor |
| [0x0E9C](#t0e9c) | 0x08E9C | 1D | 8 | byte | Ramp-limited value (word) `0xe566` |  | `dwell_ubatt_curve` (high) |  | raw × 0.064 ms |
| [0x0EA4](#t0ea4) | 0x08EA4 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe169` | `ign_dwell_map_alt_path` (final) |  | raw × 0.064 ms |
| [0x0EF5](#t0ef5) | 0x08EF5 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe169` | `ign_dwell_map_alt_path_crank` (final) |  | raw × 0.064 ms |
| [0x0F71](#t0f71) | 0x08F71 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ig_ph2` (med) |  | raw × 0.00585938 °/rpm |
| [0x0F7A](#t0f7a) | 0x08F7A | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ig_ph3` (med) |  | raw × 0.00585938 °/rpm |
| [0x0F83](#t0f83) | 0x08F83 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ig_ph4` (med) |  | raw × 0.00585938 °/rpm |
| [0x0F8C](#t0f8c) | 0x08F8C | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ig_ph5` (med) |  | raw × 0.00585938 °/rpm |
| [0x0F95](#t0f95) | 0x08F95 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ig_base` (med) |  | raw × 0.00585938 °/rpm |
| [0x0F9E](#t0f9e) | 0x08F9E | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ph2` (med) |  | raw × 0.00585938 °/rpm |
| [0x0FA7](#t0fa7) | 0x08FA7 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ph3` (med) |  | raw × 0.00585938 °/rpm |
| [0x0FB0](#t0fb0) | 0x08FB0 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ph4` (med) |  | raw × 0.00585938 °/rpm |
| [0x0FB9](#t0fb9) | 0x08FB9 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_ph5` (med) |  | raw × 0.00585938 °/rpm |
| [0x0FC2](#t0fc2) | 0x08FC2 | 1D | 9 | byte | computed in function (`RL6`) |  | `ign_idle_spd_gain_base` (med) |  | raw × 0.00585938 °/rpm |
| [0x0FD6](#t0fd6) | 0x08FD6 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `ign_antijerk_dev_thr` (med) |  | raw × 0.125 rpm |
| [0x0FE6](#t0fe6) | 0x08FE6 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_antijerk_gain_map` (med) |  | raw × 0.0117188 °/rpm |
| [0x109A](#t109a) | 0x0909A | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `ign_antijerk_adv_max` (med) |  | raw × 0.375 ° |
| [0x10A3](#t10a3) | 0x090A3 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `ign_antijerk_ret_max` (med) |  | raw × 0.375 ° |
| [0x10AC](#t10ac) | 0x090AC | 1D | 9 | byte | computed in function (`RL5`) |  | `ign_overrun_arm_retard` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 ° |
| [0x10B9](#t10b9) | 0x090B9 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `ign_ct_retard_rpm` (med) |  | raw × 0.375 ° |
| [0x10D1](#t10d1) | 0x090D1 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `ign_retard_load_fac` (med) |  | raw × 0.00390625 factor |
| [0x10DA](#t10da) | 0x090DA | 1D | 9 | byte | computed in function (`RL7`) |  | `ign_cut_exit_retard` (med) |  | raw × 0.375 ° |
| [0x10E3](#t10e3) | 0x090E3 | 1D | 9 | byte | computed in function (`RL7`) |  | `ign_cut_exit_retard_lpg` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 ° |
| [0x10F9](#t10f9) | 0x090F9 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `ign_tipin_retard_rpm` (med) |  | raw × 0.375 ° |
| [0x110D](#t110d) | 0x0910D | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `ign_tipin_retard_max` (med) |  | raw × 0.375 ° |
| [0x1121](#t1121) | 0x09121 | 1D | 17 | byte | computed in function (`RL6`) |  | `ign_tipin_retard_fac` (med) |  | raw × 0.00390625 factor |
| [0x1145](#t1145) | 0x09145 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `idle_ff_air_clt` (med) |  | raw × 0.75 steps |
| [0x1150](#t1150) | 0x09150 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `idle_ff_air_clt_in_gear` (med) |  | raw × 0.75 steps |
| [0x115B](#t115b) | 0x0915B | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `idle_ff_baro_gain_clt` (med) |  | raw × 0.00033967 1/kPa |
| [0x1166](#t1166) | 0x09166 | 1D | 9 | byte | Intake air temperature (byte) `0xe224` |  | `idle_ff_air_iat` (med) |  | raw × 0.046875 steps |
| [0x116F](#t116f) | 0x0916F | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `idle_ac_kick_duration` (med) |  | raw calls |
| [0x1178](#t1178) | 0x09178 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `idle_ac_air` (med) |  | raw × 0.75 steps |
| [0x1181](#t1181) | 0x09181 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `idle_ac_air_kick` (med) |  | raw × 0.75 steps |
| [0x118A](#t118a) | 0x0918A | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `idle_ac_air_in_gear` (med) | Constant 0 (placeholder or unused feature). | raw × 0.75 steps |
| [0x1193](#t1193) | 0x09193 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `idle_ac_air_kick_in_gear` (med) | Constant 0 (placeholder or unused feature). | raw × 0.75 steps |
| [0x119C](#t119c) | 0x0919C | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_ac_air_rpm_fac` (med) |  | raw × 0.00390625 factor |
| [0x11A5](#t11a5) | 0x091A5 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_offidle_air_clt_fac` (med) |  | raw × 0.0078125 factor |
| [0x11AE](#t11ae) | 0x091AE | 1D | 17 | byte | computed in function (`RL6`) |  | `idle_offidle_air_rpm` (med) |  | raw × 0.75 steps |
| [0x11BF](#t11bf) | 0x091BF | 1D | 17 | byte | computed in function (`RL6`) |  | `idle_offidle_air_rpm_cut` (med) |  | raw × 0.75 steps |
| [0x11D0](#t11d0) | 0x091D0 | 1D | 9 | byte | computed in function (`RL4`) |  | `idle_offidle_air_map_fac` (med) |  | raw × 0.00390625 factor |
| [0x11DE](#t11de) | 0x091DE | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_cl_integ_seed_clt` (med) |  | raw × 0.75 steps |
| [0x11E7](#t11e7) | 0x091E7 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_cl_ac_air_baro` (low) |  | raw × 0.75 steps |
| [0x11F0](#t11f0) | 0x091F0 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_cl_dec_map_thr_baro` (med) |  | raw × 0.359375 + 10 kPa |
| [0x11FF](#t11ff) | 0x091FF | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_cl_setpoint_seed_clt` (med) |  | raw × 0.75 steps |
| [0x1208](#t1208) | 0x09208 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_cl_setpoint_baro` (med) |  | raw × 0.75 steps |
| [0x121B](#t121b) | 0x0921B | 1D | 17 | byte | computed in function (`RL6`) |  | `idle_tipout_air_rpm` (med) |  | raw × 0.75 steps |
| [0x122C](#t122c) | 0x0922C | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `idle_tipout_air_clt_fac` (med) |  | raw × 0.00390625 factor |
| [0x1237](#t1237) | 0x09237 | 1D | 9 | byte | computed in function (`RL4`) |  | `idle_tipout_air_map_fac` (med) |  | raw × 0.00390625 factor |
| [0x1255](#t1255) | 0x09255 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_air_init_ect_curve` (med) |  | raw × 0.9375 steps |
| [0x1266](#t1266) | 0x09266 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_air_init_load_curve` (med) |  | raw × 0.025 factor |
| [0x127B](#t127b) | 0x0927B | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_target_curve` (high) |  | raw × 16 rpm |
| [0x128C](#t128c) | 0x0928C | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_target_curve_alt` (med) |  | raw × 16 rpm |
| [0x129D](#t129d) | 0x0929D | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `ign_idle_adv_ect` (med) |  | raw × 0.375 − 23 deg BTDC |
| [0x12A8](#t12a8) | 0x092A8 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `ign_idle_adv_ect_ingear` (final) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg |
| [0x12B3](#t12b3) | 0x092B3 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `ign_idle_adv_ac` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 ° |
| [0x12BC](#t12bc) | 0x092BC | 1D | 9 | byte | Mode target (byte) `0xe078` |  | `ign_idle_adv_ac_in_gear` (med) | Constant 11 (placeholder or unused feature). | raw × 0.375 ° |
| [0x1309](#t1309) | 0x09309 | 2D | 9x9 | byte | computed in function (`RL3`) | RPM / 32 (byte) `0xe169` | `knk_step_map_lo` (high) | Constant 0 (placeholder or unused feature). | raw × 0.375 °CA |
| [0x135A](#t135a) | 0x0935A | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `knk_step_map_mid` (high) |  | raw × 0.375 °CA |
| [0x13AB](#t13ab) | 0x093AB | 2D | 9x9 | byte | computed in function (`RL4`) | RPM / 32 (byte) `0xe169` | `knk_step_map_hi` (high) |  | raw × 0.375 °CA |
| [0x147A](#t147a) | 0x0947A | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `knk_window_start_load` (high) |  | raw °CA |
| [0x1497](#t1497) | 0x09497 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve` (high) |  | raw code |
| [0x14A0](#t14a0) | 0x094A0 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve_mid` (med) |  | raw code |
| [0x14A9](#t14a9) | 0x094A9 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve_high` (med) |  | raw code |
| [0x14BC](#t14bc) | 0x094BC | 2D | 20x5 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `knk_gain_map` (high) |  | raw code |
| [0x154A](#t154a) | 0x0954A | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_diag_ok_cnt_thr` (med) |  | raw count |
| [0x1564](#t1564) | 0x09564 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_bias_load` (med) |  | (raw − 128) × 0.0244141 % λ-factor |
| [0x156D](#t156d) | 0x0956D | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_bias_load_highspeed` (final) |  | (raw − 128) × 0.0244141 % λ-factor |
| [0x157B](#t157b) | 0x0957B | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_int_rpm` (high) |  | raw × 0.00305176 %/8ms |
| [0x1584](#t1584) | 0x09584 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_int_load` (high) |  | raw × 0.00390625 factor |
| [0x158F](#t158f) | 0x0958F | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_rpm` (high) |  | raw × 0.390625 % λ-factor |
| [0x159A](#t159a) | 0x0959A | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_decel` (final) | Constant 0 (placeholder or unused feature). | raw × 0.390625 % λ-factor |
| [0x15A3](#t15a3) | 0x095A3 | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_accel` (final) | Constant 0 (placeholder or unused feature). | raw × 0.390625 % λ-factor |
| [0x15AE](#t15ae) | 0x095AE | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `lam_fullload_target` (med) |  | raw × 0.0078125 factor |
| [0x15C2](#t15c2) | 0x095C2 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `lam_fullload_target_alt` (med) | Dormant (FD50.0 branch). | raw × 0.0078125 factor |
| [0x15DE](#t15de) | 0x095DE | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_fullload_delay` (med) |  | raw × 0.512 s |
| [0x15EA](#t15ea) | 0x095EA | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_test_step_rpm` (low) | Constant 0 (placeholder or unused feature). | raw × 0.00305176 %/8ms |
| [0x15F3](#t15f3) | 0x095F3 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_test_step_load` (low) | Constant 0 (placeholder or unused feature). | raw × 0.00390625 factor |
| [0x160E](#t160e) | 0x0960E | 2D | 9x9 | byte | Engine load, corrected (byte) `0xe26b` | RPM zoom (byte) `0xe16a` | `lam_rear_target_map` (med) |  | raw × 0.00977 V |
| [0x1687](#t1687) | 0x09687 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `lam_heater1_map_limit` (med) |  | raw × 0.359375 + 10 kPa |
| [0x1693](#t1693) | 0x09693 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `lam_heater2_map_limit` (low) | Constant 255 (placeholder or unused feature). | raw × 0.359375 + 10 kPa |
| [0x16AE](#t16ae) | 0x096AE | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_flow_gain_rpm` (low) |  | raw × 0.00390625 factor |
| [0x16B7](#t16b7) | 0x096B7 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_flow_gain_rpm_alt` (low) |  | raw × 0.00390625 factor |
| [0x16C0](#t16c0) | 0x096C0 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_pred_map_max` (low) |  | raw × 256 model counts |
| [0x16C9](#t16c9) | 0x096C9 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `load_lead_gain_load` (low) |  | raw × 0.00390625 factor |
| [0x16D2](#t16d2) | 0x096D2 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_lead_gain_accel` (final) |  | raw × 0.00390625 factor |
| [0x16DB](#t16db) | 0x096DB | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_lead_gain_decel` (final) |  | raw × 0.00390625 factor |
| [0x16E7](#t16e7) | 0x096E7 | 1D | 9 | byte | computed in function (`RL6`) |  | `load_pred_curve` (low) |  | raw × 0.0078125 factor |
| [0x1733](#t1733) | 0x09733 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `crank_rpm_subst_clt` (final) |  | raw × 2 rpm |
| [0x173F](#t173f) | 0x0973F | 1D | 9 | byte | computed in function (`RL5`) |  | `ign_crank_adv_warm` (high) |  | raw × 0.375 − 23 deg BTDC |
| [0x1748](#t1748) | 0x09748 | 1D | 9 | byte | computed in function (`RL4`) |  | `ign_crank_adv_cold` (high) |  | raw × 0.375 − 23 deg BTDC |
| [0x1752](#t1752) | 0x09752 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `crank_map_filt_coef` (low) |  | raw × 0.00390625 factor/sample |
| [0x175F](#t175f) | 0x0975F | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_accel_tbl` (med) |  | raw × 0.00292969 steps/(E44E>>8) |
| [0x1768](#t1768) | 0x09768 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_decel_coolant_tbl` (med) |  | raw × 0.00390625 factor |
| [0x1771](#t1771) | 0x09771 | 1D | 9 | byte | `0xe16d` (unidentified) |  | `idle_decel_persist_tbl` (med) |  | raw × 0.00390625 factor |
| [0x177E](#t177e) | 0x0977E | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_persist_rpm_tbl` (med) |  | (raw − 128) counts/32ms |
| [0x17F0](#t17f0) | 0x097F0 | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_settle_delay_tbl` (final) |  | raw × 0.008 s |
| [0x1801](#t1801) | 0x09801 | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_threshold_tbl` (low) |  | raw × 2.50112 V·samples |
| [0x1815](#t1815) | 0x09815 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `diag_cat_temp_ss_map` (med) |  | raw × 4 − 40 °C |
| [0x18C9](#t18c9) | 0x098C9 | 1D | 9 | byte | `0xe281` (unidentified) |  | `diag_cat_temp_vss_cool` (med) | Constant 0 (placeholder or unused feature). | raw × 4 °C |
| [0x18D2](#t18d2) | 0x098D2 | 1D | 17 | byte | `0xe18d` (unidentified) |  | `diag_cat_temp_heat_coef` (med) |  | raw × 0.00048828 1/s |
| [0x18E3](#t18e3) | 0x098E3 | 1D | 17 | byte | `0xe18d` (unidentified) |  | `diag_cat_temp_cool_coef` (med) |  | raw × 0.00048828 1/s |
| [0x1999](#t1999) | 0x09999 | 1D | 9 | byte | `0xe1c5` (unidentified) |  | `diag_mon_c_rear_trim_max` (med) | Constant 255 (placeholder or unused feature). | (raw − 128) E3F6 high byte (rear-O2 learned trim, signed; scaling open) |
| [0x19A2](#t19a2) | 0x099A2 | 1D | 9 | byte | `0xe1c5` (unidentified) |  | `diag_mon_c_rear_trim_min` (med) | Constant 0 (placeholder or unused feature). | (raw − 128) E3F6 high byte (rear-O2 learned trim, signed; scaling open) |
| [0x19AB](#t19ab) | 0x099AB | 1D | 17 | byte | computed in function (`RL7`) |  | `diag_mon_c_switch_interval_max` (med) | Constant 131 (placeholder or unused feature). | raw × 16 ms (mean O2 switch interval, E1C5 units) |
| [0x19D0](#t19d0) | 0x099D0 | 1D | 10 | byte | RPM x8 (word) `0xe43e` |  | `diag_mon_c_map_min_rpm` (high) | Constant 59 (placeholder or unused feature). | raw × 0.359375 + 10 kPa |
| [0x19DD](#t19dd) | 0x099DD | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `diag_misfire_map_min_clt_add` (high) |  | raw × 0.359375 kPa (increment; summed threshold = sum x 0.359 + 10 kPa) |
| [0x19E6](#t19e6) | 0x099E6 | 1D | 17 | byte | Air-mass related (byte) `0xe1ce` |  | `diag_misfire_map_min_rpm` (high) |  | raw × 0.359375 + 10 kPa |
| [0x19F7](#t19f7) | 0x099F7 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `diag_misfire_idle_spark_dev_max` (med) | Constant 40 (placeholder or unused feature). | raw × 0.375 deg crank (spark delta) |
| [0x1A02](#t1a02) | 0x09A02 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Load sensor raw / 4 (byte) `0xf76d` | `diag_misfire_torque_spark_dev_max` (med) |  | raw × 0.375 deg crank (spark delta) |
| [0x1AB6](#t1ab6) | 0x09AB6 | 2D | 9x5 | byte | 0xE43A scaled (byte) `0xe1cf` | Load sensor raw / 4 (byte) `0xf76d` | `diag_misfire_weight` (med) | Constant 255 (placeholder or unused feature). | raw weighted misfire count per event |
| [0x1B07](#t1b07) | 0x09B07 | 1D | 13 | byte | Load sensor raw / 4 (byte) `0xf76d` |  | `diag_misfire_map_transient_max` (high) |  | raw × 0.359375 kPa (MAP change) |
| [0x1B15](#t1b15) | 0x09B15 | 1D | 13 | byte | Load sensor raw / 4 (byte) `0xf76d` |  | `diag_misfire_accel_ref_filter_k` (high) |  | raw × 0.00390625 factor (raw/256) |
| [0x1B2D](#t1b2d) | 0x09B2D | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_mon_e_fuel_target_curve` (med) | Constant 0 (placeholder or unused feature). | raw × 0.0078125 + 1 fuel factor (1 + raw/128, as E352 byte) |
| [0x1B48](#t1b48) | 0x09B48 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_idle_air_clt` (med) |  | raw idle-air units (E392 high byte at full weight) |
| [0x1B59](#t1b59) | 0x09B59 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `fuel_afterstart_idle_air_t16` (med) |  | raw idle-air units (E392 high byte at full weight) |
| [0x1B6A](#t1b6a) | 0x09B6A | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `fuel_afterstart_idle_air_t32` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1B7B](#t1b7b) | 0x09B7B | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_idle_air_clt_atg` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1B8C](#t1b8c) | 0x09B8C | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `fuel_afterstart_idle_air_t16_atg` (med) |  | raw idle-air units (E392 high byte at full weight) |
| [0x1B9D](#t1b9d) | 0x09B9D | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `fuel_afterstart_idle_air_t32_atg` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1BAE](#t1bae) | 0x09BAE | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_idle_air_clt_ph3` (med) |  | raw idle-air units (E392 high byte at full weight) |
| [0x1BBF](#t1bbf) | 0x09BBF | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `fuel_afterstart_idle_air_t16_ph3` (med) |  | raw idle-air units (E392 high byte at full weight) |
| [0x1BD0](#t1bd0) | 0x09BD0 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `fuel_afterstart_idle_air_t32_ph3` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1BE1](#t1be1) | 0x09BE1 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_idle_air_clt_ph3_atg` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1BF2](#t1bf2) | 0x09BF2 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `fuel_afterstart_idle_air_t16_ph3_atg` (med) | Constant 5 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1C03](#t1c03) | 0x09C03 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `fuel_afterstart_idle_air_t32_ph3_atg` (med) | Constant 0 (placeholder or unused feature). | raw idle-air units (E392 high byte at full weight) |
| [0x1C18](#t1c18) | 0x09C18 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `idle_afterstart_target_t16` (med) |  | raw × 16 rpm (idle-target increment, E124 units) |
| [0x1C29](#t1c29) | 0x09C29 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `idle_afterstart_target_t16_atg` (med) | Constant 0 (placeholder or unused feature). | raw × 16 rpm (idle-target increment, E124 units) |
| [0x1C3C](#t1c3c) | 0x09C3C | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `idle_afterstart_target_t32` (med) | Constant 0 (placeholder or unused feature). | raw × 16 rpm (idle-target increment, E124 units) |
| [0x1C4D](#t1c4d) | 0x09C4D | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `idle_afterstart_target_t32_atg` (med) | Constant 0 (placeholder or unused feature). | raw × 16 rpm (idle-target increment, E124 units) |
| [0x1C64](#t1c64) | 0x09C64 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `ign_afterstart_idle_retard_t16` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg crank (retard) |
| [0x1C75](#t1c75) | 0x09C75 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | `ign_afterstart_idle_retard_t16_atg` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg crank (retard) |
| [0x1C86](#t1c86) | 0x09C86 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `ign_afterstart_idle_retard_t32` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg crank (retard) |
| [0x1C97](#t1c97) | 0x09C97 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | `ign_afterstart_idle_retard_t32_atg` (med) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg crank (retard) |
| [0x1CB8](#t1cb8) | 0x09CB8 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `ign_idle_retard_pwrsteer_clt` (med) |  | raw × 0.375 deg crank (retard) |
| [0x1CC6](#t1cc6) | 0x09CC6 | 1D | 9 | byte | `0xe6bf` (unidentified) |  | `fuel_restart_factor_curve` (low) |  | raw × 0.00390625 factor |
| [0x1CD4](#t1cd4) | 0x09CD4 | 1D | 9 | byte | computed in function (`RL4`) |  | `fuel_restart_factor_init_clt` (med) |  | raw × 0.00390625 factor (255 = no reduction) |
| [0x1CE4](#t1ce4) | 0x09CE4 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `aux_mode_duration_clt` (low) | Constant 0 (placeholder or unused feature). | raw timer counts (E029; tick not traced) |
| [0x1CF4](#t1cf4) | 0x09CF4 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_aux_mode_retard_map` (high) | Constant 0 (placeholder or unused feature). | raw × 0.375 deg crank (retard) |
| [0x1CFE](#t1cfe) | 0x09CFE | 1D | 17 | byte | Intake air temperature (byte) `0xe224` |  | `ign_iat_corr_curve` (med) |  | (raw − 128) × 0.375 deg |
| [0x1D1C](#t1d1c) | 0x09D1C | 1D | 9 | byte | `0xe231` (unidentified) |  | `out_heater_clt_thr_iat` (low) | Constant 0 (placeholder or unused feature). | raw × 0.625 − 40 degC |
| [0x1D25](#t1d25) | 0x09D25 | 1D | 9 | byte | RPM zoom 2 (byte) `0xe232` |  | `out_heater_batt_thr_rpm` (low) | Constant 172 (placeholder or unused feature). | raw × 0.03125 + 8 V |
| [0x1D38](#t1d38) | 0x09D38 | 1D | 9 | byte | RPM zoom 2 (byte) `0xe232` |  | `out_heater_idle_air_rpm` (low) | Constant 0 (placeholder or unused feature). | raw raw (E50C = raw x stage factor 10/20/30, added to E392) |
| [0x1D41](#t1d41) | 0x09D41 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_target_heater_clt` (low) | Constant 0 (placeholder or unused feature). | raw × 16 rpm |
| [0x1D4E](#t1d4e) | 0x09D4E | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `inj_prime_clt` (med) |  | raw × 4 ms |
| [0x1D59](#t1d59) | 0x09D59 | 1D | 9 | byte | `0xe27d` (unidentified) |  | `inj_prime_batt` (med) | Constant 128 (placeholder or unused feature). | raw × 0.0078125 factor |
| [0x1D62](#t1d62) | 0x09D62 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_crank_clt` (high) |  | raw × 1.02 ms |
| [0x1D73](#t1d73) | 0x09D73 | 1D | 9 | byte | computed in function (`RL6`) |  | `fuel_crank_rpm` (high) |  | raw × 0.0078125 factor |
| [0x1D7C](#t1d7c) | 0x09D7C | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_crank_decay` (med) |  | raw × 0.064 ms/TDC |
| [0x1D8D](#t1d8d) | 0x09D8D | 1D | 9 | byte | `0xe27d` (unidentified) |  | `fuel_crank_batt` (med) | Constant 128 (placeholder or unused feature). | raw × 0.0078125 factor |
| [0x1D97](#t1d97) | 0x09D97 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `inj_eoi_angle_wot` (final) |  | raw × 3 deg CA |
| [0x1DAB](#t1dab) | 0x09DAB | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `inj_eoi_angle_part` (final) |  | raw × 3 deg CA |
| [0x1DC5](#t1dc5) | 0x09DC5 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_extra_pulse_gain_clt` (med) | Constant 0 (placeholder or unused feature). | raw × 4 us per MAP count (~11.1 us/kPa) |
| [0x1DCE](#t1dce) | 0x09DCE | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `fuel_cut_cyl_step_delay` (final) |  | raw × 8 ms |
| [0x1DD8](#t1dd8) | 0x09DD8 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_start_events` (low) | Constant 16 (placeholder or unused feature). | raw TDC events |
| [0x1DE9](#t1de9) | 0x09DE9 | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `inj_pair_split_p01_map` (final) |  | raw × 0.0078125 factor |
| [0x1E3A](#t1e3a) | 0x09E3A | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `inj_pair_split_p23_map` (final) |  | raw × 0.0078125 factor |
| [0x1E8E](#t1e8e) | 0x09E8E | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_p23_clt2` (final) |  | raw × 0.0078125 factor |
| [0x1E97](#t1e97) | 0x09E97 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_p01_clt2` (final) |  | raw × 0.0078125 factor |
| [0x1EA0](#t1ea0) | 0x09EA0 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_p23_clt` (final) |  | raw × 0.0078125 factor |
| [0x1EA9](#t1ea9) | 0x09EA9 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_p01_clt` (final) |  | raw × 0.0078125 factor |
| [0x1EB2](#t1eb2) | 0x09EB2 | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_p23_cold` (final) |  | raw × 0.0078125 factor |
| [0x1EBB](#t1ebb) | 0x09EBB | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_p01_cold` (final) | Constant 128 (placeholder or unused feature). | raw × 0.0078125 factor |
| [0x1EC7](#t1ec7) | 0x09EC7 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_1` (med) |  | raw × 0.0625 factor |
| [0x1EE0](#t1ee0) | 0x09EE0 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_2` (med) |  | raw × 0.0625 factor |
| [0x1EF9](#t1ef9) | 0x09EF9 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_3` (med) |  | raw × 0.0625 factor |
| [0x1F12](#t1f12) | 0x09F12 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_4` (med) |  | raw × 0.0625 factor |
| [0x1F2B](#t1f2b) | 0x09F2B | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_5` (med) |  | raw × 0.0625 factor |
| [0x1F44](#t1f44) | 0x09F44 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_rate_map_1` (final) |  | raw × 0.000976562 1/TDC |
| [0x1F5D](#t1f5d) | 0x09F5D | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_rate_map_2` (final) |  | raw × 0.000976562 1/TDC |
| [0x1F76](#t1f76) | 0x09F76 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_rate_map_3` (final) |  | raw × 0.000976562 1/TDC |
| [0x1F8F](#t1f8f) | 0x09F8F | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_rate_map_4` (final) |  | raw × 0.000976562 1/TDC |
| [0x1FA8](#t1fa8) | 0x09FA8 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_rate_map_5` (final) |  | raw × 0.000976562 1/TDC |
| [0x1FC1](#t1fc1) | 0x09FC1 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_gain_accel` (high) |  | raw gain (E54E = dFilm x raw x E259 / 8192) |
| [0x1FD2](#t1fd2) | 0x09FD2 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_gain_decel` (med) |  | raw × 0.125 factor |
| [0x1FE3](#t1fe3) | 0x09FE3 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_rate_decel` (final) |  | raw × 0.000976562 1/TDC |
| [0x1FF4](#t1ff4) | 0x09FF4 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_crank_window` (low) |  | raw × 1.024 s |
| [0x1FFD](#t1ffd) | 0x09FFD | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_tipin_extra` (low) |  | raw × 0.125 factor |
| [0x2021](#t2021) | 0x0A021 | 1D | 9 | byte | After-start timer (byte) `0xe260` |  | `fuel_trans_as_add` (low) | Constant 0 (placeholder or unused feature). |  |
| [0x202A](#t202a) | 0x0A02A | 1D | 9 | byte | After-start timer (byte) `0xe260` |  | `fuel_trans_as_sub` (low) | Constant 0 (placeholder or unused feature). |  |
| [0x2037](#t2037) | 0x0A037 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_clt` (med) |  | raw × 0.0078125 factor |
| [0x2048](#t2048) | 0x0A048 | 1D | 17 | byte | Intake air temperature (byte) `0xe224` |  | `fuel_afterstart_hot_iat` (med) |  | raw × 0.0078125 factor |
| [0x205D](#t205d) | 0x0A05D | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_decay_period` (med) |  | raw TDC events |
| [0x206D](#t206d) | 0x0A06D | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_clt_alt` (med) | Constant 32 (placeholder or unused feature). | raw × 0.015625 + 0.5 factor |
| [0x2076](#t2076) | 0x0A076 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_clt` (med) |  | raw × 0.015625 + 0.5 factor |
| [0x2089](#t2089) | 0x0A089 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `fuel_warmup_load_map` (med) |  | (raw − 128) × 0.0078125 factor |
| [0x213D](#t213d) | 0x0A13D | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_load_weight` (med) |  | raw × 0.0078125 factor |
| [0x214E](#t214e) | 0x0A14E | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `fuel_fullload_enrich_map` (med) | Constant 32 (placeholder or unused feature). | raw × 0.015625 + 0.5 factor |
| [0x2202](#t2202) | 0x0A202 | 1D | 17 | byte | computed in function (`RL4`) |  | `fuel_fullload_enrich_clt` (med) |  | (raw − 128) × 0.015625 factor |
| [0x2213](#t2213) | 0x0A213 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `fuel_chargetemp_wt_rpm` (final) |  | raw × 0.00390625 factor |
| [0x2224](#t2224) | 0x0A224 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `fuel_chargetemp_wt_map` (final) |  | (raw − 128) × 0.0078125 factor |
| [0x222E](#t222e) | 0x0A22E | 1D | 9 | byte | computed in function (`RL4`) |  | `fuel_density_corr` (med) |  | raw × 0.00390625 + 1 factor |
| [0x223A](#t223a) | 0x0A23A | 1D | 9 | byte | computed in function (`RL5`) |  | `sens_map_model_frac` (med) |  | raw × 0.00390625 fraction of baro (E273 = raw x baro/256) |
| [0x225B](#t225b) | 0x0A25B | 1D | 9 | byte | computed in function (`RL4`) |  | `sens_tps_fullload_curve` (med) |  | raw × 0.392157 % |
| [0x2267](#t2267) | 0x0A267 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_baro_wot_offset` (final) |  | raw × 0.359375 kPa |
| [0x2271](#t2271) | 0x0A271 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `sens_tps_subst_curve` (med) |  | raw × 0.392157 % |
| [0x227D](#t227d) | 0x0A27D | 1D | 9 | byte | `0xe27b` (unidentified) |  | `diag_map_plaus_drop_limit` (final) |  | raw × 0.359375 kPa |
| [0x228E](#t228e) | 0x0A28E | 1D | 9 | byte | `0xe6c2` (unidentified) |  | `idle_target_batt_curve` (final) |  | raw × 16 rpm |
| [0x2297](#t2297) | 0x0A297 | 1D | 9 | byte | computed in function (`(shr r14,#0x8)`) |  | `inj_deadtime_batt` (high) |  | raw × 0.008 ms |
| [0x22A0](#t22a0) | 0x0A2A0 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `load_lowflag_thr_hi_curve` (med) | Constant 0 (placeholder or unused feature). | raw × 0.00390625 ratio |
| [0x22B1](#t22b1) | 0x0A2B1 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `load_lowflag_thr_lo_curve` (med) | Constant 0 (placeholder or unused feature). | raw × 0.00390625 ratio |
| [0x22CC](#t22cc) | 0x0A2CC | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `vss_plaus_load_curve` (med) | Constant 0 (placeholder or unused feature). | raw × 0.359375 + 10 kPa |
| [0x22E4](#t22e4) | 0x0A2E4 | 1D | 9 | byte | `0xe281` (unidentified) |  | `vss_speed_ratelimit_curve` (med) |  | raw km/h per 64ms |
| [0x22FB](#t22fb) | 0x0A2FB | 2D | 9x9 | byte | RPM x8 (word) `0xe43e` | computed in function (`RL7`) | `ign_altmode_request_map` (final) | All zeros in this calibration. Used by the probable knock function. | raw counts |
| [0x2582](#t2582) | 0x0A582 | 2D | 20x9 | word | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `lam_purge_flow_map` (med) | Word map RPM x load, 1470-63109, rising with both: air-flow / charge model candidate. | raw purge counts |
| [0x27B8](#t27b8) | 0x0A7B8 | 1D | 9 | word | computed in function (`RL4`) |  | `idle_ff_fallback_curve` (low) | Constant 0 (placeholder or unused feature). | raw × 0.00292969 steps |
| [0x27E2](#t27e2) | 0x0A7E2 | 1D | 9 | word | RPM / 32 (byte) `0xe169` |  | `knk_diag_noise_curve` (med) |  | raw A/D counts |
| [0x27F4](#t27f4) | 0x0A7F4 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_cl_delay_clt` (low) |  | raw × 0.512 s |
| [0x2812](#t2812) | 0x0A812 | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | `lam_int_window_lo` (low) | Constant 65535 (placeholder or unused feature). | raw TDC events |
| [0x2834](#t2834) | 0x0A834 | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | `lam_int_window_hi` (low) | Constant 0 (placeholder or unused feature). | raw TDC events |
| [0x2862](#t2862) | 0x0A862 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_rear_delay_clt_curve` (med) |  | raw TDC events |
| [0x288C](#t288c) | 0x0A88C | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_heater2_delay` (low) |  | raw TDC events |
| [0x28B6](#t28b6) | 0x0A8B6 | 1D | 17 | word | Idle-related target (byte) `0xe26e` |  | `load_throttle_area` (low) |  | raw area counts |
| [0x28D8](#t28d8) | 0x0A8D8 | 1D | 9 | word | computed in function (`(shr r13,#0x8)`) |  | `load_iac_area` (low) |  | raw × 0.0625 area counts |
| [0x296C](#t296c) | 0x0A96C | 1D | 17 | word | Air charge snapshot (byte) `0xe1bb` |  | `diag_mon_a_lam_drop_max` (med) | Constant 65535 (placeholder or unused feature). | raw × 3.05176e-05 lambda factor delta (raw/32768) |
| [0x298E](#t298e) | 0x0A98E | 1D | 17 | word | Air charge snapshot (byte) `0xe1bb` |  | `diag_mon_a_lam_rise_max` (med) | Constant 65535 (placeholder or unused feature). | raw × 3.05176e-05 lambda factor delta (raw/32768) |
| [0x29E6](#t29e6) | 0x0A9E6 | 2D | 17x13 | word | Air-mass related (byte) `0xe1ce` | Load sensor raw / 4 (byte) `0xf76d` | `diag_misfire_accel_thr` (med) |  |  |
| [0x2BA0](#t2ba0) | 0x0ABA0 | 2D | 17x13 | word | Air-mass related (byte) `0xe1ce` | Load sensor raw / 4 (byte) `0xf76d` | `diag_misfire_accel_thr_atgbx` (med) | Constant 0 (placeholder or unused feature). |  |
| [0x2D68](#t2d68) | 0x0AD68 | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | `start_phase2_end` (med) |  | raw TDC events since start (E4E2) |
| [0x2D8A](#t2d8a) | 0x0AD8A | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | `start_phase3_end` (med) | Constant 0 (placeholder or unused feature). | raw TDC events since start (E4E2) |
| [0x2DAC](#t2dac) | 0x0ADAC | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | `start_phase4_end` (med) | Constant 0 (placeholder or unused feature). | raw TDC events since start (E4E2) |
| [0x2DCE](#t2dce) | 0x0ADCE | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | `start_phase5_end` (med) | Constant 0 (placeholder or unused feature). | raw TDC events since start (E4E2) |
| [0x2DF0](#t2df0) | 0x0ADF0 | 1D | 17 | word | computed in function (`RL4`) |  | `start_phase1_end` (med) | Constant 0 (placeholder or unused feature). | raw TDC events since start (E4E2) |
| [0x2E68](#t2e68) | 0x0AE68 | 1D | 33 | word | A/D raw 0xF98C (10-bit) `[0xf98c]` |  | `sens_coolant_curve` (high) | Coolant thermistor curve: A/D counts (axis 0x2E24) -> 16-bit temperature value. | raw × 0.003125 − 55 °C |
| [0x2ECC](#t2ecc) | 0x0AECC | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_crank` (med) |  | raw E54C fuel units |
| [0x2EDE](#t2ede) | 0x0AEDE | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_up` (med) |  | raw E54C fuel units |
| [0x2EF0](#t2ef0) | 0x0AEF0 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_down` (med) |  | raw E54C fuel units |
| [0x2F02](#t2f02) | 0x0AF02 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_tipin_thresh_2` (low) |  | raw E54C fuel units |
| [0x2F40](#t2f40) | 0x0AF40 | 1D | 17 | word | computed in function (`RL6`) |  | `vss_rough_road_var_thr` (med) | Constant 0 (placeholder or unused feature). | raw × 0.00152588 % period variation (raw/65536 x 100) |
| [prog 0x5FA0](#t5fa0) | 0x11FA0 | 1D | 33 | word | A/D raw 0xF982 (word) `[0xf982]` |  | `sens_iat_curve_a` (high) | Air-temperature thermistor curve (program flash 0x11FA0, not in the calibration). | raw × 0.003125 − 55 degC |
| [prog 0x5FF4](#t5ff4) | 0x11FF4 | 1D | 33 | word | A/D raw 0xF982 (word) `[0xf982]` |  | `sens_iat_curve_b` (high) | Air-temperature thermistor curve, variant (program flash 0x11FF4). | raw × 0.003125 − 55 degC |

## Table data

<a id="t02ee"></a>
### 0x02EE · 1D 9 byte · `obd_pid04_baro_curve`

- File offset 0x082EE; read by function(s) 0x124488 at 0x1244A6
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Barometric normalisation factor for OBD PID 0x04 calculated load: 1.0 at sea level, rising to 2.0 at low baro.
- Values (high): raw × 0.0078125 factor. 0x124488: (curve·E484)>>7 rounded, then divided by curve 0x02F7(RPM) -> E09E (PID 0x04). 128 = x1.0; at baro byte 255 the curve is 128, at <=96 it is 255.
- Row input: barometric pressure byte ~E7F8 (= 255 - load_baro_inv), MAP-byte units (0xE29F); raw × 0.359375 + 10 kPa
- Evidence: 0x124488: E29F = ~E7F8; lib_interp1d_u8_equidistant(0x2EE,0x5AC2,~E7F8); uVar1 = curve*E484; (uVar1>>7)+round bit; divide by interp1d_u8(0x2F7); clamp 255 -> E09E.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 225 | 186 | 159 | 139 | 128 |

<a id="t02f7"></a>
### 0x02F7 · 1D 20 byte · `obd_pid04_fullload_flow_curve`

- File offset 0x082F7; read by function(s) 0x124488 at 0x1244EC
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Modeled air flow (E484 high byte) that corresponds to 100 % OBD PID 0x04 load, vs RPM; PID04 divisor.
- Values (med): raw air-flow counts. 0x124488: PID04 = E484·baro_factor/128 / curve; with E484 = flow byte<<8, PID04 = 255 (100 %) when the modeled flow byte (diag_model_load, 0x133E1E: charge x RPM) ~= curve value. Flow byte itself has no physical unit (a.u.).
- Evidence: 0x124488: lib_axis_save_x (shared RPM axis 0x2550); uVar4 = lib_interp1d_u8(0x2F7); lib_div_u32_u16_sat(E484*f>>7, uVar4); clamp 0xFF -> E09E. 0x133E1E: E18D = charge·RPM/32·gain, E484 = lerp(E484, E18D<<8).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 26 | 33 | 43 | 54 | 64 | 73 | 86 | 95 | 103 | 113 | 138 | 153 | 167 | 185 | 202 | 217 | 237 | 248 | 255 |

<a id="t032b"></a>
### 0x032B · 1D 9 byte · `crank_phase_dmap_max`

- File offset 0x0832B; read by function(s) 0x125BD0 at 0x125D64
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Maximum MAP deviation from the snapshot E0A9 allowed for the crank-phase steady-state condition FD18.4, vs baro-compensated MAP.
- Values (high): raw × 0.359375 kPa. 0x125BD0: |E0A9 - E26C| (lib 0x13E6F0) must be <= curve value, else FD18.4 cleared; MAP raw delta, 1 count = 92/256 kPa.
- Row input: MAP + E7F8*cal 0x311/256 (cal 0x311 = 0, so plain MAP E26C) (0xE26C); raw × 0.359375 + 10 kPa
- Evidence: 0x125BD0: RL7 = sat(E26C + E7F8*cal 0x311/256) (125c04-125c1e, cal 0x311 = 0); 125d4c absdiff(E0A9,E26C); 125d5a-125d6c lookup 0x32B (step 0x5AC2) on RL7, cmpb -> jmp clear FD18.4.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 27 | 27 | 27 | 27 | 31 | 38 | 44 | 50 | 56 |

<a id="t037f"></a>
### 0x037F · 1D 9 byte · `lam_purge_factor_rate_rpm`

- File offset 0x0837F; read by function(s) 0x126CF6 at 0x126D66
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Per-call filter coefficient with which the purge fuel factor E0B2 follows its target E0B8, vs RPM.
- Values (high): raw × 0.00390625 factor. 0x126CF6 (from purge task 0x1263AA, 64 ms): if |E0B8-E0B2|·coef < 256 E0B2 steps by 1 count, else E0B2 = lerp(E0B2, E0B8, coef/256). Filter coefficient raw/256 per 64 ms call.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x126CF6: bVar8 = interp1d_u8_equidistant(0x37F,0x5AC2,E16A); if absdiff(E0B8,E0B2)*bVar8 < 0x100 step ±1 else lib_lerp_u16(E0B2,E0B8,bVar8<<8). 0x1263AA is task 3 (64 ms).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 15 | 18 | 21 | 21 | 21 | 21 | 24 | 27 | 27 |

<a id="t039c"></a>
### 0x039C · 2D 20x9 byte · `ign_base_map`

- File offset 0x0839C; read by function(s) 0x126F76 at 0x12700A
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, flags FD50.8=0 / FD26.6=0 (the normal case).
- What it is: Main base spark advance over RPM x load (MAP E26C), the live map (FD50.0 = FD50.8 = FD26.6 = 0).
- Values (high): raw × 0.375 − 23 deg BTDC. 0x126F76: lib_interp2d_u8(0x39C) is the base of E0BF; E0BF = clamp(base + blended after-start/coolant corrections, 0..255); E0BF is the first term of the run-mode sum in 0x12BAA0 -> E380 -> E0FB..E0FE (absolute advance byte). Range 58..170 = -1.25..40.75 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x126F76 (interp2d 0x39C, sum and clamp 0x1270D4..0x1270EA, store E0BF); 0x12BAA0 mode 1 sum starts with ign_base_adv; OBD PID 0x0E 0x12500E

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 74 | 74 | 74 | 85 | 86 | 76 | 65 | 60 | 58 |
| **750** | 74 | 74 | 74 | 84 | 86 | 77 | 65 | 60 | 58 |
| **848** | 82 | 82 | 82 | 84 | 90 | 79 | 68 | 61 | 60 |
| **1000** | 84 | 84 | 90 | 100 | 106 | 94 | 77 | 68 | 63 |
| **1200** | 92 | 92 | 108 | 122 | 127 | 106 | 84 | 71 | 67 |
| **1400** | 106 | 110 | 122 | 139 | 131 | 113 | 93 | 82 | 74 |
| **1600** | 112 | 111 | 130 | 143 | 134 | 118 | 98 | 84 | 78 |
| **1900** | 120 | 130 | 148 | 150 | 142 | 132 | 108 | 93 | 82 |
| **2100** | 124 | 131 | 148 | 154 | 147 | 135 | 111 | 96 | 90 |
| **2250** | 126 | 133 | 149 | 167 | 161 | 132 | 119 | 105 | 95 |
| **2450** | 129 | 134 | 149 | 167 | 162 | 141 | 120 | 104 | 89 |
| **2900** | 138 | 139 | 156 | 170 | 163 | 146 | 125 | 108 | 89 |
| **3200** | 142 | 144 | 156 | 170 | 162 | 143 | 124 | 109 | 96 |
| **3500** | 148 | 151 | 156 | 168 | 159 | 137 | 117 | 105 | 101 |
| **3900** | 153 | 155 | 162 | 170 | 148 | 124 | 111 | 100 | 104 |
| **4200** | 156 | 158 | 162 | 169 | 150 | 128 | 116 | 105 | 107 |
| **4450** | 159 | 162 | 165 | 167 | 150 | 129 | 121 | 112 | 112 |
| **4900** | 162 | 167 | 170 | 170 | 158 | 136 | 129 | 119 | 116 |
| **5301** | 166 | 168 | 170 | 170 | 165 | 143 | 129 | 119 | 114 |
| **6001** | 168 | 168 | 170 | 170 | 165 | 158 | 144 | 139 | 135 |

<a id="t0450"></a>
### 0x0450 · 2D 20x9 byte · `ign_base_map_alt`

- File offset 0x08450; read by function(s) 0x126F76 at 0x127026
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, FD50.8=1 / FD26.6=0. Constant 63 everywhere (placeholder).
- What it is: Alternate base spark map selected by FD50.8 (dormant staged alt-mode 0x13C03E, cal 0x33E.0 = 0); flat 63 = about TDC.
- Values (high): raw × 0.375 − 23 deg BTDC. 0x126F76: same lookup and use as 0x039C when FD50.8=1 and FD26.6=0. All cells 63 = 0.6 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x126F76 branch FD50.8 && !FD26.6 -> lib_interp2d_u8(0x450); FD50.8 only set by 0x13C03E, gated off by cal 0x33E.0 = 0 (car 0xC6, bit0 = 0)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **750** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **848** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1000** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1400** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1600** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2100** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2250** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2450** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3500** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4450** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **5301** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **6001** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |

<a id="t0504"></a>
### 0x0504 · 2D 20x9 byte · `ign_base_map_lpg`

- File offset 0x08504; read by function(s) 0x126F76 at 0x126FFE
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, FD50.8=0 / FD26.6=1.
- What it is: Base spark advance when FD26.6 (LPG-ECU information input, A/D ch0 0xF980, enabled by cal 0x338.2) is set; replaces 0x039C.
- Values (high): raw × 0.375 − 23 deg BTDC. 0x126F76: same lookup and use as 0x039C when FD26.6=1 and FD50.8=0. Range 63..193 = 0.6..49.4 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x126F76 branch !FD50.8 && FD26.6 -> lib_interp2d_u8(0x504); FD26.6 written by 0x12B43E (FIRMWARE 1.1 row 12: LPG ECU information, high name / med map role)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 95 | 95 | 95 | 95 | 84 | 79 | 76 | 63 | 63 |
| **750** | 95 | 95 | 95 | 95 | 84 | 79 | 76 | 63 | 63 |
| **848** | 95 | 95 | 95 | 95 | 91 | 79 | 76 | 74 | 63 |
| **1000** | 137 | 134 | 123 | 109 | 109 | 102 | 90 | 77 | 72 |
| **1200** | 145 | 144 | 145 | 128 | 122 | 109 | 92 | 83 | 77 |
| **1400** | 157 | 156 | 154 | 134 | 125 | 113 | 94 | 89 | 80 |
| **1600** | 168 | 168 | 162 | 140 | 128 | 117 | 96 | 95 | 82 |
| **1900** | 183 | 178 | 172 | 153 | 142 | 131 | 103 | 107 | 90 |
| **2100** | 173 | 165 | 163 | 150 | 151 | 134 | 105 | 109 | 95 |
| **2250** | 179 | 171 | 170 | 158 | 150 | 136 | 110 | 111 | 94 |
| **2450** | 181 | 174 | 173 | 162 | 150 | 136 | 114 | 112 | 95 |
| **2900** | 180 | 176 | 176 | 161 | 150 | 135 | 122 | 115 | 99 |
| **3200** | 180 | 174 | 174 | 153 | 146 | 138 | 124 | 100 | 91 |
| **3500** | 179 | 171 | 171 | 155 | 147 | 140 | 126 | 103 | 94 |
| **3900** | 189 | 189 | 166 | 157 | 145 | 142 | 134 | 107 | 100 |
| **4200** | 192 | 192 | 167 | 158 | 144 | 142 | 132 | 115 | 102 |
| **4450** | 193 | 193 | 164 | 156 | 144 | 140 | 127 | 119 | 106 |
| **4900** | 189 | 189 | 161 | 153 | 147 | 137 | 125 | 121 | 112 |
| **5301** | 186 | 186 | 161 | 155 | 145 | 136 | 127 | 122 | 114 |
| **6001** | 184 | 184 | 162 | 128 | 107 | 85 | 82 | 81 | 78 |

<a id="t05b8"></a>
### 0x05B8 · 2D 20x9 byte · `ign_base_map_alt_lpg`

- File offset 0x085B8; read by function(s) 0x126F76 at 0x12701A
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, FD50.8=1 (knock flagged) / FD26.6=1.
- What it is: Alternate base spark map for FD50.8 and FD26.6 both set (dormant); flat 63 = about TDC.
- Values (high): raw × 0.375 − 23 deg BTDC. 0x126F76: same lookup and use as 0x039C when FD50.8=1 and FD26.6=1. All cells 63. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x126F76 branch FD50.8 && FD26.6 -> lib_interp2d_u8(0x5B8)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **750** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **848** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1000** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1400** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1600** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **1900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2100** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2250** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2450** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **2900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3500** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **3900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4200** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4450** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **4900** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **5301** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |
| **6001** | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 63 |

<a id="t066c"></a>
### 0x066C · 1D 20 byte · `ign_wot_add_curve`

- File offset 0x0866C; read by function(s) 0x126F76 at 0x12703C
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Additive spark correction over RPM, when FD6C.6 && FD2E.B && !FD50.0.
- What it is: Extra spark advance over RPM added to the base map at wide-open throttle once open-loop full-load enrichment is established.
- Values (high): raw × 0.375 deg. 0x126F76: base += lib_interp1d_u8(0x66C) (unsigned, added to the absolute base advance before the blend/clamp) when FD6C.6 (WOT, set by sens_tps_relative 0x13B560) && FD2E.B && !FD50.0. FD2E.B is set in lam_state_machine 0x130026 (0x1302B2..0x1302C4) only while FD6C.6 and lambda factor E3D6>>8 >= cal 0x1558 (187). Values 0..3 = 0..1.125 deg at 1400..2450 rpm.
- Evidence: 0x126F76 asm 0x127030 jnb 0xfd2e.0xb; add to uVar6 base; 0x1302C4 bset 0xfd2e.0xb after cmp E3D6>>8 vs cal 0x1558 under jnb 0xfd6c.0x6

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 1 | 2 | 3 | 2 | 2 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0680"></a>
### 0x0680 · 2D 9x9 byte · `ign_afterstart_corr_map`

- File offset 0x08680; read by function(s) 0x126F76 at 0x12705A
- Rows: computed in function (`RL7`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: computed in function (`RL6`); axis prog 0x5AC8 (equidistant step 32, 9 pts)
- Signed spark correction (value-128), RPM-zoom 0xE16A x scaled load; used when coolant-at-start > cal 0x345 (0 here, so practically always).
- What it is: After-start spark correction over RPM x normalised load, weighted in by E1E5 (255 right after start, decays to 0), selected when coolant-at-start E1E3 > cal 0x345 (0: practically always).
- Values (high): (raw − 128) × 0.375 deg. 0x126F76: a = EQ2D(0x680, steps prog 0x5AC7/0x5AC8 = 32/32)(E2A2, E2A3) - 128; E0BF = clamp(base + (E1E5*a + (255-E1E5)*b)/255). Signed raw advance steps of 0.375 deg. Range 88..128 = -15..0 deg (retard only).
- Row input: E2A2 ign_rpm_zoom_axis = sat(2*E16A), E16A = clamp(2*rpm/32 - 50): rpm = 8*raw + 800, saturates at about 2840 rpm (rows every 256 rpm) (0xE2A2); raw × 8 + 800 rpm
- Column input: E2A3 ign_load_norm_axis = min(256*E26C/(255-E7F8), 255) (lib_div_u16_q8): MAP raw relative to ambient pressure raw (255-E7F8 = baro in MAP byte units), 256 = ambient; ratio of raw bytes, not of kPa (MAP raw has a +10 kPa offset) (0xE2A3); raw × 0.390625 % of baro (raw ratio)
- Evidence: 0x126F76: ign_rpm_zoom_axis = lib_add_u8_sat(E16A,E16A); ign_load_norm_axis = lib_div_u16_q8(E26C, 0xFF-E7F8); lib_interp2d_u8_equidistant(0x680,0x5ac7,E2A2,E2A3) (row = 3rd arg: param_1 + (p3/step)*rowlen); (char)(cVar5-0x80) * E1E5; crank_calc_rpm 0x132042: E16A = 2*E169-0x32 clamp

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **32** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **64** | 128 | 128 | 112 | 106 | 110 | 128 | 128 | 128 | 128 |
| **96** | 128 | 120 | 94 | 96 | 96 | 128 | 128 | 128 | 128 |
| **128** | 128 | 120 | 88 | 88 | 96 | 128 | 128 | 128 | 128 |
| **160** | 128 | 120 | 88 | 88 | 96 | 128 | 128 | 128 | 128 |
| **192** | 128 | 120 | 88 | 88 | 96 | 128 | 128 | 128 | 128 |
| **224** | 128 | 120 | 101 | 101 | 96 | 128 | 128 | 128 | 128 |
| **255** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t06d1"></a>
### 0x06D1 · 2D 9x9 byte · `ign_afterstart_corr_map_cold`

- File offset 0x086D1; read by function(s) 0x126F76 at 0x127072
- Rows: computed in function (`RL7`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: computed in function (`RL6`); axis prog 0x5AC8 (equidistant step 32, 9 pts)
- Same as 0x0680, used when coolant-at-start <= cal 0x345.
- What it is: After-start spark correction used instead of 0x0680 when coolant-at-start E1E3 <= cal 0x345 (0, i.e. only at -40 C raw 0); all 128 = neutral here.
- Values (high): (raw − 128) × 0.375 deg. 0x126F76: identical use to 0x0680 (EQ2D(0x6D1, 0x5AC7)(E2A2, E2A3) - 128, weighted by E1E5). All cells 128 = 0 deg.
- Row input: E2A2 ign_rpm_zoom_axis = sat(2*E16A), E16A = clamp(2*rpm/32 - 50): rpm = 8*raw + 800, saturates at about 2840 rpm (rows every 256 rpm) (0xE2A2); raw × 8 + 800 rpm
- Column input: E2A3 ign_load_norm_axis = min(256*E26C/(255-E7F8), 255) (lib_div_u16_q8): MAP raw relative to ambient pressure raw (255-E7F8 = baro in MAP byte units), 256 = ambient; ratio of raw bytes, not of kPa (MAP raw has a +10 kPa offset) (0xE2A3); raw × 0.390625 % of baro (raw ratio)
- Evidence: 0x126F76: if (cal 0x345 < E1E3) 0x680 else 0x6D1, same call and blend

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **32** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **64** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **96** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **128** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **160** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **192** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **224** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **255** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t0722"></a>
### 0x0722 · 2D 17x9 byte · `ign_warmup_corr_map`

- File offset 0x08722; read by function(s) 0x126F76 at 0x127096
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACB (equidistant step 16, 17 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ACC (equidistant step 32, 9 pts)
- Signed spark correction (value-128) over coolant x load; blended with 0x0680 by 0xE1E5; forced 0 when FD50.0.
- What it is: Coolant (warm-up) spark correction over coolant x MAP, the steady-state term of the after-start blend (weight 255-E1E5); 0 when FD50.0.
- Values (high): (raw − 128) × 0.375 deg. 0x126F76: b = EQ2D(0x722, steps prog 0x5ACB/0x5ACC = 16/32)(E225, E26C) - 128 (0 if FD50.0); E0BF = clamp(base + (E1E5*a + (255-E1E5)*b)/255). Range 128..141 = 0..+4.9 deg (advance when cold).
- Evidence: 0x126F76: lib_interp2d_u8_equidistant(0x722,0x5acb,sens_coolant,sens_map); local_a + -0x80; (0xff-E1E5)*local_a; prog 0x5ACB = 0x10, 0x5ACC = 0x20

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 |
| **16** | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 |
| **32** | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 |
| **48** | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 | 141 |
| **64** | 141 | 141 | 141 | 141 | 141 | 141 | 128 | 128 | 128 |
| **80** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **96** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **112** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **128** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **144** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **160** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **176** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **192** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **208** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **224** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **240** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **255** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t07bb"></a>
### 0x07BB · 2D 20x9 byte · `ign_base_map_gear`

- File offset 0x087BB; read by function(s) 0x126F76 at 0x126FEA
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance used only when FD50.0 is set. FD50.0 needs option bit 0x33A.7, which is 0 here: dormant. Values 1-42, not in the same range as the live maps.
- What it is: Base spark advance used instead of all others when FD50.0 (dormant gear-dependent mode: reverse switch P2.5 / RPM-speed ratio E282, option cal 0x33A.7 = 0 in E2 and car).
- Values (high): raw × 0.375 − 23 deg BTDC. 0x126F76: lib_interp2d_u8(0x7BB) taken as the base exactly like 0x039C (same absolute advance unit; the WOT add 0x066C and coolant term 0x0722 are skipped when FD50.0). Values 1..42 decode to -22.6..-7.25 deg BTDC: implausible as live advance, consistent with the map being unused calibration data. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x126F76 first branch (FD50 & 1) -> lib_interp2d_u8(0x7bb); FIRMWARE 9.1 P2.5 row and cal 0x033A table

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 6 | 6 | 5 | 5 | 6 | 5 | 4 | 3 | 1 |
| **750** | 9 | 9 | 8 | 8 | 6 | 5 | 4 | 3 | 1 |
| **848** | 14 | 14 | 16 | 16 | 11 | 9 | 6 | 4 | 1 |
| **1000** | 16 | 24 | 31 | 24 | 23 | 16 | 13 | 7 | 4 |
| **1200** | 18 | 26 | 32 | 27 | 24 | 21 | 16 | 13 | 9 |
| **1400** | 18 | 26 | 32 | 27 | 24 | 21 | 16 | 13 | 9 |
| **1600** | 18 | 26 | 32 | 27 | 24 | 21 | 16 | 13 | 9 |
| **1900** | 18 | 30 | 35 | 30 | 26 | 25 | 19 | 16 | 11 |
| **2100** | 18 | 30 | 36 | 32 | 30 | 27 | 23 | 17 | 12 |
| **2250** | 18 | 30 | 36 | 32 | 30 | 27 | 23 | 17 | 12 |
| **2450** | 18 | 30 | 37 | 32 | 30 | 27 | 23 | 17 | 13 |
| **2900** | 20 | 31 | 38 | 32 | 30 | 28 | 26 | 21 | 19 |
| **3200** | 20 | 31 | 38 | 32 | 30 | 28 | 26 | 21 | 20 |
| **3500** | 20 | 31 | 38 | 33 | 30 | 28 | 27 | 23 | 22 |
| **3900** | 20 | 31 | 36 | 32 | 30 | 28 | 26 | 21 | 21 |
| **4200** | 20 | 31 | 36 | 32 | 30 | 28 | 26 | 21 | 21 |
| **4450** | 23 | 29 | 37 | 33 | 31 | 29 | 26 | 22 | 19 |
| **4900** | 26 | 29 | 40 | 35 | 33 | 30 | 26 | 22 | 21 |
| **5301** | 27 | 29 | 42 | 36 | 34 | 31 | 26 | 22 | 21 |
| **6001** | 28 | 29 | 40 | 39 | 37 | 35 | 32 | 28 | 26 |

<a id="t086f"></a>
### 0x086F · 2D 20x9 byte · `fuel_ve_map`

- File offset 0x0886F; read by function(s) 0x126F76 at 0x126F98
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Output 0xE0BE (RPM x load), computed in the spark function when FD50.9=0 but read only by `fuel_calc_base` 0x13A586 and `diag_model_load` 0x133E1E: a fuel/load table (ERRATA).
- What it is: Volumetric-efficiency factor (RPM x MAP) multiplying the MAP-based base fuel E54C; active when FD50.9 = 0.
- Values (high): raw × 0.00390625 + 0.5 factor. 0x13A586: E54C = (m3/2)*(256 + 2*E0BE)/256 = m3*(128+raw)/256 (m3 = MAP/baro/density/E352 term); raw 128 = 1.0, relative factor.
- Evidence: 0x126F76 126f84-126f9c: axis 0x5ADB on E26C, lookup 0x86F -> E0BE; 0x13A586: lib_mul_u16_q8_sat16((m3+1)>>1, E0BE*2 + 0x100) -> fuel_base E54C.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 130 | 112 | 102 | 102 | 103 | 106 | 110 | 127 | 129 |
| **750** | 130 | 103 | 104 | 108 | 109 | 112 | 115 | 130 | 134 |
| **848** | 140 | 103 | 108 | 109 | 110 | 113 | 116 | 128 | 132 |
| **1000** | 155 | 120 | 106 | 108 | 111 | 115 | 118 | 129 | 133 |
| **1200** | 160 | 132 | 111 | 114 | 116 | 118 | 121 | 136 | 138 |
| **1400** | 168 | 135 | 115 | 115 | 113 | 116 | 118 | 132 | 134 |
| **1600** | 170 | 136 | 116 | 118 | 120 | 122 | 125 | 138 | 140 |
| **1900** | 200 | 110 | 108 | 113 | 115 | 119 | 122 | 134 | 136 |
| **2100** | 245 | 132 | 123 | 123 | 124 | 127 | 128 | 141 | 143 |
| **2250** | 230 | 126 | 130 | 128 | 129 | 131 | 133 | 145 | 147 |
| **2450** | 170 | 119 | 121 | 122 | 125 | 128 | 130 | 145 | 147 |
| **2900** | 125 | 93 | 101 | 107 | 112 | 117 | 120 | 135 | 164 |
| **3200** | 190 | 106 | 112 | 116 | 118 | 122 | 125 | 142 | 149 |
| **3500** | 200 | 110 | 116 | 122 | 125 | 128 | 130 | 145 | 144 |
| **3900** | 215 | 142 | 143 | 140 | 142 | 145 | 149 | 152 | 143 |
| **4200** | 227 | 138 | 141 | 142 | 143 | 150 | 153 | 150 | 155 |
| **4450** | 199 | 133 | 141 | 143 | 153 | 159 | 154 | 155 | 166 |
| **4900** | 183 | 116 | 122 | 126 | 143 | 140 | 140 | 136 | 136 |
| **5301** | 175 | 125 | 121 | 117 | 118 | 119 | 122 | 124 | 126 |
| **6001** | 154 | 92 | 85 | 99 | 100 | 104 | 109 | 109 | 111 |

<a id="t0923"></a>
### 0x0923 · 2D 20x9 byte · `fuel_ve_map_alt`

- File offset 0x08923; read by function(s) 0x126F76 at 0x126FA6
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- As 0x086F, used when FD50.9=1.
- What it is: Alternate VE factor map used instead of 0x086F when FD50.9 = 1.
- Values (high): raw × 0.00390625 + 0.5 factor. 0x13A586: E54C = (m3/2)*(256 + 2*E0BE)/256 = m3*(128+raw)/256 (m3 = MAP/baro/density/E352 term); raw 128 = 1.0, relative factor.
- Evidence: 0x126F76 126f90-126faa: jb FD50.9 -> lookup 0x923 -> E0BE; same use as 0x086F in 0x13A586.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 74 | 74 | 72 | 80 | 86 | 89 | 87 | 91 | 99 |
| **750** | 113 | 89 | 93 | 89 | 98 | 98 | 102 | 100 | 108 |
| **848** | 135 | 107 | 106 | 106 | 114 | 108 | 107 | 106 | 98 |
| **1000** | 133 | 141 | 141 | 141 | 129 | 124 | 122 | 110 | 111 |
| **1200** | 128 | 134 | 134 | 135 | 125 | 120 | 119 | 108 | 110 |
| **1400** | 130 | 130 | 121 | 128 | 120 | 116 | 116 | 109 | 117 |
| **1600** | 131 | 126 | 108 | 121 | 115 | 111 | 112 | 110 | 124 |
| **1900** | 135 | 131 | 112 | 125 | 117 | 113 | 115 | 111 | 127 |
| **2100** | 130 | 132 | 122 | 129 | 121 | 116 | 114 | 111 | 155 |
| **2250** | 128 | 129 | 120 | 127 | 119 | 115 | 113 | 110 | 152 |
| **2450** | 135 | 136 | 124 | 132 | 124 | 120 | 118 | 114 | 153 |
| **2900** | 143 | 142 | 128 | 137 | 131 | 127 | 124 | 118 | 151 |
| **3200** | 108 | 105 | 106 | 117 | 120 | 124 | 123 | 125 | 141 |
| **3500** | 107 | 105 | 106 | 116 | 119 | 123 | 122 | 124 | 140 |
| **3900** | 102 | 100 | 107 | 115 | 116 | 113 | 111 | 112 | 120 |
| **4200** | 115 | 113 | 117 | 123 | 125 | 123 | 122 | 124 | 127 |
| **4450** | 202 | 172 | 147 | 142 | 139 | 134 | 132 | 130 | 136 |
| **4900** | 239 | 200 | 164 | 157 | 149 | 147 | 156 | 147 | 150 |
| **5301** | 246 | 192 | 164 | 160 | 152 | 151 | 154 | 150 | 156 |
| **6001** | 252 | 177 | 155 | 152 | 147 | 145 | 147 | 149 | 150 |

<a id="t09e6"></a>
### 0x09E6 · 2D 9x9 byte · `ign_adv_offset_map`

- File offset 0x089E6; read by function(s) 0x129150 at 0x1293FA
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe163`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Spark-advance offset target over RPM-zoom x air charge for the dormant FD1E.9 feature (FD72.7); filtered into E350 and added to the run-mode advance. All 0.
- Values (med): raw × 0.375 deg. 0x129150: E0CA = EQ2D(0x9E6, 0x5AC7 = 32/32)(E16A, E163) when FD72.7 (else 0; cal 0x0A39 when dtc_control_word.4); 0x12949A lerps E350 toward E0CA<<8 (rates cal 0x0A37/0x0A38); 0x12BAA0 mode 1 adds (E350 >> 8) unsigned to the advance sum; also in E101..E106 via 0x12B8B4. Unit = raw advance 0.375 deg, advance only (unsigned).
- Evidence: 0x129150 tail: lib_interp2d_u8_equidistant(0x9e6,0x5ac7,crank_rpm_axis,load_air_charge) -> ign_adv_offset_target; 0x12949A lib_lerp_u16(E350, E0CA<<8, rate<<8); 0x12BAA0 '(uVar15 >> 8)' term. Row = E16A itself (not 2*E16A): rpm = 16*raw + 800. E163 scale not established here.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **32** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **64** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **96** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **128** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **160** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **192** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **224** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **255** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0a3a"></a>
### 0x0A3A · 2D 9x9 byte · `fuel_corr_e352_map`

- File offset 0x08A3A; read by function(s) 0x129418 at 0x12943C
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe163`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Target of the ramped base-fuel correction E352 (RPM zoom x air charge E163) when FD72.7 is set; all zero here.
- Values (med): raw × 0.0078125 + 1 factor. 0x129418: E352 word ramps to byte<<8; 0x13A586: m3 = m2/2 * ((E352>>7) + 256)/256, i.e. factor 1 + raw/128 relative to raw 0 (raw 0 = no change). Bypassed (byte = cal 0x348) when FD72.7 = 0.
- Evidence: 0x129418: lib_interp2d_u8_equidistant(0xA3A, 0x5AC7, E16A, E163) -> E351 byte; lerp into E352; 0x13A586: lib_mul_u16_q8_sat16(..., (E352>>7)+0x100).

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **32** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **64** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **96** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **128** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **160** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **192** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **224** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **255** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0a8c"></a>
### 0x0A8C · 1D 9 byte · `fuel_corr_e352_rate`

- File offset 0x08A8C; read by function(s) 0x129418 at 0x129462
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Ramp rate of E352 toward its target from map 0x0A3A, per 16 ms task call (RPM zoom).
- Values (med): raw × 0.00390625 factor/16ms. 0x129418: E352 = lerp(E352, target<<8, raw<<8) = E352 + (target-E352)*raw/256 per call of task 6 (0x1388CC, 16 ms); raw 8 -> ~0.5 s time constant. Only when FD20.13 set.
- Evidence: 0x129418: lib_interp1d_u8_equidistant(0xA8C, 0x5AC2, E16A); lib_lerp_u16 0x13E99E (r12 + (r13-r12)*r14>>16).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 |

<a id="t0a9b"></a>
### 0x0A9B · 1D 9 byte · `ign_pictl_tps_max_curve`

- File offset 0x08A9B; read by function(s) 0x129150 at 0x1291CE, 0x1292B0
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Throttle limit over RPM-zoom for the dormant FD1E.9 feature: the feature is only allowed while relative throttle E26E <= curve (exit above curve - cal 0x0AA4). All 0.
- Values (med): raw × 0.392157 % throttle (E26E units). 0x129150: compared directly with sens_tps_rel E26E (TPS minus learned closed position, same byte scale as E270, % = raw*100/255): enter needs E26E <= curve; stay needs E26E < curve - cal 0x0AA4.
- Evidence: 0x129150: lib_interp1d_u8_equidistant(0xa9b,0x5ac2,crank_rpm_axis); 'bVar3 = sens_tps_rel; if (bVar3 <= bVar5 ...' and '(uVar7&0xff) - ign_altmode_tps_offset <= sens_tps_rel' exit; 0x13B560 E26E = E270 - closed learn. % scale of E270 from FIRMWARE 8.2 (OBD PID 0x11)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0aac"></a>
### 0x0AAC · 2D 9x9 byte · `ign_altmode_load_map`

- File offset 0x08AAC; read by function(s) 0x129150 at 0x12917A
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe163`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Setpoint (E0C6) over RPM-zoom x air charge for the dormant FD1E.9 controller in 0x128F94; scaled by E1B8/128, also gates enable vs cal 0x0AAA. All 0.
- Values (low): raw counts. 0x129150: RL6 = lib_mul_u8_q7_sat(EQ2D(0xAAC, 0x5AC7)(E16A, E163), E1B8) = map*E1B8/128 (sat 255) (cal 0x0A95 instead when dtc_control_word.4); enable needs RL6 > cal 0x0AAA (+hyst 0x0AAB); latched into E0C6, which feeds curve 0x0AFD and E0C5/E35A = the error of the PI loop in 0x128F94, whose output E354 goes only to the empty hook 0x129640. No physical unit can be assigned from E2 code.
- Evidence: 0x129150: lib_interp2d_u8_equidistant(0xaac,0x5ac7,crank_rpm_axis,load_air_charge); lib_mul_u8_q7_sat 0x13E80C ((a*b)>>7 clamp); 'ign_altmode_load_thr < unaff_RL6'; E0C6 = RL6 at LAB_129340; xref E354 only 0x128F94/0x1294CE/0x12958E

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **32** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **64** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **96** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **128** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **160** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **192** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **224** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **255** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0afd"></a>
### 0x0AFD · 1D 9 byte · `ign_pictl_ff_curve`

- File offset 0x08AFD; read by function(s) 0x128F94 at 0x128FC6, 0x129040
- Rows: `0xe0c6` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Feed-forward (high byte of E354) over setpoint E0C6 for the dormant FD1E.9 PI controller 0x128F94; output reaches only an empty hook. All 0.
- Values (med): raw counts. 0x128F94: E0C8 = EQ1D(0xAFD, step 32)(E0C6); E354 = E0C8*256 + 3*E356 (P term) + E358 (I term), clamped 0..0xFFFF; E354 passed to stub_ret_129640 (empty RET) and read back only by 0x12958E. Raw counts, no physical unit in E2.
- Row input: E0C6 ign_transient_load = map 0x0AAC(E16A,E163)*E1B8/128 or cal 0x0A95 (0x129150); counts (0xE0C6); raw counts
- Evidence: 0x128F94: lib_interp1d_u8_equidistant(0xafd,0x5ac2,ign_transient_load); '(ushort)bVar5 * 0x100 + sVar2*3 + E358'; stub_ret_129640 0x129640 = single RET

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b08"></a>
### 0x0B08 · 1D 9 byte · `ign_pictl_p_gain_pos`

- File offset 0x08B08; read by function(s) 0x129500 at 0x12953C
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Proportional gain over MAP for positive error of the dormant FD1E.9 PI controller (0x128F94); all 0.
- Values (med): raw counts. 0x129500: when E35A > deadband cal 0x0B06: E356 = gain*(E35A - 0x0B06); E354 = ff*256 + 3*E356 + E358. Gain in raw counts per error count; no physical unit (output unused in E2).
- Evidence: 0x129500: lib_interp1d_u8_equidistant(0xb08,0x5ac2,sens_map) on the E35A > 0 branch. 0x129500 (P): |E35A| > cal 0x0B06 -> E356 = gain*(E35A -/+ 0x0B06) via lib_mul_s16_u16_sat; 0x12958E (I): |E35A| > cal 0x0B07 -> E358 +=/-= |E35A|*gain, only while E354 < ign_transient_clamp_hi (positive) or E354 > ign_transient_neutral (negative); E35A = E0C5 - 0 (0x128F94). Output E354 only to empty hook 0x129640. Note: the real anti-jerk term E10A comes from 0x12BF68, not from this function.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b11"></a>
### 0x0B11 · 1D 9 byte · `ign_pictl_p_gain_neg`

- File offset 0x08B11; read by function(s) 0x129500 at 0x129568
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Proportional gain over MAP for negative error of the dormant FD1E.9 PI controller (0x128F94); all 0.
- Values (med): raw counts. 0x129500: when E35A < -cal 0x0B06: E356 = -gain*(-0x0B06 - E35A). Raw gain counts; output unused in E2.
- Evidence: 0x129500: lib_interp1d_u8_equidistant(0xb11,0x5ac2,sens_map) on the E35A <= 0 branch. 0x129500 (P): |E35A| > cal 0x0B06 -> E356 = gain*(E35A -/+ 0x0B06) via lib_mul_s16_u16_sat; 0x12958E (I): |E35A| > cal 0x0B07 -> E358 +=/-= |E35A|*gain, only while E354 < ign_transient_clamp_hi (positive) or E354 > ign_transient_neutral (negative); E35A = E0C5 - 0 (0x128F94). Output E354 only to empty hook 0x129640. Note: the real anti-jerk term E10A comes from 0x12BF68, not from this function.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b1a"></a>
### 0x0B1A · 1D 9 byte · `ign_pictl_i_gain_pos`

- File offset 0x08B1A; read by function(s) 0x12958E at 0x1295D0
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Integral gain over MAP for positive error of the dormant FD1E.9 PI controller (0x128F94); all 0.
- Values (med): raw counts. 0x12958E: when E35A > cal 0x0B07 and E354 < ign_transient_clamp_hi: E358 += E35A*gain (lib_add_s16_sat_pos). Raw gain counts per call; output unused in E2.
- Evidence: 0x12958E: lib_interp1d_u8_equidistant(0xb1a,0x5ac2,sens_map) on the E35A > 0 branch. 0x129500 (P): |E35A| > cal 0x0B06 -> E356 = gain*(E35A -/+ 0x0B06) via lib_mul_s16_u16_sat; 0x12958E (I): |E35A| > cal 0x0B07 -> E358 +=/-= |E35A|*gain, only while E354 < ign_transient_clamp_hi (positive) or E354 > ign_transient_neutral (negative); E35A = E0C5 - 0 (0x128F94). Output E354 only to empty hook 0x129640. Note: the real anti-jerk term E10A comes from 0x12BF68, not from this function.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b23"></a>
### 0x0B23 · 1D 9 byte · `ign_pictl_i_gain_neg`

- File offset 0x08B23; read by function(s) 0x12958E at 0x12960A
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Integral gain over MAP for negative error of the dormant FD1E.9 PI controller (0x128F94); all 0.
- Values (med): raw counts. 0x12958E: when E35A < -cal 0x0B07 and E354 > ign_transient_neutral: E358 -= |E35A|*gain (lib_sub_offset16_sat). Raw gain counts per call; output unused in E2.
- Evidence: 0x12958E: lib_interp1d_u8_equidistant(0xb23,0x5ac2,sens_map) on the E35A < 0 branch. 0x129500 (P): |E35A| > cal 0x0B06 -> E356 = gain*(E35A -/+ 0x0B06) via lib_mul_s16_u16_sat; 0x12958E (I): |E35A| > cal 0x0B07 -> E358 +=/-= |E35A|*gain, only while E354 < ign_transient_clamp_hi (positive) or E354 > ign_transient_neutral (negative); E35A = E0C5 - 0 (0x128F94). Output E354 only to empty hook 0x129640. Note: the real anti-jerk term E10A comes from 0x12BF68, not from this function.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b31"></a>
### 0x0B31 · 1D 9 byte · `ign_firstsync_crank_timer_curve`

- File offset 0x08B31; read by function(s) 0x129A02 at 0x129A12
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Value over coolant latched into E00B at first crank sync; fuel_cut_logic leaves the crank state when FD1E.C && E00B == 0 (or RPM/32 > exit threshold).
- Values (low): raw counts. 0x129A02: E00B = EQ1D(0xB31, step 32)(E225) while sync_status.11; 0x129A26 tests E00B == 0 as one of two crank-exit conditions. No decrement of E00B found in E2 (xref: W 0x129A16 only, R 0x129A3C only), so with values 8..160 the E00B==0 path never fires and crank exit is by RPM only; the intended unit (timer ticks) cannot be fixed. Not a spark value.
- Evidence: 0x129A02 lib_interp1d_u8_equidistant(0xb31,0x5ac2,sens_coolant) -> E00B; 0x129A26 line 'FD1E.C && ign_firstsync_crank_timer == 0 || rpm32 > fuel_crank_exit_rpm32'; q.py xref 00e00b

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 160 | 80 | 40 | 20 | 10 | 8 | 8 | 8 | 8 |

<a id="t0b3b"></a>
### 0x0B3B · 1D 9 byte · `fuel_cut_inhibit_after_start`

- File offset 0x08B3B; read by function(s) 0x129A26 at 0x129A5A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: After-start inhibit time for the overrun fuel cut vs coolant, loaded at crank exit into E021.
- Values (high): raw × 1.024 s. 0x129A26: E021 = curve(CLT) at crank exit (129a4e-129a5e); cut entry requires E021 = 0 (129a84). E021 lies in the byte-timer block E01D..E02F decremented every 1.024 s by 0x138E5E (32 ms task, block index 5 = every 32nd call).
- Evidence: 0x129A26 129a4e-129a88; 0x138E5E with pointer tables prog 0x112230/0x112256 (idx5: E01D..E02F); 0x138F1A floor-0 decrement.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t0b5c"></a>
### 0x0B5C · 1D 9 byte · `fuel_revlim_cold_timer`

- File offset 0x08B5C; read by function(s) 0x129A26 at 0x129C70
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Cold-start delay before the alternate rev limit flag FD22.6 can be set, vs coolant at start; loaded into E050.
- Values (high): raw × 4.096 s. 0x129A26 129c64-129c8c: E050 = curve(E1E3) while FD20.10/.11; FD22.6/FD52.15 set when CLT > cal 0xB5B and E050 = 0. E050 is in the timer block E04B..E054 decremented every 4.096 s by 0x138E5E (block idx 7). All zero here (no delay).
- Evidence: 0x129A26 129c58-129c8e; 0x138E5E idx7 block E04B..E054.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b66"></a>
### 0x0B66 · 1D 20 byte · `fuel_fullload_thresh_spark_gain`

- File offset 0x08B66; read by function(s) 0x129E84 at 0x129EC8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Shift of the full-load MAP threshold E0CE per degree of net spark correction (IAT correction E223 minus knock retard E12B/cal 0x34F).
- Values (high): raw × 0.359375 kPa/deg. 0x129E84: deg = round(0.375*(E223 - E12B)) (129e9c-129ebe: x*6 >>4 with rounding); corr = deg*raw (signed mul, MDL), clamped -128..127 MAP counts, added to curve 0x0B7A. Knock retard lowers the threshold (earlier full-load enrichment).
- Evidence: 0x129E84 129e8e-129eee: sub_s8 E223,E12B; r9=6x; round >>4; lookup 0xB66 (RPM row); mul r9,r4; clamp; 129efe lib_add_u8_s8_sat.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 5 | 5 | 3 | 3 | 4 | 3 | 4 | 4 |

<a id="t0b7a"></a>
### 0x0B7A · 1D 20 byte · `fuel_fullload_thresh`

- File offset 0x08B7A; read by function(s) 0x129E84 at 0x129EF8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Full-load MAP threshold E0CE vs RPM: predicted MAP E164 above it (plus hysteresis) sets full-load FD20.9.
- Values (high): raw × 0.359375 + 10 kPa. 0x129E84: E0CE = curve + spark-correction term; full load when E164 > E0CE + param (hysteresis cal 0xBA2) or full throttle FD6C.6. E164 is in E26C MAP counts (kPa = raw*92/256 + 10).
- Evidence: 0x129E84 129ef4-129f34: lookup 0xB7A, add_s8, movb E0CE; cmp E164 vs E0CE+[r0+8].

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 218 | 170 | 161 | 129 | 122 | 65 | 32 |

<a id="t0b8e"></a>
### 0x0B8E · 1D 20 byte · `fuel_fullload_thresh_alt`

- File offset 0x08B8E; read by function(s) 0x129E84 at 0x129F0E
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Alternate full-load MAP threshold used instead of 0x0B7A when FD50.0 is set (all zero here).
- Values (high): raw × 0.359375 + 10 kPa. 0x129E84: same use as 0x0B7A, selected by jb FD50.0.
- Evidence: 0x129E84 129ef0, 129f0a-129f1a.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0c2e"></a>
### 0x0C2E · 2D 20x9 byte · `extmod_base_map`

- File offset 0x08C2E; read by function(s) 0x12AA50 at 0x12AA66
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- What it is: RPM x MAP base map of the CAN frame-7 engine value E0EB (torque-like structure: map x density + baro term, minus loss/pumping/A-C terms for E0EC); all zero in this calibration, so the output is constant.
- Values (low): no physical unit established. 0x12AA50: byte x fuel_density_corr (lib_mul32, middle bytes) x (1+E352/32768) -> E0EB; unit not determinable (table all 0, consumer is the CAN receiver).
- Evidence: 0x12AA50: row_restore(rpm row), lib_axis_search_u8_y(0x5ADB equidistant MAP axis 0..255 step 32, sens_map), lib_interp2d_u8(0xC2E) x fuel_density_corr x ((E352>>7)+0x100)>>8, + (curve 0xCF6 * load_baro_inv)>>8 -> extmod_duty E0EB (0 when FD20.0 overrun cut, + cal 0xD0C when FD30.0); E0EC = (E0EB + 100 - ((255-E26B)*cal 0xD0A>>8) - curve 0xCE2) - ac_torque*cal 0xD0B/RPM, >>1, max 0xFA; E0EC copied to F689, which can_tx_fill_frame7 0x11B8EE sends in CAN frame 7 byte 4. All three tables are 0 in this calibration.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **750** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **848** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1000** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1200** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1400** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1600** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1900** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **2100** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **2250** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **2450** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **2900** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **3200** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **3500** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **3900** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **4200** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **4450** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **4900** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **5301** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **6001** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0ce2"></a>
### 0x0CE2 · 1D 20 byte · `extmod_loss_curve`

- File offset 0x08CE2; read by function(s) 0x12AA50 at 0x12AAFC
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: RPM curve subtracted (with the pumping term (255-E26B)*cal 0xD0A/256) from E0EB+100 to form the CAN frame-7 byte E0EC/F689; all zero in this calibration.
- Values (low): no physical unit established. 0x12AA50: E0EC = floor0(E0EB + 100 - ((255-load_map_rel)*cal 0xD0A>>8 + curve)) [- ac_torque*cal 0xD0B/crank_rpm when FD72.10], then >>1, clamp 0xFA; only when FD20.13 running. Same units as E0EB (unknown).
- Evidence: 0x12AA50: row_restore(rpm row), lib_axis_search_u8_y(0x5ADB equidistant MAP axis 0..255 step 32, sens_map), lib_interp2d_u8(0xC2E) x fuel_density_corr x ((E352>>7)+0x100)>>8, + (curve 0xCF6 * load_baro_inv)>>8 -> extmod_duty E0EB (0 when FD20.0 overrun cut, + cal 0xD0C when FD30.0); E0EC = (E0EB + 100 - ((255-E26B)*cal 0xD0A>>8) - curve 0xCE2) - ac_torque*cal 0xD0B/RPM, >>1, max 0xFA; E0EC copied to F689, which can_tx_fill_frame7 0x11B8EE sends in CAN frame 7 byte 4. All three tables are 0 in this calibration.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0cf6"></a>
### 0x0CF6 · 1D 20 byte · `extmod_baro_curve`

- File offset 0x08CF6; read by function(s) 0x12AA50 at 0x12AAA8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: RPM curve multiplied by load_baro_inv (E7F8) and added to E0EB (barometric correction of the CAN frame-7 engine value); all zero in this calibration.
- Values (low): no physical unit established. 0x12AA50: (curve & 0xFF) * load_baro_inv >> 8 added to the map term -> extmod_duty E0EB.
- Evidence: 0x12AA50: row_restore(rpm row), lib_axis_search_u8_y(0x5ADB equidistant MAP axis 0..255 step 32, sens_map), lib_interp2d_u8(0xC2E) x fuel_density_corr x ((E352>>7)+0x100)>>8, + (curve 0xCF6 * load_baro_inv)>>8 -> extmod_duty E0EB (0 when FD20.0 overrun cut, + cal 0xD0C when FD30.0); E0EC = (E0EB + 100 - ((255-E26B)*cal 0xD0A>>8) - curve 0xCE2) - ac_torque*cal 0xD0B/RPM, >>1, max 0xFA; E0EC copied to F689, which can_tx_fill_frame7 0x11B8EE sends in CAN frame 7 byte 4. All three tables are 0 in this calibration.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0d2f"></a>
### 0x0D2F · 2D 20x9 byte · `ign_torqred_map_type8`

- File offset 0x08D2F; read by function(s) 0x12BAA0 at 0x12BD18
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- What it is: Absolute spark advance over RPM x MAP used while the CAN automatic-gearbox torque-reduction request is active with type bit FD24.5 = 0 (request code 8).
- Values (high): raw × 0.375 − 23 deg BTDC. 0x12BAA0 mode 1: while FD24.4 && !FD24.5, E0FF = lib_interp2d_u8(0xD2F) and the returned advance (-> E380) = E0FF; E108 = 0 (no blend-out). Replaces the whole run-mode sum (base + corrections - retards) in 0x12BAA0; knock retard E12C still subtracted in 0x12B8B4. Feature gated by cal 0x33E.3 (0 in E2 and car). Identical bytes to 0x0DE3 in E2. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x12BAA0 asm 0x12BD18 calls 0x13E49A with r12 = 0xD2F, movb E0FF; movbz r9,E0FF; FIRMWARE 9.4 / ERRATA (gbx_torqred)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **750** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **848** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **1000** | 127 | 127 | 161 | 164 | 147 | 122 | 110 | 84 | 76 |
| **1200** | 140 | 140 | 206 | 165 | 148 | 140 | 117 | 101 | 100 |
| **1400** | 150 | 154 | 218 | 171 | 154 | 144 | 127 | 113 | 104 |
| **1600** | 159 | 167 | 229 | 176 | 159 | 148 | 137 | 125 | 108 |
| **1900** | 177 | 207 | 223 | 182 | 161 | 155 | 158 | 142 | 116 |
| **2100** | 186 | 226 | 240 | 189 | 172 | 158 | 150 | 135 | 129 |
| **2250** | 193 | 225 | 232 | 192 | 175 | 162 | 155 | 139 | 129 |
| **2450** | 197 | 220 | 224 | 188 | 172 | 161 | 160 | 139 | 126 |
| **2900** | 199 | 199 | 199 | 178 | 164 | 158 | 159 | 140 | 119 |
| **3200** | 191 | 191 | 191 | 168 | 156 | 149 | 150 | 130 | 118 |
| **3500** | 187 | 187 | 187 | 164 | 155 | 145 | 147 | 132 | 123 |
| **3900** | 186 | 186 | 186 | 172 | 167 | 158 | 145 | 127 | 125 |
| **4200** | 191 | 200 | 200 | 185 | 171 | 160 | 150 | 139 | 135 |
| **4450** | 192 | 205 | 205 | 199 | 172 | 161 | 148 | 143 | 145 |
| **4900** | 202 | 206 | 206 | 202 | 167 | 158 | 144 | 143 | 146 |
| **5301** | 194 | 196 | 196 | 192 | 166 | 156 | 142 | 142 | 145 |
| **6001** | 192 | 193 | 193 | 187 | 162 | 155 | 141 | 141 | 144 |

<a id="t0de3"></a>
### 0x0DE3 · 2D 20x9 byte · `ign_torqred_map_type4`

- File offset 0x08DE3; read by function(s) 0x12BAA0 at 0x12BD2A, 0x12BD64
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- What it is: Absolute spark advance over RPM x MAP used while the gearbox torque-reduction request type 4 is active (FD24.4 && FD24.5), then blended back to the normal sum over E108.
- Values (high): raw × 0.375 − 23 deg BTDC. 0x12BAA0: with FD24.5, advance = map (E108 = 0xFF); after FD24.4 clears, advance = sum + ((map - sum) * E108) >> 8 with E108 -= cal 0x0D2E (1) per call (0x12BD3C..0x12BD94). Replaces the whole run-mode sum (base + corrections - retards) in 0x12BAA0; knock retard E12C still subtracted in 0x12B8B4. Feature gated by cal 0x33E.3 (0 in E2 and car). Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x12BAA0 asm 0x12BD26/0x12BD64 r12 = 0xDE3; 0x12BD7A sub r4,r10 (map - sum); 0x12BD84 calls 0x13E142 (mul by E108); 0x12BD88..0x12BD8C >>8; 0x12BD90 lib_add_s16_sat

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **750** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **848** | 90 | 90 | 90 | 90 | 90 | 90 | 87 | 84 | 76 |
| **1000** | 127 | 127 | 161 | 164 | 147 | 122 | 110 | 84 | 76 |
| **1200** | 140 | 140 | 206 | 165 | 148 | 140 | 117 | 101 | 100 |
| **1400** | 150 | 154 | 218 | 171 | 154 | 144 | 127 | 113 | 104 |
| **1600** | 159 | 167 | 229 | 176 | 159 | 148 | 137 | 125 | 108 |
| **1900** | 177 | 207 | 223 | 182 | 161 | 155 | 158 | 142 | 116 |
| **2100** | 186 | 226 | 240 | 189 | 172 | 158 | 150 | 135 | 129 |
| **2250** | 193 | 225 | 232 | 192 | 175 | 162 | 155 | 139 | 129 |
| **2450** | 197 | 220 | 224 | 188 | 172 | 161 | 160 | 139 | 126 |
| **2900** | 199 | 199 | 199 | 178 | 164 | 158 | 159 | 140 | 119 |
| **3200** | 191 | 191 | 191 | 168 | 156 | 149 | 150 | 130 | 118 |
| **3500** | 187 | 187 | 187 | 164 | 155 | 145 | 147 | 132 | 123 |
| **3900** | 186 | 186 | 186 | 172 | 167 | 158 | 145 | 127 | 125 |
| **4200** | 191 | 200 | 200 | 185 | 171 | 160 | 150 | 139 | 135 |
| **4450** | 192 | 205 | 205 | 199 | 172 | 161 | 148 | 143 | 145 |
| **4900** | 202 | 206 | 206 | 202 | 167 | 158 | 144 | 143 | 146 |
| **5301** | 194 | 196 | 196 | 192 | 166 | 156 | 142 | 142 | 145 |
| **6001** | 192 | 193 | 193 | 187 | 162 | 155 | 141 | 141 | 144 |

<a id="t0e98"></a>
### 0x0E98 · 1D 4 byte · `dwell_rpm_factor`

- File offset 0x08E98; read by function(s) 0x12BDF4 at 0x12BF00
- Rows: RPM (word) `0xe438`; axis cal 0x2770 (w, 4 pts)
- What it is: Dwell multiplier over engine speed (active dwell path, cal 0x340.2 = 0); all 128 = no effect.
- Values (high): raw × 0.0078125 factor. 0x12BDF4: F912 = 16 * ((CURVE_0E9C * CURVE_0E98) >> 7 + (s8) prog 0x111E40); 128 = 1.0.
- Evidence: 0x12BDF4 asm 0x12BEFC..0x12BF24: mulu r9,r4; shr r9,#7; movbs r4,0x5e40; add; shl r4,#4; mov 0xf912

| 400 | 512 | 2500 | 4000 |
| --- | --- | --- | --- |
| 128 | 128 | 128 | 128 |

<a id="t0e9c"></a>
### 0x0E9C · 1D 8 byte · `dwell_ubatt_curve`

- File offset 0x08E9C; read by function(s) 0x12BDF4 at 0x12BEEA
- Rows: Ramp-limited value (word) `0xe566`; axis cal 0x277A (w, 8 pts)
- What it is: Coil dwell time over supply voltage (active dwell path).
- Values (high): raw × 0.064 ms. 0x12BDF4: F912 = 16 * (raw * CURVE_0E98/128 + prog 0x111E40 (0)) in 4 us T1 counts -> 64 us per raw (157 -> 10.0 ms at 5.9 V, 58 -> 3.71 ms at 11.7 V, 9 -> 0.58 ms at 32 V). Capped to 30 teeth in 0x114FFA.
- Row input: E566 adc_ubatt = selected supply voltage max(key - offset, battery), word V*2048 (0x13B730, ERRATA E2 line 82) (0xE566); raw × 0.000488281 V
- Evidence: 0x12BDF4 asm 0x12BEDA..0x12BF24 (axis 0x277A with E566, lib_interp1d_u8 0xE9C, shl #4 -> F912); T1 = 4 us/count (T01CON 0x43, FIRMWARE 'Time bases')

| 12032 | 16000 | 17984 | 20032 | 24000 | 33984 | 48000 | 65472 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 157 | 115 | 93 | 77 | 58 | 36 | 24 | 9 |

<a id="t0ea4"></a>
### 0x0EA4 · 2D 9x9 byte · `ign_dwell_map_alt_path`

- File offset 0x08EA4; read by function(s) 0x12BDF4 at 0x12BECC
- Rows: computed in function (`RL6`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Dwell time over supply voltage x RPM for the alternative dwell path (cal 0x340.2 = 1; unused: 0x340 = 0x02 in E2 and car), normal case.
- Values (high): raw × 0.064 ms. 0x12BDF4 (cal 0x340.2 = 1 path): F912 = raw << 4 (4 us counts) = 64 us per raw, when neither FD28.9 (TPS-step event) nor FD28.5 (crank mode) is set. 213 -> 13.6 ms, 25 -> 1.6 ms.
- Row input: E2A8 = min((E566 - 0x3000) >> 7, 255) (0x12BDF4): supply voltage V = raw/16 + 6, range 6..21.9 V (0xE2A8); raw × 0.0625 + 6 V
- Evidence: 0x12BDF4: lib_sub_u16_floor0(E566,0x3000); lib_limit_u8(>>7) -> E2A8 = RL6; asm 0x12BEBE..0x12BED4 calls 0x13DA78 (0xEA4, 0x5AC7, RL6, E169); shl r4,#4; mov 0xf912

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 213 | 213 | 210 | 153 | 114 | 92 | 76 | 65 | 57 |
| **32** | 203 | 203 | 200 | 153 | 114 | 92 | 76 | 65 | 57 |
| **64** | 190 | 190 | 188 | 143 | 97 | 79 | 76 | 65 | 57 |
| **96** | 123 | 123 | 121 | 87 | 67 | 57 | 57 | 57 | 57 |
| **128** | 83 | 83 | 83 | 65 | 52 | 45 | 45 | 45 | 45 |
| **160** | 65 | 65 | 64 | 52 | 42 | 37 | 37 | 37 | 37 |
| **192** | 53 | 53 | 53 | 44 | 36 | 32 | 32 | 32 | 32 |
| **224** | 45 | 45 | 45 | 38 | 31 | 28 | 28 | 28 | 28 |
| **255** | 40 | 40 | 39 | 33 | 28 | 25 | 25 | 25 | 25 |

<a id="t0ef5"></a>
### 0x0EF5 · 2D 9x9 byte · `ign_dwell_map_alt_path_crank`

- File offset 0x08EF5; read by function(s) 0x12BDF4 at 0x12BEB0
- Rows: computed in function (`RL6`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Dwell time over supply voltage x RPM for the alternative dwell path (unused) when FD28.9 (TPS step, timer E109) or FD28.5 (ignition crank mode) is set.
- Values (high): raw × 0.064 ms. 0x12BDF4 (cal 0x340.2 = 1 path): F912 = raw << 4 (4 us counts) = 64 us per raw, used when FD28.9 || FD28.5 (FD28.5 is set in mode 0 by 0x12BAA0). Values >= 0x0EA4 at mid voltage.
- Row input: E2A8 = min((E566 - 0x3000) >> 7, 255) (0x12BDF4): supply voltage V = raw/16 + 6, range 6..21.9 V (0xE2A8); raw × 0.0625 + 6 V
- Evidence: 0x12BDF4 asm 0x12BE9A jb fd28.9 / 0x12BE9E jnb fd28.5 -> 0x12BEA2 0xEF5 lookup; 0x12BAA0 mode 0 sets FD28 | 0x20; FD28.9 set at 0x12BE8E when TPS - filtered TPS > cal 0x0F46

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 213 | 213 | 210 | 153 | 114 | 92 | 76 | 65 | 57 |
| **32** | 203 | 203 | 200 | 153 | 114 | 92 | 76 | 65 | 57 |
| **64** | 190 | 190 | 188 | 153 | 114 | 92 | 76 | 65 | 57 |
| **96** | 150 | 150 | 148 | 113 | 87 | 68 | 58 | 58 | 57 |
| **128** | 122 | 121 | 108 | 78 | 65 | 53 | 45 | 45 | 45 |
| **160** | 83 | 82 | 77 | 61 | 52 | 43 | 38 | 38 | 38 |
| **192** | 65 | 65 | 62 | 50 | 43 | 37 | 32 | 32 | 32 |
| **224** | 54 | 54 | 52 | 43 | 38 | 32 | 28 | 28 | 28 |
| **255** | 47 | 46 | 45 | 38 | 33 | 28 | 25 | 25 | 25 |

<a id="t0f71"></a>
### 0x0F71 · 1D 9 byte · `ign_idle_spd_gain_ig_ph2`

- File offset 0x08F71; read by function(s) 0x12BF68 at 0x12C1C2
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 set (in gear, AT), after-start phase FD46.3 (class 0x20).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f7a"></a>
### 0x0F7A · 1D 9 byte · `ign_idle_spd_gain_ig_ph3`

- File offset 0x08F7A; read by function(s) 0x12BF68 at 0x12C1D8
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 set, phase FD46.4 (class 0x30).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f83"></a>
### 0x0F83 · 1D 9 byte · `ign_idle_spd_gain_ig_ph4`

- File offset 0x08F83; read by function(s) 0x12BF68 at 0x12C1EE
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 set, phase FD46.1 (class 0x40).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f8c"></a>
### 0x0F8C · 1D 9 byte · `ign_idle_spd_gain_ig_ph5`

- File offset 0x08F8C; read by function(s) 0x12BF68 at 0x12C204
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 set, phase FD46.2 (class 0x50).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f95"></a>
### 0x0F95 · 1D 9 byte · `ign_idle_spd_gain_ig_base`

- File offset 0x08F95; read by function(s) 0x12BF68 at 0x12C216
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 set, no after-start phase bit (settled/class 0x10/0x60).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 132 | 70 | 54 | 70 | 132 | 144 | 144 |

<a id="t0f9e"></a>
### 0x0F9E · 1D 9 byte · `ign_idle_spd_gain_ph2`

- File offset 0x08F9E; read by function(s) 0x12BF68 at 0x12C158
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 clear (neutral/manual), phase FD46.3 (class 0x20).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fa7"></a>
### 0x0FA7 · 1D 9 byte · `ign_idle_spd_gain_ph3`

- File offset 0x08FA7; read by function(s) 0x12BF68 at 0x12C16E
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 clear, phase FD46.4 (class 0x30).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fb0"></a>
### 0x0FB0 · 1D 9 byte · `ign_idle_spd_gain_ph4`

- File offset 0x08FB0; read by function(s) 0x12BF68 at 0x12C184
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 clear, phase FD46.1 (class 0x40).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fb9"></a>
### 0x0FB9 · 1D 9 byte · `ign_idle_spd_gain_ph5`

- File offset 0x08FB9; read by function(s) 0x12BF68 at 0x12C19A
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 clear, phase FD46.2 (class 0x50).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fc2"></a>
### 0x0FC2 · 1D 9 byte · `ign_idle_spd_gain_base`

- File offset 0x08FC2; read by function(s) 0x12BF68 at 0x12C1AC
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-speed spark-feedback gain vs engine-speed deviation from the reference E386; variant selected when FD24.2 clear, no after-start phase bit (the table the manual car uses once the after-start phases have ended).
- Values (med): raw × 0.00585938 °/rpm. Gain g: spark delta [0.375° counts] = |Δ(rpm x8)|/2 * g/256, i.e. ° = |Δrpm| * g * 0.375/64 (g=64 -> 0.375 °/rpm); plus offset cal 0xF61/0xF60, clamped by cal 0xF62..0xF6B, signed into E10B (0x12BF68).
- Row input: (ign_antijerk_rpm_filt E386 - crank_rpm_x8 E43E)/8 clamped -128..127, stored E10C, used as table index + 0x80: reference minus actual engine speed (positive = engine below reference); equidistant step 32 (0xE10C); raw − 128 rpm
- Evidence: 0x12BF68 called with arg 1 by ign_mode_advance_sum 0x12BAA0 when ign_mode==2 (idle): E10C=(E386-E43E)/8 clamped; index E10C+0x80 into lib_interp1d_u8_equidistant(table,0x5AC2); gain g -> lib_mul_u16_q8_sat16(|E386-E43E|>>1, g) + offset (cal 0xF61, or 0xF60 when FD4E.15) clamped to max (cal 0xF62..0xF6B by phase), sign: + when engine below reference -> ign_idle_speed_corr E10B (written 0x12C2B2); E10B added to E127 in the mode-2 spark sum (ignition.md §2). Selection: outer FD24.2 (in gear, auto-gearbox frame decode 0x12A844; never set on a manual car) clear -> 0xF9E/0xFA7/0xFB0/0xFB9/0xFC2, set -> 0xF71/0xF7A/0xF83/0xF8C/0xF95; inner FD46 after-start phase bits from fuel_start_classify 0x136F84: .3 (class 0x20) / .4 (0x30) / .1 (0x40) / .2 (0x50) / none (class 0x10 or 0x60 = settled). FD10.6 set bypasses the tables (fixed cal 0xF6E/0xF6F).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 72 | 72 | 66 | 35 | 27 | 35 | 66 | 72 | 72 |

<a id="t0fd6"></a>
### 0x0FD6 · 1D 9 byte · `ign_antijerk_dev_thr`

- File offset 0x08FD6; read by function(s) 0x12BF68 at 0x12C310
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Anti-jerk deadband: minimum |slow - fast| RPM-oscillation deviation (E38A-E388) before the anti-jerk spark correction acts, vs engine speed.
- Values (med): raw × 0.125 rpm. 0x12BF68 mode 2: table byte compared with |E38A-E388| (rpm x8 units, so raw/8 = rpm); correction E10A only when the deviation exceeds it.
- Evidence: 0x12BF68 called with arg 2 when ign_mode==1 (running): uVar9=|E38A-E388| (slow minus fast RPM deviation, rpm x8 units), sign + when E38A>=E388; acts only if E169<=cal 0xFCB, FD28.10 and FD28.15, and uVar9 > curve 0xFD6(E169). Gain = limit_u8(map 0xFE6(rpm row, MAP col) * gear factor cal[0xFDF+trans_gear_index] >> 6) (or cal 0xFCC when FD28.11); corr = lib_mul_u16_q8_sat16(uVar9, gain); limits: positive <= curve 0x109A(E26B), negative magnitude <= curve 0x10A3(E26B) (further <= cal 0xFD5 when coolant <= cal 0xFCE); FD46 phases .3/.4/.1 with option byte bit3 use fixed cals 0xFCF..0xFD4 -> ign_antijerk_corr E10A (0x12C412), added in the mode-1 spark sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 48 | 56 | 68 | 68 | 68 | 68 |

<a id="t0fe6"></a>
### 0x0FE6 · 2D 20x9 byte · `ign_antijerk_gain_map`

- File offset 0x08FE6; read by function(s) 0x12BF68 at 0x12C344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- What it is: Anti-jerk spark gain vs RPM and MAP, multiplied by the per-gear factor cal 0x0FDF[gear]/64, applied to the RPM-oscillation deviation to give the anti-jerk correction E10A.
- Values (med): raw × 0.0117188 °/rpm. 0x12BF68: gain = map*cal[0xFDF+E283]>>6 (factor 64 = 1.0); E10A [0.375° counts] = Δ(rpm x8)*gain/256, so ° per rpm of deviation = raw*0.01171875 at gear factor 64.
- Evidence: 0x12BF68 called with arg 2 when ign_mode==1 (running): uVar9=|E38A-E388| (slow minus fast RPM deviation, rpm x8 units), sign + when E38A>=E388; acts only if E169<=cal 0xFCB, FD28.10 and FD28.15, and uVar9 > curve 0xFD6(E169). Gain = limit_u8(map 0xFE6(rpm row, MAP col) * gear factor cal[0xFDF+trans_gear_index] >> 6) (or cal 0xFCC when FD28.11); corr = lib_mul_u16_q8_sat16(uVar9, gain); limits: positive <= curve 0x109A(E26B), negative magnitude <= curve 0x10A3(E26B) (further <= cal 0xFD5 when coolant <= cal 0xFCE); FD46 phases .3/.4/.1 with option byte bit3 use fixed cals 0xFCF..0xFD4 -> ign_antijerk_corr E10A (0x12C412), added in the mode-1 spark sum.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 0 | 8 | 15 | 15 | 20 | 20 | 15 | 15 | 15 |
| **750** | 0 | 8 | 16 | 16 | 20 | 20 | 15 | 15 | 15 |
| **848** | 0 | 8 | 15 | 18 | 22 | 20 | 15 | 15 | 15 |
| **1000** | 0 | 8 | 15 | 20 | 24 | 22 | 19 | 17 | 17 |
| **1200** | 0 | 12 | 24 | 28 | 28 | 28 | 24 | 19 | 19 |
| **1400** | 0 | 23 | 45 | 45 | 36 | 32 | 26 | 20 | 20 |
| **1600** | 0 | 23 | 45 | 45 | 38 | 34 | 27 | 20 | 20 |
| **1900** | 0 | 21 | 42 | 42 | 40 | 37 | 29 | 22 | 22 |
| **2100** | 0 | 23 | 45 | 45 | 41 | 38 | 31 | 24 | 24 |
| **2250** | 0 | 22 | 43 | 43 | 40 | 38 | 32 | 26 | 26 |
| **2450** | 0 | 22 | 44 | 44 | 42 | 40 | 34 | 28 | 28 |
| **2900** | 0 | 22 | 44 | 44 | 42 | 40 | 35 | 30 | 30 |
| **3200** | 0 | 23 | 44 | 44 | 42 | 40 | 35 | 30 | 30 |
| **3500** | 0 | 24 | 44 | 44 | 42 | 40 | 35 | 30 | 30 |
| **3900** | 0 | 25 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |
| **4200** | 0 | 25 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |
| **4450** | 0 | 25 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |
| **4900** | 0 | 25 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |
| **5301** | 0 | 25 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |
| **6001** | 0 | 20 | 44 | 44 | 44 | 44 | 37 | 30 | 30 |

<a id="t109a"></a>
### 0x109A · 1D 9 byte · `ign_antijerk_adv_max`

- File offset 0x0909A; read by function(s) 0x12BF68 at 0x12C3EC
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Upper limit of the positive (advance) anti-jerk spark correction E10A vs baro-corrected MAP.
- Values (med): raw × 0.375 °. 0x12BF68: positive E10A clamped to this byte (0.375° counts); used when the slow deviation exceeds the fast one.
- Evidence: 0x12BF68 called with arg 2 when ign_mode==1 (running): uVar9=|E38A-E388| (slow minus fast RPM deviation, rpm x8 units), sign + when E38A>=E388; acts only if E169<=cal 0xFCB, FD28.10 and FD28.15, and uVar9 > curve 0xFD6(E169). Gain = limit_u8(map 0xFE6(rpm row, MAP col) * gear factor cal[0xFDF+trans_gear_index] >> 6) (or cal 0xFCC when FD28.11); corr = lib_mul_u16_q8_sat16(uVar9, gain); limits: positive <= curve 0x109A(E26B), negative magnitude <= curve 0x10A3(E26B) (further <= cal 0xFD5 when coolant <= cal 0xFCE); FD46 phases .3/.4/.1 with option byte bit3 use fixed cals 0xFCF..0xFD4 -> ign_antijerk_corr E10A (0x12C412), added in the mode-1 spark sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 6 | 5 | 4 | 3 | 3 |

<a id="t10a3"></a>
### 0x10A3 · 1D 9 byte · `ign_antijerk_ret_max`

- File offset 0x090A3; read by function(s) 0x12BF68 at 0x12C3C6
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Upper limit of the negative (retard) anti-jerk spark correction E10A vs baro-corrected MAP (further limited to cal 0x0FD5 when coolant <= cal 0x0FCE).
- Values (med): raw × 0.375 °. 0x12BF68: |negative E10A| clamped to this byte (0.375° counts), then negated.
- Evidence: 0x12BF68 called with arg 2 when ign_mode==1 (running): uVar9=|E38A-E388| (slow minus fast RPM deviation, rpm x8 units), sign + when E38A>=E388; acts only if E169<=cal 0xFCB, FD28.10 and FD28.15, and uVar9 > curve 0xFD6(E169). Gain = limit_u8(map 0xFE6(rpm row, MAP col) * gear factor cal[0xFDF+trans_gear_index] >> 6) (or cal 0xFCC when FD28.11); corr = lib_mul_u16_q8_sat16(uVar9, gain); limits: positive <= curve 0x109A(E26B), negative magnitude <= curve 0x10A3(E26B) (further <= cal 0xFD5 when coolant <= cal 0xFCE); FD46 phases .3/.4/.1 with option byte bit3 use fixed cals 0xFCF..0xFD4 -> ign_antijerk_corr E10A (0x12C412), added in the mode-1 spark sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 53 | 53 | 53 | 45 | 40 | 40 | 40 |

<a id="t10ac"></a>
### 0x10AC · 1D 9 byte · `ign_overrun_arm_retard`

- File offset 0x090AC; read by function(s) 0x12C4EC at 0x12C518
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Initial one-shot spark retard E112 vs MAP when the overrun-cut entry conditions arm (FD1E.15) at low rpm/MAP, decayed by ramp E113; all zero here and the gate cal 0x10B6 = 0 disables it.
- Values (med): raw × 0.375 °. 0x12C4EC: E112 = curve(sens_map) [- cal 0x10B7 when A/C clutch FD72.10], E113 = 255 decremented by cal 0x10B8 per call, ign_retard_evt_fd1e_f E10F = E112*E113>>8; subtracted in the mode-1 spark sum.
- Row input: sens_map E26C (MAP byte), equidistant axis step 32 (prog 0x5AC2) (0xE26C); raw × 0.359375 + 10 kPa
- Evidence: 0x12C4EC: gate flags_fd1e.15 (set by fuel_cut_logic 0x129A26 when fuel_cut_entry_check passes), E169 < cal 0x10B6, sens_map < cal 0x10B5; lib_interp1d_u8_equidistant(0x10AC,0x5AC2,sens_map). Table all zero; cal 0x10B6 = 0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10b9"></a>
### 0x10B9 · 1D 20 byte · `ign_ct_retard_rpm`

- File offset 0x090B9; read by function(s) 0x12C4EC at 0x12C5C6
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Closed-throttle (coasting) spark retard magnitude vs RPM, scaled by the load factor 0x10D1 and the closed-throttle ramp E114.
- Values (med): raw × 0.375 °. 0x12C4EC: (0x10D1*this)>>8 then *E114>>8 -> E110 (0.375° counts), subtracted from advance.
- Evidence: 0x12C4EC: E114 ramps +cal 0x10CE while throttle closed FD6C.5, vss_nv_ratio <= cal 0x10D0 and not (MAP >= cal 0x10CD with FD28.6), else -cal 0x10CF; ign_retard_closed_throttle E110 = E114 * ((curve 0x10D1(E26B) * curve 0x10B9(rpm row)) >> 8) >> 8; E110 subtracted in the mode-1 spark sum (ignition.md §2).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 17 | 24 | 30 | 33 | 33 | 33 | 31 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 |

<a id="t10d1"></a>
### 0x10D1 · 1D 9 byte · `ign_retard_load_fac`

- File offset 0x090D1; read by function(s) 0x12C4EC at 0x12C5D8, 0x12C688
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Load factor vs baro-corrected MAP applied to both the closed-throttle retard E110 and the throttle-reopen retard E10D (smaller retard at higher load).
- Values (med): raw × 0.00390625 factor. 0x12C4EC: multiplies curve 0x10B9 (>>8) for E110 and E115 (>>8) for E10D; 255 ~ 1.0.
- Evidence: 0x12C4EC: E114 ramps +cal 0x10CE while throttle closed FD6C.5, vss_nv_ratio <= cal 0x10D0 and not (MAP >= cal 0x10CD with FD28.6), else -cal 0x10CF; ign_retard_closed_throttle E110 = E114 * ((curve 0x10D1(E26B) * curve 0x10B9(rpm row)) >> 8) >> 8; E110 subtracted in the mode-1 spark sum (ignition.md §2). Also E10D = curve 0x10D1(E26B)*E115>>8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 242 | 228 | 217 | 195 | 172 | 135 |

<a id="t10da"></a>
### 0x10DA · 1D 9 byte · `ign_cut_exit_retard`

- File offset 0x090DA; read by function(s) 0x12C4EC at 0x12C632
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Initial spark retard applied when the throttle reopens out of overrun fuel cut (FD20.6), vs engine speed; petrol variant (FD6C.0 clear).
- Values (med): raw × 0.375 °. 0x12C4EC: E115 initial value (0.375° counts), decays by cal 0x10EE every cal 0x10EF calls, scaled by load factor 0x10D1 -> E10D.
- Row input: E2AB = 2*eng_speed_rpm32 (E169), saturated 255; equidistant step 32 (0xE2AB); raw × 16 rpm
- Evidence: 0x12C4EC: when FD20.6 is set (fuel_cut_logic 0x129A26 sets FD20.5/.6 when overrun cut FD20.0 was active and fuel_cut_closed_throttle fails, i.e. throttle reopened) and E169 < cal 0x10F0: E2AB = 2*E169, E115 = curve(E2AB) from 0x10DA (FD6C.0 clear) or 0x10E3 (FD6C.0 set = LPG ECU info), E116 = cal 0x10EC/0x10ED; afterwards E115 -= cal 0x10EE every cal 0x10EF calls; ign_retard_evt_fd20_6 E10D = curve 0x10D1(E26B)*E115>>8, subtracted in the mode-1 spark sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 19 | 27 | 27 | 27 | 27 | 41 | 48 | 48 |

<a id="t10e3"></a>
### 0x10E3 · 1D 9 byte · `ign_cut_exit_retard_lpg`

- File offset 0x090E3; read by function(s) 0x12C4EC at 0x12C64C
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Same as 0x10DA, used when FD6C.0 (LPG-ECU information input) is set; all zero here.
- Values (med): raw × 0.375 °. 0x12C4EC: E115 initial value (0.375° counts) for the FD6C.0 case.
- Row input: E2AB = 2*eng_speed_rpm32 (E169), saturated 255; equidistant step 32 (0xE2AB); raw × 16 rpm
- Evidence: 0x12C4EC: when FD20.6 is set (fuel_cut_logic 0x129A26 sets FD20.5/.6 when overrun cut FD20.0 was active and fuel_cut_closed_throttle fails, i.e. throttle reopened) and E169 < cal 0x10F0: E2AB = 2*E169, E115 = curve(E2AB) from 0x10DA (FD6C.0 clear) or 0x10E3 (FD6C.0 set = LPG ECU info), E116 = cal 0x10EC/0x10ED; afterwards E115 -= cal 0x10EE every cal 0x10EF calls; ign_retard_evt_fd20_6 E10D = curve 0x10D1(E26B)*E115>>8, subtracted in the mode-1 spark sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10f9"></a>
### 0x10F9 · 1D 20 byte · `ign_tipin_retard_rpm`

- File offset 0x090F9; read by function(s) 0x12C4EC at 0x12C754, 0x12C780
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Tip-in spark retard magnitude vs RPM (low gears only), scaled by the MAP-rise factor 0x1121 and capped by 0x110D.
- Values (med): raw × 0.375 °. 0x12C4EC: (this*curve 0x1121)>>8 -> E111 candidate (0.375° counts).
- Evidence: 0x12C4EC: when cal 0x10F6 < vss_nv_ratio E282 < cal 0x10F7 (200..254 = high engine/vehicle speed ratio, low gear) and coolant > cal 0x10F8: E2AA = floor0(load_map_pred - load_map_pred_filt>>8); ign_retard_e282 E111 = min(curve 0x110D(rpm), (curve 0x10F9(rpm) * curve 0x1121(E2AA)) >> 8); else 0. E111 subtracted in the mode-1 spark sum.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 120 | 130 | 140 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 |

<a id="t110d"></a>
### 0x110D · 1D 20 byte · `ign_tipin_retard_max`

- File offset 0x0910D; read by function(s) 0x12C4EC at 0x12C74A, 0x12C7A8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Cap of the tip-in spark retard E111 vs RPM (zero above the sixth RPM point, so the term is active only near idle speeds).
- Values (med): raw × 0.375 °. 0x12C4EC: E111 = min(this, 0x10F9*0x1121>>8) (0.375° counts).
- Evidence: 0x12C4EC: when cal 0x10F6 < vss_nv_ratio E282 < cal 0x10F7 (200..254 = high engine/vehicle speed ratio, low gear) and coolant > cal 0x10F8: E2AA = floor0(load_map_pred - load_map_pred_filt>>8); ign_retard_e282 E111 = min(curve 0x110D(rpm), (curve 0x10F9(rpm) * curve 0x1121(E2AA)) >> 8); else 0. E111 subtracted in the mode-1 spark sum.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 27 | 27 | 27 | 37 | 45 | 53 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1121"></a>
### 0x1121 · 1D 17 byte · `ign_tipin_retard_fac`

- File offset 0x09121; read by function(s) 0x12C4EC at 0x12C766, 0x12C792
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Tip-in retard factor vs the rise of predicted MAP above its filtered value (E2AA).
- Values (med): raw × 0.00390625 factor. 0x12C4EC: multiplies curve 0x10F9 (>>8); 255 ~ 1.0.
- Row input: E2AA = floor0(load_map_pred E164 - (load_map_pred_filt E432 >> 8)): predicted-MAP rise above its filtered value (tip-in rate), MAP-byte counts; equidistant step 16 (prog 0x5AC3) (0xE2AA); raw × 0.359375 kPa
- Evidence: 0x12C4EC: when cal 0x10F6 < vss_nv_ratio E282 < cal 0x10F7 (200..254 = high engine/vehicle speed ratio, low gear) and coolant > cal 0x10F8: E2AA = floor0(load_map_pred - load_map_pred_filt>>8); ign_retard_e282 E111 = min(curve 0x110D(rpm), (curve 0x10F9(rpm) * curve 0x1121(E2AA)) >> 8); else 0. E111 subtracted in the mode-1 spark sum.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 133 | 160 | 173 | 192 | 227 | 243 | 255 | 255 | 255 | 255 | 255 | 128 | 128 | 128 | 128 |

<a id="t1145"></a>
### 0x1145 · 1D 11 byte · `idle_ff_air_clt`

- File offset 0x09145; read by function(s) 0x12D574 at 0x12D5AE
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Idle-air feed-forward base vs coolant temperature (FD24.2 clear: neutral / manual gearbox).
- Values (med): raw × 0.75 steps. 0x12D574: byte<<8 added into idle_air_ff E392. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 86 | 70 | 59 | 51 | 45 | 37 | 31 | 23 | 18 | 15 | 16 |

<a id="t1150"></a>
### 0x1150 · 1D 11 byte · `idle_ff_air_clt_in_gear`

- File offset 0x09150; read by function(s) 0x12D574 at 0x12D5EA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Idle-air feed-forward base vs coolant temperature when FD24.2 (in gear, auto-gearbox frame) is set.
- Values (med): raw × 0.75 steps. 0x12D574: byte<<8 into E392 (FD24.2 set). Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 99 | 84 | 69 | 55 | 45 | 32 | 22 | 15 | 9 | 4 | 4 |

<a id="t115b"></a>
### 0x115B · 1D 11 byte · `idle_ff_baro_gain_clt`

- File offset 0x0915B; read by function(s) 0x12D574 at 0x12D76E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Altitude gain of the idle-air feed-forward vs coolant: E392 is multiplied by 1 + curve*load_baro_inv/8192.
- Values (med): raw × 0.00033967 1/kPa. 0x12D574: factor = ((curve*E7F8)>>5 + 0x100)/256; raw/8192 per E7F8 count, one count = 0.359375 kPa below ambient reference, so raw*0.00033967 per kPa of baro drop.
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 47 | 47 | 48 | 49 | 45 | 20 | 18 | 27 | 56 | 44 | 47 |

<a id="t1166"></a>
### 0x1166 · 1D 9 byte · `idle_ff_air_iat`

- File offset 0x09166; read by function(s) 0x12D574 at 0x12D610
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-air feed-forward addition vs intake-air temperature.
- Values (med): raw × 0.046875 steps. 0x12D574: byte<<4 added to E392 (1/16 of the <<8 tables). Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2 | 5 | 8 | 11 | 14 | 17 | 20 | 23 |

<a id="t116f"></a>
### 0x116F · 1D 9 byte · `idle_ac_kick_duration`

- File offset 0x0916F; read by function(s) 0x12D574 at 0x12D67A
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Duration of the A/C pre-engage idle-air kick vs compressor torque estimate E078: preset of counter E11E while the A/C idle-up request FD10.10 is off.
- Values (med): raw calls. 0x12D574: idle_ac_air_cnt E11E = curve(E078); while FD10.10 set and E11E>0 the kick E120 is reloaded and E11E decremented once per idle_control call (task 6, phase 2).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 | 38 | 63 | 94 | 125 | 156 | 156 | 156 | 156 |

<a id="t1178"></a>
### 0x1178 · 1D 9 byte · `idle_ac_air`

- File offset 0x09178; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: A/C compressor idle-air addition vs compressor torque estimate E078 (FD24.2 clear), multiplied by the RPM factor 0x119C.
- Values (med): raw × 0.75 steps. 0x12D574: (curve(E078)+E120) * curve 0x119C(E2AD) added to E392 while FD10.10. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 25 | 42 | 64 | 86 | 98 | 110 | 120 | 130 |

<a id="t1181"></a>
### 0x1181 · 1D 9 byte · `idle_ac_air_kick`

- File offset 0x09181; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: A/C pre-engage idle-air kick E120 vs compressor torque estimate E078 (FD24.2 clear), held for 0x116F calls then decayed.
- Values (med): raw × 0.75 steps. 0x12D574: idle_ac_air_add E120 = curve(E078) while E11E>0, then -cal 0x1143 every cal 0x1144 calls; added to curve 0x1178 before the 0x119C multiply. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 12 | 20 | 31 | 40 | 47 | 52 | 56 | 60 | 64 |

<a id="t118a"></a>
### 0x118A · 1D 9 byte · `idle_ac_air_in_gear`

- File offset 0x0918A; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: A/C idle-air addition vs E078 when FD24.2 (in gear, auto gearbox) is set; all zero here.
- Values (med): raw × 0.75 steps. 0x12D574: FD24.2 variant of 0x1178. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1193"></a>
### 0x1193 · 1D 9 byte · `idle_ac_air_kick_in_gear`

- File offset 0x09193; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: A/C pre-engage kick vs E078 when FD24.2 (in gear) is set; all zero here.
- Values (med): raw × 0.75 steps. 0x12D574: FD24.2 variant of 0x1181. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t119c"></a>
### 0x119C · 1D 9 byte · `idle_ac_air_rpm_fac`

- File offset 0x0919C; read by function(s) 0x12D574 at 0x12D700
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: RPM factor applied to the A/C idle-air addition (0x1178 + kick).
- Values (med): raw × 0.00390625 factor. 0x12D574: product (A/C byte * this) is the word added to E392; with the A/C bytes in <<8 units this is a factor raw/256 (calibrated 0x28..0x46 = 0.16..0.27).
- Row input: idle_rpm_hi_idx E2AD = clamp(3*E169 - 90, 0..255): rpm = (raw+90)*32/3; equidistant step 32 (0xE2AD); raw × 10.6667 + 960 rpm
- Evidence: 0x12D574: coolant search on breakpoint axis 0x5ACF; FD24.2 clear: E392 = curve 0x1145<<8 + (idle_target-idle_target_base)*cal 0x1141*4 (Q8), A/C tables 0x1178/0x1181; FD24.2 set: 0x1150, cal 0x1142, A/C tables 0x118A/0x1193; + curve 0x1166(sens_iat)<<4 + fuel_afterstart_idle_air; when FD10.10 (A/C idle-up/pre-engage request): + (curve A(E078) + E120) * curve 0x119C(E2AD); E120 = curve B(E078) for E11E calls (E11E preset from 0x116F(E078) while FD10.10 clear), then -cal 0x1143 every cal 0x1144 calls; + E588,E4EA,E4E4,E314,E50C,E7CE - E316; finally x (1 + curve 0x115B(coolant)*E7F8/8192).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 70 | 67 | 60 | 52 | 44 | 40 | 40 | 40 |

<a id="t11a5"></a>
### 0x11A5 · 1D 9 byte · `idle_offidle_air_clt_fac`

- File offset 0x091A5; read by function(s) 0x12D87A at 0x12D8F2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Coolant factor on the off-idle (above-target RPM) idle-air term E396.
- Values (med): raw × 0.0078125 factor. 0x12D87A: E396 = w * (2*raw)/256, i.e. factor raw/128 (calibrated 0.23 cold .. 0.94 warm).
- Evidence: 0x12D87A (called only by idle_offidle_outputs 0x12E15E, idle state off-idle): E2AF = 2*sat(8 + (E169 - idle_target_rpm32)); not in overrun cut (FD20.0 clear): w = curve 0x11AE(E2AF) * curve 0x11D0(E428>>8); in cut: w = curve 0x11BF(E2AF)<<8; idle_air_start E396 = lib_mul_u16_q8_sat16(curve 0x11A5(coolant)*2, w); E396 added into idle_air_cmd E3A4 by 0x12E2C0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 30 | 60 | 80 | 95 | 105 | 112 | 120 | 120 | 120 |

<a id="t11ae"></a>
### 0x11AE · 1D 17 byte · `idle_offidle_air_rpm`

- File offset 0x091AE; read by function(s) 0x12D87A at 0x12D8B0
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Off-idle (dashpot-like) idle-air vs engine speed above the idle target, when not in overrun fuel cut; scaled by MAP factor 0x11D0 and coolant factor 0x11A5.
- Values (med): raw × 0.75 steps. 0x12D87A: byte * curve 0x11D0 (=byte<<8 x factor/256) -> x coolant factor -> E396. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Row input: idle_rpm_err_idx E2AF = 2*sat(8 + (E169 - idle_target_rpm32)): engine speed minus idle target; equidistant step 16 (0xE2AF); raw × 16 − 256 rpm
- Evidence: 0x12D87A (called only by idle_offidle_outputs 0x12E15E, idle state off-idle): E2AF = 2*sat(8 + (E169 - idle_target_rpm32)); not in overrun cut (FD20.0 clear): w = curve 0x11AE(E2AF) * curve 0x11D0(E428>>8); in cut: w = curve 0x11BF(E2AF)<<8; idle_air_start E396 = lib_mul_u16_q8_sat16(curve 0x11A5(coolant)*2, w); E396 added into idle_air_cmd E3A4 by 0x12E2C0.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 20 | 25 | 25 | 25 | 33 | 37 | 50 | 66 | 75 | 90 | 115 | 140 | 170 | 200 |

<a id="t11bf"></a>
### 0x11BF · 1D 17 byte · `idle_offidle_air_rpm_cut`

- File offset 0x091BF; read by function(s) 0x12D87A at 0x12D8DE
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Off-idle idle-air vs engine speed above the idle target during overrun fuel cut (FD20.0).
- Values (med): raw × 0.75 steps. 0x12D87A: byte<<8 -> x coolant factor 0x11A5 -> E396. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Row input: idle_rpm_err_idx E2AF = 2*sat(8 + (E169 - idle_target_rpm32)): engine speed minus idle target; equidistant step 16 (0xE2AF); raw × 16 − 256 rpm
- Evidence: 0x12D87A (called only by idle_offidle_outputs 0x12E15E, idle state off-idle): E2AF = 2*sat(8 + (E169 - idle_target_rpm32)); not in overrun cut (FD20.0 clear): w = curve 0x11AE(E2AF) * curve 0x11D0(E428>>8); in cut: w = curve 0x11BF(E2AF)<<8; idle_air_start E396 = lib_mul_u16_q8_sat16(curve 0x11A5(coolant)*2, w); E396 added into idle_air_cmd E3A4 by 0x12E2C0.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 8 | 13 | 16 | 19 | 26 | 32 | 37 | 44 | 50 | 56 | 63 | 75 | 80 | 78 |

<a id="t11d0"></a>
### 0x11D0 · 1D 9 byte · `idle_offidle_air_map_fac`

- File offset 0x091D0; read by function(s) 0x12D87A at 0x12D8C6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP factor on the off-idle idle-air term (outside overrun cut), vs fast-filtered predicted MAP.
- Values (med): raw × 0.00390625 factor. 0x12D87A: multiplies curve 0x11AE; 0x80 = 0.5, 0xFF ~ 1.0, 0 at high MAP.
- Row input: high byte of load_pred_filt_fast E428 (fast-filtered predicted MAP, E26C byte units); equidistant step 32 (0xE428); raw × 0.359375 + 10 kPa
- Evidence: 0x12D87A (called only by idle_offidle_outputs 0x12E15E, idle state off-idle): E2AF = 2*sat(8 + (E169 - idle_target_rpm32)); not in overrun cut (FD20.0 clear): w = curve 0x11AE(E2AF) * curve 0x11D0(E428>>8); in cut: w = curve 0x11BF(E2AF)<<8; idle_air_start E396 = lib_mul_u16_q8_sat16(curve 0x11A5(coolant)*2, w); E396 added into idle_air_cmd E3A4 by 0x12E2C0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 180 | 220 | 255 | 255 | 125 | 0 | 0 |

<a id="t11de"></a>
### 0x11DE · 1D 9 byte · `idle_cl_integ_seed_clt`

- File offset 0x091DE; read by function(s) 0x12D160, 0x12DD8E at 0x12D27C, 0x12DDAA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle closed-loop integrator seed (stall reset) and upper limit in hold/reset mode, vs coolant temperature.
- Values (med): raw × 0.75 steps. 0x12DD8E: E390 = byte<<8 + cal 0x11FE*E7F8; 0x12D160: E3A0 upper clamp = cal 0xA796 + baro term + byte<<8 + A/C add. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D160 idle_air_closed_loop: baro index = 2*load_baro_inv (255 if E7F8>=0x80). Case 0: integrator E390 += (target-rpm)*cal 0x91D9 / -= (rpm-target)*cal 0x91DA, the decrement skipped when FD4E.15 (vehicle moving, vss_pulse_monitor 0x13B95C) and sens_map < curve 0x11F0(baro); A/C add a = curve 0x11E7(baro)<<8 when ac_option_bits.2 and FD10.9 clear; upper clamp E3A0 = E39A + cal + a, or in hold/reset (FD2C.5 / FD2C.8) = cal 0xA796 + cal 0x11FE*E7F8 + curve 0x11DE(coolant)<<8 + a. Case 3: E390 += 0x11E7<<8 on FD2C.4; E39A = curve 0x1208(baro)<<8 when immo_status_word.6 and E051=0. Case 5: E39A = curve 0x1208<<8. 0x12DD8E idle_air_stall_reset: E390 = 0x11DE(coolant)<<8 + cal 0x11FE*E7F8, E39A = 0x11FF(coolant)<<8 + same. 0x12DB0C uses 0x1208(baro)<<8 as the A/C ramp reference for E3A2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 90 | 62 | 45 | 33 | 25 | 22 | 21 | 20 | 21 |

<a id="t11e7"></a>
### 0x11E7 · 1D 9 byte · `idle_cl_ac_air_baro`

- File offset 0x091E7; read by function(s) 0x12D160 at 0x12D238, 0x12D438
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: A/C-related idle-air addition vs barometric pressure: raises the closed-loop integrator limit (ac_option_bits.2 set, FD10.9 clear) and is added to the integrator on FD2C.4.
- Values (low): raw × 0.75 steps. 0x12D160: byte<<8 added to the E3A0 upper clamp (case 0) and to E390 (case 3, FD2C.4). Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Row input: 2*load_baro_inv (E7F8 = 255 - baro in MAP-byte units), saturated 255: barometric pressure = (255 - raw/2)*0.359375 + 10; equidistant step 32 (0xE7F8); raw × -0.179688 + 101.64 kPa
- Evidence: 0x12D160 idle_air_closed_loop: baro index = 2*load_baro_inv (255 if E7F8>=0x80). Case 0: integrator E390 += (target-rpm)*cal 0x91D9 / -= (rpm-target)*cal 0x91DA, the decrement skipped when FD4E.15 (vehicle moving, vss_pulse_monitor 0x13B95C) and sens_map < curve 0x11F0(baro); A/C add a = curve 0x11E7(baro)<<8 when ac_option_bits.2 and FD10.9 clear; upper clamp E3A0 = E39A + cal + a, or in hold/reset (FD2C.5 / FD2C.8) = cal 0xA796 + cal 0x11FE*E7F8 + curve 0x11DE(coolant)<<8 + a. Case 3: E390 += 0x11E7<<8 on FD2C.4; E39A = curve 0x1208(baro)<<8 when immo_status_word.6 and E051=0. Case 5: E39A = curve 0x1208<<8. 0x12DD8E idle_air_stall_reset: E390 = 0x11DE(coolant)<<8 + cal 0x11FE*E7F8, E39A = 0x11FF(coolant)<<8 + same. 0x12DB0C uses 0x1208(baro)<<8 as the A/C ramp reference for E3A2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 20 | 20 | 30 | 32 | 35 | 37 | 39 | 41 | 43 |

<a id="t11f0"></a>
### 0x11F0 · 1D 9 byte · `idle_cl_dec_map_thr_baro`

- File offset 0x091F0; read by function(s) 0x12D160 at 0x12D1EA
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP threshold vs barometric pressure below which the idle integrator is not decreased while the vehicle moves (FD4E.15) with engine speed at or above target.
- Values (med): raw × 0.359375 + 10 kPa. 0x12D160 case 0: if sens_map < curve(baro idx) the integrator decrement is skipped (goto 0x12D222). Value in sens_map byte units.
- Row input: 2*load_baro_inv (E7F8 = 255 - baro in MAP-byte units), saturated 255: barometric pressure = (255 - raw/2)*0.359375 + 10; equidistant step 32 (0xE7F8); raw × -0.179688 + 101.64 kPa
- Evidence: 0x12D160 idle_air_closed_loop: baro index = 2*load_baro_inv (255 if E7F8>=0x80). Case 0: integrator E390 += (target-rpm)*cal 0x91D9 / -= (rpm-target)*cal 0x91DA, the decrement skipped when FD4E.15 (vehicle moving, vss_pulse_monitor 0x13B95C) and sens_map < curve 0x11F0(baro); A/C add a = curve 0x11E7(baro)<<8 when ac_option_bits.2 and FD10.9 clear; upper clamp E3A0 = E39A + cal + a, or in hold/reset (FD2C.5 / FD2C.8) = cal 0xA796 + cal 0x11FE*E7F8 + curve 0x11DE(coolant)<<8 + a. Case 3: E390 += 0x11E7<<8 on FD2C.4; E39A = curve 0x1208(baro)<<8 when immo_status_word.6 and E051=0. Case 5: E39A = curve 0x1208<<8. 0x12DD8E idle_air_stall_reset: E390 = 0x11DE(coolant)<<8 + cal 0x11FE*E7F8, E39A = 0x11FF(coolant)<<8 + same. 0x12DB0C uses 0x1208(baro)<<8 as the A/C ramp reference for E3A2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 45 | 42 | 39 | 36 | 35 | 35 | 35 | 35 |

<a id="t11ff"></a>
### 0x11FF · 1D 9 byte · `idle_cl_setpoint_seed_clt`

- File offset 0x091FF; read by function(s) 0x12DD8E at 0x12DDC8
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-air setpoint (E39A) seed vs coolant temperature on stall reset.
- Values (med): raw × 0.75 steps. 0x12DD8E: idle_air_setpoint E39A = byte<<8 + cal 0x11FE*load_baro_inv. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Evidence: 0x12D160 idle_air_closed_loop: baro index = 2*load_baro_inv (255 if E7F8>=0x80). Case 0: integrator E390 += (target-rpm)*cal 0x91D9 / -= (rpm-target)*cal 0x91DA, the decrement skipped when FD4E.15 (vehicle moving, vss_pulse_monitor 0x13B95C) and sens_map < curve 0x11F0(baro); A/C add a = curve 0x11E7(baro)<<8 when ac_option_bits.2 and FD10.9 clear; upper clamp E3A0 = E39A + cal + a, or in hold/reset (FD2C.5 / FD2C.8) = cal 0xA796 + cal 0x11FE*E7F8 + curve 0x11DE(coolant)<<8 + a. Case 3: E390 += 0x11E7<<8 on FD2C.4; E39A = curve 0x1208(baro)<<8 when immo_status_word.6 and E051=0. Case 5: E39A = curve 0x1208<<8. 0x12DD8E idle_air_stall_reset: E390 = 0x11DE(coolant)<<8 + cal 0x11FE*E7F8, E39A = 0x11FF(coolant)<<8 + same. 0x12DB0C uses 0x1208(baro)<<8 as the A/C ramp reference for E3A2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 36 | 29 | 24 | 20 | 16 | 15 | 14 | 14 | 14 |

<a id="t1208"></a>
### 0x1208 · 1D 9 byte · `idle_cl_setpoint_baro`

- File offset 0x09208; read by function(s) 0x12D160, 0x12DB0C at 0x12D4BA, 0x12D542, 0x12DBB0
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle-air setpoint E39A vs barometric pressure (no-A/C case) and base of the A/C ramp reference E3A2.
- Values (med): raw × 0.75 steps. 0x12D160 cases 3/5: E39A = byte<<8; 0x12DB0C: byte<<8 compared/ramped into idle_air_ac_ref E3A2. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Row input: 2*load_baro_inv (E7F8 = 255 - baro in MAP-byte units), saturated 255: barometric pressure = (255 - raw/2)*0.359375 + 10; equidistant step 32 (0xE7F8); raw × -0.179688 + 101.64 kPa
- Evidence: 0x12D160 idle_air_closed_loop: baro index = 2*load_baro_inv (255 if E7F8>=0x80). Case 0: integrator E390 += (target-rpm)*cal 0x91D9 / -= (rpm-target)*cal 0x91DA, the decrement skipped when FD4E.15 (vehicle moving, vss_pulse_monitor 0x13B95C) and sens_map < curve 0x11F0(baro); A/C add a = curve 0x11E7(baro)<<8 when ac_option_bits.2 and FD10.9 clear; upper clamp E3A0 = E39A + cal + a, or in hold/reset (FD2C.5 / FD2C.8) = cal 0xA796 + cal 0x11FE*E7F8 + curve 0x11DE(coolant)<<8 + a. Case 3: E390 += 0x11E7<<8 on FD2C.4; E39A = curve 0x1208(baro)<<8 when immo_status_word.6 and E051=0. Case 5: E39A = curve 0x1208<<8. 0x12DD8E idle_air_stall_reset: E390 = 0x11DE(coolant)<<8 + cal 0x11FE*E7F8, E39A = 0x11FF(coolant)<<8 + same. 0x12DB0C uses 0x1208(baro)<<8 as the A/C ramp reference for E3A2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 22 | 22 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |

<a id="t121b"></a>
### 0x121B · 1D 17 byte · `idle_tipout_air_rpm`

- File offset 0x0921B; read by function(s) 0x12D90C at 0x12D9AC
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Driving (throttle open, vehicle moving) idle-air term vs engine speed above idle target, kept as a ramped-down air reserve after the throttle closes (anti-stall dashpot).
- Values (med): raw × 0.75 steps. 0x12D90C: byte * 0x122C * 0x1237 >> 8 -> target E39C (= byte<<8 x two raw/256 factors) -> ramped E398. Idle-air unit: command words (E392/E396/E398/E390/E39A, summed into idle_air_cmd E3A4 -> idle_actuator_cmd F874) become stepper steps in 0x119034 as F874*cal 0x2F86(=192)/65536; a table byte shifted <<8 is therefore 0.75 step (unit chain E3A4->F874 med).
- Row input: idle_offidle_idx E2AE = 2*floor0(E169 - idle_target_rpm32) saturated (0x12DE3E): engine speed above idle target; equidistant step 16 (0xE2AE); raw × 16 rpm
- Evidence: 0x12D90C (32 ms) when FD20.13, sens_tps_rel > cal, E169 > target+cal, vss_nv_ratio > cal and vss_speed > cal: E2AE = idle_rpm_over_target_x2 (0x12DE3E); target E39C = (curve 0x1237(E428>>8) * (curve 0x121B(E2AE) * curve 0x122C(coolant, axis 0x5ACF))) >> 8; idle_air_offidle E398 ramps to it over cal steps and decays after the throttle closes; E398 added into idle_air_cmd E3A4.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 10 | 20 | 30 | 45 | 65 | 80 | 80 | 80 | 60 | 40 | 20 | 0 | 0 | 0 | 0 |

<a id="t122c"></a>
### 0x122C · 1D 11 byte · `idle_tipout_air_clt_fac`

- File offset 0x0922C; read by function(s) 0x12D90C at 0x12D982
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Coolant factor on the driving/tip-out idle-air term E398 (zero below about 0 °C).
- Values (med): raw × 0.00390625 factor. 0x12D90C: multiplies curve 0x121B and 0x1237, product >>8.
- Evidence: 0x12D90C (32 ms) when FD20.13, sens_tps_rel > cal, E169 > target+cal, vss_nv_ratio > cal and vss_speed > cal: E2AE = idle_rpm_over_target_x2 (0x12DE3E); target E39C = (curve 0x1237(E428>>8) * (curve 0x121B(E2AE) * curve 0x122C(coolant, axis 0x5ACF))) >> 8; idle_air_offidle E398 ramps to it over cal steps and decays after the throttle closes; E398 added into idle_air_cmd E3A4.

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 8 | 30 | 48 | 66 | 84 | 84 | 84 |

<a id="t1237"></a>
### 0x1237 · 1D 9 byte · `idle_tipout_air_map_fac`

- File offset 0x09237; read by function(s) 0x12D90C at 0x12D998
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP factor on the driving/tip-out idle-air term E398 vs fast-filtered predicted MAP (zero at high MAP).
- Values (med): raw × 0.00390625 factor. 0x12D90C: multiplies the other two curves; 0xC8 = 0.78, 0 at the top points.
- Row input: high byte of load_pred_filt_fast E428 (fast-filtered predicted MAP, E26C byte units); equidistant step 32 (0xE428); raw × 0.359375 + 10 kPa
- Evidence: 0x12D90C (32 ms) when FD20.13, sens_tps_rel > cal, E169 > target+cal, vss_nv_ratio > cal and vss_speed > cal: E2AE = idle_rpm_over_target_x2 (0x12DE3E); target E39C = (curve 0x1237(E428>>8) * (curve 0x121B(E2AE) * curve 0x122C(coolant, axis 0x5ACF))) >> 8; idle_air_offidle E398 ramps to it over cal steps and decays after the throttle closes; E398 added into idle_air_cmd E3A4.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 200 | 200 | 200 | 150 | 110 | 50 | 0 | 0 |

<a id="t1255"></a>
### 0x1255 · 1D 17 byte · `idle_air_init_ect_curve`

- File offset 0x09255; read by function(s) 0x12E0E2 at 0x12E106
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Default (open-loop) idle-air stepper command vs coolant; multiplied by the baro curve 0x1266.
- Values (med): raw × 0.9375 steps. 0x12E0E2: E3A4 = 1255·1266·0x800>>8 = 1255·1266·8 (idle-air counts); stepper target F6D8 = E3A4(F874)·cal 0x2F86(192)/65536 (0x119034). Exact: steps = raw1255·raw1266·3/128; the scale 0.9375 assumes 1266 = 40 (its sea-level value).
- Evidence: 0x12E0E2: lib_mul_u16_q8_sat16(c1255*c1266, 0x800) -> idle_air_cmd E3A4; 0x12CED8 E38C = E3A4 -> F874; 0x119034: F874 * movbz 0x2F86 (=0xC0) + 0x8000 >> 16 -> F6D8 (max 0xCC steps).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 218 | 168 | 113 | 78 | 65 | 58 | 54 | 50 | 46 | 43 | 40 | 37 | 35 | 35 | 36 | 37 |

<a id="t1266"></a>
### 0x1266 · 1D 9 byte · `idle_air_init_load_curve`

- File offset 0x09266; read by function(s) 0x12E0E2 at 0x12E118
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Altitude multiplier for the default idle-air command (more air at lower baro).
- Values (med): raw × 0.025 factor. 0x12E0E2: multiplied with curve 0x1255 (steps = raw1255·raw1266·3/128). Scale normalises to the sea-level value 40 (= x1.0); values 40..89 = x1.0..x2.23.
- Row input: 2 x load_baro_inv (E7F8) saturated = baro deficit; baro = 101.64 kPa - 0.1797·raw (0xE122); raw × -0.179688 + 101.64 kPa
- Evidence: 0x12E0E2: E122 = lib_add_u8_sat(E7F8,E7F8); interp1d_u8_equidistant(0x1266,0x5AC2,E122). E7F8 = 255 - baro MAP byte (0x13AE66).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 45 | 50 | 55 | 61 | 68 | 78 | 89 |

<a id="t127b"></a>
### 0x127B · 1D 17 byte · `idle_target_curve`

- File offset 0x0927B; read by function(s) 0x12E35A at 0x12E372
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Base idle speed target vs coolant temperature (E126).
- Values (high): raw × 16 rpm. 0x12E35A: E126 = curve; E124 = max(E126 + after-start term, A/C, battery, floors ...) in rpm/16.
- Evidence: 0x12E35A: idle_target_base = interp1d_u8_equidistant(0x127B,0x5AC3,E225) when !FD24.2; E124 rpm/16 (FIRMWARE §8.2).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 78 | 78 | 75 | 72 | 67 | 63 | 61 | 58 | 55 | 53 | 50 | 47 | 47 | 47 | 47 | 49 | 51 |

<a id="t128c"></a>
### 0x128C · 1D 17 byte · `idle_target_curve_alt`

- File offset 0x0928C; read by function(s) 0x12E35A at 0x12E390
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Alternative base idle speed target vs coolant, used when FD24.2 is set.
- Values (high): raw × 16 rpm. 0x12E35A: E126 = curve when FD24.2 (also selects A/C idle target idle_target_ac_alt); rpm/16.
- Evidence: 0x12E35A: else-branch interp1d_u8_equidistant(0x128C,0x5AC3,E225) -> E126.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 88 | 83 | 78 | 73 | 68 | 72 | 60 | 58 | 56 | 54 | 51 | 49 | 47 | 47 | 47 | 49 | 52 |

<a id="t129d"></a>
### 0x129D · 1D 11 byte · `ign_idle_adv_ect`

- File offset 0x0929D; read by function(s) 0x12E5DC at 0x12E630
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Closed-throttle (ignition mode 2) base spark advance over coolant.
- Values (high): raw × 0.375 − 23 deg BTDC. 0x12E5DC: E127 = clamp(min(K*(E124 - E126)>>8, max) + CURVE_129D(E225) [+ 0x12A8 if FD24.2] [+ A/C 0x12B3/0x12BC] - E1F2 - f(0x1372E0), 0..255); 0x12BAA0 mode 2 advance = E127 + E10B + E1E4 - E10E. Absolute advance: 103 -> 15.6 deg, 74 -> 4.75 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Evidence: 0x12E5DC lib_axis_search_u8_x(0x5acf, sens_coolant); lib_interp1d_u8(&ign_idle_adv_ect); sum, clamp, store ign_idle_adv; 0x12BAA0 mode-2 sum

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 103 | 103 | 103 | 99 | 95 | 90 | 84 | 79 | 74 | 74 | 74 |

<a id="t12a8"></a>
### 0x12A8 · 1D 11 byte · `ign_idle_adv_ect_ingear`

- File offset 0x092A8; read by function(s) 0x12E5DC at 0x12E64C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Extra closed-throttle spark advance over coolant added when the automatic gearbox reports in gear (FD24.2, CAN); all 0.
- Values (high): raw × 0.375 deg. 0x12E5DC: if FD24.2: E127 sum += CURVE_12A8(E225) (unsigned). FD24.2 = in gear from CAN gearbox frame F697 bits 1:0 (FIRMWARE 9.4).
- Evidence: 0x12E5DC: 'if ((DAT_00fd24 & 4) != 0) sVar6 += lib_interp1d_u8(&ign_idle_adv_ect_ingear)'; FIRMWARE 9.4 decode row (FD24.2 = in gear)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t12b3"></a>
### 0x12B3 · 1D 9 byte · `ign_idle_adv_ac`

- File offset 0x092B3; read by function(s) 0x12E5DC at 0x12E668
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle spark advance added while the A/C clutch is engaged (FD72.10), vs compressor torque estimate E078 (FD24.2 clear); all zero here.
- Values (med): raw × 0.375 °. 0x12E5DC: added to E127 (0.375° per count).
- Evidence: 0x12E5DC: E127 = min(cal 0x12C5,(E124-E126)*cal 0x12C6>>8) + curve 0x129D(coolant) [+ 0x12A8 if FD24.2] + (if FD72.10 A/C clutch on: curve 0x12B3(E078) when FD24.2 clear, 0x12BC(E078) when set) - E1F2 - fuel_afterstart_idle_spark, clamped 0..255; E127 is the absolute idle spark base (0.375·raw-23 °BTDC) of the mode-2 sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t12bc"></a>
### 0x12BC · 1D 9 byte · `ign_idle_adv_ac_in_gear`

- File offset 0x092BC; read by function(s) 0x12E5DC at 0x12E67E
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Idle spark advance added with the A/C clutch engaged when FD24.2 (in gear, auto gearbox) is set; constant 11 (4.1°) here.
- Values (med): raw × 0.375 °. 0x12E5DC: added to E127 (0.375° per count).
- Evidence: 0x12E5DC: E127 = min(cal 0x12C5,(E124-E126)*cal 0x12C6>>8) + curve 0x129D(coolant) [+ 0x12A8 if FD24.2] + (if FD72.10 A/C clutch on: curve 0x12B3(E078) when FD24.2 clear, 0x12BC(E078) when set) - E1F2 - fuel_afterstart_idle_spark, clamped 0..255; E127 is the absolute idle spark base (0.375·raw-23 °BTDC) of the mode-2 sum.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 |

<a id="t1309"></a>
### 0x1309 · 2D 9x9 byte · `knk_step_map_lo`

- File offset 0x09309; read by function(s) 0x12F292 at 0x12F364
- Rows: computed in function (`RL3`); axis cal 0x13FC (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)
- What it is: Knock retard step added per knock event vs knock intensity and RPM/32 (load_map_rel E26B < cal 0x1307 (107)).
- Values (high): raw × 0.375 °CA. 0x12F292: E140[cyl] += step, capped at cal 0x141A (30 = 11.25°); E12C applied = E140(+adaptive), subtracted from the advance byte in 0x12B8B4 (0.375°/count). Values all 0.
- Row input: knock intensity knk_ratio[cyl] (E3BA, Q14, 0x4000 = detection threshold) >> 8; also stored in E2B2 (0xE3BA); raw × 0.015625 x threshold
- Evidence: 0x12E90C: knk_retard_control(E3BA[cyl]); 0x12F292: E2B2 = param>>8; lib_axis_search_u8_x(0x13FC, param>>8); axis_y(0x5ADB,E169); lib_interp2d_u8(map); add_u16_sat; cap knk_retard_max. 0x12B8B4: adv -= E12C[cyl].

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **40** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **70** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **80** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **90** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **100** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **110** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **130** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **160** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **200** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t135a"></a>
### 0x135A · 2D 9x9 byte · `knk_step_map_mid`

- File offset 0x0935A; read by function(s) 0x12F292 at 0x12F396
- Rows: computed in function (`RL5`); axis cal 0x13FC (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)
- What it is: Knock retard step added per knock event vs knock intensity and RPM/32 (cal 0x1307 <= E26B < cal 0x1308 (193)).
- Values (high): raw × 0.375 °CA. 0x12F292: E140[cyl] += step, capped at cal 0x141A (30 = 11.25°); E12C applied = E140(+adaptive), subtracted from the advance byte in 0x12B8B4 (0.375°/count). Values 3..13 raw.
- Row input: knock intensity knk_ratio[cyl] (E3BA, Q14, 0x4000 = detection threshold) >> 8; also stored in E2B2 (0xE3BA); raw × 0.015625 x threshold
- Evidence: 0x12E90C: knk_retard_control(E3BA[cyl]); 0x12F292: E2B2 = param>>8; lib_axis_search_u8_x(0x13FC, param>>8); axis_y(0x5ADB,E169); lib_interp2d_u8(map); add_u16_sat; cap knk_retard_max. 0x12B8B4: adv -= E12C[cyl].

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **40** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **70** | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| **80** | 3 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 |
| **90** | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |
| **100** | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 | 6 |
| **110** | 7 | 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 |
| **130** | 7 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 |
| **160** | 7 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |
| **200** | 7 | 13 | 13 | 13 | 13 | 13 | 13 | 13 | 13 |

<a id="t13ab"></a>
### 0x13AB · 2D 9x9 byte · `knk_step_map_hi`

- File offset 0x093AB; read by function(s) 0x12F292 at 0x12F3BE
- Rows: computed in function (`RL4`); axis cal 0x13FC (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)
- What it is: Knock retard step added per knock event vs knock intensity and RPM/32 (E26B >= cal 0x1308 (193)).
- Values (high): raw × 0.375 °CA. 0x12F292: E140[cyl] += step, capped at cal 0x141A (30 = 11.25°); E12C applied = E140(+adaptive), subtracted from the advance byte in 0x12B8B4 (0.375°/count). Values 3..18 raw.
- Row input: knock intensity knk_ratio[cyl] (E3BA, Q14, 0x4000 = detection threshold) >> 8; also stored in E2B2 (0xE3BA); raw × 0.015625 x threshold
- Evidence: 0x12E90C: knk_retard_control(E3BA[cyl]); 0x12F292: E2B2 = param>>8; lib_axis_search_u8_x(0x13FC, param>>8); axis_y(0x5ADB,E169); lib_interp2d_u8(map); add_u16_sat; cap knk_retard_max. 0x12B8B4: adv -= E12C[cyl].

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **40** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **70** | 0 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| **80** | 0 | 4 | 9 | 9 | 9 | 7 | 7 | 4 | 4 |
| **90** | 1 | 5 | 10 | 10 | 10 | 8 | 8 | 5 | 5 |
| **100** | 2 | 6 | 11 | 11 | 11 | 9 | 9 | 6 | 6 |
| **110** | 3 | 8 | 13 | 13 | 13 | 11 | 11 | 8 | 8 |
| **130** | 5 | 9 | 14 | 14 | 14 | 12 | 12 | 9 | 9 |
| **160** | 6 | 10 | 15 | 15 | 15 | 13 | 13 | 10 | 10 |
| **200** | 7 | 13 | 18 | 18 | 18 | 16 | 16 | 13 | 13 |

<a id="t147a"></a>
### 0x147A · 1D 9 byte · `knk_window_start_load`

- File offset 0x0947A; read by function(s) 0x12E90C at 0x12ED38
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Load-dependent offset added to the per-cylinder knock-window start angle.
- Values (high): raw °CA. 0x12E90C: E2B3 = base[cyl][rpm idx] + curve(E26B); 0x118BD4 converts degrees to 1/16-tooth ticks (deg·16/6, 6° per tooth).
- Evidence: 0x12E90C: interp1d_u8_equidistant(0x147A,0x5AC2,E26B); lib_add_u8_sat(base, .) -> E2B3; knk_window_to_ticks(E2B3, len) F8B6 = deg*16/6.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 2 | 3 | 3 | 5 | 5 |

<a id="t1497"></a>
### 0x1497 · 1D 9 byte · `knk_freq_curve`

- File offset 0x09497; read by function(s) 0x12EF34 at 0x12EF4E
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Knock-chip band-pass centre-frequency code vs RPM/32 (E26B < cal 0x14B2 (129)).
- Values (med): raw code. 0x12EF34: code + per-cyl s8 offset cal 0x14B4 -> F724, sent as SPI byte F729 = F724 & 0x3F (TPIC8101/HIP9011 00FFFFFF frequency command). Chip code -> kHz is the chip's non-linear table, not in the firmware.
- Evidence: 0x12EF34: interp1d_u8_equidistant(curve,0x5AC2,E169) chosen by load_map_rel vs 0x14B2/0x14B3; lib_add_u8_s8_sat(.,cal 0x14B4[cyl]) -> knk_chip_freq.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 37 | 38 | 38 | 41 | 41 |

<a id="t14a0"></a>
### 0x14A0 · 1D 9 byte · `knk_freq_curve_mid`

- File offset 0x094A0; read by function(s) 0x12EF34 at 0x12EF6C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Knock-chip band-pass centre-frequency code vs RPM/32 (cal 0x14B2 <= E26B < cal 0x14B3 (193)).
- Values (med): raw code. 0x12EF34: code + per-cyl s8 offset cal 0x14B4 -> F724, sent as SPI byte F729 = F724 & 0x3F (TPIC8101/HIP9011 00FFFFFF frequency command). Chip code -> kHz is the chip's non-linear table, not in the firmware.
- Evidence: 0x12EF34: interp1d_u8_equidistant(curve,0x5AC2,E169) chosen by load_map_rel vs 0x14B2/0x14B3; lib_add_u8_s8_sat(.,cal 0x14B4[cyl]) -> knk_chip_freq.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 39 | 40 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t14a9"></a>
### 0x14A9 · 1D 9 byte · `knk_freq_curve_high`

- File offset 0x094A9; read by function(s) 0x12EF34 at 0x12EF80
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Knock-chip band-pass centre-frequency code vs RPM/32 (E26B >= cal 0x14B3).
- Values (med): raw code. 0x12EF34: code + per-cyl s8 offset cal 0x14B4 -> F724, sent as SPI byte F729 = F724 & 0x3F (TPIC8101/HIP9011 00FFFFFF frequency command). Chip code -> kHz is the chip's non-linear table, not in the firmware.
- Evidence: 0x12EF34: interp1d_u8_equidistant(curve,0x5AC2,E169) chosen by load_map_rel vs 0x14B2/0x14B3; lib_add_u8_s8_sat(.,cal 0x14B4[cyl]) -> knk_chip_freq.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 38 | 38 | 38 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t14bc"></a>
### 0x14BC · 2D 20x5 byte · `knk_gain_map`

- File offset 0x094BC; read by function(s) 0x12EF34 at 0x12F1D2
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Knock-chip programmable gain code vs RPM and load.
- Values (med): raw code. 0x12EF34: code + per-cyl s8 cal 0x14B8, max 63 -> E14D[cyl]/F725, sent as SPI byte 0x80|F725 (TPIC8101/HIP9011 gain command 10GGGGGG). Code -> gain is the chip's table.
- Evidence: 0x12EF34: lib_axis_save_x; axis_search_u8_y(0x5AF7,E26B); lib_interp2d_u8(0x14BC); add s8 0x14B8[cyl]; min 0x3F -> knk_gain_cyl/knk_chip_gain.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **600** | 0 | 3 | 5 | 7 | 11 |
| **750** | 0 | 3 | 5 | 7 | 11 |
| **848** | 0 | 3 | 5 | 7 | 11 |
| **1000** | 0 | 3 | 5 | 7 | 11 |
| **1200** | 0 | 2 | 4 | 6 | 12 |
| **1400** | 0 | 2 | 5 | 7 | 13 |
| **1600** | 2 | 2 | 5 | 8 | 14 |
| **1900** | 2 | 2 | 5 | 9 | 15 |
| **2100** | 2 | 3 | 5 | 6 | 15 |
| **2250** | 3 | 4 | 5 | 7 | 15 |
| **2450** | 6 | 6 | 6 | 7 | 15 |
| **2900** | 8 | 8 | 10 | 11 | 16 |
| **3200** | 11 | 14 | 14 | 14 | 16 |
| **3500** | 13 | 15 | 21 | 19 | 19 |
| **3900** | 25 | 21 | 22 | 23 | 22 |
| **4200** | 30 | 28 | 25 | 24 | 25 |
| **4450** | 38 | 34 | 26 | 24 | 26 |
| **4900** | 29 | 29 | 25 | 22 | 24 |
| **5301** | 31 | 32 | 34 | 24 | 28 |
| **6001** | 26 | 30 | 38 | 32 | 32 |

<a id="t154a"></a>
### 0x154A · 1D 9 byte · `knk_diag_ok_cnt_thr`

- File offset 0x0954A; read by function(s) 0x12F738 at 0x12F78C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Number of plausible-noise knock-window events (reference cylinder) needed within the diagnostic timer to clear the pending knock-sensor fault FD2E.7, vs engine speed.
- Values (med): raw count. 0x12F738: knk_diag_cnt_thresh E151 = sat(curve(E169) + ((knk_signal_divisor - knk_cyl_gain[cal 0x1548])*cal 0x1553>>8)); when knk_diag_timer0 expires and knk_diag_ok_cnt E152 > threshold, FD2E.7 is cleared (DTC 6 / 0x34 handling).
- Evidence: 0x12F738: lib_interp1d_u8_equidistant(0x154A,0x5AC2,eng_speed_rpm32) + gain correction -> knk_diag_cnt_thresh; compared with knk_diag_ok_cnt (incremented when knk_noise_dev >= curve knk_diag_noise_curve(E169)).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 8 | 8 | 10 | 14 | 16 | 5 | 5 |

<a id="t1564"></a>
### 0x1564 · 1D 9 byte · `lam_bias_load`

- File offset 0x09564; read by function(s) 0x13094C at 0x1309E8
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda controller rich/lean asymmetry (bias) per O2 switch vs load, vehicle speed E281 < cal 0x1563 (55 km/h).
- Values (med): (raw − 128) × 0.0244141 % λ-factor. 0x13094C: E3EC = (raw-128)·16 + rear-O2 trim E3F4; when the hold timer is 0 half of it, (raw-128)·8 counts of E3D6 (0x8000 = 1.0), is subtracted after a lean switch and added to the step down after a rich switch, i.e. positive = leaner.
- Evidence: 0x13094C: if vss_speed < DAT_109563 curve 0x1564 else 0x156D (interp1d_u8_equidistant(.,0x5AC2,E26B)); lam_bias = (v-0x80)<<4 + lam_rear_trim; sVar9 = lam_bias>>1; next = E3D6 + (P - sVar9) / E3D6 - (P + sVar9).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 90 | 80 | 76 | 72 | 68 | 68 | 68 |

<a id="t156d"></a>
### 0x156D · 1D 9 byte · `lam_bias_load_highspeed`

- File offset 0x0956D; read by function(s) 0x13094C at 0x130A00
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda controller rich/lean asymmetry (bias) per O2 switch vs load, vehicle speed E281 >= cal 0x1563 (55 km/h).
- Values (med): (raw − 128) × 0.0244141 % λ-factor. 0x13094C: E3EC = (raw-128)·16 + rear-O2 trim E3F4; when the hold timer is 0 half of it, (raw-128)·8 counts of E3D6 (0x8000 = 1.0), is subtracted after a lean switch and added to the step down after a rich switch, i.e. positive = leaner.
- Evidence: 0x13094C: if vss_speed < DAT_109563 curve 0x1564 else 0x156D (interp1d_u8_equidistant(.,0x5AC2,E26B)); lam_bias = (v-0x80)<<4 + lam_rear_trim; sVar9 = lam_bias>>1; next = E3D6 + (P - sVar9) / E3D6 - (P + sVar9).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 90 | 80 | 72 | 64 | 60 | 60 | 60 |

<a id="t157b"></a>
### 0x157B · 1D 9 byte · `lam_int_rpm`

- File offset 0x0957B; read by function(s) 0x130E64 at 0x130E96
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda integrator step per 8 ms vs RPM (multiplied by the load curve 0x1584).
- Values (high): raw × 0.00305176 %/8ms. 0x130E64: E2B9 = 157B·1584>>8 counts of E3D6 (0x8000 = λ-factor 1.0) added/subtracted every lam_controller call (task 7, 8 ms). Scale valid with 1584 = 256; 1 count = 0.381 %/s.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x130E64: interp1d_u8_equidistant(0x157B,0x5AC2,E16A) * interp(0x1584,E26B) >> 8 -> lam_int_step; 0x130B0E: E3D6 = add_u16_s16_sat(E3D6, ±step); called from 0x1302E4 (task 7 8 ms).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 64 | 90 | 128 | 144 | 171 | 194 | 204 | 204 |

<a id="t1584"></a>
### 0x1584 · 1D 9 byte · `lam_int_load`

- File offset 0x09584; read by function(s) 0x130E64 at 0x130EA8
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Load multiplier for the lambda integrator step.
- Values (high): raw × 0.00390625 factor. 0x130E64: step = curve 0x157B(RPM)·raw>>8, i.e. multiplier raw/256.
- Evidence: 0x130E64: (uVar4 & 0xff) * (uVar5 & 0xff) >> 8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 45 | 45 | 45 | 55 | 70 | 80 | 70 | 60 | 60 |

<a id="t158f"></a>
### 0x158F · 1D 9 byte · `lam_pjump_rpm`

- File offset 0x0958F; read by function(s) 0x13075C at 0x1307E2
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda proportional jump at an O2 switch vs RPM (steady load).
- Values (high): raw × 0.390625 % λ-factor. 0x13075C -> E158; 0x13094C adds (E158 + previous E158)<<7 plus the no-switch accumulator to E3D6 (0x8000 = 1.0): one count = 1/256 = 0.39 % of the lambda factor per term. Replaced by cal 0x158D when MAP <= cal 0x158E or FD2C.4.
- Row input: RPM zoom E16A (argument passed by 0x13094C) (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x13094C: lam_calc_pjump(crank_rpm_axis); 0x13075C: interp1d_u8_equidistant(curve,0x5AC2,param) -> E158 (transient choice by FD30.10 and E164-(E42A>>8) vs cal 0x1598/0x1599); 0x13094C: add_u16_sat(E3DA>>1, E158<<7), add (E3EA<<7).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 13 | 14 | 15 | 16 | 18 | 18 | 18 | 18 | 18 |

<a id="t159a"></a>
### 0x159A · 1D 9 byte · `lam_pjump_decel`

- File offset 0x0959A; read by function(s) 0x13075C at 0x1307CC
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda proportional jump vs RPM while predicted MAP is falling (E164 - (E42A>>8) <= -cal 0x1599); all 0.
- Values (high): raw × 0.390625 % λ-factor. 0x13075C -> E158; 0x13094C adds (E158 + previous E158)<<7 plus the no-switch accumulator to E3D6 (0x8000 = 1.0): one count = 1/256 = 0.39 % of the lambda factor per term. Replaced by cal 0x158D when MAP <= cal 0x158E or FD2C.4.
- Row input: RPM zoom E16A (argument passed by 0x13094C) (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x13094C: lam_calc_pjump(crank_rpm_axis); 0x13075C: interp1d_u8_equidistant(curve,0x5AC2,param) -> E158 (transient choice by FD30.10 and E164-(E42A>>8) vs cal 0x1598/0x1599); 0x13094C: add_u16_sat(E3DA>>1, E158<<7), add (E3EA<<7).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15a3"></a>
### 0x15A3 · 1D 9 byte · `lam_pjump_accel`

- File offset 0x095A3; read by function(s) 0x13075C at 0x1307A2
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Lambda proportional jump vs RPM while predicted MAP is rising (E164 - (E42A>>8) >= cal 0x1598); all 0.
- Values (high): raw × 0.390625 % λ-factor. 0x13075C -> E158; 0x13094C adds (E158 + previous E158)<<7 plus the no-switch accumulator to E3D6 (0x8000 = 1.0): one count = 1/256 = 0.39 % of the lambda factor per term. Replaced by cal 0x158D when MAP <= cal 0x158E or FD2C.4.
- Row input: RPM zoom E16A (argument passed by 0x13094C) (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x13094C: lam_calc_pjump(crank_rpm_axis); 0x13075C: interp1d_u8_equidistant(curve,0x5AC2,param) -> E158 (transient choice by FD30.10 and E164-(E42A>>8) vs cal 0x1598/0x1599); 0x13094C: add_u16_sat(E3DA>>1, E158<<7), add (E3EA<<7).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15ae"></a>
### 0x15AE · 1D 20 byte · `lam_fullload_target`

- File offset 0x095AE; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: Open-loop (full-load) lambda factor target vs RPM; E156 is interpolated towards it above the full-load MAP threshold.
- Values (high): raw × 0.0078125 factor. 0x13062A -> E156; 0x130026 state 2 ramps E3D6 up to E156<<8 (E3D6 0x8000 = 1.0), i.e. fuel multiplier raw/128 (λ ≈ 128/raw); 150 = x1.17, 255 = x1.99.
- Evidence: 0x13062A: bVar6 = lib_interp1d_u8(ptr[FD50.0] from prog 0x111E44); E156 = 0x1555 + (MAP-E0CE)(bVar6-0x1555)/(255-E0CE); 0x130026: lib_clamp_u16(E3D6+ramp, 0, E156<<8).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 166 | 171 | 197 | 208 | 245 | 245 | 255 |

<a id="t15c2"></a>
### 0x15C2 · 1D 20 byte · `lam_fullload_target_alt`

- File offset 0x095C2; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Dormant (FD50.0 branch).
- What it is: Alternative open-loop lambda factor target vs RPM, selected when FD50.0 (dormant, all 0).
- Values (high): raw × 0.0078125 factor. Same use as 0x15AE (0x13062A pointer table prog 0x111E44 index FD50.0).
- Evidence: 0x13062A: *(0x111E44 + 2*(FD50.0)).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15de"></a>
### 0x15DE · 1D 9 byte · `lam_fullload_delay`

- File offset 0x095DE; read by function(s) 0x130812 at 0x1308A2
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Delay before open-loop full-load enrichment is entered after full load is detected, vs RPM.
- Values (med): raw × 0.512 s. 0x130812: E06F = curve when full load (FD20.9) starts; FD30.0 set when E06F reaches 0. E06F lies in byte-timer block E06B..E075 decremented every 512 ms by 0x138E5E (pointer tables prog 0x112230/0x112256, slot 4).
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x130812: E06F = interp1d_u8_equidistant(0x15DE,0x5AC2,E16A); 0x138E5E: slot = ctz(E50A)+1 -> 32 ms·2^slot; slot 4 = 0xE06B..0xE076.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 64 | 64 | 29 | 4 | 3 | 0 |

<a id="t15ea"></a>
### 0x15EA · 1D 9 byte · `lam_test_step_rpm`

- File offset 0x095EA; read by function(s) 0x130BC4 at 0x130BF6, 0x130C52
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Forced lambda excursion step per 8 ms vs RPM (catalyst/2nd-sensor test), x load curve 0x15F3; all 0.
- Values (med): raw × 0.00305176 %/8ms. 0x130BC4: step = 15EA·15F3>>8 counts of E3D6 (0x8000 = 1.0) added/subtracted per lam_controller call (8 ms). Scale valid with 15F3 = 256.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x130BC4: interp(0x15EA,E16A)*interp(0x15F3,E26B)>>8 -> E2B8; E3D6 ± step; called from 0x1302E4.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15f3"></a>
### 0x15F3 · 1D 9 byte · `lam_test_step_load`

- File offset 0x095F3; read by function(s) 0x130BC4 at 0x130C08, 0x130C64
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Load multiplier for the forced lambda excursion step; all 0.
- Values (med): raw × 0.00390625 factor. 0x130BC4: multiplier raw/256 on curve 0x15EA.
- Evidence: 0x130BC4: (a*b)>>8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t160e"></a>
### 0x160E · 2D 9x9 byte · `lam_rear_target_map`

- File offset 0x0960E; read by function(s) 0x12F9D8 at 0x12FA18
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM zoom (byte) `0xe16a`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Downstream (post-cat) O2 sensor voltage target vs load and RPM.
- Values (med): raw × 0.00977 V. 0x12F9D8 (task 3, 64 ms): E15C = map; error = (E3FE>>8) - E15C where E3FE is the filtered downstream O2 byte E15D (0x131526); PI output E3F4 trims the lambda bias. Values 65..77 = 0.64..0.75 V.
- Evidence: 0x12F9D8: lib_interp2d_u8_equidistant(0x160E,0x5AC7,E26B,E16A) -> E15C; sVar2 = (E3FE>>8) - E15C; prop = sVar2*kp. O2 V = raw x 0.00977 (FIRMWARE §8.2).

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 65 | 66 | 67 | 67 | 67 | 66 | 66 | 66 | 66 |
| **32** | 65 | 67 | 67 | 67 | 67 | 66 | 66 | 66 | 66 |
| **64** | 65 | 67 | 72 | 72 | 69 | 68 | 68 | 66 | 66 |
| **96** | 65 | 66 | 77 | 76 | 71 | 70 | 68 | 66 | 66 |
| **128** | 66 | 66 | 77 | 76 | 71 | 70 | 70 | 65 | 65 |
| **160** | 67 | 67 | 74 | 75 | 71 | 70 | 70 | 65 | 65 |
| **192** | 67 | 67 | 72 | 74 | 72 | 71 | 70 | 65 | 65 |
| **224** | 67 | 67 | 72 | 74 | 72 | 71 | 70 | 65 | 65 |
| **255** | 67 | 67 | 72 | 74 | 72 | 71 | 70 | 65 | 65 |

<a id="t1687"></a>
### 0x1687 · 1D 9 byte · `lam_heater1_map_limit`

- File offset 0x09687; read by function(s) 0x1315AC at 0x131758
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Upstream O2 heater 1: maximum MAP vs RPM/32 for heater operation (off above it, on below it minus cal 0x1690).
- Values (high): raw × 0.359375 + 10 kPa. 0x1315AC: heater 1 reset when sens_map E26C > curve or E281 > cal 0x1691; enabled when E26C <= curve - cal 0x1690 and speed <= cal 0x1691 - 0x1692. Compared with the raw MAP byte, so the MAP transfer applies.
- Evidence: 0x1315AC: bVar6 = interp1d_u8_equidistant(0x1687,0x5AC2,E169); if (bVar6 < sens_map || vss_speed > 0x1691) lam_heater1_reset() else if sens_map <= bVar6-0x1690 ... lam_heater1().

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 156 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t1693"></a>
### 0x1693 · 1D 9 byte · `lam_heater2_map_limit`

- File offset 0x09693; read by function(s) 0x1315AC at 0x1317C4
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Downstream O2 heater 2: maximum MAP vs RPM/32 for heater operation (all 255 = no limit).
- Values (med): raw × 0.359375 + 10 kPa. 0x1315AC: same logic as 0x1687 with cal 0x169C..0x169E, after delay E410 has expired.
- Evidence: 0x1315AC: interp1d_u8_equidistant(0x1693,0x5AC2,E169) vs sens_map.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t16ae"></a>
### 0x16AE · 1D 9 byte · `load_flow_gain_rpm`

- File offset 0x096AE; read by function(s) 0x131BB6 at 0x131C58
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: RPM-dependent gain from throttle flow (period x area) to modeled air mass E434.
- Values (high): raw × 0.00390625 factor. 0x131BB6 (8 ms): E434 = min(mul_q12(E440, area)·raw/256, cal 0x28AC); E163 = E434/cal 0x16AB.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x131BB6: sVar10 = interp1d_u8_equidistant(0x16AE,0x5AC2,E16A); lib_mul_u16_hi(sVar9, sVar10<<8) = x·raw/256.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 130 | 150 | 160 | 170 | 180 | 190 | 190 | 190 | 190 |

<a id="t16b7"></a>
### 0x16B7 · 1D 9 byte · `load_flow_gain_rpm_alt`

- File offset 0x096B7; read by function(s) 0x131BB6 at 0x131C76
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Alternative flow-to-air-mass gain vs RPM, used when FD72.13 (low MAP/baro ratio flag from curves 0x22A0/0x22B1) is set.
- Values (high): raw × 0.00390625 factor. 0x131BB6: same as 0x16AE, selected by FD72.13.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x131BB6: if (FD72 & 0x2000) curve 0x16B7.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 205 | 183 | 179 | 170 | 167 | 167 | 166 | 170 |

<a id="t16c0"></a>
### 0x16C0 · 1D 9 byte · `load_pred_map_max`

- File offset 0x096C0; read by function(s) 0x131F8A at 0x131F9A
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Upper limit of the manifold-model target E430 vs RPM.
- Values (low): raw × 256 model counts. 0x131F8A: E430 = min(raw<<8, E434·E167·256/32768). E430/E42E are internal manifold-model units (E42E capped by cal 0x28B4 = 18358 as ambient), no physical unit.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x131F8A: sVar4 = interp1d_u8_equidistant(0x16C0,0x5AC2,E16A); uVar6 = sVar4*0x100; uVar5 = lib_mul_u16_q15_sat(E167<<8, E434); E430 = min.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 245 | 228 | 209 | 197 | 190 | 183 | 181 |

<a id="t16c9"></a>
### 0x16C9 · 1D 9 byte · `load_lead_gain_load`

- File offset 0x096C9; read by function(s) 0x131BB6 at 0x131D6E
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Load-dependent gain of the MAP lead (transient prediction) term, further scaled by baro.
- Values (med): raw × 0.00390625 factor. 0x131BB6: g = raw·(~E7F8)>>8; lead E426 = ((g·gr>>8)·(|E42E-E430|-deadband)>>8)/2·sign; E164 = E26C + E426/8 (limited to baro byte).
- Evidence: 0x131BB6: interp1d_u8_equidistant(0x16C9,0x5AC2,E26B)*(~E7F8)>>8; lib_mul_u16_q8_sat16(...); E164 = add_u16_s16_sat(E26C, E426/8).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 254 | 250 |

<a id="t16d2"></a>
### 0x16D2 · 1D 9 byte · `load_lead_gain_accel`

- File offset 0x096D2; read by function(s) 0x131BB6 at 0x131D46
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: RPM-dependent gain of the MAP lead term when the manifold model is rising (accel, positive lead).
- Values (med): raw × 0.00390625 factor. 0x131BB6: used in the branch E430 >= E42E (diff = E430-E42E, sign +1, E164 > MAP); multiplier raw/256 with curve 0x16C9. Current name 'decel' is the opposite of the code.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x131BB6: else-branch: uVar8 = E430 - E42E; cVar12 = 1; bVar5 = interp(0x16D2,E16A) (or cal 0x16AC if FD34.15).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 26 | 26 | 26 | 26 | 26 | 26 | 28 | 29 | 30 |

<a id="t16db"></a>
### 0x16DB · 1D 9 byte · `load_lead_gain_decel`

- File offset 0x096DB; read by function(s) 0x131BB6 at 0x131D16
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: RPM-dependent gain of the MAP lead term when the manifold model is falling (decel, negative lead).
- Values (med): raw × 0.00390625 factor. 0x131BB6: used in the branch E430 < E42E (diff = E42E-E430, sign -1, E164 < MAP); multiplier raw/256. Current name 'accel' is the opposite of the code.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x131BB6: if (E430 < E42E): uVar8 = E42E - E430; cVar12 = -1; bVar5 = interp(0x16DB,E16A) (or cal 0x16AD if FD34.15).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 7 | 10 | 12 | 15 | 18 | 21 | 25 | 26 |

<a id="t16e7"></a>
### 0x16E7 · 1D 9 byte · `load_pred_curve`

- File offset 0x096E7; read by function(s) 0x131E9E at 0x131F62
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Manifold-model multiplier E167 vs model vacuum; scales modeled air mass E434 into model target E430.
- Values (med): raw × 0.0078125 factor. 0x131E9E -> E167; 0x131F8A: E430 = E434·(E167<<8)/32768 = E434·raw/128 (capped by 0x16C0).
- Row input: model vacuum E2BC = (cal 0x28B4 - E42E)/cal 0x16E6 (internal manifold-model units) (0xE2BC); raw model counts
- Evidence: 0x131E9E: E2BC = (0x47B6 - E42E)/0x16E6 sat 255; E167 = interp1d_u8_equidistant(0x16E7,0x5AC2,E2BC); 0x131F8A lib_mul_u16_q15_sat(E167<<8, E434).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 78 | 128 | 167 | 195 | 217 | 236 | 243 | 249 | 255 |

<a id="t1733"></a>
### 0x1733 · 1D 9 byte · `crank_rpm_subst_clt`

- File offset 0x09733; read by function(s) 0x13220C at 0x13221C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Substitute engine speed vs coolant written into the RPM variables while the engine is not running (FD1E.12 = 0).
- Values (high): raw × 2 rpm. 0x13220C: E438 (rpm, 1 rpm/bit) and its history = 2*raw; E43E = 16*raw; E169 = (2*raw)>>5.
- Evidence: 0x13220C: lib_interp1d_u8_equidistant(0x1733, 0x5AC2, E225); sVar1 = raw<<1 -> crank_rpm E438, crank_rpm_x8 = <<3.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 50 | 60 | 88 | 100 | 120 | 123 | 128 | 128 | 128 |

<a id="t173f"></a>
### 0x173F · 1D 9 byte · `ign_crank_adv_warm`

- File offset 0x0973F; read by function(s) 0x1321A6 at 0x1321E0
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Cranking spark advance over cranking RPM when coolant E225 > cal 0x173E (64 = 0 C).
- Values (high): raw × 0.375 − 23 deg BTDC. 0x1321A6: E16B = EQ1D(0x173F, step 32)((rpm-64)/4) (cal 0x175B fixed when FD22.0); 0x12BAA0 mode 0 returns E16B as the advance. 84..90 = 8.5..10.75 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Row input: (E438 rpm - 64) >> 2, 0 below 64 rpm, clamp 255 (0x1321A6): rpm = 4*raw + 64, range 64..1084 rpm (points every 128 rpm); raw × 4 + 64 rpm
- Evidence: 0x1321A6: 'uVar4 = crank_rpm - 0x40 >> 2' clamp; if (ign_crank_ect_thr < sens_coolant) interp 0x173F else 0x1748; 0x12BAA0 mode 0 'uVar15 = ign_crank_adv'

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 84 | 84 | 84 | 85 | 86 | 87 | 88 | 89 | 90 |

<a id="t1748"></a>
### 0x1748 · 1D 9 byte · `ign_crank_adv_cold`

- File offset 0x09748; read by function(s) 0x1321A6 at 0x1321F6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Cranking spark advance over cranking RPM when coolant E225 <= cal 0x173E (64 = 0 C).
- Values (high): raw × 0.375 − 23 deg BTDC. 0x1321A6: same as 0x173F for cold coolant. 74..106 = 4.75..16.75 deg BTDC. Offset -23 is med (OEM OBD PID 0x0E declaration; ISR geometry gives -24), step 0.375 deg high (FIRMWARE 6.1).
- Row input: (E438 rpm - 64) >> 2, 0 below 64 rpm, clamp 255 (0x1321A6): rpm = 4*raw + 64, range 64..1084 rpm (points every 128 rpm); raw × 4 + 64 rpm
- Evidence: 0x1321A6 (see 0x173F)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 74 | 74 | 79 | 87 | 95 | 103 | 106 | 106 | 106 |

<a id="t1752"></a>
### 0x1752 · 1D 9 byte · `crank_map_filt_coef`

- File offset 0x09752; read by function(s) 0x131FF0, 0x13215E at 0x132038, 0x13216C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Coefficient of the first-order filter on the crank-synchronous MAP samples, vs RPM; reloaded into F76A.
- Values (high): raw × 0.00390625 factor/sample. 0x11396C: y += (x - y)*F76A/256 per crank-synchronous MAP sample (F76A*0x100*diff>>16); 255 ~ unfiltered, 99 ~ 0.39.
- Evidence: 0x131FF0/0x13215E: lib_interp1d_u8_equidistant(0x1752, 0x5AC2, E169) -> F76A; 0x11396C filter.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 251 | 220 | 186 | 160 | 139 | 122 | 109 | 99 |

<a id="t175f"></a>
### 0x175F · 1D 9 byte · `idle_decel_accel_tbl`

- File offset 0x0975F; read by function(s) 0x132414 at 0x132476
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Deceleration idle-air boost gain vs crank acceleration (base of the 3-curve product).
- Values (med): raw × 0.00292969 steps/(E44E>>8). 0x132414: E44A = (E44E>>8) x (1771·(1768·175F>>8)>>8) idle-air counts, added to the idle command E3A4 (0x12E2C0); idle counts -> steps x192/65536. Scale valid with 1768 = 1771 = 256.
- Row input: 2·crank_accel E16C + 128 (signed, saturated) (0xE16C); raw × 0.5 − 64 E16C counts
- Evidence: 0x132414: cVar4 = sat(2*E16C); interp1d_u8_equidistant(0x175F,0x5AC2,cVar4-0x80); lib_mul_s16_u16_sat(E44E>>8, ...); 0x12E2C0 E3A6 = E390 + (E44A + E394).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 90 | 60 | 30 | 20 | 40 | 70 | 100 | 125 |

<a id="t1768"></a>
### 0x1768 · 1D 9 byte · `idle_decel_coolant_tbl`

- File offset 0x09768; read by function(s) 0x132414 at 0x132488
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Coolant multiplier for the deceleration idle-air boost.
- Values (med): raw × 0.00390625 factor. 0x132414: (1768·175F)>>8.
- Evidence: 0x132414: (uVar6 & 0xff)*(uVar5 & 0xff) >> 8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 180 | 180 | 180 | 180 | 190 | 210 | 210 | 210 |

<a id="t1771"></a>
### 0x1771 · 1D 9 byte · `idle_decel_persist_tbl`

- File offset 0x09771; read by function(s) 0x132414 at 0x1324A8
- Rows: `0xe16d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Multiplier for the deceleration idle-air boost vs the decel persistence counter E16D (fades out as E16D rises).
- Values (med): raw × 0.00390625 factor. 0x132414: (1771·(...))>>8.
- Evidence: 0x132414: (uVar7 & 0xff) * (...) >> 8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 224 | 160 | 64 | 0 | 0 |

<a id="t177e"></a>
### 0x177E · 1D 9 byte · `idle_decel_persist_rpm_tbl`

- File offset 0x0977E; read by function(s) 0x1324EC at 0x132532
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Per-call change of the decel persistence counter E16D vs RPM (before subtracting |accel|·gain).
- Values (med): (raw − 128) counts/32ms. 0x1324EC (job 0, 32 ms): E16D += (raw-128) - |E16C|·cal>>8, saturated; E16D = 255 above RPM/32 110.
- Row input: clamp(4·(RPM/32 - 15)) from E169 (0xE169); raw × 8 + 480 rpm
- Evidence: 0x1324EC: cVar2 = add_u8_s8_sat(E169,-15)<<2 (0xFF if >=256); interp1d_u8_equidistant(0x177E,0x5AC2,cVar2); lib_sub_u8_to_s8_sat(.,0x80); E16D = add_u8_s8_sat(E16D, ...).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 122 | 122 | 122 | 122 | 128 | 134 | 134 | 134 | 134 |

<a id="t17f0"></a>
### 0x17F0 · 1D 17 byte · `diag_catmon_settle_delay_tbl`

- File offset 0x097F0; read by function(s) 0x1333D2 at 0x133546
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Catalyst monitor: settle delay before each measurement cycle vs modeled air flow.
- Values (med): raw × 0.008 s. 0x1333D2: E183 = curve -> E067; the cycle waits while E067 != 0. E067 is in byte-timer block E064..E069 decremented every 8 ms by 0x138ED4 (prog 0x112252/0x112278). 62..12 = 0.50..0.10 s. Not a lambda setpoint.
- Row input: catmon level E184 = (E484>>8)·cal 0x17E9/64 + cal 0x17E8 (= modeled air-flow byte here: 64/0) (0xE184); raw air-flow counts
- Evidence: 0x1333D2: E184 = limit_u8((E484>>8)*0x17E9>>6 + 0x17E8); E183 = interp1d_u8_equidistant(0x17F0,0x5AC3,E184); E067 = E183; tests 'diag_catmon_inhibit == 0'; 0x138ED4 lib_dec_byte_timers(0xE064, 6).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 62 | 60 | 54 | 45 | 41 | 40 | 39 | 38 | 38 | 36 | 35 | 34 | 32 | 30 | 28 | 26 | 24 |

<a id="t1801"></a>
### 0x1801 · 1D 17 byte · `diag_catmon_threshold_tbl`

- File offset 0x09801; read by function(s) 0x1333D2 at 0x13399C
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Catalyst monitor pass/fail limit for the downstream-O2 activity integrator vs modeled air flow (P0420).
- Values (med): raw × 2.50112 V·samples. 0x1333D2: fault when E478>>8 > E17F; E478 = saturating sum every 8 ms of |E15D - filtered E15D| in O2 counts (0.00977 V). One table count = 256 O2 counts summed = 2.5 V·sample.
- Row input: catmon level E184 (modeled air-flow byte, see 0x17F0) (0xE184); raw air-flow counts
- Evidence: 0x1333D2: E478 = add_u16_sat(E478, absdiff_u8(E15D, E486>>8)); E17F = interp1d_u8_equidistant(0x1801,0x5AC3,E184); if E17F < E478>>8 dtc_report_fault(1,0x20).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 23 | 23 | 22 | 20 | 19 | 18 | 17 | 17 | 16 | 15 | 15 | 14 | 12 | 12 | 12 | 12 | 12 |

<a id="t1815"></a>
### 0x1815 · 2D 20x9 byte · `diag_cat_temp_ss_map`

- File offset 0x09815; read by function(s) 0x133FB0 at 0x134006
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- What it is: Steady-state modeled exhaust/catalyst temperature vs RPM and MAP, the target of the catalyst-temperature model E490 used to enable catalyst monitoring.
- Values (med): raw × 4 − 40 °C. 0x133FB0: byte minus vss cooling curve 0x18C9 -> E190, low-pass target of E490 (high byte in the same 4 °C/count, -40 scale as derived from the IAT initialisation). Calibrated 101..219 = 364..836 °C.
- Evidence: 0x133FB0 (1 s job): not running: E190 = IAT*5/32, E490 = IAT*40, so E490>>8 = IAT raw*5/32 -> model °C = 4*byte - 40 (same scale as IAT 0.625*raw-40). Running: E18E = curve 0x18C9(vss_speed); E190 = floor0(map 0x1815(rpm row, MAP col) - E18E); E18F = curve 0x18D2(E18D) if E190 > E490>>8 (heating) else curve 0x18E3(E18D) (cal 0x18F4 when FD1E.15 overrun armed); E490 = lerp(E490, E190<<8, E18F<<5 /65536). FD3C.7 set when cal 0x18F5 (0x6E = 400 °C) < E490>>8 < cal 0x18F6 (0xDF = 852 °C); FD3C is read by diag_catmon_task 0x1333D2.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 101 | 101 | 101 | 101 | 103 | 107 | 118 | 123 | 123 |
| **750** | 101 | 101 | 101 | 101 | 103 | 107 | 118 | 123 | 123 |
| **848** | 101 | 101 | 101 | 102 | 103 | 107 | 118 | 123 | 123 |
| **1000** | 100 | 100 | 107 | 143 | 134 | 124 | 134 | 144 | 144 |
| **1200** | 105 | 105 | 110 | 141 | 133 | 132 | 148 | 155 | 155 |
| **1400** | 107 | 107 | 111 | 137 | 139 | 143 | 156 | 164 | 164 |
| **1600** | 106 | 106 | 110 | 131 | 142 | 152 | 161 | 170 | 170 |
| **1900** | 108 | 108 | 111 | 143 | 156 | 164 | 171 | 176 | 176 |
| **2100** | 111 | 111 | 116 | 140 | 152 | 163 | 174 | 182 | 182 |
| **2250** | 115 | 115 | 128 | 148 | 162 | 171 | 182 | 190 | 190 |
| **2450** | 118 | 118 | 134 | 153 | 168 | 176 | 186 | 194 | 194 |
| **2900** | 119 | 119 | 141 | 160 | 176 | 183 | 191 | 199 | 199 |
| **3200** | 120 | 121 | 141 | 161 | 173 | 182 | 191 | 198 | 198 |
| **3500** | 133 | 134 | 154 | 178 | 189 | 198 | 201 | 205 | 205 |
| **3900** | 147 | 152 | 174 | 191 | 205 | 210 | 211 | 211 | 211 |
| **4200** | 157 | 161 | 187 | 208 | 213 | 215 | 217 | 219 | 219 |
| **4450** | 152 | 155 | 193 | 209 | 211 | 209 | 210 | 210 | 210 |
| **4900** | 150 | 152 | 204 | 213 | 204 | 203 | 203 | 203 | 203 |
| **5301** | 150 | 152 | 206 | 214 | 203 | 202 | 202 | 202 | 202 |
| **6001** | 149 | 151 | 207 | 215 | 202 | 201 | 201 | 201 | 201 |

<a id="t18c9"></a>
### 0x18C9 · 1D 9 byte · `diag_cat_temp_vss_cool`

- File offset 0x098C9; read by function(s) 0x133FB0 at 0x133FEA
- Rows: `0xe281` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Vehicle-speed (airflow) cooling subtracted from the steady-state catalyst temperature; all zero here.
- Values (med): raw × 4 °C. 0x133FB0: E18E = curve(vss_speed), E190 = floor0(map 0x1815 - E18E), temperature difference at 4 °C/count.
- Evidence: 0x133FB0 (1 s job): not running: E190 = IAT*5/32, E490 = IAT*40, so E490>>8 = IAT raw*5/32 -> model °C = 4*byte - 40 (same scale as IAT 0.625*raw-40). Running: E18E = curve 0x18C9(vss_speed); E190 = floor0(map 0x1815(rpm row, MAP col) - E18E); E18F = curve 0x18D2(E18D) if E190 > E490>>8 (heating) else curve 0x18E3(E18D) (cal 0x18F4 when FD1E.15 overrun armed); E490 = lerp(E490, E190<<8, E18F<<5 /65536). FD3C.7 set when cal 0x18F5 (0x6E = 400 °C) < E490>>8 < cal 0x18F6 (0xDF = 852 °C); FD3C is read by diag_catmon_task 0x1333D2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t18d2"></a>
### 0x18D2 · 1D 17 byte · `diag_cat_temp_heat_coef`

- File offset 0x098D2; read by function(s) 0x133FB0 at 0x134032
- Rows: `0xe18d` (unidentified); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Heating time constant of the catalyst-temperature model (filter coefficient when the target exceeds the model) vs modeled load E18D.
- Values (med): raw × 0.00048828 1/s. 0x133FB0: E490 = lib_lerp_u16(E490, E190<<8, raw<<5) once per second: fraction raw*32/65536 = raw/2048 of the gap per second.
- Evidence: 0x133FB0 (1 s job): not running: E190 = IAT*5/32, E490 = IAT*40, so E490>>8 = IAT raw*5/32 -> model °C = 4*byte - 40 (same scale as IAT 0.625*raw-40). Running: E18E = curve 0x18C9(vss_speed); E190 = floor0(map 0x1815(rpm row, MAP col) - E18E); E18F = curve 0x18D2(E18D) if E190 > E490>>8 (heating) else curve 0x18E3(E18D) (cal 0x18F4 when FD1E.15 overrun armed); E490 = lerp(E490, E190<<8, E18F<<5 /65536). FD3C.7 set when cal 0x18F5 (0x6E = 400 °C) < E490>>8 < cal 0x18F6 (0xDF = 852 °C); FD3C is read by diag_catmon_task 0x1333D2.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 5 | 9 | 17 | 17 | 25 | 40 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t18e3"></a>
### 0x18E3 · 1D 17 byte · `diag_cat_temp_cool_coef`

- File offset 0x098E3; read by function(s) 0x133FB0 at 0x134056
- Rows: `0xe18d` (unidentified); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Cooling time constant of the catalyst-temperature model (target below the model, not in overrun arming FD1E.15) vs modeled load E18D.
- Values (med): raw × 0.00048828 1/s. 0x133FB0: same lerp as 0x18D2, fraction raw/2048 per second (cal 0x18F4 replaces it while FD1E.15).
- Evidence: 0x133FB0 (1 s job): not running: E190 = IAT*5/32, E490 = IAT*40, so E490>>8 = IAT raw*5/32 -> model °C = 4*byte - 40 (same scale as IAT 0.625*raw-40). Running: E18E = curve 0x18C9(vss_speed); E190 = floor0(map 0x1815(rpm row, MAP col) - E18E); E18F = curve 0x18D2(E18D) if E190 > E490>>8 (heating) else curve 0x18E3(E18D) (cal 0x18F4 when FD1E.15 overrun armed); E490 = lerp(E490, E190<<8, E18F<<5 /65536). FD3C.7 set when cal 0x18F5 (0x6E = 400 °C) < E490>>8 < cal 0x18F6 (0xDF = 852 °C); FD3C is read by diag_catmon_task 0x1333D2.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t1999"></a>
### 0x1999 · 1D 9 byte · `diag_mon_c_rear_trim_max`

- File offset 0x09999; read by function(s) 0x13573A at 0x1358B4
- Rows: `0xe1c5` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Mode 06 TID 0x01 upper limit (CID 0x01) for the rear-O2 trim offset byte E1C2 versus the upstream-O2 switch-interval result E1C5; monitor C passes only if E1C2 <= this.
- Values (med): (raw − 128) E3F6 high byte (rear-O2 learned trim, signed; scaling open). 0x13573A state 0x40: E1C3 = curve(0x1999, step 0x5AC2=32, E1C5) - 0x80; pass needs E1C4 <= E1C2 <= E1C3 and E1C5 <= E1C6, else DTC report id 0x1E (FD78.15). E1C2 = high byte of lam_rear_offset E3F6 (0x135AF0). Served in Mode 06 TID 1 as CID 0x01 (0x124972). Constant 255 -> +127 = check open (NAMES calls E1C3 'min' but it is the upper limit).
- Row input: diag_mon_c_ratio = mean interval between upstream-O2 switch events FD32.1 (8 ms ticks E4B0 summed in E4AC / count E4AE) >> 1 (0xE1C5); raw × 16 ms
- Evidence: 0x13573A: lib_interp1d_u8_equidistant(0x1999,0x5ac2,E1C5); cVar10+-0x80 -> E1C3; compare E1C2 <= E1C3; 0x124972 resp byte0=0x01 with E1C3

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t19a2"></a>
### 0x19A2 · 1D 9 byte · `diag_mon_c_rear_trim_min`

- File offset 0x099A2; read by function(s) 0x13573A at 0x1358CC
- Rows: `0xe1c5` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Mode 06 TID 0x01 lower limit (CID 0x81) for the rear-O2 trim offset byte E1C2 versus the switch-interval result E1C5; monitor C passes only if E1C2 >= this.
- Values (med): (raw − 128) E3F6 high byte (rear-O2 learned trim, signed; scaling open). 0x13573A state 0x40: E1C4 = curve(0x19A2, step 32, E1C5) - 0x80; pass needs E1C2 >= E1C4. Served as CID 0x81 (min limit) in 0x124972. Constant 0 -> -128 = check open.
- Row input: diag_mon_c_ratio = mean interval between upstream-O2 switch events FD32.1 (8 ms ticks E4B0 summed in E4AC / count E4AE) >> 1 (0xE1C5); raw × 16 ms
- Evidence: 0x13573A: lib_interp1d_u8_equidistant(0x19a2,0x5ac2,E1C5) -0x80 -> E1C4; 0x124972 resp byte0=0x81 with E1C4

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t19ab"></a>
### 0x19AB · 1D 17 byte · `diag_mon_c_switch_interval_max`

- File offset 0x099AB; read by function(s) 0x13573A at 0x1358F8
- Rows: computed in function (`RL7`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Monitor C (upstream O2 response / switching-interval monitor, report id 0x1E) fault limit: maximum mean interval between upstream-O2 switch events versus modeled air flow.
- Values (med): raw × 16 ms (mean O2 switch interval, E1C5 units). 0x13573A: E1C6 = curve(0x19AB, step 0x5AC3=16, E2BE); fault 0x1E when E1C5 > E1C6 (or rear-trim outside 0x1999/0x19A2). E1C6 stored to Mode 06 result_hi (TID 1 limit), E1C5 = result_lo. 131 -> ~2.1 s. Time base assumes FD32.1 pulses once per switch event and the 8 ms task (0x138802 runs all phases each activation).
- Row input: E2BE = sat(E484 high byte + E484 high byte) = 2 x filtered modeled air flow (diag_model_load_filt, E18D = load x rpm/32 x gain; unit open) (0xE2BE); raw 2 x E484 high byte
- Evidence: 0x13573A: E2BE = lib_add_u8_sat(E484>>8,E484>>8); E1C6 = lib_interp1d_u8_equidistant(0x19ab,0x5ac3,E2BE); bVar12=E1C5 <= E1C6 -> pass; 0x135AF0 E1C5=(E4AC/E4AE)>>1, E4B0 +1 per call, reset on FD32.1 (set in 0x13105C)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 |

<a id="t19d0"></a>
### 0x19D0 · 1D 10 byte · `diag_mon_c_map_min_rpm`

- File offset 0x099D0; read by function(s) 0x13597C at 0x1359D4
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x29C0 (w, 10 pts)
- What it is: Monitor C enable window: minimum MAP versus engine speed (normal mode; test mode FD74.3 uses scalar cal 0x19C5).
- Values (high): raw × 0.359375 + 10 kPa. 0x13597C: bVar5 = curve(0x19D0) over word axis 0x29C0 (E43E rpm x8); enable FD76.7 needs sens_map E26C > bVar5 and <= cal 0x19C2; hysteresis widens by cal 0x19CD once enabled. Constant 59 -> 31.2 kPa.
- Evidence: 0x13597C: lib_axis_search_u16_x(0x29c0,E43E); lib_interp1d_u8(0x19d0); (bVar5 < sens_map)

| 1400 | 1800 | 2000 | 2200 | 2500 | 2800 | 3000 | 3300 | 3800 | 4000 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 |

<a id="t19dd"></a>
### 0x19DD · 1D 9 byte · `diag_misfire_map_min_clt_add`

- File offset 0x099DD; read by function(s) 0x1363D6 at 0x1363E4
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Misfire monitor enable: coolant-dependent addition to the minimum-MAP threshold (summed with curve 0x19E6).
- Values (high): raw × 0.359375 kPa (increment; summed threshold = sum x 0.359 + 10 kPa). 0x1363D6: thr = sat(curve0x19E6(E1CE) + curve0x19DD(E225)) [+ cal 0x19DA if FD24.2 auto-gearbox in gear]; FD76.1 (misfire monitor enabled) needs map_div4_2 F76D > thr. Values 39..0 (cold adds ~14 kPa).
- Evidence: 0x1363D6: lib_interp1d_u8_equidistant(0x19dd,0x5ac2,sens_coolant); lib_add_u8_sat(...); (bVar7 < map_div4_2)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 32 | 24 | 17 | 11 | 5 | 0 | 0 | 0 |

<a id="t19e6"></a>
### 0x19E6 · 1D 17 byte · `diag_misfire_map_min_rpm`

- File offset 0x099E6; read by function(s) 0x1363D6 at 0x1363F8
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Misfire monitor enable: minimum MAP versus engine speed (base part; coolant term 0x19DD added).
- Values (high): raw × 0.359375 + 10 kPa. 0x1363D6: summed with curve 0x19DD(coolant) and compared against F76D (MAP > threshold required for FD76.1). 48..88 -> 27..41.6 kPa from 600 to 4680 rpm.
- Row input: diag_mon_d_idx_hi = sat((E43A rpm - 600) * 16) >> 8 (0xE1CE); raw × 16 + 600 rpm
- Evidence: 0x1363D6: lib_interp1d_u8_equidistant(0x19e6,0x5ac3,E1CE); 0x135C52: E1CE=((E43A-600)*16)>>8

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 48 | 51 | 51 | 51 | 53 | 53 | 53 | 53 | 56 | 58 | 59 | 64 | 70 | 76 | 83 | 88 |

<a id="t19f7"></a>
### 0x19F7 · 1D 11 byte · `diag_misfire_idle_spark_dev_max`

- File offset 0x099F7; read by function(s) 0x135C52 at 0x135E8A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Misfire evaluation gate: maximum |idle-spark deviation| (idle advance target minus applied, delayed 2 TDC) versus coolant; above it the TDC sample is not evaluated.
- Values (med): raw × 0.375 deg crank (spark delta). 0x135C52 state 0x40: limit = curve 0x19F7 over coolant axis 0x5ACF; evaluate only if |E101| <= limit, E101 = E105 two TDCs later, E105 = ign_idle_adv E127 - ign_adv_next (0x12B8B4, FD28.7). Constant 40 = 15 deg.
- Evidence: 0x135C52: lib_axis_search_u8_x(0x5acf,E225); lib_interp1d_u8(0x19f7); |ign_adv_delta_hist| <= uVar12; 0x12B8B4: E101<-E103<-E105

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t1a02"></a>
### 0x1A02 · 2D 20x9 byte · `diag_misfire_torque_spark_dev_max`

- File offset 0x09A02; read by function(s) 0x135C52 at 0x135EA4
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis prog 0x5ADB (b, 9 pts)
- What it is: Misfire evaluation gate: maximum |spark reduction from base advance| (base+offset minus applied, delayed 2 TDC) versus rpm and MAP.
- Values (med): raw × 0.375 deg crank (spark delta). 0x135C52 state 0x40: limit = map 0x1A02 (shared RPM row axis 0x2550 restored by 0x13DB24, MAP columns axis 0x5ADB over F76D); evaluate only if |E102| <= limit, E102 = E106 two TDCs later, E106 = (ign_base_adv + E10A>>8) - ign_adv_next (0x12B8B4, FD28.6). 40/48/53 -> 15/18/19.9 deg.
- Column input: MAP raw/4 snapshot map_div4_2 (10-bit ADC >> 2), same transfer as E26C (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x135C52: calls 0x13db24; lib_axis_search_u8_y(0x5adb,F76D); lib_interp2d_u8(0x1a02); |E102| <= bVar8

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |
| **750** | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |
| **848** | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |
| **1000** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **1200** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **1400** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **1600** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **1900** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **2100** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **2250** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **2450** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **2900** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **3200** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **3500** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **3900** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **4200** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **4450** | 53 | 53 | 53 | 53 | 53 | 53 | 53 | 48 | 40 |
| **4900** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **5301** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **6001** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1ab6"></a>
### 0x1AB6 · 2D 9x5 byte · `diag_misfire_weight`

- File offset 0x09AB6; read by function(s) 0x135C52 at 0x135EBC
- Rows: 0xE43A scaled (byte) `0xe1cf`; axis prog 0x5ACD (equidistant step 32, 9 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis prog 0x5ACE (equidistant step 64, 5 pts)
- What it is: Misfire monitor: weight added to the emissions-window misfire sum E4B6 for each detected misfire, by rpm and MAP.
- Values (med): raw weighted misfire count per event. 0x135C52: on a detected misfire (FD42.7/.8) E4B6 = sat(E4B6 + map 0x1AB6); when the window counter E4B2 reaches cal 0x29DC, E4B6 >= cal 0x29DE reports fault id 0x23 (FD78.9). Constant 255 = every misfire counts fully.
- Row input: diag_mon_d_idx_q8 = E43A rpm / 32 (lib_div_u16_q8(E43A,0x2000)); equidistant step 32 (prog 0x5ACD), 9 points (0xE1CF); raw × 32 rpm
- Column input: MAP raw/4 F76D, equidistant step 64 (prog 0x5ACE), 5 points (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x135C52: lib_interp2d_u8_equidistant(0x1ab6,0x5acd,E1CF,F76D); E4B6=lib_add_u16_sat(E4B6,uVar7); E4B6 < cal 0x29DE else dtc_report_fault(1,0x23)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **0** | 255 | 255 | 255 | 255 | 255 |
| **32** | 255 | 255 | 255 | 255 | 255 |
| **64** | 255 | 255 | 255 | 255 | 255 |
| **96** | 255 | 255 | 255 | 255 | 255 |
| **128** | 255 | 255 | 255 | 255 | 255 |
| **160** | 255 | 255 | 255 | 255 | 255 |
| **192** | 255 | 255 | 255 | 255 | 255 |
| **224** | 255 | 255 | 255 | 255 | 255 |
| **255** | 255 | 255 | 255 | 255 | 255 |

<a id="t1b07"></a>
### 0x1B07 · 1D 13 byte · `diag_misfire_map_transient_max`

- File offset 0x09B07; read by function(s) 0x1365E6 at 0x136604
- Rows: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)
- What it is: Misfire monitor: maximum MAP change across the TDC MAP history (F76B vs F76F) versus MAP; above it FD44.2 marks a load transient and the samples are not evaluated.
- Values (high): raw × 0.359375 kPa (MAP change). 0x1365E6: FD44.2 = |F76B - F76F| > curve 0x1B07(F76D, axis 0x1AEB); FD44.2 delayed into FD44.3/FD44.4 blocks the reference update and detection. 4..55 -> 1.4..19.8 kPa.
- Row input: MAP raw/4 snapshot map_div4_2 (10-bit ADC >> 2), same transfer as E26C (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x1365E6: lib_axis_search_u8_x(0x1aeb,F76D); lib_interp1d_u8(0x1b07); lib_absdiff_u8(F76B,F76F) > bVar7 -> inj_seq_flags|4

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 4 | 4 | 5 | 6 | 8 | 11 | 13 | 17 | 19 | 22 | 26 | 41 | 55 |

<a id="t1b15"></a>
### 0x1B15 · 1D 13 byte · `diag_misfire_accel_ref_filter_k`

- File offset 0x09B15; read by function(s) 0x1365E6 at 0x136756
- Rows: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)
- What it is: Misfire monitor: low-pass gain of the crank-acceleration reference E4C0 versus MAP.
- Values (high): raw × 0.00390625 factor (raw/256). 0x1365E6: E4C0 = E4C8 + (E32A crank_accel_a - E4C8) x curve/256 when no transient and the sample is below the threshold. 60..210 -> 0.23..0.82.
- Row input: MAP raw/4 snapshot map_div4_2 (10-bit ADC >> 2), same transfer as E26C (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x1365E6: lib_interp1d_u8(0x1b15); lib_mul_s16_u16_hi(accel-hist4, k<<8); lib_add_s16_sat(hist4, ..) -> E4C0

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 60 | 60 | 60 | 70 | 100 | 140 | 160 | 170 | 190 | 200 | 210 | 210 |

<a id="t1b2d"></a>
### 0x1B2D · 1D 17 byte · `diag_mon_e_fuel_target_curve`

- File offset 0x09B2D; read by function(s) 0x136A60 at 0x136A90
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Monitor E (report id 0x1F): base-fuel correction byte substituted into E0CB/E352 during the intrusive test, versus scaled filtered air flow.
- Values (med): raw × 0.0078125 + 1 fuel factor (1 + raw/128, as E352 byte). 0x136A60: E1DC = curve(0x1B2D, step 16, E1DD); 0x129418 puts E1DC into E0CB -> E352 = E1DC<<8 while inj_seq_flags.7 (monitor E); 0x13A586 multiplies base fuel by (256 + E352>>7)/256. Also FD44.9 = enrichment term (E352def+128)(E262+32) < 64(E1DC+128). Constant 0 -> 1.0 (normal default cal 0x0348 = 30 -> 1.23).
- Row input: diag_mon_e_index = clamp(((E484>>8) x cal 0x1B25 >> 7) + cal 0x1B2C) (filtered modeled air flow; unit open) (0xE1DD); raw index
- Evidence: 0x136A60: lib_interp1d_u8_equidistant(0x1b2d,0x5ac3,E1DD) -> E1DC; 0x129418 fuel_corr_e352_byte = diag_mon_e_fuel_target; 0x13A586 lib_mul_u16_q8_sat16(x,(E352>>7)+0x100)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b48"></a>
### 0x1B48 · 1D 17 byte · `fuel_afterstart_idle_air_clt`

- File offset 0x09B48; read by function(s) 0x137110 at 0x137288
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over coolant E225, variant FD24.2 clear, not (start phase 0x30 FD46.4 with lambda loop FD6E.7 clear), fuel_options.7 = 0.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, not (start phase 0x30 FD46.4 with lambda loop FD6E.7 clear), fuel_options.7 = 0. Coolant-axis curves are used only when fuel_options cal 0x0335 bit 7 = 0 (E2 0x80, car 0x88: not used).
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b48,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b59"></a>
### 0x1B59 · 1D 17 byte · `fuel_afterstart_idle_air_t16`

- File offset 0x09B59; read by function(s) 0x137110 at 0x1372B0
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EA (time since start /16), variant FD24.2 clear, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 > cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 > cal 0x0345. Used on the car (cal 0x0335.7 = 1) when coolant-at-start E1E3 > cal 0x0345 (= 0, so practically always).
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b59,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 12 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 | 0 | 0 |

<a id="t1b6a"></a>
### 0x1B6A · 1D 17 byte · `fuel_afterstart_idle_air_t32`

- File offset 0x09B6A; read by function(s) 0x137110 at 0x1372CE
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EB (time since start /32), variant FD24.2 clear, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 <= cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 <= cal 0x0345. Used only when E1E3 <= cal 0x0345 (= 0: coolant raw 0 = -40 degC), so practically never.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b6a,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b7b"></a>
### 0x1B7B · 1D 17 byte · `fuel_afterstart_idle_air_clt_atg`

- File offset 0x09B7B; read by function(s) 0x137110 at 0x1371A4
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over coolant E225, variant FD24.2 set (auto gearbox in gear), not (FD46.4 and FD6E.7 clear), fuel_options.7 = 0.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set (auto gearbox in gear), not (FD46.4 and FD6E.7 clear), fuel_options.7 = 0. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b7b,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b8c"></a>
### 0x1B8C · 1D 17 byte · `fuel_afterstart_idle_air_t16_atg`

- File offset 0x09B8C; read by function(s) 0x137110 at 0x1371CC
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EA (time since start /16), variant FD24.2 set, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 > cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 > cal 0x0345. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b8c,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 56 | 5 | 10 | 10 | 10 | 10 | 10 | 9 | 9 | 9 | 5 | 5 | 5 | 5 | 5 | 4 | 0 |

<a id="t1b9d"></a>
### 0x1B9D · 1D 17 byte · `fuel_afterstart_idle_air_t32_atg`

- File offset 0x09B9D; read by function(s) 0x137110 at 0x1371EA
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EB (time since start /32), variant FD24.2 set, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 <= cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set, not (FD46.4 and FD6E.7 clear), fuel_options.7 = 1, E1E3 <= cal 0x0345. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1b9d,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bae"></a>
### 0x1BAE · 1D 17 byte · `fuel_afterstart_idle_air_clt_ph3`

- File offset 0x09BAE; read by function(s) 0x137110 at 0x13721A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over coolant E225, variant FD24.2 clear, start phase 0x30 (FD46.4) and lambda loop not active (FD6E.7 clear), fuel_options.7 = 0.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, start phase 0x30 (FD46.4) and lambda loop not active (FD6E.7 clear), fuel_options.7 = 0. Coolant-axis curves are used only when fuel_options cal 0x0335 bit 7 = 0 (E2 0x80, car 0x88: not used).
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1bae,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bbf"></a>
### 0x1BBF · 1D 17 byte · `fuel_afterstart_idle_air_t16_ph3`

- File offset 0x09BBF; read by function(s) 0x137110 at 0x137242
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EA (time since start /16), variant FD24.2 clear, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 > cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 > cal 0x0345. Phase 0x30 needs curve 0x2D8A > elapsed count, all 0 in E2, so not reached with this cal.
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1bbf,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 15 | 12 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t1bd0"></a>
### 0x1BD0 · 1D 17 byte · `fuel_afterstart_idle_air_t32_ph3`

- File offset 0x09BD0; read by function(s) 0x137110 at 0x137260
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EB (time since start /32), variant FD24.2 clear, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 <= cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 clear, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 <= cal 0x0345. Used only when E1E3 <= cal 0x0345 (= 0: coolant raw 0 = -40 degC), so practically never.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1bd0,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1be1"></a>
### 0x1BE1 · 1D 17 byte · `fuel_afterstart_idle_air_clt_ph3_atg`

- File offset 0x09BE1; read by function(s) 0x137110 at 0x137136
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over coolant E225, variant FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 0.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 0. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1be1,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bf2"></a>
### 0x1BF2 · 1D 17 byte · `fuel_afterstart_idle_air_t16_ph3_atg`

- File offset 0x09BF2; read by function(s) 0x137110 at 0x13715E
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EA (time since start /16), variant FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 > cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 > cal 0x0345. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1bf2,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |

<a id="t1c03"></a>
### 0x1C03 · 1D 17 byte · `fuel_afterstart_idle_air_t32_ph3_atg`

- File offset 0x09C03; read by function(s) 0x137110 at 0x13717C
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-air addition over E1EB (time since start /32), variant FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 <= cal 0x0345.
- Values (med): raw idle-air units (E392 high byte at full weight). 0x137110 returns curve x E1F0 (decaying after-start idle-air weight, 255 at start), added to the idle-air feed-forward word E392 in 0x12D574 where the coolant curve 0x1145 enters as value<<8, so raw = E392 high-byte units at full weight (idle stepper command; step scaling not proven). Selection: FD24.2 set, FD46.4 set and FD6E.7 clear, fuel_options.7 = 1, E1E3 <= cal 0x0345. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x137110: lib_interp1d_u8_equidistant(0x1c03,0x5ac3,...) * E1F0 (mulu, MDL); jb 0xfd24.2 / jnb 0xfd46.4 / jb 0xfd6e.7 / cal 0x335.7 / E1E3 vs cal 0x345

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c18"></a>
### 0x1C18 · 1D 17 byte · `idle_afterstart_target_t16`

- File offset 0x09C18; read by function(s) 0x13738A at 0x1373CA
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-target raise over time since start, variant FD24.2 clear, E1E3 > cal 0x0345.
- Values (med): raw × 16 rpm (idle-target increment, E124 units). 0x13738A result -> E129, added (lib_add_u8_sat) to idle_target_base E126 in idle_target_rpm 0x12E35A, so raw = rpm/16 increment of the idle target. Curves apply in start phases 0x20/0x30/0x40 (FD46.3/.4/.1) when fuel_options cal 0x0335.7 = 1 (car); otherwise scalars 0x1C14/0x1C15. Used on the car (cal 0x0335.7 = 1) when coolant-at-start E1E3 > cal 0x0345 (= 0, so practically always).
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x13738A: lib_interp1d_u8_equidistant(0x1c18,0x5ac3,E1EA/E1EB) returned; 0x12E35A: idle_target_decay = fuel_afterstart_idle_term(); lib_add_u8_sat(idle_target_base, ..)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 6 | 6 | 6 | 6 | 6 | 5 | 5 | 5 | 5 | 5 | 4 | 3 | 2 | 1 | 0 |

<a id="t1c29"></a>
### 0x1C29 · 1D 17 byte · `idle_afterstart_target_t16_atg`

- File offset 0x09C29; read by function(s) 0x13738A at 0x13743C
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-target raise over time since start, variant FD24.2 set (auto gearbox in gear), E1E3 > cal 0x0345.
- Values (med): raw × 16 rpm (idle-target increment, E124 units). 0x13738A result -> E129, added (lib_add_u8_sat) to idle_target_base E126 in idle_target_rpm 0x12E35A, so raw = rpm/16 increment of the idle target. Curves apply in start phases 0x20/0x30/0x40 (FD46.3/.4/.1) when fuel_options cal 0x0335.7 = 1 (car); otherwise scalars 0x1C14/0x1C15. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x13738A: lib_interp1d_u8_equidistant(0x1c29,0x5ac3,E1EA/E1EB) returned; 0x12E35A: idle_target_decay = fuel_afterstart_idle_term(); lib_add_u8_sat(idle_target_base, ..)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c3c"></a>
### 0x1C3C · 1D 17 byte · `idle_afterstart_target_t32`

- File offset 0x09C3C; read by function(s) 0x13738A at 0x1373DC
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-target raise over time since start, variant FD24.2 clear, E1E3 <= cal 0x0345.
- Values (med): raw × 16 rpm (idle-target increment, E124 units). 0x13738A result -> E129, added (lib_add_u8_sat) to idle_target_base E126 in idle_target_rpm 0x12E35A, so raw = rpm/16 increment of the idle target. Curves apply in start phases 0x20/0x30/0x40 (FD46.3/.4/.1) when fuel_options cal 0x0335.7 = 1 (car); otherwise scalars 0x1C14/0x1C15. Used only when E1E3 <= cal 0x0345 (= 0: coolant raw 0 = -40 degC), so practically never.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x13738A: lib_interp1d_u8_equidistant(0x1c3c,0x5ac3,E1EA/E1EB) returned; 0x12E35A: idle_target_decay = fuel_afterstart_idle_term(); lib_add_u8_sat(idle_target_base, ..)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c4d"></a>
### 0x1C4D · 1D 17 byte · `idle_afterstart_target_t32_atg`

- File offset 0x09C4D; read by function(s) 0x13738A at 0x13744E
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle-target raise over time since start, variant FD24.2 set, E1E3 <= cal 0x0345.
- Values (med): raw × 16 rpm (idle-target increment, E124 units). 0x13738A result -> E129, added (lib_add_u8_sat) to idle_target_base E126 in idle_target_rpm 0x12E35A, so raw = rpm/16 increment of the idle target. Curves apply in start phases 0x20/0x30/0x40 (FD46.3/.4/.1) when fuel_options cal 0x0335.7 = 1 (car); otherwise scalars 0x1C14/0x1C15. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x13738A: lib_interp1d_u8_equidistant(0x1c4d,0x5ac3,E1EA/E1EB) returned; 0x12E35A: idle_target_decay = fuel_afterstart_idle_term(); lib_add_u8_sat(idle_target_base, ..)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c64"></a>
### 0x1C64 · 1D 17 byte · `ign_afterstart_idle_retard_t16`

- File offset 0x09C64; read by function(s) 0x1372E0 at 0x13734E
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle spark retard over time since start, variant FD24.2 clear, E1E3 > cal 0x0345.
- Values (med): raw × 0.375 deg crank (retard). 0x1372E0 returns curve x (E1EC+1) >> 8 (E1EC = decaying after-start idle-spark weight), subtracted from the closed-throttle advance E127 in ign_idle_advance_calc 0x12E5DC, so raw = 0.375 deg retard at full weight. Used on the car (cal 0x0335.7 = 1) when coolant-at-start E1E3 > cal 0x0345 (= 0, so practically always).
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x1372E0: lib_interp1d_u8_equidistant(0x1c64,0x5ac3,..)*(E1EC+1)>>8; 0x12E5DC: sVar6 - idle_p28_load_comp - fuel_afterstart_idle_spark() -> E127

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c75"></a>
### 0x1C75 · 1D 17 byte · `ign_afterstart_idle_retard_t16_atg`

- File offset 0x09C75; read by function(s) 0x1372E0 at 0x137300
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle spark retard over time since start, variant FD24.2 set, E1E3 > cal 0x0345.
- Values (med): raw × 0.375 deg crank (retard). 0x1372E0 returns curve x (E1EC+1) >> 8 (E1EC = decaying after-start idle-spark weight), subtracted from the closed-throttle advance E127 in ign_idle_advance_calc 0x12E5DC, so raw = 0.375 deg retard at full weight. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 4 (E4E2 = +1 per TDC task 0x13866A) (0xE1EA); raw × 16 TDC events since start
- Evidence: 0x1372E0: lib_interp1d_u8_equidistant(0x1c75,0x5ac3,..)*(E1EC+1)>>8; 0x12E5DC: sVar6 - idle_p28_load_comp - fuel_afterstart_idle_spark() -> E127

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c86"></a>
### 0x1C86 · 1D 17 byte · `ign_afterstart_idle_retard_t32`

- File offset 0x09C86; read by function(s) 0x1372E0 at 0x137370
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle spark retard over time since start, variant FD24.2 clear, E1E3 <= cal 0x0345.
- Values (med): raw × 0.375 deg crank (retard). 0x1372E0 returns curve x (E1EC+1) >> 8 (E1EC = decaying after-start idle-spark weight), subtracted from the closed-throttle advance E127 in ign_idle_advance_calc 0x12E5DC, so raw = 0.375 deg retard at full weight. Used only when E1E3 <= cal 0x0345 (= 0: coolant raw 0 = -40 degC), so practically never.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x1372E0: lib_interp1d_u8_equidistant(0x1c86,0x5ac3,..)*(E1EC+1)>>8; 0x12E5DC: sVar6 - idle_p28_load_comp - fuel_afterstart_idle_spark() -> E127

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c97"></a>
### 0x1C97 · 1D 17 byte · `ign_afterstart_idle_retard_t32_atg`

- File offset 0x09C97; read by function(s) 0x1372E0 at 0x137322
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: After-start idle spark retard over time since start, variant FD24.2 set, E1E3 <= cal 0x0345.
- Values (med): raw × 0.375 deg crank (retard). 0x1372E0 returns curve x (E1EC+1) >> 8 (E1EC = decaying after-start idle-spark weight), subtracted from the closed-throttle advance E127 in ign_idle_advance_calc 0x12E5DC, so raw = 0.375 deg retard at full weight. FD24.2 = automatic gearbox in gear (CAN gearbox; cal 0x033E.3 = 0 on the car), so not used on the car.
- Row input: time since start E4E2 >> 5 (E4E2 = +1 per TDC task 0x13866A) (0xE1EB); raw × 32 TDC events since start
- Evidence: 0x1372E0: lib_interp1d_u8_equidistant(0x1c97,0x5ac3,..)*(E1EC+1)>>8; 0x12E5DC: sVar6 - idle_p28_load_comp - fuel_afterstart_idle_spark() -> E127

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cb8"></a>
### 0x1CB8 · 1D 9 byte · `ign_idle_retard_pwrsteer_clt`

- File offset 0x09CB8; read by function(s) 0x13749E at 0x137658
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Closed-throttle spark retard target while the power-steering pressure switch (P2.8) is active, versus coolant.
- Values (med): raw × 0.375 deg crank (retard). 0x13749E: when E1F1 (P2.8 input) is set, E1F5 = curve 0x1CB8(coolant); E1F2 ramps toward it; E1F2 is subtracted from E127 in 0x12E5DC (and used as a nonzero flag by 0x12CED8/0x12DC66). 0..16 -> up to 6 deg from about 60 degC.
- Evidence: 0x13749E: lib_interp1d_u8_equidistant(0x1cb8,0x5ac2,E225) -> cool_target E1F5; ramp to idle_p28_load_comp E1F2; 0x12E5DC: sVar6 - idle_p28_load_comp

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 8 | 16 | 16 | 16 |

<a id="t1cc6"></a>
### 0x1CC6 · 1D 9 byte · `fuel_restart_factor_curve`

- File offset 0x09CC6; read by function(s) 0x1377EE, 0x13799C at 0x137838, 0x1379F4
- Rows: `0xe6bf` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Blend weight from the restart enrichment value E6C0 toward neutral 255, vs the restart counter E6BF; result E1FB -> E1F9.
- Values (high): raw × 0.00390625 factor. 0x1377EE/0x13799C: E1FB = lerp(E6C0, 0xFF, raw<<8) = E6C0 + (255-E6C0)*raw/256; raw 0 = full restart value, 255 = ~neutral. E1F9 scales cranking fuel (x2*E1F9/256, 0x1393E8), priming and after-start fuel.
- Row input: restart counter E6BF: +1 each time tick E1FA expires (reload cal 0x1CC2/0x1CC3 per TDC in 0x1377EE, cal 0x1CC4 in 0x13799C) (0xE6BF); raw counts
- Evidence: 0x1377EE, 0x13799C: lib_interp1d_u8_equidistant(0x1CC6, 0x5AC2, E6BF); lib_lerp_u16(E6C0, 0xFF, v<<8).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 8 | 20 | 50 | 86 | 130 | 180 | 224 | 255 |

<a id="t1cd4"></a>
### 0x1CD4 · 1D 9 byte · `fuel_restart_factor_init_clt`

- File offset 0x09CD4; read by function(s) 0x1378A2 at 0x1378F6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Initial restart (quick re-start) fuel factor versus coolant; the factor E1FB then ramps back to 255 over curve 0x1CC6.
- Values (med): raw × 0.00390625 factor (255 = no reduction). 0x1378A2: E1FB = lerp(255, curve, cal 0x1CD2) [or lerp(E1FB, curve, cal 0x1CD3)], copied to E6C0; 0x13799C/0x1377EE ramp E1FB back to 255; E1F9 = E1FB multiplies cranking fuel (x2*E1F9/256, 0x1393E8), priming pulse and after-start enrichment. Disabled above cal 0x1CC5 coolant. E2 values 128..255 (half fuel when cold). The car's cal differs at 0x1CD2-0x1CD9 (CAR_VS_E2), which covers this table.
- Row input: clamp(2 x (E225 - 32)), equidistant step 32 (0xE225); raw × 0.3125 − 20 degC
- Evidence: 0x1378A2: lib_sub_u8_floor0(E225,0x20)*2 clamp; lib_interp1d_u8_equidistant(0x1cd4,0x5ac2,..); lib_lerp_u16(0xff,..,restart_lerp_f1<<8) -> E1FB

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 145 | 190 | 255 |

<a id="t1ce4"></a>
### 0x1CE4 · 1D 9 byte · `aux_mode_duration_clt`

- File offset 0x09CE4; read by function(s) 0x137A48 at 0x137B46
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Auxiliary cold-start mode (cal 0x033E.4; extra idle air, spark retard 0x1CF4, alt warm-up curve, output FDB0.3): active-phase duration versus coolant.
- Values (low): raw timer counts (E029; tick not traced). 0x137A48 state 0x10: E029 = curve 0x1CE4(coolant), E019 = cal 0x1CEE, idle-air duty E4EA = cal 0x1CF2<<6, FD46.15 set, state 0x11. Mode gated by ign_altmode_enable cal 0x033E bit 4 (0 in E2 0x84 and in the car 0xC6), so dormant. Constant 0. Identity as catalyst heating is a guess (low).
- Evidence: 0x137A48: lib_interp1d_u8_equidistant(0x1ce4,0x5ac2,E225) -> aux_mode_timer; gate (ign_altmode_enable & 0x10)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cf4"></a>
### 0x1CF4 · 1D 9 byte · `ign_aux_mode_retard_map`

- File offset 0x09CF4; read by function(s) 0x137CAE at 0x137CBE
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Spark retard E1FC versus MAP while the auxiliary cold-start mode is active (FD70.11).
- Values (high): raw × 0.375 deg crank (retard). 0x137CAE: E1FC = curve 0x1CF4(E26C) when FD70.11 else 0; subtracted from the summed advance in ign_mode_advance_sum 0x12BAA0. Mode dormant on the car (cal 0x033E.4 = 0). Constant 0.
- Evidence: 0x137CAE: lib_interp1d_u8_equidistant(0x1cf4,0x5ac2,sens_map) -> ign_retard_fd70; 0x12BAA0: ... - ign_retard_fd70

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cfe"></a>
### 0x1CFE · 1D 17 byte · `ign_iat_corr_curve`

- File offset 0x09CFE; read by function(s) 0x138B18 at 0x138B28
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Intake-air-temperature spark correction, applied in run mode when MAP E26C > cal 0x1D0F (109) and not closed throttle.
- Values (high): (raw − 128) × 0.375 deg. 0x138B18: E228 = EQ1D(0x1CFE, step 16)(E224) - 128; 0x138B78: E223 = E228 if E26C > cal 0x1D0F && !FD6C.5 else 0; 0x12BAA0 mode 1 adds (signed char) E223. Range 144..113 = +6.0..-5.6 deg (cold air advance, hot air retard).
- Evidence: 0x138B18 'ign_iat_corr_raw = cVar2 + -0x80'; 0x138B78 'ign_iat_corr_load_min < sens_map && !(eng_throttle_flags & 0x20)'; 0x12BAA0 '(short)cVar11' term

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 142 | 136 | 133 | 131 | 128 | 128 | 123 | 118 | 115 | 113 | 113 | 113 | 113 | 113 | 113 |

<a id="t1d1c"></a>
### 0x1D1C · 1D 9 byte · `out_heater_clt_thr_iat`

- File offset 0x09D1C; read by function(s) 0x138F5A at 0x138FDA, 0x138FFE
- Rows: `0xe231` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Staged-heater model: coolant temperature below which the engine counts as cold (heater allowed), versus the lowest intake-air temperature seen.
- Values (low): raw × 0.625 − 40 degC. 0x138F5A: flag inj_cyl_flags_a.3 set when E225 < curve - cal (gauge_iat_thr), cleared when E225 > curve. Model 0x138F5A runs only with cal 0x033F bit 7 = 1 (0 in E2 and the car); stage output P7.3 PWM (0x139226) also needs cal 0x341.7. Dormant on the car. Identity as staged electric (PTC/coolant) heater is inferred from the logic (cold engine + charging voltage -> stages 0..3 with idle-air and idle-speed compensation). Constant 0.
- Row input: gauge_iat_index = clamp(4 x (E22F - 24)), E22F = minimum-held IAT (0xE231); raw × 0.15625 − 25 degC
- Evidence: 0x138F5A: lib_interp1d_u8_equidistant(0x1d1c,0x5ac2,E231); lib_sub_u8_floor0(.., gauge_iat_thr) vs sens_coolant

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d25"></a>
### 0x1D25 · 1D 9 byte · `out_heater_batt_thr_rpm`

- File offset 0x09D25; read by function(s) 0x138F5A at 0x13905C
- Rows: RPM zoom 2 (byte) `0xe232`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Staged-heater model: battery voltage threshold versus engine speed; above it the step-up integrator runs, below it the step-down integrator.
- Values (low): raw × 0.03125 + 8 V. 0x138F5A: E22C = curve; if E50E>>8 < E22C integ_up += (E22C - V)*gain else integ_dn += (V - E22C)*gain; integ_dn > thr raises level E22D (max 3), integ_up > thr lowers it. E50E follows E564 = (V-8)*8192 (0x13B730), so high byte = (V-8)*32. Model 0x138F5A runs only with cal 0x033F bit 7 = 1 (0 in E2 and the car); stage output P7.3 PWM (0x139226) also needs cal 0x341.7. Dormant on the car. Identity as staged electric (PTC/coolant) heater is inferred from the logic (cold engine + charging voltage -> stages 0..3 with idle-air and idle-speed compensation). Constant 172 = 13.4 V.
- Evidence: 0x138F5A: lib_interp1d_u8_equidistant(0x1d25,0x5ac2,E232) -> gauge_threshold; compare gauge_batt_filt>>8; 0x13B730: lib_mul_u16_q12_sat(V*2048-0x4000,0x4000)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 |

<a id="t1d38"></a>
### 0x1D38 · 1D 9 byte · `out_heater_idle_air_rpm`

- File offset 0x09D38; read by function(s) 0x138F5A at 0x13920C
- Rows: RPM zoom 2 (byte) `0xe232`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Staged-heater model: idle-air feed-forward addition per heater stage versus engine speed.
- Values (low): raw raw (E50C = raw x stage factor 10/20/30, added to E392). 0x138F5A: E50C = curve 0x1D38(E232) x cal 0x1D35/0x1D36/0x1D37 (level 1/2/3); 0x12D574 adds E50C to the idle-air feed-forward word E392. Model 0x138F5A runs only with cal 0x033F bit 7 = 1 (0 in E2 and the car); stage output P7.3 PWM (0x139226) also needs cal 0x341.7. Dormant on the car. Identity as staged electric (PTC/coolant) heater is inferred from the logic (cold engine + charging voltage -> stages 0..3 with idle-air and idle-speed compensation). Constant 0.
- Evidence: 0x138F5A: lib_interp1d_u8_equidistant(0x1d38,0x5ac2,gauge_rpm_index) * gauge_level_factor -> gauge_model_out; 0x12D574 lib_add_u16_sat(.., gauge_model_out)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d41"></a>
### 0x1D41 · 1D 9 byte · `idle_target_heater_clt`

- File offset 0x09D41; read by function(s) 0x138F5A at 0x1391B2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Staged-heater model: idle-target floor versus coolant while the heater is active (flag inj_cyl_flags_a.2).
- Values (low): raw × 16 rpm. 0x138F5A: E22E = curve 0x1D41(E225) while flag .2 else 0; idle_target_rpm 0x12E35A takes the maximum of its candidates including E22E (E124 units = rpm/16). Model 0x138F5A runs only with cal 0x033F bit 7 = 1 (0 in E2 and the car); stage output P7.3 PWM (0x139226) also needs cal 0x341.7. Dormant on the car. Identity as staged electric (PTC/coolant) heater is inferred from the logic (cold engine + charging voltage -> stages 0..3 with idle-air and idle-speed compensation). Constant 0.
- Evidence: 0x138F5A: lib_interp1d_u8_equidistant(0x1d41,0x5ac2,sens_coolant) -> idle_up_thermal; 0x12E35A: if (bVar9 < idle_up_thermal) bVar9 = idle_up_thermal

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d4e"></a>
### 0x1D4E · 1D 11 byte · `inj_prime_clt`

- File offset 0x09D4E; read by function(s) 0x1392EE at 0x13934E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: Key-on priming pulse (all injectors at once before sync) vs coolant.
- Values (med): raw × 4 ms. 0x1392EE: E234 = raw * (E1F9 - cal 0x1D4D*(1-E1F9/256))/256 * (1 - cal 0x1D4B*E7F8/32768) (~raw at E1F9=255, sea level); 0x12E746 copies E234 -> F960; XP1 state 0x114E0C decrements F960 by 1 every 4 ms XP1 call and closes the injectors at 0.
- Evidence: 0x1392EE 139318-139390; 0x12E746 inj_prime_pw_2 = E234; 0x114DC6 mov r11,F960; 0x114E0C add r11,ONES (-1) per XP1 (4 ms, FIRMWARE 4.1).

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 58 | 57 | 43 | 25 | 10 | 7 | 5 | 3 | 3 | 3 |

<a id="t1d59"></a>
### 0x1D59 · 1D 9 byte · `inj_prime_batt`

- File offset 0x09D59; read by function(s) 0x1392EE at 0x1393CE
- Rows: `0xe27d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Battery correction of the priming pulse (option 0x340.7, cold engine); flat 128 here.
- Values (high): raw × 0.0078125 factor. 0x1392EE: E234 = E234*raw >> 7 (lib_mul_u8_q7_sat 0x13E80C), 128 = 1.0; only if cal 0x340.7, CLT and IAT <= cal 0x1D96, no FD90.14; sets FD4A.5.
- Row input: battery voltage index E27D = high byte of 4*(E56C - 0x2800): V = 5 + raw/32 (0xE27D); raw × 0.03125 + 5 V
- Evidence: 0x1392EE 1393a0-1393e0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1d62"></a>
### 0x1D62 · 1D 17 byte · `fuel_crank_clt`

- File offset 0x09D62; read by function(s) 0x1393E8 at 0x13942A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Base cranking fuel vs coolant (multiplied by the cranking-RPM curve 0x1D73).
- Values (med): raw × 1.02 ms. 0x1393E8: E51E [4 us] = raw * c1D73 * 2*E1F9/256 * (1 - 70*E7F8/32768); with c1D73 = 128 (1.0), E1F9 = 255, sea level: raw * 1.02 ms. Product split between the two curves is a convention (0x1D73 taken as raw/128).
- Evidence: 0x1393E8 13941a-139496: E51E = c1D62*c1D73 - (c1D62*c1D73)*(cal 0x1D4B*E7F8)>>15, then *2*E1F9/256 (lib 0x13E876); E51E is in 4 us counts (fuel = max(E520, E51E), E520 -> E518 -> pulse).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 158 | 150 | 131 | 92 | 47 | 26 | 15 | 13 | 11 | 10 | 8 | 6 | 5 | 5 | 4 | 4 | 4 |

<a id="t1d73"></a>
### 0x1D73 · 1D 9 byte · `fuel_crank_rpm`

- File offset 0x09D73; read by function(s) 0x1393E8 at 0x139460
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Cranking fuel multiplier vs cranking RPM.
- Values (med): raw × 0.0078125 factor. 0x1393E8: multiplies curve 0x1D62 (product in 4 us counts after *2*E1F9/256); taken as raw/128 = 1.0 to pair with 0x1D62 in ms.
- Row input: RL6 = clamp((E438 - 64) >> 2, 0, 255), also stored in E2C3: rpm = 4*raw + 64 (0xE2C3); raw × 4 + 64 rpm
- Evidence: 0x1393E8 13941a-139496: E51E = c1D62*c1D73 - (c1D62*c1D73)*(cal 0x1D4B*E7F8)>>15, then *2*E1F9/256 (lib 0x13E876); E51E is in 4 us counts (fuel = max(E520, E51E), E520 -> E518 -> pulse).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 252 | 225 | 200 | 180 | 120 | 90 | 80 | 80 | 80 |

<a id="t1d7c"></a>
### 0x1D7C · 1D 17 byte · `fuel_crank_decay`

- File offset 0x09D7C; read by function(s) 0x139526 at 0x13953E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Decay of the cranking fuel E51E after start, per TDC event, vs coolant.
- Values (high): raw × 0.064 ms/TDC. 0x139526 (task 15, every 180 deg): E51E -= 16*raw (4 us counts) while E51E != 0 and not cranking; running fuel = max(E520, E51E).
- Evidence: 0x139526 139532-13954e: lookup 0x1D7C step 0x5AC3 on E225; shl #4; lib_sub_u16_floor0 E51E.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 160 | 125 | 80 | 40 | 26 | 24 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 |

<a id="t1d8d"></a>
### 0x1D8D · 1D 9 byte · `fuel_crank_batt`

- File offset 0x09D8D; read by function(s) 0x1393E8 at 0x1394AA
- Rows: `0xe27d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Battery correction of the cranking fuel when FD4A.5 (set by the priming battery path); flat 128 here.
- Values (high): raw × 0.0078125 factor. 0x1393E8 13949a-1394ba: E51E = E51E * (raw*2)/256 = raw/128, 128 = 1.0.
- Row input: battery voltage index E27D: V = 5 + raw/32 (0xE27D); raw × 0.03125 + 5 V
- Evidence: 0x1393E8 13949a-1394ba.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1d97"></a>
### 0x1D97 · 1D 20 byte · `inj_eoi_angle_wot`

- File offset 0x09D97; read by function(s) 0x13959A at 0x1395A2
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: End-of-injection angle vs RPM used at full throttle (blend weight E237 ramps up when FD6C.6 and CLT > cal 0x1DC1).
- Values (med): raw × 3 deg CA. 0x13959A: E236 = (c1D97*E237 + c1DAB*(255-E237)) >> 8; 0x139BA0: start angle = E236 - pulse*RPM32*17/65536 (that conversion is 3 deg CA per count for a 4 us pulse), clamped 4..0xF0 (0xF0 = 720 deg), >>1 -> F966 (6 deg teeth) for the crank scheduler. Angle zero = the scheduler's injection reference, not established as TDC.
- Evidence: 0x13959A; E237 ramp in 0x139526 (139552-139592: +cal 0x1DBF if FD6C.6 and E225 > cal 0x1DC1, else -cal 0x1DC0); 0x139BA0 angle math (lib_mul_u16_hi(pw, RPM32*0x11)).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 180 | 200 | 210 | 216 | 222 | 223 | 224 | 225 | 227 | 230 | 231 | 232 | 234 | 236 | 239 | 240 | 240 |

<a id="t1dab"></a>
### 0x1DAB · 1D 20 byte · `inj_eoi_angle_part`

- File offset 0x09DAB; read by function(s) 0x13959A at 0x1395B8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- What it is: End-of-injection angle vs RPM for normal (part-throttle) operation (E237 = 0).
- Values (med): raw × 3 deg CA. 0x13959A: E236 = (c1D97*E237 + c1DAB*(255-E237)) >> 8; 0x139BA0: start angle = E236 - pulse*RPM32*17/65536 (that conversion is 3 deg CA per count for a 4 us pulse), clamped 4..0xF0 (0xF0 = 720 deg), >>1 -> F966 (6 deg teeth) for the crank scheduler. Angle zero = the scheduler's injection reference, not established as TDC.
- Evidence: 0x13959A; 0x139BA0 start-angle computation.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 167 | 167 | 167 | 167 | 167 | 171 | 174 | 170 | 168 | 168 | 168 | 168 | 168 | 168 | 168 | 169 | 171 | 173 | 175 | 177 |

<a id="t1dc5"></a>
### 0x1DC5 · 1D 9 byte · `inj_extra_pulse_gain_clt`

- File offset 0x09DC5; read by function(s) 0x1395EC at 0x13963A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Tip-in extra (asynchronous) injection: pulse gain per MAP count of predicted-minus-cylinder load, versus coolant.
- Values (med): raw × 4 us per MAP count (~11.1 us/kPa). 0x1395EC: E59A = curve x (E164 load_map_pred - cylinder MAP param) + 2 x E27E + dead time (4 us counts), only when the load step exceeds cal thresholds. Constant 0 = function disabled.
- Evidence: 0x1395EC: lib_interp1d_u8_equidistant(0x1dc5,0x5ac2,E225); (uVar5&0xff)*(load_map_pred - param_1) + inj_deadtime_batt*2 + inj_deadtime_base -> E59A

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1dce"></a>
### 0x1DCE · 1D 9 byte · `fuel_cut_cyl_step_delay`

- File offset 0x09DCE; read by function(s) 0x1397E4 at 0x1398C2
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Interval between cutting successive injectors when the overrun cut FD20.0 begins (state 0x60), vs RPM; 0 = all four at once.
- Values (med): raw × 8 ms. 0x1397E4 (task 7, 8 ms): in state 0x60 a down-counter reloaded with the curve sets one more cut bit FD4A.11..14 (-> per-injector skip mask FDBC in 0x12E776) each time it expires; FD4C.3 after the 4th. When FD20.0 clears, state 0x50 clears all four at once (no stepwise resume).
- Evidence: 0x1397E4 state 0x60: lib_sub_u8_floor0(inj_resume_timer, 1), lib_interp1d_u8_equidistant(0x1DCE, 0x5AC2, E169), sets FD4A.11..14; 0x12E776 12e77e-12e7aa FD4A.11..14 -> FDBC.0..3; ISR 0x114136 skips on FDBC.0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 19 | 19 | 19 | 25 | 25 | 25 | 10 | 0 | 0 |

<a id="t1dd8"></a>
### 0x1DD8 · 1D 9 byte · `inj_start_events`

- File offset 0x09DD8; read by function(s) 0x13992A at 0x1399CA, 0x139B10
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Number of TDC events after crank exit (state 0x30) before the per-cylinder sequential enable sequence starts (state 0x40); flat 16 here.
- Values (high): raw TDC events. 0x13992A (task 15, per 180 deg): loaded at crank exit (state 0x20 -> 0x30) and reloaded while RPM/32 < cal 0x1DE3; decremented once per call; state 0x40 when < 2 and cylinder segment 0.
- Evidence: 0x13992A: lib_interp1d_u8_equidistant(0x1DD8, 0x5AC2, E225) -> inj_start_event_cnt; decrement per call; compare < 2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 |

<a id="t1de9"></a>
### 0x1DE9 · 2D 9x9 byte · `inj_pair_split_p01_map`

- File offset 0x09DE9; read by function(s) 0x139BA0 at 0x139E58
- Rows: computed in function (`RL5`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor (MAP x RPM) for injector slots 0/1 (E53C/E540) in FD16.10 mode, FD18.0 = 0.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time. Feeds slots 0/1 although named 'b'.
- Row input: RL5 = sat(E26C + E7F8*cal 0x1DE4/256), stored in E2C5; cal 0x1DE4 = 0 so plain MAP (0xE2C5); raw × 0.359375 + 10 kPa
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 144 | 144 | 144 | 144 | 145 | 145 | 145 | 145 | 145 |
| **32** | 144 | 144 | 144 | 144 | 145 | 145 | 145 | 145 | 145 |
| **64** | 144 | 144 | 144 | 144 | 145 | 145 | 145 | 145 | 145 |
| **96** | 143 | 143 | 143 | 143 | 143 | 143 | 143 | 143 | 143 |
| **128** | 139 | 139 | 140 | 140 | 140 | 140 | 140 | 140 | 140 |
| **160** | 138 | 138 | 139 | 139 | 139 | 139 | 139 | 139 | 139 |
| **192** | 137 | 137 | 138 | 138 | 138 | 138 | 138 | 138 | 138 |
| **224** | 137 | 137 | 138 | 138 | 138 | 138 | 138 | 138 | 138 |
| **255** | 136 | 136 | 137 | 137 | 137 | 137 | 137 | 137 | 137 |

<a id="t1e3a"></a>
### 0x1E3A · 2D 9x9 byte · `inj_pair_split_p23_map`

- File offset 0x09E3A; read by function(s) 0x139BA0 at 0x139E3E
- Rows: computed in function (`RL5`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor (MAP x RPM) for injector slots 2/3 (E544/E548) in FD16.10 mode, FD18.0 = 0.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time. Feeds slots 2/3 although named 'a'.
- Row input: RL5 = sat(E26C + E7F8*cal 0x1DE4/256), stored in E2C5; cal 0x1DE4 = 0 so plain MAP (0xE2C5); raw × 0.359375 + 10 kPa
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 111 | 111 | 111 | 111 | 110 | 110 | 110 | 110 | 110 |
| **32** | 111 | 111 | 111 | 111 | 110 | 110 | 110 | 110 | 110 |
| **64** | 111 | 111 | 111 | 111 | 110 | 110 | 110 | 110 | 110 |
| **96** | 112 | 112 | 112 | 112 | 112 | 112 | 112 | 112 | 112 |
| **128** | 116 | 116 | 115 | 115 | 115 | 115 | 115 | 115 | 115 |
| **160** | 117 | 117 | 116 | 116 | 116 | 116 | 116 | 116 | 116 |
| **192** | 118 | 118 | 117 | 117 | 117 | 117 | 117 | 117 | 117 |
| **224** | 118 | 118 | 117 | 117 | 117 | 117 | 117 | 117 | 117 |
| **255** | 119 | 119 | 118 | 118 | 118 | 118 | 118 | 118 | 118 |

<a id="t1e8e"></a>
### 0x1E8E · 1D 9 byte · `inj_pair_split_p23_clt2`

- File offset 0x09E8E; read by function(s) 0x139BA0 at 0x139DC6
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor vs coolant for slots 2/3, FD18.0 = 1 and FD6E.7 = 1.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time.
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 115 | 115 | 115 | 115 | 115 | 117 | 120 | 120 | 120 |

<a id="t1e97"></a>
### 0x1E97 · 1D 9 byte · `inj_pair_split_p01_clt2`

- File offset 0x09E97; read by function(s) 0x139BA0 at 0x139DDA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor vs coolant for slots 0/1, FD18.0 = 1 and FD6E.7 = 1.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time.
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 140 | 140 | 140 | 140 | 140 | 138 | 135 | 135 | 135 |

<a id="t1ea0"></a>
### 0x1EA0 · 1D 9 byte · `inj_pair_split_p23_clt`

- File offset 0x09EA0; read by function(s) 0x139BA0 at 0x139DF0
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor vs coolant for slots 2/3, FD18.0 = 1 and FD6E.7 = 0.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time.
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 102 | 102 | 102 | 102 | 108 | 108 | 112 | 115 | 115 |

<a id="t1ea9"></a>
### 0x1EA9 · 1D 9 byte · `inj_pair_split_p01_clt`

- File offset 0x09EA9; read by function(s) 0x139BA0 at 0x139E04
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor vs coolant for slots 0/1, FD18.0 = 1 and FD6E.7 = 0.
- Values (med): raw × 0.0078125 factor. 0x139BA0 (FD16.10 pair-split mode only): deviation (raw-128) is scaled by E0B3*cal 0x1E8D/16384, then pulse = E518*(128+dev')/128 + dead time.
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 130 | 133 | 135 | 135 |

<a id="t1eb2"></a>
### 0x1EB2 · 1D 9 byte · `inj_pair_split_p23_cold`

- File offset 0x09EB2; read by function(s) 0x139BA0 at 0x139FD8
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor for slots 2/3 vs enrichment E262, cold path (FD6E.7 = 0 and CLT < cal 0x1EC4).
- Values (med): raw × 0.0078125 factor. 0x139BA0: pulse slots 2/3 = E518*raw*2/256 (raw/128, 128 = 1.0), no purge scaling.
- Row input: RL4 = 4*E262 - 128 (byte) when E262 < 0x60, else 255: enrichment above neutral, factor 1 + raw/256 (0xE262); raw × 0.390625 % enrich
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 112 | 77 | 64 | 64 | 64 | 64 | 64 | 64 | 64 |

<a id="t1ebb"></a>
### 0x1EBB · 1D 9 byte · `inj_pair_split_p01_cold`

- File offset 0x09EBB; read by function(s) 0x139BA0 at 0x139FC2
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Pair-split fuel factor for slots 0/1 vs enrichment E262, cold path; flat 128 here.
- Values (med): raw × 0.0078125 factor. 0x139BA0: pulse slots 0/1 = E518*raw*2/256 (raw/128, 128 = 1.0), no purge scaling.
- Row input: RL4 = 4*E262 - 128 (byte) when E262 < 0x60, else 255: enrichment above neutral, factor 1 + raw/256 (0xE262); raw × 0.390625 % enrich
- Evidence: 0x139BA0 139d92-13a044: [r0+6] <- A-named tables, [r0+7] <- B-named tables; [r0] = 128 + f([r0+7]) and [r0+2] = 128 + f([r0+6]); fixed path [r0] = cal 0x1E8C, [r0+2] = cal 0x1E8B; cold path [r0] = 0x1EBB, [r0+2] = 0x1EB2; E53C/E540 = E518*[r0]*2/256, E544/E548 = E518*[r0+2]*2/256 (swapped if FD16.11).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1ec7"></a>
### 0x1EC7 · 2D 5x5 byte · `fuel_film_mass_map_1`

- File offset 0x09EC7; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film mass factor (RPM x predicted MAP E164) for the coolant band at CLT raw 64 (0 degC); blended linearly with the neighbouring band.
- Values (high): raw × 0.0625 factor. 0x13A2B8 -> E25D/E25E, interpolated over coolant -> E258; 0x13A586: film target E552 = lib_mul_u16_q8_sat16(E258<<4, E54C) = E54C*raw/16 (film mass as a multiple of the base fuel per event).
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 22 | 44 | 62 | 78 | 94 |
| **1200** | 21 | 41 | 56 | 70 | 84 |
| **1800** | 20 | 36 | 47 | 54 | 58 |
| **2800** | 19 | 34 | 43 | 49 | 52 |
| **4000** | 18 | 33 | 41 | 45 | 48 |

<a id="t1ee0"></a>
### 0x1EE0 · 2D 5x5 byte · `fuel_film_mass_map_2`

- File offset 0x09EE0; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film mass factor (RPM x predicted MAP E164) for the coolant band at CLT raw 96 (20 degC); blended linearly with the neighbouring band.
- Values (high): raw × 0.0625 factor. 0x13A2B8 -> E25D/E25E, interpolated over coolant -> E258; 0x13A586: film target E552 = lib_mul_u16_q8_sat16(E258<<4, E54C) = E54C*raw/16 (film mass as a multiple of the base fuel per event).
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 21 | 42 | 58 | 70 | 80 |
| **1200** | 20 | 39 | 52 | 64 | 74 |
| **1800** | 19 | 35 | 45 | 51 | 55 |
| **2800** | 18 | 34 | 41 | 46 | 50 |
| **4000** | 17 | 32 | 38 | 42 | 45 |

<a id="t1ef9"></a>
### 0x1EF9 · 2D 5x5 byte · `fuel_film_mass_map_3`

- File offset 0x09EF9; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film mass factor (RPM x predicted MAP E164) for the coolant band at CLT raw 128 (40 degC); blended linearly with the neighbouring band.
- Values (high): raw × 0.0625 factor. 0x13A2B8 -> E25D/E25E, interpolated over coolant -> E258; 0x13A586: film target E552 = lib_mul_u16_q8_sat16(E258<<4, E54C) = E54C*raw/16 (film mass as a multiple of the base fuel per event).
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 18 | 37 | 53 | 64 | 74 |
| **1200** | 17 | 32 | 45 | 58 | 68 |
| **1800** | 16 | 29 | 38 | 45 | 49 |
| **2800** | 15 | 28 | 36 | 42 | 45 |
| **4000** | 14 | 27 | 34 | 39 | 42 |

<a id="t1f12"></a>
### 0x1F12 · 2D 5x5 byte · `fuel_film_mass_map_4`

- File offset 0x09F12; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film mass factor (RPM x predicted MAP E164) for the coolant band at CLT raw 160 (60 degC); blended linearly with the neighbouring band.
- Values (high): raw × 0.0625 factor. 0x13A2B8 -> E25D/E25E, interpolated over coolant -> E258; 0x13A586: film target E552 = lib_mul_u16_q8_sat16(E258<<4, E54C) = E54C*raw/16 (film mass as a multiple of the base fuel per event).
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 20 | 36 | 48 | 58 | 68 |
| **1200** | 19 | 32 | 42 | 52 | 62 |
| **1800** | 18 | 28 | 36 | 42 | 45 |
| **2800** | 18 | 27 | 33 | 38 | 41 |
| **4000** | 18 | 25 | 30 | 34 | 37 |

<a id="t1f2b"></a>
### 0x1F2B · 2D 5x5 byte · `fuel_film_mass_map_5`

- File offset 0x09F2B; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film mass factor (RPM x predicted MAP E164) for the coolant band at CLT raw 192 (80 degC); blended linearly with the neighbouring band.
- Values (high): raw × 0.0625 factor. 0x13A2B8 -> E25D/E25E, interpolated over coolant -> E258; 0x13A586: film target E552 = lib_mul_u16_q8_sat16(E258<<4, E54C) = E54C*raw/16 (film mass as a multiple of the base fuel per event).
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 20 | 31 | 41 | 52 | 59 |
| **1200** | 19 | 29 | 38 | 49 | 56 |
| **1800** | 19 | 27 | 35 | 43 | 48 |
| **2800** | 19 | 25 | 32 | 37 | 40 |
| **4000** | 18 | 24 | 29 | 33 | 36 |

<a id="t1f44"></a>
### 0x1F44 · 2D 5x5 byte · `fuel_film_rate_map_1`

- File offset 0x09F44; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film approach rate E259 (RPM x predicted MAP E164) for the coolant band at CLT raw 64 (0 degC); larger = faster film settling.
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32. 0x13A82C 13a880-13a8c6: (E552-E550)*E259 +/-0x200, /0x400.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 27 | 25 | 23 | 21 | 21 |
| **1200** | 30 | 28 | 26 | 24 | 24 |
| **1800** | 33 | 31 | 29 | 27 | 27 |
| **2800** | 34 | 34 | 34 | 34 | 34 |
| **4000** | 35 | 35 | 35 | 35 | 35 |

<a id="t1f5d"></a>
### 0x1F5D · 2D 5x5 byte · `fuel_film_rate_map_2`

- File offset 0x09F5D; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film approach rate E259 (RPM x predicted MAP E164) for the coolant band at CLT raw 96 (20 degC); larger = faster film settling.
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32. 0x13A82C 13a880-13a8c6: (E552-E550)*E259 +/-0x200, /0x400.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 30 | 28 | 26 | 26 | 26 |
| **1200** | 34 | 32 | 30 | 30 | 30 |
| **1800** | 34 | 34 | 34 | 34 | 34 |
| **2800** | 36 | 36 | 36 | 36 | 36 |
| **4000** | 37 | 37 | 37 | 37 | 37 |

<a id="t1f76"></a>
### 0x1F76 · 2D 5x5 byte · `fuel_film_rate_map_3`

- File offset 0x09F76; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film approach rate E259 (RPM x predicted MAP E164) for the coolant band at CLT raw 128 (40 degC); larger = faster film settling.
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32. 0x13A82C 13a880-13a8c6: (E552-E550)*E259 +/-0x200, /0x400.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 33 | 31 | 29 | 28 | 28 |
| **1200** | 35 | 33 | 31 | 30 | 30 |
| **1800** | 37 | 35 | 34 | 34 | 34 |
| **2800** | 38 | 38 | 38 | 38 | 38 |
| **4000** | 39 | 39 | 39 | 39 | 39 |

<a id="t1f8f"></a>
### 0x1F8F · 2D 5x5 byte · `fuel_film_rate_map_4`

- File offset 0x09F8F; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film approach rate E259 (RPM x predicted MAP E164) for the coolant band at CLT raw 160 (60 degC); larger = faster film settling.
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32. 0x13A82C 13a880-13a8c6: (E552-E550)*E259 +/-0x200, /0x400.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 32 | 32 | 32 | 32 | 32 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 40 | 40 | 40 | 40 | 40 |
| **4000** | 41 | 41 | 41 | 41 | 41 |

<a id="t1fa8"></a>
### 0x1FA8 · 2D 5x5 byte · `fuel_film_rate_map_5`

- File offset 0x09FA8; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)
- What it is: Wall-film approach rate E259 (RPM x predicted MAP E164) for the coolant band at CLT raw 192 (80 degC); larger = faster film settling.
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a312-13a36c: clamp(E225,0x40,0xC1); k=(CLT-1)>>5; axis 0x5AF7 on E164, word axis 0x2EC0 on E43E; mass maps via [0x11205A+2k]/[0x11205C+2k] = 1EC7,1EC7,1EE0,1EF9,1F12,1F2B,1F2B; rate maps via [0x112068+2k]/[0x11206A+2k] = 1F44,1F44,1F5D,1F76,1F8F,1FA8,1FA8; linear blend over CLT ((CLT-1)%32+1)/32. 0x13A82C 13a880-13a8c6: (E552-E550)*E259 +/-0x200, /0x400.

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 34 | 34 | 34 | 34 | 34 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 42 | 42 | 42 | 42 | 42 |
| **4000** | 43 | 43 | 43 | 43 | 43 |

<a id="t1fc1"></a>
### 0x1FC1 · 1D 17 byte · `fuel_film_gain_accel`

- File offset 0x09FC1; read by function(s) 0x13A2B8 at 0x13A50A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Wall-film transient gain E25A when the film grows (acceleration), versus coolant; counterpart of fuel_film_gain_decel 0x1FD2.
- Values (high): raw gain (E54E = dFilm x raw x E259 / 8192). 0x13A2B8: E25A = sat(curve 0x1FC1(E225) + E261 tip-in extra); 0x13A586: E54E = (E552 - E550 - deadband) x E25A x E259 / 0x2000. 170 cold -> 19 warm.
- Evidence: 0x13A2B8: lib_interp1d_u8_equidistant(0x1fc1,0x5ac3,E225); lib_add_u8_sat(.., fuel_film_tipin_add) -> fuel_film_gain; 0x13A586 asm 0x13A75E-0x13A780 mul E25A, mul E259, div 0x2000

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 170 | 140 | 118 | 103 | 93 | 85 | 76 | 65 | 54 | 42 | 32 | 27 | 23 | 19 | 19 | 19 | 19 |

<a id="t1fd2"></a>
### 0x1FD2 · 1D 17 byte · `fuel_film_gain_decel`

- File offset 0x09FD2; read by function(s) 0x13A2B8 at 0x13A52A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Wall-film transient-fuel gain E25A vs coolant used while the film shrinks (decel, E552 < E550).
- Values (high): raw × 0.125 factor. 0x13A586: E54E = dFilm*(E259/1024)*(E25A/8), dFilm = E552-E550 -/+ deadband; E54E is added to the corrected base fuel in 0x139670 (b = a/8 + E54E, 1 unit ~ 2.25 x 4 us at neutral enrichment).
- Evidence: 0x13A2B8 13a52a: lib_interp1d_u8_equidistant(0x1FD2, 0x5AC3, E225) -> E25A when E552 < E550; 0x13A586 13a75e-13a780: *E25A *E259 /0x2000.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 61 | 56 | 51 | 46 | 41 | 36 | 31 | 26 | 21 | 16 | 13 | 9 | 6 | 4 | 4 | 4 | 4 |

<a id="t1fe3"></a>
### 0x1FE3 · 1D 17 byte · `fuel_film_rate_decel`

- File offset 0x09FE3; read by function(s) 0x13A2B8 at 0x13A53E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Wall-film approach rate E259 vs coolant used while the film shrinks (replaces the map rate).
- Values (high): raw × 0.000976562 1/TDC. 0x13A82C (per TDC): film E554 = E550 + round((E552-E550)*E259/1024), so raw/1024 is the fraction of the film gap closed per 180 deg event (tau ~ 1024/raw events); 0x13A586: E54E = (E552-E550 -/+ E556)*E25A*E259/8192.
- Evidence: 0x13A2B8 13a53e: lookup 0x1FE3 step 0x5AC3 on E225 -> E259 when E552 < E550.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 49 | 49 | 49 | 49 | 49 | 49 | 50 | 51 | 53 | 55 | 55 | 55 | 55 | 55 | 55 | 55 | 55 |

<a id="t1ff4"></a>
### 0x1FF4 · 1D 9 byte · `fuel_film_crank_window`

- File offset 0x09FF4; read by function(s) 0x13A586 at 0x13A662
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Time after cranking during which the crank deadband 0x2ECC is used with closed throttle, vs coolant (timer E02C).
- Values (high): raw × 1.024 s. 0x13A586: E02C = curve(CLT) while cranking (FD1E.14); deadband 0x2ECC used while E02C != 0 and FD6C.5 (closed throttle). E02C is in the byte-timer block E01D..E02F decremented every 1.024 s (0x138E5E idx5).
- Evidence: 0x13A586 13a662: lib_interp1d_u8_equidistant(0x1FF4, 0x5AC2, E225) -> E02C; 0x138E5E block tables prog 0x112230/0x112256.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 4 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |

<a id="t1ffd"></a>
### 0x1FFD · 1D 17 byte · `fuel_film_tipin_extra`

- File offset 0x09FFD; read by function(s) 0x13A2B8 at 0x13A4BE, 0x13A4DA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Extra wall-film gain added to E25A after a large tip-in (FD4C.15), vs coolant, faded out by the tip-in timer.
- Values (high): raw × 0.125 factor. 0x13A2B8: E25A = curve 0x1FC1(CLT) + extra (sat), extra = raw or raw*timer/cal-thresh while fading; same raw/8 gain unit as E25A in 0x13A586.
- Evidence: 0x13A2B8 13a4be/13a4da: lookup 0x1FFD step 0x5AC3 on E225 -> fuel_film_tipin_add; lib_add_u8_sat with curve 0x1FC1 -> E25A.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 231 | 149 | 99 | 64 | 30 | 12 | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2021"></a>
### 0x2021 · 1D 9 byte · `fuel_trans_as_add`

- File offset 0x0A021; read by function(s) 0x13A586 at 0x13A7CA
- Rows: After-start timer (byte) `0xe260`; axis cal 0x2017 (b, 9 pts)
- What it is: Alternate (option cal 0x2F18 bits 0+3) accel transient fuel vs transient progress E260; zero here.
- Values (med): no physical unit established. 0x13A586 13a7b6-13a7da: E54E = cal 0x2033 * raw (lib_mul_u16_q8_sat(cal<<8, raw)), positive when FD4C.10; E54E units as in 0x139670. Dormant (cal 0x2F18 = 0, cal 0x2033 = 0), so no physical scaling is fixed.
- Row input: E260 = TDC events since the transient started / cal 0x2016 (= 9), saturated 255 (0x13A82C) (0xE260); raw × 9 TDC events
- Evidence: 0x13A586 13a7b6-13a7da.

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t202a"></a>
### 0x202A · 1D 9 byte · `fuel_trans_as_sub`

- File offset 0x0A02A; read by function(s) 0x13A586 at 0x13A7E8
- Rows: After-start timer (byte) `0xe260`; axis cal 0x2017 (b, 9 pts)
- What it is: Alternate (option cal 0x2F18) decel transient fuel vs transient progress E260, subtracted; zero here.
- Values (med): no physical unit established. 0x13A586 13a7e0-13a7fa: E54E = -(cal 0x2033 * raw) when FD4C.11. Dormant.
- Row input: E260 = TDC events since the transient started / cal 0x2016 (= 9) (0xE260); raw × 9 TDC events
- Evidence: 0x13A586 13a7e0-13a7fa.

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2037"></a>
### 0x2037 · 1D 17 byte · `fuel_afterstart_clt`

- File offset 0x0A037; read by function(s) 0x13AA00 at 0x13AAB0
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Initial after-start enrichment vs coolant (normal start).
- Values (high): raw × 0.0078125 factor. 0x13AA00: E55C = curve<<8 (times the E1F9 restart factor, ~1.0 at E1F9 = 255); E268 = (E55C/256 + 2*E265 + load term)/2 -> E262, and fuel x (256 + 8*E262)/256, E262 = 32 neutral; so raw adds raw/128 to the enrichment factor at start, decaying x cal 0x2069/256 (252/256) every 0x205D TDC events.
- Evidence: 0x13AA00 13aab0: lookup 0x2037 step 0x5AC3 on E225; lib_mul_u16_q8_sat16(E1F9 term, v<<8) -> E55C; E268/E262 formula in 0x13AA00; 0x139670 (E262*8 + 0x100).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 245 | 237 | 190 | 145 | 110 | 78 | 60 | 46 | 35 | 33 | 31 | 29 | 31 | 31 | 31 | 31 |

<a id="t2048"></a>
### 0x2048 · 1D 17 byte · `fuel_afterstart_hot_iat`

- File offset 0x0A048; read by function(s) 0x13AA00 at 0x13AA8C
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Initial after-start enrichment vs IAT for a hot restart (CLT > cal 0x2059/0x205B and IAT > cal 0x205A/0x205C).
- Values (high): raw × 0.0078125 factor. 0x13AA00: E55C = curve<<8 (times the E1F9 restart factor, ~1.0 at E1F9 = 255); E268 = (E55C/256 + 2*E265 + load term)/2 -> E262, and fuel x (256 + 8*E262)/256, E262 = 32 neutral; so raw adds raw/128 to the enrichment factor at start, decaying x cal 0x2069/256 (252/256) every 0x205D TDC events.
- Evidence: 0x13AA00 13aa8c: lookup 0x2048 step 0x5AC3 on E224 -> E55C = v<<8; E264 = cal 0x2068.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 25 | 45 | 64 | 66 | 66 | 66 | 66 | 66 |

<a id="t205d"></a>
### 0x205D · 1D 11 byte · `fuel_afterstart_decay_period`

- File offset 0x0A05D; read by function(s) 0x13AA00, 0x13AD2A at 0x13AAF6, 0x13AD5C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)
- What it is: After-start decay period vs coolant: E55C is multiplied by cal 0x2069/256 once every (raw+1) TDC events.
- Values (high): raw TDC events. 0x13AD2A (task 15, per 180 deg): E264 counts down per call; at 0 E55C *= cal 0x2069 (252)/256 and E264 reloads from this curve (or cal 0x2068 for a hot restart).
- Evidence: 0x13AD2A: axis 0x5ACF on E225, lib_interp1d_u8(0x205D) -> E264; lib_mul_u16_q8_sat16(E55C, cal 0x2069).

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 9 | 8 | 8 | 7 | 7 | 7 | 7 | 6 | 6 | 6 |

<a id="t206d"></a>
### 0x206D · 1D 9 byte · `fuel_warmup_clt_alt`

- File offset 0x0A06D; read by function(s) 0x13AA00 at 0x13AB4A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Alternate warm-up enrichment vs coolant used while the FD70.11 timer condition holds; flat 32 (neutral) here.
- Values (high): raw × 0.015625 + 0.5 factor. 0x13AA00: E268 = (E55C/256 + 2*E265 + (E266-128)*E267/128)/2 -> E262; fuel x (32+E262)/32, E262 = 32 is neutral, so alone this curve gives factor (raw+32)/64 (raw 32 = 1.0).
- Evidence: 0x13AA00 13ab4a: lookup 0x206D step 0x5AC2 on E225 -> E265.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t2076"></a>
### 0x2076 · 1D 17 byte · `fuel_warmup_clt`

- File offset 0x0A076; read by function(s) 0x13AA00 at 0x13AB60
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Warm-up enrichment vs coolant (E265).
- Values (high): raw × 0.015625 + 0.5 factor. 0x13AA00: E268 = (E55C/256 + 2*E265 + (E266-128)*E267/128)/2 -> E262; fuel x (32+E262)/32, E262 = 32 is neutral, so alone this curve gives factor (raw+32)/64 (raw 32 = 1.0).
- Evidence: 0x13AA00 13ab60: lookup 0x2076 step 0x5AC3 on E225 -> E265.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 80 | 68 | 59 | 50 | 46 | 42 | 39 | 36 | 34 | 33 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t2089"></a>
### 0x2089 · 2D 20x9 byte · `fuel_warmup_load_map`

- File offset 0x0A089; read by function(s) 0x13AA00 at 0x13AB80
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w (index only), 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Warm-up load enrichment E266 (RPM row from the shared RPM axis, no row interpolation, x MAP relative to baro E26B), weighted by 0x213D.
- Values (high): (raw − 128) × 0.0078125 factor. 0x13AA00: contribution to E262 = (raw-128)*E267/256; in enrichment terms (raw-128)/128 * E267/128 added to the factor (raw 128 = none).
- Evidence: 0x13AA00 13ab80: lib_interp1d_u8_equidistant(0x2089 + fuel_warmup_map_sel*9, 0x5AC2, E26B) -> E266; formula sVar10.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 128 | 128 | 128 | 136 | 144 | 152 | 160 | 167 | 176 |
| **750** | 128 | 128 | 128 | 136 | 144 | 152 | 160 | 167 | 176 |
| **848** | 128 | 128 | 128 | 137 | 145 | 151 | 157 | 160 | 170 |
| **1000** | 128 | 128 | 128 | 136 | 144 | 150 | 156 | 160 | 166 |
| **1200** | 128 | 128 | 128 | 138 | 147 | 149 | 156 | 160 | 167 |
| **1400** | 128 | 128 | 128 | 138 | 145 | 148 | 155 | 160 | 168 |
| **1600** | 128 | 128 | 128 | 137 | 143 | 146 | 154 | 161 | 169 |
| **1900** | 128 | 128 | 128 | 137 | 143 | 146 | 154 | 162 | 170 |
| **2100** | 128 | 128 | 128 | 136 | 138 | 146 | 154 | 162 | 170 |
| **2250** | 128 | 128 | 128 | 135 | 138 | 144 | 152 | 160 | 168 |
| **2450** | 128 | 128 | 128 | 134 | 138 | 144 | 150 | 158 | 166 |
| **2900** | 128 | 128 | 128 | 133 | 138 | 144 | 148 | 156 | 164 |
| **3200** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **3500** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **3900** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **4200** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **4450** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **4900** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **5301** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |
| **6001** | 128 | 128 | 128 | 132 | 138 | 144 | 148 | 156 | 164 |

<a id="t213d"></a>
### 0x213D · 1D 17 byte · `fuel_warmup_load_weight`

- File offset 0x0A13D; read by function(s) 0x13AA00 at 0x13AB94
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Weight of the warm-up load enrichment 0x2089 vs coolant (E267); 0 when warm.
- Values (high): raw × 0.0078125 factor. 0x13AA00: (E266-128)*E267 >> 7 -> raw/128 weight, 128 = 1.0.
- Evidence: 0x13AA00 13ab94: lookup 0x213D step 0x5AC3 on E225 -> E267.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 175 | 153 | 130 | 108 | 90 | 75 | 55 | 40 | 26 | 13 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t214e"></a>
### 0x214E · 2D 20x9 byte · `fuel_fullload_enrich_map`

- File offset 0x0A14E; read by function(s) 0x13AA00 at 0x13AC16
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5ADB (b, 9 pts)
- What it is: Full-load enrichment E269 base (RPM x E26B), blended with the part-load value by E1E6; flat 32 (neutral) here.
- Values (high): raw × 0.015625 + 0.5 factor. 0x13AA00: E269 = raw + c2202 - 128 (E262 units); E262 = ((256-E1E6)*E268 + (E1E6+1)*E269)>>8; fuel x (32+E262)/32 so raw 32 = 1.0, 1/64 per count.
- Evidence: 0x13AA00 13ac16: lib_interp2d_u8(0x214E) with RPM row and axis 0x5ADB on E26B.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **750** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **848** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **1000** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **1200** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **1400** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **1600** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **1900** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **2100** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **2250** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **2450** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **2900** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **3200** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **3500** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **3900** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **4200** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **4450** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **4900** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **5301** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| **6001** | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t2202"></a>
### 0x2202 · 1D 17 byte · `fuel_fullload_enrich_clt`

- File offset 0x0A202; read by function(s) 0x13AA00 at 0x13AC28
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Full-load enrichment correction vs coolant (zoomed coolant axis), added to map 0x214E.
- Values (high): (raw − 128) × 0.015625 factor. 0x13AA00: E269 = c214E + raw - 128; 1 count = 1/64 of the enrichment factor (raw 128 = none).
- Row input: RL4 = clamp(2*E225 - 64, 0, 255) (coolant zoom, copy in fuel_dbg_fullload_clt_idx): degC = 0.3125*raw - 20; raw × 0.3125 − 20 degC
- Evidence: 0x13AA00 13ac28: lookup 0x2202 step 0x5AC3 on clamp(2*E225-64) (debug copy fuel_dbg_fullload_clt_idx).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 148 | 146 | 143 | 141 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t2213"></a>
### 0x2213 · 1D 17 byte · `fuel_chargetemp_wt_rpm`

- File offset 0x0A213; read by function(s) 0x13AA00 at 0x13ACC0
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: RPM part of the weight that pulls the charge temperature E2C6 from IAT toward coolant.
- Values (high): raw × 0.00390625 factor. 0x13AA00: if IAT < CLT: k = c2213(RPM) + cal 0x222D(20) - (c2224(MAP)-128)*E26C/128; charge temp E2C6 = IAT + (CLT-IAT)*k/256 (k < 0 -> IAT), else E2C6 = IAT. raw/256 = fraction of (CLT-IAT).
- Evidence: 0x13AA00 13acc0: lookup 0x2213 step 0x5AC3 on E169.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 105 | 50 | 30 | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2224"></a>
### 0x2224 · 1D 9 byte · `fuel_chargetemp_wt_map`

- File offset 0x0A224; read by function(s) 0x13AA00 at 0x13AC9E
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP-dependent reduction of the charge-temperature weight (weight -= (raw-128)/128 * MAP/256).
- Values (med): (raw − 128) × 0.0078125 factor. 0x13AA00: if IAT < CLT: k = c2213(RPM) + cal 0x222D(20) - (c2224(MAP)-128)*E26C/128; charge temp E2C6 = IAT + (CLT-IAT)*k/256 (k < 0 -> IAT), else E2C6 = IAT. The term (raw-128)/128 multiplies E26C/256 of the weight.
- Evidence: 0x13AA00 13ac9e: lookup 0x2224 step 0x5AC2 on E26C; ((v-0x80)*E26C)>>7 subtracted.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 78 | 143 | 173 | 173 | 168 | 168 | 163 | 158 |

<a id="t222e"></a>
### 0x222E · 1D 9 byte · `fuel_density_corr`

- File offset 0x0A22E; read by function(s) 0x13AA00 at 0x13AD10
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Charge-density fuel correction E263 vs charge temperature E2C6.
- Values (high): raw × 0.00390625 + 1 factor. 0x13A586: m2 = m1*(256 + E263)/256 -> factor 1 + raw/256 (153 cold = 1.60, 78 hot = 1.30).
- Row input: charge temperature E2C6 (IAT/coolant blend, same raw scale as E224/E225) (0xE2C6); raw × 0.625 − 40 degC
- Evidence: 0x13AA00 13ad10: lookup 0x222E step 0x5AC2 on E2C6 -> E263; 0x13A586 lib_mul_u16_q8_sat16(m1, E263 + 0x100).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 153 | 139 | 124 | 112 | 103 | 96 | 89 | 83 | 78 |

<a id="t223a"></a>
### 0x223A · 1D 9 byte · `sens_map_model_frac`

- File offset 0x0A23A; read by function(s) 0x13B164 at 0x13B39C
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP plausibility model: expected MAP as a fraction of barometric pressure versus the modeled manifold-vacuum index.
- Values (med): raw × 0.00390625 fraction of baro (E273 = raw x baro/256). 0x13B164: E273 = curve x (~E7F8 = baro in MAP-byte units) >> 8; |E26F sens_map_raw - E273| > cal 0x2238 counts toward MAP plausibility fault (dtc2 counter E653) when outside the load window. 250..3 (high to low MAP as vacuum rises).
- Row input: load_tps_map_idx = E42C / cal 0x2243 (71), E42C = cal 0x28B4 - predicted MAP word (0x131E9E); equidistant step 32 (0xE2C8); raw index
- Evidence: 0x13B164: load_vacuum_amt/sens_tps_map_div -> E2C8; lib_interp1d_u8_equidistant(0x223a,0x5ac2,..); *(~load_baro_inv)>>8 -> load_map_from_tps; lib_absdiff_u8(sens_map_raw,E273) > DAT_10a238

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 250 | 223 | 192 | 161 | 129 | 97 | 65 | 33 | 3 |

<a id="t225b"></a>
### 0x225B · 1D 9 byte · `sens_tps_fullload_curve`

- File offset 0x0A25B; read by function(s) 0x13B560 at 0x13B5EE
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Relative-throttle threshold for the full-load (WOT) flag vs RPM; above it (+hysteresis) FD4E.12 is set.
- Values (med): raw × 0.392157 %. 0x13B560: fuel_enrich_flags bit 12 set when E26E >= curve + cal hyst, cleared when E26E <= curve. E26E = TPS (0..255) - learned closed position; TPS % = raw·100/255.
- Row input: clamp(4·RPM/32 - 160) from E169 (0 below RPM/32 41) (0xE169); raw × 8 + 1280 rpm
- Evidence: 0x13B560: uVar4 = E169*4 - 0xA0 sat; interp1d_u8_equidistant(0x225B,0x5AC2,uVar4); compare with sens_tps_rel.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 124 | 132 | 136 | 144 | 145 | 145 | 148 | 152 | 153 |

<a id="t2267"></a>
### 0x2267 · 1D 9 byte · `load_baro_wot_offset`

- File offset 0x0A267; read by function(s) 0x13AE66 at 0x13AEC2
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Manifold-to-ambient pressure drop at wide-open throttle vs RPM, used to learn baro from MAP at WOT.
- Values (med): raw × 0.359375 kPa. 0x13AE66: when FD4E.4 (WOT flag FD4E.12 + delay + RPM window) E7F8 = ~E26C - curve, i.e. baro byte = MAP byte + raw. Not an idle offset.
- Row input: RPM zoom E16A (0xE16A); raw × 16 + 800 rpm
- Evidence: 0x13AE66: if (fuel_enrich_flags & 0x10) bVar5 = lib_sub_u8_floor0(~E26C, interp1d_u8_equidistant(0x2267,0x5AC2,E16A)); nv_write_u8_cs(0xE7F8,bVar5). FD4E.4 set only when FD4E.12 (0x13B560 WOT) and E278 = 0.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 2 | 3 | 4 | 4 | 5 | 6 |

<a id="t2271"></a>
### 0x2271 · 1D 9 byte · `sens_tps_subst_curve`

- File offset 0x0A271; read by function(s) 0x13B560 at 0x13B582
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Substitute relative throttle opening vs RPM/32 used when the TPS is faulty (FD90.12/.13).
- Values (med): raw × 0.392157 %. 0x13B560: E26E = curve when the TPS fault is confirmed; otherwise E26E = TPS - closed learn.
- Evidence: 0x13B560: sens_tps_rel = interp1d_u8_equidistant(0x2271,0x5AC2,E169).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 10 | 40 | 50 | 61 | 80 | 112 | 192 | 192 |

<a id="t227d"></a>
### 0x227D · 1D 9 byte · `diag_map_plaus_drop_limit`

- File offset 0x0A27D; read by function(s) 0x13AE66 at 0x13AF4E
- Rows: `0xe27b` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: MAP plausibility: maximum allowed MAP drop below the stored reference vs time since the reference (DTC 0x15).
- Values (med): raw × 0.359375 kPa. 0x13AE66: E27A = E279 - E26F (floor 0); DTC 0x15 when E27A > curve(E27B); reference E279 refreshed when E27B >= cal 0x2286 (30 s).
- Row input: seconds since MAP reference (E27B, +1 per 1 s in 0x13B486, job 7) (0xE27B); raw s
- Evidence: 0x13AE66: map_plaus_diff = sub_floor0(E279,E26F); bVar7 = interp1d_u8_equidistant(0x227D,0x5AC2,E27B); if bVar7 < diff dtc2_set_clear_fault(1,0x15). 0x13B486 (job7 1 s) E27B++ (sat 255).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 26 | 32 | 38 | 45 | 52 | 59 | 65 | 72 | 79 |

<a id="t228e"></a>
### 0x228E · 1D 9 byte · `idle_target_batt_curve`

- File offset 0x0A28E; read by function(s) 0x13B802 at 0x13B80E
- Rows: `0xe6c2` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Minimum idle speed target vs the slow battery-adaptation state (raises idle when the battery runs low).
- Values (high): raw × 16 rpm. 0x13B802 -> E27F; 0x12E35A takes E124 = max(..., E27F, ...) in rpm/16. 54..47 = 864..752 rpm.
- Row input: battery adaptation state E6C2 (0..255, falls while battery < cal 0x228B, 1 s steps) (0xE6C2); raw counts
- Evidence: 0x13B802: E27F = interp1d_u8_equidistant(0x228E,0x5AC2,E6C2); 0x12E35A: if (bVar9 < E27F) bVar9 = E27F; 0x13B6CC (job 7) updates E6C2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 53 | 52 | 51 | 50 | 49 | 48 | 47 | 47 |

<a id="t2297"></a>
### 0x2297 · 1D 9 byte · `inj_deadtime_batt`

- File offset 0x0A297; read by function(s) 0x13B64A at 0x13B65C
- Rows: computed in function (`(shr r14,#0x8)`); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Battery-voltage part of the injector dead time E27E.
- Values (high): raw × 0.008 ms. 0x1393E8: E51A = cal 0x2EB4 (133 = 0.532 ms) + 2*E27E, in 4 us counts -> 8 us per raw; added to every pulse in 0x139BA0.
- Row input: filtered battery E564 >> 8, E564 = filtered 4*(E56C - 0x4000) (0x13B730): V = 8 + raw/32 (0xE564); raw × 0.03125 + 8 V
- Evidence: 0x13B64A: lookup 0x2297 step 0x5AC2 on E564>>8 -> E27E; 0x1393E8 1393f2-139400.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 137 | 108 | 83 | 58 | 41 | 24 | 12 | 0 |

<a id="t22a0"></a>
### 0x22A0 · 1D 17 byte · `load_lowflag_thr_hi_curve`

- File offset 0x0A2A0; read by function(s) 0x13B818, 0x13B84E at 0x13B838, 0x13B870
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Upper MAP/baro ratio threshold vs RPM/32: ratio above it clears FD72.13 (selects normal flow gain 0x16AE); all 0.
- Values (med): raw × 0.00390625 ratio. 0x13B818/0x13B84E: ratio = E26C·256/(255-E7F8) (lib_div_u16_q8) = MAP/baro; FD72.13 cleared when ratio > curve, set when ratio < 0x22B1.
- Evidence: 0x13B84E: bVar3 = lib_div_u16_q8(E26C, 0xFF-E7F8); bVar4 = interp1d_u8_equidistant(0x22A0,0x5AC3,E169); if bVar4 < bVar3 FD72 &= ~0x2000.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22b1"></a>
### 0x22B1 · 1D 17 byte · `load_lowflag_thr_lo_curve`

- File offset 0x0A2B1; read by function(s) 0x13B84E at 0x13B888
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)
- What it is: Lower MAP/baro ratio threshold vs RPM/32: ratio below it sets FD72.13 (alt flow gain 0x16B7); all 0.
- Values (med): raw × 0.00390625 ratio. 0x13B84E: FD72.13 set when MAP/baro ratio < curve.
- Evidence: 0x13B84E: else interp(0x22B1,E169); if bVar3 < bVar4 FD72 |= 0x2000.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22cc"></a>
### 0x22CC · 1D 9 byte · `vss_plaus_load_curve`

- File offset 0x0A2CC; read by function(s) 0x13BC02 at 0x13BC9A
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: VSS plausibility: overrun MAP limit vs RPM/32; closed-throttle MAP below it with zero speed counts towards the VSS fault (all 0 = disabled).
- Values (med): raw × 0.359375 + 10 kPa. 0x13BC02 (128 ms): compares E26F + E7F8 (MAP relative to baro, 255 = ambient; kPa value is the sea-level equivalent) with the curve; E281 raw speed 0 -> counter E288 -> FD50.4.
- Evidence: 0x13BC02: bVar5 = add_u8_sat(E26F,E7F8); interp1d_u8_equidistant(0x22CC,0x5AC2,E169); if bVar5 < curve && vss_speed_raw == 0 vss_plaus_counter_inc(0xE288,...).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22e4"></a>
### 0x22E4 · 1D 9 byte · `vss_speed_ratelimit_curve`

- File offset 0x0A2E4; read by function(s) 0x13BD42 at 0x13BE6C
- Rows: `0xe281` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)
- What it is: Maximum change of the displayed/used vehicle speed E281 per 64 ms call vs speed.
- Values (med): raw km/h per 64ms. 0x13BD42 (from 0x13BA54, task 3, 64 ms): if |E281 - raw speed| > curve, E281 moves by curve toward raw; else E281 = raw.
- Evidence: 0x13BD42: bVar8 = interp1d_u8_equidistant(0x22E4,0x5AC2,E281); absdiff(E281, vss_speed_raw) > bVar8 -> E281 ± bVar8.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 7 | 5 | 2 | 2 | 1 | 1 | 1 | 1 |

<a id="t22fb"></a>
### 0x22FB · 2D 9x9 byte · `ign_altmode_request_map`

- File offset 0x0A2FB; read by function(s) 0x13C03E at 0x13C082
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2F2A (w, 9 pts)
- Columns: computed in function (`RL7`); axis prog 0x5ADB (b, 9 pts)
- All zeros in this calibration. Used by the probable knock function.
- What it is: Request index over RPM x MAP/baro for the dormant alt spark/fuel map switch 0x13C03E (cal 0x33E.0): request FD50.B when value > cal 0x22F7 (128), drop when < cal 0x22F8 (96). All 0.
- Values (med): raw counts. 0x13C03E: bVar6 = lib_interp2d_u8(0x22FB) compared with DAT_10a2f7 (enter, with FD20.D, coolant > cal 0x22F0, !FD50.0, battery > cal) and DAT_10a2f8 (leave). Dimensionless threshold index, no physical unit.
- Column input: E2CA ign_altmode_load = min(256*E26C/(255-E7F8), 255): MAP raw relative to ambient raw, 256 = ambient (same form as E2A3) (0xE2CA); raw × 0.390625 % of baro (raw ratio)
- Evidence: 0x13C03E: lib_sub_u8_floor0(0xff,E7F8); lib_div_u16_q8(sens_map, .) -> E2CA; lib_axis_search_u8_y(0x5adb,E2CA); lib_axis_search_u16_x(axis cal 0x2F2A, E43E); lib_interp2d_u8(0x22FB); 'DAT_10a2f7 < bVar6' / 'bVar6 < DAT_10a2f8'

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **512** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1024** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1536** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **2560** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **3584** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **4096** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **4608** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **5120** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2582"></a>
### 0x2582 · 2D 20x9 word · `lam_purge_flow_map`

- File offset 0x0A582; read by function(s) 0x1263AA at 0x12680E
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Word map RPM x load, 1470-63109, rising with both: air-flow / charge model candidate.
- What it is: Canister-purge flow request vs RPM and MAP (E318 lam_purge_flow_req), scaled by the valve ramp into the valve duty.
- Values (low): raw purge counts. 0x1263AA -> lam_purge_flow_req; 0x126B1A: E31C = req·ramp/(cal 0x37D<<8) (= req at ramp 64<<8), limited to cal 0x2580 - E328; duty E31A = (E31C + E328)·164/64. Valve-duty-equivalent units; whether E31A is a 16-bit duty fraction is not confirmed. Not an air-flow/charge model.
- Evidence: 0x1263AA: lib_axis_save_x; axis_search_u8_y(0x5ADB,E26C); lib_interp2d_u16(0x2582) -> lam_purge_flow_req; 0x126B1A lib_muldiv_u16_sat(req, ramp, 0x37D<<8); 0x1263AA muldiv(E31C+E328, 0xA4, 0x40) -> E31A.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 1470 | 1470 | 1504 | 1682 | 2573 | 2670 | 3075 | 4633 | 6191 |
| **750** | 1769 | 1769 | 1898 | 2289 | 3444 | 3847 | 4597 | 6353 | 8108 |
| **848** | 2023 | 2023 | 2292 | 2896 | 4315 | 5024 | 6120 | 7554 | 8988 |
| **1000** | 2154 | 2154 | 2450 | 3159 | 4675 | 5532 | 6684 | 8327 | 9970 |
| **1200** | 2295 | 2295 | 2773 | 3643 | 5376 | 6465 | 7973 | 9836 | 11701 |
| **1400** | 2526 | 2526 | 3110 | 4134 | 6097 | 7411 | 9354 | 11393 | 13434 |
| **1600** | 2855 | 2855 | 3464 | 4665 | 6900 | 8472 | 10673 | 13145 | 15620 |
| **1900** | 3427 | 3427 | 4056 | 5639 | 8215 | 10327 | 12903 | 16243 | 19583 |
| **2100** | 3676 | 3676 | 4609 | 6221 | 9122 | 11655 | 14602 | 18360 | 22117 |
| **2250** | 3828 | 3828 | 4848 | 6640 | 9820 | 12581 | 15841 | 19911 | 23980 |
| **2450** | 4051 | 4051 | 5160 | 7173 | 10650 | 13752 | 17340 | 21929 | 26518 |
| **2900** | 4745 | 4745 | 6019 | 8584 | 12779 | 16685 | 21230 | 28321 | 35412 |
| **3200** | 5124 | 5124 | 6646 | 9554 | 14271 | 18848 | 23773 | 32436 | 41098 |
| **3500** | 5725 | 5725 | 7591 | 10979 | 16547 | 21647 | 27381 | 36207 | 45032 |
| **3900** | 6712 | 6712 | 8774 | 12882 | 19033 | 24891 | 31403 | 41633 | 51862 |
| **4200** | 7247 | 7247 | 9533 | 14000 | 20868 | 27311 | 34362 | 45159 | 55955 |
| **4450** | 7659 | 7659 | 10136 | 14751 | 21964 | 28655 | 36365 | 47412 | 58458 |
| **4900** | 8280 | 8280 | 10948 | 15866 | 23825 | 31173 | 39543 | 50570 | 61597 |
| **5301** | 8509 | 8509 | 11165 | 16343 | 24842 | 32212 | 41165 | 52137 | 63109 |
| **6001** | 8797 | 8797 | 11395 | 16451 | 25351 | 32731 | 41796 | 53314 | 64830 |

<a id="t27b8"></a>
### 0x27B8 · 1D 9 word · `idle_ff_fallback_curve`

- File offset 0x0A7B8; read by function(s) 0x12E2C0 at 0x12E334
- Rows: computed in function (`RL4`); axis prog 0x5ADB (b, 9 pts)
- What it is: Fallback idle-air command vs RPM when FD24.12 is set (all 0).
- Values (med): raw × 0.00292969 steps. 0x12E2C0: E3A4 = curve directly (idle-air counts); stepper steps = counts·cal 0x2F86(192)/65536 (0x119034).
- Row input: clamp(2·(RPM/32 - 50)) from E169 (0xE123); raw × 16 + 1600 rpm
- Evidence: 0x12E2C0: E123 = sat((sub_floor0(E169,0x32))*2); lib_axis_search_u8_x(0x5ADB,E123); lib_interp1d_u16(0x27B8) -> E3A4.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t27e2"></a>
### 0x27E2 · 1D 9 word · `knk_diag_noise_curve`

- File offset 0x0A7E2; read by function(s) 0x12F738 at 0x12F816
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)
- What it is: Knock sensor diagnosis: minimum knock-integrator noise deviation vs RPM/32 (below it the noise-low flag counts).
- Values (med): raw A/D counts. 0x12F738: E3D2 = |F906 - filtered F906|; if curve >= E3D2 FD2E.6 path (no-noise) else ok counter. F906 is the ch2 injected A/D result (10-bit, 4.89 mV/count if the channel bits are clear; not verified).
- Evidence: 0x12F738: lib_axis_search_u8_x(0x5ADB,E169); uVar10 = lib_interp1d_u16(0x27E2); compare with knk_noise_dev E3D2.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 12 | 14 | 19 | 7 | 0 | 0 |

<a id="t27f4"></a>
### 0x27F4 · 1D 9 word · `lam_cl_delay_clt`

- File offset 0x0A7F4; read by function(s) 0x130026 at 0x130120
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Closed-loop lambda start delay vs coolant at entry (E3E4).
- Values (med): raw × 0.512 s. 0x130026 state 0: E3E4 = curve; 0x1305D0 (job 6, 512 ms) decrements E3E4 while off idle (or option). 1367..94 = 700..48 s.
- Evidence: 0x130026: lib_axis_search_u8_x(0x5ADB,E225); lib_interp1d_u16(0x27F4) -> lam_cl_wait; 0x1305D0 sub_u16_floor0(E3E4,1), caller 0x138A42 job 6.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1367 | 1172 | 586 | 117 | 98 | 94 | 94 | 94 | 94 |

<a id="t2812"></a>
### 0x2812 · 1D 17 word · `lam_int_window_lo`

- File offset 0x0A812; read by function(s) 0x130E64 at 0x130EC6
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Lambda integrator boost window start vs coolant-at-start, in closed-loop TDC events (all 0xFFFF = never).
- Values (med): raw TDC events. 0x130E64: boost (cal 0x15AC/0x15AD) only while curve < E3F0 <= curve 0x2834; E3F0 +1 per 180° crank in 0x1304AE (task 15) while in closed loop.
- Evidence: 0x130E64: lib_axis_search_u8_noint(0x5AE5,E1E3); lib_table_u16_at_index(0x2812) < E3F0; 0x1304AE E3F0++ (cap cal 0x2810), caller 0x13866A.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2834"></a>
### 0x2834 · 1D 17 word · `lam_int_window_hi`

- File offset 0x0A834; read by function(s) 0x130E64 at 0x130EDC
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Lambda integrator boost window end vs coolant-at-start, in closed-loop TDC events (all 0).
- Values (med): raw TDC events. 0x130E64: see 0x2812.
- Evidence: 0x130E64: E3F0 <= lib_table_u16_at_index(0x2834).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2862"></a>
### 0x2862 · 1D 9 word · `lam_rear_delay_clt_curve`

- File offset 0x0A862; read by function(s) 0x12FD5A at 0x12FD7C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Downstream (rear) O2 trim start delay vs coolant, in TDC events off idle.
- Values (med): raw TDC events. 0x12FD5A: E3F8 = curve (capped by cal when FD74.3); 0x12FCEC (task 15, every 180° crank) decrements it when not closed-throttle and running. 65000..6000 events.
- Evidence: 0x12FD5A: lib_axis_search_u8_x(0x5ADB,E225); lib_interp1d_u16(0x2862) -> E3F8; 0x12FCEC E3F8-- (caller 0x13866A).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65000 | 33000 | 13000 | 6000 | 6000 | 6000 | 6000 | 6000 | 6000 |

<a id="t288c"></a>
### 0x288C · 1D 9 word · `lam_heater2_delay`

- File offset 0x0A88C; read by function(s) 0x1315AC at 0x131840
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Downstream O2 heater (heater 2) switch-on delay vs coolant, in TDC events off idle.
- Values (med): raw TDC events. 0x1315AC: E410 = curve at start; 0x131940 (task 15, per 180°) decrements it when not closed-throttle and running; heater 2 allowed when E410 = 0. 60000..4500 events.
- Evidence: 0x1315AC: lib_axis_search_u8_x(0x5ADB,E225); lib_interp1d_u16(0x288C) -> E410; 0x131940 E410-- .

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60000 | 30000 | 11500 | 4500 | 4500 | 4500 | 4500 | 4500 | 4500 |

<a id="t28b6"></a>
### 0x28B6 · 1D 17 word · `load_throttle_area`

- File offset 0x0A8B6; read by function(s) 0x131BB6 at 0x131BD0
- Rows: Idle-related target (byte) `0xe26e`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Effective throttle-plate flow area vs relative throttle opening (air model).
- Values (med): raw area counts. 0x131BB6: E436 = curve(E26E) + curve 0x28D8(idle valve)>>4; air flow = mul_q12(E440 180° period, E436)·gain(RPM)/256 -> E434. Internal area units, no physical unit.
- Row input: relative throttle E26E (TPS - closed learn) (0xE26E); raw × 0.392157 %
- Evidence: 0x131BB6: lib_axis_search_u8_x(0x5AE5,E26E); lib_interp1d_u16(0x28B6); lib_add_u16_sat(., c28D8>>4) -> load_flow_area; lib_mul_u16_q12_sat(E440, area).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 512 | 2560 | 5888 | 9984 | 15360 | 22528 | 30976 | 39680 | 49152 | 58112 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t28d8"></a>
### 0x28D8 · 1D 9 word · `load_iac_area`

- File offset 0x0A8D8; read by function(s) 0x131BB6 at 0x131BE8
- Rows: computed in function (`(shr r13,#0x8)`); axis prog 0x5ADB (b, 9 pts)
- What it is: Idle-air stepper bypass flow area vs stepper command (added >>4 to the throttle area).
- Values (med): raw × 0.0625 area counts. 0x131BB6: added as raw>>4 to the throttle area 0x28B6 (internal area units).
- Row input: idle stepper command E38C high byte; steps = raw·256·192/65536 (0xE38C); raw × 0.75 steps
- Evidence: 0x131BB6: lib_axis_search_u8_x(0x5ADB, E38C>>8); lib_interp1d_u16(0x28D8); >>4. 0x119034: steps F6D8 = F874·0xC0/65536, F874 = E38C (0x12CED8).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 20480 | 37120 | 55552 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t296c"></a>
### 0x296C · 1D 17 word · `diag_mon_a_lam_drop_max`

- File offset 0x0A96C; read by function(s) 0x135188 at 0x135362
- Rows: Air charge snapshot (byte) `0xe1bb`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Monitor A (report id 0x21): maximum allowed fall of the mean lambda factor between the two snapshots taken around the forced FD1E.9 test mode, versus air charge.
- Values (med): raw × 3.05176e-05 lambda factor delta (raw/32768). 0x135188 state 0x40: fault 0x21 (FD78.12) if E4A8 - E4AA > curve 0x296C(E1BB) (E4A8 = lam_factor_mean E3D8 at state 0x30 entry, E4AA at state 0x40 entry). Constant 65535 = check disabled. Physical identity of monitor A open.
- Evidence: 0x135188: lib_axis_search_u8_x(0x5ae5,E1BB); lib_interp1d_u16(0x296c); diag_mon_a_ctr0 - diag_mon_a_ctr1 <= uVar12 else dtc_report_fault(1,0x21)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t298e"></a>
### 0x298E · 1D 17 word · `diag_mon_a_lam_rise_max`

- File offset 0x0A98E; read by function(s) 0x135188 at 0x135378
- Rows: Air charge snapshot (byte) `0xe1bb`; axis prog 0x5AE5 (b, 17 pts)
- What it is: Monitor A (report id 0x21): maximum allowed rise of the mean lambda factor between the two snapshots, versus air charge.
- Values (med): raw × 3.05176e-05 lambda factor delta (raw/32768). 0x135188 state 0x40: fault 0x21 if E4AA - E4A8 > curve 0x298E(E1BB). Constant 65535 = check disabled.
- Evidence: 0x135188: lib_interp1d_u16(0x298e); if (ctr0 < ctr1 && uVar13 < ctr1-ctr0) -> fault 0x21

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t29e6"></a>
### 0x29E6 · 2D 17x13 word · `diag_misfire_accel_thr`

- File offset 0x0A9E6; read by function(s) 0x1365E6 at 0x13666A
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AE5 (b, 17 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)
- What it is: Misfire detection threshold E4D2 for crank-acceleration drop versus rpm and MAP (manual-gearbox / normal map).
- Values (med): no physical unit established. 0x1365E6: E4D2 = map 0x29E6 (rows E1CE axis 0x5AE5, columns F76D axis 0x1AEB); 0x135C52 flags a misfire when (E4C0 - E32A) > E4D2 x cal 0x1AE7/256, or the E4C4/E4C0 history tests with cal 0x1AE8/0x1AE9 below cal 0x29DA rpm. Same units as crank_accel_a E32A (scaling not decoded). Used unless cal 0x033E.3 (auto gearbox) is set with FD24.7 clear.
- Row input: diag_mon_d_idx_hi = sat((E43A rpm - 600) * 16) >> 8 (0xE1CE); raw × 16 + 600 rpm
- Column input: MAP raw/4 snapshot map_div4_2 (10-bit ADC >> 2), same transfer as E26C (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x1365E6: lib_axis_search_u8_x(0x5ae5,E1CE); lib_axis_search_u8_y(0x1aeb,F76D); lib_interp2d_u16(0x29e6) -> E4D2; 0x135C52 uses E4D2*DAT_109ae7>>8

| ↓ / → | 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 22 | 15 | 38 | 162 | 179 | 198 | 210 | 260 | 270 | 240 | 280 | 550 | 800 |
| **16** | 22 | 26 | 45 | 161 | 169 | 195 | 210 | 260 | 270 | 252 | 314 | 582 | 800 |
| **32** | 30 | 38 | 58 | 140 | 150 | 175 | 202 | 243 | 280 | 310 | 395 | 574 | 800 |
| **48** | 26 | 43 | 63 | 150 | 150 | 184 | 205 | 253 | 279 | 297 | 391 | 598 | 800 |
| **64** | 28 | 69 | 102 | 155 | 172 | 192 | 211 | 242 | 285 | 322 | 391 | 590 | 800 |
| **80** | 22 | 58 | 104 | 162 | 166 | 198 | 219 | 245 | 273 | 324 | 410 | 584 | 811 |
| **96** | 54 | 88 | 130 | 178 | 191 | 209 | 229 | 258 | 279 | 310 | 396 | 591 | 777 |
| **112** | 54 | 88 | 123 | 187 | 208 | 232 | 252 | 284 | 312 | 348 | 438 | 642 | 838 |
| **128** | 42 | 78 | 137 | 182 | 245 | 263 | 295 | 340 | 346 | 386 | 600 | 805 | 958 |
| **144** | 44 | 69 | 112 | 180 | 225 | 266 | 296 | 334 | 379 | 423 | 522 | 745 | 958 |
| **160** | 52 | 80 | 134 | 193 | 239 | 254 | 291 | 330 | 389 | 409 | 511 | 725 | 989 |
| **176** | 56 | 98 | 160 | 194 | 233 | 268 | 296 | 336 | 378 | 429 | 510 | 728 | 1017 |
| **192** | 51 | 100 | 166 | 214 | 250 | 282 | 319 | 361 | 391 | 443 | 527 | 750 | 1017 |
| **208** | 72 | 147 | 199 | 224 | 282 | 306 | 326 | 386 | 421 | 473 | 581 | 952 | 1085 |
| **224** | 96 | 146 | 190 | 235 | 281 | 316 | 343 | 385 | 440 | 469 | 580 | 1020 | 1060 |
| **240** | 104 | 154 | 198 | 243 | 273 | 335 | 359 | 397 | 459 | 490 | 618 | 856 | 1060 |
| **255** | 80 | 119 | 173 | 230 | 263 | 299 | 338 | 394 | 426 | 509 | 593 | 845 | 1076 |

<a id="t2ba0"></a>
### 0x2BA0 · 2D 17x13 word · `diag_misfire_accel_thr_atgbx`

- File offset 0x0ABA0; read by function(s) 0x1365E6 at 0x136690
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AE5 (b, 17 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AF9 (b, 13 pts)
- What it is: Misfire detection threshold E4D2 variant used with the automatic-gearbox option (cal 0x033E.3 = 1 and FD24.7 clear).
- Values (med): no physical unit established. 0x1365E6: alternative to 0x29E6 (column axis 0x1AF9 over F76D). cal 0x033E.3 = 0 in E2 and the car, so unused. Constant 0. Units as E32A.
- Row input: diag_mon_d_idx_hi = sat((E43A rpm - 600) * 16) >> 8 (0xE1CE); raw × 16 + 600 rpm
- Column input: MAP raw/4 snapshot map_div4_2 (10-bit ADC >> 2), same transfer as E26C (0xF76D); raw × 0.359375 + 10 kPa
- Evidence: 0x1365E6: if ((ign_altmode_enable & 8) && !(FD24 & 0x80)) lib_interp2d_u16(0x2ba0) -> E4D2; FIRMWARE §9.4: 0x033E bit 3 = auto gearbox

| ↓ / → | 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **16** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **32** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **48** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **64** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **80** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **96** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **112** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **128** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **144** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **160** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **176** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **192** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **208** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **224** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **240** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **255** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d68"></a>
### 0x2D68 · 1D 17 word · `start_phase2_end`

- File offset 0x0AD68; read by function(s) 0x136F84 at 0x13701A
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)
- What it is: End of after-start phase 0x20 (FD46.3): elapsed TDC count versus rescaled coolant-at-start.
- Values (med): raw TDC events since start (E4E2). 0x136F84 (128 ms job): elapsed count E4E2 (+1 per TDC, 0x136CE0) is compared with five curves in order 0x2DF0, 0x2D68, 0x2D8A, 0x2DAC, 0x2DCE; the first one still above E4E2 sets the start phase E1E8 0x10/0x20/0x30/0x40/0x50 (FD46.5/.3/.4/.1/.2), past all -> 0x60 (done). Phase 0x40 also needs lambda loop FD6E.7. The phase selects after-start idle-air, idle-target and spark terms (0x137110/0x13738A/0x1372E0) and the after-start weight E1E5. E2: 9000 for E2BF 112..160 (15..30 degC at start), else 0.
- Row input: coolant at start rescaled clamp(2*E1E3 - 64) (0xE2BF); raw × 0.3125 − 20 degC
- Evidence: 0x136F84: lib_axis_search_u8_noint(0x5ae5,..); lib_table_u16_at_index(0x2d68) -> class 0x20, FD46|8

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 9000 | 9000 | 9000 | 9000 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d8a"></a>
### 0x2D8A · 1D 17 word · `start_phase3_end`

- File offset 0x0AD8A; read by function(s) 0x136F84 at 0x137044
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)
- What it is: End of after-start phase 0x30 (FD46.4): elapsed TDC count versus rescaled coolant-at-start.
- Values (med): raw TDC events since start (E4E2). 0x136F84 (128 ms job): elapsed count E4E2 (+1 per TDC, 0x136CE0) is compared with five curves in order 0x2DF0, 0x2D68, 0x2D8A, 0x2DAC, 0x2DCE; the first one still above E4E2 sets the start phase E1E8 0x10/0x20/0x30/0x40/0x50 (FD46.5/.3/.4/.1/.2), past all -> 0x60 (done). Phase 0x40 also needs lambda loop FD6E.7. The phase selects after-start idle-air, idle-target and spark terms (0x137110/0x13738A/0x1372E0) and the after-start weight E1E5. All 0 in E2.
- Row input: coolant at start rescaled clamp(2*E1E3 - 64) (0xE2BF); raw × 0.3125 − 20 degC
- Evidence: 0x136F84: lib_axis_search_u8_noint(0x5ae5,..); lib_table_u16_at_index(0x2d8a) -> class 0x30, FD46|0x10

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2dac"></a>
### 0x2DAC · 1D 17 word · `start_phase4_end`

- File offset 0x0ADAC; read by function(s) 0x136F84 at 0x13706E
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)
- What it is: End of after-start phase 0x40 (FD46.1; needs lambda loop FD6E.7, sets FD46.0 inside an rpm/MAP window): elapsed TDC count versus rescaled coolant-at-start.
- Values (med): raw TDC events since start (E4E2). 0x136F84 (128 ms job): elapsed count E4E2 (+1 per TDC, 0x136CE0) is compared with five curves in order 0x2DF0, 0x2D68, 0x2D8A, 0x2DAC, 0x2DCE; the first one still above E4E2 sets the start phase E1E8 0x10/0x20/0x30/0x40/0x50 (FD46.5/.3/.4/.1/.2), past all -> 0x60 (done). Phase 0x40 also needs lambda loop FD6E.7. The phase selects after-start idle-air, idle-target and spark terms (0x137110/0x13738A/0x1372E0) and the after-start weight E1E5. All 0 in E2.
- Row input: coolant at start rescaled clamp(2*E1E3 - 64) (0xE2BF); raw × 0.3125 − 20 degC
- Evidence: 0x136F84: lib_axis_search_u8_noint(0x5ae5,..); lib_table_u16_at_index(0x2dac) -> class 0x40 if immo_status_word.7, FD46|2

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2dce"></a>
### 0x2DCE · 1D 17 word · `start_phase5_end`

- File offset 0x0ADCE; read by function(s) 0x136F84 at 0x1370C6
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)
- What it is: End of after-start phase 0x50 (FD46.2): elapsed TDC count versus coolant at start (not rescaled).
- Values (med): raw TDC events since start (E4E2). 0x136F84 (128 ms job): elapsed count E4E2 (+1 per TDC, 0x136CE0) is compared with five curves in order 0x2DF0, 0x2D68, 0x2D8A, 0x2DAC, 0x2DCE; the first one still above E4E2 sets the start phase E1E8 0x10/0x20/0x30/0x40/0x50 (FD46.5/.3/.4/.1/.2), past all -> 0x60 (done). Phase 0x40 also needs lambda loop FD6E.7. The phase selects after-start idle-air, idle-target and spark terms (0x137110/0x13738A/0x1372E0) and the after-start weight E1E5. All 0 in E2.
- Evidence: 0x136F84: lib_axis_search_u8_noint(0x5ae5,sens_coolant_at_start); lib_table_u16_at_index(0x2dce) -> class 0x50 FD46|4 else 0x60

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2df0"></a>
### 0x2DF0 · 1D 17 word · `start_phase1_end`

- File offset 0x0ADF0; read by function(s) 0x136F84 at 0x136FEE
- Rows: computed in function (`RL4`); axis prog 0x5AE5 (b, 17 pts)
- What it is: End of after-start phase 0x10 (FD46.5): elapsed TDC count versus rescaled coolant-at-start.
- Values (med): raw TDC events since start (E4E2). 0x136F84 (128 ms job): elapsed count E4E2 (+1 per TDC, 0x136CE0) is compared with five curves in order 0x2DF0, 0x2D68, 0x2D8A, 0x2DAC, 0x2DCE; the first one still above E4E2 sets the start phase E1E8 0x10/0x20/0x30/0x40/0x50 (FD46.5/.3/.4/.1/.2), past all -> 0x60 (done). Phase 0x40 also needs lambda loop FD6E.7. The phase selects after-start idle-air, idle-target and spark terms (0x137110/0x13738A/0x1372E0) and the after-start weight E1E5. All 0 in E2: phase 0x10 skipped.
- Row input: coolant at start rescaled clamp(2*E1E3 - 64) (0xE2BF); raw × 0.3125 − 20 degC
- Evidence: 0x136F84: lib_axis_search_u8_noint(0x5ae5,..); lib_table_u16_at_index(0x2df0) vs fuel_start_time_ctr -> class 0x10

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2e68"></a>
### 0x2E68 · 1D 33 word · `sens_coolant_curve`

- File offset 0x0AE68; read by function(s) desc6048 at 0x138CED
- Rows: A/D raw 0xF98C (10-bit) `[0xf98c]`; axis cal 0x2E24 (w, 33 pts)
- Coolant thermistor curve: A/D counts (axis 0x2E24) -> 16-bit temperature value.
- What it is: Coolant thermistor linearisation: inverted A/D -> 16-bit temperature value (E225 = (out-4800)/200).
- Values (med): raw × 0.003125 − 55 °C. 0x138CD6: E225 = (out - 0x12C0)/200 and E22B = (out - 0x12C0)/320; with E225 °C = 0.625·raw - 40 this gives °C = out/320 - 55 (0 = -55 °C, 65535 = 149.8 °C).
- Row input: 1023 - coolant A/D F98C (descriptor 0x6048 flag bit 0 inverts, gain 16>>4 = 1, offset 0) (0xF98C); raw × -0.00488759 + 5 V
- Evidence: 0x138CD6: adc_convert_desc(0x6048, F98C & 0x3FF); 0x12B13A: flags 03 -> 1*0x3FF - adc; gain prog 0x6046 = 16, >>4; curve 0x2E68 on axis 0x2E24; sub_floor0(out,0x12C0)/200 -> E225.

| 5 | 12 | 16 | 21 | 28 | 37 | 49 | 64 | 84 | 110 | 145 | 188 | 249 | 336 | 574 | 657 | 721 | 772 | 813 | 846 | 873 | 896 | 916 | 931 | 944 | 955 | 964 | 972 | 979 | 985 | 990 | 994 | 995 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2816 | 4044 | 5320 | 6691 | 8142 | 9613 | 11148 | 12733 | 14469 | 16317 | 18261 | 20543 | 23414 | 30533 | 33331 | 35738 | 38017 | 40114 | 42144 | 44066 | 46067 | 48062 | 49894 | 51722 | 53608 | 55376 | 57278 | 59197 | 61198 | 63122 | 64977 | 65535 |

<a id="t2ecc"></a>
### 0x2ECC · 1D 9 word · `fuel_film_deadband_crank`

- File offset 0x0AECC; read by function(s) 0x13A586 at 0x13A684
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Wall-film deadband E556 vs coolant used during the after-crank window E02C with closed throttle.
- Values (med): raw E54C fuel units. 0x13A586: deadband E556 on |E552 - E550| (film target vs film, both in E54C base-fuel units); transient fuel E54E only when the gap exceeds it, and E54E uses the gap minus the deadband. E54C/E550/E552 share one unit; 1 unit ~ 1.684 x 4 us = 6.7 us of injector time at lambda factor 1.0, E0B2=255, E262=32, neutral adaptives (E520 = 1.684*E54C, 0x139670).
- Evidence: 0x13A586 13a684: axis 0x5ADB on E225, lib_interp1d_u16(0x2ECC) -> E556.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 216 | 192 | 84 | 70 | 56 | 39 | 21 | 21 | 21 |

<a id="t2ede"></a>
### 0x2EDE · 1D 9 word · `fuel_film_deadband_up`

- File offset 0x0AEDE; read by function(s) 0x13A586 at 0x13A6A8
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Wall-film deadband E556 vs coolant while the film grows (E552 > E550).
- Values (med): raw E54C fuel units. 0x13A586: deadband E556 on |E552 - E550| (film target vs film, both in E54C base-fuel units); transient fuel E54E only when the gap exceeds it, and E54E uses the gap minus the deadband. E54C/E550/E552 share one unit; 1 unit ~ 1.684 x 4 us = 6.7 us of injector time at lambda factor 1.0, E0B2=255, E262=32, neutral adaptives (E520 = 1.684*E54C, 0x139670).
- Evidence: 0x13A586 13a6a8: lib_interp1d_u16(0x2EDE) -> E556.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 42 | 35 | 25 | 23 | 10 | 10 | 10 |

<a id="t2ef0"></a>
### 0x2EF0 · 1D 9 word · `fuel_film_deadband_down`

- File offset 0x0AEF0; read by function(s) 0x13A586 at 0x13A6C2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Wall-film deadband E556 vs coolant while the film shrinks or is steady (E552 <= E550).
- Values (med): raw E54C fuel units. 0x13A586: deadband E556 on |E552 - E550| (film target vs film, both in E54C base-fuel units); transient fuel E54E only when the gap exceeds it, and E54E uses the gap minus the deadband. E54C/E550/E552 share one unit; 1 unit ~ 1.684 x 4 us = 6.7 us of injector time at lambda factor 1.0, E0B2=255, E262=32, neutral adaptives (E520 = 1.684*E54C, 0x139670).
- Evidence: 0x13A586 13a6c2: lib_interp1d_u16(0x2EF0) -> E556.

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 40 | 30 | 22 | 15 | 10 | 10 | 10 |

<a id="t2f02"></a>
### 0x2F02 · 1D 9 word · `fuel_film_tipin_thresh_2`

- File offset 0x0AF02; read by function(s) 0x13A2B8 at 0x13A480
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)
- What it is: Film-gap threshold vs coolant above which a large tip-in is flagged (FD4C.15), enabling the extra gain 0x1FFD.
- Values (med): raw E54C fuel units. 0x13A2B8: |E552 - E550| > curve and tip-in timer > cal threshold -> FD4C.15. E54C/E550/E552 share one unit; 1 unit ~ 1.684 x 4 us = 6.7 us of injector time at lambda factor 1.0, E0B2=255, E262=32, neutral adaptives (E520 = 1.684*E54C, 0x139670).
- Evidence: 0x13A2B8 13a480: axis 0x5ADB on E225, lib_interp1d_u16(0x2F02), cmp with lib_absdiff_u16(E552,E550).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 300 | 300 | 300 | 600 | 600 | 600 | 600 | 600 | 600 |

<a id="t2f40"></a>
### 0x2F40 · 1D 17 word · `vss_rough_road_var_thr`

- File offset 0x0AF40; read by function(s) 0x13C328 at 0x13C494
- Rows: computed in function (`RL6`); axis prog 0x5AE5 (b, 17 pts)
- What it is: Rough-road detection: threshold of the filtered relative period variation of the auxiliary speed signal versus vehicle speed; above it FD50.12 is set (blocks the misfire monitor).
- Values (med): raw × 0.00152588 % period variation (raw/65536 x 100). 0x13C328: E584 = |T - T_prev| x 65536 / T_prev, E586 = lerp(E586, E584, cal 0x2357); FD50.12 set when vss_speed > cal threshold and E586 > curve 0x2F40, held by timer; 0x1363D6 requires FD50.12 clear to enable misfire monitoring. Constant 0 in E2.
- Row input: vss_aux_speed_index = clamp(3 x E281 - 30), axis 0x5AE5 (0xE2CB); raw × 0.333333 + 10 km/h
- Evidence: 0x13C328 asm 0x13C414-0x13C446: absdiff, mul 0x10000, div by E582 -> E584, lerp cal 0x2357 -> E586; lib_interp1d_u16(0x2f40) vs E586 -> FD50|0x1000; 0x1363D6 (DAT_00fd50 & 0x1000)==0

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t5fa0"></a>
### prog 0x5FA0 · 1D 33 word · `sens_iat_curve_a`

- File offset 0x11FA0; read by function(s) desc5fe2 at 0x138C2B
- Rows: A/D raw 0xF982 (word) `[0xf982]`; axis prog 0x5AFE (w, 33 pts)
- Air-temperature thermistor curve (program flash 0x11FA0, not in the calibration).
- What it is: IAT thermistor linearisation curve A (descriptor 0x5FE2, used when cal 0x0340 bit 1 = 0).
- Values (high): raw × 0.003125 − 55 degC. 0x138BF4: E227 = (curve - 4800) / 200 (clamped 0..255), then E224 with degC = 0.625 x raw - 40, i.e. degC = 0.003125 x value - 55. Limits cal 0x2E1C/0x2E1E on the curve output. Not used on the car: cal 0x0340 = 0x02 in E2 and the car selects 0x5FF4.
- Row input: desc 0x5FE2: v = (1023 - ADC F982 - 11) x 131 x 8 / 16 (0..65535), word axis 0x5AFE step 2048 (33 pts); pin V = 4.946 - v x 7.46e-5 (0xF982); raw × -7.462e-05 + 4.946 V at pin
- Evidence: 0x138BF4: adc_convert_desc(0x5fe2 or 0x6036 by cfg_opt_0340&2); lib_sub_u16_floor0(result,0x12c0)/200 -> sens_iat_conv; desc 0x5FE2 bytes 1e2e 1c2e 9f5f 9e5f 01 08 03 01 a05f fe5a, prog 0x5F9E=0x83, 0x5F9F=0x0B

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 6097 | 9061 | 11123 | 12757 | 14123 | 15328 | 16421 | 17432 | 18384 | 19295 | 20173 | 21030 | 21873 | 22710 | 23546 | 24388 | 25244 | 26119 | 27021 | 27959 | 28944 | 29988 | 31107 | 32324 | 33669 | 35218 | 37012 | 39167 | 41898 | 45654 | 51751 | 65535 |

<a id="t5ff4"></a>
### prog 0x5FF4 · 1D 33 word · `sens_iat_curve_b`

- File offset 0x11FF4; read by function(s) desc6036 at 0x138C13
- Rows: A/D raw 0xF982 (word) `[0xf982]`; axis prog 0x5AFE (w, 33 pts)
- Air-temperature thermistor curve, variant (program flash 0x11FF4).
- What it is: IAT thermistor linearisation curve B (descriptor 0x6036, cal 0x0340 bit 1 = 1): the curve the car uses.
- Values (high): raw × 0.003125 − 55 degC. 0x138BF4: same conversion as 0x5FA0: E227 = (curve - 4800)/200 -> degC = 0.003125 x value - 55. Active in E2 and the car (cal 0x0340 = 0x02).
- Row input: desc 0x6036: v = (1023 - ADC F982 - 22) x 133 x 8 / 16 (0..65535), word axis 0x5AFE step 2048 (33 pts); pin V = 4.893 - v x 7.35e-5 (0xF982); raw × -7.35e-05 + 4.893 V at pin
- Evidence: 0x138BF4: adc_convert_desc(0x6036,..) when cfg_opt_0340 & 2; desc 0x6036 bytes 1e2e 1c2e f35f f25f 01 08 03 01 f45f fe5a, prog 0x5FF2=0x85, 0x5FF3=0x16

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 3924 | 6306 | 8100 | 9714 | 11118 | 12352 | 13491 | 14552 | 15550 | 16512 | 17448 | 18351 | 19247 | 20142 | 21035 | 21934 | 22852 | 23797 | 24762 | 25773 | 26839 | 27963 | 29174 | 30494 | 31951 | 33599 | 35504 | 37790 | 40674 | 44617 | 50890 | 65535 |

