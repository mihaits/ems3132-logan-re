# EMS3132 E2 — symbol index

Generated from `re/names/merged.tsv` (merge of `re/names/*.json` by `re/tools/merge_names.py`). Applied to the Ghidra project with `ApplyNames.java`. Confidence and source subsystem are in brackets. Clashes between subsystems: `re/names/conflicts.txt`.

## Functions

| Address | Name | Description |
| --- | --- | --- |
| 0x00046C | `kwp_send_neg_resp` | [high/diag_comm_boot] negative response: fc1d=0x7F, fc1f=NRC(param); fc5c=3 (response ready) |
| 0x000652 | `boot_send_response` | [med/diag_comm_boot] builds/queues the K-line response frame; re-checks cal 0x7FF2 and can exit to app via far_call_trampoline |
| 0x0006CC | `crc16_ccitt` | [high/diag_comm_boot] CRC-16 poly 0x8408 (reflected CCITT), init 0xFFFF, over download buffer 0x108000+(addr&0x3FFF); K-line block checksum |
| 0x00089C | `kwp_rw_param` | [low/diag_comm_boot] boot command handler for keys 0xF0..0xFF (parameter/EEPROM-page read-write) |
| 0x0009B0 | `kwp_handler_9b0` | [low/diag_comm_boot] boot command handler (keys 0x19A..0x19C) |
| 0x000B02 | `kwp_security_access` | [high/diag_comm_boot] service 0x27 (pos resp 0x67): subfn 0x81 requestSeed (seed via FUN_13f2/FUN_1476), subfn 0xFD sendKey (key via kwp_key_algo); grants programming -> enters boot_main_loop, fc19=0x20 |
| 0x000BF8 | `kwp_handler_bf8` | [low/diag_comm_boot] boot command handler (keys 0xFD / 0x0A00) |
| 0x000CD4 | `kwp_handler_cd4` | [low/diag_comm_boot] boot command handler (key 0x82) |
| 0x000D6A | `kwp_handler_d6a` | [low/diag_comm_boot] boot command handler (key 0x1FA) |
| 0x000E06 | `kwp_checksum_routine` | [high/diag_comm_boot] RoutineControl checksum (pos resp 0x71): verify 'MT' sig at 0xE012, crc16_a001(init=*0xE012) over [*0xE004 .. len=*0xE008-*0xE004+1], compare to *0xE000; mismatch NRC 0x22, bad sig NRC 0x40 |
| 0x000EDA | `kwp_transfer_data` | [med/diag_comm_boot] download/transferData handler: writes payload to 0x108000 region, block CRC via crc16_ccitt |
| 0x000FCA | `kwp_handler_fca` | [low/diag_comm_boot] boot command handler (key 0x88) |
| 0x0010CA | `kwp_handler_10ca` | [low/diag_comm_boot] boot command handler (key 0x0A00) |
| 0x00115C | `kwp_handler_115c` | [low/diag_comm_boot] boot command handler (key 0x0A00); references AM29F200 flash program/erase |
| 0x001258 | `kwp_handler_1258` | [low/diag_comm_boot] boot command handler (key 0x0600) |
| 0x0013F2 | `kwp_get_seed` | [low/diag_comm_boot] produces the 4-byte security-access seed (source constant/timer-derived; buffer 0x13F6) |
| 0x001476 | `kwp_seed_helper` | [low/diag_comm_boot] seed path helper (requestSeed branch, arg 0x3F3F) |
| 0x001714 | `kwp_key_algo` | [med/diag_comm_boot] seed->key: normalize seed, pick transform (seed_hi%3) among FUN_194c/1900/18b4, then dual crc16_a001(init 0xFFFF,6B buf from FUN_33f0), XOR -> 4-byte key in fcc6/fcc8/fcca/fccc |
| 0x0018B4 | `kwp_key_xform2` | [low/diag_comm_boot] key transform variant 2 (seed%3==2) |
| 0x001900 | `kwp_key_xform1` | [low/diag_comm_boot] key transform variant 1 (seed%3==1) |
| 0x00194C | `kwp_key_xform0` | [low/diag_comm_boot] key transform variant 0 (seed%3==0) |
| 0x0019C2 | `boot_decide` | [high/diag_comm_boot] if boot_check_programmed()==0 set fc19=0x10 and far-jump to app (ptr@0x110416=0x118576), else fc19=0x30 and run boot_main_loop |
| 0x0019F4 | `boot_reset_entry` | [high/diag_comm_boot] C167 reset vector: stack/RAM/watchdog self-test then boot_decide |
| 0x001D78 | `kline_io_setup` | [low/diag_comm_boot] K-line / ASC0 port direction setup for init |
| 0x001DA6 | `kline_io_setup2` | [low/diag_comm_boot] second K-line port/baud setup helper |
| 0x001DF2 | `kline_init_tick` | [med/diag_comm_boot] drives kline_init_sm on the slow timer |
| 0x001E0C | `kline_init_sm` | [high/diag_comm_boot] K-line 5-baud slow-init / baud detection state machine (state fc5d); samples P3.7, detects keybytes 0x7A/0xFA/0x33, sets S0BG baud and P2/P3 timing |
| 0x002810 | `tp_state_machine` | [med/diag_comm_boot] boot transport-protocol/block-download state machine (flags fc78); per-block CRC via crc16_a001_byte over fc7a/fc7c/fc7e; block counters fc84/86/88/8a |
| 0x002BD2 | `crc16_a001` | [high/diag_comm_boot] CRC-16 poly 0xA001 reflected, crc16_a001(init,ptr,len); =CRC-16/ARC (init0) or /MODBUS (init 0xFFFF) |
| 0x002C22 | `crc16_a001_byte` | [high/diag_comm_boot] feed one byte into a CRC-16 accumulator (poly 0xA001, reflected) stored at 0x108000+(addr&0x3FFF) |
| 0x002C54 | `boot_check_programmed` | [high/diag_comm_boot] reads cal 0x7FF2: <0xF0 ->0xFF(boot), ==0xFF ->1(boot), 0xF0..0xFE ->0(run app) |
| 0x00323E | `boot_main_loop` | [high/diag_comm_boot] boot/reprogramming loop: inits ASC0+timers, polls S0RIC/S0TIC -> asc0 rx/tx, runs kline_init and tp_state_machine, kicks watchdog |
| 0x003384 | `boot_asc0_init` | [med/diag_comm_boot] ASC0/port setup helper for boot_main_loop |
| 0x003396 | `boot_tick_helper` | [low/diag_comm_boot] periodic helper (P6 toggle / LED) called from boot loop |
| 0x0033DC | `far_call_trampoline` | [high/diag_comm_boot] push r5; push r4; rets -- far jump/call to seg:off held in r4(off)/r5(seg) |
| 0x0033E2 | `load_far_ptr` | [high/diag_comm_boot] reads a 4-byte far pointer (r10=off,r11=seg) from address in r4 |
| 0x0033F0 | `kwp_key_buf6` | [low/diag_comm_boot] builds the 6-byte buffer fed to crc16_a001 in kwp_key_algo |
| 0x003406 | `asc0_rx_isr` | [high/diag_comm_boot] ASC0 receive ISR (also polled from boot loop): clears S0RIC, dispatches via rx-handler table 0x3BA[fc66], 7 states |
| 0x003474 | `asc0_rx_hdr` | [med/diag_comm_boot] rx state 5: parses KWP2000 format byte (&0xC0) + length (&0x3F), tester addr 0xF1; sets fc66/fc5c |
| 0x003504 | `asc0_rx_data` | [med/diag_comm_boot] rx state 6: stores received bytes to download buffer 0x108000+(addr&0x3FFF); block/echo handling; timeouts |
| 0x0035AA | `asc0_tx_isr` | [high/diag_comm_boot] ASC0 transmit ISR (also polled): clears S0TIC, dispatches via tx-handler table 0x3C8[fc67], 8 states |
| 0x113000 | `isr_cc24_tooth_scheduler` | [high/crank_isr] CC24 vs T7 per-tooth scheduler: runs {tooth,check,action} table entries (0x1104F4/0x110504) |
| 0x1130CA | `sync_start_timers` | [med/crank_isr] pre-sync: start T5/T4 |
| 0x1130D4 | `sync_first_tooth` | [high/crank_isr] first tooth period plausibility (0x1E..0x208D) |
| 0x113138 | `sync_check_teeth` | [high/crank_isr] 8 consecutive teeth with ratio 0.5-2.0 vs predicted T^2/Tprev |
| 0x1131EE | `sync_gap_search` | [high/crank_isr] missing-tooth detection: ratio 2.5-3.5 x predicted, <=100 ms |
| 0x11334E | `sync_gap_verify` | [high/crank_isr] tooth 1/61: gap >= 2x period and ratio <= cal 0x2F64, else shut down |
| 0x1133DE | `sync_gap_arm` | [high/crank_isr] tooth 56/116: arm T6 = 1.5 x period |
| 0x113414 | `sync_gap_arm2` | [high/crank_isr] tooth 57/117: re-arm T6 |
| 0x11347C | `sync_gap_enter` | [high/crank_isr] tooth 58/118: stop T0/T7, CC15 to fast-ext-int mode, gap mode |
| 0x1134FE | `sync_gap_exit` | [high/crank_isr] tooth 60: CC15 capture + T0/T7 back on, CC15 via PEC |
| 0x11351C | `sync_cycle_wrap` | [high/crank_isr] tooth 120: check T0==T7, reset counters and table pointer |
| 0x113578 | `sync_reset_start_counters` | [med/crank_isr] pre-sync: clear start counters, trap 0x7D injection init |
| 0x1135A6 | `sync_gained` | [med/crank_isr] on sync: phase choice (no-cam logic cal 0x25F/0x260), traps 0x63/0x7E, phase-agree counters |
| 0x1136E8 | `crank_segment_180` | [high/crank_isr] teeth 15/45/75/105: 180 deg time 0xF9D6/8, cylinder counters F773/F774/F777, CC15 PEC/ISR switch, stall |
| 0x11396C | `crank_map_sample_filter_hist` | [med/crank_isr] MAP sample filter + history 0xF76B..F76F |
| 0x113A0A | `crank_map_sample_filter` | [med/crank_isr] filter crank-synchronous MAP sample 0xF910 into 0xF9A4 |
| 0x113A6E | `crank_tooth_act_task12_a` | [med/os] crank tooth handler: activates task bit12 (teeth 26/86) |
| 0x113AE6 | `crank_seg30_irq_enable` | [med/crank_isr] 30 deg segment time; re-enable CC0/1/2/11-14/25 IE |
| 0x113B6C | `crank_adc_trigger_seg` | [med/crank_isr] trigger synchronous ADC (MAP) sample + 30 deg segment time |
| 0x113BC8 | `crank_seg30_time_ce` | [med/crank_isr] 30 deg segment time 0xF9CE |
| 0x113C0E | `crank_adc_trigger_seg_d0` | [med/crank_isr] ADC sample trigger + segment time 0xF9D0 |
| 0x113C6A | `crank_seg30_time_d2` | [med/crank_isr] 30 deg segment time 0xF9D2 |
| 0x113CB0 | `crank_seg30_time_gap` | [med/crank_isr] segment time across gap (x2/x3) |
| 0x113D0E | `crank_cycle_start` | [med/crank_isr] tooth 1/61: segment time 0xF9C4, may trap 0x7E, sets FD68.15 |
| 0x113D8C | `crank_adc_trigger_gap` | [med/crank_isr] tooth 5: ADC trigger + gap-compensated segment time |
| 0x113E02 | `crank_tooth_act_task12_b` | [med/os] crank tooth handler: activates task bit12 (teeth 56/116) |
| 0x113EC6 | `isr_cc17_phase_capture` | [med/crank_isr] CC17/P8.1 phase input: angle 0xF9E2 in degrees |
| 0x113F5E | `isr_t6_gap_tooth` | [high/crank_isr] T6: inserts missing teeth into T0/T7 and checks edge count in gap |
| 0x113FE6 | `isr_t5_stall_watchdog` | [high/crank_isr] T5 overflow: 0xF9F2 extension; stop engine if T7 unchanged for 2 (synced) or 6 overflows |
| 0x114058 | `isr_cc15_crank_tooth` | [high/crank_isr] CC15 crank tooth ISR (<500 rpm or gap mode): T4 reload, stall check, gap edge stamp |
| 0x1140C0 | `isr_trap5f_sync_reset` | [high/crank_isr] trap 0x5F: reset tooth table pointer to pre-sync list 0x1104F4 |
| 0x1140D2 | `adc_isr_inject_done` | [high/os] ADEINT: ADC channel-injection complete, request mask 0xF99E, descriptors 0x110600 |
| 0x114136 | `isr_cc13_inj0` | [high/crank_isr] injector k0 CC13/P2.13: start on T0 tooth, end T1+PW |
| 0x114238 | `isr_cc14_inj1` | [high/crank_isr] injector k1 CC14/P2.14 |
| 0x11433A | `isr_cc11_inj2` | [high/crank_isr] injector k2 CC11/P2.11 |
| 0x11443C | `isr_cc12_inj3` | [high/crank_isr] injector k3 CC12/P2.12 |
| 0x11453E | `isr_cc25_inj_scheduler` | [high/crank_isr] CC25/T7 per-cylinder injection start scheduler (state list 0x110608) |
| 0x1145A8 | `out_inj_sched_0` | [med/crank_isr] schedule injector k0 start tooth, ref teeth F765/F766 |
| 0x1146C0 | `out_inj_sched_1` | [med/crank_isr] schedule next injector start |
| 0x1147D8 | `out_inj_sched_2` | [med/crank_isr] schedule next injector start |
| 0x1148F0 | `out_inj_sched_3` | [med/crank_isr] schedule next injector start |
| 0x114A0C | `isr_xp2_inj_update` | [med/crank_isr] XP2 (sw-triggered): apply new PW/start to in-flight injections |
| 0x114CEA | `isr_xp1_inj_prime` | [med/crank_isr] XP1 every 4 ms: simultaneous start/prime pulse (0xF960) state list 0x110612 |
| 0x114E3E | `isr_trap7d_inj_init` | [high/crank_isr] trap 0x7D: all injector pins idle high, T0 mode, clear state |
| 0x114E86 | `isr_cc1_ign_coil_a` | [high/crank_isr] CC1/P2.1 ignition coil A (cyl 1/4) dwell/spark state machine |
| 0x114FFA | `out_ign_a_dwell_start` | [high/crank_isr] coil A: schedule dwell start = spark time - dwell (F934) |
| 0x1150DA | `out_ign_a_spark_sched` | [high/crank_isr] coil A: arm CC8 dwell guard, schedule spark (time or re-anchor tooth) |
| 0x115404 | `out_ign_a_test_pulse` | [med/crank_isr] coil A actuator-test 3.5 ms pulse |
| 0x115432 | `isr_cc2_ign_coil_b` | [high/crank_isr] CC2/P2.2 ignition coil B (cyl 2/3) dwell/spark state machine |
| 0x1159B0 | `out_ign_b_test_pulse` | [med/crank_isr] coil B actuator-test pulse |
| 0x1159DE | `isr_trap7e_ign_sync_init` | [med/crank_isr] trap 0x7E: put CC1/CC2 in angle mode, phase-adjust by 60 teeth |
| 0x115A70 | `isr_cc8_dwell_limit` | [high/crank_isr] CC8: forced spark coil A/B on dwell overrun |
| 0x115AC4 | `isr_cc9_dwell_limit` | [med/crank_isr] CC9: forced spark on dwell overrun (second guard) |
| 0x115B18 | `isr_trap7f_ign_coil_diag` | [low/crank_isr] trap 0x7F from 1 ms tick: coil state/dwell timing diagnosis |
| 0x1160AE | `knk_ssc_send_frame` | [high/ignition] SSC transfer of F727..F72B to knock chip, CS P6.3 |
| 0x11614C | `isr_cc26_tick_1ms` | [high/crank_isr] CC26 1 ms tick (ms counter 0xFC96), raises XP1/trap 0x7F |
| 0x1163B0 | `isr_t1_overflow` | [high/crank_isr] T1 overflow counter 0xF8D4 |
| 0x1163B6 | `isr_t8_overflow` | [high/crank_isr] T8 overflow counter 0xF8D6 |
| 0x1163BC | `isr_cc28_dash_output` | [med/crank_isr] CC28/P7.4: fuel-pulse train or PWM (temp gauge?) dashboard output |
| 0x1164EC | `isr_cc0_knock_window` | [med/crank_isr] CC0/P2.0 knock integration window per 180 deg; sends knock IC SPI config |
| 0x116812 | `isr_trap63_knock_init` | [med/crank_isr] trap 0x63: initialise knock window at sync |
| 0x11686A | `isr_cc6_speed_capture` | [med/crank_isr] CC6/P2.6: 8-edge period 0xF8B2 vs engine period 0xF8B4 (vehicle speed?) |
| 0x11692A | `os_trap48_cc19_init` | [low/os] trap 0x48: bank 0xFAB6 init (0xE786..), arm CC19 |
| 0x11698C | `idle_stepper_isr_cc19` | [high/sensors_idle_ac] stepper step ISR, position E786 (0..204), phase table prog 0x44F0 via SSC |
| 0x116C6A | `isr_cc4_freq_capture` | [med/crank_isr] CC4/P2.4 period capture into ring 0xF89E, period 0xF8AE |
| 0x116CA4 | `isr_cc30_freq_capture` | [med/crank_isr] CC30/P7.6 same as CC4 (variant pin) |
| 0x116CDE | `isr_cc20_freq_capture` | [med/crank_isr] CC20/P8.4 same as CC4 (variant pin) |
| 0x116D18 | `immo_line_sample_isr` | [high/nvm_immo] CC27 ISR; samples immo line P2.10 into shift register f89c, self-reloads for fixed interval |
| 0x116D42 | `os_trap60_cc22_seq_start` | [med/os] trap 0x60: preload bank 0xFAE0 r0=0x464E, arm CC22 sequencer |
| 0x116D60 | `os_trap62_spi_diag_debounce` | [low/os] trap 0x62: debounce SPI driver status bits 0xF8E0 -> 0xF8E2 |
| 0x116E82 | `isr_cc22_out_sequencer` | [low/crank_isr] CC22 pointer-sequenced output (list 0x11064E) |
| 0x11778C | `isr_cc7_pwm_capture` | [low/crank_isr] CC7/P2.7 both-edge capture, high/low times 0xF898/0xF89A |
| 0x1177FC | `isr_xp0_can` | [med/crank_isr] on-chip CAN interrupt |
| 0x1178D0 | `isr_pwm_dispatch` | [med/crank_isr] PWM module interrupt dispatcher (table 0x11069E) |
| 0x11795E | `hw_init_adc_pec` | [high/os] ADC auto-scan ch15..0 via PEC0 into 0xF97A.. (ch n at 0xF998-2n), ADCON=0x2AF |
| 0x117980 | `os_stub` | [high/os] empty function |
| 0x117984 | `adc_read_map` | [high/fuel] read MAP A/D F986 (x3) with history |
| 0x1179CC | `adc_read_map_init` | [high/fuel] read MAP A/D F986 (x3), F76D = adc/4 |
| 0x117A1E | `crank_init` | [high/crank_isr] CAPCOM/GPT/PEC setup for crank processing |
| 0x117AF2 | `crank_stop` | [high/crank_isr] disable crank interrupts/timers, mark stopped |
| 0x117C98 | `hw_spi_out_build` | [med/os] builds SPI low-side-driver command bytes 0xF740..0xF747 from 16-bit output mask |
| 0x117D78 | `hw_ign_outputs_init` | [med/os] P2.1/P2.2 (CC1/CC2) outputs low, CC8/CC9 int off (ignition coils?) |
| 0x117DD0 | `init_supply_debounce` | [low/os] 0xF754=32, clear FD62.5 |
| 0x117E4E | `hw_ign_outputs_off` | [low/os] ign outputs off (0x117D78) + driver error counters 0xE63E/0xE640 |
| 0x117E9A | `init_adc_minmax` | [low/os] 0xF958/0xF95A=0x3FF |
| 0x117EB0 | `hw_outputs_off_cc11_14` | [med/os] CC11..CC14 (P2.11-14, injectors?) forced inactive; CC25, XP1IC/XP2IC sw-int setup |
| 0x117F58 | `io_debounce_p2_inputs` | [med/os] debounced P2 inputs (mask 0x3A8) -> 0xFDB6 |
| 0x117FC0 | `init_wait_supply` | [med/os] wait <=150 ms (srvwdt) until A/D ch8 (0xF988) >= 0xD5 |
| 0x117FE6 | `hw_init_ports` | [med/os] port P3/P4/P6/P7/P8 data/dir/open-drain init + SPI output image 0xFDB4=0x800 |
| 0x11803A | `hw_init_ssc` | [high/os] SSC (SPI) master init SSCCON=0x4610, P3.13/P3.9 outputs, SSC int levels |
| 0x118058 | `hw_init_capcom_timers` | [high/os] T1/T8 reset+start, TxI=3 (4us), T1IC/T8IC ILVL13; T1=system time base |
| 0x11807E | `os_tick_wdt` | [high/os] WDTCON=0xF101 (30.7 ms), srvwdt, activate task bit 9 |
| 0x118090 | `os_alarm_100ms` | [high/os] alarm 0: activate task bit1, reload 25 ticks (100 ms) |
| 0x1180A2 | `os_presc_8ms` | [high/os] activate task bit7 every 8 ms |
| 0x1180AC | `os_alarm_16ms` | [high/os] activate task bit6, reload 2 (16 ms) |
| 0x1180BC | `os_alarm_32ms` | [high/os] activate bits 5,4 + post job0 (queue B), 32 ms |
| 0x1180FE | `os_alarm_64ms` | [high/os] activate bit3 + post job1 (queue B), 64 ms |
| 0x118138 | `os_presc_128ms` | [high/os] post job2 (queue B) every 128 ms |
| 0x118164 | `os_alarm_256ms` | [high/os] post job3 (B) + job5 (C) every 256 ms |
| 0x1181C0 | `os_alarm_512ms` | [high/os] post job6 (C) every 512 ms |
| 0x1181F2 | `os_presc_1s` | [high/os] post job7 (C) every 1 s |
| 0x11821E | `os_alarm_4s` | [high/os] post job8 (C) every 4 s |
| 0x118250 | `os_init_alarms` | [high/os] enable all tasks (FD02=0xFFFF), initial alarm counters (load spreading) |
| 0x118280 | `os_stub2` | [high/os] empty |
| 0x118282 | `os_idle_hook` | [high/os] empty idle hook |
| 0x118284 | `os_init_prescalers` | [high/os] tick prescalers 0xF706=2, 0xF707=33, 0xF708=250 |
| 0x11829C | `os_tick` | [high/os] 4 ms tick: WDT service, task bit9, alarm/prescaler processing |
| 0x1182A8 | `os_tick_alarms` | [high/os] alarm counter levels 0..3 (body of os_tick) |
| 0x1183DA | `os_post_job_a` | [high/os] post job id r12 to queue A (1 slot) |
| 0x118406 | `os_post_job_b` | [high/os] post job id r12 to queue B (8 slots) |
| 0x118432 | `os_post_job_c` | [high/os] post job id r12 to queue C (8 slots) |
| 0x11845E | `os_scheduler_loop` | [high/os] idle loop: tick -> priority tasks (PRIOR on FD00) -> job queues A/B/C -> boot bg service |
| 0x11846E | `os_dispatch` | [high/os] dispatch part of scheduler loop (continuation of 0x11845E) |
| 0x118576 | `init_main` | [high/os] application init: HW drivers, NV restore, alarms, then scheduler loop |
| 0x118624 | `hw_outputs_safe_state` | [med/os] all outputs off/safe (called by boot before reprogramming, table 0x110472) |
| 0x118698 | `hw_outputs_off_powerdown` | [med/os] outputs off with WDT 82 ms (power down) |
| 0x118778 | `hw_init_spi_inputs` | [low/os] SPI diag state init, trap 0x60 (CC22 sequencer) |
| 0x118B0C | `hw_spi_diag_reset` | [low/os] clears SPI driver diagnostic RAM 0xF8DA..0xF8EC and sends output image |
| 0x118B4C | `hw_init_pwm0` | [med/os] PWM channel 0 on P7.0 init |
| 0x118B70 | `hw_pwm0_off` | [med/os] stop PWM0, P7.0 high, PWMIC IE off |
| 0x118B82 | `hw_init_cc28_output` | [med/os] P7.4 CC28 compare mode 2 on T8, CC28IC IE |
| 0x118BB4 | `hw_init_cc0_output` | [med/os] P2.0 CC0 output init (IE off) |
| 0x118BCA | `hw_cc0_output_off` | [med/os] CC0 int off, mode 0, P2.0 low |
| 0x118BD4 | `knk_window_to_ticks` | [high/ignition] F8B6/F8B8 = deg*16/6 window start/end |
| 0x118C04 | `init_probe_cc15_input` | [low/os] measures CC15/P2.15 edge period at start, sets FD06.10 |
| 0x118CD4 | `hw_init_ssc_cs` | [med/os] P6.5 SPI chip-select output, kicks SSC TX interrupt |
| 0x118E06 | `init_vbat_params` | [low/os] copies cal 0x2F6E..0x2F8E, filtered supply 0xF87A, trap 0x48 |
| 0x118EC8 | `vbat_params_4ms` | [low/os] 4 ms: filters supply voltage 0xF87A, selects cal params into 0xF882..0xF886 |
| 0x119034 | `idle_stepper_position` | [med/sensors_idle_ac] stepper target F6D8 from F874, reference/park states F878 |
| 0x1191FA | `hw_init_cc6_capture` | [high/os] P2.6 capture rising edge (T1), CC6IC=0x54 |
| 0x1192B0 | `nvm_restore_all` | [high/nvm_immo] read newest EEPROM snapshot, verify footer/CRC, copy descriptor blocks back to RAM |
| 0x1197E0 | `nvm_save_all` | [high/nvm_immo] build a new snapshot (counter+blocks+complement footer) and program it to next blank sub-page |
| 0x119BAC | `eep_write_word` | [med/nvm_immo] write one 16-bit record into active snapshot (bounds-checked, used by immo); needs 0x65ACF05A unlock |
| 0x119C28 | `eep_find_newest` | [med/nvm_immo] index of newest written sub-page in a bank |
| 0x119C62 | `eep_page_is_blank` | [high/nvm_immo] returns 1 if a flash region is all 0xFF (erased) |
| 0x119CAC | `eep_scan_pages` | [high/nvm_immo] fill bank sub-page blank-status arrays f6e4/f6ec, find newest valid snapshot |
| 0x119E9C | `idle_stepper_step` | [med/sensors_idle_ac] phase/direction/period selection for one step |
| 0x11A11C | `can_init` | [med/os] CAN driver state init (0xF6CB.., 0xF81A) |
| 0x11A12A | `os_task2_can` | [high/os] task bit2, CAN event (XP0) |
| 0x11B618 | `vss_network_msg` | [low/sensors_idle_ac] message object 4 receive -> F7A2 |
| 0x11BC96 | `os_task11_kline` | [high/os] task bit11: boot K-line protocol service [0x212]=0x1E0C |
| 0x11BCA8 | `os_boot_svc_216` | [med/os] calls boot service [0x216] (4 ms K-line housekeeping) |
| 0x11BCC4 | `os_wdt_reset_cnt_clear` | [med/os] 0xE630=0 |
| 0x11BCCA | `isr_trap64_fatal_reset` | [high/crank_isr] store error 0xE631, software reset |
| 0x11BCE4 | `isr_trap65_fatal_reset` | [high/crank_isr] store error 0xE62E, software reset |
| 0x11BCFE | `isr_trap66_fatal_reset` | [high/crank_isr] store error 0xE62F, software reset (angle-counter plausibility) |
| 0x120000 | `init_clear_flags_fd6c` | [med/os] clears flag bytes 0xFD6C..0xFD7B |
| 0x1200A2 | `ac_reset_flags` | [med/sensors_idle_ac] clears FDD2.0/.1 at init |
| 0x1200A8 | `ac_fan_task` | [high/sensors_idle_ac] A/C main: pressure read, request, fan stage from pressure, cut-offs, clutch |
| 0x120290 | `ac_request` | [high/sensors_idle_ac] A/C request from P2.3 -> FD6C.15 with delay; FD6C.13 high-load; E078 |
| 0x1205DE | `ac_cutoff_conditions` | [med/sensors_idle_ac] compressor cut flags FD10.11-15, FD12.0-8 (rpm, speed, pressure, coolant, accel) |
| 0x120926 | `ac_clutch_state` | [med/sensors_idle_ac] compressor state machine E07A, idle-up pre-engage FD10.10, FD72.10 |
| 0x120B60 | `ac_torque_estimate` | [med/sensors_idle_ac] compressor torque E078 from pressure and RPM |
| 0x120CCA | `ac_pressure_read` | [high/sensors_idle_ac] ch10 (pin 18) -> E2CC, only if cal 0x342.1 and FDD2.0; DTC 0x13 |
| 0x120D6A | `ac_clutch_output` | [high/sensors_idle_ac] FD72.10 -> output driver FDB4.10 |
| 0x1212C4 | `lam_adapt` | [med/fuel] lambda adaptation state machine; selects E07E/E07F |
| 0x121610 | `lam_adapt_learn` | [med/fuel] per-band learning and LS fit to additive/multiplicative trims E7E0/E7E1 |
| 0x121944 | `lam_adapt_init` | [med/fuel] load adaptives from EEPROM mirror |
| 0x1219C0 | `immo_state_machine` | [med/nvm_immo] periodic immo comm/compare step over states e34c, flags fd0e |
| 0x121BA4 | `immo_frame_decode` | [high/nvm_immo] decode immo bit frame from f89c; detect 0x1ff sync; assemble received code into e5d4 |
| 0x121DDC | `immo_authorize_integrity_check` | [high/nvm_immo] anti-tamper: verify redundant coded authorize flags e7a0-e7a3 vs fdfc, flag fault on mismatch |
| 0x122066 | `immo_key_on_manager` | [high/nvm_immo] key-on immo manager: virgin/relearn handling, key-count e795/e642, EEPROM persist |
| 0x122292 | `immo_learn_compare` | [high/nvm_immo] stability double-read, reject sentinels, learn code -> e79a and ~code -> e79c, set fd0e.0x400 |
| 0x12244E | `immo_finalize` | [med/nvm_immo] finalize compare pass; cal 0x337 bit2 / e79a==0 handling |
| 0x12247C | `immo_set_authorized` | [high/nvm_immo] set authorized state (fdfc/1, fd6e/0x400, e7a0=2/e7a1=3) |
| 0x122492 | `immo_set_locked` | [high/nvm_immo] set locked/not-authorized state (clear authorize bits, e7a0=1/e7a1=2) |
| 0x122540 | `immo_frame_restart` | [med/nvm_immo] reset bit engine, clear e5d4, arm reception (fd0e/0x200) |
| 0x122570 | `immo_get_bit` | [med/nvm_immo] decode a bit from 3 line samples of the shift register |
| 0x12260A | `eep_record_present` | [high/nvm_immo] record valid when word equals its mirror copy at +4 |
| 0x124306 | `immo_is_authorized` | [med/nvm_immo] getter: fdfc.0 when immo enabled else e798.0; feeds KWP immo status and engine-enable |
| 0x12500E | `ign_obd_pid0e_convert` | [high/ignition] OBD PID 0x0E: A = round(0.75*E100)+82 -> deg = 0.375*raw-23 |
| 0x125EE2 | `fan_control` | [high/sensors_idle_ac] cooling fan state machine E0B0, low/high, after-run, fan idle-up E314 |
| 0x126210 | `lamp_coolant_logic` | [med/sensors_idle_ac] coolant over-temp warning lamp request |
| 0x126330 | `fan_output` | [high/sensors_idle_ac] FD70.13/.12 -> FDB4.13/.14, calls warning lamp output |
| 0x126372 | `lamp_coolant_output` | [med/sensors_idle_ac] FD70.9 -> FDB4.8 |
| 0x1263AA | `lam_purge_control` | [med/fuel] canister purge control and vapour learning (map 0x2582) |
| 0x126988 | `lam_purge_learn` | [med/fuel] learn vapour concentration E320 from lambda deviation |
| 0x126A9E | `lam_purge_reset` | [med/fuel] reset purge state |
| 0x126CF6 | `lam_purge_factor` | [med/fuel] purge fuel factor E0B2 ramp (curve 0x037F) |
| 0x126F6C | `ign_base_advance_init` | [med/ignition] E0BF = 0x3F (about TDC) |
| 0x126F76 | `ign_base_advance_calc` | [high/ignition] base spark map select (0x039C/0x0504/0x0450/0x05B8/0x07BB) + after-start/coolant blend -> E0BF; fuel factor map -> E0BE |
| 0x128AE4 | `init_engine_sw` | [med/os] software init: NV restore, module init lists, alarm init |
| 0x128BAA | `pwr_state_machine` | [med/os] ECU power/key state machine 0xE34E (init/run/afterrun/shutdown+EEPROM write) |
| 0x128E12 | `pump_relay_output` | [high/sensors_idle_ac] FD70.14 -> FDB4.12 fuel pump relay |
| 0x128E2E | `main_relay_output` | [med/sensors_idle_ac] FD70.15 -> FDB4.11 |
| 0x128E80 | `pump_keyon_prime` | [med/sensors_idle_ac] key-on: main relay on, fuel pump prime cal 0x9E5 |
| 0x128EE8 | `pump_relay_logic` | [med/sensors_idle_ac] fuel pump run timer E00A / RPM condition |
| 0x129418 | `fuel_corr_e352` | [low/fuel] ramped base-fuel correction E352 (map 0x0A3A, rate 0x0A8C) |
| 0x12949A | `ign_adv_offset_filter` | [low/ignition] filters E0CA (map 0x09E6) into E350 |
| 0x129A26 | `fuel_cut_logic` | [high/fuel] crank exit, overrun cut FD20.0, rev limiter FD20.7, flood clear FD20.8, full-load FD20.9 |
| 0x129DC0 | `fuel_cut_closed_throttle` | [med/fuel] closed-throttle / low-MAP test for overrun cut |
| 0x129E2C | `fuel_cut_entry_check` | [med/fuel] coolant and RPM-above-idle entry test |
| 0x129E64 | `fuel_cut_exit` | [high/fuel] leave overrun cut |
| 0x129E84 | `fuel_fullload_detect` | [med/fuel] full-load threshold E0CE (curves 0x0B7A/0x0B8E/0x0B66) vs E164 |
| 0x12ADC0 | `vss_network_speed` | [low/sensors_idle_ac] E281 = F7A2/100 from network message |
| 0x12B13A | `adc_convert_desc` | [high/sensors_idle_ac] generic sensor conversion via 16-byte descriptor (offset/gain/curve/limits, status 1/2) |
| 0x12B43E | `ign_altmap_input_eval` | [low/ignition] FD26.6 from A/D ch0 digital threshold (selects spark map 0x0504) |
| 0x12B8B4 | `ign_final_advance` | [high/ignition] E380 from mode sum, per-cylinder knock retard, clamp -> E0FB..E0FE, E100; patch point 0x12B954 |
| 0x12BAA0 | `ign_mode_advance_sum` | [high/ignition] ignition mode E382 (0 crank,1 run,2 closed-throttle/idle) and sum of corrections |
| 0x12BDA8 | `out_ign_load_isr_vars` | [high/crank_isr] F756..F759 = 0xFF - per-cyl advance E0FB..E0FE |
| 0x12BDF4 | `dwell_calc` | [high/ignition] dwell F912 = 16*(0x0E9C(Ubatt)*0x0E98(RPM)/128) T1 ticks |
| 0x12BF68 | `ign_antijerk_idle_corr` | [med/ignition] anti-jerk correction E10A (run) and idle-speed spark correction E10B (mode 2) |
| 0x12C4EC | `ign_retard_terms_calc` | [med/ignition] event/closed-throttle retards E10D,E10E,E10F,E110,E111 |
| 0x12C90C | `init_modules_list1` | [med/os] calls ~42 module init functions |
| 0x12C9D6 | `init_modules_list2` | [med/os] calls ~42 module reset functions (also from 0x129D82) |
| 0x12CED8 | `idle_actuator_cmd` | [med/sensors_idle_ac] E38C/F874 actuator command, stepper diag, test modes |
| 0x12D574 | `idle_air_feedforward` | [med/sensors_idle_ac] feed-forward air E392 incl. A/C E078, fan E314, adaptation E7CE |
| 0x12DC66 | `idle_adaptation` | [med/sensors_idle_ac] learns E7CE when warm idling |
| 0x12DE7A | `idle_control` | [med/sensors_idle_ac] idle state machine E3A8 (start / closed loop / off-idle-dashpot) |
| 0x12E178 | `idle_closed_loop_state` | [low/sensors_idle_ac] closed-loop sub-states E3AA |
| 0x12E2C0 | `idle_air_command` | [med/sensors_idle_ac] E3A4 = feedforward + PI terms |
| 0x12E35A | `idle_target_rpm` | [high/sensors_idle_ac] target idle E124 (rpm/16) from coolant curve 0x127B and idle-ups |
| 0x12E5DC | `ign_idle_advance_calc` | [med/ignition] idle/closed-throttle advance E127 (coolant curve 0x129D + terms) |
| 0x12E746 | `inj_prime_publish` | [med/fuel] hand priming pulse E234 to F960 |
| 0x12E776 | `inj_load_isr_vars` | [high/crank_isr] copy PW E522/E524 -> F96A/F972, start offsets E238/E239 -> F962/F966, raise XP2 |
| 0x12E83E | `inj_clear_pulses` | [high/fuel] zero ISR pulse/angle buffers |
| 0x12E90C | `knk_eval_cylinder` | [high/ignition] per-segment knock signal normalise, background, ratio, detection FD2C.D, window setup |
| 0x12EF34 | `knk_chip_param_calc` | [high/ignition] band-pass code F724, gain F725, integrator TC F726, channel F723 |
| 0x12F232 | `knk_reset` | [high/ignition] reset knock retards, counters, E148 |
| 0x12F266 | `knk_recovery_delay_set` | [med/ignition] E060[cyl] recovery delay from 0x141C[count] / 0x1421 |
| 0x12F292 | `knk_retard_control` | [high/ignition] fast retard E140, adaptive E7F4, applied E12C, limit fallback E148 |
| 0x12F70C | `knk_adapt_multicyl_flag` | [med/ignition] FD2E.0 = >=2 cylinders with adaptive retard |
| 0x12F738 | `knk_sensor_diag` | [med/ignition] knock sensor noise/open-circuit plausibility, DTC |
| 0x12FE4A | `aux_output_fdb4_9` | [low/sensors_idle_ac] unknown on/off output FD70.10 -> FDB4.9 |
| 0x130026 | `lam_state_machine` | [high/fuel] closed-loop enable and state E3E0, open-loop full-load ramp |
| 0x1302E4 | `lam_controller` | [high/fuel] PI controller dispatcher (jump/ramp/test) |
| 0x13062A | `lam_calc_ol_target` | [med/fuel] open-loop / full-load lambda target E156 (curves 0x15AE/0x15C2) |
| 0x130718 | `lam_cl_start` | [med/fuel] initialise closed loop |
| 0x13075C | `lam_calc_pjump` | [high/fuel] proportional jump E158 (curves 0x158F/0x159A/0x15A3) |
| 0x130812 | `lam_fullload_delay` | [med/fuel] full-load open-loop request FD30.0 with delay curve 0x15DE |
| 0x1308C2 | `lam_on_switch_simple` | [med/fuel] P jump without bias |
| 0x13090A | `lam_overrun_check` | [low/fuel] O2 lean check during overrun cut |
| 0x13094C | `lam_on_switch` | [high/fuel] apply P jump and bias on O2 switch |
| 0x130B0E | `lam_integrate` | [high/fuel] integrator ramp between switches |
| 0x130BC4 | `lam_forced_excursion` | [low/fuel] forced rich/lean step (cat / 2nd sensor test), maps 0x15EA/0x15F3 |
| 0x130D80 | `lam_forced_excursion_end` | [low/fuel] end of forced excursion |
| 0x130E64 | `lam_calc_int_step` | [high/fuel] integral step E2B9 = curve 0x157B * curve 0x1584 |
| 0x130F7E | `lam_test_enable` | [low/fuel] enable conditions for forced excursion FD30.12 |
| 0x131002 | `lam_clamp` | [med/fuel] limit lambda factor |
| 0x13105C | `lam_read_sensors` | [high/fuel] O2 A/D F98A/F98E, rich/lean flag FD30.14, sensor range diag |
| 0x1315AC | `lam_heater_control` | [med/fuel] O2 heater 1/2 control and heater resistance diag |
| 0x1319A2 | `lam_heater1` | [med/fuel] upstream heater on/off |
| 0x131AF0 | `lam_heater2` | [low/fuel] second heater on/off |
| 0x131BB6 | `load_transient_model` | [med/fuel] throttle/idle-valve air model, MAP lead E426, predicted load E164, vacuum corr E166 |
| 0x131F8A | `load_pred_map` | [low/fuel] predicted MAP E430 limited by curve 0x16C0 |
| 0x132042 | `crank_calc_rpm` | [high/crank_isr] RPMx8 0xE43E = 0x3938000 / 180deg time (4us); E438, E169, E16A |
| 0x1321A6 | `ign_crank_advance_calc` | [high/ignition] cranking advance E16B from 0x173F/0x1748 over RPM |
| 0x13220C | `crank_rpm_substitute` | [med/crank_isr] engine not running: RPM vars = 2*table(cal 0x1733, coolant) |
| 0x13444C | `dtc_build_active_list` | [low/diag_comm_boot] fills the 10-entry active-fault index list 0xE6B0 |
| 0x1344C8 | `dtc_set_status` | [low/diag_comm_boot] writes the 0xFD9C fault-status array |
| 0x134504 | `dtc_monitor` | [high/diag_comm_boot] fault/DTC debounce engine: loops 10 active faults from list 0xE6B0, reads per-fault attr tables 0x111178/0x1111C2/0x1121E6, sets status bits in 0xFD9C array |
| 0x134AD6 | `dtc_debounce` | [low/diag_comm_boot] fault debounce/counter update, reads 0xFD9C status array |
| 0x134B84 | `dtc_check_enable_cond` | [med/diag_comm_boot] maps internal enable-condition IDs (0x1E..0x24) to status-bit tests, returns PSW.C |
| 0x134D60 | `dtc_confirm` | [low/diag_comm_boot] confirm/latch a fault, updates stored status |
| 0x134EFC | `dtc_update_status` | [low/diag_comm_boot] per-fault status update (service 0x22/0x23 condition paths) |
| 0x136CE0 | `ign_afterstart_weight_update` | [med/ignition] after-start blend weight E1E5, per-cyl trim E1E4, start timers |
| 0x13799C | `fuel_restart_factor` | [low/fuel] hot-restart start fuel factor E1F9 (curve 0x1CC6) |
| 0x137CAE | `ign_retard_fd70_calc` | [low/ignition] E1FC = 0x1CF4(load) when FD70.B |
| 0x137CE8 | `nvm_powerdown_save` | [med/nvm_immo] shutdown/background task: save group B then group A, run immo authorize-integrity check |
| 0x13866A | `os_task15_tdc` | [high/os] task bit15, every 180 deg crank (teeth 15/45/75/105), 2 phases |
| 0x138706 | `os_task14_cc0` | [high/os] task bit14, CC0 event -> 0x12E90C |
| 0x13870C | `os_task13_tdc` | [high/os] task bit13, every 180 deg crank (teeth 20/50/80/110) |
| 0x138732 | `os_task10_33ms` | [high/os] task bit10, every 8 CC27 samples (32.8 ms) -> 0x121BA4 |
| 0x138738 | `os_task0_cc22` | [high/os] task bit0, end of CC22 sequence, 3 phases |
| 0x138780 | `os_task9_4ms` | [high/os] task bit9, 4 ms tick, 3 phases |
| 0x138802 | `os_task7_8ms` | [high/os] task bit7, 8 ms, 4 phases (0xE504) |
| 0x1388C2 | `os_task8_10ms` | [high/os] task bit8, 10 ms from CC26 |
| 0x1388CC | `os_task6_16ms` | [high/os] task bit6, 16 ms, 3 phases |
| 0x138956 | `os_task5_32ms` | [high/os] task bit5, 32 ms |
| 0x13895C | `os_task4_32ms` | [high/os] task bit4, 32 ms |
| 0x138992 | `os_job0_32ms` | [high/os] job0, 32 ms queue B |
| 0x1389B0 | `os_task3_64ms` | [high/os] task bit3, 64 ms |
| 0x1389C6 | `os_job1_64ms` | [high/os] job1, 64 ms queue B |
| 0x1389D4 | `os_task1_100ms` | [high/os] task bit1, 100 ms |
| 0x1389E6 | `os_job2_128ms` | [high/os] job2, 128 ms queue B |
| 0x138A2A | `os_job3_256ms` | [high/os] job3, 256 ms queue B |
| 0x138A34 | `os_job5_256ms` | [high/os] job5, 256 ms queue C |
| 0x138A42 | `os_job6_512ms` | [high/os] job6, 512 ms queue C |
| 0x138A64 | `os_job7_1s` | [high/os] job7, 1 s queue C |
| 0x138AA0 | `os_job8_4s` | [high/os] job8, 4 s queue C |
| 0x138AAC | `os_job_dummy` | [high/os] jobs 9-15 placeholder |
| 0x138B18 | `ign_iat_corr_calc` | [med/ignition] E228 = EQ1D 0x1CFE(IAT)-128 |
| 0x138B78 | `ign_iat_corr_select` | [med/ignition] E223 = E228 above load 0x1D0F and not closed throttle |
| 0x138BF4 | `sens_iat_process` | [high/sensors_idle_ac] IAT ch11 -> E224, DTC 5, substitutes |
| 0x138CD6 | `sens_coolant_process` | [high/sensors_idle_ac] coolant ch6 -> E225 with ramp and limp/warm-up model, DTC 4 |
| 0x1392EE | `inj_calc_prime` | [med/fuel] priming pulse E234 from curves 0x1D4E/0x1D59 |
| 0x1393E8 | `fuel_calc_pulse` | [high/fuel] cranking fuel E51E, running fuel via 139670, vacuum corr, E518, dead time E51A, max E51C |
| 0x139526 | `fuel_crank_decay` | [med/fuel] decay of cranking fuel E51E, EOI blend E237 |
| 0x13959A | `inj_calc_eoi_angle` | [med/fuel] end-of-injection angle E236 from curves 0x1D97/0x1DAB |
| 0x139670 | `fuel_apply_corrections` | [high/fuel] base fuel x lambda/purge, + wall film, x enrichment, adaptives |
| 0x1397E4 | `inj_state_machine` | [med/fuel] injection state E534 (prime/run/overrun cut, cylinder re-enable) |
| 0x13992A | `inj_start_sequence` | [med/fuel] start-phase cylinder enable sequence, event-driven pulse calc |
| 0x139B56 | `os_task12_cyl` | [high/os] task bit12, every 180 deg crank, per-cylinder processing (0xF777) |
| 0x139BA0 | `inj_calc_cyl_pulses` | [high/fuel] fuel-cut gating, min pulse, per-cylinder split, dead time add, injection start angles |
| 0x13A274 | `fuel_wallfilm_init` | [low/fuel] reset wall-film state |
| 0x13A2B8 | `fuel_wallfilm_params` | [med/fuel] coolant-banded film mass/time-constant maps -> E258/E259/E25A |
| 0x13A586 | `fuel_calc_base` | [high/fuel] base fuel E54C from MAP, baro, density, E352, VE; wall-film transient E54E |
| 0x13A82C | `fuel_wallfilm_update` | [med/fuel] film state E550/E554 update, after-start counters |
| 0x13AA00 | `fuel_calc_enrich` | [med/fuel] after-start, warm-up, full-load enrichment E262; charge-temp density corr E263 |
| 0x13AD2A | `fuel_afterstart_decay` | [med/fuel] after-start enrichment E55C decay |
| 0x13AD82 | `load_map_init` | [med/fuel] MAP read/filter at init, E26C/E26B, A/D F990 |
| 0x13AE66 | `load_baro_learn` | [med/fuel] baro learn at idle (curve 0x2267), altitude offset E26A, MAP plausibility 0x227D |
| 0x13AF90 | `load_map_update` | [med/fuel] MAP filter E55E/E26C, baro learn at standstill, MAP diag |
| 0x13B164 | `sens_tps_process` | [med/sensors_idle_ac] TPS closed-position learning E6C1, idle switch FD6C.5 |
| 0x13B4B8 | `sens_tps_read` | [high/sensors_idle_ac] TPS ch4 conversion, DTC 3, E26D/E270/E272 |
| 0x13B560 | `sens_tps_relative` | [med/sensors_idle_ac] E26E relative throttle, WOT FD6C.6, full-load FD4E.12 |
| 0x13B64A | `inj_calc_deadtime` | [high/fuel] dead time E27E = curve 0x2297(battery) |
| 0x13B730 | `adc_battery_filter` | [med/fuel] battery A/D F99A/F99C -> E56C/E564/E280/E27D |
| 0x13B95C | `vss_pulse_monitor` | [med/sensors_idle_ac] P2.6 edge monitoring; FD50.0 gear-map flag from E282 (option 0x33A.7) |
| 0x13BA68 | `vss_nv_ratio` | [med/sensors_idle_ac] E282 = filtered RPM/speed ratio (network speed path) |
| 0x13BC02 | `vss_plausibility` | [med/sensors_idle_ac] VSS plausibility vs RPM/load, DTC 8 |
| 0x13BD42 | `vss_speed_calc` | [med/sensors_idle_ac] vehicle speed E284/E281 and N/V ratio E282 from wired VSS |
| 0x13C03E | `ign_altmode_switch` | [med/ignition] dormant (cal 0x33E.0=0) staged switch to alt spark/fuel maps FD50.8/9 via timer E290; not knock |
| 0x13C15E | `ign_altmode_timer_tick` | [high/ignition] E290 += 1 (saturating) |
| 0x13C16E | `ign_altmode_reset` | [high/ignition] clears FD50.8/9/A/B, FD72.B, E290 |
| 0x13DA38 | `lib_interp1d_u8_equidistant` | [high/os] 1D byte table, equidistant axis |
| 0x13DA78 | `lib_interp2d_u8_equidistant` | [high/os] 2D byte map, equidistant axes |
| 0x13DB24 | `lib_axis_save_x` | [high/os] save X search state |
| 0x13DB42 | `lib_axis_restore_x` | [high/os] restore X search state |
| 0x13DBAC | `os_reset_clean` | [high/os] clear run marker and SRST |
| 0x13DBB8 | `os_run_marker_clear` | [high/os] 0xE7B0/0xE7B2 = 0 |
| 0x13DBC6 | `nv_check_eep_wrap` | [med/os] calls 0x118D72, returns USR0 |
| 0x13DBD6 | `lib_clr_usr0` | [high/os] clear PSW.USR0 |
| 0x13DC1E | `os_hook_power_on` | [med/os] power-state hook: PWM0 init, boot svc [0x21E], CC outputs enable (DP2) |
| 0x13DC50 | `os_hook_power_down` | [med/os] PWM0 off, DP2 outputs to input |
| 0x13DC66 | `os_hook_task9_ph0` | [med/os] 4 ms hook: boot svc 0x216, P2 debounce, SPI refresh, vbat params |
| 0x13DC7C | `os_hook_task7` | [med/os] 8 ms hook: boot svc [0x222], 0x11B6CE |
| 0x13DC96 | `os_hook_task6` | [med/os] 16 ms hook: 0x117DDC, 0x119034 |
| 0x13DCA4 | `os_hook_task4` | [med/os] 32 ms hook: 0x11A09E, 0x11B76C |
| 0x13DCB2 | `os_hook_task3` | [med/os] 64 ms hook: 0xF772 <- cal 0x25E |
| 0x13DCC0 | `os_hook_job2` | [med/os] 128 ms hook: 0x11B7A4 |
| 0x13DCD0 | `os_hook_job6` | [high/os] empty hook |
| 0x13DCD6 | `os_hook_job7` | [med/os] 1 s hook: decrement 0xF6D9 |
| 0x13DCE4 | `os_hook_job8` | [high/os] empty hook |
| 0x13DCEA | `hw_init_os_tick_cc26` | [high/os] CC26 compare mode1 on T8, CC26=T1+250 -> 1 ms system interrupt |
| 0x13DD02 | `hw_init_cc27_sampler` | [high/os] CC27 compare every 0x401 ticks (4.1 ms) sampling P2.10 |
| 0x13DD38 | `os_srst_loop` | [high/os] software reset loop |
| 0x13DD40 | `hw_init_cc7_capture` | [high/os] P2.7 capture falling edge (T1), CC7IC=0x4F |
| 0x13DD62 | `os_power_off` | [med/os] controlled shutdown: IRQ off, clear run marker, release P6.6 (main relay), wait low voltage, SRST |
| 0x13DD96 | `os_power_off_voltage_low` | [med/os] 8-sample ADC average < 0x8E ? |
| 0x13DDE4 | `flash_program_copy` | [med/nvm_immo] program len bytes from src into flash dst |
| 0x13DE18 | `flash_erase_page` | [med/nvm_immo] erase an EEPROM sub-page/bank |
| 0x13DE3E | `os_isr_dummy_reti` | [high/os] vector 0 entry: reti |
| 0x13DE40 | `nv_write_u8_cs` | [high/os] write byte, update checksum 0xE780 |
| 0x13DE58 | `nv_write_u16_cs` | [high/os] write word, update checksum 0xE780 |
| 0x13DE80 | `lib_store_triple_w` | [high/os] store v,v+1,v+2 |
| 0x13DE90 | `lib_store_pair_6393` | [high/os] store v, v-0x6393 |
| 0x13DE9C | `lib_check_triple_w` | [high/os] check triple (USR0) |
| 0x13DEB8 | `lib_check_pair_6393` | [high/os] check [a]==[b]+0x6393 (USR0=bad) |
| 0x13DECC | `lib_store_triple_b` | [high/os] store v,v+1,v+2 bytes |
| 0x13DEDE | `lib_store_pair_93_b` | [high/os] store byte v, v-0x93 |
| 0x13DEEC | `lib_check_triple_b` | [high/os] check byte triple (USR0) |
| 0x13DF08 | `lib_check_pair_93_b` | [high/os] byte pair check |
| 0x13DF1C | `nv_checksum_check` | [high/os] verify 0xE780 + sum(0xE7C0..0xE7FF) == 0x539C (PSW.USR0=bad) |
| 0x13DF32 | `nv_checksum_update` | [high/os] recompute 0xE780 |
| 0x13DF42 | `nv_clear_e7c0` | [high/os] clear 0xE7C0..0xE7FF, cs=0xFFFF |
| 0x13DF5C | `nv_clear_e780` | [high/os] clear 0xE780..0xE79F and 0xFDFA |
| 0x13DF86 | `nv_clear_e7a0` | [high/os] clear 0xE7A0..0xE7BF and 0xFDFC.. |
| 0x13DFB0 | `nv_clear_e61e` | [high/os] clear 0xE61E..0xE77D and 0xFDD0..0xFDF9 |
| 0x13DFDA | `os_fatal_64_a` | [high/os] trap 0x64 wrapper |
| 0x13DFDE | `os_fatal_64_b` | [high/os] trap 0x64 wrapper |
| 0x13DFE2 | `os_fatal_64_c` | [high/os] trap 0x64 wrapper |
| 0x13DFE6 | `nv_checksum_sum` | [high/os] byte sum 0xE7C0..0xE7FF |
| 0x13DFFE | `os_reset_reason_update` | [high/os] updates reset-reason counters 0xE62E..0xE632 from 0xE7AC pair / run marker 0xE7B0 |
| 0x13E088 | `os_reset_counters_clear` | [high/os] clear 0xE62E..0xE633 |
| 0x13E09E | `lib_memcpy_b` | [high/os] copy r14 bytes r13->r12 |
| 0x13E0C2 | `lib_rand` | [high/os] LCG 0x41C64E6D/0x3039, seed 0xF79C |
| 0x13E110 | `lib_srand` | [high/os] seed 0xF79C=r12 |
| 0x13E11E | `lib_memcpy_w` | [high/os] copy r14 words r13->r12 |
| 0x13E12E | `os_far_call` | [high/os] push r5; push r4; rets -> far indirect call to r5:r4 |
| 0x13E134 | `lib_read_far_u32` | [high/os] r11:r10 = *(u32 far*)r5:r4 |
| 0x13E142 | `lib_mul32` | [high/os] 32x32 multiply low 32 bits |
| 0x13E162 | `lib_div_s32` | [high/os] signed 32/32 divide |
| 0x13E1C8 | `lib_div_u32` | [high/os] unsigned 32/32 divide |
| 0x13E1E2 | `lib_div_u32_long` | [high/os] 32/32 divide helper (normalise) |
| 0x13E23A | `lib_mod_s32` | [high/os] signed 32-bit remainder |
| 0x13E2F2 | `lib_mod_u32` | [high/os] unsigned 32-bit remainder |
| 0x13E372 | `lib_axis_search_u8_x` | [high/os] byte axis search X (0xF687, 0xF792/0xF794, FD52.8) |
| 0x13E3C2 | `lib_axis_search_u8_y` | [high/os] byte axis search Y (0xF686/0xF688, 0xF78E/0xF790, FD52.9) |
| 0x13E416 | `lib_axis_search_u16_x` | [high/os] word axis search X |
| 0x13E464 | `lib_interp1d_u8` | [high/os] 1D byte table interpolation |
| 0x13E480 | `lib_interp1d_u16` | [high/os] 1D word table interpolation |
| 0x13E49A | `lib_interp2d_u8` | [high/os] 2D byte map bilinear |
| 0x13E4E8 | `lib_interp2d_u16` | [high/os] 2D word map bilinear |
| 0x13E532 | `lib_interp_x` | [high/os] a+(b-a)*fracX |
| 0x13E554 | `lib_interp_y` | [high/os] a+(b-a)*fracY |
| 0x13E576 | `lib_axis_search_u8_noint` | [high/os] byte axis search, index only |
| 0x13E59C | `lib_table_u16_at_index` | [high/os] word at searched index |
| 0x13E5A8 | `lib_add_s16_sat` | [high/os] signed saturating add |
| 0x13E5D2 | `lib_add_s16_sat_pos` | [high/os] add clamp 0x7FFF |
| 0x13E5E2 | `lib_add_u8_s8_sat` | [high/os] u8+s8 clamp 0..255 |
| 0x13E602 | `lib_add_u8_sat` | [high/os] u8+u8 clamp 255 |
| 0x13E610 | `lib_add_u16_s16_sat` | [high/os] u16+s16 clamp 0..0xFFFF |
| 0x13E634 | `lib_add_u16_sat` | [high/os] u16+u16 clamp |
| 0x13E644 | `lib_add_s32_sat` | [high/os] s32 saturating add |
| 0x13E666 | `lib_sub_s8_offset_sat` | [high/os] (a+0x80)-b clamp |
| 0x13E688 | `lib_sub_u8_to_s8_sat` | [high/os] u8-u8 -> s8 sat |
| 0x13E6B8 | `lib_sub_offset16_sat` | [high/os] 0x8000+a-b sat |
| 0x13E6D2 | `lib_sub_u16_to_s16_sat` | [high/os] u16-u16 -> s16 sat |
| 0x13E6F0 | `lib_absdiff_u8` | [high/os] /a-b/ bytes |
| 0x13E710 | `lib_sub_u8_floor0` | [high/os] max(a-b,0) bytes |
| 0x13E728 | `lib_absdiff_u16` | [high/os] /a-b/ words |
| 0x13E738 | `lib_sub_u16_floor0` | [high/os] max(a-b,0) words |
| 0x13E746 | `lib_sub_s16_sat` | [high/os] signed saturating subtract |
| 0x13E764 | `lib_mul_s16_u16_sat` | [high/os] s16*u16 -> s16 sat |
| 0x13E7B4 | `lib_mul_s16_u16_hi` | [high/os] (s16*u16)>>16 |
| 0x13E7CE | `lib_mul_u16_q8_sat` | [high/os] (a*b)>>8 clamp 0x7FFF |
| 0x13E7F6 | `lib_mul_u8_q8` | [high/os] (a*b)>>8 bytes |
| 0x13E80C | `lib_mul_u8_q7_sat` | [high/os] (a*b)>>7 clamp 255 |
| 0x13E832 | `lib_mul_u16_hi` | [high/os] (a*b)>>16 |
| 0x13E83A | `lib_mul_u16_q12_sat` | [high/os] (a*b)/4096 sat |
| 0x13E84E | `lib_mul_u16_q15_sat` | [high/os] (a*b)>>15 sat |
| 0x13E876 | `lib_mul_u16_q8_sat16` | [high/os] (a*b)/256 sat |
| 0x13E88A | `lib_mul_u32_u16_sat` | [high/os] u32*u16 sat |
| 0x13E8AE | `lib_mul_u16_q14_sat` | [high/os] (a*b)>>14 sat |
| 0x13E8D6 | `lib_mul_s16_q14_sat` | [high/os] (s*u)/0x4000 sat |
| 0x13E918 | `lib_div_u16_q8` | [high/os] ((a<<16)/b)>>8 sat |
| 0x13E930 | `lib_div_u32_u16_sat` | [high/os] (r13:r12)/r14 sat |
| 0x13E948 | `lib_muldiv_u16_sat` | [high/os] a*b/c sat |
| 0x13E95A | `lib_clamp_s16` | [high/os] clamp signed (x,lo,hi) |
| 0x13E96E | `lib_clamp_u8` | [high/os] clamp bytes |
| 0x13E98A | `lib_clamp_u16` | [high/os] clamp unsigned words |
| 0x13E99E | `lib_lerp_u16` | [high/os] a+(b-a)*f>>16 |
| 0x13E9B8 | `lib_limit_u8` | [high/os] min(x,255) |
| 0x13E9CA | `lib_shr_u32_sat16` | [high/os] u32>>n clamp 0xFFFF |
| 0x13E9E8 | `lib_shl3_s16_sat` | [high/os] x*8 clamp +-0x8000 |

