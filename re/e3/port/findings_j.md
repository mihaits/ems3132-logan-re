# Findings, scope j: calibration (file 0x8000-0xFFFF), E3 vs E2

Image E3 `S110140023A` (`firmware/extracted/logan16_S110140023A_E3_full.bin`) against E2 `S110140011A`. "cal 0xNNNN"
= calibration offset (file 0x8000 + off, runtime 0x108000 + off). Addresses are E3 unless marked E2. Values were read
with `q.py cal` / `q.py --ver e2 cal` or from `re/e3/tables/tables.json` (extracted from the image).

Files of this scope: `re/e3/tables/` (TABLES.md, csv/, tables.json, scalars.*, doc_notes.json, indirect.tsv,
calrefs.tsv), `re/e3/gaps/g_cal.md`, `re/e3/names/e3_j.json`, `re/e3/ledger/explained_e3_j.tsv`.

## 1. Status

| Item | Result |
| --- | --- |
| Tables | **278** (48 maps, 230 curves; E2 266). `extract_tables.py --restored w,0x2a6e,0xe46e` re-run: output identical to the file on disk |
| Scalars | 1460 (`coverage.py` re-run: identical) |
| Ledger | `ledger.py --ver e3`: **0 unexplained bytes** |
| `unresolved` in tables.json | 12 entries, the same 12 structures as in E2; all explained (4.4) |
| TABLES.md / csv | regenerated: RPM axes now in rpm (were raw x8, see 9), header names the calibration and lists the differences from stock 8201010375 |

## 2. Identification, CRC and stamps (high)

| Item | E3 | E2 |
| --- | --- | --- |
| ID block cal 0x0000-0x005B | ASCII `RE043000RE043043000000RE043000111RE00043000000111RE00043000000111RE0004300000010126208AA  43`, then FF FF | `F000F005RE1F00F0...S120146075E0F0`, FF FF |
| Calibration ID (cal 0x004E) | `10126208AA` (stock file: `10144315AA`) | - |
| CRC init word cal 0x005A (far ptr prog 0x110462; boot 0x2810 @0x2ABE) | 0x3334 (ASCII "43") | 0x3046 ("F0") |
| CRC descriptor (far ptr prog 0x11045E; boot 0x2810 reads word0 @0x2B90) | **cal 0x77F0** = {0x7E7B, 0x0001, start 0x10805E, end 0x10F7DF} | cal 0x7FE0 = {0xF5FF, 0x0001, 0x10805E, 0x10FFCF} |
| CRC algorithm | CRC16/A001 (reflected 0x8005), init = cal word 0x005A, bytes start..end. Recomputed: E3 0x7E7B, E2 0xF5FF, stock 8201010375 file 0xFEA3 (each equals its stored word) | same |
| Last bytes in range | cal 0x77DC-0x77DF = 9B CA DB 00 (no reader) | cal 0x7FCC-0x7FCF, same bytes |
| "Programmed" marker | cal 0x7FF2 = 0xF0 | same |
| Diagnostic flash-read window (prog 0x111D54 entry 1, findings_a2) | 0x10805E, length 0x3F22 (to cal 0x3F7F) | length 0x2DA2 |
| Part number (cal 0x22A2-0x22B7 BCD, LID 0x80; 0x22C2-0x22CB ASCII) | 8200915312 (also BCD 8200598393, 8200661124) | - |

Correction to E2 g_cal §5 / FIRMWARE §10: the descriptor word0 is a real CRC of the calibration, not a tool stamp
(recomputed on three files). A changed calibration needs word cal 0x77F0 recomputed. The init value is the ID-block tail
(cal 0x005A), so a change to the ID tail also changes the expected CRC. Program/boot CRCs: `findings_a1.md`.

## 3. This image versus the stock calibration 8201010375 (high)

`firmware/reference/s110140023a_8201010375.bin` differs from this image in 27 bytes:

