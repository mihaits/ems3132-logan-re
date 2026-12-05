# E3 port findings, scope i (E3 0x13B96C-0x13F67F)

Scope: MAP/baro learning, TPS, battery filtering, vehicle speed, alt-map switch (b35); aux vehicle-speed channel,
idle aux-load feed-forward, immobilizer stubs (b36); alternate immobilizer group (stubs), input debounce,
interpolation library, CC28/CC27 init, OS hooks (b37); OS/NVM housekeeping, power-off, fatal-trap wrappers (b38);
runtime library (b39); fixed-point math library (b40). Docs: `re/e3/fn_docs/b35.md`-`b40.md`; names:
`re/e3/names/e3_i.json`.

E3 functions (fn_status.tsv, 0x13B96C-0x13F67F): **219 = 145 identical, 54 "changed", 20 new**, plus 6 code
entries missing from the Ghidra export (0x13E956, 0x13E95C, 0x13E972, 0x13E978, 0x13E9CE, 0x13EACE), 6 E2-only
sections (E2 0x13C6A0, 0x13C6E8, 0x13C754, 0x13C762, 0x13DE38, 0x13DE3A) and 2 sections for E2 functions that
moved out of the range (0x12FFDE, 0x11FFFE). Of the 20 "new", 2 are really new code (0x13F1CE, 0x13F4B0), 4 are
the quarantined immobilizer functions and 14 are E2 functions the port map did not pair (12 in b38, 0x13F4B2,
0x13F4C6); 0x13F496 is new code although fn_status lists it as "changed". Almost
all 54 "changed" are relocation-only or fdiff/export artefacts (constants 0x7FFF/0x6393 read as addresses,
relocated jump targets, empty E3 bodies). All addresses E3 unless marked E2; bits decimal.

## 1. Functional E3-vs-E2 differences

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| Calibratable RAM-capture feature removed | E2 0x13C6A0-0x13C792 (`diag_capture_180deg`, `_4ms`, `_block6`, `_walk`) | no E3 counterpart, no byte pattern, no E3 code walks cal lists 0x5E/0x1A6/0x1F8. Was dormant in E2 (all lists zero), so no behaviour change on the car | high |
| Aux vehicle-speed channel status moved out of bit-addressable RAM | 0x13CCC4, 0x13CD68, 0x13CE5C, 0x13CEDA, 0x13D000, 0x13D20A, 0x13D332 | E2 FD52.0-.3, FD50.13-.15, FDD6.3 → byte `vss_aux_flags` 0xE2C6 (byte read-modify-write instead of BSET/BCLR/BMOV); E2 FD52.4 → FD4C.9, FD50.12 → FD4C.8, FDD6.4 → FDD6.3. Logic unchanged; path dormant (cal 0x13F bit 0 = 0 in both) | high |
| Vehicle-speed gear detection calibration | `vss_gear_detect` 0x13CA06, cal 0x221C.. (E2 0x22D6..) | band cal 0x221F 8 → 12; gear ratio table cal 0x2224 E2 [00 D6 75 4F 3A 2D] → E3 [00 DA 7A 57 3E 25] (different gearbox ratios / tolerance) | high (values), med (meaning) |
| New library routines | `lib_axis_search_u8_noint_y` 0x13F1CE, `lib_mul_u16_q8_sat_b` 0x13F496 (+ RETS filler 0x13F4B0) | used only by new E3 code outside scope (0x12F990, 0x12F828) | high |
| Library re-layout | `lib_mul_u16_q12_sat` 0x13F4B2 (E2 0x13E83A), `lib_mul_u16_q15_sat` 0x13F4C6 (E2 0x13E84E) | shifted by the insertion of 0x13F496; callers `adc_battery_filter` 0x13C272, 0x131F94, 0x132368, 0x139DEA, 0x139EDA updated | high |
| CC26 1 ms tick init moved out | `hw_init_os_tick_cc26` E2 0x13DCEA → E3 0x12FFDE (identical bytes) | layout only | high |
| Dummy RETI moved | `os_isr_dummy_reti` E2 0x13DE3E → E3 0x11FFFE | E2 RET stubs 0x13DE38 / 0x13DE3A have no counterpart here | high |
| Diagnostic-actuator helpers moved in | 0x13E7CE-0x13E7E6 (E2 0x12FFD0-0x12FFE8) | identical bytes except flags in `crank_cc15_capture_ready` 0x13E7E6 (E2 FD6A.9 → FD64.12) | high |
| Crank phase counters moved | `crank_phase_cnt_clear` 0x13EA0C | 0xE720/0xE722 → 0xE778/0xE77A (NVM-saved block layout change) | high |
| Flash-program done flag moved | `flash_program_copy` 0x13EA1E | E2 FD58.10 → FD52.15 | high |
| Conversion descriptors moved | 0x13BAD2, 0x13BCA6 (0x6094 → 0x637E), 0x13BFFA (0x607C → 0x6366; gain/offset now cal 0x3484/0x3486), 0x13C272 (0x60B2/0x60C2/0x60D2 → 0x639C/0x63AC/0x63BC) | same contents | high |
| `vss_aux_plausibility` branches | 0x13D20A | two JMPR became JMPA (code grew); no behaviour change | high |
| OS hook cal | `os_hook_task3` 0x13E904 | cal 0x025E → 0x005E (value 0x21 in both) | high |
| Immobilizer groups | 0x13D3A6-0x13DBB4, 0x13DBE6-0x13E5A2 | quarantined stubs; b37 group fn_status "identical", b36 group (0x13D3A6/0x13D3C4/0x13D748/0x13D792) unpaired by the port map (E2 0x13C794/0x13C7B2/0x13CB36/0x13CB80); alternate group dormant (cal 0x13E = 0x10, bit 5 = 0; E2 cal 0x341) | high (status only) |
| Everything else (MAP/TPS/battery logic, b38 NVM/power-off/trap code, b39/b40 library) | — | identical or relocation only | high |