## RAM variables / SFR images

| Address | Name | Description |
| --- | --- | --- |
| 0xE000 | `cksum_req_crc` | [med/diag_comm_boot] checksum RoutineControl: expected CRC-16 (word), compared by kwp_checksum_routine |
| 0xE004 | `cksum_req_start` | [med/diag_comm_boot] checksum RoutineControl: start far-pointer of range |
| 0xE008 | `cksum_req_end` | [med/diag_comm_boot] checksum RoutineControl: end address (len = end-start+1) |
| 0xE00A | `pump_timer` | [med/sensors_idle_ac] fuel pump run timer |
| 0xE012 | `cksum_req_sig` | [med/diag_comm_boot] checksum RoutineControl: 'MT' signature (0x4D 0x54), also CRC init word |
| 0xE020 | `ac_fan_timer` | [med/sensors_idle_ac] fan stage-3 hold (cal 0x29A) |
| 0xE021 | `fuel_cut_inhibit_timer` | [med/fuel] after-start overrun cut inhibit |
| 0xE032 | `ac_request_delay` | [med/sensors_idle_ac] A/C request delay (cal 0x295) |
| 0xE034 | `knk_adapt_delay` | [med/ignition] adaptive decay delay per cylinder [4] |
| 0xE060 | `knk_recovery_delay` | [med/ignition] recovery delay per cylinder [4] |
| 0xE078 | `ac_torque` | [med/sensors_idle_ac] compressor torque/load estimate (clamped 15..255) |
| 0xE079 | `ac_clutch_timer` | [med/sensors_idle_ac] engage/release delay |
| 0xE07A | `ac_clutch_state` | [med/sensors_idle_ac] 0 off,1 pre-engage,2 on,3 release |
| 0xE07D | `ac_fan_stage` | [high/sensors_idle_ac] fan stage 0..3 from A/C pressure |
| 0xE07E | `lam_adapt_add` | [med/fuel] additive adaptive in use, 128 neutral |
| 0xE07F | `lam_adapt_mul` | [med/fuel] multiplicative adaptive in use, 128 neutral |
| 0xE0B0 | `fan_state` | [high/sensors_idle_ac] cooling fan state machine |
| 0xE0B2 | `lam_purge_factor` | [med/fuel] purge vapour fuel factor, 255 = none |
| 0xE0BE | `fuel_ve` | [high/fuel] VE map output (0x086F/0x0923) |
| 0xE0BF | `ign_base_adv` | [high/ignition] base advance incl. coolant/after-start, 0.375 deg/bit, deg = 0.375*raw-23 |
| 0xE0CA | `ign_adv_offset_target` | [low/ignition] target for E350 from map 0x09E6 |
| 0xE0CD | `ign_cyl_idx` | [med/ignition] current cylinder index (firing order) |
| 0xE0CE | `fuel_fullload_thresh` | [med/fuel] full-load MAP threshold |
| 0xE0FB | `ign_adv_cyl` | [high/crank_isr] per-cylinder final advance [4], 0.375 deg/bit |
| 0xE100 | `ign_adv_next` | [high/ignition] final advance of next cylinder (OBD PID 0x0E) |
| 0xE101 | `ign_adv_delta_hist` | [low/ignition] E101..E106 history of (E0BF+E350>>8-E100) for torque model |
| 0xE10A | `ign_antijerk_corr` | [med/ignition] anti-jerk spark correction (signed, mode 1) |
| 0xE10B | `ign_idle_speed_corr` | [med/ignition] idle-speed spark correction (signed, mode 2) |
| 0xE10D | `ign_retard_evt_fd20_6` | [low/ignition] event retard (FD20.6) decaying |
| 0xE10E | `ign_retard_evt_fd20_4` | [low/ignition] event retard (FD20.4) 80 raw decaying |
| 0xE10F | `ign_retard_evt_fd1e_f` | [low/ignition] one-shot retard (FD1E.F) decaying |
| 0xE110 | `ign_retard_closed_throttle` | [low/ignition] closed-throttle ramp retard |
| 0xE111 | `ign_retard_e282` | [low/ignition] retard when E282 in window |
| 0xE124 | `idle_target` | [high/sensors_idle_ac] target idle rpm/16 |
| 0xE125 | `idle_target_rpm32` | [high/sensors_idle_ac] target idle rpm/32 |
| 0xE126 | `idle_target_base` | [high/sensors_idle_ac] coolant-based base target (curve 0x127B) |
| 0xE127 | `ign_idle_adv` | [med/ignition] idle/closed-throttle advance (mode 2) |
| 0xE128 | `idle_target_ac` | [med/sensors_idle_ac] A/C idle-up target ramp |
| 0xE12C | `knk_retard_applied` | [high/ignition] applied knock retard per cylinder [4] |
| 0xE130 | `knk_cyl` | [high/ignition] cylinder being evaluated |
| 0xE133 | `knk_signal` | [high/ignition] normalised knock integrator per cylinder [4] |
| 0xE140 | `knk_retard_fast` | [high/ignition] fast knock retard per cylinder [4], max 30 |
| 0xE144 | `knk_count` | [med/ignition] knock event count per cylinder [4] (max 4) |
| 0xE148 | `knk_limit_mask` | [high/ignition] cylinders that hit retard limit -> fixed cal 0x34F retard |
| 0xE149 | `knk_freq_trim` | [med/ignition] result of (disabled) frequency search |
| 0xE156 | `lam_ol_target` | [med/fuel] open-loop lambda target (128 = 1) |
| 0xE158 | `lam_pjump` | [high/fuel] proportional jump |
| 0xE15D | `lam_o2_down` | [med/fuel] second O2 byte (A/D F98E) |
| 0xE15E | `lam_o2_up` | [high/fuel] upstream O2 byte (A/D F98A) |
| 0xE160 | `lam_heater_time` | [med/fuel] heater-on time |
| 0xE163 | `load_air_charge` | [low/fuel] throttle-model air charge byte |
| 0xE164 | `load_map_pred` | [med/fuel] predicted (transient) MAP byte |
| 0xE165 | `ign_tipin_retard` | [med/ignition] load-transient retard |
| 0xE166 | `fuel_vacuum_corr` | [low/fuel] fuel reduction proportional to (baro - E164) |
| 0xE16B | `ign_crank_adv` | [high/ignition] cranking advance |
| 0xE1E4 | `ign_cyl_trim` | [med/ignition] per-cylinder trim (disabled) |
| 0xE1E5 | `ign_afterstart_weight` | [med/ignition] 255 after start decaying; blends 0x0680 vs 0x0722 corrections |
| 0xE1E6 | `fuel_fullload_blend` | [med/fuel] blend part/full-load enrichment |
| 0xE1F9 | `fuel_restart_factor` | [low/fuel] start fuel factor (255 normal) |
| 0xE1FC | `ign_retard_fd70` | [low/ignition] retard from 0x1CF4 when FD70.B |
| 0xE223 | `ign_iat_corr` | [med/ignition] IAT spark correction applied |
| 0xE224 | `sens_iat` | [med/sensors_idle_ac] intake air temp, degC ~ 0.625*raw-40 |
| 0xE225 | `sens_coolant` | [med/sensors_idle_ac] coolant temp, degC ~ 0.625*raw-40 |
| 0xE226 | `sens_coolant_raw_conv` | [high/sensors_idle_ac] unfiltered coolant (same scale) |
| 0xE228 | `ign_iat_corr_raw` | [med/ignition] EQ1D 0x1CFE(IAT)-128 |
| 0xE234 | `inj_prime_pw` | [med/fuel] priming pulse |
| 0xE236 | `inj_eoi_angle` | [med/fuel] end-of-injection angle, 3 deg CA units |
| 0xE237 | `inj_eoi_blend` | [med/fuel] blend between EOI curves |
| 0xE258 | `fuel_film_mass_factor` | [med/fuel] film mass factor |
| 0xE259 | `fuel_film_rate` | [med/fuel] film time constant |
| 0xE25A | `fuel_film_gain` | [low/fuel] film gain |
| 0xE262 | `fuel_enrich` | [med/fuel] total enrichment, 32 = neutral |
| 0xE263 | `fuel_density_corr` | [med/fuel] density correction curve 0x222E(E2C6) |
| 0xE264 | `fuel_afterstart_timer` | [med/fuel] decay step timer |
| 0xE265 | `fuel_warmup` | [med/fuel] warm-up enrichment curve value |
| 0xE268 | `fuel_enrich_part` | [med/fuel] after-start + warm-up enrichment |
| 0xE269 | `fuel_enrich_full` | [med/fuel] full-load enrichment |
| 0xE26A | `fuel_alt_offset` | [med/fuel] altitude offset cal 0x227A * E7F8 / 256 |
| 0xE26C | `sens_map` | [high/sensors_idle_ac] MAP raw/4 filtered (engine load) |
| 0xE26D | `sens_tps` | [high/sensors_idle_ac] TPS 0..255 (0x80 on fault) |
| 0xE26E | `sens_tps_rel` | [med/sensors_idle_ac] TPS minus learned closed position |
| 0xE270 | `sens_tps_raw4` | [high/sensors_idle_ac] TPS raw/4 |
| 0xE27E | `inj_deadtime_batt` | [high/fuel] curve 0x2297(battery) |
| 0xE281 | `vss_speed` | [med/sensors_idle_ac] vehicle speed km/h |
| 0xE282 | `vss_nv_ratio` | [high/sensors_idle_ac] engine speed / vehicle speed ratio (gear indicator), 0xFF invalid; NOT A/C pressure |
| 0xE284 | `vss_speed_raw` | [med/sensors_idle_ac] unfiltered speed from VSS period |
| 0xE290 | `ign_altmode_timer` | [med/ignition] timer of dormant alt spark/fuel map switch (not knock) |
| 0xE2A2 | `ign_rpm_zoom_axis` | [med/ignition] sat(2*E16A) input of 0x0680/0x06D1 |
| 0xE2A3 | `ign_load_norm_axis` | [med/ignition] E26C/(255-E7F8) input of 0x0680/0x06D1 |
| 0xE2B3 | `knk_window_start` | [high/ignition] window start, deg |
| 0xE2B4 | `knk_window_len` | [high/ignition] window length, deg |
| 0xE2B9 | `lam_int_step` | [high/fuel] integral step |
| 0xE2C6 | `fuel_charge_temp` | [med/fuel] charge temperature estimate |
| 0xE2CC | `ac_pressure` | [high/sensors_idle_ac] A/C pressure = (raw*64-2359)/172 ~ (V-0.18)*76.1; 0 when not read/fault confirmed |
| 0xE2CE | `ac_pressure_half` | [high/sensors_idle_ac] E2CC/2 |
| 0xE2D2 | `ac_pressure_raw64` | [high/sensors_idle_ac] ch10 raw*64 |
| 0xE314 | `fan_idle_load` | [med/sensors_idle_ac] idle air add for fan load |
| 0xE31A | `lam_purge_duty` | [low/fuel] purge valve duty |
| 0xE320 | `lam_purge_conc` | [low/fuel] learned vapour concentration |
| 0xE34C | `immo_comm_state` | [med/nvm_immo] immobilizer communication state (1,2,...) |
| 0xE350 | `ign_adv_offset_filt` | [low/ignition] filtered advance offset (high byte added) |
| 0xE352 | `fuel_corr_e352` | [low/fuel] ramped base-fuel correction |
| 0xE37C | `out_dash_pwm_period` | [med/crank_isr] CC28 PWM period |
| 0xE37E | `out_dash_pwm_high` | [med/crank_isr] CC28 PWM high time (coolant based) |
| 0xE380 | `ign_adv_sum` | [high/ignition] advance before per-cylinder knock retard (word) |
| 0xE382 | `ign_mode` | [high/ignition] 0 crank, 1 run, 2 closed-throttle/idle spark control |
| 0xE392 | `idle_air_ff` | [med/sensors_idle_ac] idle air feed-forward |
| 0xE3A4 | `idle_air_cmd` | [med/sensors_idle_ac] idle air command |
| 0xE3A8 | `idle_state` | [med/sensors_idle_ac] 0 start,1 closed loop,2 off-idle |
| 0xE3AC | `idle_target_rpm` | [high/sensors_idle_ac] target idle rpm |
| 0xE3B0 | `knk_signal_scaled` | [med/ignition] scaled integrator sample |
| 0xE3B2 | `knk_background` | [high/ignition] knock background per cylinder [4] (words) |
| 0xE3BA | `knk_ratio` | [high/ignition] knock ratio per cylinder [4] (words), threshold 0x4000 |
| 0xE3D6 | `lam_factor` | [high/fuel] lambda controller factor, 0x8000 = 1.0 |
| 0xE3D8 | `lam_factor_mean` | [med/fuel] mean lambda factor |
| 0xE3E0 | `lam_state` | [high/fuel] closed-loop state |
| 0xE420 | `lam_heater_res` | [low/fuel] heater resistance ratio |
| 0xE426 | `load_map_lead` | [med/fuel] signed MAP lead for transients |
| 0xE440 | `crank_t180` | [high/crank_isr] 180 deg period (0xFFFF if >16 bit) |
| 0xE442 | `crank_t180_prev` | [high/crank_isr] previous 180 deg period |
| 0xE500 | `os_task15_phase` | [high/os] phase of task 0x13866A |
| 0xE502 | `os_task9_phase` | [high/os] phase of task 0x138780 |
| 0xE504 | `os_task7_phase` | [high/os] phase of task 0x138802 |
| 0xE506 | `os_task6_phase` | [high/os] phase of task 0x1388CC |
| 0xE508 | `os_task0_phase` | [high/os] phase of task 0x138738 |
| 0xE518 | `inj_eff_pw` | [high/fuel] effective injection time (T1 counts, ~4 us) |
| 0xE51A | `inj_deadtime` | [high/fuel] injector dead time |
| 0xE51C | `inj_pw_max` | [low/fuel] max pulse |
| 0xE51E | `fuel_crank` | [high/fuel] cranking fuel |
| 0xE520 | `fuel_eff_pw` | [high/fuel] effective pulse before vacuum corr |
| 0xE522 | `inj_pw_early_slot0` | [med/fuel] early/second pulse slot 0 (stride 4) |
| 0xE524 | `inj_pw_slot0` | [high/fuel] final pulse slot 0 (E528/E52C/E530 = slots 1-3) |
| 0xE532 | `inj_pw_common` | [med/fuel] common pulse (0 = cut) |
| 0xE534 | `inj_state` | [med/fuel] injection state machine |
| 0xE54C | `fuel_base` | [high/fuel] base fuel quantity |
| 0xE54E | `fuel_wallfilm` | [med/fuel] signed wall-film transient fuel |
| 0xE550 | `fuel_film_mass` | [med/fuel] wall-film state |
| 0xE552 | `fuel_film_target` | [med/fuel] target wall film |
| 0xE556 | `fuel_film_deadband` | [low/fuel] transient deadband |
| 0xE55C | `fuel_afterstart` | [med/fuel] after-start enrichment (decaying) |
| 0xE55E | `load_map_w` | [high/fuel] filtered MAP word (ADC*64), high byte = E26C |
| 0xE564 | `adc_batt_filt` | [med/fuel] filtered battery voltage word |
| 0xE566 | `adc_ubatt` | [med/ignition] battery voltage (word, scale unconfirmed), dwell axis |
| 0xE568 | `sens_key_volt` | [med/sensors_idle_ac] key/second supply voltage * 2048 |
| 0xE56C | `sens_batt_volt` | [high/sensors_idle_ac] battery voltage * 2048 |
| 0xE5D4 | `immo_rx_code` | [high/nvm_immo] assembled received immobilizer code word |
| 0xE5D6 | `immo_rx_code_prev` | [high/nvm_immo] previous received code for double-read stability |
| 0xE5D8 | `immo_shift_reg` | [high/nvm_immo] frame-decode bit shift register |
| 0xE5DC | `immo_bit_state` | [med/nvm_immo] frame bit-decoder sub-state (switch 0..7) |
| 0xE5DE | `immo_bit_count` | [med/nvm_immo] received bit counter |
| 0xE5DF | `immo_bit_timer` | [med/nvm_immo] bit timing countdown |
| 0xE61E | `nvm_adapt_block` | [high/nvm_immo] 352-byte main learned-adaptation block (saved group A/B) |
| 0xE62E | `os_reset_cnt_trap65` | [high/os] fatal trap 0x65 counter |
| 0xE62F | `os_reset_cnt_trap66` | [high/os] fatal trap 0x66 (invalid state) counter |
| 0xE630 | `os_reset_cnt_unexpected` | [high/os] watchdog / unexpected reset counter |
| 0xE631 | `os_reset_cnt_trap64` | [high/os] fatal trap 0x64 counter |
| 0xE642 | `immo_key_count_eep` | [med/nvm_immo] EEPROM-mirrored key count |
| 0xE687 | `knk_cyl_gain` | [med/ignition] per-cylinder normalisation divisor [4] (adaptive) |
| 0xE6B0 | `dtc_active_list` | [high/diag_comm_boot] 10-entry active-fault index list consumed by dtc_monitor |
| 0xE6C1 | `sens_tps_closed_learn` | [med/sensors_idle_ac] learned closed-throttle TPS |
| 0xE780 | `nvm_immo_block` | [high/nvm_immo] 32-byte NVM block holding learned immo code at +0x1a (e79a) and complement (e79c) |
| 0xE786 | `idle_stepper_pos` | [high/sensors_idle_ac] stepper position 0..204 |
| 0xE791 | `crank_phase_saved` | [med/crank_isr] segment/phase kept across stop for no-cam phase guess |
| 0xE794 | `immo_timeout` | [low/nvm_immo] immo comm timeout countdown |
| 0xE795 | `immo_key_count` | [med/nvm_immo] learned-key/code count = 0x11 - leadingzeros(~code) |
| 0xE798 | `immo_disabled_authorize` | [med/nvm_immo] authorize source when immo disabled (cal 0x341 bit5) |
| 0xE79A | `immo_code_stored` | [high/nvm_immo] learned immobilizer code (value quarantined); persisted in EEPROM e780 block |
| 0xE79C | `immo_code_stored_inv` | [high/nvm_immo] one's-complement integrity copy (value quarantined) |
| 0xE7A0 | `immo_authorize_coded_a0` | [high/nvm_immo] coded authorize mirror (locked=1 / authorized=2) |
| 0xE7A1 | `immo_authorize_coded_a1` | [high/nvm_immo] coded authorize mirror (locked=2 / authorized=3) |
| 0xE7A2 | `immo_authorize_coded_a2` | [med/nvm_immo] coded authorize mirror (second redundant pair) |
| 0xE7A3 | `immo_authorize_coded_a3` | [med/nvm_immo] coded authorize mirror (second redundant pair) |
| 0xE7AC | `os_fatal_reason_ptr` | [high/os] pointer to reset-reason counter set by fatal trap |
| 0xE7AE | `os_fatal_reason_chk` | [high/os] = ptr-0x6393 |
| 0xE7B0 | `os_run_marker` | [high/os] =0xE630 while running, cleared on orderly shutdown |
| 0xE7B2 | `os_run_marker_chk` | [high/os] = marker-0x6393 |
| 0xE7C0 | `nvm_sensor_adapt_block` | [med/nvm_immo] 64-byte NVM block, sensor/fuel adaptation values |
| 0xE7CE | `idle_adapt` | [med/sensors_idle_ac] learned idle air offset |
| 0xE7E0 | `lam_adapt_add_nv` | [med/fuel] stored additive adaptive |
| 0xE7E1 | `lam_adapt_mul_nv` | [med/fuel] stored multiplicative adaptive |
| 0xE7E7 | `lam_adapt_band_hi` | [med/fuel] 5 band upper learn cells (E7E7..E7EB) |
| 0xE7EC | `lam_adapt_band_lo` | [med/fuel] 5 band lower learn cells (E7EC..E7F0) |
| 0xE7F4 | `knk_retard_adapt` | [high/ignition] adaptive knock retard per cylinder [4], backed-up RAM |
| 0xE7F8 | `load_baro_inv` | [med/fuel] 255 - baro in MAP byte units, EEPROM-backed |
| 0xF686 | `lib_axis_idx_y` | [high/os] Y axis search index |
| 0xF687 | `lib_axis_idx_x` | [high/os] X axis search index |
| 0xF688 | `lib_map_cols` | [high/os] 2D map row length |
| 0xF6D8 | `idle_stepper_target` | [high/sensors_idle_ac] stepper target position |
| 0xF6E4 | `eep_bankA_subpage_status` | [high/nvm_immo] 8 bytes; 0xFF=blank 0x00=written for bank A sub-pages |
| 0xF6EC | `eep_bankB_subpage_status` | [high/nvm_immo] 8 bytes; blank/written status for bank B sub-pages |
| 0xF6FA | `knock_win_cyl` | [med/crank_isr] knock window cylinder index |
| 0xF6FB | `knock_win_tooth` | [med/crank_isr] knock window base tooth |
| 0xF6FD | `os_alarm_100ms_cnt` | [high/os] alarm 0 counter (task bit1) |
| 0xF6FE | `os_alarm_l1_cnt` | [high/os] level-1 alarm counters [4] (16/32/64 ms), decremented every 8 ms |
| 0xF702 | `os_alarm_l2_cnt` | [high/os] level-2 alarm counters [2] (256/512 ms), decremented every 128 ms |
| 0xF704 | `os_alarm_l3_cnt` | [high/os] level-3 alarm counter (4 s), decremented every 1 s |
| 0xF706 | `os_presc_8ms` | [high/os] tick prescaler, reload 2 |
| 0xF707 | `os_presc_128ms` | [high/os] tick prescaler, reload 32 |
| 0xF708 | `os_presc_1s` | [high/os] tick prescaler, reload 250 |
| 0xF709 | `os_qa_rd` | [high/os] queue A read index |
| 0xF70A | `os_qa_wr` | [high/os] queue A write index |
| 0xF70B | `os_qb_rd` | [high/os] queue B read index |
| 0xF70C | `os_qb_wr` | [high/os] queue B write index |
| 0xF70D | `os_qc_rd` | [high/os] queue C read index |
| 0xF70E | `os_qc_wr` | [high/os] queue C write index |
| 0xF70F | `os_qa_buf` | [high/os] queue A buffer (1) |
| 0xF710 | `os_qb_buf` | [high/os] queue B buffer [8] |
| 0xF718 | `os_qc_buf` | [high/os] queue C buffer [8] |
| 0xF720 | `os_cc26_div4` | [high/os] 1ms->4ms tick divider in CC26 ISR |
| 0xF723 | `knk_chip_channel` | [high/ignition] channel-select bits (cal 0x1534) |
| 0xF724 | `knk_chip_freq` | [high/ignition] band-pass frequency code (6 bit) |
| 0xF725 | `knk_chip_gain` | [high/ignition] gain code (6 bit) |
| 0xF726 | `knk_chip_int_tc` | [high/ignition] integrator time-constant code (5 bit) |
| 0xF727 | `knk_spi_frame` | [high/ignition] 5-byte SPI frame F727..F72B: 0x46, 0xE0/ch, freq, 0x80/gain, 0xC0/tc |
| 0xF756 | `ign_adv_isr_k0` | [high/crank_isr] 0xFF - advance cyl k0 (coil A), 1/16 tooth |
| 0xF757 | `ign_adv_isr_k1` | [high/crank_isr] 0xFF - advance cyl k1 (coil B) |
| 0xF758 | `ign_adv_isr_k2` | [high/crank_isr] 0xFF - advance cyl k2 (coil A) |
| 0xF759 | `ign_adv_isr_k3` | [high/crank_isr] 0xFF - advance cyl k3 (coil B) |
| 0xF760 | `inj_phase_teeth` | [med/crank_isr] injection phase angle offset, teeth |
| 0xF761 | `inj_start_window` | [low/crank_isr] start-update window (120) |
| 0xF762 | `inj_dead_time` | [low/crank_isr] byte added to PW (dead time?) |
| 0xF764 | `inj_ref_tooth` | [high/crank_isr] per-injector reference tooth [4] |
| 0xF773 | `crank_cyl_seg_tooth` | [med/crank_isr] segment counter 0..3 (phase by tooth count) |
| 0xF774 | `crank_cyl_seg_p81` | [med/crank_isr] segment counter 0..3 (phase from P8.1) |
| 0xF775 | `sync_teeth_before_sync` | [med/crank_isr] teeth counted before sync |
| 0xF777 | `crank_cyl_seg` | [med/crank_isr] selected cylinder segment index used by fuel/ign |
| 0xF78E | `lib_frac_y_num` | [high/os] Y interp numerator |
| 0xF790 | `lib_frac_y_den` | [high/os] Y interp denominator |
| 0xF792 | `lib_frac_x_num` | [high/os] X interp numerator |
| 0xF794 | `lib_frac_x_den` | [high/os] X interp denominator |
| 0xF79C | `lib_rand_seed` | [high/os] LCG seed (32-bit) |
| 0xF7A2 | `vss_network_speed` | [low/sensors_idle_ac] speed from network message (0.01 km/h?) |
| 0xF874 | `idle_actuator_cmd` | [med/sensors_idle_ac] command passed to stepper positioning |
| 0xF88A | `eep_write_counter` | [high/nvm_immo] u32 monotonic snapshot counter (newest = highest) |
| 0xF88E | `eep_counter_complement` | [high/nvm_immo] u32 footer value = 0x5CB4A746 - counter |
| 0xF892 | `eep_active_data_ptr` | [high/nvm_immo] u32 pointer to active snapshot data/record area |
| 0xF896 | `eep_desc_cursor` | [med/nvm_immo] descriptor-table walk cursor during save/restore |
| 0xF89C | `immo_line_sample_reg` | [high/nvm_immo] 16-bit shift register of P2.10 immo-line samples (CC27) |
| 0xF8AE | `crank_freq_in_period` | [med/crank_isr] frequency input period (CC4/20/30) |
| 0xF8B2 | `crank_cc6_period` | [med/crank_isr] CC6 input period (8-edge avg) |
| 0xF8B4 | `crank_cc6_eng_ref` | [med/crank_isr] engine period sum over same window |
| 0xF8B6 | `knk_window_start_ticks` | [high/ignition] window start 1/16 tooth |
| 0xF8B8 | `knk_window_end_ticks` | [high/ignition] window end 1/16 tooth |
| 0xF8D4 | `crank_t1_ovf` | [high/crank_isr] T1 overflow extension |
| 0xF8D6 | `crank_t8_ovf` | [high/crank_isr] T8 overflow extension |
| 0xF906 | `knk_integrator_adc` | [high/ignition] A/D ch2 injection result: knock integrator output |
| 0xF910 | `adc_map_crank_sample` | [high/sensors_idle_ac] crank-synchronous MAP sample (ch9) |
| 0xF912 | `ign_dwell_time` | [high/crank_isr] dwell time, T1 ticks |
| 0xF92C | `ign_coil_a_adv16` | [med/crank_isr] coil A advance <<4 |
| 0xF930 | `ign_coil_a_anchor_tooth` | [high/crank_isr] coil A anchor tooth (90/30) |
| 0xF932 | `ign_coil_a_ref_tooth` | [high/crank_isr] coil A spark reference tooth (19/79) |
| 0xF934 | `ign_dwell_a_used` | [med/crank_isr] coil A dwell actually used (min with 180 deg) |
| 0xF93E | `ign_coil_b_anchor_tooth` | [high/crank_isr] coil B anchor tooth (0/60) |
| 0xF940 | `ign_coil_b_ref_tooth` | [high/crank_isr] coil B spark reference tooth (49/109) |
| 0xF948 | `ign_coil_a_dwell_start` | [med/crank_isr] T1 time of coil A dwell start |
| 0xF94A | `ign_coil_a_spark_time` | [med/crank_isr] T1 time of coil A spark |
| 0xF950 | `ign_coil_b_spark_time` | [low/crank_isr] T1 time of coil B spark |
| 0xF95C | `inj_pw_delta` | [med/crank_isr] in-flight PW correction |
| 0xF95E | `inj_extra_pulse` | [low/crank_isr] extra pulse length |
| 0xF960 | `inj_prime_pw_2` | [med/crank_isr] simultaneous start/prime pulse length |
| 0xF962 | `inj_start_ofs_a` | [med/crank_isr] start offset teeth [4] (mode FD66.4) |
| 0xF966 | `inj_start_ofs_b` | [med/crank_isr] start offset teeth [4] |
| 0xF96A | `inj_pw_a` | [high/crank_isr] injector PW set A [4], 4 us |
| 0xF972 | `inj_pw_b` | [high/crank_isr] injector PW set B [4], 4 us |
| 0xF97A | `adc_scan_buf` | [high/os] ADC scan results, ch n at 0xF998-2n (PEC0) |
| 0xF97E | `adc_ch13_key` | [med/sensors_idle_ac] ADC ch13 ignition key voltage |
| 0xF980 | `adc_ch12` | [low/sensors_idle_ac] ADC ch12 thresholded input |
| 0xF982 | `adc_ch11_iat` | [high/sensors_idle_ac] ADC ch11 intake air temperature |
| 0xF984 | `adc_ch10_ac_pressure` | [high/sensors_idle_ac] ADC ch10 A/C pressure sensor, ECU pin 18 |
| 0xF986 | `adc_ch9_map` | [high/sensors_idle_ac] ADC ch9 MAP |
| 0xF988 | `adc_ch8_battery` | [high/sensors_idle_ac] ADC ch8 battery voltage (28.2 mV/count) |
| 0xF98A | `adc_ch7_o2b` | [low/sensors_idle_ac] ADC ch7 second O2 |
| 0xF98C | `adc_ch6_coolant` | [high/sensors_idle_ac] ADC ch6 coolant temperature |
| 0xF98E | `adc_ch5_o2` | [med/sensors_idle_ac] ADC ch5 upstream O2 |
| 0xF990 | `adc_ch4_tps` | [high/sensors_idle_ac] ADC ch4 throttle position |
| 0xF992 | `adc_ch3_coil` | [low/sensors_idle_ac] ADC ch3 ignition coil feedback |
| 0xF994 | `adc_ch2` | [med/sensors_idle_ac] ADC ch2 scan slot (knock, read via injection 0xF906) |
| 0xF996 | `adc_ch1` | [low/sensors_idle_ac] ADC ch1 |
| 0xF998 | `adc_ch0` | [low/sensors_idle_ac] ADC ch0 (O2 heater feedback?) |
| 0xF99A | `adc_batt_avg` | [high/sensors_idle_ac] battery ch8 4-sample average |
| 0xF99C | `adc_ch14_avg4` | [med/os] 4 ms average of A/D 0xF97E |
| 0xF99E | `adc_inject_req` | [high/os] ADC injection request mask |
| 0xF9A0 | `adc_scan_start_t1` | [med/os] T1 timestamp of last ADC scan start |
| 0xF9A4 | `crank_map_sync_filt` | [med/crank_isr] filtered synchronous MAP sample |
| 0xF9AC | `adc_inject_cur` | [high/os] current injection descriptor ptr |
| 0xF9B2 | `crank_seg30_hist` | [med/crank_isr] 6 x 30 deg segment times of last 180 deg |
| 0xF9C4 | `crank_seg30_times` | [med/crank_isr] 30 deg segment times 0xF9C4,F9CA..F9D4 (0.5 us) |
| 0xF9D6 | `crank_t180_lo` | [high/crank_isr] 180 deg period low word, 4 us ticks |
| 0xF9D8 | `crank_t180_hi` | [high/crank_isr] 180 deg period high word |
| 0xF9DA | `crank_seg_start_lo` | [high/crank_isr] T1 time at last segment tooth (low) |
| 0xF9DC | `crank_seg_start_hi` | [high/crank_isr] extended T1 time at last segment tooth |
| 0xF9E2 | `crank_phase_input_angle` | [med/crank_isr] P8.1 edge angle in degrees |
| 0xF9EA | `crank_tooth_period` | [high/crank_isr] last valid tooth period, T1 ticks (4 us) |
| 0xF9EC | `crank_tooth_time_prev` | [high/crank_isr] previous tooth capture time (PEC7) |
| 0xF9EE | `crank_t7_snapshot` | [high/crank_isr] T7 value for stall watchdog |
| 0xF9F0 | `crank_stall_ovf_count` | [high/crank_isr] T5 overflows without tooth |
| 0xF9F2 | `crank_t5_ovf` | [high/crank_isr] T5 overflow extension |
| 0xF9F4 | `crank_gap_edge_time` | [med/crank_isr] T1 time of last edge (gap mode) |
| 0xF9F6 | `crank_t4_delay` | [med/crank_isr] T4 reload for PEC ordering delay (init 3) |
| 0xF9F8 | `crank_tooth_time` | [high/crank_isr] latest CC15 tooth capture (PEC1) |
| 0xF9FA | `crank_tooth_period_sync` | [high/crank_isr] valid tooth period used by sync/gap code |
| 0xF9FC | `sync_abort_count` | [high/crank_isr] count of stalls/sync aborts |
| 0xF9FE | `sync_gap_ratio` | [med/crank_isr] gap*256/previous period |
| 0xFA00 | `sync_gap_ratio_max` | [med/crank_isr] copy of cal 0x2F64 |
| 0xFA02 | `sync_tooth_ratio_max` | [med/crank_isr] copy of cal 0x2F66 |
| 0xFA04 | `sync_tooth_ratio` | [med/crank_isr] T(n-1)*256/T(n-2) |
| 0xFC19 | `boot_mode_flag` | [high/diag_comm_boot] 0x10=run app, 0x20=security granted/programming, 0x30=boot loop |
| 0xFC1D | `kwp_resp_sid` | [high/diag_comm_boot] response SID byte: 0x7F neg, 0x67 (0x27+0x40), 0x71 (0x31+0x40) |
| 0xFC1E | `kwp_req_subfn` | [med/diag_comm_boot] saved request sub-function/type byte |
| 0xFC1F | `kwp_resp_byte0` | [high/diag_comm_boot] first response data byte / NRC code when fc1d==0x7F |
| 0xFC20 | `kwp_resp_byte1` | [med/diag_comm_boot] response data byte 1 (e.g. seed/key byte) |
| 0xFC21 | `kwp_resp_byte2` | [med/diag_comm_boot] response data byte 2 |
| 0xFC22 | `kwp_resp_byte3` | [med/diag_comm_boot] response data byte 3 |
| 0xFC5C | `kwp_resp_ready` | [med/diag_comm_boot] response-pending/length flag (set to 3/6 when a response is queued) |
| 0xFC5D | `kline_init_state` | [high/diag_comm_boot] K-line slow-init state machine state (0..15) |
| 0xFC64 | `kline_p2_timing` | [med/diag_comm_boot] computed P2/inter-byte timing for the detected baud |
| 0xFC66 | `asc0_rx_state` | [high/diag_comm_boot] index into rx handler table 0x3BA (0..6) |
| 0xFC67 | `asc0_tx_state` | [high/diag_comm_boot] index into tx handler table 0x3C8 (0..7) |
| 0xFC78 | `tp_state_flags` | [med/diag_comm_boot] transport-protocol block-download state flags (tp_state_machine) |
| 0xFC7A | `tp_crc_acc0` | [low/diag_comm_boot] per-block CRC-16/A001 accumulator (download region 0) |
| 0xFC7C | `tp_crc_acc1` | [low/diag_comm_boot] per-block CRC-16/A001 accumulator |
| 0xFC7E | `tp_crc_acc2` | [low/diag_comm_boot] per-block CRC-16/A001 accumulator |
| 0xFC96 | `os_ms_counter` | [high/crank_isr] 1 ms counter from CC26 |
| 0xFCA8 | `boot_reset_status` | [high/os] boot self-test result: .0 WDT reset, .1 int RAM err, .2 ext RAM err, .4 byte test err |
| 0xFCAC | `kline_rx_timestamp` | [med/diag_comm_boot] timestamp of last rx byte (for P2/P3 timeout) |
| 0xFCC6 | `kwp_key_w0` | [med/diag_comm_boot] security key word 0 (kwp_key_algo) |
| 0xFCC8 | `kwp_key_w1` | [med/diag_comm_boot] security key word 1 |
| 0xFCCA | `kwp_key_w2` | [med/diag_comm_boot] security key word 2 (XOR-combined result) |
| 0xFCCC | `kwp_key_w3` | [med/diag_comm_boot] security key word 3 (XOR-combined result) |
| 0xFCD0 | `flash_unlock_key` | [high/nvm_immo] 4-byte 65 AC F0 5A unlock written before flash program, cleared after |
| 0xFD00 | `os_task_pending` | [high/os] pending task bit mask (bit15 = highest priority) |
| 0xFD02 | `os_task_enable` | [high/os] task enable mask (0xFFFF after init) |
| 0xFD04 | `os_task_overrun` | [high/os] task overrun flags (activated while pending) |
| 0xFD06 | `boot_mode_bits` | [med/diag_comm_boot] boot mode/request bits (bit4 app-present, bit9 resp-pending) |
| 0xFD0A | `diag_session_flags` | [med/diag_comm_boot] diagnostic-session / access flags (bit0 session active, bit6 granted) |
| 0xFD0C | `immo_line_flags` | [med/nvm_immo] immo bit-engine/line flags |
| 0xFD0E | `immo_flags` | [high/nvm_immo] central immo state flags (0x200 rx-arm, 0x40 got-code, 0x80 mismatch, 0x400 learned, 0x10 passed) |
| 0xFD58 | `eep_status_flags` | [med/nvm_immo] EEPROM health flags (0x1000 CRC-ok, 0x2000/0x4000 err/virgin, 0x0800 range err) |
| 0xFD5A | `os_flags` | [high/os] .8 tick pending, .9/.10/.11 queue A/B/C overflow, .12 init in progress, .13 cal programmed, .14 crank HW armed |
| 0xFD6E | `immo_status_word` | [med/nvm_immo] bit10 (0x400) = authorize copy of fdfc.0 |
| 0xFD9C | `dtc_status_array` | [med/diag_comm_boot] base of fault-status bit words (indexed by table 0x111178); confirmed copies at 0xFDE4/FDE8/FDEC/FDF0 |
| 0xFDB4 | `out_driver_image` | [high/sensors_idle_ac] SPI output driver image (bit10 A/C clutch, 11 main relay, 12 pump, 13/14 fans, 8 lamp) |
| 0xFDB6 | `io_p2_debounced` | [med/os] debounced P2 inputs (mask 0x3A8) |
| 0xFDCA | `sync_status` | [high/crank_isr] crank sync flag word (.9 synced, .7 stopped, .6 abort, .15 low-speed) |
| 0xFDD0 | `nvm_block_dtc` | [med/nvm_immo] 42-byte internal-RAM NVM block (DTC/fault & key-cycle counters, init by 0x11a00a) |
| 0xFDFA | `nvm_status_word` | [med/nvm_immo] 2-byte NVM status word (saved in group A) |
| 0xFDFC | `engine_authorize_flags` | [high/nvm_immo] bit0=authorized, bit1=learn-pending; redundant with e7a0-e7a3 |
| 0xFDFE | `kline_proto_flags` | [med/diag_comm_boot] protocol flags: ISO9141 vs KWP2000/fast-init selection |