| Cal | Image | Stock | Meaning |
| --- | --- | --- | --- |
| 0x0051-0x0055 | `26208` | `44315` | calibration ID (10126208AA vs 10144315AA) |
| **0x1A9C-0x1A9F** | 0A 16 16 15 | 00 02 05 0A | after-start idle-air curve 0x1A9C (time since start /16 0xE218, reader 0x137B70), first 4 points |
| **0x1BA7-0x1BAA** | 13 13 13 13 | 00 03 05 0D | after-start idle-spark curve 0x1BA7 (reader 0x137D40), first 4 points |
| 0x22A3-0x22A6, 0x22C5-0x22CB | 8200915312 | 8201010375 | part number, BCD and ASCII |
| 0x22B5-0x22B6 | 02 22 | 03 23 | field in the LID 0x80 block (meaning not confirmed) |
| 0x77F0-0x77F1 | 0x7E7B | 0xFEA3 | CRC (each correct for its own file) |
| 0x7FF2 | 0xF0 | 0xFF | programmed marker (written by the boot loader) |

The 8 bytes at 0x1A9C/0x1BA7 are the only functional difference: more idle air and more idle spark during the first
~64 time units after start. Whether they are a Renault revision (8200915312) or a tune is unknown (low). The owner's
own ECU read must be compared with both files.

## 4. Table structure E2 -> E3

Matching: every E2 table call site translated through `insn_map.tsv`/`func_map.tsv` to an E3 call site (reader function
and axis input checked), plus the data-operand map; indirect tables through their pointer arrays (E2 prog 0x5E44 ->
E3 0x612E, E2 0x605A.. -> E3 0x6344..). Not by byte pattern.

### 4.1 Counts

| | Count |
| --- | --- |
| E2 tables with an E3 counterpart | **266 of 266**: no E2 table without an E3 counterpart |
| identical axes and data | 228 |
| different data, same axes | 37 (5.1) |
| new axis | 1: E2 0x27F4 (9 equidistant points, prog 0x111ADB) -> E3 0x2D54 (13 points on new byte axis cal 0x1485); same end values 1367 -> 94; `lam_state_machine` 0x130110 state 0 wait over coolant |
| new in E3 | **12** (4.2) |

### 4.2 New E3 tables: per-cylinder knock adaptation (dormant)

All read by the new functions 0x12F6F4-0x12FE62 (`knk_cyl_*`, e3_j.json; `knk_oct_*` in findings_f) hooked into
`knk_retard_control` 0x12EED2. The path runs only when **cal 0x0137 bit 5** is set; cal 0x0137 = 0x00, so it is off
and the applied knock retard equals E2 (high: code and value). Table data are placeholders.

| Table | Size / inputs | Reader | Data |
| --- | --- | --- | --- |
| 0x1379 | 1D 8, RPM/32 0xE194 | 0x12F9DC `knk_cyl_adapt_inc` | 0..7 ramp |
| 0x1381, 0x1389 | 1D 8, 0xE194 | 0x12FA5C `knk_cyl_adapt_dec` | ramps |
| 0x1391 | 2D, 0xE194 x MAP 0xE29A | 0x12FA5C | placeholder |
| 0x13B1 | 2D, RPM x8 0xE46E x MAP | 0x12F976 `knk_cyl_zone_map_lookup` | placeholder |
| 0x1465 | 2D, coolant 0xE253 x charge temp 0xE2F6 | 0x12FE2E `knk_cyl_e686_limit` | placeholder |
| 0x2D12, 0x2D22 | 1D word | 0x12F9DC / 0x12FA5C | counter limits |
| 0x2D32, 0x2D3A | 1D word | 0x12FCD0 | steps |
| 0x2D42, 0x2D4A | 1D word | 0x12F6F4, 0x12F7BA, 0x12F8E6, 0x12FD24 | ramp counters |

New axes: 0x1352 (degenerate 0..7), 2-point zone axes 0x1360/0x1363, 4-point column axes 0x1366/0x1370 (new routine
`lib_axis_search_u8_y_noint` 0x13F1CE, used only by 0x12F990). Other new cal: 0x1351, 0x1475, 0x147C-0x147F,
cal 0x0137 bits 5/6.

### 4.3 Recovered tables

0x0A2B (2D, E2 0x0C2E), 0x0AF3 (E2 0x0CF6), 0x0ADF (E2 0x0CE2), all zero in both: the head of `extmod_duty_calc`
0x12A65A (0x12A65A-0x12A69B) is missing from the E3 export; the sites are in `indirect.tsv`.

### 4.4 The 12 "unresolved" sites (all explained, same as E2)

