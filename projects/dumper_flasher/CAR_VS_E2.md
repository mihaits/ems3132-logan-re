# The car's ECU (software 8200483739) against the E2 image (S110140011A)

Source: K-line DDLI dump 2026-12-06 (`ddli_dump.py`, raw KKL cable), all readable windows complete, 0 errors in the
re-read check (258 random blocks). The dump itself is in `dumps/` (git-ignored: car-specific, public repo).

| Region | Bytes | Same as E2 | Same as E3 |
| --- | --- | --- | --- |
| program 0x1104F0-0x13FFFF | 195 344 | **100.0 %** | 10.2 % |
| calibration 0x10805E-0x10ADFF | 11 682 | 94.4 % (650 bytes differ) | 11.8 % |
| program header 0x110000-0x11000D | 14 | 100 % | 57 % |
| calibration header 0x108000-0x10800D | 14 | 79 % (`F0008f07` vs `F000F005`) | 36 % |

**The car runs the E2 program code unchanged with a different calibration.** Every E2 function, RAM and flag address
(re/e2/) applies to the car; only calibration values differ. Not readable over K-line (not compared): boot block,
EEPROM emulation, cal 0x2E00-0x7FFF of the calibration sector, program header 0x11000E-0x1104EF.

## Calibration differences (cal offset = file - 0x8000; names from re/e2/names, nearest preceding entry)

| cal | bytes | table |
| --- | --- | --- |
| 0x0335 | 1 | `fuel_options` +0x0 |
| 0x033E | 6 | `ign_altmode_enable` +0x0 |
| 0x03A1 | 4 | `ign_base_map` +0x5 |
| 0x03AA | 4 | `ign_base_map` +0xE |
| 0x03B3 | 4 | `ign_base_map` +0x17 |
| 0x03BC | 4 | `ign_base_map` +0x20 |
| 0x03C4 | 5 | `ign_base_map` +0x28 |
| 0x03CD | 5 | `ign_base_map` +0x31 |
| 0x03D6 | 5 | `ign_base_map` +0x3A |
| 0x03DF | 5 | `ign_base_map` +0x43 |
| 0x03E8 | 5 | `ign_base_map` +0x4C |
| 0x03F1 | 5 | `ign_base_map` +0x55 |
| 0x03FC | 3 | `ign_base_map` +0x60 |
| 0x0405 | 3 | `ign_base_map` +0x69 |
| 0x040D | 4 | `ign_base_map` +0x71 |
| 0x0417 | 3 | `ign_base_map` +0x7B |
| 0x041E | 5 | `ign_base_map` +0x82 |
| 0x0427 | 5 | `ign_base_map` +0x8B |
| 0x0430 | 4 | `ign_base_map` +0x94 |
| 0x0439 | 5 | `ign_base_map` +0x9D |
| 0x0443 | 4 | `ign_base_map` +0xA7 |
| 0x044B | 5 | `ign_base_map` +0xAF |
| 0x0876 | 1 | `fuel_ve_map` +0x7 |
| 0x087F | 1 | `fuel_ve_map` +0x10 |
| 0x0888 | 4 | `fuel_ve_map` +0x19 |
| 0x0891 | 4 | `fuel_ve_map` +0x22 |
| 0x089A | 4 | `fuel_ve_map` +0x2B |
| 0x08A3 | 4 | `fuel_ve_map` +0x34 |
| 0x08AC | 4 | `fuel_ve_map` +0x3D |
| 0x08B5 | 4 | `fuel_ve_map` +0x46 |
| 0x08BE | 2 | `fuel_ve_map` +0x4F |
| 0x08C7 | 2 | `fuel_ve_map` +0x58 |
| 0x08D0 | 2 | `fuel_ve_map` +0x61 |
| 0x08D9 | 1 | `fuel_ve_map` +0x6A |
| 0x08E2 | 1 | `fuel_ve_map` +0x73 |
| 0x09DF | 1 | `fuel_ve_map_alt` +0xBC |
| 0x0B47 | 1 | `fuel_cut_min_clt` +0x0 |
| 0x0B7A | 13 | `fuel_fullload_thresh` +0x0 |
| 0x0FD6 | 4 | `ign_antijerk_rpm_hi` +0x81 |
| 0x0FFD | 1 | `ign_antijerk_rpm_hi` +0xA8 |
| 0x1006 | 4 | `ign_antijerk_rpm_hi` +0xB1 |
| 0x1011 | 2 | `ign_antijerk_rpm_hi` +0xBC |
| 0x127B | 5 | `idle_target_curve` +0x0 |
| 0x1564 | 18 | `lam_bias_load` +0x0 |
| 0x15AE | 13 | `lam_fullload_target` +0x0 |
| 0x160E | 81 | `lam_rear_target_map` +0x0 |
| 0x1672 | 7 | `lam_rear_target_default` +0x9 |
| 0x1681 | 3 | `lam_o2_down_filt_coeff` +0xA |
| 0x16D2 | 5 | `load_lead_gain_decel` +0x0 |
| 0x16E2 | 2 | `load_lead_gain_accel` +0x7 |
| 0x1905 | 22 | `dtc_debounce_cfg` +0x0 |
| 0x1920 | 7 | `ign_crank_step_records` +0x1A |
| 0x192C | 19 | `ign_crank_step_records` +0x26 |
| 0x194A | 4 | `ign_crank_step_records` +0x44 |
| 0x1953 | 1 | `ign_crank_step_records` +0x4D |
| 0x195C | 4 | `ign_crank_step_records` +0x56 |
| 0x1965 | 1 | `ign_crank_step_records` +0x5F |
| 0x196B | 4 | `ign_crank_step_records` +0x65 |
| 0x1CC8 | 6 | `fuel_restart_factor_curve` +0x2 |
| 0x1CD2 | 8 | `restart_lerp_f1` +0x0 |
| 0x1CFE | 6 | `ign_iat_corr_curve` +0x0 |
| 0x1D4D | 5 | `inj_prime_restart_gain` +0x0 |
| 0x1D62 | 17 | `fuel_crank_clt` +0x0 |
| 0x1D7E | 1 | `fuel_crank_decay` +0x2 |
| 0x1EC7 | 35 | `fuel_wallfilm_maps_base` +0x0 |
| 0x1EFA | 14 | `fuel_film_mass_map_3` +0x1 |
| 0x1F13 | 19 | `fuel_film_mass_map_4` +0x1 |
| 0x1F2C | 19 | `fuel_film_mass_map_5` +0x1 |
| 0x1F44 | 155 | `fuel_film_tau_map_1` +0x0 |
| 0x1FED | 7 | `fuel_film_tau_decel` +0xA |
| 0x2038 | 16 | `fuel_afterstart_clt` +0x1 |
| 0x205D | 4 | `fuel_afterstart_decay_period` +0x0 |
| 0x206A | 1 | `fuel_as_restart_gain` +0x0 |
| 0x2076 | 10 | `fuel_warmup_clt` +0x0 |
| 0x209E | 4 | `fuel_warmup_load_map` +0x15 |
| 0x20A7 | 5 | `fuel_warmup_load_map` +0x1E |
| 0x20B0 | 5 | `fuel_warmup_load_map` +0x27 |
| 0x20B9 | 4 | `fuel_warmup_load_map` +0x30 |
| 0x213D | 4 | `fuel_warmup_load_weight` +0x0 |
| 0x235F | 2 | `ign_altmode_cfg_record` +0x2 |
| 0x236E | 2 | `ign_altmode_cfg_record` +0x11 |
| 0x2374 | 3 | `diag_calid_cvn_data` +0x2 |
| 0x237C | 10 | `diag_calid_cvn_data` +0xA |
| 0x27F4 | 11 | `lam_cl_delay_clt` +0x0 |
| 0x295C | 8 | `dtc_mil_mask` +0x0 |