## Calibration items (offset; file = 0x8000 + offset)

| Address | Name | Description |
| --- | --- | --- |
| 0x025E | `os_cal_025e_copy` | [low/os] byte copied to 0xF772 at init and every 64 ms |
| 0x025F | `sync_nocam_phase_enable` | [med/crank_isr] 1 = phase guess from stored phase + teeth before sync |
| 0x0260 | `sync_phase_source` | [med/crank_isr] 1 = use tooth-count phase (F773) not P8.1 |
| 0x0295 | `ac_request_delay` | [med/sensors_idle_ac] A/C on delay |
| 0x0296 | `ac_fan_speed_thr` | [med/sensors_idle_ac] 4 speeds 30/45/60/70 km/h for pressure fan stages |
| 0x029A | `ac_fan_hold_time` | [med/sensors_idle_ac] stage-3 fan hold |
| 0x029C | `ac_torque_min` | [med/sensors_idle_ac] E078 min (15), 0x29D max |
| 0x02C6 | `lam_adapt_add_default` | [med/fuel] default additive adaptive (128) |
| 0x02C7 | `lam_adapt_mul_default` | [med/fuel] default multiplicative adaptive (128) |
| 0x0335 | `fuel_options` | [med/fuel] bit1 double fuel, bit2 cut below min pulse |
| 0x0337 | `immo_option2` | [med/nvm_immo] secondary immo option, bit2 used by immo finalize (=0xC504) |
| 0x0338 | `ign_knk_opts` | [med/ignition] bit0 adaptive knock +3 mode, bit2 FD26.6 input, bit6 disables cyl trim |
| 0x033E | `ign_altmode_enable` | [high/ignition] bit0 enables 0x13C03E alt-map switch (0 here) |
| 0x0340 | `dwell_opts` | [med/ignition] bit2 selects 2D dwell maps |
| 0x0341 | `immo_option_byte` | [high/nvm_immo] immo options; bit5 (0x20)=1 disables immobilizer (=0x1210 here, immo active) |
| 0x0342 | `ac_option_bits` | [med/sensors_idle_ac] bit1 = A/C pressure sensor fitted (1), bit2 = fan/clutch option |
| 0x0345 | `ign_afterstart_ect_thr` | [med/ignition] coolant-at-start threshold 0x0680/0x06D1 (and E1E5 logic) |
| 0x0348 | `fuel_corr_e352_default` | [low/fuel] default E352 value (x256) |
| 0x0349 | `fuel_base_offset` | [low/fuel] additive base-fuel offset (x8) |
| 0x034E | `lam_o2_threshold` | [high/fuel] O2 rich/lean switching threshold (46) |
| 0x034F | `knk_fallback_retard` | [high/ignition] fixed retard 14 (5.25 deg) on knock-limit/sensor fault |
| 0x0350 | `ign_final_mode_opts` | [high/ignition] option bits of 0x12B8B4 (0 = normal path) |
| 0x0353 | `ign_fixed_adv_override_opt` | [med/ignition] bits0+1: advance = E26F (dead here, region reused by patch) |
| 0x0355 | `fan_coolant_on` | [med/sensors_idle_ac] 218 (~96 C) low fan; offsets 0x358/0x360/0x361/0x362/0x363/0x364/0x365 |
| 0x0356 | `fan_afterrun_on` | [med/sensors_idle_ac] 227 (~102 C) after-run fan |
| 0x0366 | `fan_idle_load_vals` | [med/sensors_idle_ac] fan idle air adds 0x366..0x36A |
| 0x037F | `lam_purge_ramp_rpm` | [med/fuel] purge fuel factor ramp rate vs RPM zoom |
| 0x039C | `ign_base_map` | [high/ignition] base advance RPM x load (normal) |
| 0x0450 | `ign_base_map_alt` | [high/ignition] base advance when FD50.8 (dormant), 63 = about TDC |
| 0x0504 | `ign_base_map_fd26` | [high/ignition] base advance when FD26.6 (A/D ch0 input) |
| 0x05B8 | `ign_base_map_alt_fd26` | [high/ignition] base advance FD50.8 && FD26.6 (dormant) |
| 0x066C | `ign_rpm_add_curve` | [high/ignition] additive advance over RPM (FD6C.6 && FD2E.B) |
| 0x0680 | `ign_afterstart_corr_map` | [med/ignition] after-start correction (value-128), coolant-at-start > 0x345 |
| 0x06D1 | `ign_afterstart_corr_map_cold` | [med/ignition] after-start correction, coolant-at-start <= 0x345 |
| 0x0722 | `ign_coolant_corr_map` | [high/ignition] coolant x load correction (value-128) |
| 0x07BB | `ign_base_map_fd50_0` | [high/ignition] base advance when FD50.0 (dormant, option 0x33A.7) |
| 0x086F | `fuel_ve_map` | [high/fuel] VE map RPM x MAP, factor (256+2v)/256 on base fuel |
| 0x0923 | `fuel_ve_map_alt` | [med/fuel] VE map used when FD50.9 |
| 0x09E4 | `pump_rpm_thr` | [med/sensors_idle_ac] 16 (512 rpm) |
| 0x09E5 | `pump_prime_time` | [med/sensors_idle_ac] key-on prime 0x80 |
| 0x09E6 | `ign_adv_offset_map` | [low/ignition] map for E0CA/E350 (all 0) |
| 0x0A3A | `fuel_corr_e352_map` | [low/fuel] target of E352 (RPM zoom x air charge), all 0 |
| 0x0A8C | `fuel_corr_e352_rate` | [low/fuel] E352 filter rate vs RPM |
| 0x0B3A | `fuel_crank_exit_rpm32` | [med/fuel] crank exit RPM/32 (19 = 608 rpm) |
| 0x0B3B | `fuel_cut_inhibit_after_start` | [med/fuel] overrun cut inhibit time vs coolant |
| 0x0B46 | `fuel_cut_map_frac` | [med/fuel] MAP < baro*k/256 counts as closed throttle |
| 0x0B47 | `fuel_cut_min_clt` | [med/fuel] min coolant for overrun cut (123) |
| 0x0B4E | `fuel_cut_entry_rpm32` | [med/fuel] entry RPM above idle target /32 (30 = 960 rpm) |
| 0x0B52 | `fuel_cut_exit_rpm32` | [med/fuel] resume RPM above idle /32 (27 = 864 rpm) |
| 0x0B55 | `fuel_cut_hold_rpm32` | [med/fuel] cut kept above idle + 16*32 rpm |
| 0x0B5C | `fuel_revlim_cold_timer` | [low/fuel] timer vs coolant-at-start for rev-limit set selection |
| 0x0B66 | `fuel_fullload_thresh_corr` | [low/fuel] full-load threshold correction vs RPM |
| 0x0B7A | `fuel_fullload_thresh` | [med/fuel] full-load MAP threshold vs RPM |
| 0x0B8E | `fuel_fullload_thresh_alt` | [med/fuel] full-load threshold when FD50.0 (all 0) |
| 0x0BA2 | `fuel_fullload_hyst` | [med/fuel] full-load detection hysteresis |
| 0x0D1F | `ign_spare_cyl_offsets` | [med/ignition] 0x0D1F..0x0D22 per-cyl offsets used only with 0x350.3/.2; spare (unused in this software) |
| 0x0D23 | `ign_fixed_adv` | [med/ignition] fixed advance 63 (0x350.3 path, dead) |
| 0x0D24 | `ign_mode_thresholds` | [med/ignition] 0x0D24..0x0D2E ignition-mode state-machine thresholds/ramps |
| 0x0E97 | `ign_out_f755` | [low/ignition] copied to F755 at output latch |
| 0x0E98 | `dwell_rpm_factor` | [high/ignition] dwell factor over RPM (x/128), axis 0x2770 |
| 0x0E9C | `dwell_ubatt_curve` | [high/ignition] dwell over battery voltage (x16 T1 ticks), axis 0x277A |
| 0x0EA4 | `ign_dwell_map` | [med/crank_isr] dwell map (battery x RPM/32), 64 us/bit |
| 0x0EF5 | `ign_dwell_map_alt` | [med/crank_isr] alternate dwell map |
| 0x1271 | `idle_target_min` | [med/sensors_idle_ac] 752 rpm floor (0x1272 864 rpm power steering cold, 0x1273/74 alt) |
| 0x1275 | `idle_target_ac` | [med/sensors_idle_ac] A/C idle target 848 rpm (0x1276 alt), ramp 0x1277/0x1278 |
| 0x127B | `idle_target_curve` | [high/sensors_idle_ac] idle rpm/16 vs coolant (17 pts, step 16) |
| 0x128C | `idle_target_curve_alt` | [med/sensors_idle_ac] idle target when FD24.2 |
| 0x129D | `ign_idle_adv_ect` | [med/ignition] idle advance over coolant |
| 0x12CC | `knk_recovery_step` | [high/ignition] fast retard decay step (2) |
| 0x12CD | `knk_adapt_decay_step` | [high/ignition] adaptive decay step (2) |
| 0x12CE | `knk_signal_divisor` | [med/ignition] integrator normalisation (64) |
| 0x12DA | `knk_ratio_offset` | [med/ignition] per-RPM-index offset [20] |
| 0x12EE | `knk_ratio_gain` | [med/ignition] per-RPM-index gain [20] |
| 0x1302 | `knk_ect_min` | [high/ignition] coolant min for detection (160) |
| 0x1303 | `knk_rpm_max` | [high/ignition] RPM/32 max for detection |
| 0x1307 | `knk_step_load_thr` | [high/ignition] 0x1307/0x1308 load thresholds selecting step tables |
| 0x1309 | `knk_step_map_lo` | [high/ignition] retard step intensity x RPM, low load (0) |
| 0x135A | `knk_step_map_mid` | [high/ignition] retard step, mid load |
| 0x13AB | `knk_step_map_hi` | [high/ignition] retard step, high load |
| 0x13FC | `knk_intensity_axis` | [high/ignition] knock intensity axis |
| 0x1406 | `knk_hiload_thr` | [high/ignition] load threshold per RPM index [20] for adaptive zone FD2C.F |
| 0x141A | `knk_retard_max` | [high/ignition] max fast retard (30 = 11.25 deg) |
| 0x141C | `knk_recovery_delays` | [med/ignition] recovery delay by knock count [5]; 0x1421 transient delay |
| 0x1423 | `knk_adapt_params` | [med/ignition] 0x1422..0x1426 adaptive delay/caps (12, 19) / spread (13) |
| 0x1427 | `knk_apply_ect_min` | [high/ignition] coolant min for applying retard |
| 0x1428 | `knk_limit_thr` | [high/ignition] fast retard >= 27 + knock -> fallback |
| 0x142A | `knk_window_start_cyl` | [high/ignition] window start per cylinder (0x142A/0x143E/0x1452/0x1466) [20 RPM idx] |
| 0x147A | `knk_window_start_load` | [high/ignition] window start add over load |
| 0x1483 | `knk_window_len` | [high/ignition] window length [20 RPM idx] |
| 0x1497 | `knk_freq_curve` | [high/ignition] band-pass code over RPM (0x1497/0x14A0/0x14A9 by load 0x14B2/0x14B3) |
| 0x14B4 | `knk_freq_cyl_ofs` | [high/ignition] per-cyl frequency offsets [4] |
| 0x14B8 | `knk_gain_cyl_ofs` | [high/ignition] per-cyl gain offsets [4] |
| 0x14BC | `knk_gain_map` | [high/ignition] gain code RPM x load |
| 0x1520 | `knk_int_tc` | [high/ignition] integrator time constant [20 RPM idx] |
| 0x1534 | `knk_chip_channel` | [high/ignition] channel select bits (1) |
| 0x1535 | `knk_freq_search_params` | [med/ignition] 0x1535..0x1542 frequency search (disabled) |
| 0x1555 | `lam_ol_default` | [med/fuel] open-loop lambda factor (0x99) |
| 0x1559 | `lam_cl_max_rpm32` | [high/fuel] closed loop below RPM/32 160 (5120 rpm) |
| 0x155E | `lam_cl_min_clt` | [high/fuel] closed loop min coolant |
| 0x1564 | `lam_bias_load` | [med/fuel] lambda bias vs load |
| 0x156D | `lam_bias_load_hot` | [med/fuel] lambda bias vs load when E281 high |
| 0x157B | `lam_int_rpm` | [high/fuel] integrator step vs RPM zoom |
| 0x1584 | `lam_int_load` | [high/fuel] integrator step factor vs load |
| 0x158F | `lam_pjump_rpm` | [high/fuel] P jump vs RPM zoom |
| 0x159A | `lam_pjump_trans_a` | [med/fuel] P jump during transient (0) |
| 0x15A3 | `lam_pjump_trans_b` | [med/fuel] P jump during transient (0) |
| 0x15AE | `lam_fullload_target` | [med/fuel] full-load lambda factor vs RPM (128 = 1) |
| 0x15C2 | `lam_fullload_target_alt` | [med/fuel] same, FD50.0 |
| 0x15DE | `lam_fullload_delay` | [med/fuel] full-load open-loop delay vs RPM zoom |
| 0x15EA | `lam_test_step_rpm` | [low/fuel] forced excursion step vs RPM (0) |
| 0x15F3 | `lam_test_step_load` | [low/fuel] forced excursion step vs load (0) |
| 0x1687 | `lam_heater1_map_limit` | [med/fuel] heater 1 off above this MAP vs RPM |
| 0x1693 | `lam_heater2_map_limit` | [low/fuel] heater 2 MAP limit vs RPM |
| 0x16AB | `load_air_charge_div` | [low/fuel] E434 / k -> E163 |
| 0x16AE | `load_flow_gain_rpm` | [low/fuel] throttle model gain vs RPM |
| 0x16B7 | `load_flow_gain_rpm_alt` | [low/fuel] same, FD72.13 |
| 0x16C0 | `load_pred_map_max` | [low/fuel] predicted MAP limit vs RPM |
| 0x16C9 | `load_lead_gain_load` | [low/fuel] MAP lead gain vs load |
| 0x16D2 | `load_lead_gain_decel` | [low/fuel] MAP lead gain vs RPM (falling) |
| 0x16DB | `load_lead_gain_accel` | [low/fuel] MAP lead gain vs RPM (rising) |
| 0x16E7 | `load_pred_curve` | [low/fuel] used by 131e9e for E42E |
| 0x1731 | `fuel_vacuum_corr_gain` | [low/fuel] E166 gain |
| 0x1733 | `crank_crank_rpm_vs_clt` | [med/crank_isr] substitute RPM vs coolant when not running |
| 0x173E | `ign_crank_ect_thr` | [high/ignition] coolant threshold warm/cold cranking curve |
| 0x173F | `ign_crank_adv_warm` | [high/ignition] cranking advance over RPM, warm |
| 0x1748 | `ign_crank_adv_cold` | [high/ignition] cranking advance over RPM, cold |
| 0x1751 | `crank_rpm_drop_thr` | [low/crank_isr] T180 high-byte limit for sudden-period-change flag |
| 0x1752 | `crank_map_filt_coef` | [low/crank_isr] MAP sync-sample filter coefficient vs RPM/32 |
| 0x175B | `ign_crank_adv_fixed` | [med/ignition] cranking advance when FD22.0 |
| 0x1B44 | `ign_cyl_trim` | [med/ignition] per-cylinder trims [4] (disabled by 0x338.6) |
| 0x1C60 | `ign_afterstart_decay` | [med/ignition] E1E5 decay step |
| 0x1CC6 | `fuel_restart_factor_curve` | [low/fuel] hot-restart start fuel factor |
| 0x1CFE | `ign_iat_corr_curve` | [med/ignition] IAT correction (value-128) |
| 0x1D0F | `ign_iat_corr_load_min` | [med/ignition] load threshold for IAT correction |
| 0x1D11 | `sens_iat_default` | [med/sensors_idle_ac] 96 (20 C); 0x1D10 limit 144 |
| 0x1D13 | `sens_coolant_default` | [med/sensors_idle_ac] 96 (20 C) limp; 0x1D12 warm-up target 208 |
| 0x1D4A | `inj_prime_default` | [low/fuel] priming pulse on sensor fault |
| 0x1D4B | `fuel_crank_baro_gain` | [med/fuel] cranking/prime altitude reduction |
| 0x1D4E | `inj_prime_clt` | [med/fuel] priming pulse vs coolant |
| 0x1D59 | `inj_prime_batt` | [med/fuel] priming battery correction |
| 0x1D62 | `fuel_crank_clt` | [high/fuel] cranking fuel vs coolant |
| 0x1D73 | `fuel_crank_rpm` | [high/fuel] cranking fuel factor vs RPM |
| 0x1D7C | `fuel_crank_decay` | [med/fuel] cranking fuel decay after start vs coolant |
| 0x1D8D | `fuel_crank_batt` | [med/fuel] cranking battery correction |
| 0x1D97 | `inj_eoi_angle_b` | [med/fuel] end-of-injection angle vs RPM (E237 = 255) |
| 0x1DAB | `inj_eoi_angle_a` | [med/fuel] end-of-injection angle vs RPM (E237 = 0) |
| 0x1DCE | `fuel_cut_resume_step` | [med/fuel] cylinder re-enable delay after overrun cut vs RPM/32 |
| 0x1DD8 | `inj_start_events` | [low/fuel] start-phase event count vs coolant |
| 0x1DE5 | `inj_cyl_trim` | [low/fuel] per-cylinder trims 0x1DE5..0x1DE8 (128) |
| 0x1DE9 | `inj_pair_split_b_map` | [low/fuel] pair split factor B (load x RPM) |
| 0x1E3A | `inj_pair_split_a_map` | [low/fuel] pair split factor A (load x RPM) |
| 0x1E8E | `inj_pair_split_a_clt2` | [low/fuel] pair split A vs coolant (FD6E.7) |
| 0x1E97 | `inj_pair_split_b_clt2` | [low/fuel] pair split B vs coolant (FD6E.7) |
| 0x1EA0 | `inj_pair_split_a_clt` | [low/fuel] pair split A vs coolant |
| 0x1EA9 | `inj_pair_split_b_clt` | [low/fuel] pair split B vs coolant |
| 0x1EB2 | `inj_pair_split_b_cold` | [low/fuel] pair split B vs enrichment (cold) |
| 0x1EBB | `inj_pair_split_a_cold` | [low/fuel] pair split A vs enrichment (cold) |
| 0x1EC7 | `fuel_film_mass_map_1` | [med/fuel] wall-film mass map, coolant band 1 |
| 0x1EE0 | `fuel_film_mass_map_2` | [med/fuel] wall-film mass map, band 2 |
| 0x1EF9 | `fuel_film_mass_map_3` | [med/fuel] wall-film mass map, band 3 |
| 0x1F12 | `fuel_film_mass_map_4` | [med/fuel] wall-film mass map, band 4 |
| 0x1F2B | `fuel_film_mass_map_5` | [med/fuel] wall-film mass map, band 5 |
| 0x1F44 | `fuel_film_tau_map_1` | [med/fuel] wall-film time constant map, band 1 |
| 0x1F5D | `fuel_film_tau_map_2` | [med/fuel] wall-film time constant map, band 2 |
| 0x1F76 | `fuel_film_tau_map_3` | [med/fuel] wall-film time constant map, band 3 |
| 0x1F8F | `fuel_film_tau_map_4` | [med/fuel] wall-film time constant map, band 4 |
| 0x1FA8 | `fuel_film_tau_map_5` | [med/fuel] wall-film time constant map, band 5 |
| 0x1FD2 | `fuel_film_gain_decel` | [med/fuel] film gain when film shrinks vs coolant |
| 0x1FE3 | `fuel_film_tau_decel` | [med/fuel] film time constant when film shrinks |
| 0x1FF4 | `fuel_film_crank_window` | [low/fuel] crank deadband window E02C vs coolant |
| 0x1FFD | `fuel_film_tipin_extra` | [low/fuel] E261 vs coolant after big tip-in |
| 0x2021 | `fuel_trans_as_add` | [low/fuel] alt transient add vs after-start timer (0) |
| 0x202A | `fuel_trans_as_sub` | [low/fuel] alt transient sub vs after-start timer (0) |
| 0x2037 | `fuel_afterstart_clt` | [med/fuel] after-start enrichment initial vs coolant |
| 0x2048 | `fuel_afterstart_hot_iat` | [med/fuel] after-start enrichment, hot restart, vs IAT |
| 0x205D | `fuel_afterstart_decay_period` | [med/fuel] decay step period vs coolant |
| 0x2068 | `fuel_afterstart_period_hot` | [med/fuel] decay period, hot restart |
| 0x2069 | `fuel_afterstart_decay` | [med/fuel] decay multiplier /256 (252) |
| 0x206D | `fuel_warmup_clt_alt` | [med/fuel] warm-up enrichment vs coolant (FD70.11 path) |
| 0x2076 | `fuel_warmup_clt` | [med/fuel] warm-up enrichment vs coolant (32 neutral) |
| 0x2089 | `fuel_warmup_load_map` | [med/fuel] warm-up load correction RPM x rel. MAP |
| 0x213D | `fuel_warmup_load_weight` | [med/fuel] weight of 0x2089 vs coolant |
| 0x214E | `fuel_fullload_enrich_map` | [med/fuel] full-load enrichment RPM x rel. MAP (32 neutral) |
| 0x2202 | `fuel_fullload_enrich_clt` | [med/fuel] full-load enrichment coolant term (128 neutral) |
| 0x2213 | `fuel_chargetemp_rpm` | [med/fuel] charge temp blend vs RPM |
| 0x2224 | `fuel_chargetemp_map` | [med/fuel] charge temp blend vs MAP |
| 0x222D | `fuel_chargetemp_offset` | [med/fuel] charge temp blend offset |
| 0x222E | `fuel_density_corr` | [med/fuel] density correction vs charge temp |
| 0x224E | `sens_tps_closed_max` | [med/sensors_idle_ac] max learned closed TPS (63) |
| 0x225B | `sens_tps_fullload_curve` | [med/sensors_idle_ac] full-load TPS threshold vs RPM |
| 0x2267 | `load_baro_idle_offset` | [low/fuel] MAP-to-baro offset at idle vs RPM |
| 0x2271 | `sens_tps_subst_curve` | [med/sensors_idle_ac] TPS substitute vs RPM |
| 0x227A | `fuel_alt_offset_gain` | [low/fuel] altitude fuel offset gain |
| 0x227D | `load_map_plaus` | [low/fuel] MAP plausibility limit |
| 0x2297 | `inj_deadtime_batt` | [high/fuel] dead time vs battery (x2 counts) |
| 0x22ED | `vss_nv_gear_thr` | [med/sensors_idle_ac] E282 threshold for FD50.0 (0x22EE off) - gear map, not A/C |
| 0x22F0 | `ign_altmode_params` | [med/ignition] 0x22F0..0x22FA thresholds/delays of alt-map switch |
| 0x22FB | `ign_altmode_enable_map` | [med/ignition] RPM x load enable map of alt-map switch (all 0) |
| 0x23E2 | `ign_spark_cut_test` | [low/crank_isr] spark-cut test enable/counts 0x23E2..0x23E5 |
| 0x24E6 | `ac_low_press_cut` | [high/sensors_idle_ac] 20 (0.44 V), hyst 0x24E8 |
| 0x24EA | `ac_high_press_cut` | [high/sensors_idle_ac] 280 (3.86 V), hyst 0x24EC |
| 0x2512 | `ac_fan_press_thr` | [high/sensors_idle_ac] 110/210/230 fan stage thresholds, hyst 0x2518 |
| 0x251A | `ac_high_load_thr` | [high/sensors_idle_ac] FD6C.13 on 120 / off 0x251C 90 |
| 0x2524 | `ac_press_diag_min` | [high/sensors_idle_ac] 1966 (0.15 V), max at 0x2526 62258 (4.75 V) |
| 0x2582 | `lam_purge_flow_map` | [med/fuel] purge flow word map RPM x MAP |
| 0x2742 | `fuel_revlim_alt` | [high/fuel] rev limit when FD50.0, 5500 rpm |
| 0x2744 | `fuel_revlim` | [high/fuel] rev limit, 6000 rpm |
| 0x2746 | `fuel_revlim_b` | [med/fuel] rev limit FD22.6 (E282 low), 6000 |
| 0x2748 | `fuel_revlim_c` | [med/fuel] rev limit FD22.6 (E282 high), 6000 |
| 0x274A | `fuel_revlim_hyst` | [high/fuel] rev limit hysteresis, 9 rpm |
| 0x274C | `fuel_revlim_warn` | [med/fuel] near-limit margin, 100 rpm (FD22.9) |
| 0x276A | `out_fuel_pulse_div` | [low/crank_isr] divisor for CC28 fuel pulse output |
| 0x27CC | `knk_threshold_alt` | [high/ignition] ratio threshold per cyl when FD6C.6 (words) |
| 0x27D4 | `knk_threshold` | [high/ignition] ratio threshold per cyl (words, 0x4000) |
| 0x27E0 | `knk_diag_open_thr` | [med/ignition] integrator min for sensor plausibility |
| 0x27E2 | `knk_diag_noise_curve` | [med/ignition] noise limit over RPM |
| 0x27F4 | `lam_cl_delay_clt` | [low/fuel] closed-loop wait (word curve) vs coolant |
| 0x2806 | `lam_ol_ramp` | [med/fuel] open-loop ramp step of E3D6 |
| 0x2808 | `lam_cl_min_pw` | [med/fuel] min E518 for closed loop |
| 0x2812 | `lam_int_window_lo` | [low/fuel] integrator boost window start vs coolant-at-start |
| 0x2834 | `lam_int_window_hi` | [low/fuel] integrator boost window end vs coolant-at-start |
| 0x288C | `lam_heater2_delay` | [low/fuel] heater 2 start delay vs coolant |
| 0x28B6 | `load_throttle_area` | [low/fuel] effective area vs throttle E26E |
| 0x28D8 | `load_iac_area` | [low/fuel] effective area vs idle valve position |
| 0x2E68 | `sens_coolant_curve` | [high/sensors_idle_ac] coolant NTC curve (axis 0x2E24) |
| 0x2EB4 | `inj_deadtime_base` | [high/fuel] dead time base, 133 counts |
| 0x2EB6 | `inj_pw_max_offset` | [low/fuel] offset for max pulse |
| 0x2EB8 | `inj_pw_min` | [high/fuel] min effective pulse, 133 counts |
| 0x2EBA | `inj_pw_small` | [med/fuel] small-pulse flag threshold |
| 0x2EBC | `inj_pw_test` | [low/fuel] fixed pulse when option 0x350.6 |
| 0x2EBE | `load_map_cap` | [med/fuel] base fuel MAP cap = (k - E7F8)*8, 256 = baro |
| 0x2ECC | `fuel_film_deadband_crank` | [med/fuel] transient deadband (start) vs coolant |
| 0x2EDE | `fuel_film_deadband_up` | [med/fuel] transient deadband vs coolant |
| 0x2EF0 | `fuel_film_deadband_down` | [med/fuel] transient deadband vs coolant |
| 0x2F02 | `fuel_film_tipin_thresh` | [low/fuel] big tip-in threshold vs coolant (word) |
| 0x2F64 | `sync_gap_ratio_max` | [med/crank_isr] word, max gap ratio /256 at low speed (0x200) |
| 0x2F66 | `sync_tooth_ratio_max` | [med/crank_isr] word, max tooth ratio /256 at low speed (0x126) |
| 0x3000 | `immo_sentinel_virgin` | [med/nvm_immo] reject/virgin sentinel code 0x7000 |
| 0x3002 | `immo_sentinel_reject` | [med/nvm_immo] reject sentinel code 0x7FFF |
| 0x3004 | `immo_eep_record_id` | [med/nvm_immo] immo EEPROM record id 0x404E |
| 0x3008 | `immo_ref_const` | [low/nvm_immo] default/reference constant 0x0375 (-> e007) |
| 0x3009 | `immo_min_code_bits` | [low/nvm_immo] minimum valid code-bit count 0x17 |
| 0x77F0 | `cal_cksum_record` | [med/diag_comm_boot] flash-tool region record {cksum16, 0x0001, start_far=0x10805E, end_far}; E3 only (E2 copy sits at end of used cal, file 0xFFE0). cksum word is NOT an ECU-recomputed A001/CCITT/sum -> tool-side, firmware does not enforce it |
| 0x7FF2 | `boot_app_valid_flag` | [high/diag_comm_boot] application-present flag; app runs only if value in 0xF0..0xFE (checked by boot_check_programmed) |
| 0x7FFE | `os_cal_programmed_word` | [med/os] flash 0x10FFFE != 0xFFFF -> FD5A.13 |