| Site(s) | Function | Resolution |
| --- | --- | --- |
| 0x12ADF4, 0x12ADFC | 0x12AD44 | sensor-descriptor axis/curve pointers (+0x0E/+0x0C); descriptors prog 0x62CC/0x6320/0x6332 -> tables prog 0x628A, 0x62DE, cal 0x33D2 (in indirect.tsv) |
| 0x12D2AE, 0x12D300 | 0x12D18E | pointer in r0/r7: 0x0F75/0x0F7E or 0x0F87/0x0F90 by FD1E.5 |
| 0x130648 | 0x13062A | prog 0x612E[FD4A.12] -> 0x14EC / 0x1500 |
| 0x13AE86/92/9E/AA | 0x13ADFA | prog 0x6344/0x6346/0x6352/0x6354[coolant band] -> 5x5 maps 0x1E0D..0x1EEE |
| 0x13B6C2 | 0x13B542 | map 0x1FCF row by saved RPM row 0xF7B6 |
| 0x13E6F8, 0x13E716 | 0x13E69A | calls inside the equidistant 2D lookup routine itself (not table sites) |

## 5. Value changes E2 -> E3

### 5.1 Tables (E3 values are this image; for 0x1A9C/0x1BA7 the stock values are given too)

| E2 | E3 | Name / reader | Size | Cells changed | E2 -> E3 |
| --- | --- | --- | --- | --- | --- |
| 0x039C | **0x0199** | `ign_base_map`, 0x126B92 | 20x9 | 82/180 | columns 192-255: +1..+23 at all RPM (mostly +10..+20); columns 96-160 +3..+26 from 3900 rpm; 6000 rpm columns 192-255 -4..-8. Range 58-170 -> 70-187. Columns 0-64 unchanged. With the E2 scale (0.375 deg/bit, ignition.md) +26 = +9.75 deg (med) |
| 0x086F | **0x066C** | `fuel_ve_map`, 0x126B92 (VE factor 0xE0D7) | 20x9 | 51/180 | columns 224/255 -3..-17 below 3500 rpm; column 255 +30..+40 at 3200-3900 and 4900 rpm; +9..+28 at 5300-6000 rpm (columns 128-255) |
| 0x0B7A | **0x0977** | `fuel_fullload_thresh` (E0CE), 0x129A8A | 20 | 20/20 | E2 224 to 3200 rpm, 218 -> 32 above. E3 255 (never full load) to 2450 rpm, 202/174/149/101 at 2900-3900, 69 at 4200, 0 from 4450 |
| 0x15AE | **0x14EC** | full-load lambda target, 0x13062A | 20 | 19/20 | E2 150 to 3200 rpm, 166-245 above, 255 at 6000. E3 128 (= lambda 1, no enrichment) to 2450 rpm, 220/215/227/227 at 2900-3900, 255 from 4200 |
| 0x127B | **0x1078** | `idle_target_curve` (rpm/16 vs coolant) | 17 | 5/17 | cold points 1248/1248/1200/1152/1072 -> 1200/1200/1152/1104/1056 rpm; warm 752 rpm unchanged |
| 0x1564 / 0x156D | **0x14A2 / 0x14AB** | `lam_bias_load` / `_hot`, `lam_on_switch` 0x13094C | 9 | 9/9 each | 68-100 -> 100-115; 60-100 -> 90-120 |
| 0x10F9 | 0x0EF6 | `ign_retard_terms_calc` 0x12C0F6 | 20 | 20/20 | E2 100-150 rising; E3 255 at idle falling to 0 at 3500 rpm |
| 0x110D | 0x0F0A | 0x12C0F6 | 20 | 13/20 | E2 27-53 to 1400 rpm then 0; E3 60 to 1600 rpm, falling to 0 at 3500 |
| 0x1121 | 0x0F1E | 0x12C0F6 | 17 | 16/17 | E2 0..255 then 128; E3 0..85 |
| 0x0FC2, 0x0FD6, 0x0FE6 | 0x0DBF, 0x0DD3, 0x0DE3 | `ign_antijerk_idle_corr` 0x12BB72 | 9, 9, 20x9 | 8, 4, 7 | -27..+10, -16..0, 0..+3 |
| 0x121B | 0x1018 | `idle_air_offidle` 0x12D526 | 17 | 7/17 | 0..+17 |
| 0x135A / 0x13AB | 0x1157 / 0x11A8 | `knk_step_map_mid` / `_hi`, 0x12EED2 | 9x9 | 26 / 43 | smaller knock steps (-5..0; -8..+3) |
| 0x14BC | 0x12B9 | `knk_gain_map` 0x12ED3A | 20x5 | 45/100 | 0..+10 |
| 0x15DE | 0x151C | `lam_fullload_delay` 0x130812 | 9 | 2/9 | 0..+35 |
| 0x16D2 / 0x16DB | 0x1610 / 0x1619 | `load_lead_gain_decel` / `_accel` 0x131F94 | 9 | 5 / 2 | -5..0 / -3..0 |
| 0x17F0 / 0x1801 | 0x172E / 0x173F | catalyst monitor setpoint / threshold, `diag_catmon_task` 0x1337B4 | 17 | 2 / 16 | 0..+5 / 12-23 -> 11-18 (monitor now enabled, 5.3) |
| 0x1B59 | 0x1A9C | after-start idle air, 0x137B70 | 17 | 17/17 | E2 1,12,12,11,10..0; stock E3 0,2,5,10,20,19..5; image 10,22,22,21,20.. |
| 0x1C64 | 0x1BA7 | after-start idle spark, 0x137D40 | 17 | 15/17 | E2 all 0; stock E3 0,3,5,13,18..0; image 19,19,19,19,18.. |
| 0x1CFE | 0x1C42 | `ign_iat_corr_curve` 0x13962E | 17 | 8/17 | -6..0 |
| 0x1D4E, 0x1D62 | 0x1C90, 0x1CA4 | `inj_prime_clt`, `fuel_crank_clt` | 11, 17 | 1, 2 | -1; -10..+3 |
| 0x1D97 / 0x1DAB | 0x1CD9 / 0x1CED | `inj_eoi_angle_b` / `_a` 0x13A08C | 20 | 17 / 19 | lower from 1000 rpm: b 150-240 -> 150-233 (up to -58), a 167-177 -> 150-177 |
| 0x1DCE | 0x1D10 | `fuel_cut_resume_step` | 9 | 3/9 | 0..+6 |
| 0x2037, 0x205D, 0x2076, 0x213D | 0x1F7D, 0x1FA3, 0x1FBC, 0x2083 | after-start / warm-up, `fuel_calc_enrich` 0x13B542 | 17/11/17/17 | 1-5 each | -10..0 (slightly less warm-up enrichment) |
| 0x2ECC | 0x3436 | `fuel_film_deadband_crank` 0x13B0C8 | 9 word | 9/9 | 216..21 -> 6000/3000 |
| 0x2EDE | 0x3448 | `fuel_film_deadband_up` | 9 word | 4/9 | -8..0 |
| 0x2F02 | 0x346C | `fuel_film_tipin_thresh_2` 0x13ADFA | 9 word | 9/9 | 300/600 -> 100-300 |

