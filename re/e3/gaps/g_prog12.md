# Gap g_prog12 — ledger runs in program flash 0x12000-0x3FFFF, E3

Scope: every ledger run in file range **0x12000-0x3FFFF** (run-time 0x112000-0x13FFFF) of the E3 image
`S110140023A` that Ghidra code and direct memory references did not cover. Explanations:
`re/e3/ledger/explained_e3_a2.tsv` (data island), `re/e3/ledger/explained_e3_port.tsv` (E2 entries ported by pattern) and
`explained_e3_b.tsv` … `explained_e3_i.tsv` (code the E3 Ghidra export did not disassemble): **105 entries, 4537
bytes**. The E3 ledger reports **0 unexplained bytes** in scope.

Addressing: a 16-bit operand 0x4000-0x7FFF is program flash (file = op + 0xC000, DPP1 = 0x44), 0x0000-0x3FFF is
calibration (file = op + 0x8000, DPP0 = 0x42), 0xC000-0xFFFF is RAM. Run-time = file + 0x100000.

Content, in address order:

| Part | E3 file range | Bytes | Category |
| --- | --- | --- | --- |
| data island at the start of program flash | 0x12132-0x12561 | ~1100 | descriptor / pointer_table / data_table |
| tail of the fault reaction table (g_prog11b §5) | 0x12000-0x12129 | (counted in g_prog11b) | data_table |
| block-end constant `9B CA DB 00` | 0x1DFFC-0x1DFFF, 0x3FFFC-0x3FFFF | 8 | unused_constant (see §6) |
| code missing from the E3 Ghidra export | 0x13F56-0x3F67F (§7) | ~3400 | code |

The E3 data island 0x112132-0x112565 holds, in one block, what E2 kept at 0x111E48-0x111F95 (g_prog11b window)
and 0x112036-0x112277 (this window). (high)

---

## 1. Converter and interpolation descriptors (descriptor, med)

| Run | Records | User (E3) | E2 |
| --- | --- | --- | --- |
| 0x12132-0x12167 | enable word + 16-byte converter descriptors at 0x112134 / 0x112146 / 0x112158 (O2 sensor ADC) | `lam_read_sensors` 0x13143A (operands 0x6134/0x6146/0x6158) | 0x111E4A.. |
| 0x1216C-0x121AD | descriptors 0x112168 / 0x112172 / 0x112188 / 0x11219E (O2 / heater feedback) | `lam_read_sensors` 0x13143A, `lam_heater_control` 0x13198A (0x6172/0x6188/0x619E) | 0x111E82.. |
| 0x122CC-0x122DD | descriptor 0x1122CC (16 B + enable word; cal axes 0x3386/0x3388, RAM status 0x6288..) | `sens_iat_process` 0x1396F0 | 0x111FE2 |
| 0x12286-0x12289 | 0x0000 terminator + scale word 0x0B83 belonging to IAT descriptor 0x1122CC; the 33-point curve is at 0x11228A with its axis at 0x111DE8 | 0x1396F0 | 0x111F9C |
| 0x12320-0x12345 | interpolation records 0x112320 / 0x112332 (axis pointers + clamp words) | `sens_iat_process` 0x1396F0, `sens_coolant_process` 0x1397D2 | 0x112036 |
| 0x12362-0x123BB | interpolation records 0x112362..0x1123BB | `load_map_init` 0x13B8C4, `load_map_update` 0x13BAD2, TPS 0x13BFFA / `sens_tps_process` 0x13BCA6, `adc_battery_filter` 0x13C272 | 0x112078 |

The converter (`adc_convert_desc`) descriptor = {enable word} + {offset/gain, curve pointer, limits, two status
byte pointers}; the pointer passed skips the enable word. Field split as in E2 (med).

## 2. Fuel wall-film map pointer table 0x112346-0x112361 (pointer_table, high)

14 words of calibration map-body pointers read by `fuel_wallfilm_params` 0x13ADFA (indexed by a coolant band,
reads at 0x112344 + idx and companion offsets): cal **0x1E0D, 0x1E0D, 0x1E26, 0x1E3F, 0x1E58, 0x1E71, 0x1E71,
0x1E8A, 0x1E8A, 0x1EA3, 0x1EBC, 0x1ED5, 0x1EEE, 0x1EEE** (25-byte maps, step 0x19). E2 0x11205C (cal 0x1EC7..
0x1FA8). Run 0x12346-0x12361.