No Euro 3 feature (catalyst, misfire, O2 monitors, new DTCs) is implemented in this range.

## 2. Calibration-structure changes (scope i)

| Item | E2 | E3 | Values |
|---|---|---|---|
| Option bytes | cal 0x33A / 0x33E / 0x341 / 0x342 | cal 0x137 / 0x13B / 0x13E / 0x13F (−0x203) | 0x13B 0x84→0xC6 (alt-map enable bit 0 still 0), 0x13F 0x12→0x72 (bit 0 still 0) |
| VSS block | cal 0x22D6-0x22EF | cal 0x221C-0x2235 (−0xBA) | 0x221F, 0x2225-0x2229 changed (§1) |
| OS hook constant | cal 0x025E | cal 0x005E (−0x200) | unchanged |
| TPS gain/offset | (via descriptor 0x607C) | cal 0x3484/0x3486 via descriptor 0x112366 | not compared |
| Conversion descriptors | program 0x11207C-0x1120D5 | program 0x112366-0x1123BF (+0x2EA) | identical |

## 3. Mapping errors found (port tables / ported names)

| E3 | Port pairing or ported name | Reality |
|---|---|---|
| 0x13E93C | ported name `hw_init_os_tick_cc26` | `hw_init_cc27_sampler` (E2 0x13DD02, left unmatched by the port map) |
| 0x12FFDE | — | `hw_init_os_tick_cc26` (E2 0x13DCEA) |
| 0x13E998 | ported name `vss_clear_fd50_6`, status "new" | `hw_cc7_int_disable` (E2 0x13DD5E); `vss_clear_fd4c_2` is 0x13C492 |
| 0x13E99C | paired with E2 `os_power_off_voltage_low` | `os_power_off` (E2 0x13DD62); `os_power_off_voltage_low` is 0x13E9D0 |
| 0x13EAB2 | paired with E2 `obd_m01_pid_unsupported_case` 0x1247CC | `lib_store_triple_w` (E2 0x13DE80) |
| 0x13E956, 0x13E95C, 0x13E972, 0x13E978, 0x13E9CE, 0x13EACE | E2 functions paired with unrelated E3 code (0x11BDA6, 0x121030, 0x11CA3A, 0x12394C, 0x13826A, 0x11EECC, 0x12114E) | the E2 functions are here (byte comparison); no Ghidra entry |
| 0x13EA16 | E2 0x13DDDC paired with 0x13826A | `crank_phase_state_reset` is here |
| 0x13EAC2 | E2 0x13DE90 paired with 0x11EECC | `lib_store_pair_6393` is here |
| 0x13F496 / 0x13F4B2 / 0x13F4C6 | `func_map` pairs E2 q12 / q15 (0x13E83A / 0x13E84E) with 0x13F496 / 0x13F4AA; ported name `lib_mul_u16_q12_sat` on 0x13F496 | 0x13F496 is new; q12 = 0x13F4B2, q15 = 0x13F4C6 |
| 0x13EA08, 0x13EC0C | "changed" | export artefact (empty E3 body) / operand-text artefact (`trap #0x000190` vs `#0x190`) |
| 12 E2 functions in b38 (0x13E97A, 0x13E998, 0x13E9D0, 0x13EA04, 0x13EA0C, 0x13EA16, 0x13EA1E, 0x13EA72, 0x13EA8A, 0x13EAC2, 0x13EAFE, 0x13EB10) | status "new" | same code as E2, only unpaired |

Corrected names are in `e3_i.json`. Scope c found the matching errors from the other side: the E2 functions
`hw_engine_outputs_off`, `hw_init_cc7_capture`, `lib_store_pair_6393` belong here (0x13E95C, 0x13E97A, 0x13EAC2),
not on the CCP code at 0x11BDA6 / 0x11CA3A / 0x11EECC.

## 4. Unresolved

- Physical signal on P2.7/CC7 captured by `hw_init_cc7_capture` (0xF8B4/0xF8B6) and its calibration windows
  (E2 0x10A4F0.., not relocated for E3).
- Callers of the table-reached stubs in b38 (`hw_cc24_26_mode_off`, `crank_phase_bit_set`, `os_fatal_64_b/c`): no
  direct caller found; the pointer tables were not resolved.
- Contents of the triple-redundant blocks written by the `lib_store_triple_*` helpers.
- Readers of the option bits added in E3 (cal 0x13F bits 5/6, cal 0x13B bit 6) lie outside this scope; not traced.
- Whether the removed RAM-capture (E2) and the new CCP calibration interface (scope c) are related (low).
