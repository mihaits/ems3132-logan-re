# Open cross-file fixes reported by phase-2 agents

Items found while rewriting a document, in files owned by someone else. Applied in the final pass; tick when done.

| # | File / item | Fix | From |
| --- | --- | --- | --- |
| 1 ✓ | fn_docs b23.md 0x12BB72 `ign_antijerk_idle_corr` | E123/E124 roles swapped: arg 1 (mode 2) → E124 via 0x0D6E..0x0DBF; arg 2 (mode 1) → E123 via 0x0DD3/0x0DE3/0x0DDC/0x0EA0/0x0E97 | ignition |
| 2 ✓ | fn_docs b25.md 0x12DA94 `idle_control` | FD68.7 is "engine running"; closed throttle is FD68.5 | ignition |
| 3 ✓ | name RAM 0xF7B6 `fuel_warmup_map_sel` | saved RPM-axis row index (written 0x13E778, used by knock tables) | ignition |
| 4 ✓ | names 0x12FEB2 `ign_altmode_state_calc`, `aux_output_fdb4_9`, 0x12FE8E `ign_altmode_arm`, RAM E015/E016 | MIL / lamp state logic (FDB6.9 / FD6C.10 likely MIL, med) | ignition |
| 5 ✓ | merged desc 0x12FEA0 | "cal 0x0353.0" → E3 cal 0x0150 | ignition |
| 6 ✓ | name RAM 0xF9B8 `adc_ch14_avg4` | ch13 key-voltage average | ignition |
| 7 ✓ | fn_docs b29.md `dtc_get_code`; names `dtc_code_o2_*` (cal 0x2EBE/0x2EC0/0x2ECC/0x2ECE/0x2ED0) | misfire codes P0301-P0304 / P0300, not O2 (names fixed in e3_j.json; text still wrong) | j |
| 8 ✓ | ledger.py | axis sizes fixed (column axes = byte breakpoints, equidistant = 1 step byte, index-only word axes); exposed unused step byte prog 0x5AC9 (E2) / 0x5DB3 (E3), explained in explained_axis_steps.tsv | j |

Renames applied in `re/e3/names/zz_resolved.json` (conf final); old names must be replaced in all E3 documents in the
final pass: ign_altmode_arm→mil_lamp_timer_arm, aux_output_fdb4_9_gate→mil_lamp_output_gate,
ign_altmode_state_calc→mil_lamp_state_calc, aux_output_fdb4_9→mil_lamp_output, fuel_warmup_map_sel→tbl_saved_rpm_row,
ign_altmode_req_a/b→mil_lamp_cnt_a/b, adc_ch14_avg4→adc_ch13_key_avg4.

## From the diag/boot phase-2 agent

| # | File / item | Fix |
| --- | --- | --- |
| 9 ✓ | fn_docs b29 `dtc_update_status` | faults 0x22/0x23 are misfire (reported by `diag_mon_d_run`, P0300–P0304), not O2 monitors |
| 10 ✓ | fn_docs b26 `knk_oct_adapt_publish` | F78E is read by RDLI LID 0xAA |
| 11 ✓ | fn_docs b15 header | FD66.3 writer is `ccp_cro_rx_callback` 0x11CA40 (FD66.4: 0x11CAA4) |
| 12 ✓ | findings_d §3.6, fn_docs b18 | CVN (Mode 09 INFOTYPE 06) = calibration CRC accumulator 0xFC7E, not "boot checksum" |
| 13 ✓ | findings_a2 §1/§5 | tables 0x111224–0x111501 are the CCP tables (resolved by scope d) |
| 14 | all E3 docs | section/heading names must equal merged.tsv names (script in the final pass), incl. nvm_restore_all→nvm_write_snapshot, nvm_save_all→nvm_read_snapshot, ccp_dto_send→ccp_send_crm, kwp_rdli_find_record→kwp_rdbli_find, kwp_copy_scatter_to_resp→kwp_rdli_emit_block, kwp_match_session_code→kwp_find_session_subfn, out_stage_diag_init→dtc_scan_init, out_stage_fault_publish→dtc_scan_publish, out_stage_diag_scan→fault_react |
| 15 | re/e3/ledger/explained_port_*.tsv | still carry ⟨E2⟩ marks and E2-only notes (e.g. g_boot, g_prog12): rewrite notes or replace with verified entries |
| 16 ✓ | fn_docs b22 0x12A1C8 | renamed `cks_report_callback` (CRC-check report call-back, faults 0x36/0x37/0x38 = cal/prog/boot CRC), section rewritten; name in zz_resolved |
| 17 ✓ | fn_docs b02 0x24CC | `flash_program_copy` is E3 0x13EA1E |
| 18 ✓ | names cal 0x13C | bit 5 set disables the P8.5 heater driver |
| 19 ✓ | fn_docs b06 0x113000 | synced tooth table has 42 entries |
| 20 (b26 ✓) | all E3 docs | also: RAM 0xFDB6 out_diag_state_a vs out_driver_image; 0x11A4F2 can_init_2 vs can_hw_config; b26 0x12FEFC still describes alt-ignition logic (now mil_lamp_output) — handled by the name pass + a b26 text fix |