## 3. I/O-control descriptor pool and the DTC routine array 0x1121B0-0x112237 (med / high)

| Run | Content | User |
| --- | --- | --- |
| 0x121B0-0x1222B | actuator descriptor pool 0x1121B0-0x11222B: flat 4-byte records {a u8, b u8, u16 control-register pointer or 0 + bit value}; targets of the I/O-control map 0x111C58 | `kwp_svc_io_control` 0x122FD6 and `diag_act_*` 0x132BC4 / 0x132C12 / 0x132C84 / 0x132CA2 |
| 0x12230-0x12233 | entry 3 of the far-pointer array 0x112228 = {0x138E38 `dtc_scan_and_latch`, 0x138E38, **0x138F42 `lamp_fault_priority_a`**, 0x13904C `lamp_fault_priority_b`} | called by 0x137494 (DTC / MIL evaluation routines) |

## 4. NVM block descriptors and constants 0x112238-0x112289 (descriptor, high)

Entry = 6 B {RAM address, 0, length}, zero-terminated (shared with `gaps/g_nvm.md`):
- **Group A** 0x112238 (full snapshot, argument 0x6238): {0xE61E, 0x160} {0xFDD0, 0x2A} {0xE780, 0x20} {0xFDFA, 0x02}
  {0xE7C0, 0x40} {0};
- **Group B** 0x11225C (power-down subset, argument 0x625C): {0xE61E, 0x160} {0xFDD0, 0x2A} {0}.

Users `nvm_write_snapshot` 0x119368 / `nvm_read_snapshot` 0x119898. Run 0x12238-0x1227F (ported). After Group B: 8 × 0x0080
(0x11226E-0x11227D, no reader found, low), word 0xE700 (0x11227E), then **fault ids 0x0022, 0x0023, 0x0024**
(0x112280-0x112285) read by `dtc_scan_and_latch` 0x138E38 (0x138E46, 0x138EAE), and 0x0000 0x0B83 (§1).

## 5. Second fault engine tables, aging-counter blocks 0x1123C0-0x112565 (data_table / pointer_table, high)

| Run | Table | Base | Type | Content | User (E3) |
| --- | --- | --- | --- | --- | --- |
| 0x123C0-0x123DF | immobilizer tables | 0x1123C0 | — | quarantined (`quarantine/immobilizer/`), not described here | — |
| 0x123E2-0x1240F | `dtc_clear_adapt_target_tbl` | 0x1123E0 | byte[60] | per report id: index into the adaptive counter block `dtc2_fault_counter` 0xE6C5 (0xFF = none); values 00..0B, FF FF, 0C..2D, FF × 12 | `dtc_clear_adapt_on_fault` 0x129BCE, `dtc2_cycle_maturation` 0x129C66 |
| 0x12421-0x12457 | `dtc_fault_statusword_idx_tbl` | 0x11241C | byte[60] | word index 0..4 (16 × 0, 13 × 1, 16 × 2, 3 × 3, 9 × 4, 3 × 3) | 0x129BCE (`diag_fault_flags` 0xFDDA..), 0x129C66, `dtc_scan_and_latch` 0x138E38 (live words 0xFD8C..) |
| 0x1245A-0x1245B, 0x12460-0x124CF | `dtc_fault_bitmask_tbl` | 0x112458 | word[60] | one-bit masks | same users; also 0x129DAA / 0x129EE4 |
| 0x124D2-0x12519 | `dtc_status_bitmask_tbl` | **0x1124D0** | word[37] | bit of each DTC fault id in 0xFD98/9A/9C/9E (identical values to E2 0x1121E6) | `dtc_monitor` 0x134964, `dtc_report_fault` 0x134AFC, `dtc_count_stored` 0x134D7E |
| 0x1251C-0x1253B | `diag_counter_block_start_tbl` | 0x11251A | word[19] | RAM start of byte down-counter blocks: 0xE042, 0xE030, 0xE000, 0xE03E, 0xE06B, 0xE01D, 0, 0xE04B, 0xE06A, 0xE055, 0 × 7, 0xE064, 0xE05A | `os_age_counter_blocks_32ms` 0x13995A |
| 0x12546-0x12561 | `diag_counter_block_end_tbl` | 0x112540 (start + 0x26) | word[19] | matching end addresses: 0xE04B, 0xE03E, 0xE01D, 0xE042, 0xE076, 0xE030, 0, 0xE055, 0xE06B, 0xE05A, 0 × 7, 0xE06A, 0xE064 | 0x13995A |