Unchanged (checked): rev limits cal 0x2C62 = 6000, 0x2C60 = 5500 (alt), 0x2C64/0x2C66 = 6000, hysteresis 0x2C68 = 9,
margin 0x2C6A = 100 (E2 0x2744..0x274C); dwell curve 0x0C99 (E2 0x0E9C); `fuel_ve_map_alt` 0x0720; spark maps
0x024D/0x0301/0x03B5/0x05B8; coolant curve 0x33D2.

### 5.2 Scalars (matched by translated read site)

| E3 cal (E2) | E2 -> E3 | Reader / meaning | Conf |
| --- | --- | --- | --- |
| 0x0063, 0x0065, 0x006D, 0x0072, 0x0074, 0x0075, 0x0081, 0x0088 (E2 = E3 + 0x200) | 53->78, 20->30, 219->206, 7->3, 171->186, 194->186, 63->117, 19->20 | `ac_cutoff_conditions` 0x11E694 (A/C cut-off thresholds; single meanings not named) | high (values) |
| 0x00E6 (0x02E6) | 0xC0 -> 0xF0 | `obd_m06_tid80_support` (Mode 06 TIDs 81-84) | high |
| 0x00E7-0x00EA (0x02EA-0x02ED) | 30 00 00 00 -> FC 00 00 00 | `obd_m09_infotype00_support` (INFOTYPE 01-06) | high |
| 0x0944 (0x0B47) | 123 -> 109 | `fuel_cut_min_clt` (overrun cut allowed at lower coolant) | high |
| 0x0952 / 0x0953 (0x0B55/56) | 16 -> 10 / 16 -> 5 | `fuel_cut_hold_rpm32` / `_ac` (x32 rpm above idle: 512 -> 320 / 512 -> 160) | med |
| 0x0B26 (0x0D29) | 2 -> 5 | idle-spark band above target, x32 rpm (64 -> 160), 0x12B6AA | med |
| 0x0ECA, 0x0EEF, 0x0EF2, 0x0EF3, 0x0EF4 (0x10CD, 0x10F2, 0x10F5-0x10F7) | 81->0, 3->5, 6->2, 200->100, 254->247 | `ign_retard_terms_calc` 0x12C0F6 | high (values) |
| 0x103F / 0x1043 (0x1242/46) | 5->50 / 78->54 | `idle_offidle_tps_thr` / `_ramp_steps` 0x12D526 | med |
| 0x1222 (0x1425) | 13 -> 5 | knock adaptive-retard re-seed floor, 0x12EED2 | med |
| 0x1493 (0x1555) | 0x99 -> 0xA8 | `lam_ol_default` (open-loop factor, 0x80 = 1): richer | med |
| 0x1496 (0x1558) | 0xBB -> 0xBA | full-throttle minimum, 0x13062A | med |
| 0x15B0-0x15C1 (0x1672-0x1683) | FF FF 00 FF FF .. FF FF FF -> F6 9C 02 25 25 .. 20 01 20 | downstream-O2 checks in `lam_read_sensors` 0x13143A (`lam_o2_down_hi_thr` 0xF6, `_lo_thr` 2, `_overrun_thr` 0x25, `_overrun_gain` 1): disabled values in E2, live in E3 | high |
| 0x166E (0x1730) | 30 -> 8 | `load_map_pred_filt_coef` 0x131F94 | med |
| 0x1214-0x1216 (0x1417-0x1419) | A1 A1 A1 -> 8F 7D 6B | no reader found | low |
| 0x221F (0x22D9) | 8 -> 12 | `vss_gear_band_lo1` gear-detect band | med |
| 0x2A32 / 0x2A34 / 0x2A36 (0x2514..0x2518) | 210/230/20 -> 180/240/40 | A/C fan pressure stages and hysteresis, `ac_fan_task` 0x11E0BA | med |
| 0x2F4A (0x29E2) | 125 -> 85 | `diag_misfire_win_b_thr` 0x13656A (misfire long-window threshold) | med |

