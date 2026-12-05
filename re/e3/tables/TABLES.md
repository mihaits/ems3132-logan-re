# EMS3132 K7M E3 (S110140023A, calibration 8201010375 family) calibration tables

Extracted from the full flash `firmware/extracted/logan16_S110140023A_E3_full.bin` (Logan 1.6 8V, Euro 3 software, the owner's car). Every table here was found by following the code that reads it, not by pattern guessing. **278 tables** (48 maps, 230 curves) and **1460 scalar constants**.

Addresses are E3-specific. The E3 calibration is the E2 layout with the six blank override lists (E2 cal 0x005E-0x025D) removed and 3 more bytes removed near cal 0x00B0-0x00EF, so most E3 addresses are E2 - 0x200 (start) or E2 - 0x203 (from cal 0x00F0 on), with further shifts where E3 inserted data (from cal 0x1340, 0x2A00 and later). Always use the E3 address. The car's own read must be compared with this image before anything is changed.

**Which calibration this is.** Software S110140023A. The calibration in this image is the stock Renault calibration **8201010375** (reference file `firmware/reference/s110140023a_8201010375.bin`) with 27 bytes different (high, byte compare):

| Cal | This image | Stock 8201010375 | What |
| --- | --- | --- | --- |
| 0x0051-0x0055 | `10126208AA` (cal ID 0x004E) | `10144315AA` | calibration ID string |
| 0x1A9C-0x1A9F | 0A 16 16 15 | 00 02 05 0A | first 4 points of after-start idle-air curve 0x1A9C |
| 0x1BA7-0x1BAA | 13 13 13 13 | 00 03 05 0D | first 4 points of after-start idle-spark curve 0x1BA7 |
| 0x22A3-0x22A6, 0x22C5-0x22CB | BCD / ASCII 8200915312 | BCD / ASCII 8201010375 | Renault part number (KWP LID 0x80 block) |
| 0x22B5-0x22B6 | 02 22 | 03 23 | word in the LID 0x80 block (version/date field, meaning not confirmed) |
| 0x77F0-0x77F1 | 0x7E7B | 0xFEA3 | calibration CRC; each value is the correct CRC16/A001 (init 0x3334) of its own file |
| 0x7FF2 | 0xF0 | 0xFF | "programmed" marker (written by the boot loader, absent in a calibration-only file) |

So the 8 data bytes at 0x1A9C/0x1BA7 are the only functional difference from stock (richer air and more spark in the first seconds after start). Whether they came from Renault (part 8200915312) or from a tuner cannot be told from the image (low).


## Files

| File | Content |
| --- | --- |
| `TABLES.md` | This document |
| `csv/<addr>.csv` | One table per file, axes in the first row/column (RPM axes converted to rpm) |
| `scalars.csv` | Every scalar constant the code reads directly, with value and the functions using it |
| `tables.json` | Machine-readable: all tables, axes, inputs, call sites |
| `calls.tsv`, `indirect.tsv`, `calrefs.tsv`, `routines.tsv` | Raw call/reference lists (Ghidra export plus recovered and indirect sites) |
| `re/tools/tables/extract_tables.py`, `coverage.py`, `gen_docs.py` | Regenerate (run inside re/e3/tables; extract_tables needs `--restored w,0x2a6e,0xe46e`) |

## How the code reads tables

- **Addresses.** Code addresses calibration data through DPP0 = page 0x42 (physical 0x108000), so a 16-bit address 0x0000-0x3FFF is the calibration offset; in the 256 KB file add 0x8000. Addresses 0x4000-0x7FFF are program flash (DPP1, file offset 0x10000 + addr - 0x4000).
- **Breakpoint axes.** `0x13EFA4` (byte row axis), `0x13F048` (word row axis), `0x13F1A8` (byte, index only), `0x13EFF4` (byte column axis) and, new in E3, `0x13F1CE` (byte column axis, index only, used only by the dormant knock adaptation 0x12F990) search an axis stored as `[N][v0..vN-1]` and leave index and fraction in RAM. Data lookups `0x13F096`/`0x13F0B2` (1D byte/word), `0x13F0CC`/`0x13F11A` (2D byte/word) and `0x13F1F8` (1D word, no interpolation) then take only the data pointer. Maps are row-major, rows x columns, no header. (E2 routine addresses: 0x13E372, 0x13E416, 0x13E576, 0x13E3C2, 0x13E464, 0x13E480, 0x13E49A, 0x13E4E8, 0x13E59C.)
- **Shared RPM axis.** `ign_rpm_axis_search` 0x126D16 searches the 20-point word axis at cal 0x2A6E with RPM x8 0xE46E and saves the result (row_save 0x13E764); every `row_restore` (0x13E746) reuses it. Points: 600, 750, 848, 1000, 1200, 1400, 1600, 1900, 2100, 2250, 2450, 2900, 3200, 3500, 3900, 4200, 4450, 4900, 5301, 6001 rpm (identical to E2 axis 0x2550).
- **Equidistant axes.** `0x13E65A` (1D) and `0x13E69A` (2D) use a step byte instead of breakpoints (steps in program flash at 0x5DAC = 32, 0x5DAD = 16, 0x5DB1/0x5DB2, 0x5DB5/0x5DB6, 0x5DB7/0x5DB8 = row/column pairs; E2 0x5AC2...). Points = 255/step + 2, 0..255.
- **Indirect tables.** 0x13ADFA picks 5x5 maps through pointer arrays at prog 0x6344/0x6352 by coolant band (0x1E0D...0x1EEE); 0x13062A picks 0x14EC/0x1500 through prog 0x612E by FD4A.12; 0x13B542 indexes 0x1FCF by the saved RPM row 0xF7B6; 0x12D18E picks 0x0F75/0x0F7E or 0x0F87/0x0F90 by FD1E.5; sensor descriptors prog 0x62CC/0x6320/0x6332 carry curve pointers (+0x0C) and axis pointers (+0x0E). All are listed in `indirect.tsv`.
- **Recovered calls.** The E3 Ghidra export does not list the first instructions of 49 functions (0x42-0x44 bytes for 20 of them, up to 0x14E bytes for others). The byte-level scan for `calls` to the lookup routines finds only one lost site group, in `extmod_duty_calc` 0x12A65A (row_restore 0x12A65C, column axis 0x5DC5 at 0x12A668, map 0x0A2B at 0x12A670); these three rows are in `indirect.tsv`. Scalar reads in the lost heads and in functions without exported references (ac_request 0x11E2AA, lam_adapt_run 0x135D16, ign_mode_advance_sum 0x12B6AA, lam_controller 0x1302E4 ...) were added to `calrefs.tsv` (170 rows, verified against the instruction bytes).

Coverage of the calibration: every non-filler byte is explained in the byte ledger (`re/e3/ledger/`, scope j file `explained_e3_j.tsv`).

## E3 versus E2

- **All 266 E2 tables have an E3 counterpart**; 228 have identical axes and data, 37 have different data, 1 (0x27F4 -> 0x2D54) has a new axis.
- **12 tables are new in E3**: 0x1379, 0x1381, 0x1389, 0x1391, 0x13B1, 0x1465, 0x2D12, 0x2D22, 0x2D32, 0x2D3A, 0x2D42, 0x2D4A. All belong to a per-cylinder adaptive knock-retard path called from `knk_retard_control` 0x12EED2 that runs only when option cal 0x0137 bit 5 is set; it is 0, the tables hold placeholders (0..7 ramps, 128, 0) and their axes are degenerate (0,1,2,...). Dormant in this calibration (high).
- Tables 0x0A2B, 0x0AF3, 0x0ADF (E2 0x0C2E, 0x0CF6, 0x0CE2) exist in both; the E3 extraction first missed them (export defect, see above).
- Biggest value changes: base spark 0x0199 (+6..+26 counts at high load), VE 0x066C, full-load lambda target 0x14EC, the curves of 0x12C0F6 (0x0EF6, 0x0F0A, 0x0F1E) and 0x129A8A (0x0977), lambda switch thresholds 0x14A2/0x14AB, after-start curves 0x1A9C/0x1BA7 (partly the non-stock bytes above) and 0x3436. Details: `re/e3/port/findings_j.md`.
- **Unresolved call sites** (`tables.json` "unresolved", 12 entries, the same 12 structures as in E2): all are register-indirect lookups whose tables are listed in `indirect.tsv`: 0x12ADF4/0x12ADFC = sensor-descriptor path (descriptors prog 0x62CC/0x6320/0x6332); 0x12D2AE/0x12D300 = the 0x0F75/0x0F7E/0x0F87/0x0F90 pair chosen by FD1E.5; 0x130648 = 0x14EC/0x1500 through prog 0x612E; 0x13AE86/92/9E/AA = the coolant-banded 5x5 maps 0x1E0D-0x1EEE through prog 0x6344/0x6346/0x6352/0x6354; 0x13B6C2 = row-indexed map 0x1FCF; 0x13E6F8/0x13E716 are the two calls inside the equidistant 2D routine 0x13E69A itself (not table sites).

## Input variables

| RAM | Meaning | How it is derived | Confidence |
| --- | --- | --- | --- |
| `0xe46e` | RPM x8 (word) | rpm = raw / 8 (crank_rpm_x8, written from the crank period; E2 0xE43E). | high |
| `0xe468` | RPM (word) | rpm = raw (crank_rpm = 0xE46E >> 3; E2 0xE438). | high |
| `0xe194` | RPM / 32 (byte) | rpm = raw x 32 (eng_speed_rpm32; E2 0xE169). | high |
| `0xe195` | RPM zoom (byte) | clamp(2 x rpm/32 - 50): rpm = (raw + 50) x 16, about 800-4880 rpm (E2 0xE16A). | high |
| `0xe260` | RPM zoom 2 (byte) | clamp(3 x rpm/32 - 60) (gauge_rpm_index; E2 0xE232). | high |
| `0xe29a` | Engine load, MAP (byte) | sens_map: filtered MAP A/D / 4, the main load signal (E2 0xE26C). | high |
| `0xe299` | Engine load, corrected (byte) | load_map_rel = 0xE29A + baro offset 0xE7F8, saturated at 255 (E2 0xE26B). | medium |
| `0xf76d` | MAP raw / 4 (byte) | Unfiltered MAP snapshot, 10-bit >> 2 (same channel as 0xE29A). | medium |
| `0xe18f` | Load for transients (byte) | load_map_pred: copy of 0xE29A in steady state, predicted MAP during transients (load_transient_model 0x131F94; E2 0xE164). | medium |
| `0xe18e` | Air charge (byte) | load_air_charge, computed in load_transient_model 0x131F94 (E2 0xE163). | low |
| `0xe253` | Coolant temperature (byte) | sens_coolant, degC ~ 0.625 x raw - 40; A/D 0xF9A8 -> descriptor prog 0x6332 -> curve 0x33D2 (E2 0xE225). Most-read input. | medium |
| `0xe252` | Intake air temperature (byte) | sens_iat, degC ~ 0.625 x raw - 40; A/D 0xF99E -> descriptor prog 0x62CC or 0x6320 (option 0x013D.1) (E2 0xE224). | medium |
| `0xe211` | Coolant at start (byte) | Coolant latched at engine start (E2 0xE1E3). | medium |
| `0xe2ef` | Coolant at start, rescaled (byte) | clamp(2 x 0xE211 - 64) (E2 0xE2BF). | medium |
| `0xe218` | Time since start /16 (byte) | Start counter 0xE514 >> 4, clamp 255 (E2 0xE1EA). | medium |
| `0xe219` | Time since start /32 (byte) | Start counter 0xE514 >> 5, clamp 255 (E2 0xE1EB). | medium |
| `0xe28e` | After-start progress (byte) | fuel_trans_progress = 0xE58C / cal 0x1F5C, 0..255 (E2 0xE260). | low |
| `0xe1fc` | RPM-derived index, high byte (byte) | Derived from the RPM word in diag_mon_d (E2 0xE1CE). | low |
| `0xe1fd` | RPM-derived index, fraction (byte) | q8 fraction of the same index (E2 0xE1CF). | low |
| `0xe1e8` | Air charge snapshot (byte) | Air charge latched at the last steady point (diag monitor A; E2 0xE1BB). | low |
| `0xe076` | A/C torque estimate (byte) | ac_torque, compressor load estimate clamped 15..255 (E2 0xE078). The E2 doc called it 'mode target'. | medium |
| `0xe598` | Supply voltage (word) | adc_ubatt: max(key-on voltage, battery) (E2 0xE566). | medium |
| `0xe29c` | Throttle, relative (byte) | sens_tps_rel = TPS minus learned closed position (E2 0xE26E). | medium |
| `0xe2f6` | Charge temperature (byte) | fuel_charge_temp, charge temperature estimate. | medium |
| `0xe2af` | Vehicle speed (byte) | vss_speed, km/h. | medium |
| `0xe1b8` | Modelled load (byte) | diag_model_load output, 0..255 (diag_model_load 0x13423C). | medium |
| `0xe1f3` | Monitor C ratio (byte) | diag_mon_c ratio result 0..255. | low |
| `0xe2ab` | Battery index (byte) | fuel_batt_corr: scaled battery index for cranking/priming curves. | medium |
| `0xe0df` | Transient load (byte) | ign_transient_load, latched transient/torque-reserve load. | medium |
| `0xe198` | Decel persistence (byte) | idle_decel_persist counter. | medium |
| `0xe769` | Restart counter (byte) | restart_fuel_counter, index into the restart curve. | medium |
| `0xe25f` | IAT heating index (byte) | gauge_iat_index = clamp((IAT - 0x18) x 4). | low |
| `0xe2a9` | MAP-plausibility timer (byte) | map_plaus_ramp_timer. | low |
| `0xe76c` | Battery adaptation state (byte) | batt_adapt_state, NVM-backed 0..255. | low |
| `[0xf99e]` | A/D raw 0xF99E (10-bit) | Intake air temperature channel; input of descriptors prog 0x62CC / 0x6320 (E2 0xF982). | high |
| `[0xf9a8]` | A/D raw 0xF9A8 (10-bit) | Coolant channel; input of descriptor prog 0x6332 (E2 0xF98C). | high |

Inputs shown as `RLx` or `(…)` are computed inside the calling function and are not yet named.

## Ignition logic (function 0x126B92, output 0xE0D8)

```
rows = RPM (axis 0x2A6E), columns = load 0xE29A (axis prog 0x5DC5: 0,32,…,255)
E0D7 = FD4C.5 ? MAP_0720 : MAP_066C             (VE factor, not ignition)
base = FD4A.12 ? MAP_05B8                      (dormant: option 0x0137.7 = 0)
     : FD4C.4 ? (FD20.9 ? MAP_03B5 : MAP_024D)  (staged alternate maps, disabled)
     :          (FD20.9 ? MAP_0301 : MAP_0199)  (normal: MAP_0199)
base += CURVE_0469(RPM)          if FD68.6 && FD2A.1 && !FD4A.12
a = EQ2D_047D or EQ2D_04CE (coolant-at-start 0xE211 > cal 0x0142) - 128   (RPM zoom 0xE195 x scaled load)
b = EQ2D_051F(coolant, load) - 128                                         (0 if FD4A.12)
E0D8 = clamp(base + ((255-E213)*b + E213*a)/255, 0, 255)
```

Flag map E2 -> E3 (from `re/e3/port/bit_map.tsv`): FD50.0 -> FD4A.12, FD50.8 -> FD4C.4, FD50.9 -> FD4C.5, FD26.6 -> FD20.9, FD6C.6 -> FD68.6, FD2E.B -> FD2A.1. 0x126B92 is identical to E2 0x126F76 apart from addresses.

Raw units are not confirmed. The live map 0x0199 spans 70-187 (E2 58-170); check against a timing light or live data before changing anything. 0x126B92 only computes the *base* advance: the final per-cylinder advance is built in `ign_final_advance` 0x12B4BE / `ign_mode_advance_sum` 0x12B6AA (E2 0x12B8B4/0x12BAA0). FD4C.4/.5 are a staged alternate-map switch (disabled), not knock; FD4A.12 is the gear-dependent map switch driven by the RPM/speed ratio 0xE2B0 (E2 0xE282).


## Table index

| Cal addr | File offset | Type | Size | Cell | Rows (input) | Columns (input) | Group | Notes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [0x00EB](#t00eb) | 0x080EB | 1D | 9 | byte | computed in function (`RL6`) |  | OBD diagnostics (medium) |  |
| [0x00F4](#t00f4) | 0x080F4 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | OBD diagnostics (medium) |  |
| [0x0128](#t0128) | 0x08128 | 1D | 9 | byte | computed in function (`RL7`) |  | `crank_phase_dmap_curve` (med) |  |
| [0x017C](#t017c) | 0x0817C | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `lam_purge_ramp_rpm` (med) |  |
| [0x0199](#t0199) | 0x08199 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `ign_base_map` (high) | Base spark advance, flags FD4C.4=0 / FD20.9=0 (the normal case). E2 0x039C. E3 adds +6..+26 counts at high load (columns 192-255 at all RPM, 128-160 above 3900 rpm); light-load cells unchanged. |
| [0x024D](#t024d) | 0x0824D | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `ign_base_map_alt` (high) | Base spark advance, FD4C.4=1 / FD20.9=0 (E2 0x0450). Constant 63 everywhere (placeholder). |
| [0x0301](#t0301) | 0x08301 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `ign_base_map_fd26` (high) | Base spark advance, FD4C.4=0 / FD20.9=1 (E2 0x0504, values unchanged). |
| [0x03B5](#t03b5) | 0x083B5 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `ign_base_map_alt_fd26` (high) | Base spark advance, FD4C.4=1 / FD20.9=1 (E2 0x05B8, unchanged). |
| [0x0469](#t0469) | 0x08469 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `ign_rpm_add_curve` (high) | Additive spark correction over RPM when FD68.6 && FD2A.1 && !FD4A.12 (E2 0x066C). |
| [0x047D](#t047d) | 0x0847D | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map` (med) | Signed spark correction (value-128), RPM zoom 0xE195 x scaled load; used when coolant-at-start 0xE211 > cal 0x0142 (0 here, so practically always). E2 0x0680. |
| [0x04CE](#t04ce) | 0x084CE | 2D | 9x9 | byte | computed in function (`RL7`) | computed in function (`RL6`) | `ign_afterstart_corr_map_cold` (med) | Same as 0x047D, used when coolant-at-start <= cal 0x0142 (E2 0x06D1). |
| [0x051F](#t051f) | 0x0851F | 2D | 17x9 | byte | Coolant temperature (byte) `0xe253` | Engine load, MAP (byte) `0xe29a` | `ign_coolant_corr_map` (high) | Signed spark correction (value-128) over coolant x load; blended with 0x047D by 0xE213; forced 0 when FD4A.12 (E2 0x0722). |
| [0x05B8](#t05b8) | 0x085B8 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `ign_base_map_fd50_0` (high) | Base spark advance used only when FD4A.12 is set (gear-dependent map, E2 FD50.0). FD4A.12 needs option bit cal 0x0137.7, which is 0: dormant. E2 0x07BB, unchanged. |
| [0x066C](#t066c) | 0x0866C | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `fuel_ve_map` (high) | VE (fuel) factor 0xE0D7 (RPM x MAP), when FD4C.5=0 (E2 0x086F). E3 lowers the two highest-load columns by 3-17 counts below 3500 rpm and raises full load above 3900 rpm by up to +40. |
| [0x0720](#t0720) | 0x08720 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `fuel_ve_map_alt` (med) | As 0x066C, used when FD4C.5=1 (staged alternate map, disabled). E2 0x0923, unchanged. |
| [0x07E3](#t07e3) | 0x087E3 | 2D | 9x9 | byte | RPM zoom (byte) `0xe195` | Air charge (byte) `0xe18e` | `ign_adv_offset_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x0837](#t0837) | 0x08837 | 2D | 9x9 | byte | RPM zoom (byte) `0xe195` | Air charge (byte) `0xe18e` | `fuel_corr_e352_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x0889](#t0889) | 0x08889 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `fuel_corr_e352_rate` (low) | Constant 8 (placeholder or unused feature). |
| [0x0898](#t0898) | 0x08898 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `ign_altmode_rpm_curve` (low) | Constant 0 (placeholder or unused feature). |
| [0x08A9](#t08a9) | 0x088A9 | 2D | 9x9 | byte | RPM zoom (byte) `0xe195` | Air charge (byte) `0xe18e` | `ign_altmode_load_map` (low) | Constant 0 (placeholder or unused feature). |
| [0x08FA](#t08fa) | 0x088FA | 1D | 9 | byte | Transient load (byte) `0xe0df` |  | `ign_antijerk_gain_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x0905](#t0905) | 0x08905 | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | `ign_antijerk_rate_up_pos` (med) | Constant 0 (placeholder or unused feature). |
| [0x090E](#t090e) | 0x0890E | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | `ign_antijerk_rate_up_neg` (med) | Constant 0 (placeholder or unused feature). |
| [0x0917](#t0917) | 0x08917 | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | `ign_antijerk_rate_dn_pos` (med) | Constant 0 (placeholder or unused feature). |
| [0x0920](#t0920) | 0x08920 | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | `ign_antijerk_rate_dn_neg` (med) | Constant 0 (placeholder or unused feature). |
| [0x092E](#t092e) | 0x0892E | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `ign_firstsync_crank_timer_curve` (med) |  |
| [0x0938](#t0938) | 0x08938 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_cut_inhibit_after_start` (med) | Constant 10 (placeholder or unused feature). |
| [0x0959](#t0959) | 0x08959 | 1D | 9 | byte | Coolant at start (byte) `0xe211` |  | `fuel_revlim_cold_timer` (low) | Constant 0 (placeholder or unused feature). |
| [0x0963](#t0963) | 0x08963 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `fuel_fullload_thresh_corr` (low) |  |
| [0x0977](#t0977) | 0x08977 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `fuel_fullload_thresh` (med) | Full-load MAP threshold E0CE over RPM (E2 0x0B7A, `fuel_fullload_detect`). E3: 255 (never full load) up to 2450 rpm, then 202/174/149/101 at 2900-3900 rpm, 69 at 4200 rpm and 0 from 4450 rpm; E2: 224 flat to 3200 rpm, 218 -> 32 above. |
| [0x098B](#t098b) | 0x0898B | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `fuel_fullload_thresh_alt` (med) | Constant 0 (placeholder or unused feature). |
| [0x0A2B](#t0a2b) | 0x08A2B | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `extmod_duty_map` (med) | External-module duty map, all 0 (E2 0x0C2E, also 0). Missed by the E3 Ghidra export (function head 0x12A65A-0x12A69B not disassembled); added through indirect.tsv. |
| [0x0ADF](#t0adf) | 0x08ADF | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `extmod_duty_curve_b` (med) | Curve over RPM, all 0 (E2 0x0CE2). |
| [0x0AF3](#t0af3) | 0x08AF3 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `extmod_duty_curve_a` (med) | Curve over RPM, all 0 (E2 0x0CF6). Row axis = saved RPM axis restored at 0x12A65C (added through indirect.tsv). |
| [0x0B2C](#t0b2c) | 0x08B2C | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | Ignition (medium) |  |
| [0x0BE0](#t0be0) | 0x08BE0 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | Ignition (medium) |  |
| [0x0C95](#t0c95) | 0x08C95 | 1D | 4 | byte | RPM (word) `0xe468` |  | `dwell_rpm_factor` (high) | Constant 128 (placeholder or unused feature). |
| [0x0C99](#t0c99) | 0x08C99 | 1D | 8 | byte | Supply voltage (word) `0xe598` |  | `dwell_ubatt_curve` (high) |  |
| [0x0CA1](#t0ca1) | 0x08CA1 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe194` | `ign_dwell_map` (med) |  |
| [0x0CF2](#t0cf2) | 0x08CF2 | 2D | 9x9 | byte | computed in function (`RL6`) | RPM / 32 (byte) `0xe194` | `ign_dwell_map_alt` (med) |  |
| [0x0D6E](#t0d6e) | 0x08D6E | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0D77](#t0d77) | 0x08D77 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0D80](#t0d80) | 0x08D80 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0D89](#t0d89) | 0x08D89 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0D92](#t0d92) | 0x08D92 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0D9B](#t0d9b) | 0x08D9B | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0DA4](#t0da4) | 0x08DA4 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0DAD](#t0dad) | 0x08DAD | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0DB6](#t0db6) | 0x08DB6 | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0DBF](#t0dbf) | 0x08DBF | 1D | 9 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0DD3](#t0dd3) | 0x08DD3 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | Ignition (medium) |  |
| [0x0DE3](#t0de3) | 0x08DE3 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | Ignition (medium) |  |
| [0x0E97](#t0e97) | 0x08E97 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | Ignition (medium) |  |
| [0x0EA0](#t0ea0) | 0x08EA0 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | Ignition (medium) |  |
| [0x0EA9](#t0ea9) | 0x08EA9 | 1D | 9 | byte | computed in function (`RL5`) |  | Ignition (medium) | Constant 0 (placeholder or unused feature). |
| [0x0EB6](#t0eb6) | 0x08EB6 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | Ignition (medium) |  |
| [0x0ECE](#t0ece) | 0x08ECE | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | Ignition (medium) |  |
| [0x0ED7](#t0ed7) | 0x08ED7 | 1D | 9 | byte | computed in function (`RL7`) |  | Ignition (medium) |  |
| [0x0EE0](#t0ee0) | 0x08EE0 | 1D | 9 | byte | computed in function (`RL7`) |  | Ignition (medium) | Constant 0 (placeholder or unused feature). |
| [0x0EF6](#t0ef6) | 0x08EF6 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | Ignition (medium) |  |
| [0x0F0A](#t0f0a) | 0x08F0A | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | Ignition (medium) |  |
| [0x0F1E](#t0f1e) | 0x08F1E | 1D | 17 | byte | computed in function (`RL6`) |  | Ignition (medium) |  |
| [0x0F42](#t0f42) | 0x08F42 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | Idle air feed-forward (medium) |  |
| [0x0F4D](#t0f4d) | 0x08F4D | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | Idle air feed-forward (medium) |  |
| [0x0F58](#t0f58) | 0x08F58 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | Idle air feed-forward (medium) |  |
| [0x0F63](#t0f63) | 0x08F63 | 1D | 9 | byte | Intake air temperature (byte) `0xe252` |  | Idle air feed-forward (medium) |  |
| [0x0F6C](#t0f6c) | 0x08F6C | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Idle air feed-forward (medium) |  |
| [0x0F75](#t0f75) | 0x08F75 | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Idle air feed-forward (medium) |  |
| [0x0F7E](#t0f7e) | 0x08F7E | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Idle air feed-forward (medium) |  |
| [0x0F87](#t0f87) | 0x08F87 | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Idle air feed-forward (medium) | Constant 0 (placeholder or unused feature). |
| [0x0F90](#t0f90) | 0x08F90 | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Idle air feed-forward (medium) | Constant 0 (placeholder or unused feature). |
| [0x0F99](#t0f99) | 0x08F99 | 1D | 9 | byte | computed in function (`RL6`) |  | Idle air feed-forward (medium) |  |
| [0x0FA2](#t0fa2) | 0x08FA2 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Idle air (medium) |  |
| [0x0FAB](#t0fab) | 0x08FAB | 1D | 17 | byte | computed in function (`RL6`) |  | Idle air (medium) |  |
| [0x0FBC](#t0fbc) | 0x08FBC | 1D | 17 | byte | computed in function (`RL6`) |  | Idle air (medium) |  |
| [0x0FCD](#t0fcd) | 0x08FCD | 1D | 9 | byte | computed in function (`RL4`) |  | Idle air (medium) |  |
| [0x0FDB](#t0fdb) | 0x08FDB | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Idle air (switch-case block) (medium) |  |
| [0x0FE4](#t0fe4) | 0x08FE4 | 1D | 9 | byte | computed in function (`RL6`) |  | Idle air (switch-case block) (medium) |  |
| [0x0FED](#t0fed) | 0x08FED | 1D | 9 | byte | computed in function (`RL6`) |  | Idle air (switch-case block) (medium) |  |
| [0x0FFC](#t0ffc) | 0x08FFC | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Idle air (medium) |  |
| [0x1005](#t1005) | 0x09005 | 1D | 9 | byte | computed in function (`RL6`) |  | Idle air (switch-case block) (medium) |  |
| [0x1018](#t1018) | 0x09018 | 1D | 17 | byte | computed in function (`RL6`) |  | Idle air (medium) |  |
| [0x1029](#t1029) | 0x09029 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | Idle air (medium) |  |
| [0x1034](#t1034) | 0x09034 | 1D | 9 | byte | computed in function (`RL4`) |  | Idle air (medium) |  |
| [0x1052](#t1052) | 0x09052 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `idle_air_init_ect_curve` (med) |  |
| [0x1063](#t1063) | 0x09063 | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_air_init_load_curve` (med) |  |
| [0x1078](#t1078) | 0x09078 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `idle_target_curve` (high) | Idle target rpm/16 over coolant (E2 0x127B). E3 lowers the five coldest points by 48 rpm (1248 -> 1200 rpm at the coldest); warm idle 752 rpm unchanged. |
| [0x1089](#t1089) | 0x09089 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `idle_target_curve_alt` (med) |  |
| [0x109A](#t109a) | 0x0909A | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | `ign_idle_adv_ect` (med) |  |
| [0x10A5](#t10a5) | 0x090A5 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | `ign_idle_adv_ect_alt` (low) | Constant 0 (placeholder or unused feature). |
| [0x10B0](#t10b0) | 0x090B0 | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Ignition (medium) | Constant 0 (placeholder or unused feature). |
| [0x10B9](#t10b9) | 0x090B9 | 1D | 9 | byte | A/C torque estimate (byte) `0xe076` |  | Ignition (medium) | Constant 11 (placeholder or unused feature). |
| [0x1106](#t1106) | 0x09106 | 2D | 9x9 | byte | computed in function (`RL3`) | RPM / 32 (byte) `0xe194` | `knk_step_map_lo` (high) | Constant 0 (placeholder or unused feature). |
| [0x1157](#t1157) | 0x09157 | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe194` | `knk_step_map_mid` (high) |  |
| [0x11A8](#t11a8) | 0x091A8 | 2D | 9x9 | byte | computed in function (`RL4`) | RPM / 32 (byte) `0xe194` | `knk_step_map_hi` (high) |  |
| [0x1277](#t1277) | 0x09277 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `knk_window_start_load` (high) |  |
| [0x1294](#t1294) | 0x09294 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `knk_freq_curve` (high) |  |
| [0x129D](#t129d) | 0x0929D | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `knk_freq_curve_mid` (med) |  |
| [0x12A6](#t12a6) | 0x092A6 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `knk_freq_curve_high` (med) |  |
| [0x12B9](#t12b9) | 0x092B9 | 2D | 20x5 | byte | RPM x8 (word) `0xe46e` | Engine load, corrected (byte) `0xe299` | `knk_gain_map` (high) |  |
| [0x1347](#t1347) | 0x09347 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | Knock (medium) |  |
| [0x1379](#t1379) | 0x09379 | 1D | 8 | byte | RPM / 32 (byte) `0xe194` |  | `knk_cyl_inc_curve` (med) | NEW in E3 (dormant knock adaptation): increment added to the per-cylinder value 0xE170[cyl] when the knock counter reaches 0x2D12. Placeholder data 0..7; axis 0x1352 = 0..7 (degenerate). |
| [0x1381](#t1381) | 0x09381 | 1D | 8 | byte | RPM / 32 (byte) `0xe194` |  | `knk_cyl_dec_curve_a` (med) | NEW in E3 (dormant knock adaptation): decrement of 0xE170[cyl], state 2. Placeholder data. |
| [0x1389](#t1389) | 0x09389 | 1D | 8 | byte | RPM / 32 (byte) `0xe194` |  | `knk_cyl_dec_curve_b` (med) | NEW in E3 (dormant knock adaptation): decrement of 0xE170[cyl], state 1. Placeholder data. |
| [0x1391](#t1391) | 0x09391 | 2D | 8x4 | byte | RPM / 32 (byte) `0xe194` | Engine load, MAP (byte) `0xe29a` | `knk_oct_learn_thr_map` (med) | NEW in E3 (dormant knock adaptation): knock-intensity threshold map RPM/32 x MAP (axes 0x1352, 0x1366 both degenerate 0..n), all 128. |
| [0x13B1](#t13b1) | 0x093B1 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `knk_oct_weight_map` (med) | NEW in E3: RPM x MAP map read by 0x12F976; result compared with cal 0x1351 -> FD26.15. Only on the dormant option 0x0137.5 path. All 128. (Ported name out_main_relay_hold for 0x12F976 is wrong.) |
| [0x1465](#t1465) | 0x09465 | 2D | 4x4 | byte | Coolant temperature (byte) `0xe253` | Charge temperature (byte) `0xe2f6` | `knk_oct_global_limit_map` (med) | NEW in E3 (dormant knock adaptation): coolant x charge temperature limit for 0xE686, all 0; axes 0x136B / 0x1370 are 0..3 (degenerate). |
| [0x14A2](#t14a2) | 0x094A2 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `lam_bias_load` (med) | Lambda switch / bias threshold over load (E2 0x1564, `lam_on_switch`): E3 100-115 (E2 68-100). |
| [0x14AB](#t14ab) | 0x094AB | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `lam_bias_load_hot` (med) | Hot variant of 0x14A2 (E2 0x156D): E3 90-120 (E2 60-100). |
| [0x14B9](#t14b9) | 0x094B9 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `lam_int_rpm` (high) |  |
| [0x14C2](#t14c2) | 0x094C2 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `lam_int_load` (high) |  |
| [0x14CD](#t14cd) | 0x094CD | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_rpm` (high) |  |
| [0x14D8](#t14d8) | 0x094D8 | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_trans_a` (med) | Constant 0 (placeholder or unused feature). |
| [0x14E1](#t14e1) | 0x094E1 | 1D | 9 | byte | computed in function (`RL7`) |  | `lam_pjump_trans_b` (med) | Constant 0 (placeholder or unused feature). |
| [0x14EC](#t14ec) | 0x094EC | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `lam_ol_target_curve` (high) | Open-loop / full-load lambda target over RPM (E2 0x15AE). E3: 128 up to 2450 rpm, then 220/215/227/227 at 2900-3900 rpm and 255 from 4200 rpm; E2 was 150 flat up to 3200 rpm, 166-208 at 3500-4450 rpm. |
| [0x1500](#t1500) | 0x09500 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `lam_ol_target_curve_alt` (high) | Open-loop lambda target used only when FD4A.12 (gear-map flag). All zero (E2 0x15C2). |
| [0x151C](#t151c) | 0x0951C | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `lam_fullload_delay` (med) |  |
| [0x1528](#t1528) | 0x09528 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `lam_test_step_rpm` (low) | Constant 0 (placeholder or unused feature). |
| [0x1531](#t1531) | 0x09531 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `lam_test_step_load` (low) | Constant 0 (placeholder or unused feature). |
| [0x154C](#t154c) | 0x0954C | 2D | 9x9 | byte | Engine load, corrected (byte) `0xe299` | RPM zoom (byte) `0xe195` | `lam_rear_target_map` (med) |  |
| [0x15C5](#t15c5) | 0x095C5 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `lam_heater1_map_limit` (med) |  |
| [0x15D1](#t15d1) | 0x095D1 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `lam_heater2_map_limit` (low) | Constant 255 (placeholder or unused feature). |
| [0x15EC](#t15ec) | 0x095EC | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_flow_gain_rpm` (low) |  |
| [0x15F5](#t15f5) | 0x095F5 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_flow_gain_rpm_alt` (low) |  |
| [0x15FE](#t15fe) | 0x095FE | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_pred_map_max` (low) |  |
| [0x1607](#t1607) | 0x09607 | 1D | 9 | byte | Engine load, corrected (byte) `0xe299` |  | `load_lead_gain_load` (low) |  |
| [0x1610](#t1610) | 0x09610 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_lead_gain_decel` (low) |  |
| [0x1619](#t1619) | 0x09619 | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_lead_gain_accel` (low) |  |
| [0x1625](#t1625) | 0x09625 | 1D | 9 | byte | computed in function (`RL6`) |  | `load_pred_curve` (low) |  |
| [0x1671](#t1671) | 0x09671 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `crank_crank_rpm_vs_clt` (med) |  |
| [0x167D](#t167d) | 0x0967D | 1D | 9 | byte | computed in function (`RL5`) |  | `ign_crank_adv_warm` (high) |  |
| [0x1686](#t1686) | 0x09686 | 1D | 9 | byte | computed in function (`RL4`) |  | `ign_crank_adv_cold` (high) |  |
| [0x1690](#t1690) | 0x09690 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `crank_map_filt_coef` (low) |  |
| [0x169D](#t169d) | 0x0969D | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_accel_tbl` (med) |  |
| [0x16A6](#t16a6) | 0x096A6 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `idle_decel_coolant_tbl` (med) |  |
| [0x16AF](#t16af) | 0x096AF | 1D | 9 | byte | Decel persistence (byte) `0xe198` |  | `idle_decel_persist_tbl` (med) |  |
| [0x16BC](#t16bc) | 0x096BC | 1D | 9 | byte | computed in function (`RL6`) |  | `idle_decel_persist_rpm_tbl` (med) |  |
| [0x172E](#t172e) | 0x0972E | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_setpoint_tbl` (low) |  |
| [0x173F](#t173f) | 0x0973F | 1D | 17 | byte | computed in function (`RL4`) |  | `diag_catmon_threshold_tbl` (low) |  |
| [0x1753](#t1753) | 0x09753 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | OBD diagnostics (medium) |  |
| [0x1807](#t1807) | 0x09807 | 1D | 9 | byte | Vehicle speed (byte) `0xe2af` |  | OBD diagnostics (medium) | Constant 0 (placeholder or unused feature). |
| [0x1810](#t1810) | 0x09810 | 1D | 17 | byte | Modelled load (byte) `0xe1b8` |  | OBD diagnostics (medium) |  |
| [0x1821](#t1821) | 0x09821 | 1D | 17 | byte | Modelled load (byte) `0xe1b8` |  | OBD diagnostics (medium) |  |
| [0x18D8](#t18d8) | 0x098D8 | 1D | 9 | byte | Monitor C ratio (byte) `0xe1f3` |  | OBD diagnostics (medium) | Constant 255 (placeholder or unused feature). |
| [0x18E1](#t18e1) | 0x098E1 | 1D | 9 | byte | Monitor C ratio (byte) `0xe1f3` |  | OBD diagnostics (medium) | Constant 0 (placeholder or unused feature). |
| [0x18EA](#t18ea) | 0x098EA | 1D | 17 | byte | computed in function (`RL7`) |  | OBD diagnostics (medium) | Constant 131 (placeholder or unused feature). |
| [0x190F](#t190f) | 0x0990F | 1D | 10 | byte | RPM x8 (word) `0xe46e` |  | OBD diagnostics (medium) | Constant 59 (placeholder or unused feature). |
| [0x191C](#t191c) | 0x0991C | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | OBD diagnostics (medium) |  |
| [0x1925](#t1925) | 0x09925 | 1D | 17 | byte | RPM-derived index, high byte (byte) `0xe1fc` |  | OBD diagnostics (medium) |  |
| [0x1936](#t1936) | 0x09936 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | OBD diagnostics (medium) | Constant 40 (placeholder or unused feature). |
| [0x1941](#t1941) | 0x09941 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | MAP raw / 4 (byte) `0xf76d` | OBD diagnostics (medium) |  |
| [0x19F5](#t19f5) | 0x099F5 | 2D | 9x5 | byte | RPM-derived index, fraction (byte) `0xe1fd` | MAP raw / 4 (byte) `0xf76d` | OBD diagnostics (medium) | Constant 255 (placeholder or unused feature). |
| [0x1A46](#t1a46) | 0x09A46 | 1D | 13 | byte | MAP raw / 4 (byte) `0xf76d` |  | OBD diagnostics (medium) |  |
| [0x1A54](#t1a54) | 0x09A54 | 1D | 13 | byte | MAP raw / 4 (byte) `0xf76d` |  | OBD diagnostics (medium) |  |
| [0x1A6C](#t1a6c) | 0x09A6C | 1D | 17 | byte | computed in function (`RL4`) |  | Injection (medium) | Constant 0 (placeholder or unused feature). |
| [0x1A8B](#t1a8b) | 0x09A8B | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | Fuel (medium) |  |
| [0x1A9C](#t1a9c) | 0x09A9C | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) | After-start idle-air enrichment curve over time since start (E2 0x1B59). Stock 8201010375 starts 0, 2, 5, 10, 20, 19 ...; this image has 10, 22, 22, 21 in the first 4 points (non-stock, see header). E2: 1, 12, 12, 11, 10 ... |
| [0x1AAD](#t1aad) | 0x09AAD | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1ABE](#t1abe) | 0x09ABE | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1ACF](#t1acf) | 0x09ACF | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) |  |
| [0x1AE0](#t1ae0) | 0x09AE0 | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1AF1](#t1af1) | 0x09AF1 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | Fuel (medium) |  |
| [0x1B02](#t1b02) | 0x09B02 | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) |  |
| [0x1B13](#t1b13) | 0x09B13 | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1B24](#t1b24) | 0x09B24 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1B35](#t1b35) | 0x09B35 | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) | Constant 5 (placeholder or unused feature). |
| [0x1B46](#t1b46) | 0x09B46 | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1B5B](#t1b5b) | 0x09B5B | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) |  |
| [0x1B6C](#t1b6c) | 0x09B6C | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1B7F](#t1b7f) | 0x09B7F | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1B90](#t1b90) | 0x09B90 | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1BA7](#t1ba7) | 0x09BA7 | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) | After-start idle-spark term over time since start, FD1E.5 clear (E2 0x1C64, all 0 in E2). Stock 8201010375 starts 0, 3, 5, 13, 18 ...; this image has 19, 19, 19, 19 in the first 4 points (non-stock, see header). |
| [0x1BB8](#t1bb8) | 0x09BB8 | 1D | 17 | byte | Time since start /16 (byte) `0xe218` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1BC9](#t1bc9) | 0x09BC9 | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1BDA](#t1bda) | 0x09BDA | 1D | 17 | byte | Time since start /32 (byte) `0xe219` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x1BFC](#t1bfc) | 0x09BFC | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Cooling (medium) |  |
| [0x1C0A](#t1c0a) | 0x09C0A | 1D | 9 | byte | Restart counter (byte) `0xe769` |  | `fuel_restart_factor_curve` (low) |  |
| [0x1C18](#t1c18) | 0x09C18 | 1D | 9 | byte | computed in function (`RL4`) |  | Restart fuel (medium) |  |
| [0x1C28](#t1c28) | 0x09C28 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Auxiliary mode (medium) | Constant 0 (placeholder or unused feature). |
| [0x1C38](#t1c38) | 0x09C38 | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | Ignition (medium) | Constant 0 (placeholder or unused feature). |
| [0x1C42](#t1c42) | 0x09C42 | 1D | 17 | byte | Intake air temperature (byte) `0xe252` |  | `ign_iat_corr_curve` (med) |  |
| [0x1C5E](#t1c5e) | 0x09C5E | 1D | 9 | byte | IAT heating index (byte) `0xe25f` |  | Outputs (medium) | Constant 0 (placeholder or unused feature). |
| [0x1C67](#t1c67) | 0x09C67 | 1D | 9 | byte | RPM zoom 2 (byte) `0xe260` |  | Outputs (medium) | Constant 172 (placeholder or unused feature). |
| [0x1C7A](#t1c7a) | 0x09C7A | 1D | 9 | byte | RPM zoom 2 (byte) `0xe260` |  | Outputs (medium) | Constant 0 (placeholder or unused feature). |
| [0x1C83](#t1c83) | 0x09C83 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Outputs (medium) | Constant 0 (placeholder or unused feature). |
| [0x1C90](#t1c90) | 0x09C90 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | `inj_prime_clt` (med) |  |
| [0x1C9B](#t1c9b) | 0x09C9B | 1D | 9 | byte | Battery index (byte) `0xe2ab` |  | `inj_prime_batt` (med) | Constant 128 (placeholder or unused feature). |
| [0x1CA4](#t1ca4) | 0x09CA4 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_crank_clt` (high) |  |
| [0x1CB5](#t1cb5) | 0x09CB5 | 1D | 9 | byte | computed in function (`RL6`) |  | `fuel_crank_rpm` (high) |  |
| [0x1CBE](#t1cbe) | 0x09CBE | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_crank_decay` (med) |  |
| [0x1CCF](#t1ccf) | 0x09CCF | 1D | 9 | byte | Battery index (byte) `0xe2ab` |  | `fuel_crank_batt` (med) | Constant 128 (placeholder or unused feature). |
| [0x1CD9](#t1cd9) | 0x09CD9 | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `inj_eoi_angle_b` (med) |  |
| [0x1CED](#t1ced) | 0x09CED | 1D | 20 | byte | RPM x8 (word) `0xe46e` |  | `inj_eoi_angle_a` (med) |  |
| [0x1D07](#t1d07) | 0x09D07 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | Injection (medium) | Constant 0 (placeholder or unused feature). |
| [0x1D10](#t1d10) | 0x09D10 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `fuel_cut_resume_step` (med) |  |
| [0x1D1A](#t1d1a) | 0x09D1A | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `inj_start_events` (low) | Constant 16 (placeholder or unused feature). |
| [0x1D2F](#t1d2f) | 0x09D2F | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe194` | `inj_pair_split_b_map` (low) |  |
| [0x1D80](#t1d80) | 0x09D80 | 2D | 9x9 | byte | computed in function (`RL5`) | RPM / 32 (byte) `0xe194` | `inj_pair_split_a_map` (low) |  |
| [0x1DD4](#t1dd4) | 0x09DD4 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `inj_pair_split_a_clt2` (low) |  |
| [0x1DDD](#t1ddd) | 0x09DDD | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `inj_pair_split_b_clt2` (low) |  |
| [0x1DE6](#t1de6) | 0x09DE6 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `inj_pair_split_a_clt` (low) |  |
| [0x1DEF](#t1def) | 0x09DEF | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `inj_pair_split_b_clt` (low) |  |
| [0x1DF8](#t1df8) | 0x09DF8 | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_b_cold` (low) |  |
| [0x1E01](#t1e01) | 0x09E01 | 1D | 9 | byte | computed in function (`RL4`) |  | `inj_pair_split_a_cold` (low) | Constant 128 (placeholder or unused feature). |
| [0x1E0D](#t1e0d) | 0x09E0D | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1E26](#t1e26) | 0x09E26 | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1E3F](#t1e3f) | 0x09E3F | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1E58](#t1e58) | 0x09E58 | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1E71](#t1e71) | 0x09E71 | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1E8A](#t1e8a) | 0x09E8A | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1EA3](#t1ea3) | 0x09EA3 | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1EBC](#t1ebc) | 0x09EBC | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1ED5](#t1ed5) | 0x09ED5 | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1EEE](#t1eee) | 0x09EEE | 2D | 5x5 | byte | RPM x8 (word) `0xe46e` | Load for transients (byte) `0xe18f` | Warm-up wall-film maps (medium) |  |
| [0x1F07](#t1f07) | 0x09F07 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | Warm-up wall-film maps (medium) |  |
| [0x1F18](#t1f18) | 0x09F18 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_film_gain_decel` (med) |  |
| [0x1F29](#t1f29) | 0x09F29 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_film_tau_decel` (med) |  |
| [0x1F3A](#t1f3a) | 0x09F3A | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_film_crank_window` (low) |  |
| [0x1F43](#t1f43) | 0x09F43 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_film_tipin_extra` (low) |  |
| [0x1F67](#t1f67) | 0x09F67 | 1D | 9 | byte | After-start progress (byte) `0xe28e` |  | `fuel_trans_as_add` (low) | Constant 0 (placeholder or unused feature). |
| [0x1F70](#t1f70) | 0x09F70 | 1D | 9 | byte | After-start progress (byte) `0xe28e` |  | `fuel_trans_as_sub` (low) | Constant 0 (placeholder or unused feature). |
| [0x1F7D](#t1f7d) | 0x09F7D | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_afterstart_clt` (med) |  |
| [0x1F8E](#t1f8e) | 0x09F8E | 1D | 17 | byte | Intake air temperature (byte) `0xe252` |  | `fuel_afterstart_hot_iat` (med) |  |
| [0x1FA3](#t1fa3) | 0x09FA3 | 1D | 11 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_afterstart_decay_period` (med) |  |
| [0x1FB3](#t1fb3) | 0x09FB3 | 1D | 9 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_warmup_clt_alt` (med) | Constant 32 (placeholder or unused feature). |
| [0x1FBC](#t1fbc) | 0x09FBC | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_warmup_clt` (med) |  |
| [0x1FCF](#t1fcf) | 0x09FCF | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, corrected (byte) `0xe299` | `fuel_warmup_load_map` (med) |  |
| [0x2083](#t2083) | 0x0A083 | 1D | 17 | byte | Coolant temperature (byte) `0xe253` |  | `fuel_warmup_load_weight` (med) |  |
| [0x2094](#t2094) | 0x0A094 | 2D | 20x9 | byte | RPM x8 (word) `0xe46e` | Engine load, corrected (byte) `0xe299` | `fuel_fullload_enrich_map` (med) | Constant 32 (placeholder or unused feature). |
| [0x2148](#t2148) | 0x0A148 | 1D | 17 | byte | computed in function (`RL4`) |  | `fuel_fullload_enrich_clt` (med) |  |
| [0x2159](#t2159) | 0x0A159 | 1D | 17 | byte | RPM / 32 (byte) `0xe194` |  | `fuel_chargetemp_rpm` (med) |  |
| [0x216A](#t216a) | 0x0A16A | 1D | 9 | byte | Engine load, MAP (byte) `0xe29a` |  | `fuel_chargetemp_map` (med) |  |
| [0x2174](#t2174) | 0x0A174 | 1D | 9 | byte | computed in function (`RL4`) |  | Fuel enrichment (medium) |  |
| [0x2180](#t2180) | 0x0A180 | 1D | 9 | byte | computed in function (`RL5`) |  | Sensors (medium) |  |
| [0x21A1](#t21a1) | 0x0A1A1 | 1D | 9 | byte | computed in function (`RL4`) |  | `sens_tps_fullload_curve` (med) |  |
| [0x21AD](#t21ad) | 0x0A1AD | 1D | 9 | byte | RPM zoom (byte) `0xe195` |  | `load_baro_idle_offset` (low) |  |
| [0x21B7](#t21b7) | 0x0A1B7 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `sens_tps_subst_curve` (med) |  |
| [0x21C3](#t21c3) | 0x0A1C3 | 1D | 9 | byte | MAP-plausibility timer (byte) `0xe2a9` |  | `load_map_plaus` (low) |  |
| [0x21D4](#t21d4) | 0x0A1D4 | 1D | 9 | byte | Battery adaptation state (byte) `0xe76c` |  | `batt_adapt_out_curve` (low) |  |
| [0x21DD](#t21dd) | 0x0A1DD | 1D | 9 | byte | computed in function (`(shr r14,#0x8)`) |  | `inj_deadtime_batt` (high) |  |
| [0x21E6](#t21e6) | 0x0A1E6 | 1D | 17 | byte | RPM / 32 (byte) `0xe194` |  | `load_lowflag_thr_hi_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x21F7](#t21f7) | 0x0A1F7 | 1D | 17 | byte | RPM / 32 (byte) `0xe194` |  | `load_lowflag_thr_lo_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x2212](#t2212) | 0x0A212 | 1D | 9 | byte | RPM / 32 (byte) `0xe194` |  | `vss_plaus_load_curve` (med) | Constant 0 (placeholder or unused feature). |
| [0x222A](#t222a) | 0x0A22A | 1D | 9 | byte | Vehicle speed (byte) `0xe2af` |  | `vss_speed_ratelimit_curve` (med) |  |
| [0x2241](#t2241) | 0x0A241 | 2D | 9x9 | byte | RPM x8 (word) `0xe46e` | computed in function (`RL7`) | `ign_altmode_enable_map` (med) | All zeros in this calibration: ign_altmode_switch enable map (alternate-map switch disabled). |
| [0x2AA0](#t2aa0) | 0x0AAA0 | 2D | 20x9 | word | RPM x8 (word) `0xe46e` | Engine load, MAP (byte) `0xe29a` | `lam_purge_flow_map` (med) | Word map RPM x load, rising with both (E2 0x2582): purge flow / air-flow model. |
| [0x2CD6](#t2cd6) | 0x0ACD6 | 1D | 9 | word | computed in function (`RL4`) |  | `idle_ff_fallback_curve` (low) | Constant 0 (placeholder or unused feature). |
| [0x2D00](#t2d00) | 0x0AD00 | 1D | 9 | word | RPM / 32 (byte) `0xe194` |  | `knk_diag_noise_curve` (med) |  |
| [0x2D12](#t2d12) | 0x0AD12 | 1D | 8 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_inc_cnt_thr` (med) | NEW in E3 (dormant): counter threshold (word) for the increment step, all 0. |
| [0x2D22](#t2d22) | 0x0AD22 | 1D | 8 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_dec_cnt_thr` (med) | NEW in E3 (dormant): counter threshold (word) for the decrement step, all 0. |
| [0x2D32](#t2d32) | 0x0AD32 | 1D | 4 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_e686_dec_step` (med) | NEW in E3 (dormant): step for 0xE686 decrease (divided by cal 0x1475), all 0. |
| [0x2D3A](#t2d3a) | 0x0AD3A | 1D | 4 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_e686_inc_step` (med) | NEW in E3 (dormant): step for 0xE686 increase (divided by cal 0x1475), all 0. |
| [0x2D42](#t2d42) | 0x0AD42 | 1D | 4 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_f798_reload` (med) | NEW in E3 (dormant): reload of down-counter 0xF798, all 0. |
| [0x2D4A](#t2d4a) | 0x0AD4A | 1D | 4 | word | RPM / 32 (byte) `0xe194` |  | `knk_cyl_f796_reload` (med) | NEW in E3 (dormant): reload of down-counter 0xF796, all 0. |
| [0x2D54](#t2d54) | 0x0AD54 | 1D | 13 | word | Coolant temperature (byte) `0xe253` |  | `lam_cl_delay_clt` (low) | Curve over coolant, 13 points on byte axis cal 0x1485 (E2 0x27F4 had 9 equidistant points); same end values 1367 -> 94. |
| [0x2D7A](#t2d7a) | 0x0AD7A | 1D | 17 | word | Coolant at start (byte) `0xe211` |  | `lam_int_window_lo` (low) | Constant 65535 (placeholder or unused feature). |
| [0x2D9C](#t2d9c) | 0x0AD9C | 1D | 17 | word | Coolant at start (byte) `0xe211` |  | `lam_int_window_hi` (low) | Constant 0 (placeholder or unused feature). |
| [0x2DCA](#t2dca) | 0x0ADCA | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `lam_rear_delay_clt_curve` (med) |  |
| [0x2DF4](#t2df4) | 0x0ADF4 | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `lam_heater2_delay` (low) |  |
| [0x2E1E](#t2e1e) | 0x0AE1E | 1D | 17 | word | Throttle, relative (byte) `0xe29c` |  | `load_throttle_area` (low) |  |
| [0x2E40](#t2e40) | 0x0AE40 | 1D | 9 | word | computed in function (`(shr r13,#0x8)`) |  | `load_iac_area` (low) |  |
| [0x2ED4](#t2ed4) | 0x0AED4 | 1D | 17 | word | Air charge snapshot (byte) `0xe1e8` |  | `diag_mon_a_shift_max_pos` (med) | Constant 65535 (placeholder or unused feature). |
| [0x2EF6](#t2ef6) | 0x0AEF6 | 1D | 17 | word | Air charge snapshot (byte) `0xe1e8` |  | `diag_mon_a_shift_max_neg` (med) | Constant 65535 (placeholder or unused feature). |
| [0x2F4E](#t2f4e) | 0x0AF4E | 2D | 17x13 | word | RPM-derived index, high byte (byte) `0xe1fc` | MAP raw / 4 (byte) `0xf76d` | OBD diagnostics (medium) |  |
| [0x3108](#t3108) | 0x0B108 | 2D | 17x13 | word | RPM-derived index, high byte (byte) `0xe1fc` | MAP raw / 4 (byte) `0xf76d` | OBD diagnostics (medium) | Constant 0 (placeholder or unused feature). |
| [0x32D0](#t32d0) | 0x0B2D0 | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2ef` |  | Fuel (medium) |  |
| [0x32F2](#t32f2) | 0x0B2F2 | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2ef` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x3314](#t3314) | 0x0B314 | 1D | 17 | word | Coolant at start, rescaled (byte) `0xe2ef` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x3336](#t3336) | 0x0B336 | 1D | 17 | word | Coolant at start (byte) `0xe211` |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x3358](#t3358) | 0x0B358 | 1D | 17 | word | computed in function (`RL4`) |  | Fuel (medium) | Constant 0 (placeholder or unused feature). |
| [0x33D2](#t33d2) | 0x0B3D2 | 1D | 33 | word | A/D raw 0xF9A8 (10-bit) `[0xf9a8]` |  | Coolant sensor (high) | Coolant thermistor curve: A/D counts (axis 0x338E) -> 16-bit temperature value (E2 0x2E68). |
| [0x3436](#t3436) | 0x0B436 | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `fuel_film_deadband_crank` (med) |  |
| [0x3448](#t3448) | 0x0B448 | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `fuel_film_deadband_up` (med) |  |
| [0x345A](#t345a) | 0x0B45A | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `fuel_film_deadband_down` (med) |  |
| [0x346C](#t346c) | 0x0B46C | 1D | 9 | word | Coolant temperature (byte) `0xe253` |  | `fuel_film_tipin_thresh_2` (low) |  |
| [0x34AA](#t34aa) | 0x0B4AA | 1D | 17 | word | computed in function (`RL6`) |  | Vehicle speed (medium) | Constant 0 (placeholder or unused feature). |
| [prog 0x628A](#t628a) | 0x1228A | 1D | 33 | word | A/D raw 0xF99E (10-bit) `[0xf99e]` |  | Intake air temperature sensor (high) | Air-temperature thermistor curve (program flash file 0x1228A, not in the calibration). Used when cal 0x013D.1 = 0. |
| [prog 0x62DE](#t62de) | 0x122DE | 1D | 33 | word | A/D raw 0xF99E (10-bit) `[0xf99e]` |  | Intake air temperature sensor (high) | Air-temperature thermistor curve, variant (program flash file 0x122DE). Live in this calibration (cal 0x013D.1 = 1). |

## Table data

<a id="t00eb"></a>
### 0x00EB · 1D 9 byte · OBD diagnostics

- File offset 0x080EB; read by function(s) 0x1239BE at 0x1239DC
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 225 | 186 | 159 | 139 | 128 |

<a id="t00f4"></a>
### 0x00F4 · 1D 20 byte · OBD diagnostics

- File offset 0x080F4; read by function(s) 0x1239BE at 0x123A22
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 26 | 33 | 43 | 54 | 64 | 73 | 86 | 95 | 103 | 113 | 138 | 153 | 167 | 185 | 202 | 217 | 237 | 248 | 255 |

<a id="t0128"></a>
### 0x0128 · 1D 9 byte · `crank_phase_dmap_curve`

- File offset 0x08128; read by function(s) 0x12555A at 0x125792
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 27 | 27 | 27 | 27 | 31 | 38 | 44 | 50 | 56 |

<a id="t017c"></a>
### 0x017C · 1D 9 byte · `lam_purge_ramp_rpm`

- File offset 0x0817C; read by function(s) 0x12690E at 0x126982
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 15 | 18 | 21 | 21 | 21 | 21 | 24 | 27 | 27 |

<a id="t0199"></a>
### 0x0199 · 2D 20x9 byte · `ign_base_map`

- File offset 0x08199; read by function(s) 0x126B92 at 0x126C26
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Base spark advance, flags FD4C.4=0 / FD20.9=0 (the normal case). E2 0x039C. E3 adds +6..+26 counts at high load (columns 192-255 at all RPM, 128-160 above 3900 rpm); light-load cells unchanged.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 74 | 74 | 74 | 85 | 86 | 76 | 71 | 71 | 70 |
| **750** | 74 | 74 | 74 | 84 | 86 | 77 | 75 | 71 | 70 |
| **848** | 82 | 82 | 82 | 84 | 90 | 79 | 79 | 72 | 71 |
| **1000** | 84 | 84 | 90 | 100 | 106 | 94 | 96 | 82 | 72 |
| **1200** | 92 | 92 | 108 | 122 | 127 | 107 | 107 | 92 | 79 |
| **1400** | 106 | 110 | 122 | 139 | 131 | 116 | 116 | 100 | 87 |
| **1600** | 112 | 111 | 130 | 143 | 134 | 121 | 121 | 106 | 93 |
| **1900** | 120 | 130 | 148 | 150 | 142 | 132 | 129 | 114 | 98 |
| **2100** | 124 | 131 | 148 | 154 | 147 | 135 | 133 | 117 | 102 |
| **2250** | 126 | 133 | 149 | 167 | 161 | 135 | 135 | 119 | 102 |
| **2450** | 129 | 134 | 149 | 167 | 162 | 141 | 137 | 120 | 98 |
| **2900** | 138 | 139 | 156 | 170 | 163 | 146 | 138 | 119 | 97 |
| **3200** | 142 | 144 | 156 | 170 | 162 | 143 | 137 | 121 | 100 |
| **3500** | 148 | 151 | 156 | 168 | 159 | 137 | 136 | 123 | 102 |
| **3900** | 153 | 155 | 162 | 170 | 168 | 150 | 131 | 118 | 114 |
| **4200** | 156 | 158 | 163 | 174 | 170 | 145 | 129 | 117 | 116 |
| **4450** | 159 | 162 | 165 | 171 | 170 | 152 | 135 | 120 | 119 |
| **4900** | 162 | 167 | 170 | 185 | 169 | 152 | 136 | 127 | 127 |
| **5301** | 166 | 168 | 170 | 185 | 168 | 151 | 136 | 127 | 126 |
| **6001** | 168 | 168 | 170 | 187 | 171 | 160 | 136 | 132 | 131 |

<a id="t024d"></a>
### 0x024D · 2D 20x9 byte · `ign_base_map_alt`

- File offset 0x0824D; read by function(s) 0x126B92 at 0x126C42
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Base spark advance, FD4C.4=1 / FD20.9=0 (E2 0x0450). Constant 63 everywhere (placeholder).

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

<a id="t0301"></a>
### 0x0301 · 2D 20x9 byte · `ign_base_map_fd26`

- File offset 0x08301; read by function(s) 0x126B92 at 0x126C1A
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Base spark advance, FD4C.4=0 / FD20.9=1 (E2 0x0504, values unchanged).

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

<a id="t03b5"></a>
### 0x03B5 · 2D 20x9 byte · `ign_base_map_alt_fd26`

- File offset 0x083B5; read by function(s) 0x126B92 at 0x126C36
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Base spark advance, FD4C.4=1 / FD20.9=1 (E2 0x05B8, unchanged).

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

<a id="t0469"></a>
### 0x0469 · 1D 20 byte · `ign_rpm_add_curve`

- File offset 0x08469; read by function(s) 0x126B92 at 0x126C58
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Additive spark correction over RPM when FD68.6 && FD2A.1 && !FD4A.12 (E2 0x066C).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 1 | 2 | 3 | 2 | 2 | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t047d"></a>
### 0x047D · 2D 9x9 byte · `ign_afterstart_corr_map`

- File offset 0x0847D; read by function(s) 0x126B92 at 0x126C76
- Rows: computed in function (`RL7`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: computed in function (`RL6`); axis prog 0x5DB2 (equidistant step 32, 9 pts)
- Signed spark correction (value-128), RPM zoom 0xE195 x scaled load; used when coolant-at-start 0xE211 > cal 0x0142 (0 here, so practically always). E2 0x0680.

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

<a id="t04ce"></a>
### 0x04CE · 2D 9x9 byte · `ign_afterstart_corr_map_cold`

- File offset 0x084CE; read by function(s) 0x126B92 at 0x126C8E
- Rows: computed in function (`RL7`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: computed in function (`RL6`); axis prog 0x5DB2 (equidistant step 32, 9 pts)
- Same as 0x047D, used when coolant-at-start <= cal 0x0142 (E2 0x06D1).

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

<a id="t051f"></a>
### 0x051F · 2D 17x9 byte · `ign_coolant_corr_map`

- File offset 0x0851F; read by function(s) 0x126B92 at 0x126CB2
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB5 (equidistant step 16, 17 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DB6 (equidistant step 32, 9 pts)
- Signed spark correction (value-128) over coolant x load; blended with 0x047D by 0xE213; forced 0 when FD4A.12 (E2 0x0722).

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

<a id="t05b8"></a>
### 0x05B8 · 2D 20x9 byte · `ign_base_map_fd50_0`

- File offset 0x085B8; read by function(s) 0x126B92 at 0x126C06
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Base spark advance used only when FD4A.12 is set (gear-dependent map, E2 FD50.0). FD4A.12 needs option bit cal 0x0137.7, which is 0: dormant. E2 0x07BB, unchanged.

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

<a id="t066c"></a>
### 0x066C · 2D 20x9 byte · `fuel_ve_map`

- File offset 0x0866C; read by function(s) 0x126B92 at 0x126BB4
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- VE (fuel) factor 0xE0D7 (RPM x MAP), when FD4C.5=0 (E2 0x086F). E3 lowers the two highest-load columns by 3-17 counts below 3500 rpm and raises full load above 3900 rpm by up to +40.

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 130 | 112 | 102 | 102 | 103 | 106 | 117 | 120 | 126 |
| **750** | 130 | 103 | 104 | 108 | 109 | 112 | 115 | 118 | 124 |
| **848** | 140 | 103 | 108 | 109 | 110 | 113 | 116 | 119 | 125 |
| **1000** | 155 | 120 | 106 | 108 | 111 | 115 | 118 | 121 | 130 |
| **1200** | 160 | 132 | 111 | 114 | 116 | 118 | 121 | 125 | 134 |
| **1400** | 168 | 135 | 115 | 115 | 113 | 116 | 118 | 122 | 131 |
| **1600** | 170 | 136 | 116 | 118 | 120 | 122 | 125 | 127 | 136 |
| **1900** | 200 | 110 | 108 | 113 | 115 | 119 | 122 | 124 | 128 |
| **2100** | 245 | 132 | 123 | 123 | 124 | 127 | 128 | 130 | 126 |
| **2250** | 230 | 126 | 130 | 128 | 129 | 131 | 133 | 134 | 133 |
| **2450** | 170 | 119 | 121 | 122 | 125 | 128 | 130 | 134 | 139 |
| **2900** | 125 | 93 | 101 | 107 | 112 | 117 | 120 | 123 | 164 |
| **3200** | 190 | 106 | 112 | 116 | 118 | 122 | 125 | 129 | 185 |
| **3500** | 200 | 110 | 116 | 122 | 125 | 128 | 130 | 145 | 174 |
| **3900** | 215 | 142 | 143 | 140 | 142 | 145 | 158 | 164 | 183 |
| **4200** | 227 | 138 | 141 | 142 | 147 | 153 | 158 | 162 | 155 |
| **4450** | 199 | 133 | 141 | 143 | 153 | 159 | 156 | 165 | 184 |
| **4900** | 183 | 116 | 122 | 126 | 143 | 141 | 152 | 157 | 176 |
| **5301** | 175 | 125 | 121 | 117 | 132 | 142 | 150 | 151 | 153 |
| **6001** | 154 | 92 | 85 | 99 | 109 | 118 | 119 | 123 | 121 |

<a id="t0720"></a>
### 0x0720 · 2D 20x9 byte · `fuel_ve_map_alt`

- File offset 0x08720; read by function(s) 0x126B92 at 0x126BC2
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- As 0x066C, used when FD4C.5=1 (staged alternate map, disabled). E2 0x0923, unchanged.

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

<a id="t07e3"></a>
### 0x07E3 · 2D 9x9 byte · `ign_adv_offset_map`

- File offset 0x087E3; read by function(s) 0x128D58 at 0x129002
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe18e`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t0837"></a>
### 0x0837 · 2D 9x9 byte · `fuel_corr_e352_map`

- File offset 0x08837; read by function(s) 0x129020 at 0x129044
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe18e`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t0889"></a>
### 0x0889 · 1D 9 byte · `fuel_corr_e352_rate`

- File offset 0x08889; read by function(s) 0x129020 at 0x12906A
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 | 8 |

<a id="t0898"></a>
### 0x0898 · 1D 9 byte · `ign_altmode_rpm_curve`

- File offset 0x08898; read by function(s) 0x128D58 at 0x128DD6, 0x128EB8
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t08a9"></a>
### 0x08A9 · 2D 9x9 byte · `ign_altmode_load_map`

- File offset 0x088A9; read by function(s) 0x128D58 at 0x128D82
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: Air charge (byte) `0xe18e`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t08fa"></a>
### 0x08FA · 1D 9 byte · `ign_antijerk_gain_curve`

- File offset 0x088FA; read by function(s) 0x128B9C at 0x128BCE, 0x128C48
- Rows: Transient load (byte) `0xe0df`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0905"></a>
### 0x0905 · 1D 9 byte · `ign_antijerk_rate_up_pos`

- File offset 0x08905; read by function(s) 0x129108 at 0x129144
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t090e"></a>
### 0x090E · 1D 9 byte · `ign_antijerk_rate_up_neg`

- File offset 0x0890E; read by function(s) 0x129108 at 0x129170
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0917"></a>
### 0x0917 · 1D 9 byte · `ign_antijerk_rate_dn_pos`

- File offset 0x08917; read by function(s) 0x129196 at 0x1291D8
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0920"></a>
### 0x0920 · 1D 9 byte · `ign_antijerk_rate_dn_neg`

- File offset 0x08920; read by function(s) 0x129196 at 0x129212
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t092e"></a>
### 0x092E · 1D 9 byte · `ign_firstsync_crank_timer_curve`

- File offset 0x0892E; read by function(s) 0x129608 at 0x129618
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 160 | 80 | 40 | 20 | 10 | 8 | 8 | 8 | 8 |

<a id="t0938"></a>
### 0x0938 · 1D 9 byte · `fuel_cut_inhibit_after_start`

- File offset 0x08938; read by function(s) 0x12962C at 0x129660
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t0959"></a>
### 0x0959 · 1D 9 byte · `fuel_revlim_cold_timer`

- File offset 0x08959; read by function(s) 0x12962C at 0x129876
- Rows: Coolant at start (byte) `0xe211`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0963"></a>
### 0x0963 · 1D 20 byte · `fuel_fullload_thresh_corr`

- File offset 0x08963; read by function(s) 0x129A8A at 0x129ACE
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 3 | 5 | 5 | 3 | 3 | 4 | 3 | 4 | 4 |

<a id="t0977"></a>
### 0x0977 · 1D 20 byte · `fuel_fullload_thresh`

- File offset 0x08977; read by function(s) 0x129A8A at 0x129AFE
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Full-load MAP threshold E0CE over RPM (E2 0x0B7A, `fuel_fullload_detect`). E3: 255 (never full load) up to 2450 rpm, then 202/174/149/101 at 2900-3900 rpm, 69 at 4200 rpm and 0 from 4450 rpm; E2: 224 flat to 3200 rpm, 218 -> 32 above.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 202 | 174 | 149 | 101 | 69 | 0 | 0 | 0 | 0 |

<a id="t098b"></a>
### 0x098B · 1D 20 byte · `fuel_fullload_thresh_alt`

- File offset 0x0898B; read by function(s) 0x129A8A at 0x129B14
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0a2b"></a>
### 0x0A2B · 2D 20x9 byte · `extmod_duty_map`

- File offset 0x08A2B; read by function(s) 0x12A65A at 0x12A670
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- External-module duty map, all 0 (E2 0x0C2E, also 0). Missed by the E3 Ghidra export (function head 0x12A65A-0x12A69B not disassembled); added through indirect.tsv.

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

<a id="t0adf"></a>
### 0x0ADF · 1D 20 byte · `extmod_duty_curve_b`

- File offset 0x08ADF; read by function(s) 0x12A65A at 0x12A706
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Curve over RPM, all 0 (E2 0x0CE2).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0af3"></a>
### 0x0AF3 · 1D 20 byte · `extmod_duty_curve_a`

- File offset 0x08AF3; read by function(s) 0x12A65A at 0x12A6B2
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Curve over RPM, all 0 (E2 0x0CF6). Row axis = saved RPM axis restored at 0x12A65C (added through indirect.tsv).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0b2c"></a>
### 0x0B2C · 2D 20x9 byte · Ignition

- File offset 0x08B2C; read by function(s) 0x12B6AA at 0x12B922
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t0be0"></a>
### 0x0BE0 · 2D 20x9 byte · Ignition

- File offset 0x08BE0; read by function(s) 0x12B6AA at 0x12B934, 0x12B96E
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t0c95"></a>
### 0x0C95 · 1D 4 byte · `dwell_rpm_factor`

- File offset 0x08C95; read by function(s) 0x12B9FE at 0x12BB0A
- Rows: RPM (word) `0xe468`; axis cal 0x2C8E (w, 4 pts)

| 400 | 512 | 2500 | 4000 |
| --- | --- | --- | --- |
| 128 | 128 | 128 | 128 |

<a id="t0c99"></a>
### 0x0C99 · 1D 8 byte · `dwell_ubatt_curve`

- File offset 0x08C99; read by function(s) 0x12B9FE at 0x12BAF4
- Rows: Supply voltage (word) `0xe598`; axis cal 0x2C98 (w, 8 pts)

| 12032 | 16000 | 17984 | 20032 | 24000 | 33984 | 48000 | 65472 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 157 | 115 | 93 | 77 | 58 | 36 | 24 | 9 |

<a id="t0ca1"></a>
### 0x0CA1 · 2D 9x9 byte · `ign_dwell_map`

- File offset 0x08CA1; read by function(s) 0x12B9FE at 0x12BAD6
- Rows: computed in function (`RL6`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t0cf2"></a>
### 0x0CF2 · 2D 9x9 byte · `ign_dwell_map_alt`

- File offset 0x08CF2; read by function(s) 0x12B9FE at 0x12BABA
- Rows: computed in function (`RL6`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t0d6e"></a>
### 0x0D6E · 1D 9 byte · Ignition

- File offset 0x08D6E; read by function(s) 0x12BB72 at 0x12BDCC
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0d77"></a>
### 0x0D77 · 1D 9 byte · Ignition

- File offset 0x08D77; read by function(s) 0x12BB72 at 0x12BDE2
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0d80"></a>
### 0x0D80 · 1D 9 byte · Ignition

- File offset 0x08D80; read by function(s) 0x12BB72 at 0x12BDF8
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0d89"></a>
### 0x0D89 · 1D 9 byte · Ignition

- File offset 0x08D89; read by function(s) 0x12BB72 at 0x12BE0E
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0d92"></a>
### 0x0D92 · 1D 9 byte · Ignition

- File offset 0x08D92; read by function(s) 0x12BB72 at 0x12BE20
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 132 | 70 | 54 | 70 | 132 | 144 | 144 |

<a id="t0d9b"></a>
### 0x0D9B · 1D 9 byte · Ignition

- File offset 0x08D9B; read by function(s) 0x12BB72 at 0x12BD62
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0da4"></a>
### 0x0DA4 · 1D 9 byte · Ignition

- File offset 0x08DA4; read by function(s) 0x12BB72 at 0x12BD78
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0dad"></a>
### 0x0DAD · 1D 9 byte · Ignition

- File offset 0x08DAD; read by function(s) 0x12BB72 at 0x12BD8E
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0db6"></a>
### 0x0DB6 · 1D 9 byte · Ignition

- File offset 0x08DB6; read by function(s) 0x12BB72 at 0x12BDA4
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 64 | 64 | 40 | 16 | 32 | 48 | 48 | 48 |

<a id="t0dbf"></a>
### 0x0DBF · 1D 9 byte · Ignition

- File offset 0x08DBF; read by function(s) 0x12BB72 at 0x12BDB6
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 45 | 45 | 45 | 45 | 27 | 45 | 45 | 45 | 45 |

<a id="t0dd3"></a>
### 0x0DD3 · 1D 9 byte · Ignition

- File offset 0x08DD3; read by function(s) 0x12BB72 at 0x12BF1A
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 56 | 56 | 48 | 40 | 56 | 68 | 68 | 68 | 68 |

<a id="t0de3"></a>
### 0x0DE3 · 2D 20x9 byte · Ignition

- File offset 0x08DE3; read by function(s) 0x12BB72 at 0x12BF4E
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 0 | 8 | 15 | 15 | 20 | 20 | 15 | 15 | 15 |
| **750** | 0 | 8 | 16 | 16 | 20 | 20 | 15 | 15 | 15 |
| **848** | 0 | 8 | 15 | 18 | 22 | 22 | 15 | 15 | 15 |
| **1000** | 0 | 8 | 15 | 20 | 24 | 24 | 20 | 20 | 20 |
| **1200** | 0 | 12 | 24 | 28 | 28 | 28 | 24 | 20 | 20 |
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

<a id="t0e97"></a>
### 0x0E97 · 1D 9 byte · Ignition

- File offset 0x08E97; read by function(s) 0x12BB72 at 0x12BFF6
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 8 | 8 | 6 | 5 | 4 | 3 | 3 |

<a id="t0ea0"></a>
### 0x0EA0 · 1D 9 byte · Ignition

- File offset 0x08EA0; read by function(s) 0x12BB72 at 0x12BFD0
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 53 | 53 | 53 | 45 | 40 | 40 | 40 |

<a id="t0ea9"></a>
### 0x0EA9 · 1D 9 byte · Ignition

- File offset 0x08EA9; read by function(s) 0x12C0F6 at 0x12C122
- Rows: computed in function (`RL5`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0eb6"></a>
### 0x0EB6 · 1D 20 byte · Ignition

- File offset 0x08EB6; read by function(s) 0x12C0F6 at 0x12C1D0
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 17 | 24 | 30 | 33 | 33 | 33 | 31 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 | 27 |

<a id="t0ece"></a>
### 0x0ECE · 1D 9 byte · Ignition

- File offset 0x08ECE; read by function(s) 0x12C0F6 at 0x12C1E2, 0x12C292
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 242 | 228 | 217 | 195 | 172 | 135 |

<a id="t0ed7"></a>
### 0x0ED7 · 1D 9 byte · Ignition

- File offset 0x08ED7; read by function(s) 0x12C0F6 at 0x12C23C
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 19 | 27 | 27 | 27 | 27 | 41 | 48 | 48 |

<a id="t0ee0"></a>
### 0x0EE0 · 1D 9 byte · Ignition

- File offset 0x08EE0; read by function(s) 0x12C0F6 at 0x12C256
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0ef6"></a>
### 0x0EF6 · 1D 20 byte · Ignition

- File offset 0x08EF6; read by function(s) 0x12C0F6 at 0x12C35E, 0x12C38A
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 252 | 239 | 216 | 169 | 130 | 95 | 75 | 60 | 41 | 15 | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0f0a"></a>
### 0x0F0A · 1D 20 byte · Ignition

- File offset 0x08F0A; read by function(s) 0x12C0F6 at 0x12C354, 0x12C3B2
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 60 | 60 | 60 | 60 | 60 | 60 | 53 | 45 | 37 | 28 | 15 | 8 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0f1e"></a>
### 0x0F1E · 1D 17 byte · Ignition

- File offset 0x08F1E; read by function(s) 0x12C0F6 at 0x12C370, 0x12C39C
- Rows: computed in function (`RL6`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 5 | 11 | 20 | 30 | 43 | 53 | 62 | 80 | 85 | 85 | 85 | 85 | 85 | 85 | 85 | 85 |

<a id="t0f42"></a>
### 0x0F42 · 1D 11 byte · Idle air feed-forward

- File offset 0x08F42; read by function(s) 0x12D18E at 0x12D1C8
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 86 | 70 | 59 | 51 | 45 | 37 | 31 | 23 | 18 | 15 | 16 |

<a id="t0f4d"></a>
### 0x0F4D · 1D 11 byte · Idle air feed-forward

- File offset 0x08F4D; read by function(s) 0x12D18E at 0x12D204
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 99 | 84 | 69 | 55 | 45 | 32 | 22 | 15 | 9 | 4 | 4 |

<a id="t0f58"></a>
### 0x0F58 · 1D 11 byte · Idle air feed-forward

- File offset 0x08F58; read by function(s) 0x12D18E at 0x12D388
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 47 | 47 | 48 | 49 | 45 | 20 | 18 | 27 | 56 | 44 | 47 |

<a id="t0f63"></a>
### 0x0F63 · 1D 9 byte · Idle air feed-forward

- File offset 0x08F63; read by function(s) 0x12D18E at 0x12D22A
- Rows: Intake air temperature (byte) `0xe252`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2 | 5 | 8 | 11 | 14 | 17 | 20 | 23 |

<a id="t0f6c"></a>
### 0x0F6C · 1D 9 byte · Idle air feed-forward

- File offset 0x08F6C; read by function(s) 0x12D18E at 0x12D294
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 | 38 | 63 | 94 | 125 | 156 | 156 | 156 | 156 |

<a id="t0f75"></a>
### 0x0F75 · 1D 9 byte · Idle air feed-forward

- File offset 0x08F75; read by function(s) 0x12D18E at 0x12D300
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 25 | 42 | 64 | 86 | 98 | 110 | 120 | 130 |

<a id="t0f7e"></a>
### 0x0F7E · 1D 9 byte · Idle air feed-forward

- File offset 0x08F7E; read by function(s) 0x12D18E at 0x12D300
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 12 | 20 | 31 | 40 | 47 | 52 | 56 | 60 | 64 |

<a id="t0f87"></a>
### 0x0F87 · 1D 9 byte · Idle air feed-forward

- File offset 0x08F87; read by function(s) 0x12D18E at 0x12D300
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0f90"></a>
### 0x0F90 · 1D 9 byte · Idle air feed-forward

- File offset 0x08F90; read by function(s) 0x12D18E at 0x12D300
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t0f99"></a>
### 0x0F99 · 1D 9 byte · Idle air feed-forward

- File offset 0x08F99; read by function(s) 0x12D18E at 0x12D31A
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 64 | 70 | 67 | 60 | 52 | 44 | 40 | 40 | 40 |

<a id="t0fa2"></a>
### 0x0FA2 · 1D 9 byte · Idle air

- File offset 0x08FA2; read by function(s) 0x12D494 at 0x12D50C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 30 | 60 | 80 | 95 | 105 | 112 | 120 | 120 | 120 |

<a id="t0fab"></a>
### 0x0FAB · 1D 17 byte · Idle air

- File offset 0x08FAB; read by function(s) 0x12D494 at 0x12D4CA
- Rows: computed in function (`RL6`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 20 | 25 | 25 | 25 | 33 | 37 | 50 | 66 | 75 | 90 | 115 | 140 | 170 | 200 |

<a id="t0fbc"></a>
### 0x0FBC · 1D 17 byte · Idle air

- File offset 0x08FBC; read by function(s) 0x12D494 at 0x12D4F8
- Rows: computed in function (`RL6`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 8 | 13 | 16 | 19 | 26 | 32 | 37 | 44 | 50 | 56 | 63 | 75 | 80 | 78 |

<a id="t0fcd"></a>
### 0x0FCD · 1D 9 byte · Idle air

- File offset 0x08FCD; read by function(s) 0x12D494 at 0x12D4E0
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 180 | 220 | 255 | 255 | 125 | 0 | 0 |

<a id="t0fdb"></a>
### 0x0FDB · 1D 9 byte · Idle air (switch-case block)

- File offset 0x08FDB; read by function(s) 0x12CDA8, 0x12D9A8 at 0x12CE96, 0x12D9C4
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 90 | 62 | 45 | 33 | 25 | 22 | 21 | 20 | 21 |

<a id="t0fe4"></a>
### 0x0FE4 · 1D 9 byte · Idle air (switch-case block)

- File offset 0x08FE4; read by function(s) 0x12CDA8, 0x12D02E at 0x12CE52, 0x12D052
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 20 | 20 | 30 | 32 | 35 | 37 | 39 | 41 | 43 |

<a id="t0fed"></a>
### 0x0FED · 1D 9 byte · Idle air (switch-case block)

- File offset 0x08FED; read by function(s) 0x12CDA8 at 0x12CE04
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 45 | 42 | 39 | 36 | 35 | 35 | 35 | 35 |

<a id="t0ffc"></a>
### 0x0FFC · 1D 9 byte · Idle air

- File offset 0x08FFC; read by function(s) 0x12D9A8 at 0x12D9E2
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 36 | 29 | 24 | 20 | 16 | 15 | 14 | 14 | 14 |

<a id="t1005"></a>
### 0x1005 · 1D 9 byte · Idle air (switch-case block)

- File offset 0x09005; read by function(s) 0x12D02E, 0x12D136, 0x12D726 at 0x12D0D4, 0x12D15C, 0x12D7CA
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 22 | 22 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |

<a id="t1018"></a>
### 0x1018 · 1D 17 byte · Idle air

- File offset 0x09018; read by function(s) 0x12D526 at 0x12D5C6
- Rows: computed in function (`RL6`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 15 | 31 | 47 | 61 | 76 | 90 | 90 | 80 | 60 | 40 | 20 | 0 | 0 | 0 | 0 |

<a id="t1029"></a>
### 0x1029 · 1D 11 byte · Idle air

- File offset 0x09029; read by function(s) 0x12D526 at 0x12D59C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 8 | 30 | 48 | 66 | 84 | 84 | 84 |

<a id="t1034"></a>
### 0x1034 · 1D 9 byte · Idle air

- File offset 0x09034; read by function(s) 0x12D526 at 0x12D5B2
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 200 | 200 | 200 | 150 | 110 | 50 | 0 | 0 |

<a id="t1052"></a>
### 0x1052 · 1D 17 byte · `idle_air_init_ect_curve`

- File offset 0x09052; read by function(s) 0x12DCFC at 0x12DD20
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 218 | 168 | 113 | 78 | 65 | 58 | 54 | 50 | 46 | 43 | 40 | 37 | 35 | 35 | 36 | 37 |

<a id="t1063"></a>
### 0x1063 · 1D 9 byte · `idle_air_init_load_curve`

- File offset 0x09063; read by function(s) 0x12DCFC at 0x12DD32
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 45 | 50 | 55 | 61 | 68 | 78 | 89 |

<a id="t1078"></a>
### 0x1078 · 1D 17 byte · `idle_target_curve`

- File offset 0x09078; read by function(s) 0x12DF74 at 0x12DF8C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)
- Idle target rpm/16 over coolant (E2 0x127B). E3 lowers the five coldest points by 48 rpm (1248 -> 1200 rpm at the coldest); warm idle 752 rpm unchanged.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 75 | 75 | 72 | 69 | 66 | 63 | 61 | 58 | 55 | 53 | 50 | 47 | 47 | 47 | 47 | 49 | 51 |

<a id="t1089"></a>
### 0x1089 · 1D 17 byte · `idle_target_curve_alt`

- File offset 0x09089; read by function(s) 0x12DF74 at 0x12DFAA
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 88 | 83 | 78 | 73 | 68 | 72 | 60 | 58 | 56 | 54 | 51 | 49 | 47 | 47 | 47 | 49 | 52 |

<a id="t109a"></a>
### 0x109A · 1D 11 byte · `ign_idle_adv_ect`

- File offset 0x0909A; read by function(s) 0x12E1F6 at 0x12E24A
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 103 | 103 | 103 | 99 | 95 | 90 | 84 | 79 | 74 | 74 | 74 |

<a id="t10a5"></a>
### 0x10A5 · 1D 11 byte · `ign_idle_adv_ect_alt`

- File offset 0x090A5; read by function(s) 0x12E1F6 at 0x12E266
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10b0"></a>
### 0x10B0 · 1D 9 byte · Ignition

- File offset 0x090B0; read by function(s) 0x12E1F6 at 0x12E282
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t10b9"></a>
### 0x10B9 · 1D 9 byte · Ignition

- File offset 0x090B9; read by function(s) 0x12E1F6 at 0x12E298
- Rows: A/C torque estimate (byte) `0xe076`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 |

<a id="t1106"></a>
### 0x1106 · 2D 9x9 byte · `knk_step_map_lo`

- File offset 0x09106; read by function(s) 0x12EED2 at 0x12EFA4
- Rows: computed in function (`RL3`); axis cal 0x11F9 (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t1157"></a>
### 0x1157 · 2D 9x9 byte · `knk_step_map_mid`

- File offset 0x09157; read by function(s) 0x12EED2 at 0x12EFD6
- Rows: computed in function (`RL5`); axis cal 0x11F9 (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DC5 (b, 9 pts)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **40** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **70** | 0 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| **80** | 0 | 3 | 4 | 4 | 4 | 4 | 4 | 4 | 4 |
| **90** | 1 | 3 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |
| **100** | 2 | 3 | 6 | 6 | 6 | 6 | 6 | 6 | 6 |
| **110** | 3 | 5 | 7 | 8 | 8 | 8 | 8 | 8 | 8 |
| **130** | 5 | 6 | 8 | 9 | 9 | 9 | 9 | 9 | 9 |
| **160** | 6 | 7 | 9 | 9 | 10 | 10 | 10 | 10 | 10 |
| **200** | 6 | 8 | 9 | 9 | 10 | 10 | 10 | 10 | 10 |

<a id="t11a8"></a>
### 0x11A8 · 2D 9x9 byte · `knk_step_map_hi`

- File offset 0x091A8; read by function(s) 0x12EED2 at 0x12EFFE
- Rows: computed in function (`RL4`); axis cal 0x11F9 (b, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DC5 (b, 9 pts)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **40** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **70** | 0 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| **80** | 0 | 4 | 7 | 7 | 7 | 7 | 7 | 7 | 7 |
| **90** | 1 | 5 | 8 | 8 | 8 | 8 | 8 | 8 | 8 |
| **100** | 2 | 6 | 9 | 9 | 9 | 9 | 9 | 9 | 9 |
| **110** | 3 | 8 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |
| **130** | 5 | 8 | 10 | 11 | 11 | 11 | 11 | 11 | 11 |
| **160** | 6 | 8 | 10 | 12 | 13 | 13 | 13 | 13 | 13 |
| **200** | 6 | 8 | 10 | 12 | 13 | 13 | 13 | 13 | 13 |

<a id="t1277"></a>
### 0x1277 · 1D 9 byte · `knk_window_start_load`

- File offset 0x09277; read by function(s) 0x12E526 at 0x12E952
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 2 | 3 | 3 | 5 | 5 |

<a id="t1294"></a>
### 0x1294 · 1D 9 byte · `knk_freq_curve`

- File offset 0x09294; read by function(s) 0x12EB74 at 0x12EB8E
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 37 | 38 | 38 | 41 | 41 |

<a id="t129d"></a>
### 0x129D · 1D 9 byte · `knk_freq_curve_mid`

- File offset 0x0929D; read by function(s) 0x12EB74 at 0x12EBAC
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 39 | 40 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t12a6"></a>
### 0x12A6 · 1D 9 byte · `knk_freq_curve_high`

- File offset 0x092A6; read by function(s) 0x12EB74 at 0x12EBC0
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 38 | 38 | 38 | 44 | 44 | 41 | 41 | 41 | 41 |

<a id="t12b9"></a>
### 0x12B9 · 2D 20x5 byte · `knk_gain_map`

- File offset 0x092B9; read by function(s) 0x12ED3A at 0x12EE12
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe299`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **600** | 0 | 3 | 5 | 7 | 11 |
| **750** | 0 | 3 | 5 | 7 | 11 |
| **848** | 0 | 3 | 5 | 7 | 11 |
| **1000** | 0 | 3 | 9 | 11 | 14 |
| **1200** | 0 | 2 | 9 | 11 | 16 |
| **1400** | 0 | 2 | 9 | 12 | 16 |
| **1600** | 2 | 2 | 9 | 12 | 18 |
| **1900** | 2 | 2 | 10 | 13 | 19 |
| **2100** | 2 | 3 | 10 | 13 | 19 |
| **2250** | 3 | 4 | 10 | 13 | 19 |
| **2450** | 6 | 6 | 11 | 13 | 19 |
| **2900** | 8 | 8 | 13 | 16 | 21 |
| **3200** | 11 | 14 | 17 | 19 | 20 |
| **3500** | 13 | 15 | 24 | 25 | 25 |
| **3900** | 25 | 21 | 22 | 25 | 25 |
| **4200** | 30 | 28 | 26 | 26 | 28 |
| **4450** | 38 | 34 | 27 | 27 | 29 |
| **4900** | 29 | 29 | 28 | 28 | 34 |
| **5301** | 31 | 32 | 35 | 24 | 28 |
| **6001** | 26 | 30 | 38 | 32 | 32 |

<a id="t1347"></a>
### 0x1347 · 1D 9 byte · Knock

- File offset 0x09347; read by function(s) 0x12F470 at 0x12F4C4
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 8 | 8 | 10 | 14 | 16 | 5 | 5 |

<a id="t1379"></a>
### 0x1379 · 1D 8 byte · `knk_cyl_inc_curve`

- File offset 0x09379; read by function(s) 0x12F9DC at 0x12FA20
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- NEW in E3 (dormant knock adaptation): increment added to the per-cylinder value 0xE170[cyl] when the knock counter reaches 0x2D12. Placeholder data 0..7; axis 0x1352 = 0..7 (degenerate).

| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |

<a id="t1381"></a>
### 0x1381 · 1D 8 byte · `knk_cyl_dec_curve_a`

- File offset 0x09381; read by function(s) 0x12FA5C at 0x12FAF8
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- NEW in E3 (dormant knock adaptation): decrement of 0xE170[cyl], state 2. Placeholder data.

| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |

<a id="t1389"></a>
### 0x1389 · 1D 8 byte · `knk_cyl_dec_curve_b`

- File offset 0x09389; read by function(s) 0x12FA5C at 0x12FB0C
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- NEW in E3 (dormant knock adaptation): decrement of 0xE170[cyl], state 1. Placeholder data.

| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |

<a id="t1391"></a>
### 0x1391 · 2D 8x4 byte · `knk_oct_learn_thr_map`

- File offset 0x09391; read by function(s) 0x12FA5C at 0x12FA9C
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis cal 0x1366 (b, 4 pts)
- NEW in E3 (dormant knock adaptation): knock-intensity threshold map RPM/32 x MAP (axes 0x1352, 0x1366 both degenerate 0..n), all 128.

| ↓ / → | 0 | 1 | 2 | 3 |
| --- | --- | --- | --- | --- |
| **0** | 128 | 128 | 128 | 128 |
| **1** | 128 | 128 | 128 | 128 |
| **2** | 128 | 128 | 128 | 128 |
| **3** | 128 | 128 | 128 | 128 |
| **4** | 128 | 128 | 128 | 128 |
| **5** | 128 | 128 | 128 | 128 |
| **6** | 128 | 128 | 128 | 128 |
| **7** | 128 | 128 | 128 | 128 |

<a id="t13b1"></a>
### 0x13B1 · 2D 20x9 byte · `knk_oct_weight_map`

- File offset 0x093B1; read by function(s) 0x12F976 at 0x12F98A
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- NEW in E3: RPM x MAP map read by 0x12F976; result compared with cal 0x1351 -> FD26.15. Only on the dormant option 0x0137.5 path. All 128. (Ported name out_main_relay_hold for 0x12F976 is wrong.)

| ↓ / → | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **600** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **750** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **848** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **1000** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **1200** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **1400** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **1600** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **1900** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **2100** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **2250** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **2450** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **2900** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **3200** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **3500** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **3900** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **4200** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **4450** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **4900** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **5301** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| **6001** | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1465"></a>
### 0x1465 · 2D 4x4 byte · `knk_oct_global_limit_map`

- File offset 0x09465; read by function(s) 0x12FE2E at 0x12FE4C
- Rows: Coolant temperature (byte) `0xe253`; axis cal 0x136B (b, 4 pts)
- Columns: Charge temperature (byte) `0xe2f6`; axis cal 0x1370 (b, 4 pts)
- NEW in E3 (dormant knock adaptation): coolant x charge temperature limit for 0xE686, all 0; axes 0x136B / 0x1370 are 0..3 (degenerate).

| ↓ / → | 0 | 1 | 2 | 3 |
| --- | --- | --- | --- | --- |
| **0** | 0 | 0 | 0 | 0 |
| **1** | 0 | 0 | 0 | 0 |
| **2** | 0 | 0 | 0 | 0 |
| **3** | 0 | 0 | 0 | 0 |

<a id="t14a2"></a>
### 0x14A2 · 1D 9 byte · `lam_bias_load`

- File offset 0x094A2; read by function(s) 0x13094C at 0x1309E8
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)
- Lambda switch / bias threshold over load (E2 0x1564, `lam_on_switch`): E3 100-115 (E2 68-100).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 115 | 115 | 115 | 115 | 110 | 100 | 100 | 100 | 100 |

<a id="t14ab"></a>
### 0x14AB · 1D 9 byte · `lam_bias_load_hot`

- File offset 0x094AB; read by function(s) 0x13094C at 0x130A00
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)
- Hot variant of 0x14A2 (E2 0x156D): E3 90-120 (E2 60-100).

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 120 | 120 | 115 | 110 | 90 | 90 | 90 | 90 | 90 |

<a id="t14b9"></a>
### 0x14B9 · 1D 9 byte · `lam_int_rpm`

- File offset 0x094B9; read by function(s) 0x130E64 at 0x130E96
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 64 | 90 | 128 | 144 | 171 | 194 | 204 | 204 |

<a id="t14c2"></a>
### 0x14C2 · 1D 9 byte · `lam_int_load`

- File offset 0x094C2; read by function(s) 0x130E64 at 0x130EA8
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 45 | 45 | 45 | 55 | 70 | 80 | 70 | 60 | 60 |

<a id="t14cd"></a>
### 0x14CD · 1D 9 byte · `lam_pjump_rpm`

- File offset 0x094CD; read by function(s) 0x13075C at 0x1307E2
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 13 | 14 | 15 | 16 | 18 | 18 | 18 | 18 | 18 |

<a id="t14d8"></a>
### 0x14D8 · 1D 9 byte · `lam_pjump_trans_a`

- File offset 0x094D8; read by function(s) 0x13075C at 0x1307CC
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t14e1"></a>
### 0x14E1 · 1D 9 byte · `lam_pjump_trans_b`

- File offset 0x094E1; read by function(s) 0x13075C at 0x1307A2
- Rows: computed in function (`RL7`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t14ec"></a>
### 0x14EC · 1D 20 byte · `lam_ol_target_curve`

- File offset 0x094EC; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Open-loop / full-load lambda target over RPM (E2 0x15AE). E3: 128 up to 2450 rpm, then 220/215/227/227 at 2900-3900 rpm and 255 from 4200 rpm; E2 was 150 flat up to 3200 rpm, 166-208 at 3500-4450 rpm.

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 220 | 215 | 227 | 227 | 255 | 255 | 255 | 255 | 255 |

<a id="t1500"></a>
### 0x1500 · 1D 20 byte · `lam_ol_target_curve_alt`

- File offset 0x09500; read by function(s) 0x13062A at 0x130648
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Open-loop lambda target used only when FD4A.12 (gear-map flag). All zero (E2 0x15C2).

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t151c"></a>
### 0x151C · 1D 9 byte · `lam_fullload_delay`

- File offset 0x0951C; read by function(s) 0x130812 at 0x1308A2
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 64 | 64 | 64 | 33 | 3 | 0 |

<a id="t1528"></a>
### 0x1528 · 1D 9 byte · `lam_test_step_rpm`

- File offset 0x09528; read by function(s) 0x130BC4 at 0x130BF6, 0x130C52
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1531"></a>
### 0x1531 · 1D 9 byte · `lam_test_step_load`

- File offset 0x09531; read by function(s) 0x130BC4 at 0x130C08, 0x130C64
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t154c"></a>
### 0x154C · 2D 9x9 byte · `lam_rear_target_map`

- File offset 0x0954C; read by function(s) 0x131052 at 0x131092
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: RPM zoom (byte) `0xe195`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t15c5"></a>
### 0x15C5 · 1D 9 byte · `lam_heater1_map_limit`

- File offset 0x095C5; read by function(s) 0x13198A at 0x131B36
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 156 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t15d1"></a>
### 0x15D1 · 1D 9 byte · `lam_heater2_map_limit`

- File offset 0x095D1; read by function(s) 0x13198A at 0x131BA2
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t15ec"></a>
### 0x15EC · 1D 9 byte · `load_flow_gain_rpm`

- File offset 0x095EC; read by function(s) 0x131F94 at 0x132036
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 130 | 150 | 160 | 170 | 180 | 190 | 190 | 190 | 190 |

<a id="t15f5"></a>
### 0x15F5 · 1D 9 byte · `load_flow_gain_rpm_alt`

- File offset 0x095F5; read by function(s) 0x131F94 at 0x132054
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 224 | 205 | 183 | 179 | 170 | 167 | 167 | 166 | 170 |

<a id="t15fe"></a>
### 0x15FE · 1D 9 byte · `load_pred_map_max`

- File offset 0x095FE; read by function(s) 0x132368 at 0x132378
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 245 | 228 | 209 | 197 | 190 | 183 | 181 |

<a id="t1607"></a>
### 0x1607 · 1D 9 byte · `load_lead_gain_load`

- File offset 0x09607; read by function(s) 0x131F94 at 0x13214C
- Rows: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 254 | 250 |

<a id="t1610"></a>
### 0x1610 · 1D 9 byte · `load_lead_gain_decel`

- File offset 0x09610; read by function(s) 0x131F94 at 0x132124
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 21 | 21 | 22 | 23 | 24 | 26 | 28 | 29 | 30 |

<a id="t1619"></a>
### 0x1619 · 1D 9 byte · `load_lead_gain_accel`

- File offset 0x09619; read by function(s) 0x131F94 at 0x1320F4
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 7 | 10 | 12 | 15 | 18 | 21 | 22 | 23 |

<a id="t1625"></a>
### 0x1625 · 1D 9 byte · `load_pred_curve`

- File offset 0x09625; read by function(s) 0x13227C at 0x132340
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 78 | 128 | 167 | 195 | 217 | 236 | 243 | 249 | 255 |

<a id="t1671"></a>
### 0x1671 · 1D 9 byte · `crank_crank_rpm_vs_clt`

- File offset 0x09671; read by function(s) 0x1325EA at 0x1325FA
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 50 | 60 | 88 | 100 | 120 | 123 | 128 | 128 | 128 |

<a id="t167d"></a>
### 0x167D · 1D 9 byte · `ign_crank_adv_warm`

- File offset 0x0967D; read by function(s) 0x132584 at 0x1325BE
- Rows: computed in function (`RL5`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 84 | 84 | 84 | 85 | 86 | 87 | 88 | 89 | 90 |

<a id="t1686"></a>
### 0x1686 · 1D 9 byte · `ign_crank_adv_cold`

- File offset 0x09686; read by function(s) 0x132584 at 0x1325D4
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 74 | 74 | 79 | 87 | 95 | 103 | 106 | 106 | 106 |

<a id="t1690"></a>
### 0x1690 · 1D 9 byte · `crank_map_filt_coef`

- File offset 0x09690; read by function(s) 0x1323CE, 0x13253C at 0x132416, 0x13254A
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 251 | 220 | 186 | 160 | 139 | 122 | 109 | 99 |

<a id="t169d"></a>
### 0x169D · 1D 9 byte · `idle_decel_accel_tbl`

- File offset 0x0969D; read by function(s) 0x1327F2 at 0x132854
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 90 | 60 | 30 | 20 | 40 | 70 | 100 | 125 |

<a id="t16a6"></a>
### 0x16A6 · 1D 9 byte · `idle_decel_coolant_tbl`

- File offset 0x096A6; read by function(s) 0x1327F2 at 0x132866
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 180 | 180 | 180 | 180 | 190 | 210 | 210 | 210 |

<a id="t16af"></a>
### 0x16AF · 1D 9 byte · `idle_decel_persist_tbl`

- File offset 0x096AF; read by function(s) 0x1327F2 at 0x132886
- Rows: Decel persistence (byte) `0xe198`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 224 | 160 | 64 | 0 | 0 |

<a id="t16bc"></a>
### 0x16BC · 1D 9 byte · `idle_decel_persist_rpm_tbl`

- File offset 0x096BC; read by function(s) 0x1328CA at 0x132910
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 122 | 122 | 122 | 122 | 128 | 134 | 134 | 134 | 134 |

<a id="t172e"></a>
### 0x172E · 1D 17 byte · `diag_catmon_setpoint_tbl`

- File offset 0x0972E; read by function(s) 0x1337B4 at 0x133928
- Rows: computed in function (`RL4`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 62 | 60 | 54 | 50 | 44 | 40 | 39 | 38 | 38 | 36 | 35 | 34 | 32 | 30 | 28 | 26 | 24 |

<a id="t173f"></a>
### 0x173F · 1D 17 byte · `diag_catmon_threshold_tbl`

- File offset 0x0973F; read by function(s) 0x1337B4 at 0x133D7E
- Rows: computed in function (`RL4`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 18 | 18 | 17 | 15 | 13 | 12 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 11 | 12 |

<a id="t1753"></a>
### 0x1753 · 2D 20x9 byte · OBD diagnostics

- File offset 0x09753; read by function(s) 0x1343CE at 0x134424
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t1807"></a>
### 0x1807 · 1D 9 byte · OBD diagnostics

- File offset 0x09807; read by function(s) 0x1343CE at 0x134408
- Rows: Vehicle speed (byte) `0xe2af`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1810"></a>
### 0x1810 · 1D 17 byte · OBD diagnostics

- File offset 0x09810; read by function(s) 0x1343CE at 0x134450
- Rows: Modelled load (byte) `0xe1b8`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 5 | 9 | 17 | 17 | 25 | 40 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t1821"></a>
### 0x1821 · 1D 17 byte · OBD diagnostics

- File offset 0x09821; read by function(s) 0x1343CE at 0x134474
- Rows: Modelled load (byte) `0xe1b8`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |

<a id="t18d8"></a>
### 0x18D8 · 1D 9 byte · OBD diagnostics

- File offset 0x098D8; read by function(s) 0x136006 at 0x136186
- Rows: Monitor C ratio (byte) `0xe1f3`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |

<a id="t18e1"></a>
### 0x18E1 · 1D 9 byte · OBD diagnostics

- File offset 0x098E1; read by function(s) 0x136006 at 0x13619E
- Rows: Monitor C ratio (byte) `0xe1f3`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t18ea"></a>
### 0x18EA · 1D 17 byte · OBD diagnostics

- File offset 0x098EA; read by function(s) 0x136006 at 0x1361CA
- Rows: computed in function (`RL7`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 | 131 |

<a id="t190f"></a>
### 0x190F · 1D 10 byte · OBD diagnostics

- File offset 0x0990F; read by function(s) 0x13628C at 0x1362E4
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2F28 (w, 10 pts)

| 1400 | 1800 | 2000 | 2200 | 2500 | 2800 | 3000 | 3300 | 3800 | 4000 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 | 59 |

<a id="t191c"></a>
### 0x191C · 1D 9 byte · OBD diagnostics

- File offset 0x0991C; read by function(s) 0x136D7E at 0x136D8C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 39 | 32 | 24 | 17 | 11 | 5 | 0 | 0 | 0 |

<a id="t1925"></a>
### 0x1925 · 1D 17 byte · OBD diagnostics

- File offset 0x09925; read by function(s) 0x136D7E at 0x136DA0
- Rows: RPM-derived index, high byte (byte) `0xe1fc`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 48 | 48 | 51 | 51 | 51 | 53 | 53 | 53 | 53 | 56 | 58 | 59 | 64 | 70 | 76 | 83 | 88 |

<a id="t1936"></a>
### 0x1936 · 1D 11 byte · OBD diagnostics

- File offset 0x09936; read by function(s) 0x13656A at 0x1367A6
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 | 40 |

<a id="t1941"></a>
### 0x1941 · 2D 20x9 byte · OBD diagnostics

- File offset 0x09941; read by function(s) 0x13656A at 0x1367C2
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: MAP raw / 4 (byte) `0xf76d`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t19f5"></a>
### 0x19F5 · 2D 9x5 byte · OBD diagnostics

- File offset 0x099F5; read by function(s) 0x13656A at 0x1367DA
- Rows: RPM-derived index, fraction (byte) `0xe1fd`; axis prog 0x5DB7 (equidistant step 32, 9 pts)
- Columns: MAP raw / 4 (byte) `0xf76d`; axis prog 0x5DB8 (equidistant step 64, 5 pts)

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

<a id="t1a46"></a>
### 0x1A46 · 1D 13 byte · OBD diagnostics

- File offset 0x09A46; read by function(s) 0x136F90 at 0x136FAE
- Rows: MAP raw / 4 (byte) `0xf76d`; axis cal 0x1A2A (b, 13 pts)

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 4 | 4 | 5 | 6 | 8 | 11 | 13 | 17 | 19 | 22 | 26 | 41 | 55 |

<a id="t1a54"></a>
### 0x1A54 · 1D 13 byte · OBD diagnostics

- File offset 0x09A54; read by function(s) 0x136F90 at 0x137100
- Rows: MAP raw / 4 (byte) `0xf76d`; axis cal 0x1A2A (b, 13 pts)

| 26 | 34 | 42 | 50 | 58 | 66 | 74 | 85 | 96 | 107 | 134 | 188 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 60 | 60 | 60 | 70 | 100 | 140 | 160 | 170 | 190 | 200 | 210 | 210 |

<a id="t1a6c"></a>
### 0x1A6C · 1D 17 byte · Injection

- File offset 0x09A6C; read by function(s) 0x137422 at 0x137452
- Rows: computed in function (`RL4`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1a8b"></a>
### 0x1A8B · 1D 17 byte · Fuel

- File offset 0x09A8B; read by function(s) 0x137B70 at 0x137CE8
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1a9c"></a>
### 0x1A9C · 1D 17 byte · Fuel

- File offset 0x09A9C; read by function(s) 0x137B70 at 0x137D10
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)
- After-start idle-air enrichment curve over time since start (E2 0x1B59). Stock 8201010375 starts 0, 2, 5, 10, 20, 19 ...; this image has 10, 22, 22, 21 in the first 4 points (non-stock, see header). E2: 1, 12, 12, 11, 10 ...

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 22 | 22 | 21 | 20 | 19 | 18 | 17 | 16 | 15 | 14 | 13 | 11 | 9 | 7 | 5 | 5 |

<a id="t1aad"></a>
### 0x1AAD · 1D 17 byte · Fuel

- File offset 0x09AAD; read by function(s) 0x137B70 at 0x137D2E
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1abe"></a>
### 0x1ABE · 1D 17 byte · Fuel

- File offset 0x09ABE; read by function(s) 0x137B70 at 0x137C04
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1acf"></a>
### 0x1ACF · 1D 17 byte · Fuel

- File offset 0x09ACF; read by function(s) 0x137B70 at 0x137C2C
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 56 | 5 | 10 | 10 | 10 | 10 | 10 | 9 | 9 | 9 | 5 | 5 | 5 | 5 | 5 | 4 | 0 |

<a id="t1ae0"></a>
### 0x1AE0 · 1D 17 byte · Fuel

- File offset 0x09AE0; read by function(s) 0x137B70 at 0x137C4A
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1af1"></a>
### 0x1AF1 · 1D 17 byte · Fuel

- File offset 0x09AF1; read by function(s) 0x137B70 at 0x137C7A
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b02"></a>
### 0x1B02 · 1D 17 byte · Fuel

- File offset 0x09B02; read by function(s) 0x137B70 at 0x137CA2
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 15 | 12 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 | 10 |

<a id="t1b13"></a>
### 0x1B13 · 1D 17 byte · Fuel

- File offset 0x09B13; read by function(s) 0x137B70 at 0x137CC0
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b24"></a>
### 0x1B24 · 1D 17 byte · Fuel

- File offset 0x09B24; read by function(s) 0x137B70 at 0x137B96
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b35"></a>
### 0x1B35 · 1D 17 byte · Fuel

- File offset 0x09B35; read by function(s) 0x137B70 at 0x137BBE
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |

<a id="t1b46"></a>
### 0x1B46 · 1D 17 byte · Fuel

- File offset 0x09B46; read by function(s) 0x137B70 at 0x137BDC
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b5b"></a>
### 0x1B5B · 1D 17 byte · Fuel

- File offset 0x09B5B; read by function(s) 0x137DEA at 0x137E2A
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 6 | 6 | 6 | 6 | 6 | 6 | 5 | 5 | 5 | 5 | 5 | 4 | 3 | 2 | 1 | 0 |

<a id="t1b6c"></a>
### 0x1B6C · 1D 17 byte · Fuel

- File offset 0x09B6C; read by function(s) 0x137DEA at 0x137E9C
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b7f"></a>
### 0x1B7F · 1D 17 byte · Fuel

- File offset 0x09B7F; read by function(s) 0x137DEA at 0x137E3C
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1b90"></a>
### 0x1B90 · 1D 17 byte · Fuel

- File offset 0x09B90; read by function(s) 0x137DEA at 0x137EAE
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1ba7"></a>
### 0x1BA7 · 1D 17 byte · Fuel

- File offset 0x09BA7; read by function(s) 0x137D40 at 0x137DAE
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)
- After-start idle-spark term over time since start, FD1E.5 clear (E2 0x1C64, all 0 in E2). Stock 8201010375 starts 0, 3, 5, 13, 18 ...; this image has 19, 19, 19, 19 in the first 4 points (non-stock, see header).

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 19 | 19 | 19 | 19 | 18 | 18 | 17 | 17 | 16 | 16 | 13 | 11 | 8 | 5 | 3 | 0 | 0 |

<a id="t1bb8"></a>
### 0x1BB8 · 1D 17 byte · Fuel

- File offset 0x09BB8; read by function(s) 0x137D40 at 0x137D60
- Rows: Time since start /16 (byte) `0xe218`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bc9"></a>
### 0x1BC9 · 1D 17 byte · Fuel

- File offset 0x09BC9; read by function(s) 0x137D40 at 0x137DD0
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bda"></a>
### 0x1BDA · 1D 17 byte · Fuel

- File offset 0x09BDA; read by function(s) 0x137D40 at 0x137D82
- Rows: Time since start /32 (byte) `0xe219`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1bfc"></a>
### 0x1BFC · 1D 9 byte · Cooling

- File offset 0x09BFC; read by function(s) 0x137EFE at 0x1380B8
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 8 | 16 | 16 | 16 |

<a id="t1c0a"></a>
### 0x1C0A · 1D 9 byte · `fuel_restart_factor_curve`

- File offset 0x09C0A; read by function(s) 0x1382CC, 0x13847A at 0x138316, 0x1384D2
- Rows: Restart counter (byte) `0xe769`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 8 | 20 | 50 | 86 | 130 | 180 | 224 | 255 |

<a id="t1c18"></a>
### 0x1C18 · 1D 9 byte · Restart fuel

- File offset 0x09C18; read by function(s) 0x138380 at 0x1383D4
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 145 | 190 | 255 |

<a id="t1c28"></a>
### 0x1C28 · 1D 9 byte · Auxiliary mode

- File offset 0x09C28; read by function(s) 0x138526 at 0x138624
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c38"></a>
### 0x1C38 · 1D 9 byte · Ignition

- File offset 0x09C38; read by function(s) 0x13878C at 0x13879C
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c42"></a>
### 0x1C42 · 1D 17 byte · `ign_iat_corr_curve`

- File offset 0x09C42; read by function(s) 0x13962E at 0x13963E
- Rows: Intake air temperature (byte) `0xe252`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 144 | 142 | 136 | 133 | 131 | 128 | 128 | 123 | 116 | 111 | 108 | 107 | 107 | 107 | 107 | 107 |

<a id="t1c5e"></a>
### 0x1C5E · 1D 9 byte · Outputs

- File offset 0x09C5E; read by function(s) 0x139A56 at 0x139AD6, 0x139AFA
- Rows: IAT heating index (byte) `0xe25f`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c67"></a>
### 0x1C67 · 1D 9 byte · Outputs

- File offset 0x09C67; read by function(s) 0x139A56 at 0x139B58
- Rows: RPM zoom 2 (byte) `0xe260`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 | 172 |

<a id="t1c7a"></a>
### 0x1C7A · 1D 9 byte · Outputs

- File offset 0x09C7A; read by function(s) 0x139A56 at 0x139D08
- Rows: RPM zoom 2 (byte) `0xe260`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c83"></a>
### 0x1C83 · 1D 9 byte · Outputs

- File offset 0x09C83; read by function(s) 0x139A56 at 0x139CAE
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1c90"></a>
### 0x1C90 · 1D 11 byte · `inj_prime_clt`

- File offset 0x09C90; read by function(s) 0x139DEA at 0x139E46
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | 58 | 57 | 42 | 25 | 10 | 7 | 5 | 3 | 3 | 3 |

<a id="t1c9b"></a>
### 0x1C9B · 1D 9 byte · `inj_prime_batt`

- File offset 0x09C9B; read by function(s) 0x139DEA at 0x139EC0
- Rows: Battery index (byte) `0xe2ab`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1ca4"></a>
### 0x1CA4 · 1D 17 byte · `fuel_crank_clt`

- File offset 0x09CA4; read by function(s) 0x139EDA at 0x139F1C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 158 | 150 | 131 | 82 | 50 | 26 | 15 | 13 | 11 | 10 | 8 | 6 | 5 | 5 | 4 | 4 | 4 |

<a id="t1cb5"></a>
### 0x1CB5 · 1D 9 byte · `fuel_crank_rpm`

- File offset 0x09CB5; read by function(s) 0x139EDA at 0x139F52
- Rows: computed in function (`RL6`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 252 | 225 | 200 | 180 | 120 | 90 | 80 | 80 | 80 |

<a id="t1cbe"></a>
### 0x1CBE · 1D 17 byte · `fuel_crank_decay`

- File offset 0x09CBE; read by function(s) 0x13A018 at 0x13A030
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 180 | 160 | 125 | 80 | 40 | 26 | 24 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 | 20 |

<a id="t1ccf"></a>
### 0x1CCF · 1D 9 byte · `fuel_crank_batt`

- File offset 0x09CCF; read by function(s) 0x139EDA at 0x139F9C
- Rows: Battery index (byte) `0xe2ab`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1cd9"></a>
### 0x1CD9 · 1D 20 byte · `inj_eoi_angle_b`

- File offset 0x09CD9; read by function(s) 0x13A08C at 0x13A094
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 150 | 150 | 154 | 158 | 165 | 169 | 173 | 177 | 187 | 193 | 200 | 208 | 215 | 220 | 230 | 233 | 233 |

<a id="t1ced"></a>
### 0x1CED · 1D 20 byte · `inj_eoi_angle_a`

- File offset 0x09CED; read by function(s) 0x13A08C at 0x13A0AA
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)

| 600 | 750 | 848 | 1000 | 1200 | 1400 | 1600 | 1900 | 2100 | 2250 | 2450 | 2900 | 3200 | 3500 | 3900 | 4200 | 4450 | 4900 | 5301 | 6001 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 150 | 150 | 150 | 150 | 150 | 154 | 158 | 165 | 167 | 167 | 167 | 161 | 157 | 153 | 154 | 158 | 161 | 166 | 171 | 177 |

<a id="t1d07"></a>
### 0x1D07 · 1D 9 byte · Injection

- File offset 0x09D07; read by function(s) 0x13A0DE at 0x13A12C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1d10"></a>
### 0x1D10 · 1D 9 byte · `fuel_cut_resume_step`

- File offset 0x09D10; read by function(s) 0x13A2D6 at 0x13A3B4
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 25 | 25 | 25 | 25 | 25 | 25 | 10 | 0 | 0 |

<a id="t1d1a"></a>
### 0x1D1A · 1D 9 byte · `inj_start_events`

- File offset 0x09D1A; read by function(s) 0x13A41C at 0x13A4BC, 0x13A602
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 | 16 |

<a id="t1d2f"></a>
### 0x1D2F · 2D 9x9 byte · `inj_pair_split_b_map`

- File offset 0x09D2F; read by function(s) 0x13A692 at 0x13A99A
- Rows: computed in function (`RL5`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t1d80"></a>
### 0x1D80 · 2D 9x9 byte · `inj_pair_split_a_map`

- File offset 0x09D80; read by function(s) 0x13A692 at 0x13A980
- Rows: computed in function (`RL5`); axis prog 0x5DB1 (equidistant step 32, 9 pts)
- Columns: RPM / 32 (byte) `0xe194`; axis prog 0x5DB2 (equidistant step 32, 9 pts)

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

<a id="t1dd4"></a>
### 0x1DD4 · 1D 9 byte · `inj_pair_split_a_clt2`

- File offset 0x09DD4; read by function(s) 0x13A692 at 0x13A908
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 115 | 115 | 115 | 115 | 115 | 117 | 120 | 120 | 120 |

<a id="t1ddd"></a>
### 0x1DDD · 1D 9 byte · `inj_pair_split_b_clt2`

- File offset 0x09DDD; read by function(s) 0x13A692 at 0x13A91C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 140 | 140 | 140 | 140 | 140 | 138 | 135 | 135 | 135 |

<a id="t1de6"></a>
### 0x1DE6 · 1D 9 byte · `inj_pair_split_a_clt`

- File offset 0x09DE6; read by function(s) 0x13A692 at 0x13A932
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 102 | 102 | 102 | 102 | 108 | 108 | 112 | 115 | 115 |

<a id="t1def"></a>
### 0x1DEF · 1D 9 byte · `inj_pair_split_b_clt`

- File offset 0x09DEF; read by function(s) 0x13A692 at 0x13A946
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 130 | 133 | 135 | 135 |

<a id="t1df8"></a>
### 0x1DF8 · 1D 9 byte · `inj_pair_split_b_cold`

- File offset 0x09DF8; read by function(s) 0x13A692 at 0x13AB1A
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 112 | 77 | 64 | 64 | 64 | 64 | 64 | 64 | 64 |

<a id="t1e01"></a>
### 0x1E01 · 1D 9 byte · `inj_pair_split_a_cold`

- File offset 0x09E01; read by function(s) 0x13A692 at 0x13AB04
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t1e0d"></a>
### 0x1E0D · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E0D; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 22 | 44 | 62 | 78 | 94 |
| **1200** | 21 | 41 | 56 | 70 | 84 |
| **1800** | 20 | 36 | 47 | 54 | 58 |
| **2800** | 19 | 34 | 43 | 49 | 52 |
| **4000** | 18 | 33 | 41 | 45 | 48 |

<a id="t1e26"></a>
### 0x1E26 · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E26; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 21 | 42 | 58 | 70 | 80 |
| **1200** | 20 | 39 | 52 | 64 | 74 |
| **1800** | 19 | 35 | 45 | 51 | 55 |
| **2800** | 18 | 34 | 41 | 46 | 50 |
| **4000** | 17 | 32 | 38 | 42 | 45 |

<a id="t1e3f"></a>
### 0x1E3F · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E3F; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 18 | 37 | 53 | 64 | 74 |
| **1200** | 17 | 32 | 45 | 58 | 68 |
| **1800** | 16 | 29 | 38 | 45 | 49 |
| **2800** | 15 | 28 | 36 | 42 | 45 |
| **4000** | 14 | 27 | 34 | 39 | 42 |

<a id="t1e58"></a>
### 0x1E58 · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E58; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 20 | 36 | 48 | 58 | 68 |
| **1200** | 19 | 32 | 42 | 52 | 62 |
| **1800** | 18 | 28 | 36 | 42 | 45 |
| **2800** | 18 | 27 | 33 | 38 | 41 |
| **4000** | 18 | 25 | 30 | 34 | 37 |

<a id="t1e71"></a>
### 0x1E71 · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E71; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 20 | 31 | 41 | 52 | 59 |
| **1200** | 19 | 29 | 38 | 49 | 56 |
| **1800** | 19 | 27 | 35 | 43 | 48 |
| **2800** | 19 | 25 | 32 | 37 | 40 |
| **4000** | 18 | 24 | 29 | 33 | 36 |

<a id="t1e8a"></a>
### 0x1E8A · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09E8A; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 27 | 25 | 23 | 21 | 21 |
| **1200** | 30 | 28 | 26 | 24 | 24 |
| **1800** | 33 | 31 | 29 | 27 | 27 |
| **2800** | 34 | 34 | 34 | 34 | 34 |
| **4000** | 35 | 35 | 35 | 35 | 35 |

<a id="t1ea3"></a>
### 0x1EA3 · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09EA3; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 30 | 28 | 26 | 26 | 26 |
| **1200** | 34 | 32 | 30 | 30 | 30 |
| **1800** | 34 | 34 | 34 | 34 | 34 |
| **2800** | 36 | 36 | 36 | 36 | 36 |
| **4000** | 37 | 37 | 37 | 37 | 37 |

<a id="t1ebc"></a>
### 0x1EBC · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09EBC; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 33 | 31 | 29 | 28 | 28 |
| **1200** | 35 | 33 | 31 | 30 | 30 |
| **1800** | 37 | 35 | 34 | 34 | 34 |
| **2800** | 38 | 38 | 38 | 38 | 38 |
| **4000** | 39 | 39 | 39 | 39 | 39 |

<a id="t1ed5"></a>
### 0x1ED5 · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09ED5; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 32 | 32 | 32 | 32 | 32 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 40 | 40 | 40 | 40 | 40 |
| **4000** | 41 | 41 | 41 | 41 | 41 |

<a id="t1eee"></a>
### 0x1EEE · 2D 5x5 byte · Warm-up wall-film maps

- File offset 0x09EEE; read by function(s) 0x13ADFA at 0x13AE86
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x342A (w, 5 pts)
- Columns: Load for transients (byte) `0xe18f`; axis prog 0x5DE1 (b, 5 pts)

| ↓ / → | 0 | 64 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- |
| **800** | 34 | 34 | 34 | 34 | 34 |
| **1200** | 36 | 36 | 36 | 36 | 36 |
| **1800** | 38 | 38 | 38 | 38 | 38 |
| **2800** | 42 | 42 | 42 | 42 | 42 |
| **4000** | 43 | 43 | 43 | 43 | 43 |

<a id="t1f07"></a>
### 0x1F07 · 1D 17 byte · Warm-up wall-film maps

- File offset 0x09F07; read by function(s) 0x13ADFA at 0x13B04C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 170 | 140 | 118 | 103 | 93 | 85 | 76 | 65 | 54 | 42 | 32 | 27 | 23 | 19 | 19 | 19 | 19 |

<a id="t1f18"></a>
### 0x1F18 · 1D 17 byte · `fuel_film_gain_decel`

- File offset 0x09F18; read by function(s) 0x13ADFA at 0x13B06C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 61 | 56 | 51 | 46 | 41 | 36 | 31 | 26 | 21 | 16 | 13 | 9 | 6 | 4 | 4 | 4 | 4 |

<a id="t1f29"></a>
### 0x1F29 · 1D 17 byte · `fuel_film_tau_decel`

- File offset 0x09F29; read by function(s) 0x13ADFA at 0x13B080
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 49 | 49 | 49 | 49 | 49 | 49 | 50 | 51 | 53 | 55 | 55 | 55 | 55 | 55 | 55 | 55 | 55 |

<a id="t1f3a"></a>
### 0x1F3A · 1D 9 byte · `fuel_film_crank_window`

- File offset 0x09F3A; read by function(s) 0x13B0C8 at 0x13B1A4
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6 | 4 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |

<a id="t1f43"></a>
### 0x1F43 · 1D 17 byte · `fuel_film_tipin_extra`

- File offset 0x09F43; read by function(s) 0x13ADFA at 0x13B000, 0x13B01C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 231 | 149 | 99 | 64 | 30 | 12 | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1f67"></a>
### 0x1F67 · 1D 9 byte · `fuel_trans_as_add`

- File offset 0x09F67; read by function(s) 0x13B0C8 at 0x13B30C
- Rows: After-start progress (byte) `0xe28e`; axis cal 0x1F5D (b, 9 pts)

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1f70"></a>
### 0x1F70 · 1D 9 byte · `fuel_trans_as_sub`

- File offset 0x09F70; read by function(s) 0x13B0C8 at 0x13B32A
- Rows: After-start progress (byte) `0xe28e`; axis cal 0x1F5D (b, 9 pts)

| 0 | 8 | 16 | 32 | 48 | 80 | 128 | 192 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t1f7d"></a>
### 0x1F7D · 1D 17 byte · `fuel_afterstart_clt`

- File offset 0x09F7D; read by function(s) 0x13B542 at 0x13B5F2
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 255 | 245 | 237 | 180 | 145 | 110 | 78 | 60 | 46 | 35 | 33 | 31 | 29 | 31 | 31 | 31 | 31 |

<a id="t1f8e"></a>
### 0x1F8E · 1D 17 byte · `fuel_afterstart_hot_iat`

- File offset 0x09F8E; read by function(s) 0x13B542 at 0x13B5CE
- Rows: Intake air temperature (byte) `0xe252`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 25 | 45 | 64 | 66 | 66 | 66 | 66 | 66 |

<a id="t1fa3"></a>
### 0x1FA3 · 1D 11 byte · `fuel_afterstart_decay_period`

- File offset 0x09FA3; read by function(s) 0x13B542, 0x13B86C at 0x13B638, 0x13B89E
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DB9 (b, 11 pts)

| 0 | 16 | 32 | 48 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 10 | 9 | 8 | 6 | 5 | 7 | 7 | 7 | 6 | 6 | 6 |

<a id="t1fb3"></a>
### 0x1FB3 · 1D 9 byte · `fuel_warmup_clt_alt`

- File offset 0x09FB3; read by function(s) 0x13B542 at 0x13B68C
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t1fbc"></a>
### 0x1FBC · 1D 17 byte · `fuel_warmup_clt`

- File offset 0x09FBC; read by function(s) 0x13B542 at 0x13B6A2
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 80 | 68 | 59 | 44 | 40 | 38 | 36 | 35 | 34 | 33 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |

<a id="t1fcf"></a>
### 0x1FCF · 2D 20x9 byte · `fuel_warmup_load_map`

- File offset 0x09FCF; read by function(s) 0x13B542 at 0x13B6C2
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w (index only), 20 pts)
- Columns: Engine load, corrected (byte) `0xe299`; axis prog 0x5DAC (equidistant step 32, 9 pts)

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

<a id="t2083"></a>
### 0x2083 · 1D 17 byte · `fuel_warmup_load_weight`

- File offset 0x0A083; read by function(s) 0x13B542 at 0x13B6D6
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 175 | 153 | 130 | 107 | 85 | 70 | 52 | 40 | 26 | 13 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2094"></a>
### 0x2094 · 2D 20x9 byte · `fuel_fullload_enrich_map`

- File offset 0x0A094; read by function(s) 0x13B542 at 0x13B758
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, corrected (byte) `0xe299`; axis prog 0x5DC5 (b, 9 pts)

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

<a id="t2148"></a>
### 0x2148 · 1D 17 byte · `fuel_fullload_enrich_clt`

- File offset 0x0A148; read by function(s) 0x13B542 at 0x13B76A
- Rows: computed in function (`RL4`); axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 128 | 128 | 128 | 128 | 128 | 128 | 128 | 148 | 146 | 143 | 141 | 128 | 128 | 128 | 128 | 128 | 128 |

<a id="t2159"></a>
### 0x2159 · 1D 17 byte · `fuel_chargetemp_rpm`

- File offset 0x0A159; read by function(s) 0x13B542 at 0x13B802
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 105 | 50 | 30 | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t216a"></a>
### 0x216A · 1D 9 byte · `fuel_chargetemp_map`

- File offset 0x0A16A; read by function(s) 0x13B542 at 0x13B7E0
- Rows: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 78 | 143 | 173 | 173 | 168 | 168 | 163 | 158 |

<a id="t2174"></a>
### 0x2174 · 1D 9 byte · Fuel enrichment

- File offset 0x0A174; read by function(s) 0x13B542 at 0x13B852
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 153 | 139 | 124 | 112 | 103 | 96 | 89 | 83 | 78 |

<a id="t2180"></a>
### 0x2180 · 1D 9 byte · Sensors

- File offset 0x0A180; read by function(s) 0x13BCA6 at 0x13BEDE
- Rows: computed in function (`RL5`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 250 | 223 | 192 | 161 | 129 | 97 | 65 | 33 | 3 |

<a id="t21a1"></a>
### 0x21A1 · 1D 9 byte · `sens_tps_fullload_curve`

- File offset 0x0A1A1; read by function(s) 0x13C0A2 at 0x13C130
- Rows: computed in function (`RL4`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 124 | 132 | 136 | 144 | 145 | 145 | 148 | 152 | 153 |

<a id="t21ad"></a>
### 0x21AD · 1D 9 byte · `load_baro_idle_offset`

- File offset 0x0A1AD; read by function(s) 0x13B9A8 at 0x13BA04
- Rows: RPM zoom (byte) `0xe195`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 2 | 3 | 4 | 4 | 5 | 6 |

<a id="t21b7"></a>
### 0x21B7 · 1D 9 byte · `sens_tps_subst_curve`

- File offset 0x0A1B7; read by function(s) 0x13C0A2 at 0x13C0C4
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 10 | 40 | 50 | 61 | 80 | 112 | 192 | 192 |

<a id="t21c3"></a>
### 0x21C3 · 1D 9 byte · `load_map_plaus`

- File offset 0x0A1C3; read by function(s) 0x13B9A8 at 0x13BA90
- Rows: MAP-plausibility timer (byte) `0xe2a9`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 26 | 32 | 38 | 45 | 52 | 59 | 65 | 72 | 79 |

<a id="t21d4"></a>
### 0x21D4 · 1D 9 byte · `batt_adapt_out_curve`

- File offset 0x0A1D4; read by function(s) 0x13C344 at 0x13C350
- Rows: Battery adaptation state (byte) `0xe76c`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 53 | 52 | 51 | 50 | 49 | 48 | 47 | 47 |

<a id="t21dd"></a>
### 0x21DD · 1D 9 byte · `inj_deadtime_batt`

- File offset 0x0A1DD; read by function(s) 0x13C18C at 0x13C19E
- Rows: computed in function (`(shr r14,#0x8)`); axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 200 | 137 | 108 | 83 | 58 | 41 | 24 | 12 | 0 |

<a id="t21e6"></a>
### 0x21E6 · 1D 17 byte · `load_lowflag_thr_hi_curve`

- File offset 0x0A1E6; read by function(s) 0x13C35A, 0x13C390 at 0x13C37A, 0x13C3B2
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t21f7"></a>
### 0x21F7 · 1D 17 byte · `load_lowflag_thr_lo_curve`

- File offset 0x0A1F7; read by function(s) 0x13C390 at 0x13C3CA
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAD (equidistant step 16, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2212"></a>
### 0x2212 · 1D 9 byte · `vss_plaus_load_curve`

- File offset 0x0A212; read by function(s) 0x13C744 at 0x13C7DC
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t222a"></a>
### 0x222A · 1D 9 byte · `vss_speed_ratelimit_curve`

- File offset 0x0A22A; read by function(s) 0x13C884 at 0x13C9AE
- Rows: Vehicle speed (byte) `0xe2af`; axis prog 0x5DAC (equidistant step 32, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 16 | 7 | 5 | 2 | 2 | 1 | 1 | 1 | 1 |

<a id="t2241"></a>
### 0x2241 · 2D 9x9 byte · `ign_altmode_enable_map`

- File offset 0x0A241; read by function(s) 0x13CB80 at 0x13CBC4
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x3494 (w, 9 pts)
- Columns: computed in function (`RL7`); axis prog 0x5DC5 (b, 9 pts)
- All zeros in this calibration: ign_altmode_switch enable map (alternate-map switch disabled).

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

<a id="t2aa0"></a>
### 0x2AA0 · 2D 20x9 word · `lam_purge_flow_map`

- File offset 0x0AAA0; read by function(s) 0x125DBE at 0x12637E
- Rows: RPM x8 (word) `0xe46e`; axis cal 0x2A6E (w, 20 pts)
- Columns: Engine load, MAP (byte) `0xe29a`; axis prog 0x5DC5 (b, 9 pts)
- Word map RPM x load, rising with both (E2 0x2582): purge flow / air-flow model.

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

<a id="t2cd6"></a>
### 0x2CD6 · 1D 9 word · `idle_ff_fallback_curve`

- File offset 0x0ACD6; read by function(s) 0x12DEDA at 0x12DF4E
- Rows: computed in function (`RL4`); axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d00"></a>
### 0x2D00 · 1D 9 word · `knk_diag_noise_curve`

- File offset 0x0AD00; read by function(s) 0x12F470 at 0x12F54E
- Rows: RPM / 32 (byte) `0xe194`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 8 | 12 | 14 | 19 | 7 | 0 | 0 |

<a id="t2d12"></a>
### 0x2D12 · 1D 8 word · `knk_cyl_inc_cnt_thr`

- File offset 0x0AD12; read by function(s) 0x12F9DC at 0x12FA0C
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- NEW in E3 (dormant): counter threshold (word) for the increment step, all 0.

| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d22"></a>
### 0x2D22 · 1D 8 word · `knk_cyl_dec_cnt_thr`

- File offset 0x0AD22; read by function(s) 0x12FA5C at 0x12FB42
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x1352 (b, 8 pts)
- NEW in E3 (dormant): counter threshold (word) for the decrement step, all 0.

| 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2d32"></a>
### 0x2D32 · 1D 4 word · `knk_cyl_e686_dec_step`

- File offset 0x0AD32; read by function(s) 0x12FCD0 at 0x12FD02
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x135B (b, 4 pts)
- NEW in E3 (dormant): step for 0xE686 decrease (divided by cal 0x1475), all 0.

| 0 | 1 | 2 | 3 |
| --- | --- | --- | --- |
| 0 | 0 | 0 | 0 |

<a id="t2d3a"></a>
### 0x2D3A · 1D 4 word · `knk_cyl_e686_inc_step`

- File offset 0x0AD3A; read by function(s) 0x12FCD0 at 0x12FCE8
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x135B (b, 4 pts)
- NEW in E3 (dormant): step for 0xE686 increase (divided by cal 0x1475), all 0.

| 0 | 1 | 2 | 3 |
| --- | --- | --- | --- |
| 0 | 0 | 0 | 0 |

<a id="t2d42"></a>
### 0x2D42 · 1D 4 word · `knk_cyl_f798_reload`

- File offset 0x0AD42; read by function(s) 0x12F6F4, 0x12F7BA, 0x12F8E6, 0x12FD24 at 0x12F782, 0x12F7EC, 0x12F930, 0x12FD6E, 0x12FDA8, 0x12FDC0
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x135B (b, 4 pts)
- NEW in E3 (dormant): reload of down-counter 0xF798, all 0.

| 0 | 1 | 2 | 3 |
| --- | --- | --- | --- |
| 0 | 0 | 0 | 0 |

<a id="t2d4a"></a>
### 0x2D4A · 1D 4 word · `knk_cyl_f796_reload`

- File offset 0x0AD4A; read by function(s) 0x12F6F4, 0x12F7BA, 0x12F8E6, 0x12FD24 at 0x12F78E, 0x12F7E0, 0x12F924, 0x12FD58, 0x12FD7C
- Rows: RPM / 32 (byte) `0xe194`; axis cal 0x135B (b, 4 pts)
- NEW in E3 (dormant): reload of down-counter 0xF796, all 0.

| 0 | 1 | 2 | 3 |
| --- | --- | --- | --- |
| 0 | 0 | 0 | 0 |

<a id="t2d54"></a>
### 0x2D54 · 1D 13 word · `lam_cl_delay_clt`

- File offset 0x0AD54; read by function(s) 0x130108 at 0x130120
- Rows: Coolant temperature (byte) `0xe253`; axis cal 0x1485 (b, 13 pts)
- Curve over coolant, 13 points on byte axis cal 0x1485 (E2 0x27F4 had 9 equidistant points); same end values 1367 -> 94.

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1367 | 1270 | 1172 | 586 | 391 | 352 | 117 | 107 | 98 | 94 | 94 | 94 | 94 |

<a id="t2d7a"></a>
### 0x2D7A · 1D 17 word · `lam_int_window_lo`

- File offset 0x0AD7A; read by function(s) 0x130E64 at 0x130EC6
- Rows: Coolant at start (byte) `0xe211`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2d9c"></a>
### 0x2D9C · 1D 17 word · `lam_int_window_hi`

- File offset 0x0AD9C; read by function(s) 0x130E64 at 0x130EDC
- Rows: Coolant at start (byte) `0xe211`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t2dca"></a>
### 0x2DCA · 1D 9 word · `lam_rear_delay_clt_curve`

- File offset 0x0ADCA; read by function(s) 0x1313D4 at 0x1313F6
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65000 | 33000 | 13000 | 6000 | 6000 | 6000 | 6000 | 6000 | 6000 |

<a id="t2df4"></a>
### 0x2DF4 · 1D 9 word · `lam_heater2_delay`

- File offset 0x0ADF4; read by function(s) 0x13198A at 0x131C1E
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 60000 | 30000 | 11500 | 4500 | 4500 | 4500 | 4500 | 4500 | 4500 |

<a id="t2e1e"></a>
### 0x2E1E · 1D 17 word · `load_throttle_area`

- File offset 0x0AE1E; read by function(s) 0x131F94 at 0x131FAE
- Rows: Throttle, relative (byte) `0xe29c`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 512 | 2560 | 5888 | 9984 | 15360 | 22528 | 30976 | 39680 | 49152 | 58112 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2e40"></a>
### 0x2E40 · 1D 9 word · `load_iac_area`

- File offset 0x0AE40; read by function(s) 0x131F94 at 0x131FC6
- Rows: computed in function (`(shr r13,#0x8)`); axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 20480 | 37120 | 55552 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2ed4"></a>
### 0x2ED4 · 1D 17 word · `diag_mon_a_shift_max_pos`

- File offset 0x0AED4; read by function(s) 0x135994 at 0x135B6E
- Rows: Air charge snapshot (byte) `0xe1e8`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2ef6"></a>
### 0x2EF6 · 1D 17 word · `diag_mon_a_shift_max_neg`

- File offset 0x0AEF6; read by function(s) 0x135994 at 0x135B84
- Rows: Air charge snapshot (byte) `0xe1e8`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 | 65535 |

<a id="t2f4e"></a>
### 0x2F4E · 2D 17x13 word · OBD diagnostics

- File offset 0x0AF4E; read by function(s) 0x136F90 at 0x137014
- Rows: RPM-derived index, high byte (byte) `0xe1fc`; axis prog 0x5DCF (b, 17 pts)
- Columns: MAP raw / 4 (byte) `0xf76d`; axis cal 0x1A2A (b, 13 pts)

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

<a id="t3108"></a>
### 0x3108 · 2D 17x13 word · OBD diagnostics

- File offset 0x0B108; read by function(s) 0x136F90 at 0x13703A
- Rows: RPM-derived index, high byte (byte) `0xe1fc`; axis prog 0x5DCF (b, 17 pts)
- Columns: MAP raw / 4 (byte) `0xf76d`; axis cal 0x1A38 (b, 13 pts)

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

<a id="t32d0"></a>
### 0x32D0 · 1D 17 word · Fuel

- File offset 0x0B2D0; read by function(s) 0x137982 at 0x137A26
- Rows: Coolant at start, rescaled (byte) `0xe2ef`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 9000 | 9000 | 9000 | 9000 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t32f2"></a>
### 0x32F2 · 1D 17 word · Fuel

- File offset 0x0B2F2; read by function(s) 0x137982 at 0x137A52
- Rows: Coolant at start, rescaled (byte) `0xe2ef`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t3314"></a>
### 0x3314 · 1D 17 word · Fuel

- File offset 0x0B314; read by function(s) 0x137982 at 0x137A7E, 0x137A9E
- Rows: Coolant at start, rescaled (byte) `0xe2ef`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t3336"></a>
### 0x3336 · 1D 17 word · Fuel

- File offset 0x0B336; read by function(s) 0x137982 at 0x137B22
- Rows: Coolant at start (byte) `0xe211`; axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t3358"></a>
### 0x3358 · 1D 17 word · Fuel

- File offset 0x0B358; read by function(s) 0x137982 at 0x1379FA
- Rows: computed in function (`RL4`); axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t33d2"></a>
### 0x33D2 · 1D 33 word · Coolant sensor

- File offset 0x0B3D2; read by function(s) desc6332 at 0x1397E9
- Rows: A/D raw 0xF9A8 (10-bit) `[0xf9a8]`; axis cal 0x338E (w, 33 pts)
- Coolant thermistor curve: A/D counts (axis 0x338E) -> 16-bit temperature value (E2 0x2E68).

| 5 | 12 | 16 | 21 | 28 | 37 | 49 | 64 | 84 | 110 | 145 | 188 | 249 | 336 | 574 | 657 | 721 | 772 | 813 | 846 | 873 | 896 | 916 | 931 | 944 | 955 | 964 | 972 | 979 | 985 | 990 | 994 | 995 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2816 | 4044 | 5320 | 6691 | 8142 | 9613 | 11148 | 12733 | 14469 | 16317 | 18261 | 20543 | 23414 | 30533 | 33331 | 35738 | 38017 | 40114 | 42144 | 44066 | 46067 | 48062 | 49894 | 51722 | 53608 | 55376 | 57278 | 59197 | 61198 | 63122 | 64977 | 65535 |

<a id="t3436"></a>
### 0x3436 · 1D 9 word · `fuel_film_deadband_crank`

- File offset 0x0B436; read by function(s) 0x13B0C8 at 0x13B1C6
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 6000 | 6000 | 3000 | 3000 | 3000 | 3000 | 3000 | 3000 | 3000 |

<a id="t3448"></a>
### 0x3448 · 1D 9 word · `fuel_film_deadband_up`

- File offset 0x0B448; read by function(s) 0x13B0C8 at 0x13B1EA
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 39 | 30 | 22 | 15 | 10 | 10 | 10 |

<a id="t345a"></a>
### 0x345A · 1D 9 word · `fuel_film_deadband_down`

- File offset 0x0B45A; read by function(s) 0x13B0C8 at 0x13B204
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 54 | 48 | 40 | 30 | 22 | 15 | 10 | 10 | 10 |

<a id="t346c"></a>
### 0x346C · 1D 9 word · `fuel_film_tipin_thresh_2`

- File offset 0x0B46C; read by function(s) 0x13ADFA at 0x13AFC2
- Rows: Coolant temperature (byte) `0xe253`; axis prog 0x5DC5 (b, 9 pts)

| 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 100 | 100 | 200 | 300 | 300 | 300 | 300 | 300 |

<a id="t34aa"></a>
### 0x34AA · 1D 17 word · Vehicle speed

- File offset 0x0B4AA; read by function(s) 0x13D000 at 0x13D16E
- Rows: computed in function (`RL6`); axis prog 0x5DCF (b, 17 pts)

| 0 | 16 | 32 | 48 | 64 | 80 | 96 | 112 | 128 | 144 | 160 | 176 | 192 | 208 | 224 | 240 | 255 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

<a id="t628a"></a>
### prog 0x628A · 1D 33 word · Intake air temperature sensor

- File offset 0x1228A; read by function(s) desc62cc at 0x139727
- Rows: A/D raw 0xF99E (10-bit) `[0xf99e]`; axis prog 0x5DE8 (w, 33 pts)
- Air-temperature thermistor curve (program flash file 0x1228A, not in the calibration). Used when cal 0x013D.1 = 0.

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 6097 | 9061 | 11123 | 12757 | 14123 | 15328 | 16421 | 17432 | 18384 | 19295 | 20173 | 21030 | 21873 | 22710 | 23546 | 24388 | 25244 | 26119 | 27021 | 27959 | 28944 | 29988 | 31107 | 32324 | 33669 | 35218 | 37012 | 39167 | 41898 | 45654 | 51751 | 65535 |

<a id="t62de"></a>
### prog 0x62DE · 1D 33 word · Intake air temperature sensor

- File offset 0x122DE; read by function(s) desc6320 at 0x13970F
- Rows: A/D raw 0xF99E (10-bit) `[0xf99e]`; axis prog 0x5DE8 (w, 33 pts)
- Air-temperature thermistor curve, variant (program flash file 0x122DE). Live in this calibration (cal 0x013D.1 = 1).

| 0 | 2048 | 4096 | 6144 | 8192 | 10240 | 12288 | 14336 | 16384 | 18432 | 20480 | 22528 | 24576 | 26624 | 28672 | 30720 | 32768 | 34816 | 36864 | 38912 | 40960 | 43008 | 45056 | 47104 | 49152 | 51200 | 53248 | 55296 | 57344 | 59392 | 61440 | 63488 | 65535 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 3924 | 6306 | 8100 | 9714 | 11118 | 12352 | 13491 | 14552 | 15550 | 16512 | 17448 | 18351 | 19247 | 20142 | 21035 | 21934 | 22852 | 23797 | 24762 | 25773 | 26839 | 27963 | 29174 | 30494 | 31951 | 33599 | 35504 | 37790 | 40674 | 44617 | 50890 | 65535 |