Aging: `lib_dec_byte_timers_impl` 0x139A16 decrements every non-zero byte in [start, end). 0x13995A (32 ms task 5,
caller 0x13947E) ages block 0 every call plus one block chosen by the lowest set bit of a request word;
`diag_debounce_tick_8ms` 0x1399D0 (8 ms task 7, caller 0x13932A) ages blocks 17 and 18. (high for the tables, med
for the scheduling detail, from the E2 analysis with E3 callers verified.)

## 6. Block-end constant `9B CA DB 00` (unused_constant; not a checksum stamp, high)

The same 4 bytes `9B CA DB 00` (= `0x00DBCA9B` as a dword; decodes as `trap #0x65; rets`) sit after erased flash at
**0x11DFFC** (run 0x1DFFC-0x1DFFF) and **0x13FFFC** (run 0x3FFFC-0x3FFFF), and at cal 0x77DC (the last 4 bytes of the
calibration CRC range). E2: 0x11FFFC, 0x13FFFC and cal 0x7FCC (also the end of its calibration CRC range). No code
reads or jumps to them. They mark the end of linked blocks (or guard against run-away execution); they are not CRCs
(the program and calibration CRCs are the stamps in §4 of `subsys/diag_comm_boot.md`). In E3 the program-range CRC
covers 0x11DFFC (range 0x110210-0x11FFFF), so the word is part of the checked image. (high for the bytes and
locations, low for the purpose)

## 7. Code the E3 Ghidra export did not disassemble (code, high)

All verified by disassembly or raw-byte comparison with E2 (bytes identical apart from relocated operands unless
stated). Grouped by analysis scope:

| Run(s) | Function(s) | Scope |
| --- | --- | --- |
| 0x13F56-0x13F59 | `bmov CC24IC.IR, FDCC.0` inside `isr_t6_gap_tooth` 0x113F48 | b |
| 0x14E28-0x14E69 | `isr_trap7d_inj_init` 0x114E28 | b |
| 0x16112-0x16153 | `isr_cc26_tick_1ms` 0x116112 head | b |
| 0x17752-0x17793 | `isr_cc7_pwm_capture` 0x117752 head | b |
| 0x179E4-0x17A27 | `crank_init` 0x1179E4 head (trap 0x5F) | b |
| 0x17D3E-0x17D81 | `hw_ign_outputs_init` 0x117D3E | b |
| 0x17E14-0x17E55 | `hw_ign_outputs_off` 0x117E14 | b |
| 0x17E76-0x17EB9 | `hw_outputs_off_cc11_14` 0x117E76 head (E3 uses XP3IC) | b |
| 0x17F1E-0x17F61 | `io_debounce_p2_inputs` 0x117F1E | b |
| 0x17F86-0x17FC9 | `init_wait_supply` 0x117F86, head of `hw_init_ports` 0x117FAC (P3.15 level differs) | b |
| 0x181B8-0x18215 | `os_presc_1s` 0x1181B8, `os_alarm_4s` 0x1181E4 | b |
| 0x1824C-0x1828D | `os_idle_hook` 0x11824C, `os_init_prescalers` 0x11824E, `os_tick` 0x118266 head | b |
| 0x18428-0x18469 | `os_scheduler_loop` 0x118428 head, `os_dispatch` 0x118438 | b |
| 0x1858E-0x185CF | `init_main` 0x11858E head (variant probe 0x118756, FD56.2 paths) | b |
| 0x192C6-0x19307 | `hw_cc6_int_enable/disable` 0x1192C6/0x1192CC, `freqcap_cc4_start/stop` 0x1192D0/0x1192F8, head of `freqcap_cc20_start` 0x119300 | c |
| 0x1CA3A-0x1CAAF | `ccp_txpool_reset_wrap` 0x11CA3A, `ccp_cro_rx_callback` 0x11CA40 (CAN2 object 0: copy CRO to 0xC09E, set FD66.3), `ccp_dto_tx_callback` 0x11CAA4 (FD66.4, activates FDAA.14) — **new in E3** | c |
| 0x1D22E-0x1D26F | `isr_trap65_fatal_reset` 0x11D22E, `reti` pad 0x11D246, `isr_trap66_fatal_reset` 0x11D248, `reti` pad 0x11D260, head of the CAN2 ISR 0x11D262 (new) | c |
| 0x1E2AA-0x1E2ED | `ac_request` 0x11E2AA head (A/C module recompiled in E3) | c |
| 0x1FF94-0x1FFD5 | `rets` hook 0x11FF94, `lam_heater1_drive` 0x11FF96, head of `lam_heater2_drive` 0x11FFB2 (moved from E2 0x12FD9A/0x12FDB6) | d |
| 0x20000-0x20043 | `ccp_cold_start_event` 0x120000 (new) | d |
| 0x215E0-0x21621 | quarantined immobilizer code 0x1215E0 (not analysed) | d |
| 0x22104-0x22147 | `diag_flash_prog_id` 0x122104 | d |
| 0x23F08-0x23F49 | `diag_mode03_read_dtc` 0x123F08 | d |
| 0x23F7E-0x23FBF | `diag_mode06_test_results` 0x123F7E head (TID compare chain) | d |
| 0x286F6-0x28739 | `pwr_hook_12ff0e` 0x1286F6, `init_engine_sw` 0x128700 head | e |
| 0x28AF0-0x28B31 | `pump_relay_logic` 0x128AF0 head | e |
| 0x28B74-0x28BB5 | ignition transient wrappers 0x128B74-0x128B82, `ign_antijerk_calc` 0x128B9C head | e |
| 0x2A65A-0x2A69B | `extmod_duty_calc` 0x12A65A head | e |
| 0x2B6AA-0x2B6EB | `ign_mode_advance_sum` 0x12B6AA head | f |
| 0x302E4-0x30325 | `lam_controller` 0x1302E4 head | f |
| 0x32D46-0x32DD1 | `diag_act_force_off` 0x132D46 body | g |
| 0x32E56-0x32FA3 | `diag_act_restore` 0x132E56 body | g |
| 0x34232-0x34273 | `diag_clear_sensor_window` 0x134232, `diag_model_load` 0x13423C head | g |
| 0x35970-0x359B3 | `diag_mon_a_reset` aliases 0x135970/0x135976, `diag_mon_a_reset` 0x13597C, `diag_mon_a_run` 0x135994 head | g |
| 0x35D0A-0x35D4B | `lam_adapt_reset` aliases 0x135D0A/0x135D10, `lam_adapt_run` 0x135D16 entry | g |
| 0x381D6-0x38217 | `cool_sm_reset` 0x1381D6, `pwr_relay_mode_init` 0x1381EC, `out_main_relay_hold` 0x1381F8, `pwr_relay_mode_set` 0x138206, head of `diag_event_counter_bump` 0x13820E | h |
| 0x38D50-0x38D93 | `nvm_clear_bank_b` 0x138D50, head of `nvm_clear_bank_a` 0x138D7A | h |
| 0x3E608-0x3E649 | `out_clear_fd76_2_fdd6_5` 0x13E608, `in_debounce_p29` 0x13E60E | i |
| 0x3E80A-0x3E84B | `os_run_marker_clear` 0x13E80A, `nv_check_eep_wrap` 0x13E818, `lib_clr_usr0` 0x13E828, `os_reinit_idle_crank_wdt` 0x13E82C, `kwp_clear_proto_flags` 0x13E83A, `os_clear_diag_counters` 0x13E844 head | i |
| 0x3E922-0x3E977 | `os_hook_job6/7/8` 0x13E922/0x13E928/0x13E936, `hw_init_cc27_sampler` 0x13E93C, `hw_cc24_26_mode_off` 0x13E956, `hw_engine_outputs_off` 0x13E95C, `os_srst_loop` 0x13E972 | i |
| 0x3E978-0x3E979, 0x3E99C-0x3E9DF | `os_stub_ret_a_2` 0x13E978, `os_power_off` 0x13E99C, `os_stub_ret_b` 0x13E9CE, `os_power_off_voltage_low` 0x13E9D0 | i |
| 0x3EA04-0x3EA49 | `crank_phase_bit_set/clear` 0x13EA04/0x13EA08, `crank_phase_cnt_clear` 0x13EA0C, `crank_phase_state_reset` 0x13EA16, `flash_program_copy` 0x13EA1E | i |
| 0x3EAC2-0x3EB03 | `lib_store_pair_6393` 0x13EAC2, `lib_check_triple_w` 0x13EACE, `lib_check_pair_6393` 0x13EAEA, `lib_store_triple_b` 0x13EAFE head | i |
| 0x3EC14-0x3EC57 | `os_fatal_64_c` 0x13EC14, `nv_checksum_sum` 0x13EC18, `os_reset_reason_update` 0x13EC30 head | i |
| 0x3F3C0-0x3F4F3 | `lib_mul_s16_u16_sat` 0x13F3C0, `lib_mul_u16_q8_sat` 0x13F42A, `lib_mul_u8_q8` 0x13F452, `lib_mul_u8_q7_sat` 0x13F468, `lib_mul_u16_q12_sat` 0x13F4B2, `lib_mul_u16_q15_sat` 0x13F4C6, `lib_mul_u16_q8_sat16` 0x13F4EE | i |
| 0x3F590-0x3F5D1 | `lib_div_u16_q8` 0x13F590, `lib_div_u32_u16_sat` 0x13F5A8, `lib_muldiv_u16_sat` 0x13F5C0 | i |
| 0x3F642-0x3F67F | `lib_shr_u32_sat16` 0x13F642, `lib_shl3_s16_sat` 0x13F660, stray `rets` 0x13F67E (last program word before erased flash) | i |