Width-only differences, no value change: E2 0x29B6 (word FFFF) / E3 0x2F1E (byte), E2 0x2F1E (byte) / E3 0x3488 (word,
bytes 73 02 in both). Removed in E3: E2 cal 0x1D1A/0x1D1B coolant window (0/0, findings_h) and 3 bytes after E3 0x00E6
(E2 0x02E7-0x02E9, all 0).

### 5.3 What the changes add up to (med)

- **Euro 3 OBD on**: monitor mask cal 0x0140 = 0xA2 enables the O2-sensor (bit 7), catalyst (bit 5) and misfire (bit 1)
  monitors (E2 0x00: none). Downstream-O2 trim on (cal 0x0132 bit 3) and the downstream sensor checks set (0x15B0..).
  MIL mask cal 0x2EC4 = EF FF FF DF 35 DF FF AC (E2 cal 0x295C: 0D C1 03 1F 01 9F 7F 08): many more faults light the
  MIL. Mode 06/09 support bytes set.
- **No full-load enrichment below 2900 rpm**: lambda target 128 and full-load detection disabled (0x0977 = 255) up to
  2450 rpm; enrichment from 2900 rpm, richer than E2 from 4200 rpm.
- **More spark at high load** (+6..+26 counts), smaller knock steps.
- **Idle**: cold idle target up to 48 rpm lower, wider idle-spark band, changed after-start idle air/spark.

## 6. Option bytes (E2 FIRMWARE §15 restated for E3)

