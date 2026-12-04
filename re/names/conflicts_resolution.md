# Name-conflict resolution (adjudicated, `zz_resolved.json`, conf=final)

Each row: a clash from `conflicts.txt` that was semantically contradictory, placeholder or misleading, checked against
the code (xrefs + decompiled C). "Previous winner" is the merged name before this pass; where it equals the chosen
name the row documents a confirmed contradiction.

| addr | previous winner | chosen | evidence |
|---|---|---|---|
| func 117ddc | pwr_supply_sync_ok_flag | **ign_diag_supply_ok_update** | evidence 0x117DDC: sets FD62.5 when key-voltage bit-history F8F6==0xFFFF (16 ms above ADC 0xD4, built in CC26 0x11614C) and FD5E.11; debounced 32 ticks via F754 when synced; FD62.5 gates coil-feedback capture in trap 0x115B18. Not a fault debounce |
| func 1287a8 | fault_react | **out_stage_diag_scan** | evidence 0x1287A8: walks 22 x 0x22-byte output-stage descriptors at PROG FLASH 0x111B42 (near 0x5B42 via DPP1, NOT cal 0x1B42) in phases 7/14/22 (E0C1), reads SPI driver status words F8DA..F8E4, sets fault-type bytes, reports DTC id from record via 0x12A1A4 (id 0x24 debounced by E044) |
| func 12875c | dtc_scan_publish | **out_stage_fault_publish** | evidence 0x12875C: for each of the 22 output-stage records (flash 0x111B42) sets/clears the record mask in the status word at [+0x0E] from fault byte [+0x12] & mask [+0x14]; clears E0C1 |
| func 1286f2 | dtc_scan_init | **out_stage_diag_init** | evidence 0x1286F2: clears E0C1, sets FD5C.7/FD1E.1 and clears all per-record fault bytes of the output-stage table flash 0x111B42 |
| func 13e12e | os_far_call | **os_far_call** | confirmed by asm: push r5; push r4; rets = far indirect call to r5:r4 (20 callers). Not a CRC routine |
| func 13e134 | lib_read_far_u32 | **lib_read_far_u32** | confirmed by asm: exts r5; r10=[r4]; r11=[r4+2] = read far u32 |
| func 13992a | inj_start_sequence | **inj_start_sequence** | confirmed 0x13992A: start-phase per-cylinder injection sequence (inj_state 0x20..0x45, coolant curve 0x1DD8); the FD02.12 task-enable toggle is only its RPM-gated early exit |
| func 1389e6 | os_job2_128ms | **os_job2_128ms** | confirmed: 128 ms job list B entry (table 0x11070E); generic scheduler slot, not an immo-specific task |
| ram 00e15d | lam_o2_down | **lam_o2_down** | confirmed 0x13105C: ADC ch5 F98E via desc 0x5E5C -> E408 high byte = DOWNSTREAM/post-cat O2 (cat monitor 0x1333D2, filters 0x134096/0x1340C4, rear-trim); 0 when cal 0x340.0 alternate mode |
| ram 00e15f | lam_o2_up_diag | **lam_o2_up_raw** | 0x13105C: high byte of E40E = upstream O2 (ADC ch7 F98A, desc 0x5E4A) before the cal 0x340.0 correction; used for upstream range diagnostics (DTC 0x10) and the FD32.13 switch flag |
| ram 00e40e | lam_o2b_val | **lam_o2_up_raw_w** | 0x13105C: upstream O2 word from ADC ch7 F98A (desc 0x5E4A, copy of E366); E404/lam_o2_up derived from it |
| ram 00e26f | sens_map_obd | **sens_map_raw** | 0x13AF90/0x13AD82: unsubstituted MAP high byte from ADC desc 0x6094 (before fault substitution into sens_map E26C); used by MAP diag, OBD/RDLI MAP and TPS/VSS plausibility |
| ram 00e444 | crank_rpm_filt | **crank_rpm_filt** | confirmed 0x13215E: lerp(E444, crank_rpm E438, cal 0x173D) below RPM/32 cal 0x173C, else = E438; zeroed in 0x131FF0. Same word is echoed (hi/lo E445/E444) in KWP RDLI blocks |
| ram 00e16c | idle_rpm_error | **crank_accel** | 0x1322E8: signed crank acceleration = (t180 - t180_prev)*rpm, filtered (E44E) and scaled, clamped +/-127; read by idle 0x132414/0x1324EC, fuel_cut_logic. Not an idle rpm error |
| ram 00e16d | crank_sync_var1 | **idle_decel_persist** | 0x1322E8/0x1324EC: deceleration persistence counter (u8), incremented on FD36.8 accel threshold crossings, ramped by curve 0x177E, 0xFF above RPM/32 110 |
| ram 00e44a | idle_p_error | **idle_decel_airboost** | 0x132414: idle-air correction = E44E x curves(E16C 0x175F, coolant 0x1768, E16D 0x1771) when FD36.7 (decelerating); read by idle_air_command 0x12E2C0 |
| ram 00e44e | crank_accel_filt | **crank_accel_filt** | confirmed 0x1322E8: leaky filter of raw accel E44C (weight cal 0x175D) |
| ram 00f914 | ign_coil_a_test_on | **ign_respark_delay** | 0x1152FA/0x1158A6: shared coil A/B re-charge delay (CC = T1 + F914, pin on) used only when FD62.6; zeroed with FD62.6 by 0x12BDA8, no non-zero writer found (dormant multi-spark/test feature) |
| ram 00f916 | ign_coil_a_test_off | **ign_respark_dwell** | 0x1152FA/0x1158A6: shared coil A/B charge time added to CC1/CC2 before releasing pin (FD62.6 mode); zeroed by 0x12BDA8, no non-zero writer (dormant) |
| ram 00fd56 | idle_stepper_flags | **flags_fd56** | multi-subsystem flag word: bits0-5 supply/relay monitor (0x118EC8 vbat_params_4ms, 0x118E06), .7 reset req, .11 init done, .13/.14 idle-stepper move path/ref (CC19 ISR 0x11698C, 0x119034, 0x12CB7E, idle_actuator_cmd 0x12CED8), .15 critical section |
| ram 00fc68 | kline_fc68 | **kline_periodic_tx_timer** | boot 0x1E0C sets 0x0F with FD08.2/.1; app CC26 1 ms tick 0x11614C counts it down while FD08.2 and on expiry sends kwp_resp_ready|0x80 via S0TBUF (if FD08.1) and reloads 0x2D (45 ms) |
| ram 00e4d8 | kwp_resp_pending | **diag_capture_countdown** | down-counter: loaded from E4DC in 0x136C20, decremented per capture walk (0x13C6A0/0x13C6E8) and per RDBLI response (0x1228F2), zeroed by KWP 0x21 mode 5 (0x122D1E) and 0x136C94 (cal 0x33D.0); 0x136C20 waits for 0 |
| ram 00e634 | can_lamp_latch_a | **can_fault_age_bus** | 0x11BA92/0x11BB24/0x11BC6C: NVM-saved 6-bit CAN fault aging counter (event ' '), set to cal 0x2FCC, aged by 0x11BC6C (floor cal 0x2FCD, step 0x2FCE); E635/E636[5] are siblings; reported in KWP status block E089 (0x123F24). Not a lamp latch |
| ram 00f7a8 | can_lamp_pending | **can_tx_err_state** | 0x11BBCC: CAN transmit-error level 0 / 0x10 (counter F6A4 rising by cal 0x2FC8) / 0x20 (F6A4 reached flash limit 0x110891); 0x11BB34 clears it and decays F6A4; nonzero -> bit7 of KWP status E089 |
| ram 00e63b | can_net_req_bits1 | **can_node_lost_bits_a** | 0x12AB72: bit n set when network node counter E0D2.. reaches 0 or node state 'h' with supply ok (E0D0.6); selects frames in 0x11B6CE and status bytes in 0x123F24; cleared by 0x12A7FC(6) |
| ram 00e63c | can_net_req_bits2 | **can_node_lost_bits_b** | 0x12AB72: second node-lost latch byte (bit0 from E0D9); read by 0x11B76C and 0x123F24 |
| ram 00e0d0 | extmod_status_flags | **can_net_status_flags** | network status bits: .1 from F6A1.1 (0x12AD5C/0x12B066), .5 vehicle-speed message fault (0x12AD82), .6 supply-ok-for-network-monitoring (battery>cal 0x2764 after delay E0F4, 0x12AB72) |
| ram 00e35c | crank_run_state | **crank_run_state** | confirmed 0x1296FC/0x129642: engine run FSM 0 stopped, 0x10 cranking, 0x20, 0x30 running (RPM/32 > cal 0xBA5) |
| ram 00e58a | err_bad_param_cnt | **err_bad_param_cnt** | confirmed: incremented only in default/invalid-argument branches (0x12FF16, 0x12FF72, 0x129DC0, 0x128E2E, 0x12BAA0, pwr_state_machine) |
| ram 00e064 | load_adapt_state | **crank_start_timer** | 0x1296FC: loaded from cal 0xBAA on entering run state 0x10, cleared at stop/0x129642; nonzero inhibits baro learning (0x13AE66, 0x13AF90 baro write) |
| ram 00e438 | crank_rpm_word | **crank_rpm** | confirmed: engine speed in rpm (E43E>>3). The b26 'ign_altmode_timer' reading was a misinterpretation of an RPM < cal 0x28EA test in 0x12FE00 |
| ram 00f68e | ign_altmode_state | **can_tx_state_f68e** | 0x12FE00: state 0/1/2 from cal 0x33E.6, request E016 with RPM< cal 0x28EA, FD3E.8/.9; transmitted in CAN frame by 0x11B94A, cleared by CAN init 0x11A962/0x12A758/0x12B066. Physical meaning unresolved (not proven ignition) |
| ram 00f8ba | out_dash_pulse_ctr | **out_fuel_pulse_edge_cnt** | CC28 ISR 0x1163BC: counts P7.4 fuel-consumption output toggles; 0x12B298 differences it (E590). Not a VSS distance counter |
| ram 00e428 | load_map_ref | **load_pred_filt_fast** | 0x131E9E: lerp(E428, load_map_pred<<8, cal 0x16E4) (fast), E42A is the slow one; set equal on FD1E.14 |
| ram 00e151 | knk_noise_ref | **knk_diag_cnt_thresh** | knk_sensor_diag 0x12F738: curve 0x154A(RPM/32)+gain adj; the noise-event counter E152 must exceed it to clear FD2E.7 |
| ram 00e06b | knk_diag_acc | **knk_diag_timer0** | 0x12F738/0x12ED84: one of the E06B..E06E knock-sensor-diag delay timers reloaded with cal 0x1547, tested for 0 |
| ram 00e12b | knk_retard_limp | **knk_retard_adapt_max** | 0x12F292/0x12ED84: max of adaptive per-cylinder knock retards E7F4..E7F7; used by fuel_fullload_detect, lam_calc_ol_target, lam_fullload_delay (component protection) |
| ram 00e1f8 | pwr_hold_refcount | **pwr_hold_refcount** | confirmed 0x12FF16 (args 2/3 inc/dec) and pwr_state_machine 0x128BAA (stay powered while nonzero) |
| ram 00e059 | pwr_shutdown_hold | **pwr_afterrun_timer** | pwr_state_machine 0x128BAA/0x128ADA: loaded with cal 0x346 at key-off if engine was running; nonzero -> FD1E.6 after-run; fuel_calc_enrich 0x13AA00 tests it vs cal 0x346-0x206B (hot-restart enrichment). Decrementer not in direct xrefs (block timer) |
| ram 00e014 | boot_ram_routine_entry | **lam_heater2_diag_delay** | OVERLAY: application = heater-2 diag delay (lam_heater_control 0x1315AC, set to cal 0x16A9, DTC 0x2B when 0); boot = entry of tester-downloaded RAM routine (0x13E8 jmps 0xE014) |
| ram 00e155 | lam_cl_delay2 | **lam_bias_hold_timer** | lam_on_switch 0x13094C: set to cal 0x1577 at each switch, decremented in 0x1304AE; while nonzero the switch bias E3EC is not applied |
| ram 00e157 | lam_mean_rate | **lam_mean_rate** | confirmed: weight of lam_factor_mean update (0x1304AE); preset cal 0x1562 at CL start/no-switch, decremented per switch |
| ram 00e15a | lam_flag_e15a | **lam_test_step** | lam_forced_excursion 0x130BC4: excursion step = curve(RPM)*curve(load)>>8 |
| ram 00e3de | lam_factor_mean_hold | **lam_factor_switch_mean** | lam_on_switch 0x13094C: (lam_factor at lean switch E3E6 + at rich switch E3E8)/2; copied to lam_factor_mean in 0x1304AE when FD40.5 |
| ram 00e3ee | lam_mean_corr_b | **lam_excursion_accum** | lam_forced_excursion 0x130BC4: accumulated forced-excursion offset; subtracted in mean update 0x1304AE |
| ram 00e3f8 | lam_rear_delay | **lam_rear_delay** | confirmed: loaded from coolant curve 0x2862 (0x12FD5A), decremented while running (0x12FCEC); rear trim 0x12FD02, catmon 0x133CD6 and lam_test_enable wait for 0 |
| ram 00e476 | lam_factor_mean_limp | **diag_catmon_lam_mean_snap** | 0x1333D2: snapshot of E48A at catmon entry (state 0x20); restored into lam_factor_mean by 0x1304AE when FD30.8 |
| ram 00e1dc | fuel_corr_e352_hold | **diag_mon_e_fuel_target** | 0x136A60: curve 0x1B2D over index E1DD (E484 scaled by cal 0x1B25/0x1B2C); substituted into E0CB by fuel_corr_e352 0x129418 while monitor-E FD44.7; compared with enrichment for FD44.9 |
| ram 00e1fe | lamp_fault_active_code | **diag_mon_sched_done** | 0x138464/0x13856E (via 0x111F46 by cal 0x33D): monitor code confirmed finished (1 catmon FD38.14&E03B, 2,3,4,5,10,11), 0xFF = none; compared in 0x136BC8. No lamp output touched |
| ram 00e1ff | lamp_fault_scan_idx | **diag_mon_sched_sel** | 0x1384DE..: currently selected intrusive monitor id from FD48.8/.9, FD38.12-15, FD16.10 priority chain |
| ram 00e22e | idle_up_e22e | **idle_up_thermal** | 0x138F5A: idle-target raise = curve 0x1D41(coolant) while thermal-model flag FD4A.2; max-input of idle_target_rpm 0x12E35A |
| ram 00e1f1 | idle_up_e1f1 | **idle_up_p28_input** | 0x13749E: idle-target raise loaded from cal 0x1CAA/0x1CAB while debounced input P2.8 (gated by coolant cal 0x1CB7) is active, stepped down by cal 0x1CAC every 0x1CAE after; read by idle_target_rpm, idle_actuator_cmd, idle_adaptation |
| ram 00e1f2 | ign_idle_adv_sub | **idle_p28_load_comp** | 0x13749E: ramped compensation level toward coolant curve 0x1CB8 target (E1F5) for the P2.8 load; subtracted in ign_idle_advance_calc 0x12E5DC, used by idle_actuator_cmd/idle_adaptation |
| ram 00e27f | idle_up_e27f | **idle_up_batt** | 0x13B802: curve 0x228E over slow battery-adaptation state E6C2 (0x13B6CC); max-input of idle_target_rpm |
| ram 00f7a4 | can_tps_lo_thr | **can_tps_lo_thr** | confirmed: cal 0x2F1A>>6 set in load_map_init, used only by 0x11B7D4 as lower raw-TPS validity limit for the CAN TPS byte F68A (0xFE invalid) |
| ram 00f7a6 | can_tps_hi_thr | **can_tps_hi_thr** | confirmed: cal 0x2F1C>>6, upper raw-TPS validity limit in 0x11B7D4 |
| ram 00fd6a | out_dash_flags | **flags_fd6a** | multi-subsystem flags: .0/.2/.6/.8 crank sync (0x1136E8, 0x113138, 0x131FF0 rpm substitute), .3-.7 priming (0x138AB8/0x138B36, .7 inhibits prime), .9 0x12FFE8, .11 CC28 pulse mode, .12-.14 CC28 gauge source (0x1163BC, 0x13DB60) |
| ram 00fd1e | sys_mode_fd1e | **flags_fd1e** | system/engine state flags: .0/.1/.4 output-stage diag (0x1287A8/0x1286F2), .5 RID 0xA1, .6 after-run (pwr_state_machine), .12 running/rpm valid, .13/.14 cranking (0x1296FC), others set across 0x128xxx/0x129xxx |
| ram 00fd16 | immo_comm_flags | **flags_fd16** | shared flags: .0-.2 immobiliser init (0x121E62, not analysed here), .3-.9/.14 KWP comm/actuator/session (0x1228xx-0x124476, .9 StopCommunication), .10-.15 crank phase test (0x1250A6), .4 cleared by 0x1287A8 |
| ram 00fdc6 | inj_prime_disable_mask | **inj_diag_cut_mask** | bits0-3 per-injector cut request set/cleared by KWP RoutineControl RID 0xA0 (0x123A9C/0x123B4E, cleared 0x1228B0); OR-ed into FDC8 cut bits in injector ISRs 0x114136.. and 0x114DC6 |
| ram 00e0c1 | dtc_scan_phase | **out_stage_scan_end** | 0x1287A8: end index of output-stage records processed this pass (7/0x0E/0x16 of 22, flash table 0x111B42) |
| ram 00e0c2 | dtc_scan_idx | **out_stage_scan_idx** | 0x1287A8: current output-stage record index |
| ram 00f754 | out_fault_debounce_cnt | **ign_diag_enable_delay** | 0x117DDC: 32-tick delay before FD62.5 (coil diag enable) once synced and supply stable |
| ram 00f8f6 | ign_diag_f8f6 | **key_volt_hist_hi** | CC26 0x11614C: 32-bit (F8F6/F8F8) shift history, 1 ms per bit, of ignition-key ADC ch13 > 0xD4; 0xFFFF = 16 ms stable; used by 0x117DDC and coil diag 0x115B18 |
| cal 002912 | dtc_code_table | **dtc_code_table** | confirmed: words P0105,P0120,P0115,P0110,P0325,P0500,P0335... indexed id*2 by 0x1350CE. The 0x2908/0x290A/0x2910 curve descriptors before it belong to catmon 0x133DEE |
| cal 001b42 | fuel_start_cond_rpm_lo | **fuel_start_cond_rpm_lo** | confirmed: read by 0x136F84. The output-stage descriptor table is in PROGRAM flash 0x111B42 (near 0x5B42 via DPP1), not cal 0x1B42 |
| cal 000339 | crank_phase_opts | **cfg_opt_0339** | option byte (=0xB8): bit0 immobiliser init 0x121E62 (not analysed); bits1,2,3,4,6,7 crank phase test 0x1250A6; bit5 overrun/dashpot eval 0x12C434 |
| cal 00033d | inj_seq_opts | **cfg_opt_033d** | option byte (=0x02): bit0/bit1 select monitor-scheduler variant via far table 0x111F3E/0x111F46 in 0x136AD2 (bit1 also 0x136B9E); bit0 selects capture list in 0x13C6A0/0x13C6E8 and 0x136C94 |
| cal 00033f | out_p85_option | **cfg_opt_033f** | option byte (=0x00): bit4 comm mode 0x12AF7C + task6/task9 alt path; bit5 P8.5 = O2 heater-2 output (0x129694, 0x129D4A, 0x12FDB6, 0x1315AC, 0x13156A); bit6 network presence eval 0x12ACB4; bit7 thermal model 0x138F5A |
| cal 000340 | dwell_opts | **cfg_opt_0340** | option byte (=0x02): bit0 O2 input mode (lam_read_sensors 0x13105C), bit1 IAT curve (0x138BF4), bit2 2D dwell maps (0x12BDF4), bit4/5 A/C request/network (0x120290, 0x1200A8), bit7 priming (0x1392EE); mirrored by 0x125B14 |
| cal 000350 | ign_final_mode_opts | **cfg_opt_0350** | option byte (=0x00): bit0 purge fixed duty (0x1263AA), bit1 anti-jerk/transient (0x128F94, 0x129150), bits2-4 ign_final_advance 0x12B8B4, bit5 idle_actuator_cmd, bit6 inj_calc_cyl_pulses, bit7 inj_calc_eoi_angle |
| cal 000346 | pwr_mod_param_0346 | **pwr_afterrun_time** | =45: preset of after-run timer E059 at key-off (0x128BAA/0x128ADA); also reference in hot-restart test fuel_calc_enrich 0x13AA00 |
| cal 002758 | ign_coil_diag_thresh_cal | **ign_coil_diag_thresh_cal** | confirmed: 4 words copied to F918..F91E by 0x117E2C/0x12A182, read only by coil-diag trap 0x115B18 (not knock) |
| cal 002fc7 | can_cal_lamp_decay | **can_tx_err_decay** | 0x11BB34: decrement step of CAN tx-error counter F6A4 |
| cal 002fcc | can_cal_lamp_latch | **can_fault_age_init** | 0x11BA92: value loaded into NVM CAN fault aging counters E634..E63A on a fault event |
| cal 0017e1 | diag_catmon_o2_mid_thr | **diag_catmon_o2_mid_thr** | confirmed 0x1333D2: compared with filtered downstream O2 E488 hi and lam_o2_down to set catmon direction |

Not changed on purpose: immobiliser-related entries (e009, e299, e5e2, e60b, e620, e626, e797, cal 300d, cal 0341, func 13cc5e)
and immobiliser-adjacent items whose disambiguation needs immo work: ram e680 (0xF0/0x0F latch set by CAN 'T' frame
handler 0x12AE62, which also writes immo EEPROM; winner `extmod_present_state` is probably misleading), func 137ce8.

All remaining clashes in `conflicts.txt` are synonyms (same meaning seen from different callers) and keep the
higher-confidence / first name.