Two ported E2 entries overlap E3 entries and are superseded by them: 0x3E9D8-0x3E9DF (inside
`os_power_off_voltage_low` 0x13E9D0) and 0x3EA06-0x3EA07 (in E3 inside `crank_phase_bit_set` 0x13EA04; the E2
trailing `rets` after `lib_shl3_s16_sat` is E3 0x13F67E).

---

## Result

`python3 -I re/tools/ledger.py --ver e3` → 0 unexplained bytes in 0x12000-0x3FFFF. Every run is a table of the
data island with a named E3 user, the block-end constant, or code that the E3 export did not disassemble.

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| Data island | 0x112132-0x112565, one block | 0x111E48-0x111F95 + 0x112036-0x112277 | relocation; contents equivalent with relocated pointers | high |
| Wall-film map pointers | 0x112346, cal 0x1E0D.. | 0x11205C, cal 0x1EC7.. | calibration moved | high |
| DTC routine array | 0x112228 | 0x111F3E | relocation | high |
| NVM groups | 0x112238 / 0x11225C | 0x111F4E / 0x111F72 | relocation, same entries | high |
| Second fault-engine tables | 0x1123E0 / 0x11241C / 0x112458; adaptive block 0xE6C5 | 0x1120F6 / 0x112132 / 0x11216E; 0xE651 | relocation | high |
| DTC status bit-mask table | 0x1124D0 | 0x1121E6 | relocation | high |
| Aging-counter block tables | 0x11251A / 0x112540 | 0x112230 / 0x112256 | relocation | high |
| Block-end constant | 0x11DFFC, 0x13FFFC, cal 0x77DC | 0x11FFFC, 0x13FFFC, cal 0x7FCC | follows the block layout | high |
| Code runs | ~3400 bytes in 66 functions (§7) | 4 small runs | E3 export gaps, not code changes (except new CCP / CAN2 code) | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) |
| --- | --- |
| bank-end words `9B CA DB 00` are "tool-written checksum / signature stamps" | the same constant also ends the calibration CRC range (E2 cal 0x7FCC, E3 cal 0x77DC); it is a fixed block-end marker (decodes as `trap #0x65; rets`), not a checksum; the program CRC of each image covers the 0x11xFFC copy |
| "no startup checksum; tester-driven CRC only" | no checksum blocks start-up, but the application starts a background CRC self-test of boot, program and calibration (faults 0x36-0x38) |
| `dtc_monitor` caller 0x12C8A2 | `dtc_monitor` runs from `os_worker_list_b` (E3 0x12C4AC) once per drive cycle at key-off (med) |
| the constants after NVM Group B ("0x00e7, 0x22, 0x23, 0x24") are init constants | 0x22/0x23/0x24 are DTC fault ids (misfire / fuel system) read by `dtc_scan_and_latch` |