| E3 cal (E2) | E3 | E2 | Meaning (E3) | Conf |
| --- | --- | --- | --- | --- |
| 0x0132 (0x0335) `fuel_options` | **0x88** | 0x80 | bit 3 enables downstream-O2 trim (`lam_rear_enable`, 0x13137C/0x131272); bit 7 selects the after-start curve set (0x137B70) | high |
| 0x0135 (0x0338) `ign_knk_opts` | 0xC5 | 0xC5 | bit2 ch12 alt-map input on, bit0 knock adapt +3, bit6 per-cyl trim off, bit7 vacuum fuel corr | high |
| 0x0136 (0x0339) | 0xB8 | 0xB8 | crank phase-test / overrun options (bit0 immobilizer init, not analysed) | high |
| 0x0137 (0x033A) `knk_oct_options` | 0x00 | 0x00 | bit7 gear map (FD4A.12, E2 FD50.0) off; **new** bit5 knock adaptation (4.2) and bit6 reset of its cells at key-on, both off | high |
| 0x0138 (0x033B) `diag_obd_feature_word` | 0x00 | 0x00 | bit3 = 0: monitor mask taken from cal 0x0140 (0x1330E6) | high |
| 0x0139 (0x033C) | 0x00 | 0x00 | bit0 OBD ISO transmit queue off | med |
| 0x013A (0x033D) | 0x02 | 0x02 | bits 0/1 select the monitor-scheduler variant and capture list | med |
| 0x013B (0x033E) | **0xC6** | 0x84 | bit0 alternate maps off; **bit1 downstream O2 heater on** (0x13198A at 0x131B8E); bit2 set in both (use not found); **bit6 aux output path (`ign_altmode_state_calc`, FDB6.9 / FD6C.10) on** (load not identified); bit7 fan after-run | high (bits), low (bit6 load) |
| 0x013C (0x033F) | 0x00 | 0x00 | comm mode, P8.5 heater-2 output, network presence, thermal model: all off | high |
| 0x013D (0x0340) | 0x02 | 0x02 | bit1 IAT curve select (prog 0x62DE live), others off | high |
| 0x013E (0x0341) `vss_option_bits` | 0x10 | 0x10 | bit5 = 0 (immobilizer not disabled), bit6 = 0 (wired VSS) | high |
| 0x013F (0x0342) `ac_option_bits` | **0x72** | 0x12 | bit1 A/C pressure sensor; **new bit5**: `dtc_update_mil` 0x134D6C also lights the MIL (FD38.15) when FD68.9; **new bit6**: `dtc_report_fault` 0x134B7C sets FD3A.0 from FD70.9 | med |
| 0x0140 (0x0343) `diag_monitor_enable_mask` | **0xA2** | 0x00 | copied to FD70.7/.6/.5/.4/.1/.0 by `dtc_sensor_monitor_task` 0x1330E6 (0x1331CC-0x133268): bit7 O2-sensor monitor, bit5 catalyst, bit1 misfire on; fuel system (bit0), monitor A (bit4), monitor E (bit6) off | high |
| 0x014B (0x034E) `lam_o2_threshold` | 46 | 46 | O2 switching threshold | high |
| 0x014C (0x034F) `knk_fallback_retard` | 14 | 14 | 5.25 deg fixed retard on knock-limit/sensor fault | high |
| 0x014D (0x0350) | 0x00 | 0x00 | final-advance options (per-cyl offsets 0x0B1C, fixed advance 0x0B20) off | high |
| 0x0150 (0x0353) | 0x00 | 0x00 | fixed-advance override off: dead code 0x12B55E-0x12B573 (E2 0x12B954), uses RAM 0xE29D (E2 0xE26F) = patch area | high |
| 0x7FF2 | 0xF0 | 0xF0 | programmed marker (boot -> app) | high |

Key tables of E2 §15 at E3 addresses: base spark 0x0199; VE 0x066C / alternate 0x0720; dwell vs battery 0x0C99; idle
target 0x1078; full-load lambda 0x14EC (0x1500 when FD4A.12); rev limit 0x2C62 / 0x2C60 / hysteresis 0x2C68 (6000 /
5500 / 9 rpm); spare bytes 0x0B1C-0x0B1F.

