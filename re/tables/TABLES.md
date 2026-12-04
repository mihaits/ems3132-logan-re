# EMS3132 K7M (S110140011A, 8200488276) calibration tables

Extracted 4 Dec 2026 from the free stock full flash `firmware/extracted/logan16_S110140011A_E2_full.bin` (Logan 1.6 8V, E2, with A/C). Every table here was found by following the code that reads it, not by pattern guessing. **266 tables** (45 maps, 221 curves) and **1388 scalar constants**.

Addresses are E2-specific. The E3/E4 calibrations are laid out differently, and the car's own read must be re-extracted with the same scripts before anything is changed.

## Files

| File | Content |
| --- | --- |
| `TABLES.md` | This document |
| `csv/<addr>.csv` | One table per file, axes in the first row/column (RPM axes converted to rpm) |
| `scalars.csv` | Every scalar constant the code reads directly, with value and the functions using it |
| `e2_tables.json` | Machine-readable: all tables, axes, inputs, call sites |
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

**Superseded (see re/subsys/ignition.md):** 0x126F76 only computes the *base* advance. The final per-cylinder advance is built in 0x12B8B4/0x12BAA0, and 0x12B954-0x12B969 is a dead fixed-advance override. 0xE0BE / maps 0x086F, 0x0923 are the VE (fuel) factor, not ignition. FD50.8/.9 are a staged alternate-map switch (disabled), not knock. FD50.0 is a gear-dependent map switch driven by P2.5 and the RPM/speed ratio 0xE282.

## Table index