Notes: cal 0x235C-0x2371 is the LID 0x80 ident field (the `ign_altmode_cfg_record` name on 0x235F/0x236E is the
nearest-name artefact). The rear-O2 target map, MIL mask and DTC debounce changes match a calibration that uses the
downstream O2 sensor (seen live at 0.23 V on 2026-12-06).

## What the calibration changes mean (decoded, car minus E2)

Overall: the same E2 code recalibrated for stricter emissions with EOBD (the E2 donor is a 2006 Russian-market car), plus
more spark under load (probably for 95 RON). Interpretation, med.

| Area | Change |
| --- | --- |
| Base spark map (cal 0x039C, rpm × load) | unchanged at load ≤ 96; **+0.4..+8.6°, mean +3.1° in 86 cells** at load ≥ 128, peak +8.6° at 2450 rpm / full load, +7° at 5300 rpm |
| 2nd spark map → 0xE0BE (cal 0x086F, named `fuel_ve_map`: a misnomer, purpose open) | 28 cells, −0.8..−8.6° (mean −4.2°): load-32 column at 1000-2100 rpm and the 224 column below 3300 rpm |
| Full-load lambda target (cal 0x15AE) | 600-4200 rpm: 150 → **128 (λ 1.0)**, no low-rpm full-load enrichment; unchanged above |
| Full-load threshold (cal 0x0B7A) | low rpm: 224 → 255 (full-load mode later) |
| Cranking fuel vs coolant (cal 0x1D62) | −10..−25 % cold (158 → 140 at the coldest point) |
| After-start / warm-up enrichment (cal 0x2037 / 0x2076) | −10..−20 % / 80 → 63 at the coldest point: leaner cold start |
| Cold idle target (cal 0x127B) | −48 rpm at the three coldest points (78 → 75 ×16) |
| MIL mask (cal 0x295C) | `0d c1 03 1f 01 9f 7f 08` → `ef ff ff df 35 df ff ac`: nearly every fault lights the MIL (EOBD) |
| DTC debounce (cal 0x1905), rear-O2 target map (cal 0x160E, lower targets), rear-O2 filter | changed |
| Wall film / transient fuel, closed-loop start delay vs coolant, IAT spark correction, cranking spark steps | changed (not decoded further) |
| Option bytes | `fuel_options` cal 0x0335 0x80 → 0x88; cal 0x033E-0x0343 `84 00 02 10 12 00` → `c6 00 02 10 72 a2` (bit meanings to look up) |
| Rev limiters (cal 0x2742-0x274C) | identical: 6000 main, 5500 alternate (dormant FD50.0, option cal 0x033A bit 7 = 0 in both), 9 rpm release |

Consequence: any timing-related patch must start from the car's own map, which is 3-8° more advanced than E2's under load.