## 7. E2 FIRMWARE §10 structures at E3 addresses

| E3 | E2 | Structure | Reader (E3) | Conf |
| --- | --- | --- | --- | --- |
| cal 0x0000-0x005D | same | ID strings (2), FF FF | boot 0x2810 (word 0x005A) | high |
| - | cal 0x005E-0x0249 | override pointer-lists: **absent in E3**. E2 reader 0x13C6E8 has no counterpart; func_map pairs E2 0x13C762 with 0x11EF4C only by neighbour (0.61), and 0x11EF4C reads ADDRSEL2, no calibration | - | med |
| cal 0x00AA-0x3555 bodies | cal 0x02AB-0x2FEB | map/curve/array bodies: `re/e3/gaps/g_cal.md` §3 | | high/med |
| cal 0x16C5-0x1701 | cal 0x1787-0x17C3 | SID 0x30 actuator parameter records (E2 doc: "cranking records", corrected) | pool prog 0x1121B0 -> `kwp_io_control` 0x122FD6 | med |
| cal 0x1843-0x18B1 | cal 0x1906-0x1973 | `dtc_debounce_cfg`, 37 x {confirm thr, default count, step} (E2 doc: "3-byte step descriptors", corrected) | 0x1341E4, `dtc_confirm` 0x1353BE | high |
| **cal 0x2E7A-0x2EC3** | cal 0x2912-0x295B | `dtc_code_table`, 37 words, FFFF = none | `dtc_get_code` 0x1356AA (`[r5+#0x2E7A]`) | high |
| cal 0x2EC4-0x2ECB | cal 0x295C-0x2963 | `dtc_mil_mask`, 4 words (values 5.3) | 0x134D40, 0x135008 (E2 0x134820, 0x134A58) | high |
| cal 0x2EBE / 0x2EC0 / 0x2ECC / 0x2ECE / 0x2ED0 | 0x2956 / 0x2958 / 0x2964 / 0x2966 / 0x2968 | misfire codes P0301 / P0302 / P0303 / P0304 / P0300 for fault ids 0x22/0x23, chosen by FDD4.7-.10 | 0x1356AA | high |
| cal 0x77DC / 0x77F0 | cal 0x7FCC / 0x7FE0 | end bytes / CRC descriptor (real CRC) | boot 0x2810 | high |
| prog 0x1104F0 / 0x110504 / 0x110582 | same | crank pre-sync list, schedule tables A/B | CC24 ISR (findings_a2) | high |
| prog 0x111100-0x111223 | same | fault attribute tables (chained 0x111100, freeze code 0x11113C, ...) | DTC engine | high |
| prog 0x1116C2-0x111AD7 (pad 0x56C0) | 0x1113E0-0x1117F3 (0x53DE) | RDLI source pointer pool | 0x1222DA | high |
| prog 0x111D0C / 0x111D54 | 0x111A28 / 0x111A70 | memory windows, 9 RAM / 4 flash. **Not all 0xFF** (correction, findings_d); flash entry 1 length 0x3F22 | 0x11FE40 | high |
| prog 0x111E2C | 0x111B42 | output-stage / fault-reaction table (22 x 34 B) | 0x12830E / 0x128378 / 0x1283C4 | high |
| prog 0x11241C / 0x112458 | 0x112132 / 0x11216E | fault -> adaptive-clear and ageing-counter tables | 0x129BCE, 0x13995A / 0x1399D0 | high/med |
| prog 0x1123C0 (byte pattern, +0x2EA) | 0x1120D6 | two 16-byte immobilizer lookup tables (function level only) | not analysed | low |
| boot 0x27A-0x3D7 | same | boot KWP command / SID / K-line tables (boot code changed in 3 places only, findings_a1) | boot | high |
| boot 0x3D76-0x3FFF | 0x3D72-0x3FFF | ECU-ID records and strings `S110140023A0`, `S120161004A5`, ... | boot 0x9B0 | high |

Correction to E2 §10: the E2 "P-code table cal 0x2912-0x2969" holds three blocks: 37 code words 0x2912-0x295B, the
MIL mask 0x295C-0x2963 and the misfire words 0x2964-0x2969 (E3 layout is the same, shifted by +0x568).

## 8. Spare and unused calibration bytes