| Cal addr | File offset | Type | Size | Cell | Rows (input) | Columns (input) | Group | Notes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [0x02EE](#t02ee) | 0x082EE | 1D | 9 | byte | computed in function (`RL6`) |  | `obd_pid04_baro_curve` (low) |  |
| [0x02F7](#t02f7) | 0x082F7 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `obd_pid04_load_divisor` (low) |  |
| [0x032B](#t032b) | 0x0832B | 1D | 9 | byte | computed in function (`RL7`) |  | `crank_phase_dmap_curve` (med) |  |
| [0x037F](#t037f) | 0x0837F | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_purge_ramp_rpm` (med) |  |
| [0x039C](#t039c) | 0x0839C | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map` (high) | Base spark advance, flags FD50.8=0 / FD26.6=0 (the normal case). |
| [0x0450](#t0450) | 0x08450 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_alt` (high) | Base spark advance, FD50.8=1 / FD26.6=0. Constant 63 everywhere (placeholder). |
| [0x0504](#t0504) | 0x08504 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_fd26` (high) | Base spark advance, FD50.8=0 / FD26.6=1. |
| [0x05B8](#t05b8) | 0x085B8 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_alt_fd26` (high) | Base spark advance, FD50.8=1 (knock flagged) / FD26.6=1. |
| [0x066C](#t066c) | 0x0866C | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `ign_rpm_add_curve` (high) | Additive spark correction over RPM, when FD6C.6 && FD2E.B && !FD50.0. |
| [0x0680](#t0680) | 0x08680 | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map` (med) | Signed spark correction (value-128), RPM-zoom 0xE16A x scaled load; used when coolant-at-start > cal 0x345 (0 here, so practically always). |
| [0x06D1](#t06d1) | 0x086D1 | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map_cold` (med) | Same as 0x0680, used when coolant-at-start <= cal 0x345. |
| [0x0722](#t0722) | 0x08722 | 2D | 17x9 | byte | Coolant temperature (byte) `0xe225` | Engine load (byte) `0xe26c` | `ign_coolant_corr_map` (high) | Signed spark correction (value-128) over coolant x load; blended with 0x0680 by 0xE1E5; forced 0 when FD50.0. |
| [0x07BB](#t07bb) | 0x087BB | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `ign_base_map_fd50_0` (high) | Base spark advance used only when FD50.0 is set. FD50.0 needs option bit 0x33A.7, which is 0 here: dormant. Values 1-42, not in the same range as the live maps. |
| [0x086F](#t086f) | 0x0886F | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `fuel_ve_map` (high) | Second ignition-function output 0xE0BE (RPM x load), when FD50.9=0. Purpose not yet known (dwell or knock-safe limit candidate). |
| [0x0923](#t0923) | 0x08923 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `fuel_ve_map_alt` (med) | As 0x086F, used when FD50.9=1. |
| [0x09E6](#t09e6) | 0x089E6 | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `ign_adv_offset_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x0A3A](#t0a3a) | 0x08A3A | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `fuel_corr_e352_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x0A8C](#t0a8c) | 0x08A8C | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `fuel_corr_e352_rate` (low) | Constant 8 (placeholder or unused feature). |
| [0x0A9B](#t0a9b) | 0x08A9B | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `ign_altmode_rpm_curve` (low) | Constant 0 (placeholder or unused feature). |
| [0x0AAC](#t0aac) | 0x08AAC | 2D | 9x9 | byte | RPM zoom (byte) `0xe16a` | Air charge (byte) `0xe163` | `ign_altmode_load_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x0AFD](#t0afd) | 0x08AFD | 1D | 9 | byte | `0xe0c6` (unidentified) |  | `ign_antijerk_gain_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x0B08](#t0b08) | 0x08B08 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_antijerk_rate_up_pos` (med) | Constant 0 (placeholder or unused feature). |
| [0x0B11](#t0b11) | 0x08B11 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_antijerk_rate_up_neg` (med) | Constant 0 (placeholder or unused feature). |
| [0x0B1A](#t0b1a) | 0x08B1A | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_antijerk_rate_dn_pos` (med) | Constant 0 (placeholder or unused feature). |
| [0x0B23](#t0b23) | 0x08B23 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `ign_antijerk_rate_dn_neg` (med) | Constant 0 (placeholder or unused feature). |
| [0x0B31](#t0b31) | 0x08B31 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `ign_firstsync_crank_timer_curve` (med) |  |
| [0x0B3B](#t0b3b) | 0x08B3B | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_cut_inhibit_after_start` (med) | Constant 10 (placeholder or unused feature). |
| [0x0B5C](#t0b5c) | 0x08B5C | 1D | 9 | byte | Coolant at start (byte) `0xe1e3` |  | `fuel_revlim_cold_timer` (low) | Constant 0 (placeholder or unused feature). |
| [0x0B66](#t0b66) | 0x08B66 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh_corr` (low) |  |
| [0x0B7A](#t0b7a) | 0x08B7A | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh` (med) |  |
| [0x0B8E](#t0b8e) | 0x08B8E | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `fuel_fullload_thresh_alt` (med) | Constant 0 (placeholder or unused feature). |
| [0x0C2E](#t0c2e) | 0x08C2E | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x0CE2](#t0ce2) | 0x08CE2 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x0CF6](#t0cf6) | 0x08CF6 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x0D2F](#t0d2f) | 0x08D2F | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | Unidentified |  |
| [0x0DE3](#t0de3) | 0x08DE3 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | Unidentified |  |
| [0x0E98](#t0e98) | 0x08E98 | 1D | 4 | byte | RPM (word) `0xe438` |  | `dwell_rpm_factor` (high) | Constant 128 (placeholder or unused feature). |
| [0x0E9C](#t0e9c) | 0x08E9C | 1D | 8 | byte | Ramp-limited value (word) `0xe566` |  | `dwell_ubatt_curve` (high) |  |
| [0x0EA4](#t0ea4) | 0x08EA4 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe169` | `ign_dwell_map` (med) |  |
| [0x0EF5](#t0ef5) | 0x08EF5 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe169` | `ign_dwell_map_alt` (med) |  |
| [0x0F71](#t0f71) | 0x08F71 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0F7A](#t0f7a) | 0x08F7A | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0F83](#t0f83) | 0x08F83 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0F8C](#t0f8c) | 0x08F8C | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0F95](#t0f95) | 0x08F95 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0F9E](#t0f9e) | 0x08F9E | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0FA7](#t0fa7) | 0x08FA7 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0FB0](#t0fb0) | 0x08FB0 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0FB9](#t0fb9) | 0x08FB9 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0FC2](#t0fc2) | 0x08FC2 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x0FD6](#t0fd6) | 0x08FD6 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | Unidentified |  |
| [0x0FE6](#t0fe6) | 0x08FE6 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | Unidentified |  |
| [0x109A](#t109a) | 0x0909A | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | Unidentified |  |
| [0x10A3](#t10a3) | 0x090A3 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | Unidentified |  |
| [0x10AC](#t10ac) | 0x090AC | 1D | 9 | byte | computed in function (`RL5`) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x10B9](#t10b9) | 0x090B9 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | Unidentified |  |
| [0x10D1](#t10d1) | 0x090D1 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | Unidentified |  |
| [0x10DA](#t10da) | 0x090DA | 1D | 9 | byte | computed in function (`RL7`) |  | Unidentified |  |
| [0x10E3](#t10e3) | 0x090E3 | 1D | 9 | byte | computed in function (`RL7`) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x10F9](#t10f9) | 0x090F9 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | Unidentified |  |
| [0x110D](#t110d) | 0x0910D | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | Unidentified |  |
| [0x1121](#t1121) | 0x09121 | 1D | 17 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x1145](#t1145) | 0x09145 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | Coolant/mode-based curves (low) |  |
| [0x1150](#t1150) | 0x09150 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | Coolant/mode-based curves (low) |  |
| [0x115B](#t115b) | 0x0915B | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | Coolant/mode-based curves (low) |  |
| [0x1166](#t1166) | 0x09166 | 1D | 9 | byte | Intake air temperature (byte) `0xe224` |  | Coolant/mode-based curves (low) |  |
| [0x116F](#t116f) | 0x0916F | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Coolant/mode-based curves (low) |  |
| [0x1178](#t1178) | 0x09178 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Coolant/mode-based curves (low) |  |
| [0x1181](#t1181) | 0x09181 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Coolant/mode-based curves (low) |  |
| [0x118A](#t118a) | 0x0918A | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Coolant/mode-based curves (low) | Constant 0 (placeholder or unused feature). |
| [0x1193](#t1193) | 0x09193 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Coolant/mode-based curves (low) | Constant 0 (placeholder or unused feature). |
| [0x119C](#t119c) | 0x0919C | 1D | 9 | byte | computed in function (`RL6`) |  | Coolant/mode-based curves (low) |  |
| [0x11A5](#t11a5) | 0x091A5 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x11AE](#t11ae) | 0x091AE | 1D | 17 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x11BF](#t11bf) | 0x091BF | 1D | 17 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x11D0](#t11d0) | 0x091D0 | 1D | 9 | byte | computed in function (`RL4`) |  | Unidentified |  |
| [0x11DE](#t11de) | 0x091DE | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x11E7](#t11e7) | 0x091E7 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x11F0](#t11f0) | 0x091F0 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x11FF](#t11ff) | 0x091FF | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x1208](#t1208) | 0x09208 | 1D | 9 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x121B](#t121b) | 0x0921B | 1D | 17 | byte | computed in function (`RL6`) |  | Unidentified |  |
| [0x122C](#t122c) | 0x0922C | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x1237](#t1237) | 0x09237 | 1D | 9 | byte | computed in function (`RL4`) |  | Unidentified |  |
| [0x1255](#t1255) | 0x09255 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_air_init_ect_curve` (med) |  |
| [0x1266](#t1266) | 0x09266 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_air_init_load_curve` (med) |  |
| [0x127B](#t127b) | 0x0927B | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_target_curve` (high) |  |
| [0x128C](#t128c) | 0x0928C | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `idle_target_curve_alt` (med) |  |
| [0x129D](#t129d) | 0x0929D | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `ign_idle_adv_ect` (med) |  |
| [0x12A8](#t12a8) | 0x092A8 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `ign_idle_adv_ect_alt` (low) | Constant 0 (placeholder or unused feature). |
| [0x12B3](#t12b3) | 0x092B3 | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x12BC](#t12bc) | 0x092BC | 1D | 9 | byte | Mode target (byte) `0xe078` |  | Unidentified | Constant 11 (placeholder or unused feature). |
| [0x1309](#t1309) | 0x09309 | 2D | 9x9 | byte | computed in function (`RL3`) | RPM / 32 (byte) `0xe169` | `knk_step_map_lo` (high) | Constant 0 (placeholder or unused feature). |
| [0x135A](#t135a) | 0x0935A | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `knk_step_map_mid` (high) |  |
| [0x13AB](#t13ab) | 0x093AB | 2D | 9x9 | byte | computed in function (`RL4`) | RPM / 32 (byte) `0xe169` | `knk_step_map_hi` (high) |  |
| [0x147A](#t147a) | 0x0947A | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `knk_window_start_load` (high) |  |
| [0x1497](#t1497) | 0x09497 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve` (high) |  |
| [0x14A0](#t14a0) | 0x094A0 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve_mid` (med) |  |
| [0x14A9](#t14a9) | 0x094A9 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `knk_freq_curve_high` (med) |  |
| [0x14BC](#t14bc) | 0x094BC | 2D | 20x5 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `knk_gain_map` (high) |  |
| [0x154A](#t154a) | 0x0954A | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | Unidentified |  |
| [0x1564](#t1564) | 0x09564 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_bias_load` (med) |  |
| [0x156D](#t156d) | 0x0956D | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_bias_load_hot` (med) |  |
| [0x157B](#t157b) | 0x0957B | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_int_rpm` (high) |  |
| [0x1584](#t1584) | 0x09584 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_int_load` (high) |  |
| [0x158F](#t158f) | 0x0958F | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_rpm` (high) |  |
| [0x159A](#t159a) | 0x0959A | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_trans_a` (med) | Constant 0 (placeholder or unused feature). |
| [0x15A3](#t15a3) | 0x095A3 | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_trans_b` (med) | Constant 0 (placeholder or unused feature). |
| [0x15AE](#t15ae) | 0x095AE | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `lam_fullload_target` (med) |  |
| [0x15C2](#t15c2) | 0x095C2 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `lam_fullload_target_alt` (med) | Dormant (FD50.0 branch). |
| [0x15DE](#t15de) | 0x095DE | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_fullload_delay` (med) |  |
| [0x15EA](#t15ea) | 0x095EA | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `lam_test_step_rpm` (low) | Constant 0 (placeholder or unused feature). |
| [0x15F3](#t15f3) | 0x095F3 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `lam_test_step_load` (low) | Constant 0 (placeholder or unused feature). |
| [0x160E](#t160e) | 0x0960E | 2D | 9x9 | byte | Engine load, corrected (byte) `0xe26b` | RPM zoom (byte) `0xe16a` | `lam_rear_target_map` (med) |  |
| [0x1687](#t1687) | 0x09687 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `lam_heater1_map_limit` (med) |  |
| [0x1693](#t1693) | 0x09693 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `lam_heater2_map_limit` (low) | Constant 255 (placeholder or unused feature). |
| [0x16AE](#t16ae) | 0x096AE | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_flow_gain_rpm` (low) |  |
| [0x16B7](#t16b7) | 0x096B7 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_flow_gain_rpm_alt` (low) |  |
| [0x16C0](#t16c0) | 0x096C0 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_pred_map_max` (low) |  |
| [0x16C9](#t16c9) | 0x096C9 | 1D | 9 | byte | Engine load, corrected (byte) `0xe26b` |  | `load_lead_gain_load` (low) |  |
| [0x16D2](#t16d2) | 0x096D2 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_lead_gain_decel` (low) |  |
| [0x16DB](#t16db) | 0x096DB | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_lead_gain_accel` (low) |  |
| [0x16E7](#t16e7) | 0x096E7 | 1D | 9 | byte | computed in function (`RL6`) |  | `load_pred_curve` (low) |  |
| [0x1733](#t1733) | 0x09733 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `crank_crank_rpm_vs_clt` (med) |  |
| [0x173F](#t173f) | 0x0973F | 1D | 9 | byte | computed in function (`RL5`) |  | `ign_crank_adv_warm` (high) |  |
| [0x1748](#t1748) | 0x09748 | 1D | 9 | byte | computed in function (`RL4`) |  | `ign_crank_adv_cold` (high) |  |
| [0x1752](#t1752) | 0x09752 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `crank_map_filt_coef` (low) |  |
| [0x175F](#t175f) | 0x0975F | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_accel_tbl` (med) |  |
| [0x1768](#t1768) | 0x09768 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `idle_decel_coolant_tbl` (med) |  |
| [0x1771](#t1771) | 0x09771 | 1D | 9 | byte | `0xe16d` (unidentified) |  | `idle_decel_persist_tbl` (med) |  |
| [0x177E](#t177e) | 0x0977E | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_persist_rpm_tbl` (med) |  |
| [0x17F0](#t17f0) | 0x097F0 | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_setpoint_tbl` (low) |  |
| [0x1801](#t1801) | 0x09801 | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_threshold_tbl` (low) |  |
| [0x1815](#t1815) | 0x09815 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | Unidentified |  |
| [0x18C9](#t18c9) | 0x098C9 | 1D | 9 | byte | `0xe281` (unidentified) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x18D2](#t18d2) | 0x098D2 | 1D | 17 | byte | `0xe18d` (unidentified) |  | Unidentified |  |
| [0x18E3](#t18e3) | 0x098E3 | 1D | 17 | byte | `0xe18d` (unidentified) |  | Unidentified |  |
| [0x1999](#t1999) | 0x09999 | 1D | 9 | byte | `0xe1c5` (unidentified) |  | Unidentified | Constant 255 (placeholder or unused feature). |
| [0x19A2](#t19a2) | 0x099A2 | 1D | 9 | byte | `0xe1c5` (unidentified) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x19AB](#t19ab) | 0x099AB | 1D | 17 | byte | computed in function (`RL7`) |  | Unidentified | Constant 131 (placeholder or unused feature). |
| [0x19D0](#t19d0) | 0x099D0 | 1D | 10 | byte | RPM x8 (word) `0xe43e` |  | Unidentified | Constant 59 (placeholder or unused feature). |
| [0x19DD](#t19dd) | 0x099DD | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x19E6](#t19e6) | 0x099E6 | 1D | 17 | byte | Air-mass related (byte) `0xe1ce` |  | Unidentified |  |
| [0x19F7](#t19f7) | 0x099F7 | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 40 (placeholder or unused feature). |
| [0x1A02](#t1a02) | 0x09A02 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Load sensor raw / 4 (byte) `0xf76d` | Unidentified |  |
| [0x1AB6](#t1ab6) | 0x09AB6 | 2D | 9x5 | byte | 0xE43A scaled (byte) `0xe1cf` | Load sensor raw / 4 (byte) `0xf76d` | Unidentified | Constant 255 (placeholder or unused feature). |
| [0x1B07](#t1b07) | 0x09B07 | 1D | 13 | byte | Load sensor raw / 4 (byte) `0xf76d` |  | Load / air-mass conversion (low) |  |
| [0x1B15](#t1b15) | 0x09B15 | 1D | 13 | byte | Load sensor raw / 4 (byte) `0xf76d` |  | Load / air-mass conversion (low) |  |
| [0x1B2D](#t1b2d) | 0x09B2D | 1D | 17 | byte | computed in function (`RL4`) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1B48](#t1b48) | 0x09B48 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x1B59](#t1b59) | 0x09B59 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified |  |
| [0x1B6A](#t1b6a) | 0x09B6A | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1B7B](#t1b7b) | 0x09B7B | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1B8C](#t1b8c) | 0x09B8C | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified |  |
| [0x1B9D](#t1b9d) | 0x09B9D | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1BAE](#t1bae) | 0x09BAE | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x1BBF](#t1bbf) | 0x09BBF | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified |  |
| [0x1BD0](#t1bd0) | 0x09BD0 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1BE1](#t1be1) | 0x09BE1 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1BF2](#t1bf2) | 0x09BF2 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified | Constant 5 (placeholder or unused feature). |
| [0x1C03](#t1c03) | 0x09C03 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C18](#t1c18) | 0x09C18 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified |  |
| [0x1C29](#t1c29) | 0x09C29 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C3C](#t1c3c) | 0x09C3C | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C4D](#t1c4d) | 0x09C4D | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C64](#t1c64) | 0x09C64 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C75](#t1c75) | 0x09C75 | 1D | 17 | byte | Time since start /16 (byte) `0xe1ea` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C86](#t1c86) | 0x09C86 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1C97](#t1c97) | 0x09C97 | 1D | 17 | byte | Time since start /32 (byte) `0xe1eb` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1CB8](#t1cb8) | 0x09CB8 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified |  |
| [0x1CC6](#t1cc6) | 0x09CC6 | 1D | 9 | byte | `0xe6bf` (unidentified) |  | `fuel_restart_factor_curve` (low) |  |
| [0x1CD4](#t1cd4) | 0x09CD4 | 1D | 9 | byte | computed in function (`RL4`) |  | Unidentified |  |
| [0x1CE4](#t1ce4) | 0x09CE4 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1CF4](#t1cf4) | 0x09CF4 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1CFE](#t1cfe) | 0x09CFE | 1D | 17 | byte | Intake air temperature (byte) `0xe224` |  | `ign_iat_corr_curve` (med) |  |
| [0x1D1C](#t1d1c) | 0x09D1C | 1D | 9 | byte | `0xe231` (unidentified) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1D25](#t1d25) | 0x09D25 | 1D | 9 | byte | RPM zoom 2 (byte) `0xe232` |  | Unidentified | Constant 172 (placeholder or unused feature). |
| [0x1D38](#t1d38) | 0x09D38 | 1D | 9 | byte | RPM zoom 2 (byte) `0xe232` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1D41](#t1d41) | 0x09D41 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1D4E](#t1d4e) | 0x09D4E | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `inj_prime_clt` (med) |  |
| [0x1D59](#t1d59) | 0x09D59 | 1D | 9 | byte | `0xe27d` (unidentified) |  | `inj_prime_batt` (med) | Constant 128 (placeholder or unused feature). |
| [0x1D62](#t1d62) | 0x09D62 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_crank_clt` (high) |  |
| [0x1D73](#t1d73) | 0x09D73 | 1D | 9 | byte | computed in function (`RL6`) |  | `fuel_crank_rpm` (high) |  |
| [0x1D7C](#t1d7c) | 0x09D7C | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_crank_decay` (med) |  |
| [0x1D8D](#t1d8d) | 0x09D8D | 1D | 9 | byte | `0xe27d` (unidentified) |  | `fuel_crank_batt` (med) | Constant 128 (placeholder or unused feature). |
| [0x1D97](#t1d97) | 0x09D97 | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `inj_eoi_angle_b` (med) |  |
| [0x1DAB](#t1dab) | 0x09DAB | 1D | 20 | byte | RPM x8 (word) `0xe43e` |  | `inj_eoi_angle_a` (med) |  |
| [0x1DC5](#t1dc5) | 0x09DC5 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [0x1DCE](#t1dce) | 0x09DCE | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `fuel_cut_resume_step` (med) |  |
| [0x1DD8](#t1dd8) | 0x09DD8 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_start_events` (low) | Constant 16 (placeholder or unused feature). |
| [0x1DE9](#t1de9) | 0x09DE9 | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `inj_pair_split_b_map` (low) |  |
| [0x1E3A](#t1e3a) | 0x09E3A | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe169` | `inj_pair_split_a_map` (low) |  |
| [0x1E8E](#t1e8e) | 0x09E8E | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_a_clt2` (low) |  |
| [0x1E97](#t1e97) | 0x09E97 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_b_clt2` (low) |  |
| [0x1EA0](#t1ea0) | 0x09EA0 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_a_clt` (low) |  |
| [0x1EA9](#t1ea9) | 0x09EA9 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `inj_pair_split_b_clt` (low) |  |
| [0x1EB2](#t1eb2) | 0x09EB2 | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_b_cold` (low) |  |
| [0x1EBB](#t1ebb) | 0x09EBB | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_a_cold` (low) | Constant 128 (placeholder or unused feature). |
| [0x1EC7](#t1ec7) | 0x09EC7 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_1` (med) |  |
| [0x1EE0](#t1ee0) | 0x09EE0 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_2` (med) |  |
| [0x1EF9](#t1ef9) | 0x09EF9 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_3` (med) |  |
| [0x1F12](#t1f12) | 0x09F12 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_4` (med) |  |
| [0x1F2B](#t1f2b) | 0x09F2B | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_mass_map_5` (med) |  |
| [0x1F44](#t1f44) | 0x09F44 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_tau_map_1` (med) |  |
| [0x1F5D](#t1f5d) | 0x09F5D | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_tau_map_2` (med) |  |
| [0x1F76](#t1f76) | 0x09F76 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_tau_map_3` (med) |  |
| [0x1F8F](#t1f8f) | 0x09F8F | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_tau_map_4` (med) |  |
| [0x1FA8](#t1fa8) | 0x09FA8 | 2D | 5x5 | byte | RPM x8 (word) `0xe43e` | Load for transients (byte) `0xe164` | `fuel_film_tau_map_5` (med) |  |
| [0x1FC1](#t1fc1) | 0x09FC1 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | Warm-up (coolant-banded maps) (medium) |  |
| [0x1FD2](#t1fd2) | 0x09FD2 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_gain_decel` (med) |  |
| [0x1FE3](#t1fe3) | 0x09FE3 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_tau_decel` (med) |  |
| [0x1FF4](#t1ff4) | 0x09FF4 | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_crank_window` (low) |  |
| [0x1FFD](#t1ffd) | 0x09FFD | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_film_tipin_extra` (low) |  |
| [0x2021](#t2021) | 0x0A021 | 1D | 9 | byte | After-start timer (byte) `0xe260` |  | `fuel_trans_as_add` (low) | Constant 0 (placeholder or unused feature). |
| [0x202A](#t202a) | 0x0A02A | 1D | 9 | byte | After-start timer (byte) `0xe260` |  | `fuel_trans_as_sub` (low) | Constant 0 (placeholder or unused feature). |
| [0x2037](#t2037) | 0x0A037 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_clt` (med) |  |
| [0x2048](#t2048) | 0x0A048 | 1D | 17 | byte | Intake air temperature (byte) `0xe224` |  | `fuel_afterstart_hot_iat` (med) |  |
| [0x205D](#t205d) | 0x0A05D | 1D | 11 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_afterstart_decay_period` (med) |  |
| [0x206D](#t206d) | 0x0A06D | 1D | 9 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_clt_alt` (med) | Constant 32 (placeholder or unused feature). |
| [0x2076](#t2076) | 0x0A076 | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_clt` (med) |  |
| [0x2089](#t2089) | 0x0A089 | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `fuel_warmup_load_map` (med) |  |
| [0x213D](#t213d) | 0x0A13D | 1D | 17 | byte | Coolant temperature (byte) `0xe225` |  | `fuel_warmup_load_weight` (med) |  |
| [0x214E](#t214e) | 0x0A14E | 2D | 20x9 | byte | RPM x8 (word) `0xe43e` | Engine load, corrected (byte) `0xe26b` | `fuel_fullload_enrich_map` (med) | Constant 32 (placeholder or unused feature). |
| [0x2202](#t2202) | 0x0A202 | 1D | 17 | byte | computed in function (`RL4`) |  | `fuel_fullload_enrich_clt` (med) |  |
| [0x2213](#t2213) | 0x0A213 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `fuel_chargetemp_rpm` (med) |  |
| [0x2224](#t2224) | 0x0A224 | 1D | 9 | byte | Engine load (byte) `0xe26c` |  | `fuel_chargetemp_map` (med) |  |
| [0x222E](#t222e) | 0x0A22E | 1D | 9 | byte | computed in function (`RL4`) |  | `fuel_density_corr` (med) |  |
| [0x223A](#t223a) | 0x0A23A | 1D | 9 | byte | computed in function (`RL5`) |  | Unidentified |  |
| [0x225B](#t225b) | 0x0A25B | 1D | 9 | byte | computed in function (`RL4`) |  | `sens_tps_fullload_curve` (med) |  |
| [0x2267](#t2267) | 0x0A267 | 1D | 9 | byte | RPM zoom (byte) `0xe16a` |  | `load_baro_idle_offset` (low) |  |
| [0x2271](#t2271) | 0x0A271 | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `sens_tps_subst_curve` (med) |  |
| [0x227D](#t227d) | 0x0A27D | 1D | 9 | byte | `0xe27b` (unidentified) |  | `load_map_plaus` (low) |  |
| [0x228E](#t228e) | 0x0A28E | 1D | 9 | byte | `0xe6c2` (unidentified) |  | `batt_adapt_out_curve` (low) |  |
| [0x2297](#t2297) | 0x0A297 | 1D | 9 | byte | computed in function (`(shr r14,#0x8)`) |  | `inj_deadtime_batt` (high) |  |
| [0x22A0](#t22a0) | 0x0A2A0 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `load_lowflag_thr_hi_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x22B1](#t22b1) | 0x0A2B1 | 1D | 17 | byte | RPM / 32 (byte) `0xe169` |  | `load_lowflag_thr_lo_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x22CC](#t22cc) | 0x0A2CC | 1D | 9 | byte | RPM / 32 (byte) `0xe169` |  | `vss_plaus_load_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x22E4](#t22e4) | 0x0A2E4 | 1D | 9 | byte | `0xe281` (unidentified) |  | `vss_speed_ratelimit_curve` (med) |  |
| [0x22FB](#t22fb) | 0x0A2FB | 2D | 9x9 | byte | RPM x8 (word) `0xe43e` | computed in function (`RL7`) | `ign_altmode_enable_map` (med) | All zeros in this calibration. Used by the probable knock function. |
| [0x2582](#t2582) | 0x0A582 | 2D | 20x9 | word | RPM x8 (word) `0xe43e` | Engine load (byte) `0xe26c` | `lam_purge_flow_map` (med) | Word map RPM x load, 1470-63109, rising with both: air-flow / charge model candidate. |
| [0x27B8](#t27b8) | 0x0A7B8 | 1D | 9 | word | computed in function (`RL4`) |  | `idle_ff_fallback_curve` (low) | Constant 0 (placeholder or unused feature). |
| [0x27E2](#t27e2) | 0x0A7E2 | 1D | 9 | word | RPM / 32 (byte) `0xe169` |  | `knk_diag_noise_curve` (med) |  |
| [0x27F4](#t27f4) | 0x0A7F4 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_cl_delay_clt` (low) |  |
| [0x2812](#t2812) | 0x0A812 | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | `lam_int_window_lo` (low) | Constant 65535 (placeholder or unused feature). |
| [0x2834](#t2834) | 0x0A834 | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | `lam_int_window_hi` (low) | Constant 0 (placeholder or unused feature). |
| [0x2862](#t2862) | 0x0A862 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_rear_delay_clt_curve` (med) |  |
| [0x288C](#t288c) | 0x0A88C | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `lam_heater2_delay` (low) |  |
| [0x28B6](#t28b6) | 0x0A8B6 | 1D | 17 | word | Idle-related target (byte) `0xe26e` |  | `load_throttle_area` (low) |  |
| [0x28D8](#t28d8) | 0x0A8D8 | 1D | 9 | word | computed in function (`(shr r13,#0x8)`) |  | `load_iac_area` (low) |  |
| [0x296C](#t296c) | 0x0A96C | 1D | 17 | word | Air charge snapshot (byte) `0xe1bb` |  | Unidentified | Constant 65535 (placeholder or unused feature). |
| [0x298E](#t298e) | 0x0A98E | 1D | 17 | word | Air charge snapshot (byte) `0xe1bb` |  | Unidentified | Constant 65535 (placeholder or unused feature). |
| [0x29E6](#t29e6) | 0x0A9E6 | 2D | 17x13 | word | Air-mass related (byte) `0xe1ce` | Load sensor raw / 4 (byte) `0xf76d` | Load / air-mass conversion (low) |  |
| [0x2BA0](#t2ba0) | 0x0ABA0 | 2D | 17x13 | word | Air-mass related (byte) `0xe1ce` | Load sensor raw / 4 (byte) `0xf76d` | Load / air-mass conversion (low) | Constant 0 (placeholder or unused feature). |
| [0x2D68](#t2d68) | 0x0AD68 | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | Start / cranking (medium) |  |
| [0x2D8A](#t2d8a) | 0x0AD8A | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | Start / cranking (medium) | Constant 0 (placeholder or unused feature). |
| [0x2DAC](#t2dac) | 0x0ADAC | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2bf` |  | Start / cranking (medium) | Constant 0 (placeholder or unused feature). |
| [0x2DCE](#t2dce) | 0x0ADCE | 1D | 17 | word | Coolant at start (byte) `0xe1e3` |  | Start / cranking (medium) | Constant 0 (placeholder or unused feature). |
| [0x2DF0](#t2df0) | 0x0ADF0 | 1D | 17 | word | computed in function (`RL4`) |  | Start / cranking (medium) | Constant 0 (placeholder or unused feature). |
| [0x2E68](#t2e68) | 0x0AE68 | 1D | 33 | word | A/D raw 0xF98C (10-bit) `[0xf98c]` |  | `sens_coolant_curve` (high) | Coolant thermistor curve: A/D counts (axis 0x2E24) -> 16-bit temperature value. |
| [0x2ECC](#t2ecc) | 0x0AECC | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_crank` (med) |  |
| [0x2EDE](#t2ede) | 0x0AEDE | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_up` (med) |  |
| [0x2EF0](#t2ef0) | 0x0AEF0 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_deadband_down` (med) |  |
| [0x2F02](#t2f02) | 0x0AF02 | 1D | 9 | word | Coolant temperature (byte) `0xe225` |  | `fuel_film_tipin_thresh_2` (low) |  |
| [0x2F40](#t2f40) | 0x0AF40 | 1D | 17 | word | computed in function (`RL6`) |  | Unidentified | Constant 0 (placeholder or unused feature). |
| [prog 0x5FA0](#t5fa0) | 0x11FA0 | 1D | 33 | word | A/D raw 0xF982 (word) `[0xf982]` |  | Intake air temperature sensor (medium) | Air-temperature thermistor curve (program flash 0x11FA0, not in the calibration). |
| [prog 0x5FF4](#t5ff4) | 0x11FF4 | 1D | 33 | word | A/D raw 0xF982 (word) `[0xf982]` |  | Intake air temperature sensor (medium) | Air-temperature thermistor curve, variant (program flash 0x11FF4). |

## Table data

<a id="t02ee"></a>
### 0x02EE · 1D 9 byte · `obd_pid04_baro_curve`

- File offset 0x082EE; read by function(s) 0x124488 at 0x1244A6
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 225 | 186 | 159 | 139 | 128 |

<a id="t02f7"></a>
### 0x02F7 · 1D 20 byte · `obd_pid04_load_divisor`

- File offset 0x082F7; read by function(s) 0x124488 at 0x1244EC
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 26 | 33 | 43 | 54 | 64 | 73 | 86 | 95 | 103 | 113 | 138 | 153 | 167 | 185 | 202 | 217 | 237 | 248 | 255 |

<a id="t032b"></a>
### 0x032B · 1D 9 byte · `crank_phase_dmap_curve`

- File offset 0x0832B; read by function(s) 0x125BD0 at 0x125D64
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 27 | 27 | 27 | 27 | 31 | 38 | 44 | 50 | 56 |

<a id="t037f"></a>
### 0x037F · 1D 9 byte · `lam_purge_ramp_rpm`

- File offset 0x0837F; read by function(s) 0x126CF6 at 0x126D66
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 15 | 18 | 21 | 21 | 21 | 21 | 24 | 27 | 27 |

<a id="t039c"></a>
### 0x039C · 2D 20x9 byte · `ign_base_map`

- File offset 0x0839C; read by function(s) 0x126F76 at 0x12700A
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, flags FD50.8=0 / FD26.6=0 (the normal case).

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
### 0x0504 · 2D 20x9 byte · `ign_base_map_fd26`

- File offset 0x08504; read by function(s) 0x126F76 at 0x126FFE
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, FD50.8=0 / FD26.6=1.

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
### 0x05B8 · 2D 20x9 byte · `ign_base_map_alt_fd26`

- File offset 0x085B8; read by function(s) 0x126F76 at 0x12701A
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance, FD50.8=1 (knock flagged) / FD26.6=1.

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
### 0x066C · 1D 20 byte · `ign_rpm_add_curve`

- File offset 0x0866C; read by function(s) 0x126F76 at 0x12703C
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Additive spark correction over RPM, when FD6C.6 && FD2E.B && !FD50.0.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 1 | 2 | 3 | 2 | 2 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0680"></a>
### 0x0680 · 2D 9x9 byte · `ign_afterstart_corr_map`

- File offset 0x08680; read by function(s) 0x126F76 at 0x12705A
- Rows: computed in function (`RL7`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: computed in function (`RL6`); axis prog 0x5AC8 (equidistant step 32, 9 pts)
- Signed spark correction (value-128), RPM-zoom 0xE16A x scaled load; used when coolant-at-start > cal 0x345 (0 here, so practically always).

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
### 0x0722 · 2D 17x9 byte · `ign_coolant_corr_map`

- File offset 0x08722; read by function(s) 0x126F76 at 0x127096
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACB (equidistant step 16, 17 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ACC (equidistant step 32, 9 pts)
- Signed spark correction (value-128) over coolant x load; blended with 0x0680 by 0xE1E5; forced 0 when FD50.0.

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
### 0x07BB · 2D 20x9 byte · `ign_base_map_fd50_0`

- File offset 0x087BB; read by function(s) 0x126F76 at 0x126FEA
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)
- Base spark advance used only when FD50.0 is set. FD50.0 needs option bit 0x33A.7, which is 0 here: dormant. Values 1-42, not in the same range as the live maps.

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
- Second ignition-function output 0xE0BE (RPM x load), when FD50.9=0. Purpose not yet known (dwell or knock-safe limit candidate).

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

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 |

<a id="t0a9b"></a>
### 0x0A9B · 1D 9 byte · `ign_altmode_rpm_curve`

- File offset 0x08A9B; read by function(s) 0x129150 at 0x1291CE, 0x1292B0
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0aac"></a>
### 0x0AAC · 2D 9x9 byte · `ign_altmode_load_map`

- File offset 0x08AAC; read by function(s) 0x129150 at 0x12917A
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe163`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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
### 0x0AFD · 1D 9 byte · `ign_antijerk_gain_curve`

- File offset 0x08AFD; read by function(s) 0x128F94 at 0x128FC6, 0x129040
- Rows: `0xe0c6` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b08"></a>
### 0x0B08 · 1D 9 byte · `ign_antijerk_rate_up_pos`

- File offset 0x08B08; read by function(s) 0x129500 at 0x12953C
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b11"></a>
### 0x0B11 · 1D 9 byte · `ign_antijerk_rate_up_neg`

- File offset 0x08B11; read by function(s) 0x129500 at 0x129568
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b1a"></a>
### 0x0B1A · 1D 9 byte · `ign_antijerk_rate_dn_pos`

- File offset 0x08B1A; read by function(s) 0x12958E at 0x1295D0
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b23"></a>
### 0x0B23 · 1D 9 byte · `ign_antijerk_rate_dn_neg`

- File offset 0x08B23; read by function(s) 0x12958E at 0x12960A
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b31"></a>
### 0x0B31 · 1D 9 byte · `ign_firstsync_crank_timer_curve`

- File offset 0x08B31; read by function(s) 0x129A02 at 0x129A12
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 160 | 80 | 40 | 20 | 10 | 8 | 8 | 8 | 8 |

<a id="t0b3b"></a>
### 0x0B3B · 1D 9 byte · `fuel_cut_inhibit_after_start`

- File offset 0x08B3B; read by function(s) 0x129A26 at 0x129A5A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t0b5c"></a>
### 0x0B5C · 1D 9 byte · `fuel_revlim_cold_timer`

- File offset 0x08B5C; read by function(s) 0x129A26 at 0x129C70
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b66"></a>
### 0x0B66 · 1D 20 byte · `fuel_fullload_thresh_corr`

- File offset 0x08B66; read by function(s) 0x129E84 at 0x129EC8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 5 | 5 | 3 | 3 | 4 | 3 | 4 | 4 |

<a id="t0b7a"></a>
### 0x0B7A · 1D 20 byte · `fuel_fullload_thresh`

- File offset 0x08B7A; read by function(s) 0x129E84 at 0x129EF8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 224 | 218 | 170 | 161 | 129 | 122 | 65 | 32 |

<a id="t0b8e"></a>
### 0x0B8E · 1D 20 byte · `fuel_fullload_thresh_alt`

- File offset 0x08B8E; read by function(s) 0x129E84 at 0x129F0E
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0c2e"></a>
### 0x0C2E · 2D 20x9 byte · Unidentified

- File offset 0x08C2E; read by function(s) 0x12AA50 at 0x12AA66
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)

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
### 0x0CE2 · 1D 20 byte · Unidentified

- File offset 0x08CE2; read by function(s) 0x12AA50 at 0x12AAFC
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0cf6"></a>
### 0x0CF6 · 1D 20 byte · Unidentified

- File offset 0x08CF6; read by function(s) 0x12AA50 at 0x12AAA8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0d2f"></a>
### 0x0D2F · 2D 20x9 byte · Unidentified

- File offset 0x08D2F; read by function(s) 0x12BAA0 at 0x12BD18
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)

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
### 0x0DE3 · 2D 20x9 byte · Unidentified

- File offset 0x08DE3; read by function(s) 0x12BAA0 at 0x12BD2A, 0x12BD64
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)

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

| 400 | 512 | 2500 | 4000 |
| --- | --- | --- | --- |
| 128 | 128 | 128 | 128 |

<a id="t0e9c"></a>
### 0x0E9C · 1D 8 byte · `dwell_ubatt_curve`

- File offset 0x08E9C; read by function(s) 0x12BDF4 at 0x12BEEA
- Rows: Ramp-limited value (word) `0xe566`; axis cal 0x277A (w, 8 pts)

| 12032 | 16000 | 17984 | 20032 | 24000 | 33984 | 48000 | 65472 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 157 | 115 | 93 | 77 | 58 | 36 | 24 | 9 |

<a id="t0ea4"></a>
### 0x0EA4 · 2D 9x9 byte · `ign_dwell_map`

- File offset 0x08EA4; read by function(s) 0x12BDF4 at 0x12BECC
- Rows: computed in function (`RL6`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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
### 0x0EF5 · 2D 9x9 byte · `ign_dwell_map_alt`

- File offset 0x08EF5; read by function(s) 0x12BDF4 at 0x12BEB0
- Rows: computed in function (`RL6`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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
### 0x0F71 · 1D 9 byte · Unidentified

- File offset 0x08F71; read by function(s) 0x12BF68 at 0x12C1C2
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f7a"></a>
### 0x0F7A · 1D 9 byte · Unidentified

- File offset 0x08F7A; read by function(s) 0x12BF68 at 0x12C1D8
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f83"></a>
### 0x0F83 · 1D 9 byte · Unidentified

- File offset 0x08F83; read by function(s) 0x12BF68 at 0x12C1EE
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f8c"></a>
### 0x0F8C · 1D 9 byte · Unidentified

- File offset 0x08F8C; read by function(s) 0x12BF68 at 0x12C204
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0f95"></a>
### 0x0F95 · 1D 9 byte · Unidentified

- File offset 0x08F95; read by function(s) 0x12BF68 at 0x12C216
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 132 | 70 | 54 | 70 | 132 | 144 | 144 |

<a id="t0f9e"></a>
### 0x0F9E · 1D 9 byte · Unidentified

- File offset 0x08F9E; read by function(s) 0x12BF68 at 0x12C158
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fa7"></a>
### 0x0FA7 · 1D 9 byte · Unidentified

- File offset 0x08FA7; read by function(s) 0x12BF68 at 0x12C16E
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fb0"></a>
### 0x0FB0 · 1D 9 byte · Unidentified

- File offset 0x08FB0; read by function(s) 0x12BF68 at 0x12C184
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fb9"></a>
### 0x0FB9 · 1D 9 byte · Unidentified

- File offset 0x08FB9; read by function(s) 0x12BF68 at 0x12C19A
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0fc2"></a>
### 0x0FC2 · 1D 9 byte · Unidentified

- File offset 0x08FC2; read by function(s) 0x12BF68 at 0x12C1AC
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 72 | 72 | 66 | 35 | 27 | 35 | 66 | 72 | 72 |

<a id="t0fd6"></a>
### 0x0FD6 · 1D 9 byte · Unidentified

- File offset 0x08FD6; read by function(s) 0x12BF68 at 0x12C310
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 48 | 56 | 68 | 68 | 68 | 68 |

<a id="t0fe6"></a>
### 0x0FE6 · 2D 20x9 byte · Unidentified

- File offset 0x08FE6; read by function(s) 0x12BF68 at 0x12C344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)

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
### 0x109A · 1D 9 byte · Unidentified

- File offset 0x0909A; read by function(s) 0x12BF68 at 0x12C3EC
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 6 | 5 | 4 | 3 | 3 |

<a id="t10a3"></a>
### 0x10A3 · 1D 9 byte · Unidentified

- File offset 0x090A3; read by function(s) 0x12BF68 at 0x12C3C6
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 53 | 53 | 53 | 45 | 40 | 40 | 40 |

<a id="t10ac"></a>
### 0x10AC · 1D 9 byte · Unidentified

- File offset 0x090AC; read by function(s) 0x12C4EC at 0x12C518
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10b9"></a>
### 0x10B9 · 1D 20 byte · Unidentified

- File offset 0x090B9; read by function(s) 0x12C4EC at 0x12C5C6
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 17 | 24 | 30 | 33 | 33 | 33 | 31 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 |

<a id="t10d1"></a>
### 0x10D1 · 1D 9 byte · Unidentified

- File offset 0x090D1; read by function(s) 0x12C4EC at 0x12C5D8, 0x12C688
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 242 | 228 | 217 | 195 | 172 | 135 |

<a id="t10da"></a>
### 0x10DA · 1D 9 byte · Unidentified

- File offset 0x090DA; read by function(s) 0x12C4EC at 0x12C632
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 19 | 27 | 27 | 27 | 27 | 41 | 48 | 48 |

<a id="t10e3"></a>
### 0x10E3 · 1D 9 byte · Unidentified

- File offset 0x090E3; read by function(s) 0x12C4EC at 0x12C64C
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10f9"></a>
### 0x10F9 · 1D 20 byte · Unidentified

- File offset 0x090F9; read by function(s) 0x12C4EC at 0x12C754, 0x12C780
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 120 | 130 | 140 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 |

<a id="t110d"></a>
### 0x110D · 1D 20 byte · Unidentified

- File offset 0x0910D; read by function(s) 0x12C4EC at 0x12C74A, 0x12C7A8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 27 | 27 | 27 | 37 | 45 | 53 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1121"></a>
### 0x1121 · 1D 17 byte · Unidentified

- File offset 0x09121; read by function(s) 0x12C4EC at 0x12C766, 0x12C792
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 133 | 160 | 173 | 192 | 227 | 243 | 255 | 255 | 255 | 255 | 255 | 128 | 128 | 128 | 128 |

<a id="t1145"></a>
### 0x1145 · 1D 11 byte · Coolant/mode-based curves

- File offset 0x09145; read by function(s) 0x12D574 at 0x12D5AE
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 86 | 70 | 59 | 51 | 45 | 37 | 31 | 23 | 18 | 15 | 16 |

<a id="t1150"></a>
### 0x1150 · 1D 11 byte · Coolant/mode-based curves

- File offset 0x09150; read by function(s) 0x12D574 at 0x12D5EA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 99 | 84 | 69 | 55 | 45 | 32 | 22 | 15 | 9 | 4 | 4 |

<a id="t115b"></a>
### 0x115B · 1D 11 byte · Coolant/mode-based curves

- File offset 0x0915B; read by function(s) 0x12D574 at 0x12D76E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 47 | 47 | 48 | 49 | 45 | 20 | 18 | 27 | 56 | 44 | 47 |

<a id="t1166"></a>
### 0x1166 · 1D 9 byte · Coolant/mode-based curves

- File offset 0x09166; read by function(s) 0x12D574 at 0x12D610
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2 | 5 | 8 | 11 | 14 | 17 | 20 | 23 |

<a id="t116f"></a>
### 0x116F · 1D 9 byte · Coolant/mode-based curves

- File offset 0x0916F; read by function(s) 0x12D574 at 0x12D67A
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 | 38 | 63 | 94 | 125 | 156 | 156 | 156 | 156 |

<a id="t1178"></a>
### 0x1178 · 1D 9 byte · Coolant/mode-based curves

- File offset 0x09178; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 25 | 42 | 64 | 86 | 98 | 110 | 120 | 130 |

<a id="t1181"></a>
### 0x1181 · 1D 9 byte · Coolant/mode-based curves

- File offset 0x09181; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 12 | 20 | 31 | 40 | 47 | 52 | 56 | 60 | 64 |

<a id="t118a"></a>
### 0x118A · 1D 9 byte · Coolant/mode-based curves

- File offset 0x0918A; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1193"></a>
### 0x1193 · 1D 9 byte · Coolant/mode-based curves

- File offset 0x09193; read by function(s) 0x12D574 at 0x12D6E6
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t119c"></a>
### 0x119C · 1D 9 byte · Coolant/mode-based curves

- File offset 0x0919C; read by function(s) 0x12D574 at 0x12D700
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 70 | 67 | 60 | 52 | 44 | 40 | 40 | 40 |

<a id="t11a5"></a>
### 0x11A5 · 1D 9 byte · Unidentified

- File offset 0x091A5; read by function(s) 0x12D87A at 0x12D8F2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 30 | 60 | 80 | 95 | 105 | 112 | 120 | 120 | 120 |

<a id="t11ae"></a>
### 0x11AE · 1D 17 byte · Unidentified

- File offset 0x091AE; read by function(s) 0x12D87A at 0x12D8B0
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 20 | 25 | 25 | 25 | 33 | 37 | 50 | 66 | 75 | 90 | 115 | 140 | 170 | 200 |

<a id="t11bf"></a>
### 0x11BF · 1D 17 byte · Unidentified

- File offset 0x091BF; read by function(s) 0x12D87A at 0x12D8DE
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 8 | 13 | 16 | 19 | 26 | 32 | 37 | 44 | 50 | 56 | 63 | 75 | 80 | 78 |

<a id="t11d0"></a>
### 0x11D0 · 1D 9 byte · Unidentified

- File offset 0x091D0; read by function(s) 0x12D87A at 0x12D8C6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 180 | 220 | 255 | 255 | 125 | 0 | 0 |

<a id="t11de"></a>
### 0x11DE · 1D 9 byte · Unidentified

- File offset 0x091DE; read by function(s) 0x12D160, 0x12DD8E at 0x12D27C, 0x12DDAA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 90 | 62 | 45 | 33 | 25 | 22 | 21 | 20 | 21 |

<a id="t11e7"></a>
### 0x11E7 · 1D 9 byte · Unidentified

- File offset 0x091E7; read by function(s) 0x12D160 at 0x12D238, 0x12D438
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 20 | 20 | 30 | 32 | 35 | 37 | 39 | 41 | 43 |

<a id="t11f0"></a>
### 0x11F0 · 1D 9 byte · Unidentified

- File offset 0x091F0; read by function(s) 0x12D160 at 0x12D1EA
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 45 | 42 | 39 | 36 | 35 | 35 | 35 | 35 |

<a id="t11ff"></a>
### 0x11FF · 1D 9 byte · Unidentified

- File offset 0x091FF; read by function(s) 0x12DD8E at 0x12DDC8
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 36 | 29 | 24 | 20 | 16 | 15 | 14 | 14 | 14 |

<a id="t1208"></a>
### 0x1208 · 1D 9 byte · Unidentified

- File offset 0x09208; read by function(s) 0x12D160, 0x12DB0C at 0x12D4BA, 0x12D542, 0x12DBB0
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 22 | 22 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |

<a id="t121b"></a>
### 0x121B · 1D 17 byte · Unidentified

- File offset 0x0921B; read by function(s) 0x12D90C at 0x12D9AC
- Rows: computed in function (`RL6`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 10 | 20 | 30 | 45 | 65 | 80 | 80 | 80 | 60 | 40 | 20 | 0 | 0 | 0 | 0 |

<a id="t122c"></a>
### 0x122C · 1D 11 byte · Unidentified

- File offset 0x0922C; read by function(s) 0x12D90C at 0x12D982
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 8 | 30 | 48 | 66 | 84 | 84 | 84 |

<a id="t1237"></a>
### 0x1237 · 1D 9 byte · Unidentified

- File offset 0x09237; read by function(s) 0x12D90C at 0x12D998
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 200 | 200 | 200 | 150 | 110 | 50 | 0 | 0 |

<a id="t1255"></a>
### 0x1255 · 1D 17 byte · `idle_air_init_ect_curve`

- File offset 0x09255; read by function(s) 0x12E0E2 at 0x12E106
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 218 | 168 | 113 | 78 | 65 | 58 | 54 | 50 | 46 | 43 | 40 | 37 | 35 | 35 | 36 | 37 |

<a id="t1266"></a>
### 0x1266 · 1D 9 byte · `idle_air_init_load_curve`

- File offset 0x09266; read by function(s) 0x12E0E2 at 0x12E118
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 45 | 50 | 55 | 61 | 68 | 78 | 89 |

<a id="t127b"></a>
### 0x127B · 1D 17 byte · `idle_target_curve`

- File offset 0x0927B; read by function(s) 0x12E35A at 0x12E372
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 78 | 78 | 75 | 72 | 67 | 63 | 61 | 58 | 55 | 53 | 50 | 47 | 47 | 47 | 47 | 49 | 51 |

<a id="t128c"></a>
### 0x128C · 1D 17 byte · `idle_target_curve_alt`

- File offset 0x0928C; read by function(s) 0x12E35A at 0x12E390
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 88 | 83 | 78 | 73 | 68 | 72 | 60 | 58 | 56 | 54 | 51 | 49 | 47 | 47 | 47 | 49 | 52 |

<a id="t129d"></a>
### 0x129D · 1D 11 byte · `ign_idle_adv_ect`

- File offset 0x0929D; read by function(s) 0x12E5DC at 0x12E630
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 103 | 103 | 103 | 99 | 95 | 90 | 84 | 79 | 74 | 74 | 74 |

<a id="t12a8"></a>
### 0x12A8 · 1D 11 byte · `ign_idle_adv_ect_alt`

- File offset 0x092A8; read by function(s) 0x12E5DC at 0x12E64C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t12b3"></a>
### 0x12B3 · 1D 9 byte · Unidentified

- File offset 0x092B3; read by function(s) 0x12E5DC at 0x12E668
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t12bc"></a>
### 0x12BC · 1D 9 byte · Unidentified

- File offset 0x092BC; read by function(s) 0x12E5DC at 0x12E67E
- Rows: Mode target (byte) `0xe078`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 |

<a id="t1309"></a>
### 0x1309 · 2D 9x9 byte · `knk_step_map_lo`

- File offset 0x09309; read by function(s) 0x12F292 at 0x12F364
- Rows: computed in function (`RL3`); axis cal 0x13FC (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)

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

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 2 | 3 | 3 | 5 | 5 |

<a id="t1497"></a>
### 0x1497 · 1D 9 byte · `knk_freq_curve`

- File offset 0x09497; read by function(s) 0x12EF34 at 0x12EF4E
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 37 | 38 | 38 | 41 | 41 |

<a id="t14a0"></a>
### 0x14A0 · 1D 9 byte · `knk_freq_curve_mid`

- File offset 0x094A0; read by function(s) 0x12EF34 at 0x12EF6C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 39 | 40 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t14a9"></a>
### 0x14A9 · 1D 9 byte · `knk_freq_curve_high`

- File offset 0x094A9; read by function(s) 0x12EF34 at 0x12EF80
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 38 | 38 | 38 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t14bc"></a>
### 0x14BC · 2D 20x5 byte · `knk_gain_map`

- File offset 0x094BC; read by function(s) 0x12EF34 at 0x12F1D2
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AF7 (b, 5 pts)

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
### 0x154A · 1D 9 byte · Unidentified

- File offset 0x0954A; read by function(s) 0x12F738 at 0x12F78C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 8 | 8 | 10 | 14 | 16 | 5 | 5 |

<a id="t1564"></a>
### 0x1564 · 1D 9 byte · `lam_bias_load`

- File offset 0x09564; read by function(s) 0x13094C at 0x1309E8
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 90 | 80 | 76 | 72 | 68 | 68 | 68 |

<a id="t156d"></a>
### 0x156D · 1D 9 byte · `lam_bias_load_hot`

- File offset 0x0956D; read by function(s) 0x13094C at 0x130A00
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 90 | 80 | 72 | 64 | 60 | 60 | 60 |

<a id="t157b"></a>
### 0x157B · 1D 9 byte · `lam_int_rpm`

- File offset 0x0957B; read by function(s) 0x130E64 at 0x130E96
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 64 | 90 | 128 | 144 | 171 | 194 | 204 | 204 |

<a id="t1584"></a>
### 0x1584 · 1D 9 byte · `lam_int_load`

- File offset 0x09584; read by function(s) 0x130E64 at 0x130EA8
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 45 | 45 | 45 | 55 | 70 | 80 | 70 | 60 | 60 |

<a id="t158f"></a>
### 0x158F · 1D 9 byte · `lam_pjump_rpm`

- File offset 0x0958F; read by function(s) 0x13075C at 0x1307E2
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 13 | 14 | 15 | 16 | 18 | 18 | 18 | 18 | 18 |

<a id="t159a"></a>
### 0x159A · 1D 9 byte · `lam_pjump_trans_a`

- File offset 0x0959A; read by function(s) 0x13075C at 0x1307CC
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15a3"></a>
### 0x15A3 · 1D 9 byte · `lam_pjump_trans_b`

- File offset 0x095A3; read by function(s) 0x13075C at 0x1307A2
- Rows: computed in function (`RL7`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15ae"></a>
### 0x15AE · 1D 20 byte · `lam_fullload_target`

- File offset 0x095AE; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 150 | 166 | 171 | 197 | 208 | 245 | 245 | 255 |

<a id="t15c2"></a>
### 0x15C2 · 1D 20 byte · `lam_fullload_target_alt`

- File offset 0x095C2; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Dormant (FD50.0 branch).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15de"></a>
### 0x15DE · 1D 9 byte · `lam_fullload_delay`

- File offset 0x095DE; read by function(s) 0x130812 at 0x1308A2
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 64 | 64 | 29 | 4 | 3 | 0 |

<a id="t15ea"></a>
### 0x15EA · 1D 9 byte · `lam_test_step_rpm`

- File offset 0x095EA; read by function(s) 0x130BC4 at 0x130BF6, 0x130C52
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t15f3"></a>
### 0x15F3 · 1D 9 byte · `lam_test_step_load`

- File offset 0x095F3; read by function(s) 0x130BC4 at 0x130C08, 0x130C64
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t160e"></a>
### 0x160E · 2D 9x9 byte · `lam_rear_target_map`

- File offset 0x0960E; read by function(s) 0x12F9D8 at 0x12FA18
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM zoom (byte) `0xe16a`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 156 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t1693"></a>
### 0x1693 · 1D 9 byte · `lam_heater2_map_limit`

- File offset 0x09693; read by function(s) 0x1315AC at 0x1317C4
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t16ae"></a>
### 0x16AE · 1D 9 byte · `load_flow_gain_rpm`

- File offset 0x096AE; read by function(s) 0x131BB6 at 0x131C58
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 130 | 150 | 160 | 170 | 180 | 190 | 190 | 190 | 190 |

<a id="t16b7"></a>
### 0x16B7 · 1D 9 byte · `load_flow_gain_rpm_alt`

- File offset 0x096B7; read by function(s) 0x131BB6 at 0x131C76
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 205 | 183 | 179 | 170 | 167 | 167 | 166 | 170 |

<a id="t16c0"></a>
### 0x16C0 · 1D 9 byte · `load_pred_map_max`

- File offset 0x096C0; read by function(s) 0x131F8A at 0x131F9A
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 245 | 228 | 209 | 197 | 190 | 183 | 181 |

<a id="t16c9"></a>
### 0x16C9 · 1D 9 byte · `load_lead_gain_load`

- File offset 0x096C9; read by function(s) 0x131BB6 at 0x131D6E
- Rows: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 254 | 250 |

<a id="t16d2"></a>
### 0x16D2 · 1D 9 byte · `load_lead_gain_decel`

- File offset 0x096D2; read by function(s) 0x131BB6 at 0x131D46
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 26 | 26 | 26 | 26 | 26 | 26 | 28 | 29 | 30 |

<a id="t16db"></a>
### 0x16DB · 1D 9 byte · `load_lead_gain_accel`

- File offset 0x096DB; read by function(s) 0x131BB6 at 0x131D16
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 7 | 10 | 12 | 15 | 18 | 21 | 25 | 26 |

<a id="t16e7"></a>
### 0x16E7 · 1D 9 byte · `load_pred_curve`

- File offset 0x096E7; read by function(s) 0x131E9E at 0x131F62
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 78 | 128 | 167 | 195 | 217 | 236 | 243 | 249 | 255 |

<a id="t1733"></a>
### 0x1733 · 1D 9 byte · `crank_crank_rpm_vs_clt`

- File offset 0x09733; read by function(s) 0x13220C at 0x13221C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 50 | 60 | 88 | 100 | 120 | 123 | 128 | 128 | 128 |

<a id="t173f"></a>
### 0x173F · 1D 9 byte · `ign_crank_adv_warm`

- File offset 0x0973F; read by function(s) 0x1321A6 at 0x1321E0
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 84 | 84 | 84 | 85 | 86 | 87 | 88 | 89 | 90 |

<a id="t1748"></a>
### 0x1748 · 1D 9 byte · `ign_crank_adv_cold`

- File offset 0x09748; read by function(s) 0x1321A6 at 0x1321F6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 74 | 74 | 79 | 87 | 95 | 103 | 106 | 106 | 106 |

<a id="t1752"></a>
### 0x1752 · 1D 9 byte · `crank_map_filt_coef`

- File offset 0x09752; read by function(s) 0x131FF0, 0x13215E at 0x132038, 0x13216C
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 251 | 220 | 186 | 160 | 139 | 122 | 109 | 99 |

<a id="t175f"></a>
### 0x175F · 1D 9 byte · `idle_decel_accel_tbl`

- File offset 0x0975F; read by function(s) 0x132414 at 0x132476
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 90 | 60 | 30 | 20 | 40 | 70 | 100 | 125 |

<a id="t1768"></a>
### 0x1768 · 1D 9 byte · `idle_decel_coolant_tbl`

- File offset 0x09768; read by function(s) 0x132414 at 0x132488
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 180 | 180 | 180 | 180 | 190 | 210 | 210 | 210 |

<a id="t1771"></a>
### 0x1771 · 1D 9 byte · `idle_decel_persist_tbl`

- File offset 0x09771; read by function(s) 0x132414 at 0x1324A8
- Rows: `0xe16d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 224 | 160 | 64 | 0 | 0 |

<a id="t177e"></a>
### 0x177E · 1D 9 byte · `idle_decel_persist_rpm_tbl`

- File offset 0x0977E; read by function(s) 0x1324EC at 0x132532
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 122 | 122 | 122 | 122 | 128 | 134 | 134 | 134 | 134 |

<a id="t17f0"></a>
### 0x17F0 · 1D 17 byte · `diag_catmon_setpoint_tbl`

- File offset 0x097F0; read by function(s) 0x1333D2 at 0x133546
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 62 | 60 | 54 | 45 | 41 | 40 | 39 | 38 | 38 | 36 | 35 | 34 | 32 | 30 | 28 | 26 | 24 |

<a id="t1801"></a>
### 0x1801 · 1D 17 byte · `diag_catmon_threshold_tbl`

- File offset 0x09801; read by function(s) 0x1333D2 at 0x13399C
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 23 | 23 | 22 | 20 | 19 | 18 | 17 | 17 | 16 | 15 | 15 | 14 | 12 | 12 | 12 | 12 | 12 |

<a id="t1815"></a>
### 0x1815 · 2D 20x9 byte · Unidentified

- File offset 0x09815; read by function(s) 0x133FB0 at 0x134006
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load (byte) `0xe26c`; axis prog 0x5ADB (b, 9 pts)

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
### 0x18C9 · 1D 9 byte · Unidentified

- File offset 0x098C9; read by function(s) 0x133FB0 at 0x133FEA
- Rows: `0xe281` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t18d2"></a>
### 0x18D2 · 1D 17 byte · Unidentified

- File offset 0x098D2; read by function(s) 0x133FB0 at 0x134032
- Rows: `0xe18d` (unidentified); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 5 | 9 | 17 | 17 | 25 | 40 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t18e3"></a>
### 0x18E3 · 1D 17 byte · Unidentified

- File offset 0x098E3; read by function(s) 0x133FB0 at 0x134056
- Rows: `0xe18d` (unidentified); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t1999"></a>
### 0x1999 · 1D 9 byte · Unidentified

- File offset 0x09999; read by function(s) 0x13573A at 0x1358B4
- Rows: `0xe1c5` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t19a2"></a>
### 0x19A2 · 1D 9 byte · Unidentified

- File offset 0x099A2; read by function(s) 0x13573A at 0x1358CC
- Rows: `0xe1c5` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t19ab"></a>
### 0x19AB · 1D 17 byte · Unidentified

- File offset 0x099AB; read by function(s) 0x13573A at 0x1358F8
- Rows: computed in function (`RL7`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 |

<a id="t19d0"></a>
### 0x19D0 · 1D 10 byte · Unidentified

- File offset 0x099D0; read by function(s) 0x13597C at 0x1359D4
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x29C0 (w, 10 pts)

| 1400 | 1800 | 2000 | 2200 | 2500 | 2800 | 3000 | 3300 | 3800 | 4000 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 |

<a id="t19dd"></a>
### 0x19DD · 1D 9 byte · Unidentified

- File offset 0x099DD; read by function(s) 0x1363D6 at 0x1363E4
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 32 | 24 | 17 | 11 | 5 | 0 | 0 | 0 |

<a id="t19e6"></a>
### 0x19E6 · 1D 17 byte · Unidentified

- File offset 0x099E6; read by function(s) 0x1363D6 at 0x1363F8
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 48 | 51 | 51 | 51 | 53 | 53 | 53 | 53 | 56 | 58 | 59 | 64 | 70 | 76 | 83 | 88 |

<a id="t19f7"></a>
### 0x19F7 · 1D 11 byte · Unidentified

- File offset 0x099F7; read by function(s) 0x135C52 at 0x135E8A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t1a02"></a>
### 0x1A02 · 2D 20x9 byte · Unidentified

- File offset 0x09A02; read by function(s) 0x135C52 at 0x135EA4
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis prog 0x5ADB (b, 9 pts)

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
### 0x1AB6 · 2D 9x5 byte · Unidentified

- File offset 0x09AB6; read by function(s) 0x135C52 at 0x135EBC
- Rows: 0xE43A scaled (byte) `0xe1cf`; axis prog 0x5ACD (equidistant step 32, 9 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis prog 0x5ACE (equidistant step 64, 5 pts)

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
### 0x1B07 · 1D 13 byte · Load / air-mass conversion

- File offset 0x09B07; read by function(s) 0x1365E6 at 0x136604
- Rows: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 4 | 4 | 5 | 6 | 8 | 11 | 13 | 17 | 19 | 22 | 26 | 41 | 55 |

<a id="t1b15"></a>
### 0x1B15 · 1D 13 byte · Load / air-mass conversion

- File offset 0x09B15; read by function(s) 0x1365E6 at 0x136756
- Rows: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 60 | 60 | 60 | 70 | 100 | 140 | 160 | 170 | 190 | 200 | 210 | 210 |

<a id="t1b2d"></a>
### 0x1B2D · 1D 17 byte · Unidentified

- File offset 0x09B2D; read by function(s) 0x136A60 at 0x136A90
- Rows: computed in function (`RL4`); axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b48"></a>
### 0x1B48 · 1D 17 byte · Unidentified

- File offset 0x09B48; read by function(s) 0x137110 at 0x137288
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b59"></a>
### 0x1B59 · 1D 17 byte · Unidentified

- File offset 0x09B59; read by function(s) 0x137110 at 0x1372B0
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 12 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 | 0 | 0 |

<a id="t1b6a"></a>
### 0x1B6A · 1D 17 byte · Unidentified

- File offset 0x09B6A; read by function(s) 0x137110 at 0x1372CE
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b7b"></a>
### 0x1B7B · 1D 17 byte · Unidentified

- File offset 0x09B7B; read by function(s) 0x137110 at 0x1371A4
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b8c"></a>
### 0x1B8C · 1D 17 byte · Unidentified

- File offset 0x09B8C; read by function(s) 0x137110 at 0x1371CC
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 56 | 5 | 10 | 10 | 10 | 10 | 10 | 9 | 9 | 9 | 5 | 5 | 5 | 5 | 5 | 4 | 0 |

<a id="t1b9d"></a>
### 0x1B9D · 1D 17 byte · Unidentified

- File offset 0x09B9D; read by function(s) 0x137110 at 0x1371EA
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bae"></a>
### 0x1BAE · 1D 17 byte · Unidentified

- File offset 0x09BAE; read by function(s) 0x137110 at 0x13721A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bbf"></a>
### 0x1BBF · 1D 17 byte · Unidentified

- File offset 0x09BBF; read by function(s) 0x137110 at 0x137242
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 15 | 12 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t1bd0"></a>
### 0x1BD0 · 1D 17 byte · Unidentified

- File offset 0x09BD0; read by function(s) 0x137110 at 0x137260
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1be1"></a>
### 0x1BE1 · 1D 17 byte · Unidentified

- File offset 0x09BE1; read by function(s) 0x137110 at 0x137136
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bf2"></a>
### 0x1BF2 · 1D 17 byte · Unidentified

- File offset 0x09BF2; read by function(s) 0x137110 at 0x13715E
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |

<a id="t1c03"></a>
### 0x1C03 · 1D 17 byte · Unidentified

- File offset 0x09C03; read by function(s) 0x137110 at 0x13717C
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c18"></a>
### 0x1C18 · 1D 17 byte · Unidentified

- File offset 0x09C18; read by function(s) 0x13738A at 0x1373CA
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 6 | 6 | 6 | 6 | 6 | 5 | 5 | 5 | 5 | 5 | 4 | 3 | 2 | 1 | 0 |

<a id="t1c29"></a>
### 0x1C29 · 1D 17 byte · Unidentified

- File offset 0x09C29; read by function(s) 0x13738A at 0x13743C
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c3c"></a>
### 0x1C3C · 1D 17 byte · Unidentified

- File offset 0x09C3C; read by function(s) 0x13738A at 0x1373DC
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c4d"></a>
### 0x1C4D · 1D 17 byte · Unidentified

- File offset 0x09C4D; read by function(s) 0x13738A at 0x13744E
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c64"></a>
### 0x1C64 · 1D 17 byte · Unidentified

- File offset 0x09C64; read by function(s) 0x1372E0 at 0x13734E
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c75"></a>
### 0x1C75 · 1D 17 byte · Unidentified

- File offset 0x09C75; read by function(s) 0x1372E0 at 0x137300
- Rows: Time since start /16 (byte) `0xe1ea`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c86"></a>
### 0x1C86 · 1D 17 byte · Unidentified

- File offset 0x09C86; read by function(s) 0x1372E0 at 0x137370
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c97"></a>
### 0x1C97 · 1D 17 byte · Unidentified

- File offset 0x09C97; read by function(s) 0x1372E0 at 0x137322
- Rows: Time since start /32 (byte) `0xe1eb`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cb8"></a>
### 0x1CB8 · 1D 9 byte · Unidentified

- File offset 0x09CB8; read by function(s) 0x13749E at 0x137658
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 8 | 16 | 16 | 16 |

<a id="t1cc6"></a>
### 0x1CC6 · 1D 9 byte · `fuel_restart_factor_curve`

- File offset 0x09CC6; read by function(s) 0x1377EE, 0x13799C at 0x137838, 0x1379F4
- Rows: `0xe6bf` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 8 | 20 | 50 | 86 | 130 | 180 | 224 | 255 |

<a id="t1cd4"></a>
### 0x1CD4 · 1D 9 byte · Unidentified

- File offset 0x09CD4; read by function(s) 0x1378A2 at 0x1378F6
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 145 | 190 | 255 |

<a id="t1ce4"></a>
### 0x1CE4 · 1D 9 byte · Unidentified

- File offset 0x09CE4; read by function(s) 0x137A48 at 0x137B46
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cf4"></a>
### 0x1CF4 · 1D 9 byte · Unidentified

- File offset 0x09CF4; read by function(s) 0x137CAE at 0x137CBE
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1cfe"></a>
### 0x1CFE · 1D 17 byte · `ign_iat_corr_curve`

- File offset 0x09CFE; read by function(s) 0x138B18 at 0x138B28
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 142 | 136 | 133 | 131 | 128 | 128 | 123 | 118 | 115 | 113 | 113 | 113 | 113 | 113 | 113 |

<a id="t1d1c"></a>
### 0x1D1C · 1D 9 byte · Unidentified

- File offset 0x09D1C; read by function(s) 0x138F5A at 0x138FDA, 0x138FFE
- Rows: `0xe231` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d25"></a>
### 0x1D25 · 1D 9 byte · Unidentified

- File offset 0x09D25; read by function(s) 0x138F5A at 0x13905C
- Rows: RPM zoom 2 (byte) `0xe232`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 |

<a id="t1d38"></a>
### 0x1D38 · 1D 9 byte · Unidentified

- File offset 0x09D38; read by function(s) 0x138F5A at 0x13920C
- Rows: RPM zoom 2 (byte) `0xe232`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d41"></a>
### 0x1D41 · 1D 9 byte · Unidentified

- File offset 0x09D41; read by function(s) 0x138F5A at 0x1391B2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d4e"></a>
### 0x1D4E · 1D 11 byte · `inj_prime_clt`

- File offset 0x09D4E; read by function(s) 0x1392EE at 0x13934E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 58 | 57 | 43 | 25 | 10 | 7 | 5 | 3 | 3 | 3 |

<a id="t1d59"></a>
### 0x1D59 · 1D 9 byte · `inj_prime_batt`

- File offset 0x09D59; read by function(s) 0x1392EE at 0x1393CE
- Rows: `0xe27d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1d62"></a>
### 0x1D62 · 1D 17 byte · `fuel_crank_clt`

- File offset 0x09D62; read by function(s) 0x1393E8 at 0x13942A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 158 | 150 | 131 | 92 | 47 | 26 | 15 | 13 | 11 | 10 | 8 | 6 | 5 | 5 | 4 | 4 | 4 |

<a id="t1d73"></a>
### 0x1D73 · 1D 9 byte · `fuel_crank_rpm`

- File offset 0x09D73; read by function(s) 0x1393E8 at 0x139460
- Rows: computed in function (`RL6`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 252 | 225 | 200 | 180 | 120 | 90 | 80 | 80 | 80 |

<a id="t1d7c"></a>
### 0x1D7C · 1D 17 byte · `fuel_crank_decay`

- File offset 0x09D7C; read by function(s) 0x139526 at 0x13953E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 160 | 125 | 80 | 40 | 26 | 24 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 |

<a id="t1d8d"></a>
### 0x1D8D · 1D 9 byte · `fuel_crank_batt`

- File offset 0x09D8D; read by function(s) 0x1393E8 at 0x1394AA
- Rows: `0xe27d` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1d97"></a>
### 0x1D97 · 1D 20 byte · `inj_eoi_angle_b`

- File offset 0x09D97; read by function(s) 0x13959A at 0x1395A2
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 180 | 200 | 210 | 216 | 222 | 223 | 224 | 225 | 227 | 230 | 231 | 232 | 234 | 236 | 239 | 240 | 240 |

<a id="t1dab"></a>
### 0x1DAB · 1D 20 byte · `inj_eoi_angle_a`

- File offset 0x09DAB; read by function(s) 0x13959A at 0x1395B8
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 167 | 167 | 167 | 167 | 167 | 171 | 174 | 170 | 168 | 168 | 168 | 168 | 168 | 168 | 168 | 169 | 171 | 173 | 175 | 177 |

<a id="t1dc5"></a>
### 0x1DC5 · 1D 9 byte · Unidentified

- File offset 0x09DC5; read by function(s) 0x1395EC at 0x13963A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1dce"></a>
### 0x1DCE · 1D 9 byte · `fuel_cut_resume_step`

- File offset 0x09DCE; read by function(s) 0x1397E4 at 0x1398C2
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 19 | 19 | 19 | 25 | 25 | 25 | 10 | 0 | 0 |

<a id="t1dd8"></a>
### 0x1DD8 · 1D 9 byte · `inj_start_events`

- File offset 0x09DD8; read by function(s) 0x13992A at 0x1399CA, 0x139B10
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 |

<a id="t1de9"></a>
### 0x1DE9 · 2D 9x9 byte · `inj_pair_split_b_map`

- File offset 0x09DE9; read by function(s) 0x139BA0 at 0x139E58
- Rows: computed in function (`RL5`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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
### 0x1E3A · 2D 9x9 byte · `inj_pair_split_a_map`

- File offset 0x09E3A; read by function(s) 0x139BA0 at 0x139E3E
- Rows: computed in function (`RL5`); axis prog 0x5AC7 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe169`; axis prog 0x5AC8 (equidistant step 32, 9 pts)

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
### 0x1E8E · 1D 9 byte · `inj_pair_split_a_clt2`

- File offset 0x09E8E; read by function(s) 0x139BA0 at 0x139DC6
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 115 | 115 | 115 | 115 | 115 | 117 | 120 | 120 | 120 |

<a id="t1e97"></a>
### 0x1E97 · 1D 9 byte · `inj_pair_split_b_clt2`

- File offset 0x09E97; read by function(s) 0x139BA0 at 0x139DDA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 140 | 140 | 140 | 140 | 140 | 138 | 135 | 135 | 135 |

<a id="t1ea0"></a>
### 0x1EA0 · 1D 9 byte · `inj_pair_split_a_clt`

- File offset 0x09EA0; read by function(s) 0x139BA0 at 0x139DF0
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 102 | 102 | 102 | 102 | 108 | 108 | 112 | 115 | 115 |

<a id="t1ea9"></a>
### 0x1EA9 · 1D 9 byte · `inj_pair_split_b_clt`

- File offset 0x09EA9; read by function(s) 0x139BA0 at 0x139E04
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 130 | 133 | 135 | 135 |

<a id="t1eb2"></a>
### 0x1EB2 · 1D 9 byte · `inj_pair_split_b_cold`

- File offset 0x09EB2; read by function(s) 0x139BA0 at 0x139FD8
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 112 | 77 | 64 | 64 | 64 | 64 | 64 | 64 | 64 |

<a id="t1ebb"></a>
### 0x1EBB · 1D 9 byte · `inj_pair_split_a_cold`

- File offset 0x09EBB; read by function(s) 0x139BA0 at 0x139FC2
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1ec7"></a>
### 0x1EC7 · 2D 5x5 byte · `fuel_film_mass_map_1`

- File offset 0x09EC7; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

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

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 20 | 31 | 41 | 52 | 59 |
| **1200** | 19 | 29 | 38 | 49 | 56 |
| **1800** | 19 | 27 | 35 | 43 | 48 |
| **2800** | 19 | 25 | 32 | 37 | 40 |
| **4000** | 18 | 24 | 29 | 33 | 36 |

<a id="t1f44"></a>
### 0x1F44 · 2D 5x5 byte · `fuel_film_tau_map_1`

- File offset 0x09F44; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 27 | 25 | 23 | 21 | 21 |
| **1200** | 30 | 28 | 26 | 24 | 24 |
| **1800** | 33 | 31 | 29 | 27 | 27 |
| **2800** | 34 | 34 | 34 | 34 | 34 |
| **4000** | 35 | 35 | 35 | 35 | 35 |

<a id="t1f5d"></a>
### 0x1F5D · 2D 5x5 byte · `fuel_film_tau_map_2`

- File offset 0x09F5D; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 30 | 28 | 26 | 26 | 26 |
| **1200** | 34 | 32 | 30 | 30 | 30 |
| **1800** | 34 | 34 | 34 | 34 | 34 |
| **2800** | 36 | 36 | 36 | 36 | 36 |
| **4000** | 37 | 37 | 37 | 37 | 37 |

<a id="t1f76"></a>
### 0x1F76 · 2D 5x5 byte · `fuel_film_tau_map_3`

- File offset 0x09F76; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 33 | 31 | 29 | 28 | 28 |
| **1200** | 35 | 33 | 31 | 30 | 30 |
| **1800** | 37 | 35 | 34 | 34 | 34 |
| **2800** | 38 | 38 | 38 | 38 | 38 |
| **4000** | 39 | 39 | 39 | 39 | 39 |

<a id="t1f8f"></a>
### 0x1F8F · 2D 5x5 byte · `fuel_film_tau_map_4`

- File offset 0x09F8F; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 32 | 32 | 32 | 32 | 32 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 40 | 40 | 40 | 40 | 40 |
| **4000** | 41 | 41 | 41 | 41 | 41 |

<a id="t1fa8"></a>
### 0x1FA8 · 2D 5x5 byte · `fuel_film_tau_map_5`

- File offset 0x09FA8; read by function(s) 0x13A2B8 at 0x13A344
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2EC0 (w, 5 pts)
- Columns: Load for transients (byte) `0xe164`; axis prog 0x5AF7 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 34 | 34 | 34 | 34 | 34 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 42 | 42 | 42 | 42 | 42 |
| **4000** | 43 | 43 | 43 | 43 | 43 |

<a id="t1fc1"></a>
### 0x1FC1 · 1D 17 byte · Warm-up (coolant-banded maps)

- File offset 0x09FC1; read by function(s) 0x13A2B8 at 0x13A50A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 170 | 140 | 118 | 103 | 93 | 85 | 76 | 65 | 54 | 42 | 32 | 27 | 23 | 19 | 19 | 19 | 19 |

<a id="t1fd2"></a>
### 0x1FD2 · 1D 17 byte · `fuel_film_gain_decel`

- File offset 0x09FD2; read by function(s) 0x13A2B8 at 0x13A52A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 61 | 56 | 51 | 46 | 41 | 36 | 31 | 26 | 21 | 16 | 13 | 9 | 6 | 4 | 4 | 4 | 4 |

<a id="t1fe3"></a>
### 0x1FE3 · 1D 17 byte · `fuel_film_tau_decel`

- File offset 0x09FE3; read by function(s) 0x13A2B8 at 0x13A53E
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 49 | 49 | 49 | 49 | 49 | 49 | 50 | 51 | 53 | 55 | 55 | 55 | 55 | 55 | 55 | 55 | 55 |

<a id="t1ff4"></a>
### 0x1FF4 · 1D 9 byte · `fuel_film_crank_window`

- File offset 0x09FF4; read by function(s) 0x13A586 at 0x13A662
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 4 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |

<a id="t1ffd"></a>
### 0x1FFD · 1D 17 byte · `fuel_film_tipin_extra`

- File offset 0x09FFD; read by function(s) 0x13A2B8 at 0x13A4BE, 0x13A4DA
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 231 | 149 | 99 | 64 | 30 | 12 | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2021"></a>
### 0x2021 · 1D 9 byte · `fuel_trans_as_add`

- File offset 0x0A021; read by function(s) 0x13A586 at 0x13A7CA
- Rows: After-start timer (byte) `0xe260`; axis cal 0x2017 (b, 9 pts)

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t202a"></a>
### 0x202A · 1D 9 byte · `fuel_trans_as_sub`

- File offset 0x0A02A; read by function(s) 0x13A586 at 0x13A7E8
- Rows: After-start timer (byte) `0xe260`; axis cal 0x2017 (b, 9 pts)

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2037"></a>
### 0x2037 · 1D 17 byte · `fuel_afterstart_clt`

- File offset 0x0A037; read by function(s) 0x13AA00 at 0x13AAB0
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 245 | 237 | 190 | 145 | 110 | 78 | 60 | 46 | 35 | 33 | 31 | 29 | 31 | 31 | 31 | 31 |

<a id="t2048"></a>
### 0x2048 · 1D 17 byte · `fuel_afterstart_hot_iat`

- File offset 0x0A048; read by function(s) 0x13AA00 at 0x13AA8C
- Rows: Intake air temperature (byte) `0xe224`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 25 | 45 | 64 | 66 | 66 | 66 | 66 | 66 |

<a id="t205d"></a>
### 0x205D · 1D 11 byte · `fuel_afterstart_decay_period`

- File offset 0x0A05D; read by function(s) 0x13AA00, 0x13AD2A at 0x13AAF6, 0x13AD5C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ACF (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 9 | 8 | 8 | 7 | 7 | 7 | 7 | 6 | 6 | 6 |

<a id="t206d"></a>
### 0x206D · 1D 9 byte · `fuel_warmup_clt_alt`

- File offset 0x0A06D; read by function(s) 0x13AA00 at 0x13AB4A
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t2076"></a>
### 0x2076 · 1D 17 byte · `fuel_warmup_clt`

- File offset 0x0A076; read by function(s) 0x13AA00 at 0x13AB60
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 80 | 68 | 59 | 50 | 46 | 42 | 39 | 36 | 34 | 33 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t2089"></a>
### 0x2089 · 2D 20x9 byte · `fuel_warmup_load_map`

- File offset 0x0A089; read by function(s) 0x13AA00 at 0x13AB80
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w (index only), 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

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

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 175 | 153 | 130 | 108 | 90 | 75 | 55 | 40 | 26 | 13 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t214e"></a>
### 0x214E · 2D 20x9 byte · `fuel_fullload_enrich_map`

- File offset 0x0A14E; read by function(s) 0x13AA00 at 0x13AC16
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2550 (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe26b`; axis prog 0x5ADB (b, 9 pts)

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

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 148 | 146 | 143 | 141 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t2213"></a>
### 0x2213 · 1D 17 byte · `fuel_chargetemp_rpm`

- File offset 0x0A213; read by function(s) 0x13AA00 at 0x13ACC0
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 105 | 50 | 30 | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2224"></a>
### 0x2224 · 1D 9 byte · `fuel_chargetemp_map`

- File offset 0x0A224; read by function(s) 0x13AA00 at 0x13AC9E
- Rows: Engine load (byte) `0xe26c`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 78 | 143 | 173 | 173 | 168 | 168 | 163 | 158 |

<a id="t222e"></a>
### 0x222E · 1D 9 byte · `fuel_density_corr`

- File offset 0x0A22E; read by function(s) 0x13AA00 at 0x13AD10
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 153 | 139 | 124 | 112 | 103 | 96 | 89 | 83 | 78 |

<a id="t223a"></a>
### 0x223A · 1D 9 byte · Unidentified

- File offset 0x0A23A; read by function(s) 0x13B164 at 0x13B39C
- Rows: computed in function (`RL5`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 250 | 223 | 192 | 161 | 129 | 97 | 65 | 33 | 3 |

<a id="t225b"></a>
### 0x225B · 1D 9 byte · `sens_tps_fullload_curve`

- File offset 0x0A25B; read by function(s) 0x13B560 at 0x13B5EE
- Rows: computed in function (`RL4`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 124 | 132 | 136 | 144 | 145 | 145 | 148 | 152 | 153 |

<a id="t2267"></a>
### 0x2267 · 1D 9 byte · `load_baro_idle_offset`

- File offset 0x0A267; read by function(s) 0x13AE66 at 0x13AEC2
- Rows: RPM zoom (byte) `0xe16a`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 2 | 3 | 4 | 4 | 5 | 6 |

<a id="t2271"></a>
### 0x2271 · 1D 9 byte · `sens_tps_subst_curve`

- File offset 0x0A271; read by function(s) 0x13B560 at 0x13B582
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 10 | 40 | 50 | 61 | 80 | 112 | 192 | 192 |

<a id="t227d"></a>
### 0x227D · 1D 9 byte · `load_map_plaus`

- File offset 0x0A27D; read by function(s) 0x13AE66 at 0x13AF4E
- Rows: `0xe27b` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 26 | 32 | 38 | 45 | 52 | 59 | 65 | 72 | 79 |

<a id="t228e"></a>
### 0x228E · 1D 9 byte · `batt_adapt_out_curve`

- File offset 0x0A28E; read by function(s) 0x13B802 at 0x13B80E
- Rows: `0xe6c2` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 53 | 52 | 51 | 50 | 49 | 48 | 47 | 47 |

<a id="t2297"></a>
### 0x2297 · 1D 9 byte · `inj_deadtime_batt`

- File offset 0x0A297; read by function(s) 0x13B64A at 0x13B65C
- Rows: computed in function (`(shr r14,#0x8)`); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 137 | 108 | 83 | 58 | 41 | 24 | 12 | 0 |

<a id="t22a0"></a>
### 0x22A0 · 1D 17 byte · `load_lowflag_thr_hi_curve`

- File offset 0x0A2A0; read by function(s) 0x13B818, 0x13B84E at 0x13B838, 0x13B870
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22b1"></a>
### 0x22B1 · 1D 17 byte · `load_lowflag_thr_lo_curve`

- File offset 0x0A2B1; read by function(s) 0x13B84E at 0x13B888
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC3 (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22cc"></a>
### 0x22CC · 1D 9 byte · `vss_plaus_load_curve`

- File offset 0x0A2CC; read by function(s) 0x13BC02 at 0x13BC9A
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t22e4"></a>
### 0x22E4 · 1D 9 byte · `vss_speed_ratelimit_curve`

- File offset 0x0A2E4; read by function(s) 0x13BD42 at 0x13BE6C
- Rows: `0xe281` (unidentified); axis prog 0x5AC2 (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 7 | 5 | 2 | 2 | 1 | 1 | 1 | 1 |

<a id="t22fb"></a>
### 0x22FB · 2D 9x9 byte · `ign_altmode_enable_map`

- File offset 0x0A2FB; read by function(s) 0x13C03E at 0x13C082
- Rows: RPM x8 (word) `0xe43e`; axis cal 0x2F2A (w, 9 pts)
- Columns: computed in function (`RL7`); axis prog 0x5ADB (b, 9 pts)
- All zeros in this calibration. Used by the probable knock function.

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

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t27e2"></a>
### 0x27E2 · 1D 9 word · `knk_diag_noise_curve`

- File offset 0x0A7E2; read by function(s) 0x12F738 at 0x12F816
- Rows: RPM / 32 (byte) `0xe169`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 12 | 14 | 19 | 7 | 0 | 0 |

<a id="t27f4"></a>
### 0x27F4 · 1D 9 word · `lam_cl_delay_clt`

- File offset 0x0A7F4; read by function(s) 0x130026 at 0x130120
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1367 | 1172 | 586 | 117 | 98 | 94 | 94 | 94 | 94 |

<a id="t2812"></a>
### 0x2812 · 1D 17 word · `lam_int_window_lo`

- File offset 0x0A812; read by function(s) 0x130E64 at 0x130EC6
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2834"></a>
### 0x2834 · 1D 17 word · `lam_int_window_hi`

- File offset 0x0A834; read by function(s) 0x130E64 at 0x130EDC
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2862"></a>
### 0x2862 · 1D 9 word · `lam_rear_delay_clt_curve`

- File offset 0x0A862; read by function(s) 0x12FD5A at 0x12FD7C
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65000 | 33000 | 13000 | 6000 | 6000 | 6000 | 6000 | 6000 | 6000 |

<a id="t288c"></a>
### 0x288C · 1D 9 word · `lam_heater2_delay`

- File offset 0x0A88C; read by function(s) 0x1315AC at 0x131840
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60000 | 30000 | 11500 | 4500 | 4500 | 4500 | 4500 | 4500 | 4500 |

<a id="t28b6"></a>
### 0x28B6 · 1D 17 word · `load_throttle_area`

- File offset 0x0A8B6; read by function(s) 0x131BB6 at 0x131BD0
- Rows: Idle-related target (byte) `0xe26e`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 512 | 2560 | 5888 | 9984 | 15360 | 22528 | 30976 | 39680 | 49152 | 58112 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t28d8"></a>
### 0x28D8 · 1D 9 word · `load_iac_area`

- File offset 0x0A8D8; read by function(s) 0x131BB6 at 0x131BE8
- Rows: computed in function (`(shr r13,#0x8)`); axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 20480 | 37120 | 55552 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t296c"></a>
### 0x296C · 1D 17 word · Unidentified

- File offset 0x0A96C; read by function(s) 0x135188 at 0x135362
- Rows: Air charge snapshot (byte) `0xe1bb`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t298e"></a>
### 0x298E · 1D 17 word · Unidentified

- File offset 0x0A98E; read by function(s) 0x135188 at 0x135378
- Rows: Air charge snapshot (byte) `0xe1bb`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t29e6"></a>
### 0x29E6 · 2D 17x13 word · Load / air-mass conversion

- File offset 0x0A9E6; read by function(s) 0x1365E6 at 0x13666A
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AE5 (b, 17 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AEB (b, 13 pts)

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
### 0x2BA0 · 2D 17x13 word · Load / air-mass conversion

- File offset 0x0ABA0; read by function(s) 0x1365E6 at 0x136690
- Rows: Air-mass related (byte) `0xe1ce`; axis prog 0x5AE5 (b, 17 pts)
- Columns: Load sensor raw / 4 (byte) `0xf76d`; axis cal 0x1AF9 (b, 13 pts)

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
### 0x2D68 · 1D 17 word · Start / cranking

- File offset 0x0AD68; read by function(s) 0x136F84 at 0x13701A
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 9000 | 9000 | 9000 | 9000 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d8a"></a>
### 0x2D8A · 1D 17 word · Start / cranking

- File offset 0x0AD8A; read by function(s) 0x136F84 at 0x137044
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2dac"></a>
### 0x2DAC · 1D 17 word · Start / cranking

- File offset 0x0ADAC; read by function(s) 0x136F84 at 0x13706E
- Rows: Coolant at start, rescaled (byte) `0xe2bf`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2dce"></a>
### 0x2DCE · 1D 17 word · Start / cranking

- File offset 0x0ADCE; read by function(s) 0x136F84 at 0x1370C6
- Rows: Coolant at start (byte) `0xe1e3`; axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2df0"></a>
### 0x2DF0 · 1D 17 word · Start / cranking

- File offset 0x0ADF0; read by function(s) 0x136F84 at 0x136FEE
- Rows: computed in function (`RL4`); axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2e68"></a>
### 0x2E68 · 1D 33 word · `sens_coolant_curve`

- File offset 0x0AE68; read by function(s) desc6048 at 0x138CED
- Rows: A/D raw 0xF98C (10-bit) `[0xf98c]`; axis cal 0x2E24 (w, 33 pts)
- Coolant thermistor curve: A/D counts (axis 0x2E24) -> 16-bit temperature value.

| 5 | 12 | 16 | 21 | 28 | 37 | 49 | 64 | 84 | 110 | 145 | 188 | 249 | 336 | 574 | 657 | 721 | 772 | 813 | 846 | 873 | 896 | 916 | 931 | 944 | 955 | 964 | 972 | 979 | 985 | 990 | 994 | 995 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2816 | 4044 | 5320 | 6691 | 8142 | 9613 | 11148 | 12733 | 14469 | 16317 | 18261 | 20543 | 23414 | 30533 | 33331 | 35738 | 38017 | 40114 | 42144 | 44066 | 46067 | 48062 | 49894 | 51722 | 53608 | 55376 | 57278 | 59197 | 61198 | 63122 | 64977 | 65535 |

<a id="t2ecc"></a>
### 0x2ECC · 1D 9 word · `fuel_film_deadband_crank`

- File offset 0x0AECC; read by function(s) 0x13A586 at 0x13A684
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 216 | 192 | 84 | 70 | 56 | 39 | 21 | 21 | 21 |

<a id="t2ede"></a>
### 0x2EDE · 1D 9 word · `fuel_film_deadband_up`

- File offset 0x0AEDE; read by function(s) 0x13A586 at 0x13A6A8
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 42 | 35 | 25 | 23 | 10 | 10 | 10 |

<a id="t2ef0"></a>
### 0x2EF0 · 1D 9 word · `fuel_film_deadband_down`

- File offset 0x0AEF0; read by function(s) 0x13A586 at 0x13A6C2
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 40 | 30 | 22 | 15 | 10 | 10 | 10 |

<a id="t2f02"></a>
### 0x2F02 · 1D 9 word · `fuel_film_tipin_thresh_2`

- File offset 0x0AF02; read by function(s) 0x13A2B8 at 0x13A480
- Rows: Coolant temperature (byte) `0xe225`; axis prog 0x5ADB (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 300 | 300 | 300 | 600 | 600 | 600 | 600 | 600 | 600 |

<a id="t2f40"></a>
### 0x2F40 · 1D 17 word · Unidentified

- File offset 0x0AF40; read by function(s) 0x13C328 at 0x13C494
- Rows: computed in function (`RL6`); axis prog 0x5AE5 (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t5fa0"></a>
### prog 0x5FA0 · 1D 33 word · Intake air temperature sensor

- File offset 0x11FA0; read by function(s) desc5fe2 at 0x138C2B
- Rows: A/D raw 0xF982 (word) `[0xf982]`; axis prog 0x5AFE (w, 33 pts)
- Air-temperature thermistor curve (program flash 0x11FA0, not in the calibration).

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 6097 | 9061 | 11123 | 12757 | 14123 | 15328 | 16421 | 17432 | 18384 | 19295 | 20173 | 21030 | 21873 | 22710 | 23546 | 24388 | 25244 | 26119 | 27021 | 27959 | 28944 | 29988 | 31107 | 32324 | 33669 | 35218 | 37012 | 39167 | 41898 | 45654 | 51751 | 65535 |

<a id="t5ff4"></a>
### prog 0x5FF4 · 1D 33 word · Intake air temperature sensor

- File offset 0x11FF4; read by function(s) desc6036 at 0x138C13
- Rows: A/D raw 0xF982 (word) `[0xf982]`; axis prog 0x5AFE (w, 33 pts)
- Air-temperature thermistor curve, variant (program flash 0x11FF4).

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 3924 | 6306 | 8100 | 9714 | 11118 | 12352 | 13491 | 14552 | 15550 | 16512 | 17448 | 18351 | 19247 | 20142 | 21035 | 21934 | 22852 | 23797 | 24762 | 25773 | 26839 | 27963 | 29174 | 30494 | 31951 | 33599 | 35504 | 37790 | 40674 | 44617 | 50890 | 65535 |