| Cal | Bytes | Status | Conf |
| --- | --- | --- | --- |
| 0x0B1C-0x0B1F `ign_spare_cyl_offsets` | 00 00 00 00 | read by `ign_final_advance` at 0x12B53E only when cal 0x014D bits 4, 3 and 2 are set (0x014D = 0): unused; 0x0B1A, 0x0B1B, 0x0B20 dead too | high |
| 0x014D / 0x0150 | 0 / 0 | dead option paths (6) | high |
| 0x07DB-0x07DD | 3E 80 41 (E2 3E 85 41) | no reader | low |
| 0x0888 | 00 | no reader | low |
| 0x1375-0x1378 | 00 x4 (inside the new knock area) | no reader | low |
| 0x1214-0x1216 | 8F 7D 6B (changed from E2) | no reader | low |
| 0x2A42-0x2A45 | AE 07 32 F3 | no reader (also in E2) | low |
| 0x2A60-0x2A61, 0x2C5C-0x2C5F, 0x2DE4-0x2DE7, 0x2DEA-0x2DF3, 0x3543 | various | no reader | low |
| 0x22BD-0x22C1 | BCD 8200661124 | no reader (Mode 09 block) | med |
| new-feature placeholders | 0x1351-0x13C0, 0x1465-0x1484, 0x2D12-0x2D53 | read only on the dormant knock path | high |
| zero-filled tables | 0x0A2B, 0x0ADF, 0x0AF3, 0x1500, 0x2241, ... | read, feature off | high |
| erased 0xFF (runs >= 32 B) | 0x19F5-0x1A21, 0x22D2-0x28FF, 0x2903-0x2A03, 0x2D7A-0x2D9B, 0x2ED2-0x2F17, 0x3556-0x3F7F, 0x3F95-0x77DB, 0x77FC-0x7FF1 (21 035 bytes) | free space; 0x3556-0x3F7F is inside the diagnostic read window; everything up to 0x77DF is inside the CRC range | high |

"No reader" = no direct, indexed or immediate reference and no 16-bit/far pointer in the E3 code; pointer arithmetic from
a neighbour cannot be excluded.

## 9. Tool and export issues

| Issue | Effect | Status |
| --- | --- | --- |
| `re/tools/tables/gen_docs.py` `fmt_axis_points` converts only the E2 RPM input `0xe43e`; the Files table is hard-coded with E2 file names | E3 TABLES.md / csv showed RPM axes as raw x8 (4801 = 600 rpm) | regenerated through a wrapper that adds `0xe46e` and the E3 file names (a wrapper script in the session scratchpad, not kept in the repo; it exec()s gen_docs.py with the two string replacements). **Fix needed in gen_docs.py** (outside this scope): add `'0xe46e'` to the tuple and move the file list into doc_notes; a plain re-run brings the raw values back |
| `ledger.py` sizes a byte column axis as 2 bytes when `kind` is missing | column axes 0x1366, 0x1370, 0x1A38 explained by hand | open (outside scope) |
| E3 export lost function heads (0x12A65A-0x12A69B, 0x12B6AA-0x12B6EB, 0x1302E4-0x130325, ...) | 3 tables and 170 scalar reads recovered by hand (`indirect.tsv`, `calrefs.tsv`) | done |
| `re/e3/fn_docs/b29.md` (`dtc_get_code`) and the ported names `dtc_code_o2_*` call the 0x2EBE.. words O2 fault codes | they hold P0301-P0304/P0300 (misfire) | names corrected in `e3_j.json`; the b29 text belongs to scope g |

## 10. Unresolved

- Origin of the 8 non-stock bytes at 0x1A9C/0x1BA7 (Renault revision or tune) and meaning of the LID 0x80 word 0x22B5.
- The load driven by cal 0x013B bit 6 (FDB6.9 / FD6C.10 aux output) and the use of 0x013B bit 2.
- Single meanings of the changed A/C cut-off bytes 0x0063-0x0088.
- Readers of 0x1214-0x1216 and the other "no reader" bytes (8).
- Why the knock adaptation is in the code but calibrated off.
- Absolute units of the base spark map 0x0199 (the 0.375 deg/bit scale is shown for E0BF/E100 in E2, not for E0D8).
