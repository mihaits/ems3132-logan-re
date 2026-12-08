# EMS3132 E3 — symbol index

Generated from `re/e3/names/merged.tsv` (merge of `re/e3/names/*.json` by `re/tools/merge_names.py`) by `re/tools/gen_names_md.py`. Applied to the Ghidra project with `ApplyNames.java`. Confidence and source are in brackets. Clashes between sources: `re/e3/names/conflicts.txt`.

## Functions

| Address | Name | Description |
| --- | --- | --- |
| 0x0000A8 | `isr_vec2a_asc0_tx` | [high/b00] vector slot trap 0x2A (S0TINT): JMPS 0x35AA asc0_tx_isr; also entered by trap #0x2A from boot loop polling (0x3378) |
| 0x0000AC | `isr_vec2b_asc0_rx` | [high/b00] vector slot trap 0x2B (S0RINT): JMPS 0x3406 asc0_rx_isr; also trap #0x2B from boot loop (0x3370) |
| 0x000108 | `isr_vec42_xp2` | [high/e3_a1] vector slot trap 0x42 (XP2INT): JMPS 0x110318 -> E3 0x114A06; ported name isr_vec41_xp1 was wrong (slot 0x108 = 0x42*4) |
| 0x000110 | `isr_vec44_unused` | [high/e3_a1] vector slot trap 0x44: JMPS 0x110320, redirect is a self-loop in E2 and E3; ported name isr_vec43_xp3_unused was wrong |
| 0x000120 | `isr_vec48_trap_cc19_init` | [high/b00] sw trap slot 0x48 -> 0x110330 -> 0x11692A os_trap48_cc19_init; trap from init_vbat_params 0x118EB4 |
| 0x00017C | `isr_vec5f_trap_sync_reset` | [high/e3_a1] sw trap slot 0x5F -> 0x11038C -> E3 0x1140AA; trap #0x5F at crank_init 0x1179E4; not a function in the E3 export |
| 0x000180 | `isr_vec60_trap_cc22_seq_start` | [high/b00] sw trap slot 0x60 -> 0x110390 -> 0x116D42; trap at 0x118788 hw_init_spi_inputs |
| 0x000184 | `isr_vec61_trap_asc0_bank_clear` | [high/b00] sw trap slot 0x61 -> boot 0x3672 (clear ASC0 bank 0xFCD6 RL0/RH0/RL1, clear FD06.14); trap from kline_init_sm 0x2170/0x223E |
| 0x000188 | `isr_vec62_trap_spi_diag_debounce` | [high/b00] sw trap slot 0x62 -> 0x110398 -> 0x116D60; trap at 0x118774 (4 ms SPI refresh) |
| 0x00018C | `isr_vec63_trap_knock_init` | [high/b00] sw trap slot 0x63 -> 0x11039C -> 0x116812; trap at sync_gained 0x1136C8 |
| 0x000190 | `isr_vec64_trap_fatal_reset` | [high/b00] sw trap slot 0x64 -> 0x1103A0 -> 0x11BCCA fatal srst; traps in idle_stepper_isr_cc19 and os_fatal_64_a/b/c |
| 0x000198 | `isr_vec66_trap_fatal_reset` | [high/b00] sw trap slot 0x66 -> 0x1103A8 -> 0x11BCFE fatal srst; traps at 0x113944, 0x1166F2 (invalid state) |
| 0x0001F4 | `isr_vec7d_trap_inj_init` | [high/b00] sw trap slot 0x7D -> 0x110404 -> 0x114E3E injector compare re-arm; traps at 0x113592, stub 0x117EAC |
| 0x0001F8 | `isr_vec7e_trap_ign_sync_init` | [high/b00] sw trap slot 0x7E -> 0x110408 -> 0x1159DE; traps at 0x1136C0, 0x113D84, stub 0x117D74 |
| 0x0001FC | `isr_vec7f_trap_1ms_ign` | [high/b00] sw trap slot 0x7F -> 0x11040C -> 0x115B18 (1 ms ignition routine); trap at 0x116376 in isr_cc26_tick_1ms |
| 0x000200 | `boot_export_table` | [high/b00] DATA not code: word 0xE206 + 15 far ptrs to boot services (0x323E,0x2810,0x269C erase,0x24CC program,0x1E0C,0x1DF2,0x1D78,0x1DA6,0x3230,0x33D0x2,0x2BD2 crc16_a001,0x33D2x2,0x3F28 blank) used by app via extp #0 |
| 0x000400 | `kwp_session_start_hook` | [high/b00] KWP link established: boot_session_reset; in app mode far-call 0x110472 -> 0x122812 |
| 0x000416 | `kwp_dispatch_request` | [high/b00] handle one received request: boot dispatcher 0x4B8; unhandled -> NRC 0x11 (boot) or app dispatcher 0x122868 via 0x110476 |
| 0x00043A | `kwp_session_end_hook` | [high/b00] KWP link teardown: app mode far-call 0x11047A -> 0x1228B0; boot mode -> 0x5EE wipe + srst |
| 0x000452 | `kwp_post_response_hook` | [high/b00] after response sent (FD06.9): clear FD06.9, boot mode run deferred action 0x624, app mode call 0x11047E (rets) |
| 0x00046C | `kwp_send_neg_resp` | [high/b00] negative response in place: fc1e=SID, fc1d=0x7F, fc1f=NRC(r12), fc5c=3 |
| 0x00048A | `boot_session_reset` | [high/b00] clear FD0A.0-5/.8, fcb0/fcb1/fcb2; if cal 0x7FF0 != 0xFF load security retry delay fca6=1250 |
| 0x0004B8 | `kwp_boot_service_dispatch` | [high/b00] table dispatcher: service table 0x36A (8 x {SID,n,farptr}) -> 6-byte subentries {sub,flags,len,pad,handler}; flags b0 boot-only, b1 wildcard, b2 delegate to app, b3 no length check; returns handled flag |
| 0x000502 | `kwp_boot_service_dispatch_frag502` | [high/b00] not a function: tail of 0x4B8 split by Ghidra (bset r9.0 reached by fall-through from 0x500) |
| 0x0005EE | `boot_session_end_wipe_reset` | [high/b00] boot mode: zero preserved RAM 0xE7A0-0xE7BF and 0xFDFC-0xFDFF (authorization mirrors, proto flags) then srst via 0x19EE |
| 0x000624 | `boot_post_response_action` | [high/b00] run deferred action fcb2: 1 flash erase 0x1368, 2 jump to downloaded RAM routine 0xE014 (via 0x13E8), 3 clear FD06.8 (0x13EE); then fcb2=0 |
| 0x000652 | `boot_mem_check_result` | [high/b00] completion callback of memory-CRC engine 0x2810 (was misnamed boot_send_response): updates routine-0x82 status fcb1 from fc78 result bits, chains app->cal stage, sets FD0A.5; else calls app 0x12A5C2 self-test reporter |
| 0x0006CC | `crc16_ccitt` | [high/b00] CRC-16 poly 0x8408 reflected, init 0xFFFF, no xorout, over r13 bytes at near ptr r12; callers check X.25 residue 0xF0B8 |
| 0x000714 | `boot_memcpy_far_to_near` | [high/b00] copy r15 bytes from far r13:r12 to near r14 (near ret) |
| 0x000732 | `boot_flash_write_byte` | [high/b00] program byte r14 at far r13:r12 via 0x2E70 using buffer fc27; needs flash key fcd2/fcd3=F0/5A; returns FD06.0 |
| 0x000752 | `boot_progrec_write_marker` | [high/b00] program byte r14 at programming-history record (r13:r12)+0x2D (0x5C valid / 0x00 failed) |
| 0x000778 | `kwp_resp_74` | [high/b00] positive requestDownload response {0x74, r12}, fc5c=2 |
| 0x00078E | `boot_progrec_last_index` | [high/b00] index 0..7 of last used 0x30-byte programming-history record at 0x3D74 (record i+1 status byte +0x2D == 0xFF ends) |
| 0x0007BC | `boot_mark_programmed` | [high/b00] write 0xF0 to cal 0x7FF2 (flash 0x10FFF2), clear FD0A.5 and flash key, respond {0x74,code} |
| 0x0007E0 | `boot_flash_erase_group` | [high/b00] erase sector group r12 (0 cal 32K, 1 EEPROM 2x8K, 2 program 3x64K, 3 none) unless blank; group 0 first clears cal 0x7FF2; returns 1 ok |
| 0x000816 | `kwp_rdlid80_ecu_ident` | [high/b00] SID 0x21 LID 0x80: 24-byte ident (app callback 0x12298A via cal pointer list 0x1153E0 + 5 bytes from record 0x3D7D) or zeros if not programmed |
| 0x00089C | `kwp_rdlid_prog_history` | [high/b00] SID 0x21 LID 0xF0-0xFF: return 24-byte half of a programming-history record at 0x3D74 (F0/F1 first record, F2-FF newest-n); read only (was kwp_rw_param) |
| 0x0009B0 | `kwp_rdlid_sw_ident` | [high/b00] SID 0x21 LID 0x9A-0x9C (boot-only, needs FD0A.8): ID strings from boot 0x3F00-0x3FE5, app 0x110040, cal 0x10804E |
| 0x000B02 | `kwp_security_request_seed` | [high/b00] securityAccess requestSeed levels 0x81/0xFD: preconditions FDFE.0, !FD0A.0, fca6==0, app permission; returns 4-byte seed, sets FD0A.0/.6, fc19=0x20; in app mode hands over to boot_main_loop (function level only) |
| 0x000BF8 | `kwp_security_send_key` | [high/b00] securityAccess sendKey levels 0x82/0xFE: compare via 0x1534/0x18A0; grant FD0A.1 or FD0A.8; on failure write 0x00 to cal 0x7FF0 and NRC 0x35; reload fca6 (function level only) |
| 0x000CD4 | `kwp_routine81_flash_erase` | [high/b00] SID 0x31 routine 0x81: option 0x81/0x82 (len 5, needs FD0A.1) schedule erase action (0x82 includes program area, FD0A.7); option 0x01 returns status fcb0 |
| 0x000D6A | `kwp_routine82_mem_check` | [high/b00] SID 0x31 routine 0x82: option 0 start flash CRC check (fcb1=1, fc78=0x80); option 1 return fcb1 (1 run, 2 pass, 4 cal bad, 8 app bad) |
| 0x000E06 | `kwp_checksum_routine` | [high/b01] SID 0x31 routine 0xFA (boot only, needs FD0A.8): check 'MT' at RAM E012, crc16_a001(init=word E012, [farptr E004 .. word E008]) == word E000 -> resp 71 FA 01, fcb2=2 (run RAM routine E014); else NRC 0x22/0x40 |
| 0x000EDA | `kwp_flash_write_block` | [high/b01] SID 0x34 sub 0x81/0x82: program <=48 bytes to flash cal [0x8000,0xFFEF] (0x82 also program 0x10000-0x3FFFF); frame CCITT residue 0xF0B8; needs FD0A.1 + erased FD0A.2/.3; resp 74 02/04/0A (was kwp_transfer_data: not SID 0x36) |
| 0x000FCA | `kwp_write_prog_record` | [high/b01] SID 0x34 sub 0x83: write 48-byte programming record into first free of 7 slots at boot flash 0x3DA4 (+0x2D=0x5C valid), then set cal 0x7FF2=0xF0 (programmed); resp 74 02/04/08 |
| 0x0010CA | `kwp_write_sec_param` | [high/b01] SID 0x34 sub 0x88: program the 2-byte security parameter word at boot flash 0x3D72/0x3D73; resp 74 02/04 |
| 0x00115C | `kwp_read_memory` | [high/b01] SID 0x35 sub 0x80 (requestUpload): read N<=48 bytes from cal [0x8000,0xFFEF], [0xFFF0,0xFFF7] or program [0x10000,0x3FFFF]; resp 75 80 addr N data ~crc16_ccitt; needs FD0A.1 (+app hook 0x11049E in app mode). Was mislabelled flash program/erase |
| 0x001258 | `kwp_write_ram` | [high/b01] SID 0x3D writeMemoryByAddress: write <=48 bytes to RAM 0xE000-0xE1FF (RAM-routine download area); needs FD0A.8; resp 7D |
| 0x00133C | `kwp_stop_communication` | [high/b01] SID 0x82 stopCommunication: resp C2, set FD06.6 -> session ends after response (boot: CPU reset) |
| 0x00134E | `kwp_tester_present` | [high/b01] SID 0x3E testerPresent: resp 7E |
| 0x00135E | `kwp_nrc_subfn_not_supported` | [high/b01] catch-all sub-table entry: NRC 0x12 |
| 0x001368 | `boot_job_erase_flash` | [high/b01] post-response job 1 (fcb2==1, after 31 81 8x F0 5A): copy fc20/fc21 to unlock fcd2/fcd3, erase cal 0x8000-0xFFFF + NVM 0x4000-0x7FFF (+program 0x10000-0x3FFFF if FD0A.7); invalidates cal 0x7FF2; status fcb0 1/2/4/8 |
| 0x0013E8 | `boot_job_exec_ram_routine` | [high/b01] post-response job 2 (fcb2==2): jmps 0x00E014, run the RAM routine downloaded by SID 0x3D and verified by 0xE06 |
| 0x0013EC | `boot_ret_stub_13ec` | [high/b01] unreferenced lone ret (padding/empty function) |
| 0x0013EE | `boot_job_handover_done` | [high/b01] post-response job 3 (fcb2==3): clear FD06.8 (app->boot K-line hand-over finished) |
| 0x0013F2 | `kwp_get_seed` | [med/b01] security-access seed generator (function level): from ms counter FC96 and boot-flash constant word 0x3DA2/3 (=0x13F6, not a buffer); seed in FCB6/FCB8, returned r4/r5 |
| 0x001476 | `kwp_key_calc_lvl1` | [high/b01] computes expected level-1 key (sub 0x81/0x82) into FCBE/FCC0 from seed FCB6/FCB8 and param word 0x3D72 (function level). Was kwp_seed_helper: it computes the key, not the seed |
| 0x001534 | `kwp_key_check_lvl1` | [high/b01] compare received key r12/r13 with FCC0/FCBE; RL4=1 if equal (sendKey 0x82) |
| 0x001558 | `kwp_key_lvl1_mix_a` | [high/b01] level-1 key mixing step A (function level): FCC2 -> FCC4 using saturating lib ops |
| 0x0015DA | `kwp_key_lvl1_mix_b` | [high/b01] level-1 key mixing step B (function level): FCC2 -> FCC4 using saturating lib ops |
| 0x00165A | `lib_mul_sat_s16` | [high/b01] saturating multiply r12(signed)*r13(unsigned) -> r4 clamped to 0x8000..0x7FFF |
| 0x0016A2 | `lib_div_s32_s16_sat` | [high/b01] saturating signed divide r13:r12 / r14 -> r4 (0x7FFF/0x8000 on overflow or /0) |
| 0x0016DE | `boot_rets_stub_16de` | [high/b01] unreferenced lone rets (padding/empty function) |
| 0x0016E0 | `lib_sub_sat_s16` | [high/b01] saturating signed subtract r4 = r12 - r13 |
| 0x0016FC | `lib_add_sat_s16` | [high/b01] saturating signed add r4 = r12 + r13 |
| 0x001712 | `boot_rets_stub_1712` | [high/b01] unreferenced lone rets (padding/empty function) |
| 0x001714 | `kwp_key_algo` | [high/b01] computes expected level-2 key (sub 0xFD/0xFE) into FCCA/FCCC (intermediates FCC6/FCC8) (function level) |
| 0x0018A0 | `kwp_key_check_lvl2` | [high/b01] compare received key r12/r13 with FCCA/FCCC; RL4=1 if equal (sendKey 0xFE) |
| 0x0018B4 | `kwp_key_xform2` | [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 2) (function level) |
| 0x001900 | `kwp_key_xform1` | [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 1) (function level) |
| 0x00194C | `kwp_key_xform0` | [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 0) (function level) |
| 0x001998 | `lib_popcount32` | [high/b01] count set bits of r13:r12 -> RL4 |
| 0x0019C2 | `boot_decide` | [high/b01] cal 0x7FF2 in F0..FE -> fc19=0x10, far-jump app init 0x118576 (ptr 0x110416); else fc19=0x30, boot_main_loop |
| 0x0019EE | `boot_software_reset` | [high/b01] srst (from boot session end 0x5EE and from flash write with bad unlock pair 0x2E70) |
| 0x0019F4 | `boot_reset_entry` | [med/b01] reset vector: CP/DPP/SYSCON/ADDRSEL/BUSCON/stack init, GPR test, SYSCON verify, WDT 0xB601, int RAM F626-FDF8 + ext RAM E000-E77E march test (clears), byte-lane test EF17-EFFE; status r15 -> FCA8/FCAA; jmpa boot_decide |
| 0x001BE0 | `boot_ram_march_test` | [high/e3_a1] code block inside boot_reset_entry: RAM test r0..r1, failure bit r2 into r15, return via jmpi [r3] |
| 0x001C66 | `boot_bytelane_test` | [high/e3_a1] code block inside boot_reset_entry: byte-lane test of 16-byte lines r0+0x10..r1, failure bit r2 into r15, return via jmpi [r3] |
| 0x001D24 | `boot_pad_nop_1d24` | [high/e3_a1] NOT a function: 41 NOP words 0x1D24-0x1D75 (E3 padding after the shorter reset code), runs into reti 0x1D76 |
| 0x001D76 | `boot_reti_stub_1d76` | [high/e3_a1] lone reti, unreferenced default ISR stub (same as E2) |
| 0x001D78 | `kline_io_setup` | [high/e3_a1] K-line pins/ASC0 set-up and session-resume decision; export slot 0x21A (E3 export name FUN_001d78) |
| 0x001DA6 | `kline_io_setup2` | [med/b01] resume live session at 10417 Bd (state 13, rx 4, tx 2, 5.1 s timeout) if FD06.B, else end session (FDFE.3) or restart idle detection (204 ms) |
| 0x001DF2 | `kline_init_tick` | [high/b01] 4 ms K-line tick (boot loop / app task9 hook via API 0x216): session timeout prescaler 0x249E, one-shot delay fc64 -> kline_init_sm |
| 0x001E0C | `kline_init_sm` | [high/b01] K-line link-layer state machine (16 states, table 0x39A): idle detect, 5-baud address on P3.11+P3.7 (0x7A/0xFA/0x33), sync 55 + keybytes D0/E9 8F, ~addr ack, session timeout, request->dispatch->response turnaround, stopComm; triggered by 4 ms delay or task bit 11 |
| 0x00244A | `kline_session_end` | [high/b01] end K-line session: disable ASC0 rx/tx ints, session-end hook (boot: clear E7A0-E7BF/FDFC-FDFF and SRST), clear FDFE.3/fc62/fc63/FD00.11/FD06.8, state 0 |
| 0x002480 | `kline_restart_detect` | [high/b01] abort link attempt: disable ASC0 ints, clear FD00.11, state 0, fc5e=P3.7, fc64=r12 (4 ms ticks) |
| 0x00249E | `kwp_p3_timeout_tick` | [med/b02] 4 ms two-stage down-counter fc62(0x3F)/fc63(0x14) ~5.12 s K-line session timeout; on expiry calls kline_init_sm |
| 0x0024CC | `boot_flash_program` | [high/b02] copies RAM word-program routine 0x2FC0 to 0xE000 and programs fc92 bytes from fc90 to fc8c (write window 0x14xxxx); result fd06.0; wipes 0xE000-0xE137 |
| 0x00269C | `boot_flash_erase_sector` | [high/b02] copies RAM sector-erase routine 0x30F8 to 0xE000 and erases sector at fc8c; result fd06.1, time fc94; fcd1=0x96 variant aborts (SRST) if AN13 key voltage returns |
| 0x0027DA | `boot_flash_program_args` | [high/b02] stores r13:r14->fc8c/8e, r12->fc90, r15->fc92 and calls boot_flash_program |
| 0x0027FC | `boot_flash_erase_args` | [high/b02] stores r12:r13->fc8c/8e and calls boot_flash_erase_sector |
| 0x002810 | `cks_bg_verify_step` | [high/b02] background CRC-16/A001 verifier (1 byte/call) of boot (0x3EF4 stamp), program (table 0x110010) and cal (table 0x10FFE0) areas, ASCII init words via app header ptrs; status in fc78. Replaces wrong name tp_state_machine |
| 0x002BD2 | `crc16_a001` | [high/b02] CRC-16 poly 0xA001 reflected over far buffer (r12 init, r13:r14 ptr, r15 len); also boot export 0x22E used by app NVM |
| 0x002C22 | `crc16_a001_byte` | [high/b02] fold byte at far r12:r13 into CRC-16/A001 accumulator word at near ptr r14 (fc7a/fc7c/fc7e); earlier desc of 0x108000 accumulator was wrong |
| 0x002C54 | `boot_check_programmed` | [high/b02] cal 0x7FF2: <0xF0 ->0xFF, ==0xFF ->1, 0xF0..0xFE ->0 (run app) |
| 0x002C76 | `boot_flash_region_blank` | [high/b02] region 0 cal 0x8000/32K, 1 EEPROM 0x4000+0x6000 (8K each), 2 program 0x10000/0x20000/0x30000; returns 1 if all 0xFF; region 3 (boot) -> 0 |
| 0x002D1A | `boot_flash_region_erase` | [high/b02] erases every AM29F200B sector of region 0/1/2 with keys 65/AC; returns 1 if all erased; region 3 (boot sector) never erased |
| 0x002DBA | `boot_addr_range_valid` | [high/b02] block [addr,addr+len-1] inside class 0 cal 0x8000-0xFFEF, 1 cal tail 0xFFF0-0xFFF7, 2 program 0x10000-0x3FFFF -> 1 |
| 0x002E70 | `boot_flash_write` | [high/b02] flash write entry (r12:r13 dst, r14 src, r15 len) with keys 65/AC; SRST if fcd2/fcd3 not F0/5A afterwards; returns fd06.0 |
| 0x002EC0 | `boot_read_mem` | [high/b02] copy r15 bytes from logical address r12:r13 (0x8000..0x107FFF remapped +0x100000) to near buffer r14 |
| 0x002F20 | `boot_flash_blank_check` | [high/b02] returns 1 if r14:r15 bytes from logical r12:r13 are all 0xFF; WDTCON 0x6D01 during scan |
| 0x003230 | `kwp_sa_delay_tick` | [med/b02] 8 ms decrement of fca6 (security-access lockout delay, loaded 0x4E2 = 10 s); boot export 0x222 |
| 0x00323E | `boot_main_loop` | [high/b02] boot loop: T1 1 ms tick, 4/8 ms K-line and WDT service, AN13 key-off -> drop main relay P6.6 then SRST on key-on, ASC0 polled via TRAP 0x2B/0x2A, cks_bg_verify_step each pass |
| 0x003382 | `boot_stub_ret_3382` | [high/b02] lone RET, unreferenced (dead) |
| 0x003384 | `boot_t1_init` | [high/b02] T1REL=0, T1IC=0, T01CON hi=0x43: T1 running, 4 us/tick at 16 MHz. Replaces wrong name boot_asc0_init |
| 0x003396 | `boot_adc_key_sample` | [high/b02] 1 ms: accumulate AN13 (ignition key voltage) into fc6c, every 8 samples fc6e=avg; restarts ADC. Replaces wrong name boot_tick_helper |
| 0x0033D0 | `boot_svc_stub_rets` | [high/b02] empty RETS behind reserved boot exports 0x226/0x22A |
| 0x0033D2 | `boot_svc_stub_clear_byte` | [high/b02] writes 0 to byte at far r12:r13, returns 0; target of unused boot exports 0x232/0x236 |
| 0x0033DC | `far_call_trampoline` | [high/b02] push r5; push r4; rets -- far jump/call to r5:r4 |
| 0x0033E2 | `load_far_ptr` | [high/b02] read dword at far r4:r5 into r10(lo)/r11(hi) |
| 0x0033F0 | `lib_near_to_far` | [high/b02] convert DPP-relative near address r4 to linear r4(offset)/r5(segment) using DPPn; 0x16 bytes. Replaces wrong name kwp_key_buf6 |
| 0x003406 | `asc0_rx_isr` | [high/b02] ASC0 rx ISR (bank CP=0xFCD6), dispatch fc66 (<=6) via table 0x3BA = 3428,343E,3452,345E,3474,3504,35A8; shared by app via vector 0xAC |
| 0x003428 | `asc0_rx_st0_line_busy` | [high/b02] rx state 0: disable receiver, timestamp fcac, raise K-line event fd00.11 |
| 0x00343E | `asc0_rx_st1_store_byte` | [high/b02] rx state 1: store byte in fc65, fc66=2, raise K-line event (init answer) |
| 0x003452 | `asc0_rx_st2_discard` | [med/b02] rx state 2: read and discard one byte (echo), fc66=0 |
| 0x00345E | `asc0_rx_st3_first_byte` | [high/b02] rx state 3: store byte in fc65, set fd06.15, fc66=4 (header), raise K-line event |
| 0x003474 | `asc0_rx_hdr` | [high/b02] rx state 4 (not 5): KWP header window, source 0xF1, fmt 0x80 phys / 0xC0+tgt 0x33 in OBD mode, len 1..63 -> fc5c, buffer 0xFC1D, fc66=5 |
| 0x003504 | `asc0_rx_data` | [high/b02] rx state 5 (not 6): data into 0xFC1D.., checksum + target check (0x33 / 0x7A / 0xFF), fd06.13 request ready, receiver off, K-line event |
| 0x0035A8 | `asc0_rx_st6_null` | [high/b02] rx state 6 / clamp: RET |
| 0x0035AA | `asc0_tx_isr` | [high/b02] ASC0 tx ISR (bank 0xFCD6), dispatch fc67 (<=7) via table 0x3C8 = 35CC,35D4,35EC,3600,3626,363A,3646,3670 |
| 0x0035CC | `asc0_tx_st0_to_rx` | [high/b02] tx state 0: tx IRQ off, receiver + rx IRQ on |
| 0x0035D4 | `asc0_tx_st1_init_done` | [med/b02] tx state 1: end of init transmission; fd06.15 = !fdfe.2, fc67=2, receiver on |
| 0x0035EC | `asc0_tx_st2_target` | [high/b02] tx state 2: send target 0xF1, checksum seed len+0x71 (fmt 0x80/len + 0xF1) |
| 0x003600 | `asc0_tx_st3_source` | [high/b02] tx state 3: send source (fc6a in OBD mode, else 0x7A), set up r2=0xFC1D, RL0=fc5c |
| 0x003626 | `asc0_tx_st4_data` | [high/b02] tx state 4: send [r2+], update checksum, -> state 5 when done |
| 0x00363A | `asc0_tx_st5_checksum` | [high/b02] tx state 5: send checksum RH1, -> state 6 |
| 0x003646 | `kwp_tx_st6_frame_done` | [high/b03] ASC0 tx state 6: after last (checksum) byte sent: tx IE off, timestamp FCAC, tx state=2, clear hdr regs, enable rx+REN, activate task 11 |
| 0x003670 | `kwp_tx_st7_idle` | [high/b03] ASC0 tx state 7 (clamp target, never set): bare ret |
| 0x003672 | `isr_trap61_kwp_rx_hdr_reset` | [high/b03] trap 0x61 (from kline_init_sm): in ASC0 bank 0xFCD6 clear RL0/RH0/RL1 header shift regs, clear dead flag FD06.14 |
| 0x00368A | `isr_vec02_nmi_boot` | [high/b03] boot trap 2 (NMI) entry: jmpr 0x369A (+dead reti) |
| 0x00368E | `isr_vec04_stkof_boot` | [high/b03] boot trap 4 (stack overflow) entry: jmpr 0x369A (+dead reti) |
| 0x003692 | `isr_vec06_stkuf_boot` | [high/b03] boot trap 6 (stack underflow) entry: jmpr 0x369A (+dead reti) |
| 0x003696 | `isr_vec0a_classb_boot` | [high/b03] boot trap 0xA (class B hw trap) entry: jmpr 0x369A (+dead reti) |
| 0x00369A | `boot_hwtrap_record_reset` | [high/b03] common hw-trap handler: DPP3=3, 0xE7FE=TFR, WDTCON=0xFF00 (32us), delay, srst (WDT reset normally first) |
| 0x110214 | `isr_vec01_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x01: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110218 | `isr_vec02_nmi_app_unused` | [high/e3_a2] app redirect slot for vector 0x02: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11021C | `isr_vec03_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x03: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110220 | `isr_vec04_stkof_app_unused` | [high/e3_a2] app redirect slot for vector 0x04: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110224 | `isr_vec05_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x05: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11022C | `isr_vec07_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x07: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110230 | `isr_vec08_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x08: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110234 | `isr_vec09_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x09: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11023C | `isr_vec0b_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x0B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110240 | `isr_vec0c_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x0C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110244 | `isr_vec0d_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x0D: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110248 | `isr_vec0e_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x0E: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11024C | `isr_vec0f_reserved_hang` | [high/e3_a2] app redirect slot for vector 0x0F: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110250 | `isr_vec10_cc0_redirect` | [high/e3_a2] app redirect slot for vector 0x10: JMPS 0x1164B2 (isr_cc0_knock_window) [E3 export name was shifted by one slot] |
| 0x110254 | `isr_vec11_cc1_redirect` | [high/e3_a2] app redirect slot for vector 0x11: JMPS 0x114E70 (isr_cc1_ign_coil_a) [E3 export name was shifted by one slot] |
| 0x110258 | `isr_vec12_cc2_redirect` | [high/e3_a2] app redirect slot for vector 0x12: JMPS 0x11541E (isr_cc2_ign_coil_b) [E3 export name was shifted by one slot] |
| 0x11025C | `isr_vec13_cc3_unused_hang` | [high/e3_a2] app redirect slot for vector 0x13: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110260 | `isr_vec14_cc4_redirect` | [high/e3_a2] app redirect slot for vector 0x14: JMPS 0x116C30 (isr_cc4_freq_capture) [E3 export name was shifted by one slot] |
| 0x110264 | `isr_vec15_cc5_unused_hang` | [high/e3_a2] app redirect slot for vector 0x15: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110268 | `isr_vec16_cc6_redirect` | [high/e3_a2] app redirect slot for vector 0x16: JMPS 0x116830 (isr_cc6_speed_capture) [E3 export name was shifted by one slot] |
| 0x11026C | `isr_vec17_cc7_redirect` | [high/e3_a2] app redirect slot for vector 0x17: JMPS 0x117752 (isr_cc7_pwm_capture) [E3 export name was shifted by one slot] |
| 0x110270 | `isr_vec18_cc8_redirect` | [high/e3_a2] app redirect slot for vector 0x18: JMPS 0x115A5E (isr_cc8_dwell_limit) [E3 export name was shifted by one slot] |
| 0x110274 | `isr_vec19_cc9_redirect` | [high/e3_a2] app redirect slot for vector 0x19: JMPS 0x115A8E (isr_cc9_dwell_limit) [E3 export name was shifted by one slot] |
| 0x110278 | `isr_vec1a_cc10_unused_hang` | [high/e3_a2] app redirect slot for vector 0x1A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11027C | `isr_vec1b_cc11_redirect` | [high/e3_a2] app redirect slot for vector 0x1B: JMPS 0x11432C (isr_cc11_inj2) [E3 export name was shifted by one slot] |
| 0x110280 | `isr_vec1c_cc12_redirect` | [high/e3_a2] app redirect slot for vector 0x1C: JMPS 0x114432 (isr_cc12_inj3) [E3 export name was shifted by one slot] |
| 0x110284 | `isr_vec1d_cc13_redirect` | [high/e3_a2] app redirect slot for vector 0x1D: JMPS 0x114120 (isr_cc13_inj0) [E3 export name was shifted by one slot] |
| 0x110288 | `isr_vec1e_cc14_redirect` | [high/e3_a2] app redirect slot for vector 0x1E: JMPS 0x114226 (isr_cc14_inj1) [E3 export name was shifted by one slot] |
| 0x11028C | `isr_vec1f_cc15_redirect` | [high/e3_a2] app redirect slot for vector 0x1F: JMPS 0x114042 (isr_cc15_crank_tooth) [E3 export name was shifted by one slot] |
| 0x110290 | `isr_vec20_t0_unused_hang` | [high/e3_a2] app redirect slot for vector 0x20: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110294 | `isr_vec21_t1_redirect` | [high/e3_a2] app redirect slot for vector 0x21: JMPS 0x116376 (isr_t1_overflow) [E3 export name was shifted by one slot] |
| 0x110298 | `isr_vec22_t2_unused` | [high/e3_a2] app redirect slot for vector 0x22: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11029C | `isr_vec23_t3_unused` | [high/e3_a2] app redirect slot for vector 0x23: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102A0 | `isr_vec24_t4_pec_only` | [high/e3_a2] app redirect slot for vector 0x24: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102A4 | `isr_vec25_t5` | [high/e3_a2] app redirect slot for vector 0x25: JMPS 0x113FD0 (isr_t5_stall_watchdog) [E3 export name was shifted by one slot] |
| 0x1102A8 | `isr_vec26_t6` | [high/e3_a2] app redirect slot for vector 0x26: JMPS 0x113F48 (isr_t6_gap_tooth) [E3 export name was shifted by one slot] |
| 0x1102AC | `isr_vec27_crint_pec_only` | [high/e3_a2] app redirect slot for vector 0x27: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102B0 | `isr_vec28_adc_pec_only` | [high/e3_a2] app redirect slot for vector 0x28: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102B4 | `isr_vec29_adc_inject` | [high/e3_a2] app redirect slot for vector 0x29: JMPS 0x1140BC (adc_isr_inject_done) [E3 export name was shifted by one slot] |
| 0x1102B8 | `isr_vec2a_s0t_dead` | [high/e3_a2] app redirect slot for vector 0x2A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102BC | `isr_vec2b_s0r_dead` | [high/e3_a2] app redirect slot for vector 0x2B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102C0 | `isr_vec2c_s0e_unused` | [high/e3_a2] app redirect slot for vector 0x2C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102C4 | `isr_vec2d_ssc_tx` | [high/e3_a2] app redirect slot for vector 0x2D: JMPS 0x115F4A (hw_ssc_tx_isr) [E3 export name was shifted by one slot] |
| 0x1102C8 | `isr_vec2e_ssc_rx` | [high/e3_a2] app redirect slot for vector 0x2E: JMPS 0x115F88 (hw_ssc_tx_cont_isr) [E3 export name was shifted by one slot] |
| 0x1102CC | `isr_vec2f_ssc_err` | [high/e3_a2] app redirect slot for vector 0x2F: JMPS 0x115FA4 (hw_ssc_err_isr) [E3 export name was shifted by one slot] |
| 0x1102D0 | `isr_vec30_cc16_unused` | [high/e3_a2] app redirect slot for vector 0x30: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102D4 | `isr_vec31_cc17` | [high/e3_a2] app redirect slot for vector 0x31: JMPS 0x113EB0 (isr_cc17_phase_capture) [E3 export name was shifted by one slot] |
| 0x1102D8 | `isr_vec32_cc18_unused` | [high/e3_a2] app redirect slot for vector 0x32: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102DC | `isr_vec33_cc19` | [high/e3_a2] app redirect slot for vector 0x33: JMPS 0x116952 (idle_stepper_isr_cc19) [E3 export name was shifted by one slot] |
| 0x1102E0 | `isr_vec34_cc20` | [high/e3_a2] app redirect slot for vector 0x34: JMPS 0x116CA4 (isr_cc20_freq_capture) [E3 export name was shifted by one slot] |
| 0x1102E4 | `isr_vec35_cc21_unused` | [high/e3_a2] app redirect slot for vector 0x35: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102E8 | `isr_vec36_cc22` | [high/e3_a2] app redirect slot for vector 0x36: JMPS 0x116E48 (isr_cc22_out_sequencer) [E3 export name was shifted by one slot] |
| 0x1102EC | `isr_vec37_cc23_unused` | [high/e3_a2] app redirect slot for vector 0x37: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1102F0 | `isr_vec38_cc24` | [high/e3_a2] app redirect slot for vector 0x38: JMPS 0x113000 (isr_cc24_tooth_scheduler) [E3 export name was shifted by one slot] |
| 0x1102F4 | `isr_vec39_cc25` | [high/e3_a2] app redirect slot for vector 0x39: JMPS 0x114538 (isr_cc25_inj_scheduler) [E3 export name was shifted by one slot] |
| 0x1102F8 | `isr_vec3a_cc26` | [high/e3_a2] app redirect slot for vector 0x3A: JMPS 0x116112 (isr_cc26_tick_1ms) [E3 export name was shifted by one slot] |
| 0x1102FC | `isr_vec3b_cc27` | [high/e3_a2] app redirect slot for vector 0x3B: JMPS 0x116CDE (immo_line_sample_isr) [E3 export name was shifted by one slot] |
| 0x110300 | `isr_vec3c_cc28` | [high/e3_a2] app redirect slot for vector 0x3C: JMPS 0x116382 (isr_cc28_dash_output) [E3 export name was shifted by one slot] |
| 0x110304 | `isr_vec3d_t7_unused` | [high/e3_a2] app redirect slot for vector 0x3D: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110308 | `isr_vec3e_t8` | [high/e3_a2] app redirect slot for vector 0x3E: JMPS 0x11637C (isr_t8_overflow) [E3 export name was shifted by one slot] |
| 0x11030C | `isr_vec3f_pwm` | [high/e3_a2] app redirect slot for vector 0x3F: JMPS 0x117896 (isr_pwm_dispatch) [E3 export name was shifted by one slot] |
| 0x110310 | `isr_vec40_xp0_can` | [high/e3_a2] app redirect slot for vector 0x40: JMPS 0x1177C2 (isr_xp0_can) [E3 export name was shifted by one slot] |
| 0x110314 | `isr_vec41_xp1_can2` | [high/e3_a2] app redirect slot for vector 0x41: JMPS 0x11D262 (FUN_11d262); E3: second CAN node 0xEE00 (E2 slot went to isr_xp1_inj_prime) [E3 export name was shifted by one slot] |
| 0x110318 | `isr_vec42_xp2_2` | [high/e3_a2] app redirect slot for vector 0x42: JMPS 0x114A06 (isr_xp2_inj_update) [E3 export name was shifted by one slot] |
| 0x11031C | `isr_vec43_xp3_inj_prime` | [high/e3_a2] app redirect slot for vector 0x43: JMPS 0x114CD4 (isr_xp1_inj_prime); E3: injection software interrupt moved here from vector 0x41 [E3 export name was shifted by one slot] |
| 0x110320 | `isr_vec44_cc29_unused` | [high/e3_a2] app redirect slot for vector 0x44: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110324 | `isr_vec45_cc30` | [high/e3_a2] app redirect slot for vector 0x45: JMPS 0x116C6A (isr_cc30_freq_capture) [E3 export name was shifted by one slot] |
| 0x110328 | `isr_vec46_cc31_unused` | [high/e3_a2] app redirect slot for vector 0x46: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11032C | `isr_vec47_s0tb_unused` | [high/e3_a2] app redirect slot for vector 0x47: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110330 | `isr_vec48_trap_cc19_init_2` | [high/e3_a2] app redirect slot for vector 0x48: JMPS 0x1168F0 (os_trap48_cc19_init) [E3 export name was shifted by one slot] |
| 0x110334 | `isr_vec49_unused` | [high/e3_a2] app redirect slot for vector 0x49: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110338 | `os_vec4a_unused` | [high/e3_a2] app redirect slot for vector 0x4A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11033C | `os_vec4b_unused` | [high/e3_a2] app redirect slot for vector 0x4B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110340 | `os_vec4c_unused` | [high/e3_a2] app redirect slot for vector 0x4C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110344 | `os_vec4d_unused` | [high/e3_a2] app redirect slot for vector 0x4D: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110348 | `os_vec4e_unused` | [high/e3_a2] app redirect slot for vector 0x4E: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11034C | `os_vec4f_unused` | [high/e3_a2] app redirect slot for vector 0x4F: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110350 | `os_vec50_unused` | [high/e3_a2] app redirect slot for vector 0x50: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110354 | `os_vec51_unused` | [high/e3_a2] app redirect slot for vector 0x51: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110358 | `os_vec52_unused` | [high/e3_a2] app redirect slot for vector 0x52: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11035C | `os_vec53_unused` | [high/e3_a2] app redirect slot for vector 0x53: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110360 | `os_vec54_unused` | [high/e3_a2] app redirect slot for vector 0x54: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110364 | `os_vec55_unused` | [high/e3_a2] app redirect slot for vector 0x55: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110368 | `os_vec56_unused` | [high/e3_a2] app redirect slot for vector 0x56: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11036C | `os_vec57_unused` | [high/e3_a2] app redirect slot for vector 0x57: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110370 | `os_vec58_unused` | [high/e3_a2] app redirect slot for vector 0x58: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110374 | `os_vec59_unused` | [high/e3_a2] app redirect slot for vector 0x59: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110378 | `os_vec5a_unused` | [high/e3_a2] app redirect slot for vector 0x5A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11037C | `os_vec5b_unused` | [high/e3_a2] app redirect slot for vector 0x5B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110380 | `os_vec5c_unused` | [high/e3_a2] app redirect slot for vector 0x5C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110384 | `os_vec5d_unused` | [high/e3_a2] app redirect slot for vector 0x5D: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110388 | `os_vec5e_unused` | [high/e3_a2] app redirect slot for vector 0x5E: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x11038C | `isr_vec5f_sync_reset` | [high/e3_a2] app redirect slot for vector 0x5F: JMPS 0x1140AA (isr_trap5f_sync_reset) [E3 export name was shifted by one slot] |
| 0x110390 | `os_vec60_cc22_seq_start` | [high/e3_a2] app redirect slot for vector 0x60: JMPS 0x116D08 (os_trap60_cc22_seq_start) [E3 export name was shifted by one slot] |
| 0x110394 | `os_vec61_unused` | [high/e3_a2] app redirect slot for vector 0x61: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110398 | `os_vec62_spi_diag_debounce` | [high/e3_a2] app redirect slot for vector 0x62: JMPS 0x116D26 (os_trap62_spi_diag_debounce) [E3 export name was shifted by one slot] |
| 0x11039C | `isr_vec63_knock_init` | [high/e3_a2] app redirect slot for vector 0x63: JMPS 0x1167D8 (isr_trap63_knock_init) [E3 export name was shifted by one slot] |
| 0x1103A0 | `isr_vec64_fatal_reset` | [high/e3_a2] app redirect slot for vector 0x64: JMPS 0x11D214 (isr_trap64_fatal_reset) [E3 export name was shifted by one slot] |
| 0x1103A4 | `isr_vec65_fatal_reset` | [high/e3_a2] app redirect slot for vector 0x65: JMPS 0x11D22E (isr_trap65_fatal_reset) [E3 export name was shifted by one slot] |
| 0x1103A8 | `isr_vec66_fatal_reset` | [high/e3_a2] app redirect slot for vector 0x66: JMPS 0x11D248 (isr_trap66_fatal_reset) [E3 export name was shifted by one slot] |
| 0x1103AC | `os_vec67_unused` | [high/e3_a2] app redirect slot for vector 0x67: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103B0 | `os_vec68_unused` | [high/e3_a2] app redirect slot for vector 0x68: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103B4 | `os_vec69_unused` | [high/e3_a2] app redirect slot for vector 0x69: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103B8 | `os_vec6a_unused` | [high/e3_a2] app redirect slot for vector 0x6A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103BC | `os_vec6b_unused` | [high/e3_a2] app redirect slot for vector 0x6B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103C0 | `os_vec6c_unused` | [high/e3_a2] app redirect slot for vector 0x6C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103C4 | `os_vec6d_unused` | [high/e3_a2] app redirect slot for vector 0x6D: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103C8 | `os_vec6e_unused` | [high/e3_a2] app redirect slot for vector 0x6E: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103CC | `os_vec6f_unused` | [high/e3_a2] app redirect slot for vector 0x6F: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103D0 | `os_vec70_unused` | [high/e3_a2] app redirect slot for vector 0x70: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103D4 | `os_vec71_unused` | [high/e3_a2] app redirect slot for vector 0x71: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103D8 | `isr_vec_72` | [high/e3_a2] app redirect slot for vector 0x72: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103DC | `isr_vec_73` | [high/e3_a2] app redirect slot for vector 0x73: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103E0 | `isr_vec_74` | [high/e3_a2] app redirect slot for vector 0x74: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103E4 | `isr_vec_75` | [high/e3_a2] app redirect slot for vector 0x75: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103E8 | `isr_vec_76` | [high/e3_a2] app redirect slot for vector 0x76: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103EC | `isr_vec_77` | [high/e3_a2] app redirect slot for vector 0x77: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103F0 | `isr_vec_78` | [high/e3_a2] app redirect slot for vector 0x78: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103F4 | `isr_vec_79` | [high/e3_a2] app redirect slot for vector 0x79: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103F8 | `isr_vec_7a` | [high/e3_a2] app redirect slot for vector 0x7A: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x1103FC | `isr_vec_7b` | [high/e3_a2] app redirect slot for vector 0x7B: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110400 | `isr_vec_7c` | [high/e3_a2] app redirect slot for vector 0x7C: JMPS self (unused; hang -> watchdog reset) [E3 export name was shifted by one slot] |
| 0x110404 | `isr_vec_7d` | [high/e3_a2] app redirect slot for vector 0x7D: JMPS 0x114E28 (isr_trap7d_inj_init) [E3 export name was shifted by one slot] |
| 0x110408 | `isr_vec_7e` | [high/e3_a2] app redirect slot for vector 0x7E: JMPS 0x1159CC (isr_trap7e_ign_sync_init) [E3 export name was shifted by one slot] |
| 0x11040C | `isr_vec_7f` | [high/e3_a2] app redirect slot for vector 0x7F: JMPS 0x115ABE (isr_ign_coil_adc_diag) [E3 export name was shifted by one slot] |
| 0x113000 | `isr_cc24_tooth_scheduler` | [high/crank_isr] CC24 vs T7 per-tooth scheduler: runs {tooth,check,action} table entries (0x1104F4/0x110504) |
| 0x1130C8 | `sync_tbl_check_nop` | [high/b06] no-op check slot (bare ret) used for every synced tooth-table entry with no gap check |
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
| 0x113576 | `sync_tbl_action_nop` | [high/b06] no-op action slot (bare ret) for the pre-sync first-tooth entry |
| 0x113578 | `sync_reset_start_counters` | [med/crank_isr] pre-sync: clear start counters, trap 0x7D injection init |
| 0x1135A0 | `sync_tbl_action_nop2` | [high/b06] pre-sync check-teeth action slot: reads sync_status then returns, effectively a no-op |
| 0x1135A6 | `sync_gained` | [med/crank_isr] on sync: phase choice (no-cam logic cal 0x25F/0x260), traps 0x63/0x7E, phase-agree counters |
| 0x1136DC | `crank_segment_180` | [high/crank_isr] teeth 15/45/75/105: 180 deg time 0xF9D6/8, cylinder counters F773/F774/F777, CC15 PEC/ISR switch, stall |
| 0x113960 | `crank_map_sample_filter_hist` | [med/crank_isr] MAP sample filter + history 0xF76B..F76F |
| 0x1139FE | `crank_map_sample_filter` | [med/crank_isr] filter crank-synchronous MAP sample 0xF910 into 0xF9A4 |
| 0x113A62 | `crank_tooth_act_task12_a` | [med/os] crank tooth handler: activates task bit12 (teeth 26/86) |
| 0x113ADA | `crank_seg30_irq_enable` | [med/crank_isr] 30 deg segment time; re-enable CC0/1/2/11-14/25 IE |
| 0x113B60 | `crank_adc_trigger_seg` | [med/crank_isr] trigger synchronous ADC (MAP) sample + 30 deg segment time |
| 0x113BBC | `crank_seg30_time_ce` | [med/crank_isr] 30 deg segment time 0xF9CE |
| 0x113C02 | `crank_adc_trigger_seg_d0` | [med/crank_isr] ADC sample trigger + segment time 0xF9D0 |
| 0x113C5E | `crank_seg30_time_d2` | [med/crank_isr] 30 deg segment time 0xF9D2 |
| 0x113CA4 | `crank_seg30_time_gap` | [med/crank_isr] segment time across gap (x2/x3) |
| 0x113D02 | `crank_cycle_start` | [med/crank_isr] tooth 1/61: segment time 0xF9C4, may trap 0x7E, sets FD68.15 |
| 0x113D76 | `crank_adc_trigger_gap` | [med/crank_isr] tooth 5: ADC trigger + gap-compensated segment time |
| 0x113DEC | `crank_tooth_act_task12_b` | [med/os] crank tooth handler: activates task bit12 (teeth 56/116) |
| 0x113E6A | `crank_seg_time_t57` | [med/b07] tooth 57/117 action: 30 deg segment time from CAPREL/T5-ovf into 0xF9C4, overflow -> FD68.12/.13 |
| 0x113EB0 | `isr_cc17_phase_capture` | [med/crank_isr] CC17/P8.1 phase input: angle 0xF9E2 in degrees |
| 0x113F48 | `isr_t6_gap_tooth` | [high/crank_isr] T6: inserts missing teeth into T0/T7 and checks edge count in gap |
| 0x113FD0 | `isr_t5_stall_watchdog` | [high/crank_isr] T5 overflow: 0xF9F2 extension; stop engine if T7 unchanged for 2 (synced) or 6 overflows |
| 0x114042 | `isr_cc15_crank_tooth` | [high/crank_isr] CC15 crank tooth ISR (<500 rpm or gap mode): T4 reload, stall check, gap edge stamp |
| 0x1140AA | `isr_trap5f_sync_reset` | [high/crank_isr] trap 0x5F: reset tooth table pointer to pre-sync list 0x1104F4 |
| 0x1140BC | `adc_isr_inject_done` | [high/os] ADEINT: ADC channel-injection complete, request mask 0xF99E, descriptors 0x110600 |
| 0x114120 | `isr_cc13_inj0` | [high/crank_isr] injector k0 CC13/P2.13: start on T0 tooth, end T1+PW |
| 0x114226 | `isr_cc14_inj1` | [high/crank_isr] injector k1 CC14/P2.14 |
| 0x11432C | `isr_cc11_inj2` | [high/crank_isr] injector k2 CC11/P2.11 |
| 0x114432 | `isr_cc12_inj3` | [high/crank_isr] injector k3 CC12/P2.12 |
| 0x114538 | `isr_cc25_inj_scheduler` | [high/crank_isr] CC25/T7 per-cylinder injection start scheduler (state list 0x110608) |
| 0x1145A2 | `out_inj_sched_0` | [med/crank_isr] schedule injector k0 start tooth, ref teeth F765/F766 |
| 0x1146BA | `out_inj_sched_1` | [med/crank_isr] schedule next injector start |
| 0x1147D2 | `out_inj_sched_2` | [med/crank_isr] schedule next injector start |
| 0x1148EA | `out_inj_sched_3` | [med/crank_isr] schedule next injector start |
| 0x114A00 | `out_inj_sched_reti` | [high/b07] RETI epilogue shared by the 4 CC25 injection-scheduler states (pop CP/regs, reti) |
| 0x114A06 | `isr_xp2_inj_update` | [med/crank_isr] XP2 (sw-triggered): apply new PW/start to in-flight injections |
| 0x114CD4 | `isr_xp3_inj_prime` | [high/e3_b] injection-prime ISR, XP3 (trap 0x43) in E3 (E2 XP1 0x114CEA); state list 0x110612; replaces port name isr_xp1_inj_prime |
| 0x114DB0 | `isr_xp3_prime_state1` | [med/e3_b] prime state at ref tooth: opens injectors per FDC8, FDC6.9/.10, byte 0xFDBA=0x0F (E2 0x114DC6); replaces isr_xp1_prime_state1 |
| 0x114DF6 | `isr_xp3_prime_state2` | [med/e3_b] prime end state: injector pins high unless FDCA.8-11 (E2 0x114E0C); replaces isr_xp1_prime_state2 |
| 0x114E20 | `isr_xp3_prime_reti_thunk` | [high/e3_b] terminal state of prime list 0x110612: jmpr 0x114E22; replaces isr_xp1_prime_reti_thunk |
| 0x114E22 | `isr_xp3_prime_reti` | [high/e3_b] pop PSW/CP, reti for the XP3 prime states; replaces isr_xp1_prime_reti |
| 0x114E28 | `isr_trap7d_inj_init` | [high/crank_isr] trap 0x7D: all injector pins idle high, T0 mode, clear state |
| 0x114E70 | `isr_cc1_ign_coil_a` | [high/crank_isr] CC1/P2.1 ignition coil A (cyl 1/4) dwell/spark state machine |
| 0x114FE4 | `out_ign_a_dwell_start` | [high/crank_isr] coil A: schedule dwell start = spark time - dwell (F934) |
| 0x1150C4 | `out_ign_a_spark_sched` | [high/crank_isr] coil A: arm CC8 dwell guard, schedule spark (time or re-anchor tooth) |
| 0x1151FE | `out_ign_a_spark_anchor` | [med/b07] coil A spark state: re-anchor spark compare on a T0 tooth (anchor+0x20+F92E), CC1 T0 mode 2 |
| 0x115266 | `out_ign_a_spark_fire` | [med/b07] coil A spark state: convert fractional tooth offset to T1 time, arm CC1 toggle, fire P2.1 low if past, save F94A |
| 0x1152E6 | `out_ign_a_spark_done` | [med/b07] coil A spark state: spark complete; clear dwell-guard flags FD64, handle actuator-test pulse (F914/F916), phase bookkeeping |
| 0x11536E | `out_ign_a_dwell_reanchor` | [med/b07] coil A state: re-anchor dwell on next T0 tooth when dwell window needs more teeth, else force CC1 IR |
| 0x1153E8 | `out_ign_a_state_exit` | [high/b07] coil A state-machine epilogue: pop MDL/MDH/MDC, jmpr to shared CC1 ISR exit 0x11542c |
| 0x1153F0 | `out_ign_a_test_pulse` | [med/crank_isr] coil A actuator-test 3.5 ms pulse |
| 0x11541E | `isr_cc2_ign_coil_b` | [high/crank_isr] CC2/P2.2 ignition coil B (cyl 2/3) dwell/spark state machine |
| 0x115592 | `out_ign_b_dwell_start` | [high/b07] coil B state 0 (CC2/P2.2): compute spark pos + dwell F942, schedule dwell start, analog of out_ign_a_dwell_start |
| 0x115672 | `out_ign_b_spark_sched` | [high/b07] coil B state 1: arm CC8/CC9 max-dwell guard at dwell start + F942*1.25, re-anchor/schedule spark, analog of out_ign_a_spark_sched |
| 0x1157AC | `out_ign_b_spark_anchor` | [med/b07] coil B spark state: re-anchor spark compare on a T0 tooth (anchor+0x20+F93C), CC2 T0 mode 2 |
| 0x115814 | `ign_coilb_spark_isr_state` | [med/b08] CC2 ISR state: compute coil-B spark time from fire angle x tooth period, arm CC2 compare, fire if already past |
| 0x115894 | `ign_coilb_dwell_isr_state` | [med/b08] CC2 ISR state: coil-B dwell/spark sequencing around reference tooth, drives P2.2, reloads CC2 |
| 0x11591C | `ign_coilb_dwell_start_isr_state` | [med/b08] CC2 ISR state: compute coil-B dwell-start angle (dwell/period) and arm CC2, else trigger spark |
| 0x115996 | `out_ign_b_state_exit` | [high/e3_b] coil-B state epilogue: pop MDH/MDL/MDC, jmpr 0x1159C6 (CC2 ISR exit); replaces wrong port name os_isr_restore_psw (it does not restore PSW) |
| 0x11599E | `out_ign_b_test_pulse` | [med/b08] coil B actuator-test pulse (keep) |
| 0x1159CC | `isr_trap7e_ign_sync_init` | [med/b08] trap 0x7E: put CC1/CC2 in angle mode, phase-adjust by 60 teeth, arm CC8/CC9 guards (keep) |
| 0x115A5E | `isr_cc8_dwell_limit` | [med/b08] CC8 max-dwell guard: forced spark on coil A/B when dwell overruns (keep) |
| 0x115A8E | `isr_cc9_dwell_limit` | [low/b08] CC9 second max-dwell guard: forced spark on coil A/B (keep) |
| 0x115ABE | `isr_ign_coil_adc_diag` | [med/q_io] trap ISR sampling ADC ch3 (0xF992) coil primary/flyback feedback around P2.1/P2.2 coil edges -> 0xF954/0xF956/0xF958 |
| 0x115F4A | `hw_ssc_tx_isr` | [med/b08] SSC transmit interrupt: pick highest-priority pending SPI request (0xFDAE), dispatch its handler from table 0x114636 |
| 0x115F88 | `hw_ssc_tx_cont_isr` | [low/b08] SSC transmit interrupt continuation: call in-progress transfer handler (ptr in r1), re-trigger or clear busy |
| 0x115FA4 | `hw_ssc_err_isr` | [med/b08] SSC error interrupt: clear SSCCON receive/phase error bits, call device handler from table 0x114646, retrigger tx |
| 0x115FC8 | `isr_stub_spin_a` | [low/b08] unused interrupt/trap stub: endless self-jump (jmpr $) placeholder until watchdog reset |
| 0x115FCA | `isr_stub_ret_a` | [low/b08] do-nothing interrupt stub: bare RET/RETI |
| 0x115FCC | `isr_stub_spin_b` | [low/b08] unused interrupt/trap stub: endless self-jump placeholder |
| 0x115FCE | `isr_stub_ret_b` | [low/b08] do-nothing interrupt stub: bare RET |
| 0x115FD0 | `isr_stub_spin_c` | [low/b08] unused interrupt/trap stub: endless self-jump placeholder |
| 0x115FD2 | `isr_stub_ret_c` | [low/b08] do-nothing interrupt stub: bare RET |
| 0x115FD4 | `hw_ssc_xfer_start_p62` | [low/b08] start SSC block transfer for P6.2 device: own register bank, reconfigure SSC (baud 0xF), set busy, load first byte of buffer 0xF740 into SSCTB |
| 0x116010 | `hw_ssc_p62_rx_cb` | [low/b08] SSC rx callback for P6.2 device: store SSCRB into buffer 0xF740.., toggle CS P6.2, send next byte or finish and raise CC22 |
| 0x11605C | `hw_ssc_p62_abort_cb` | [low/b08] SSC abort/finish callback for P6.2 device: set then clear request bit, release CS P6.2, clear busy |
| 0x116074 | `knk_ssc_send_frame` | [high/b08] SSC transfer of F727..F72B to knock chip, CS P6.3 (keep) |
| 0x1160A8 | `knk_ssc_verify_cb` | [low/b08] SSC rx callback (knock chip P6.3): compare echoed SSCRB to expected, set retry bit on mismatch or end at frame end, release CS P6.3 |
| 0x1160CE | `knk_ssc_retry_cb` | [low/b08] SSC callback (knock chip P6.3): request retry (set 0xFDAE bit6), release CS P6.3, clear busy |
| 0x1160D8 | `hw_ssc_p65_start_cb` | [low/b08] SSC start callback for P6.5 device: reconfigure SSC (mode 7, baud 0xF), assert CS P6.5, transmit byte 0xF6F5 |
| 0x1160FA | `hw_ssc_p65_rx_cb` | [low/b08] SSC rx callback for P6.5 device: store SSCRB into 0xF6F4, clear request, release CS P6.5, clear busy |
| 0x116108 | `hw_ssc_p65_retry_cb` | [low/b08] SSC retry callback for P6.5 device: re-set request bit, release CS P6.5, clear busy |
| 0x116112 | `isr_cc26_tick_1ms` | [high/b08] CC26 1 ms tick: reload CC26, inc ms counter, arm crank/stepper/timer HW on sync-arm, K-line byte pacing, /4 to 4 ms OS tick, 10 ms task8 (keep) |
| 0x116376 | `isr_t1_overflow` | [high/b08] T1 overflow counter 0xF8D4 (keep) |
| 0x11637C | `isr_t8_overflow` | [high/b08] T8 overflow counter 0xF8D6 (keep) |
| 0x116382 | `isr_cc28_dash_output` | [med/b08] CC28/P7.4 dashboard output: pulse-train or square-wave/PWM gauge drive, period/high from 0xFA06/0xFA08 (keep) |
| 0x1164B2 | `isr_cc0_knock_window` | [med/b08] CC0/P2.0 knock integration window per 180 deg, advances window tooth/cyl, sends knock IC SPI config (keep) |
| 0x1167D8 | `isr_trap63_knock_init` | [med/b08] trap 0x63: initialise knock window (tooth/cyl) at sync and arm CC0 (keep) |
| 0x116830 | `isr_cc6_speed_capture` | [med/b08] CC6/P2.6 vehicle-speed: 8-edge period 0xF8B2 vs engine ref 0xF8B4 (keep) |
| 0x1168F0 | `os_trap48_cc19_init` | [low/b08] trap 0x48: rebuild stepper phase indices (0xE786..0xE790), call 0x119E90, arm CC19 (keep) |
| 0x116952 | `idle_stepper_isr_cc19` | [high/b08] stepper step ISR, position E786 (0..204), phase table prog 0x44F0 via SSC (keep) |
| 0x116C30 | `isr_cc4_freq_capture` | [med/b08] CC4/P2.4 period capture into ring 0xF89E, period 0xF8AE, 8-entry ring via PEC5 (keep) |
| 0x116C6A | `isr_cc30_freq_capture` | [med/b08] CC30/P7.6 frequency capture, variant of CC4 (keep) |
| 0x116CA4 | `isr_cc20_freq_capture` | [med/b08] CC20/P8.4 frequency capture, variant of CC4 (keep) |
| 0x116CDE | `immo_line_sample_isr` | [high/b08] CC27 ISR: sample immo line P2.10 into shift register 0xF89C, self-reload, activate task bit10 (keep) |
| 0x116D08 | `os_trap60_cc22_seq_start` | [med/b09] trap 0x60: select bank 0xFAE0 (r0=0x464E), arm CC22 compare for output-diag sequencer |
| 0x116D26 | `os_trap62_spi_diag_debounce` | [low/b09] trap 0x62: debounce SPI smart-driver status bits 0xF8E0->0xF8E2 (reload 0x178) |
| 0x116E48 | `isr_cc22_out_sequencer` | [low/b09] CC22 compare ISR: calls current step via CP pointer, finalises pass + raises task bit 0 |
| 0x116E8E | `out_diag_ch_bit9_check` | [med/b09] output-driver diag check step for FDB4 bit9 (on/off output, maybe O2 heater) |
| 0x116EF6 | `out_diag_ch_bit9_arm` | [high/b09] arm CC22=T8+delay for bit9 diagnostic settle |
| 0x116F0E | `out_diag_ch_bit9_spi_send` | [high/b09] restore bit9 drive, rebuild SSC frame 0xF740.. and kick SSCTIC |
| 0x116F80 | `out_diag_ret_pad0` | [high/b09] 2-byte fall-through pad -> return trampoline 0x116FBC |
| 0x116F82 | `out_diag_ret_tramp0` | [high/b09] bit9 steps far-return trampoline (jmpa 0x11778A) |
| 0x116F86 | `out_diag_ch_bit8_check` | [med/b09] output-driver diag check step for FDB4 bit8 (coolant over-temp warning lamp) |
| 0x116FEA | `out_diag_ch_bit8_arm` | [high/b09] arm CC22=T8+delay for bit8 diagnostic settle |
| 0x117002 | `out_diag_ch_bit8_spi_send` | [high/b09] restore bit8 drive, rebuild SSC frame and kick SSCTIC |
| 0x117074 | `out_diag_ret_pad1` | [high/b09] 2-byte fall-through pad -> return trampoline 0x1170B0 |
| 0x117076 | `out_diag_ret_tramp1` | [high/b09] bit8 steps far-return trampoline (jmpa 0x11778A) |
| 0x11707A | `out_diag_ch_bit10_check` | [high/b09] output-driver diag check step for FDB4 bit10 (A/C compressor clutch relay) |
| 0x1170E2 | `out_diag_ch_bit10_arm` | [high/b09] arm CC22=T8+delay for bit10 diagnostic settle |
| 0x1170FA | `out_diag_ch_bit10_spi_send` | [high/b09] restore bit10 drive, rebuild SSC frame and kick SSCTIC |
| 0x11716C | `out_diag_ret_pad2` | [high/b09] 2-byte fall-through pad -> return trampoline 0x1171A8 |
| 0x11716E | `out_diag_ret_tramp2` | [high/b09] bit10 steps far-return trampoline (jmpa 0x11778A) |
| 0x117172 | `out_diag_ch_bit14_check` | [high/b09] output-driver diag check step for FDB4 bit14 (cooling fan high) |
| 0x1171DA | `out_diag_ch_bit14_arm` | [high/b09] arm CC22=T8+delay for bit14 diagnostic settle |
| 0x1171F2 | `out_diag_ch_bit14_spi_send` | [high/b09] restore bit14 drive, rebuild SSC frame and kick SSCTIC |
| 0x117264 | `out_diag_ret_pad3` | [high/b09] 2-byte fall-through pad -> return trampoline 0x1172A0 |
| 0x117266 | `out_diag_ret_tramp3` | [high/b09] bit14 steps far-return trampoline (jmpa 0x11778A) |
| 0x11726A | `out_diag_ch_bit13_check` | [high/b09] output-driver diag check step for FDB4 bit13 (cooling fan low) |
| 0x1172D2 | `out_diag_ch_bit13_arm` | [high/b09] arm CC22=T8+delay for bit13 diagnostic settle |
| 0x1172EA | `out_diag_ch_bit13_spi_send` | [high/b09] restore bit13 drive, rebuild SSC frame and kick SSCTIC |
| 0x11735C | `out_diag_ret_pad4` | [high/b09] 2-byte fall-through pad -> return trampoline 0x117398 |
| 0x11735E | `out_diag_ret_tramp4` | [high/b09] bit13 steps far-return trampoline (jmpa 0x11778A) |
| 0x117362 | `out_diag_ch_bit11_check` | [med/b09] output-driver diag check step for FDB4 bit11 (main relay / power latch) |
| 0x1173CA | `out_diag_ch_bit11_arm` | [high/b09] arm CC22=T8+delay for bit11 diagnostic settle |
| 0x1173E2 | `out_diag_ch_bit11_spi_send` | [high/b09] restore bit11 drive, rebuild SSC frame and kick SSCTIC |
| 0x117454 | `out_diag_ret_pad5` | [high/b09] 2-byte fall-through pad -> return trampoline 0x117490 |
| 0x117456 | `out_diag_ret_tramp5` | [high/b09] bit11 steps far-return trampoline (jmpa 0x11778A) |
| 0x11745A | `out_diag_ch_bit12_check` | [high/b09] output-driver diag check step for FDB4 bit12 (fuel pump relay) |
| 0x1174C2 | `out_diag_ch_bit12_arm` | [high/b09] arm CC22=T8+delay for bit12 diagnostic settle |
| 0x1174DA | `out_diag_ch_bit12_spi_send` | [high/b09] restore bit12 drive, rebuild SSC frame and kick SSCTIC |
| 0x11754C | `out_diag_ret_pad6` | [high/b09] 2-byte fall-through pad -> return trampoline 0x117588 |
| 0x11754E | `out_diag_ret_tramp6` | [high/b09] bit12 steps far-return trampoline (jmpa 0x11778A) |
| 0x117552 | `out_diag_ch_p8_5_check` | [med/b09] output diag check step for P8.5 GPIO output: snapshot pin, set busy, else tail-call 0x117636 |
| 0x11756C | `out_diag_ch_p8_5_measure` | [med/b09] P8.5 output measurement: toggle pin, read back carry, arm CC22 or restore |
| 0x1175E6 | `out_seq_step_p85_set` | [med/b10] CC22 seq step: P8.5 <- shadow FD5E.3 |
| 0x1175EE | `out_seq_step_p85_set_clr` | [med/b10] CC22 seq step: P8.5 <- FD5E.3, clear FD5E.2 |
| 0x1175F8 | `out_seq_nop_a` | [high/b10] empty step terminator (thunk to 0x11778A) |
| 0x1175FC | `out_seq_step_p80_begin` | [med/b10] CC22 seq step: begin P8.0 channel, latch pin into FD5E.1 |
| 0x117616 | `out_seq_step_p80_drive` | [med/b10] CC22 seq step: toggle P8.0, arm CC22 with bit delay |
| 0x117690 | `out_seq_step_p80_release` | [med/b10] CC22 seq step: P8.0 <- FD5E.1 (release) |
| 0x117698 | `out_seq_step_p80_release_clr` | [med/b10] CC22 seq step: P8.0 <- FD5E.1, clear FD5E.0 |
| 0x1176A2 | `out_seq_nop_b` | [high/b10] empty step terminator (thunk to 0x11778A) |
| 0x1176A4 | `out_seq_step_p73_begin` | [med/b10] CC22 seq step: begin P7.3 channel, latch pin into FD60.5 |
| 0x1176C0 | `out_seq_step_p73_drive` | [med/b10] CC22 seq step: toggle P7.3, arm CC22 with bit delay |
| 0x11773C | `out_seq_step_p73_release` | [med/b10] CC22 seq step: P7.3 <- FD60.5 (release) |
| 0x117744 | `out_seq_step_p73_release_clr` | [med/b10] CC22 seq step: P7.3 <- FD60.5, clear FD60.4 |
| 0x11774E | `out_seq_nop_c` | [high/b10] empty step terminator (thunk to 0x11778A) |
| 0x117750 | `out_seq_nop` | [high/b10] empty routine (ret); sequencer step terminator |
| 0x117752 | `isr_cc7_pwm_capture` | [low/crank_isr] CC7/P2.7 both-edge capture, high/low times 0xF898/0xF89A |
| 0x1177C2 | `isr_xp0_can` | [med/crank_isr] on-chip CAN interrupt |
| 0x117896 | `isr_pwm_dispatch` | [med/crank_isr] PWM module interrupt dispatcher (table 0x11069E) |
| 0x1178D8 | `out_seq_nop_empty` | [high/b10] empty CC22 seq step (padding/disabled) |
| 0x1178DA | `out_seq_step_pwm0` | [med/b10] final CC22 seq step: reprogram PWM0 (PP0/PW0 from F8C4/F8C6) |
| 0x117924 | `hw_init_adc_pec` | [high/os] ADC auto-scan ch15..0 via PEC0 into 0xF97A.. (ch n at 0xF998-2n), ADCON=0x2AF |
| 0x117946 | `os_stub` | [high/os] empty function |
| 0x11794A | `adc_read_map` | [high/fuel] read MAP A/D F986 (x3) with history |
| 0x11798C | `fuel_get_map_x3` | [high/b10] accessor: returns crank_map_sync_filt (MAP x3) |
| 0x117992 | `adc_read_map_init` | [high/fuel] read MAP A/D F986 (x3), F76D = adc/4 |
| 0x1179D4 | `os_delay_t1` | [high/b10] busy-wait delay, param = T1 counts (4us) |
| 0x1179E4 | `crank_init` | [high/crank_isr] CAPCOM/GPT/PEC setup for crank processing |
| 0x117AB8 | `crank_stop` | [high/crank_isr] disable crank interrupts/timers, mark stopped |
| 0x117AE0 | `crank_timers_disable` | [high/b10] disable crank ISRs/timers without setting stopped/abort flags |
| 0x117AF8 | `hw_spi_out_refresh` | [med/b10] periodic SPI low-side driver refresh + diag-cycle command builder |
| 0x117C5E | `hw_spi_out_build` | [med/os] builds SPI low-side-driver command bytes 0xF740..0xF747 from 16-bit output mask |
| 0x117D3A | `os_vec_7e_fwd` | [med/b10] forwarder to boot-block vector 0x1F8 (trap 0x7E) |
| 0x117D3E | `hw_ign_outputs_init` | [high/e3_b] coil pins P2.1/P2.2 low push-pull, CC1/CC2 idle compares, CC1IC/CC2IC/CC8IC/CC9IC levels, CCM0/CCM2 cleared (E2 0x117D78); Ghidra export shows FUN_117d3e with 1 instruction |
| 0x117D84 | `hw_driver_err_clear` | [high/b10] clear driver error words 0xE63E/0xE640 |
| 0x117D96 | `init_supply_debounce` | [low/os] 0xF754=32, clear FD62.5 |
| 0x117DA2 | `pwr_supply_sync_ok_flag` | [med/q_os_rest] [med/os] 16 ms helper: sets FD62.5 when supply-voltage threshold counter 0xF8F6 is satisfied and engine synced (sync_status.8), via debounce 0xF754; clears it otherwise |
| 0x117DF2 | `ign_diag_init_thresholds` | [med/b10] init ign-coil diag thresholds F918..F91E from cal 0x2758 |
| 0x117E14 | `hw_ign_outputs_off` | [low/os] ign outputs off (0x117D78) + driver error counters 0xE63E/0xE640 |
| 0x117E60 | `init_adc_minmax` | [low/os] 0xF958/0xF95A=0x3FF |
| 0x117E72 | `os_vec_7d_fwd` | [med/b10] forwarder to boot-block vector 0x1F4 (trap 0x7D) |
| 0x117E76 | `hw_outputs_off_cc11_14` | [low/os] CC11..CC14 (P2.11-14, injectors?) forced inactive; CC25, XP1IC/XP2IC sw-int setup |
| 0x117F00 | `inj_pins_set_high` | [high/b11] [high/inj] drive injector pins P2.11-14 (0x800/0x1000/0x2000/0x4000) high = inactive (active-low injectors off) |
| 0x117F0A | `inj_cc_int_disable` | [high/b11] [high/inj] clear IE bit (0x40) of CC13IC/CC14IC/CC11IC/CC12IC (injector compare interrupts off) |
| 0x117F14 | `inj_cc_int_enable` | [high/b11] [high/inj] set IE bit (0x40) of CC13IC/CC14IC/CC11IC/CC12IC (injector compare interrupts on) |
| 0x117F1E | `io_debounce_p2_inputs` | [med/os] debounced P2 inputs (mask 0x3A8) -> 0xFDB6 |
| 0x117F66 | `lib_hysteresis_u16` | [med/b11] [med/lib] Schmitt/hysteresis comparator: state->1 if val>on_thr, ->0 if val<=off_thr; returns state, sets PSW.USR0 |
| 0x117F84 | `os_stub_ret` | [high/b11] [high/os] empty return stub (no callers) |
| 0x117F86 | `init_wait_supply` | [med/os] wait <=150 ms (srvwdt) until A/D ch8 (0xF988) >= 0xD5 |
| 0x117FAC | `hw_init_ports` | [med/os] port P3/P4/P6/P7/P8 data/dir/open-drain init + SPI output image 0xFDB4=0x800 |
| 0x118000 | `hw_init_ssc` | [high/os] SSC (SPI) master init SSCCON=0x4610, P3.13/P3.9 outputs, SSC int levels |
| 0x11801E | `hw_init_capcom_timers` | [high/os] T1/T8 reset+start, TxI=3 (4us), T1IC/T8IC ILVL13; T1=system time base |
| 0x118044 | `os_tick_wdt` | [high/os] WDTCON=0xF101 (30.7 ms), srvwdt, activate task bit 9 |
| 0x118056 | `os_alarm_100ms` | [high/os] alarm 0: activate task bit1, reload 25 ticks (100 ms) |
| 0x118068 | `os_presc_8ms` | [high/os] activate task bit7 every 8 ms |
| 0x118072 | `os_alarm_16ms` | [high/os] activate task bit6, reload 2 (16 ms) |
| 0x118082 | `os_alarm_32ms` | [high/os] activate bits 5,4 + post job0 (queue B), 32 ms |
| 0x1180C4 | `os_alarm_64ms` | [high/os] activate bit3 + post job1 (queue B), 64 ms |
| 0x1180FE | `os_presc_128ms` | [high/os] post job2 (queue B) every 128 ms |
| 0x11812A | `os_alarm_256ms` | [high/os] post job3 (B) + job5 (C) every 256 ms |
| 0x118186 | `os_alarm_512ms` | [high/os] post job6 (C) every 512 ms |
| 0x1181B8 | `os_presc_1s` | [high/os] post job7 (C) every 1 s |
| 0x1181E4 | `os_alarm_4s` | [med/zz_e2_extra] post job8 (C) every 4 s |
| 0x118216 | `os_init_alarms` | [med/os] enable all tasks (FD02=0xFFFF), initial alarm counters (load spreading) |
| 0x11824A | `os_stub2` | [high/os] empty |
| 0x11824C | `os_idle_hook` | [high/os] empty idle hook |
| 0x11824E | `os_init_prescalers` | [high/os] tick prescalers 0xF706=2, 0xF707=33, 0xF708=250 |
| 0x118266 | `os_tick` | [high/os] 4 ms tick: WDT service, task bit9, alarm/prescaler processing |
| 0x118272 | `os_tick_alarms` | [med/zz_e2_extra] alarm counter levels 0..3 (body of os_tick) |
| 0x1183A4 | `os_post_job_a` | [high/os] post job id r12 to queue A (1 slot) |
| 0x1183D0 | `os_post_job_b` | [high/os] post job id r12 to queue B (8 slots) |
| 0x1183FC | `os_post_job_c` | [high/os] post job id r12 to queue C (8 slots) |
| 0x118428 | `os_scheduler_loop` | [med/os] idle loop: tick -> priority tasks (PRIOR on FD00) -> job queues A/B/C -> boot bg service |
| 0x118438 | `os_dispatch` | [med/zz_e2_extra] dispatch part of scheduler loop (continuation of 0x11845E) |
| 0x118578 | `os_idle_boot_tp_poll` | [med/zz_e2_extra] [high/os] idle-loop tail: with no task/tick pending and queues A/B/C empty, far-calls page-0 service [0x206]=tp_state_machine 0x2810 (deep-idle K-line/transport-protocol poll) |
| 0x11858C | `os_stub_ret2` | [high/b11] [high/os] empty return stub (no callers) |
| 0x11858E | `init_main` | [med/os] application init: HW drivers, NV restore, alarms, then scheduler loop |
| 0x118650 | `hw_outputs_safe_state` | [med/os] all outputs off/safe (called by boot before reprogramming, table 0x110472) |
| 0x1186CA | `hw_outputs_off_powerdown` | [med/os] outputs off with WDT 82 ms (power down) |
| 0x118740 | `out_driver_reinit_request` | [med/b11] [med/out] re-init ignition outputs (117d78) and set out_driver_flags.0 = SPI driver re-init pending |
| 0x118748 | `out_driver_reinit_sync` | [med/b11] [med/out] when out_driver_flags.0 set and crank synced (sync_status.9), set os_flags.15 and clear out_driver_flags.0 |
| 0x118756 | `init_hw_variant_probe` | [med/e3_b] new in E3, first call of init_main: if ESFR 0xF108 bits1-2 == 0 sets FD56.2, ADDRSEL2=0x1083 (window 0x108000, over the cal area) and RAM-tests 0x10FFF0/0x10FFFE (0x5555+0x5555=0xAAAA, else hang); FD56.2 = calibration-overlay/CCP-capable hardware |
| 0x1187DC | `out_spi_refresh_4ms` | [med/b11] [med/out] 4 ms SPI low-side driver refresh: build status (11878c), build command/fault image (11883e), send out_driver_image (117b32), trap 0x62; manages out_driver_flags and refresh counter 0xF752 |
| 0x118830 | `hw_init_spi_inputs` | [low/os] SPI diag state init, trap 0x60 (CC22 sequencer) |
| 0x118844 | `out_diag_build_cmd` | [med/b12] build SPI output-driver diagnostic/enable word 0xF8EA from channel readback status F8F6/F8FA/F8FE/F902 and flags FD5C |
| 0x1188F6 | `out_diag_fault_debounce` | [med/b12] debounce SPI output-driver fault bits (readback F734-F737) and update fault latches F8DE/F8E0/F8EC via per-bit counters |
| 0x118BC4 | `hw_spi_diag_reset` | [low/b12] clear SPI driver diagnostic RAM 0xF8DA..0xF8EC and resend output image |
| 0x118C04 | `hw_init_pwm0` | [med/b12] PWM channel 0 on P7.0 init |
| 0x118C28 | `hw_pwm0_off` | [med/b12] stop PWM0, P7.0 high, PWMIC IE off |
| 0x118C3A | `hw_init_cc28_output` | [med/b12] P7.4 CC28 compare mode 2 on T8, CC28IC IE |
| 0x118C66 | `hw_cc28_int_disable` | [high/b12] clear CC28IC interrupt-enable (bit 0x40) |
| 0x118C6C | `hw_init_cc0_output` | [med/b12] P2.0 CC0 output init (IE off) |
| 0x118C82 | `hw_cc0_output_off` | [med/b12] CC0 int off, mode 0, P2.0 low |
| 0x118C8C | `knk_window_to_ticks` | [high/b12] F8B6/F8B8 = deg*16/6 knock window start/end in ticks |
| 0x118CBC | `init_probe_cc15_input` | [low/b12] measure CC15/P2.15 edge period at start, sets FD06.10 |
| 0x118D8C | `hw_init_ssc_cs` | [med/b12] P6.5 SPI chip-select output, kicks SSC TX interrupt |
| 0x118DAA | `idle_stepper_reset_params` | [med/b12] reset idle stepper to 0xCC (204) and reload step current/period cal params (0x2F6E..) + filtered Vbat; critical section FD56.15 |
| 0x118E2A | `nvm_check_restored_consistency` | [med/b12] validate triple-redundant stored blocks (E786/E78B/E78E) and NVM key-counter pair E789/E78A vs nvm_status_word; return !=0 and set USR0 if inconsistent |
| 0x118EB8 | `hw_cc19_int_disable` | [high/b12] clear CC19IC interrupt-enable (idle stepper step ISR) |
| 0x118EBE | `init_vbat_params` | [low/b12] copy idle-stepper/Vbat cal params 0x2F6E..0x2F8E, seed filtered supply 0xF87A, trap 0x48 |
| 0x118F70 | `idle_stepper_clr_refstate` | [low/b12] clear FD56.13 (stepper reference/park state) at power-on |
| 0x118F74 | `lib_dec_byte_if_nonzero` | [high/b12] generic saturating byte down-counter: if [r12]!=0 decrement, return new value |
| 0x118F80 | `vbat_params_4ms` | [low/b12] 4 ms: IIR-filter supply voltage 0xF87A from adc_batt_avg, select stepper drive-current/period cal params into F882..F888 by voltage band |
| 0x1190EC | `idle_stepper_position` | [med/b12] stepper target F6D8/reference & park state machine (F878), scaling idle_actuator_cmd |
| 0x1192B2 | `hw_init_cc6_capture` | [high/b12] P2.6 (VSS) capture rising edge on T1, CC6IC=0x54 |
| 0x1192C2 | `hw_cc6_int_disable_unused` | [low/b12] clear CC6IC IE (bit 0x40); no callers (dead code) |
| 0x1192C6 | `hw_cc6_int_enable` | [high/b12] clear CC6IC request (0x80) and set IE (0x40) |
| 0x1192CC | `hw_cc6_int_disable` | [high/b12] clear CC6IC IE (bit 0x40) |
| 0x1192D0 | `freqcap_cc4_start` | [med/b12] configure CC4/P2.4 period capture (CCM1 mode 9, CC4IC=0x7D, PEC5=4) and reset crank_freq_in_period |
| 0x1192F8 | `freqcap_cc4_stop` | [med/b12] disable CC4 capture (CC4IC IE off, PEC5=0) |
| 0x119300 | `freqcap_cc20_start` | [med/b12] configure CC20/P8.x period capture (CC20IC=0x7B, PEC3=4) and reset crank_freq_in_period |
| 0x11932A | `freqcap_cc20_stop` | [med/b12] disable CC20 capture (CC20IC IE off, PEC3=0) |
| 0x119334 | `freqcap_cc30_start` | [med/b12] configure CC30/P7.6 period capture (CCM7 mode 9, CC30IC=0x7C, PEC4=4) and reset crank_freq_in_period |
| 0x11935E | `freqcap_cc30_stop` | [med/b12] disable CC30 capture (CC30IC IE off, PEC4=0) |
| 0x119368 | `nvm_write_snapshot` | [high/e3_k] program a full NVM snapshot (counter, footer 0x5CB4A746-counter, descriptor blocks, CRC-16 at +0x1F0) into the next blank 1 KB sub-page; erase the other bank when due. Replaces ported name nvm_restore_all (wrong in E2 too: only flash_program_copy/flash_erase_page, no RAM writes) |
| 0x119898 | `nvm_read_snapshot` | [high/e3_k] find newest valid sub-page (footer check), verify CRC-16 over +0..+0x1EF, set record pointer 0xF8AE, copy descriptor blocks flash->RAM. Replaces ported name nvm_save_all (wrong in E2 too) |
| 0x119C7C | `eep_write_word` | [med/b12] write one 16-bit record into active snapshot (bounds-checked); needs 0x65ACF05A unlock |
| 0x119CF8 | `eep_find_first_blank` | [high/e3_k] index of the first blank (status 0xFF) sub-page in an 8-entry bank status array, 0xFFFF if none. Replaces ported name eep_find_newest |
| 0x119D32 | `eep_page_is_blank` | [high/b12] returns 1 if a flash region is all 0xFF (erased) |
| 0x119D7C | `eep_scan_pages` | [high/b12] fill bank sub-page blank-status arrays f6e4/f6ec, find newest valid snapshot |
| 0x119F60 | `idle_stepper_initial_phase` | [low/b12] stub returning constant 3 (initial stepper phase index for trap-48 CC19 arm) |
| 0x119F6C | `idle_stepper_step` | [med/b12] phase/direction/period selection for one stepper step (decomp empty; see asm) |
| 0x11A0DA | `pwr_main_relay_selftest` | [low/b12] drop main-relay image bit (out_driver_image.11) via SPI, kick watchdog, delay, and if battery avg F768 stays above cal 0x2F92 set nvm_block_dtc.0 (relay/supply fault) |
| 0x11A16E | `pwr_supply_monitor_32ms` | [low/b12] 32 ms monitor of battery F768 and second voltage F769 against cal windows while main relay on; arms the relay self-test via FD56 bits and countdown F6D6/F6D7 |
| 0x11A1E8 | `dtc_clear_block_bit0` | [low/b13] clears bit0 of nvm_block_dtc (0xFDD0) during a reset/counter-clear path |
| 0x11A1EC | `can_init` | [med/os] CAN driver state init (0xF6CB.., 0xF81A) |
| 0x11A1FA | `os_task2_can` | [high/os] task bit2, CAN event (XP0) |
| 0x11A204 | `can_svc_dispatch` | [med/b13] routes a service primitive (buffer[0]=0x10/0x1b/0x1c/0x1d/0x1e) to the NM/interface/driver layers |
| 0x11A2BC | `can_if_handler` | [med/b13] CAN interface/transport layer state machine (DAT_00f82a): configure/read/query message objects, forward RX indications to app |
| 0x11A4E4 | `can_hw_enable` | [high/b13] reconfigures CAN controller then enables XP0 interrupt (XP0IC) |
| 0x11A4F2 | `can_init_2` | [high/q_io] C167 CAN (0xEF00) init: CR=0x74B, BTR=0x2B01 (~250kbit/s), global masks; configures 10 message objects (mask 0x639F) from descriptor tables prog 0x110848/0x11076E; IDs in cal 0x2F96+ |
| 0x11A6F4 | `can_hw_disable` | [high/b13] disables XP0 interrupt and sets CAN control INIT bit (0xEF00/1) |
| 0x11A708 | `can_msgobj_transmit` | [med/b13] loads a message object's data bytes + DLC and issues the transmit request (0xEFFF) |
| 0x11A762 | `can_tx_status` | [med/b13] reports whether message object 0 transmit is still busy (bit15 of control) |
| 0x11A780 | `can_pop_highest_bit` | [high/b13] finds the highest set bit of a pending-object mask via LZCOUNT and clears it (XP0-guarded) |
| 0x11A7A4 | `can_rx_poll_obj` | [med/b13] poll one received message object: pop pending bit, fetch descriptor, hand data to interface layer |
| 0x11A7F6 | `can_rx_poll_fifo` | [med/b13] poll received message object(s), copy new data while NEWDAT set, forward to interface layer |
| 0x11A8B0 | `can_rx_check_obj` | [med/b13] checks a message object's RXOK/MSGLST flags (bits 2/3) and builds a service primitive |
| 0x11A90E | `can_drv_dispatch` | [med/b13] CAN hardware-driver command state machine (DAT_00f81a): open/close/reconfig/tx/status/rx, re-activates OS task 2 |
| 0x11AA22 | `can_obj_state_reset` | [high/b13] clears the 10-entry per-object state array (0xF6CB) and interface state (0xF82A) |
| 0x11AA3E | `can_app_reset` | [med/b13] resets CAN application state: layer states, flag words 0xFD52/0xFD54, lamp/network RAM |
| 0x11AAAE | `can_app_cmd_dispatch` | [high/g_prog10] CAN app-command dispatcher: idx 0..7 -> jmpi via 8-entry jump table at 0x110892 (handlers 0x11A9E6..0x11AA8C) |
| 0x11AB86 | `can_nm_handler` | [med/b13] application network-management / message state machine (DAT_00f7be): start/stop, lamp and counter frames |
| 0x11AFFC | `can_app_sm_b` | [med/b13] application-layer state machine B (DAT_00f7ba): on/off handshake, config + request frames |
| 0x11B29E | `can_app_sm_c` | [med/b13] application-layer state machine C (DAT_00f7bc): on/off, builds and dispatches the periodic TX frames 6/7/8 |
| 0x11B51A | `can_rx_frame0` | [med/b13] decode received config frame object 0 into 0xF697..0xF699 |
| 0x11B5B0 | `can_rx_frame1` | [med/b13] decode received config frame object 1 into 0xF69A/0xF69B |
| 0x11B626 | `can_rx_frame2` | [med/b13] decode received config frame object 2 into 0xF69C..0xF6A1 |
| 0x11B6A6 | `can_rx_frame3` | [med/b13] decode received config frame object 3 into 0xF6A2/0xF6A3, then call 0x12AE62 |
| 0x11B6F4 | `can_rx_vehicle_speed` | [med/q_io] CAN message object 4 (ID 0x77A) receive -> vehicle speed 0xF7A2; used only when cal 0x341.6=1 (inactive here, wired VSS used) |
| 0x11B740 | `can_nm_wakeup` | [med/b13] builds NM frame (code 0x27 object5=100) and sets status flag FD54.15 |
| 0x11B762 | `can_rx_frame5` | [med/b13] decode received frame object 5 (variable length) into 0xF6B1.., set boot/flags bits |
| 0x11B7AA | `can_timeout_8ms` | [med/b13] 8 ms hook: decrement network request watchdog counters, re-send NM frames on timeout |
| 0x11B848 | `can_timeout_32ms` | [med/b13] 32 ms hook: network request watchdog for one channel, re-send NM frame on timeout |
| 0x11B880 | `can_timeout_128ms` | [med/b13] 128 ms hook: network request watchdog, re-send NM frame on timeout |
| 0x11B8B0 | `can_tx_build_10ms` | [med/b13] 10 ms task (task8): sample TPS, build engine status bytes and schedule periodic TX frames |
| 0x11B9CA | `can_tx_fill_frame7` | [med/b13] fill TX frame object 7 (engine data: 0xF7EC word, 0xF689/0xF68A/0xF68B) and reload its period |
| 0x11BA26 | `can_tx_fill_frame6` | [med/b13] fill TX frame object 6 (status/flag byte packing from FD52/FD54, 0xF68C..0xF68F) |
| 0x11BAE2 | `can_tx_fill_frame8` | [med/b13] fill TX frame object 8 (0xF690..0xF696) and reload its period counter |
| 0x11BB3E | `can_send_status_frame` | [med/b13] dispatch a status frame (code 0x20) to both app state machines B and C |
| 0x11BB6E | `can_lamp_update` | [low/b13] warning-lamp latch manager: apply lamp commands 'd'/'f'/'h'/'j'/' ' into NVM latch RAM 0xE634.. |
| 0x11BC00 | `can_lamp_latch_group` | [low/b13] latch network lamp group once into NVM byte 0xE634 (guarded by FD54.12) |
| 0x11BC10 | `can_lamp_decay` | [low/b13] decays a lamp timer (0xF6A4) by cal step and clears a pending lamp flag |
| 0x11BC3E | `can_lamp_init_all` | [low/b13] initialise all warning-lamp state (0xF6A5.., 0xF6AB[5]=0x69) and push initial lamp commands |
| 0x11BCA8 | `diag_seq_level_ramp` | [low/b14] [low/diag] sequence engine: ramp counter 0xF6A4 toward flash target 0x110891 by cal 0x2fc8, drive 2-stage level 0xF7A8 (0x10->0x20) and run opcode handler 11ba92 |
| 0x11BD2A | `diag_seq_event_1c` | [low/b14] [low/diag] sequence engine exit step: emit event 0x1c via 11a134, call 11ba62(0x6e), clear phase 0xF7BE |
| 0x11BD48 | `diag_cnt_decay_floor` | [low/b14] [low/diag] decay an NVM event counter (RAM 0xE634.. region, mis-resolved as cal) down toward floor cal 0x2fcd by step cal 0x2fce |
| 0x11BD72 | `os_task11_kline` | [high/b14] [high/os] task bit11: boot K-line protocol service [0x212]=0x1E0C (reused) |
| 0x11BD84 | `os_boot_svc_216` | [med/b14] [med/os] calls boot service [0x216] 4 ms K-line housekeeping (reused) |
| 0x11BD96 | `kline_proto_flags_clear` | [med/b14] [med/os] clears bits 0..3 of kline_proto_flags; called by 4 ms hook chain 13dbe8 |
| 0x11BDA0 | `os_wdt_reset_cnt_clear` | [med/b14] [med/os] 0xE630=0 (reused) |
| 0x11BDA6 | `ccp_stack_init` | [high/e3_c] [high/e3_c] CAN2/CCP stack power-on init (can2_if_reset, can2_desc_init, ccp_session_reset); called from init_main 0x1185A4 only if FD56.2 (CS2 variant). Replaces wrong ported name hw_engine_outputs_off |
| 0x11BDB4 | `can2_task` | [high/e3_c] [high/e3_c] OS task FDAA.15 (task table entry 16 @0x1106E6): can2_drv_dispatch(0xC01A). Replaces wrong ported name pwr_relay_mode_init |
| 0x11BDBE | `can2_svc_dispatch` | [high/e3_c] [high/e3_c] CAN2 service demux 0x11/0x0E/0x1D/0x1E/0x1F/0x20 between CCP network layer and CAN2 interface/driver |
| 0x11BE96 | `can2_if_handler` | [high/e3_c] [high/e3_c] CAN2 interface layer (state 0xC088): open/reset, list/single TX, read RX data/status, RX/TX indications -> object callbacks |
| 0x11C0D2 | `can2_hw_enable` | [high/e3_c] [high/e3_c] configure CAN2, clear FD66.2, XP1IC=0x16 + IE |
| 0x11C0E2 | `can2_hw_config` | [high/e3_c] [high/e3_c] program CAN2 0xEE00: CSR 0x74B, BTR 0x4900, masks, objects 1..15 from descriptors 0x110902 |
| 0x11C202 | `can2_hw_disable` | [high/e3_c] [high/e3_c] CAN2 INIT bit set (close) |
| 0x11C214 | `can2_msgobj_transmit` | [high/e3_c] [high/e3_c] single-frame transmit on a CAN2 message object |
| 0x11C244 | `can2_tx_queue_frames` | [high/e3_c] [high/e3_c] queue linked frame elements on a CAN2 object (start TX or append) |
| 0x11C2D2 | `can2_busoff_query` | [high/e3_c] [high/e3_c] status 3 if CAN2 CSR.BOFF else 0 |
| 0x11C2F0 | `can2_pop_highest_bit` | [high/e3_c] [high/e3_c] pop highest pending object bit, mask table 0x1108E2 |
| 0x11C314 | `can2_tx_done_poll` | [high/e3_c] [high/e3_c] TX-done mask 0xC01E -> indication 0x10 |
| 0x11C368 | `can2_rx_poll` | [high/e3_c] [high/e3_c] RX mask 0xC020 -> indication 0x0F with DLC+8 data; first-frame notice 0x0E (FD66.2) |
| 0x11C412 | `can2_status_change` | [high/e3_c] [high/e3_c] bus-off (flag 4) / bus-off left (flag 8) -> service 0x11 status 3/0 |
| 0x11C470 | `can2_drv_dispatch` | [high/e3_c] [high/e3_c] CAN2 driver state machine (0xC036 0/0x20/0x30); re-activates task FDAA.15 |
| 0x11C616 | `can2_desc_init` | [high/e3_c] [high/e3_c] clear TX queue heads 0xC03A, build object->descriptor table 0xC058 and mask 0xC038 from 0x110902 |
| 0x11C664 | `can2_if_reset` | [high/e3_c] [high/e3_c] clear object status 0xC003..7 and interface state 0xC088 |
| 0x11C67E | `thunk_can2_memcpy_b` | [high/e3_c] [high/e3_c] thunk to 0x11C684 |
| 0x11C684 | `can2_memcpy_b` | [high/e3_c] [high/e3_c] byte copy (dest r12, src r13, n r14); duplicate of lib_memcpy_b |
| 0x11C68A | `ccp_session_reset` | [high/e3_c] [high/e3_c] clear CCP states 0xC20E/0xC210/0xC212, FD66.5, error counters; reset TX pools |
| 0x11C6AA | `ccp_net_cmd` | [high/e3_c] [high/e3_c] network command 0=start (0x2C) 1=stop (0x2D); init_main calls (0) if FD56.2 |
| 0x11C6DC | `ccp_net_sm` | [high/e3_c] [high/e3_c] CCP network state machine 0xC212 (stopped/running/bus-off) |
| 0x11C7C2 | `ccp_net_mirror` | [med/e3_c] [med/e3_c] second listener of network notifications, state 0xC20E, error count only |
| 0x11C82A | `ccp_session_sm` | [high/e3_c] [high/e3_c] CCP session layer 0xC210 (off/on/suspended), FD66.5, object callbacks via os_far_call, CRM send |
| 0x11C962 | `ccp_net_notify` | [high/e3_c] [high/e3_c] send notification 0x22 'o'/'n'/'p' to session SM and mirror |
| 0x11C992 | `ccp_net_clr_c00c` | [low/e3_c] [low/e3_c] fill 0xC00C/0xC00D with 0xFF (no reader found) |
| 0x11C9AA | `ccp_net_busoff` | [high/e3_c] [high/e3_c] bus-off: reconfigure CAN2, notify 'p', FD66.6 set, state 0x30 |
| 0x11C9D6 | `ccp_net_stop` | [high/e3_c] [high/e3_c] stop: close CAN2, notify 'n', count bus-off in 0xC010 |
| 0x11CA02 | `ccp_busoff_count_inc` | [high/e3_c] [high/e3_c] saturating byte increment, step/limit program 0x110979/0x11097A |
| 0x11CA1E | `ccp_net_abort` | [high/e3_c] [high/e3_c] dead code (no callers): count bus-off, clear FD66.6, notify mirror 0x23 |
| 0x11CA3A | `ccp_txpool_reset_wrap` | [high/e3_c] [high/e3_c] calls ccp_txpool_reset. Replaces wrong ported name hw_init_cc7_capture |
| 0x11CA40 | `ccp_cro_rx_callback` | [high/e3_c] [high/e3_c] CAN2 object-1 callback (ptr @0x110938): fetch CRO into 0xC09E..0xC0A6, FD66.3, call ccp_task 0x120ED2; not a Ghidra function |
| 0x11CAA4 | `ccp_dto_tx_callback` | [high/e3_c] [high/e3_c] CAN2 TX-object callback: FD66.4, activate task FDAA.14; not a Ghidra function |
| 0x11CAB0 | `ccp_send_crm` | [high/e3_c] [high/e3_c] send prepared CCP reply (primitive 0x30/0x8C) |
| 0x11CACA | `ccp_daq_send_odts` | [high/e3_c] [high/e3_c] transmit one CCP DAQ list (ODT = PID + 7 sampled bytes), DAQ descriptors 0x11097C, overload event FE 01 .. 'DEAD' |
| 0x11CC5C | `ccp_txpool_reset` | [high/e3_c] [high/e3_c] mark TX element pools 0xC0D2/0xC192/0xC1F2 free (if FD56.2) |
| 0x11CCA0 | `ccp_build_crm_frame` | [high/e3_c] [high/e3_c] build CRM TX element 0xC0B2 from 0xC0A8..0xC0AF |
| 0x11CD0A | `calram_clear_ccp_area` | [high/e3_c] [high/e3_c] zero RAM 0x10F800..0x10FFEE (CCP work area); init_main, FD56.2 only |
| 0x11CD30 | `calram_copy_flash_to_ram` | [high/e3_c] [high/e3_c] copy cal flash 0x108000..0x10F7FF to CS2 RAM (ADDRSEL2 0x883 -> 0x1083 overlay) |
| 0x11CD7A | `calram_copy_tail` | [high/e3_c] [high/e3_c] copy flash 0x10FFF0..0x10FFFF to CS2 RAM |
| 0x11CDC2 | `ccp_resume_restore_if_req` | [high/e3_c] [high/e3_c] if FD66.9 call ccp_resume_restore |
| 0x11CDCC | `calram_store_at_powerdown` | [high/e3_c] [high/e3_c] power-down CCP STORE/RESUME: ID check, erase cal sector, program RAM page and/or RESUME block |
| 0x11CEC0 | `calram_select_ram_page` | [high/e3_c] [high/e3_c] ADDRSEL2=0x1083, DPP2=0x43 (RAM overlays cal space) |
| 0x11CECE | `ccp_resume_restore` | [high/e3_c] [high/e3_c] restore RESUME data from flash 0x10F804 (header 0x10F800/2) to list 0x1114D4 |
| 0x11CF88 | `calram_program_flash` | [high/e3_c] [high/e3_c] program CS2 RAM page into cal flash 0x108000.. via boot flash service |
| 0x11D0D4 | `ccp_resume_save` | [high/e3_c] [high/e3_c] program RESUME data (list 0x1114D4) to flash 0x10F804.. + header |
| 0x11D214 | `isr_trap64_fatal_reset` | [high/b14] [high/crank_isr] store error 0xE631, software reset (reused) |
| 0x11D22C | `isr_pad_ret_1` | [low/b14] [low/os] 2-byte RET pad between trap handlers (alignment) |
| 0x11D22E | `isr_trap65_fatal_reset` | [high/b14] [high/crank_isr] store error 0xE62E, software reset (reused) |
| 0x11D246 | `isr_pad_ret_2` | [med/zz_e2_extra] [low/os] 2-byte RET pad between trap handlers (alignment) |
| 0x11D248 | `isr_trap66_fatal_reset` | [high/b14] [high/crank_isr] store error 0xE62F, software reset (reused) |
| 0x11D260 | `isr_pad_ret_3` | [high/e3_c] [high/e3_c] reti pad after trap 66 (not in export) |
| 0x11D262 | `isr_xp1_can2` | [high/e3_c] [high/e3_c] CAN2 interrupt (XP1 vector -> 0x110314), bank 0xFB2E; status/RX/TX-done, sends next queued frame, activates task FDAA.15 |
| 0x11E000 | `init_clear_flags_fd68` | [med/e3_c] [med/e3_c] zero flag bytes 0xFD68..0xFD77 at start (E2 name init_clear_flags_fd6c) |
| 0x11E03E | `ac_module_init` | [low/b14] [med/sensors_idle_ac] A/C power-on init: clear FD6C.15, E030=cal 0x28f, clear FD12.15, reset clutch/flag state |
| 0x11E056 | `ac_module_reset` | [med/b14] [med/sensors_idle_ac] A/C module reset (list2 path): as ac_module_init plus clears fan stage/timer |
| 0x11E076 | `ac_module_reset2` | [low/b14] [med/sensors_idle_ac] full A/C reset: clears FD12/FD14 bits, E07B, torque, fan state, resets clutch state and output |
| 0x11E0B4 | `ac_reset_flags` | [med/b14] [med/sensors_idle_ac] clears FDD2.0/.1 at init (reused) |
| 0x11E0BA | `ac_fan_task` | [high/b14] [high/sensors_idle_ac] A/C main 16 ms: pressure read, request, fan stage, cut-offs, clutch (reused) |
| 0x11E282 | `ac_dead_mask_lookup` | [low/b14] [low/sensors_idle_ac] dead code (no callers): returns 0xFD for arg 0..2 else 0xFB (output-driver mask constant) |
| 0x11E2AA | `ac_request` | [med/b14] [high/sensors_idle_ac] A/C request P2.3 -> FD6C.15 with delay; FD6C.13; sets FDD2.0; E078 (reused) |
| 0x11E694 | `ac_cutoff_conditions` | [low/b14] [med/sensors_idle_ac] compressor cut flags FD10/FD12 (rpm, speed, pressure, coolant, accel) (reused) |
| 0x11EA56 | `ac_clutch_state` | [low/b14] [med/sensors_idle_ac] compressor clutch state machine E07A, idle-up pre-engage, FD72.10 (reused) |
| 0x11EC3A | `ac_clutch_state_reset` | [med/b14] [med/sensors_idle_ac] reset clutch state machine: E07A=0, E29C=0, clear FD72.10/FD10 bits, set FD10.9, clear clutch timer/E006 |
| 0x11EC5C | `ac_flags_reset` | [low/b14] [med/sensors_idle_ac] clear A/C feature flags FD10/FD12 + E001..E01F block; set/clear FD12.5 per option cal (ac_option_bits bit1) |
| 0x11ECC2 | `ac_torque_estimate` | [med/b14] [med/sensors_idle_ac] compressor torque E078 from pressure and RPM (reused) |
| 0x11EE2C | `ac_pressure_read` | [high/b14] [high/sensors_idle_ac] ch10 (pin18) -> E2CC, only if cal 0x342.1 & FDD2.0; DTC 0x13 (reused) |
| 0x11EECC | `ccp_station_id` | [med/e3_c] [med/e3_c] returns 0x54454544; used by CCP handler 0x1208F2. Replaces wrong ported name lib_store_pair_6393 |
| 0x11EED6 | `ccp_stub_true_a` | [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 |
| 0x11EEDA | `ccp_stub_true_b` | [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 |
| 0x11EEDE | `ccp_stub_true_c` | [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 |
| 0x11EEE2 | `ccp_select_cal_page` | [high/e3_c] [high/e3_c] page 0x10:8000 -> RAM overlay; 0x00:8000 -> flash visible (ADDRSEL2 0x883, DPP2 0x423, access offset 0xF80000) |
| 0x11EF3E | `ccp_cal_page_ram` | [high/e3_c] [high/e3_c] ccp_select_cal_page(0x8000,0x10). Replaces wrong ported name diag_capture_block6 |
| 0x11EF4C | `ccp_get_cal_page` | [high/e3_c] [high/e3_c] active page from ADDRSEL2. Replaces wrong ported name diag_capture_walk |
| 0x11EF6C | `ccp_resume_startup` | [high/e3_c] [high/e3_c] start-up RESUME: 0xE642/0xE643 -> 0xC012/0xC013, FD66.9, restore, call 0x120000 |
| 0x11EFA0 | `ccp_resume_flags_save` | [high/e3_c] [high/e3_c] 0xC012/0xC013 -> NV 0xE642/0xE643. Replaces wrong ported name obd_m01_pid13_case |
| 0x11EFB2 | `ac_clutch_output` | [high/b14] [high/sensors_idle_ac] FD72.10 -> output driver FDB4.10 (reused) |
| 0x11EFCE | `lam_cl_reset` | [low/b14] [low/fuel] reset lambda closed-loop status: clear FD14 condition bits and timers E042/E043 |
| 0x11EFE8 | `lam_cl_status_8ms` | [med/b14] [med/fuel] task7 (8 ms) lambda closed-loop condition evaluator: derives FD14 enable/status bits from FD1A/FD1E/FD3A, hold timers E042/E043 and lam_factor_mean vs cal 0x2528/0x252a |
| 0x11F10A | `lam_adapt_init_nop` | [low/b14] [low/fuel] empty stub in module-init list (adaptation init done only on reset) |
| 0x11F10C | `lam_adapt_reset` | [med/b14] [med/fuel] reset list1 wrapper: lam_adapt_init(); E04B=0; clear FD14.14 |
| 0x11F118 | `lam_adapt_reset2` | [med/b14] [med/fuel] reset list2 wrapper: calls lam_adapt_init() |
| 0x11F11E | `lam_adapt_nv_restore` | [med/b14] [med/fuel] lambda adaptive NVM init/validate dispatcher (mode 0=clear-to-neutral,1=load cal defaults,3=validate band cells vs FDA4/FDA6,4=validate trims vs FDA4/FDA8) |
| 0x11F50C | `lam_adapt` | [med/b14] [med/fuel] lambda adaptation state machine E2D4; gates learning and selects E07E/E07F (reused) |
| 0x11F858 | `lam_adapt_learn` | [med/b14] [med/fuel] background job 4: per-band learning of E7E7/E7EC cells and LS fit to E080/E081 and stored E7E0/E7E1 (reused) |
| 0x11FB8C | `lam_adapt_init` | [med/b14] [med/fuel] load adaptives from NVM mirror into working copies; recompute band centers/readiness (reused) |
| 0x11FBC2 | `lam_adapt_cells_ready` | [med/b14] [med/fuel] FD14.13 = (sum of per-band learned counters E7E2..E7E6 >= 4): enough cells to run the LS fit |
| 0x11FBEA | `lam_adapt_calc_band_center` | [med/b14] [med/fuel] E083[0..4] = (lam_adapt_band_hi[i] + lam_adapt_band_lo[i]) / 2: per-band learned center |
| 0x11FC08 | `diag_poweron_count_inc` | [med/b15] increment power-on counter e6c8/e6ca (or NV e7c2 in boot mode) |
| 0x11FC2A | `diag_counters_reset` | [med/b15] reset run-time/power-on/DTC-env counters by reset reason |
| 0x11FC98 | `diag_runtime_minute_tick` | [med/b15] 1 s tick: e2d6 seconds, rollover at 60 -> run-time minutes e6c4/e6c6 |
| 0x11FCB4 | `dtc_freeze_frame_capture` | [med/b15] capture DTC freeze-frame snapshot into e643-e649 (once per event, fdd2.2) |
| 0x11FD06 | `kwp_check_mem_access` | [med/b16] validate [addr,len] against read-window (mode1) and/or write-window (mode0) cal tables; return 1 if allowed |
| 0x11FD54 | `diag_immo_status_bits` | [high/b16] packs key state 0xE37C and run latch FD6A.15 for the access masks (no immobilizer data despite the name): bit0 latch set, bit1 key state >= 2, bit2 key state < 2, bit3 latch clear (= E2 0x124186) |
| 0x11FD8E | `kwp_immo_access_check` | [high/b16] access-byte immobilizer gate, returns 1 = allowed: bit6 (0x40) allowed only while immo_is_authorized 0x11FED4 = 0; bit5 (0x20) refused only while FD68.7 (running) and authorised (= E2 0x1241C0; checked asm 2026-12-08) |
| 0x11FDCC | `kwp_immo_access_check_40` | [high/b16] wrapper: kwp_immo_access_check(0x40) = allowed only while the immobilizer has not authorised the engine |
| 0x11FDD6 | `kwp_immo_access_gate` | [high/b16] allowed only if diag_immo_status_bits & 3 == 0 (key on, run latch clear) and kwp_immo_access_check(0x40) (not authorised) |
| 0x11FDEE | `obd_cond_engine_run_keyon_noimmo` | [med/b17] predicate: 1 when (fd20.10/fd20.11) and key-on (fd6c.7) and immo not authorized |
| 0x11FE0A | `obd_cond_engine_run_keyon` | [med/b17] predicate: 1 when (fd20.10/fd20.11) and key-on (fd6c.7) |
| 0x11FE1E | `obd_cond_immo_gate_a` | [med/b17] predicate: if immo_comm_state ok (124186&3==0) apply flag-0x40 immo gate (1241c0) |
| 0x11FE36 | `obd_cond_immo_gate_b` | [med/b17] predicate: apply flag-0x40 immo gate (1241c0), discards result |
| 0x11FE40 | `diag_mem_range_check` | [high/b17] checks a (addr32,len) request against the Read (cal 0x5a28,9 ent) or Write (cal 0x5a70,4 ent) address whitelist |
| 0x11FED4 | `immo_is_authorized` | [high/b17] getter: fdfc.0 when immo enabled else e798.0; feeds KWP immo status and engine-enable |
| 0x11FEEE | `fan_output` | [high/b19] copy logical fan requests to SPI output image FDB4 |
| 0x11FF30 | `lamp_coolant_output` | [high/b19] coolant-lamp request -> FDB4.8 output image |
| 0x11FF4C | `pump_relay_output` | [high/b21] [high/sensors_idle_ac] FD70.14 -> FDB4.12 fuel pump relay |
| 0x11FF68 | `main_relay_output` | [med/b21] [med/sensors_idle_ac] FD70.15 -> FDB4.11 main relay from command byte |
| 0x11FF92 | `stub_empty_128e58` | [high/b21] [high/os] empty RET stub, no callers |
| 0x11FF94 | `stub_ret_11ff94` | [high/e3_d] empty rets hook called by ign_transient_reset/ign_antijerk_calc (E2 stub_ret_129640); replaces wrong port name pump_handler_powerdown |
| 0x11FF96 | `lam_heater1_drive` | [high/e3_d] O2 heater 1 output P8.0: request FD6E.3, shadow FD58.6, diag inhibit FD58.5, gate FD32.10 (E2 0x12FD9A); replaces wrong port name pump_handler_powerdown2 |
| 0x11FFB2 | `lam_heater2_drive` | [high/e3_d] O2 heater 2 output P8.5: request FD6E.4, shadow FD58.8, diag inhibit FD58.7, gate FD32.11 and cal 0x013C bit5 (E2 0x12FDB6) |
| 0x11FFD8 | `out_main_relay_hold_drive` | [med/b26] drive main-relay-hold pin P6.6 (1=hold,0=release) with FD5E shadow |
| 0x11FFFE | `os_isr_dummy_reti` | [high/e3_d] application vector 0 handler (reti), jumped to from vector slot 0x110210 (E2 0x13DE3E) |
| 0x120000 | `ccp_cold_start_event` | [high/e3_d] CCP init at start-up: resource availability 0xB804 (3 if FD56.2 else 2), resume DAQ restart, sends CCP event message FE 20 (cold-start request); replaces wrong port name obd_m02_sub00_case |
| 0x12007A | `ccp_cro_process` | [high/e3_d] CCP command processor: pre-fills DTO, CONNECT/TEST when disconnected (station address 0x0001), else dispatches CRO command 0x01-0x23 via jump table 0x111502 |
| 0x12011E | `ccp_cmd_connect` | [high/e3_d] CCP 0x01 CONNECT (connected state): station address 0x0001 -> ack, other address -> disconnect (0xC018=0) |
| 0x12014A | `ccp_cmd_set_mta` | [high/e3_d] CCP 0x02 SET_MTA: MTA0 (0xBF48/4A) or MTA1 (0xBF4C/4E) = 32-bit address, ext must be 0 |
| 0x1201C8 | `ccp_cmd_dnload` | [high/e3_d] CCP 0x03 DNLOAD: write 1-5 bytes at MTA0 after write-permission check, returns new MTA0 |
| 0x12034C | `ccp_cmd_upload` | [high/e3_d] CCP 0x04 UPLOAD: read 1-5 bytes from MTA0 after read-permission check |
| 0x1203F8 | `ccp_cmd_test` | [high/e3_d] CCP 0x05 TEST: ack if station address = 0x0001 |
| 0x12041E | `ccp_cmd_start_stop` | [high/e3_d] CCP 0x06 START_STOP: stop/start/prepare one DAQ list (state record 0xBEF4+8n) |
| 0x120540 | `ccp_cmd_disconnect` | [high/e3_d] CCP 0x07 DISCONNECT: end-session clears privileges, cal-page offset, DAQ lists (or resume-mode keep), 0xC018=0 |
| 0x1205AC | `ccp_cmd_start_stop_all` | [high/e3_d] CCP 0x08 START_STOP_ALL: stop all DAQ lists or start all prepared lists |
| 0x120624 | `ccp_cmd_get_active_cal_page` | [high/e3_d] CCP 0x09 GET_ACTIVE_CAL_PAGE via 0x11EF4C; replaces wrong port name obd_m01_pid15_case |
| 0x12066C | `ccp_cmd_set_s_status` | [high/e3_d] CCP 0x0C SET_S_STATUS: session status 0xB807 (mask 0xC7); STORE -> FD66.7, RESUME -> FD66.8/0xC012 |
| 0x1206E6 | `ccp_cmd_get_s_status` | [high/e3_d] CCP 0x0D GET_S_STATUS: returns 0xB807, no qualifier |
| 0x120710 | `ccp_cmd_build_chksum` | [high/e3_d] CCP 0x0E BUILD_CHKSUM: CRC-16/CCITT over <=0x80 bytes at MTA0 |
| 0x1207E0 | `ccp_cmd_short_up` | [high/e3_d] CCP 0x0F SHORT_UP: read 1-5 bytes at given address (ext 0) |
| 0x1208A4 | `ccp_cmd_clear_memory` | [high/e3_d] CCP 0x10 CLEAR_MEMORY: not supported (error 0x36) |
| 0x1208B0 | `ccp_cmd_select_cal_page` | [high/e3_d] CCP 0x11 SELECT_CAL_PAGE (needs CAL privilege) via 0x11EEE2; replaces wrong port name obd_m01_pid14_case |
| 0x1208F2 | `ccp_cmd_get_seed` | [med/e3_d] CCP 0x12 GET_SEED: protection status + seed for requested resource (security access; algorithm not documented) |
| 0x120990 | `ccp_cmd_unlock` | [med/e3_d] CCP 0x13 UNLOCK: checks key, grants privileges in 0xB806 (security access; algorithm not documented) |
| 0x120A4A | `ccp_cmd_get_daq_size` | [high/e3_d] CCP 0x14 GET_DAQ_SIZE: clears DAQ list, inits its ODTs, returns ODT count and first PID |
| 0x120AF4 | `ccp_cmd_set_daq_ptr` | [high/e3_d] CCP 0x15 SET_DAQ_PTR: list/ODT/element cursor 0xB810-0xB812 |
| 0x120B86 | `ccp_cmd_write_daq` | [high/e3_d] CCP 0x16 WRITE_DAQ: append 1/2/4-byte element (byte pointers) to current ODT |
| 0x120C9A | `ccp_cmd_exchange_id` | [high/e3_d] CCP 0x17 EXCHANGE_ID: builds slave ID at 0xBF24, sets MTA0, returns length, type 0xD7, availability/protection masks |
| 0x120CF4 | `ccp_cmd_program` | [high/e3_d] CCP 0x18 PROGRAM: not supported (0x36) |
| 0x120D00 | `ccp_cmd_move` | [high/e3_d] CCP 0x19 MOVE: not supported (0x36) |
| 0x120D0C | `ccp_cmd_get_ccp_version` | [high/e3_d] CCP 0x1B GET_CCP_VERSION: returns 2.1 |
| 0x120D36 | `ccp_cmd_diag_service` | [high/e3_d] CCP 0x20 DIAG_SERVICE: not supported (0x36) |
| 0x120D42 | `ccp_cmd_action_service` | [high/e3_d] CCP 0x21 ACTION_SERVICE: not supported (0x36); replaces wrong port name obd_m01_pid06_case |
| 0x120D4E | `ccp_cmd_program6` | [high/e3_d] CCP 0x22 PROGRAM_6: not supported (0x36); replaces wrong port name obd_m01_pid07_case |
| 0x120D5A | `ccp_cmd_dnload6` | [high/e3_d] CCP 0x23 DNLOAD_6: write 6 bytes at MTA0; common DTO send tail at 0x120EA2 |
| 0x120ED2 | `ccp_task` | [high/e3_d] OS task slot 0x1106EA: FD66.3 -> ccp_cro_process, FD66.4 -> ccp_daq_service_pending |
| 0x120EE8 | `ccp_daq_list_send` | [high/e3_d] transmit due ODTs of an active DAQ list (0x11CACA); returns 1 when list complete |
| 0x120F8E | `ccp_daq_event_e0e6` | [high/e3_d] DAQ trigger for list number in 0xE0E6 (called from 0x139148/0x1391F8); sets pending bit in 0xB80E if not complete |
| 0x120FAA | `ccp_daq_event_list4` | [high/e3_d] DAQ trigger for list index 4 (from task 0x139276); pending bit 0x0800 in 0xB80E |
| 0x120FBE | `ccp_daq_list5_step` | [high/e3_d] sends one ODT of DAQ list 5 (state 0xBF1C) per call (from 0x1394FC) |
| 0x12100C | `ccp_daq_service_pending` | [high/e3_d] sends the highest-priority pending DAQ list from 0xB80E, clears its bit when done |
| 0x121030 | `ccp_daq_odt_init` | [high/e3_d] init N ODTs (16 B each): ctrl=0, PID=first++, 7 element pointers = 0x5224 (constant 0x55); replaces wrong port name os_srst_loop |
| 0x121062 | `ccp_daq_odt_init_loop` | [high/e3_d] Ghidra-split loop test of ccp_daq_odt_init (same function) |
| 0x12106C | `ccp_build_slave_id` | [high/e3_d] copies {ptr,len} items of 0x111228 into a buffer, returns length |
| 0x12109A | `ccp_mem_access_check` | [high/e3_d] returns privilege mask required for [addr,len] from read table 0x11126A (7) or write table 0x11124C (3); sets FD10.11 cal-page redirection flag; 0xBC if outside |
| 0x12111E | `ccp_crc16_ccitt` | [high/e3_d] CRC-16 poly 0x1021 init 0xFFFF over far memory, table 0x1112B0 |
| 0x12114E | `ccp_daq_list_index` | [high/e3_d] maps CCP DAQ list number to index 0-5 via 0x1114FC {1,2,3,4,0x1E,0x1F}; 6 = invalid; replaces wrong port name lib_check_triple_w |
| 0x121164 | `ccp_far_to_near` | [high/e3_d] converts 24-bit address to a DPP near pointer (DPP0-3 compare), 0 if not reachable |
| 0x1211BA | `ccp_far_write_dword` | [high/e3_d] writes two words at far address r13:r12 |
| 0x1211C4 | `immo_state_machine` | [high/b15] periodic immo comm/compare state machine (state e34c, flags fd0e) |
| 0x121294 | `immo_plausibility_task` | [med/b15] 1 s immo plausibility/fault-penalty task (e796 penalty, telltale fd70/fdf8) |
| 0x1213A0 | `immo_is_passed` | [high/b15] getter: returns immo_flags(fd0e) bit4 (immo passed) |
| 0x1213A8 | `immo_frame_decode` | [high/b15] decode immo bit frame from f89c; detect 0x1ff sync; assemble rx code into e5d4 |
| 0x121470 | `immo_frame_decode_case0` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x1214BA | `immo_frame_decode_case1` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x1214F4 | `immo_frame_decode_case2` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x121514 | `immo_frame_decode_case3` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x121542 | `immo_frame_decode_case4` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x121584 | `immo_frame_decode_case5` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x12159C | `immo_frame_decode_case6` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x1215BA | `immo_frame_decode_case7` | [med/e3_d] jump-table case body inside immo_frame_decode |
| 0x1215DA | `immo_frame_decode_tail` | [med/e3_d] tail of immo_frame_decode switch |
| 0x1215E0 | `immo_authorize_integrity_check` | [high/b15] anti-tamper: verify coded authorize flags e7a0-e7a3 vs fdfc |
| 0x121666 | `immo_init_reset` | [med/b15] immo key-on init/reset; select compare mode e5d2; virgin/relearn handling |
| 0x1217D0 | `immo_clear_penalty` | [med/b15] clear immo penalty/fault state by reset reason (fdf8, e796, timeout, key counts) |
| 0x121816 | `immo_authorize_set_both` | [high/b15] seed consistent coded authorize pattern at shutdown (e7a0=2/e7a1=3, e7a2=1/e7a3=2) |
| 0x121834 | `immo_comm_request` | [med/b15] request immo comm phase (immo_flags 0x2000, fd16.1, FUN_12ff16(2)) |
| 0x12184E | `immo_force_authorized` | [med/b15] force authorized state (fdfc/1, e7a0=2/e7a1=3, fd6e/0x400); return 2 |
| 0x12186A | `immo_key_on_manager` | [high/b15] key-on immo manager: virgin/relearn, key count e795/e642, EEPROM persist |
| 0x121A54 | `immo_set_learn_pending` | [med/b15] set learn-pending authorize (fdfc/2, e7a2=2/e7a3=3), then os_reset_clean |
| 0x121A72 | `immo_compare_dispatch` | [high/b15] dispatch compare sub-handler by immo_compare_mode e5d2 (1/2/3) |
| 0x121A96 | `immo_learn_compare` | [high/b15] learn mode: double-read, reject sentinels, store code e79a/~e79c, set fd0e.0x400 |
| 0x121B2C | `immo_compare_step` | [high/b15] normal compare step (mode 2): match->lock, mismatch->authorize, schedule relearn |
| 0x121BEC | `immo_relearn_step` | [med/b15] relearn/3rd-pass compare handler (mode 3) |
| 0x121C52 | `immo_finalize` | [med/b15] finalize compare pass; fd0e/0x100/0x800; cal 0x337 bit2 / e79a==0 authorize |
| 0x121C74 | `immo_propagate_runflag` | [high/immo_full] immo_flags.0 -> fd14.0x8000 (immo-not-authorized flag for lamp driver) |
| 0x121C80 | `immo_set_authorized` | [high/b15] set authorized (fdfc/1, fd6e/0x400, e7a0=2/e7a1=3) |
| 0x121C96 | `immo_set_locked` | [high/b15] set locked/not-authorized (clear authorize, e7a0=1/e7a1=2); wipe+relearn if needed |
| 0x121D44 | `immo_frame_restart` | [high/b15] reset bit engine, clear e5d4, arm reception (fd0e/0x200), timer=0x65 |
| 0x121D74 | `immo_get_bit` | [med/b15] decode a bit from a 3-sample group of the shift register |
| 0x121DA8 | `immo_decode_edge` | [med/b15] edge/transition sub-decoder used in frame-decode state 4 |
| 0x121E0E | `eep_record_present` | [high/b15] record valid when word equals mirror copy at +4 (active snapshot f892) |
| 0x121E5A | `immo_eep_wipe_records` | [high/b15] wipe immo EEPROM records (unlock 65ACF05A) and re-arm relearn |
| 0x121F18 | `dtc_ff_init` | [low/b15] mark freeze-frame slot ready (e64a=1), clear boot_mode_bits.0x40 |
| 0x121F22 | `dtc_env_clear` | [med/b15] clear DTC-environment arrays e6d4[]/e6d6[], set e64a=1/e64b=0 |
| 0x121F6E | `kwp_service_dispatch` | [med/b15] KWP service-table dispatcher (table 0x1117f8); NRC 0x11 or far-call handler |
| 0x121FB6 | `kwp_session_cleanup` | [low/b15] KWP/diag session cleanup; clear boot/fdc6 bits, optional FUN_132788 |
| 0x121FCE | `diag_lamp_on_req` | [low/b15] set fd16.6 and raise lamp request FUN_12ff16(2) |
| 0x121FD8 | `diag_lamp_off_req` | [low/b15] clear fd16.6 and lower lamp request FUN_12ff16(3) |
| 0x121FE2 | `kwp_comm_control_reset` | [low/b15] clear fd1e.5/fd16 comm-control and lamp state |
| 0x121FF4 | `diag_clear_fd16_b3` | [med/b15] clear fd16 bit3 |
| 0x121FF8 | `kwp_read_data_by_lid` | [med/b15] build KWP readDataByLocalId response (items e09b, source-select e308) |
| 0x12208E | `stub_ret` | [high/b15] empty stub: single return |
| 0x122090 | `kwp_read_id_block_53e0` | [low/b15] KWP id-block response: copy 24 bytes via cal pointer table 0x53e0 |
| 0x1220A0 | `kwp_neg_resp` | [high/b16] application KWP: build negative response (save req SID to fc1e, resp_sid=0x7F, byte0=NRC, ready=3) |
| 0x1220BE | `kwp_svc_stop_comm` | [med/b16] service 0x82 handler: if ready==1 set boot_mode_bits.6, resp 0xC2 (StopCommunication pos resp) |
| 0x1220E2 | `kwp_svc_tester_present` | [high/b16] service 0x3E TesterPresent: if ready==1 resp 0x7E else NRC 0x12 |
| 0x122104 | `diag_flash_prog_id` | [med/b16] program 20-byte ECU-ID/programming staging buffer 0xF77A into flash (unlock key seq, flash_program_copy seg 0x11) |
| 0x12214A | `kwp_find_service` | [high/b16] look up request SID (fc1d) in 12-entry service table 0x1117F8 (stride 6); leaves index in e09a, returns 1 if found |
| 0x12217A | `kwp_session_permitted` | [high/b16] return 1 if current session mask e64a is permitted by arg mask ((e64a & mask)==e64a) |
| 0x122194 | `kwp_find_session_subfn` | [high/g_prog11a] scan the 4 diagnostic-session sub-function codes at 0x1117f4 (C0 B0 A0 80) for kwp_req_subfn |
| 0x1221C2 | `kwp_rdbli_find` | [high/g_prog11b] readDataByLocalIdentifier: validates localId via range table 0x111a1c then searches descriptor table 0x111840 |
| 0x122270 | `kwp_wdli_check_mode` | [med/b16] WriteDataByLocalId: validate transfer/mode byte (resp_byte0) against record type at 0x111903, return 0/1/2 |
| 0x1222DA | `kwp_rdli_emit_block` | [high/g_prog11a] KWP RDLI(0x21): copies len bytes into response, each from a 16-bit source address read out of the pointer pool at ptr (file 0x113e0+) |
| 0x1222FE | `kwp_copy_resp_to_mem` | [med/b16] copy count bytes from response buffer (fc1d+off) to a linear memory address (WriteMemoryByAddress payload) |
| 0x122324 | `kwp_svc_session_control` | [high/b16] service 0x10 StartDiagnosticSession: match session code, set session mask e64a=1<<idx, resp 0x50 |
| 0x12239C | `kwp_svc_read_data_by_lid` | [high/b16] service 0x21 ReadDataByLocalId (resp 0x61): handles LID 0x81 ECU-ID, 0xE0/0xE1 dynamic blocks, default measurement block |
| 0x1223F4 | `kwp_rdli_case1_nrc12` | [high/b16] RDLI switch case 1: send NRC 0x12 (subFunctionNotSupported) |
| 0x122400 | `kwp_rdli_case2_nrc11` | [high/b16] RDLI switch case 2: send NRC 0x11 (serviceNotSupported) |
| 0x12240C | `kwp_rdli_case3_nrc22` | [high/b16] RDLI switch case 3: send NRC 0x22 (conditionsNotCorrect) |
| 0x122418 | `kwp_rdli_case4_nrc22` | [high/b16] RDLI switch case 4: send NRC 0x22 (conditionsNotCorrect) |
| 0x122424 | `kwp_rdli_case0_read` | [high/b16] RDLI switch case 0: LID read body (0x81 ECU-ID / 0xE0 / 0xE1 / default), builds response (duplicate of inline body in 122c96) |
| 0x1226AE | `kwp_svc_ddli` | [high/b16] service 0x2C DynamicallyDefineLocalId (resp 0x6C): define identifier 0xE0 (by record) or 0xE1 (by memory list) |
| 0x122A2A | `kwp_svc_write_mem_by_addr` | [high/b16] service 0x3D WriteMemoryByAddress (resp 0x7D): access-check addr range then copy payload to memory |
| 0x122B0C | `kwp_svc_write_data_by_lid` | [high/b16] service 0x3B WriteDataByLocalId (resp 0x7B): LID 0x81 writes ECU-ID buffer F77A, else dispatch write record handler |
| 0x122CAE | `kwp_svc_clear_diag` | [high/b16] service 0x14 ClearDiagnosticInformation (resp 0x54): clears all (subfn 0xFF) or current DTCs via 138138/1381E0 |
| 0x122D3A | `kwp_svc_ecu_reset` | [high/b16] service 0x11 ECUReset (resp 0x51): dispatch reset record (table 0x111910, RIDs FF/80/82/83) via os_far_call |
| 0x122E0C | `kwp_svc_start_routine` | [high/b16] service 0x31 StartRoutineByLocalId (resp 0x71): dispatch routine (table 0x111930, RIDs A0..A6) via os_far_call |
| 0x122F1C | `kwp_svc_stop_routine` | [high/b16] service 0x32 StopRoutineByLocalId (resp 0x72): dispatch stop-routine (table 0x11196C, RID A0) via os_far_call |
| 0x122FD6 | `kwp_svc_io_control` | [high/b16] service 0x30 InputOutputControlByLocalId (resp 0x70): take/return control of output via table 0x111974 (42 LIDs) |
| 0x12319E | `kwp_routine_wdli81_stub` | [med/b16] WriteDataByLocalId LID 0x81 record handler stub, returns 0 (LID 0x81 handled by inline ID path in 123406) |
| 0x1231A2 | `kwp_routine_a0` | [med/b16] RoutineControl RID 0xA0 start: actuator test, sets fdc6 bits 0-3; subfn 0/1 = activate/results |
| 0x123254 | `kwp_routine_a0_stop` | [med/b16] StopRoutine RID 0xA0: clear fdc6 bits 0-3 (end actuator test) |
| 0x1232CC | `kwp_routine_a1` | [med/b16] RoutineControl RID 0xA1 start: set fd1e bit 0x20 actuator, report active via fd1e |
| 0x12336C | `kwp_routine_a3` | [high/b16] RoutineControl RID 0xA3 = adaptation reset: if not immo-authorised and key on / engine stopped, set flag and nvm_clear_group_a_full 0x138BDE; no flash erase, immobilizer code untouched (= E2 0x123C66) |
| 0x12340A | `kwp_routine_a4` | [med/b16] RoutineControl RID 0xA4 start: requires crank sync; set fd16 bit 0x4000 unless 0x400 busy |
| 0x1234C8 | `kwp_routine_a2` | [med/b16] RoutineControl RID 0xA2 start: set fd16 bit 0x8, feedback read from fd74 bit 0x8 |
| 0x123576 | `kwp_routine_a6` | [med/b16] RoutineControl RID 0xA6 start: set fd16 bit 0x10, clear high nibble of f730 |
| 0x12362A | `kwp_build_status_block` | [med/b16] assemble 17-byte measurement/fault status block E089..E099 from DTC debounce/fault state for RDLI default LID |
| 0x12383E | `obd_svc_session_abort` | [med/b17] resets OBD/KWP service state (clears fd06.7/.6, e0a0, fd16.9, fc6a=0x7a) and, if cal 0x33c.0, queues msg via 11a9d2(3) |
| 0x123860 | `obd_service_dispatch` | [high/b17] OBD-II/ISO service dispatcher: matches request SID (fc1d) in 8-entry table 0x111a90, checks length, far-calls handler |
| 0x123922 | `obd_resp_continue` | [med/b17] multi-frame OBD response continuation: switch on e0a0 page-state, calls mode 03/06/09 paged handlers else finishes TX |
| 0x12393A | `obd_resp_continue_case1` | [high/e3_d] pager state 1 -> Mode 03 |
| 0x123940 | `obd_resp_continue_case2` | [high/e3_d] pager state 2 -> Mode 06 |
| 0x123946 | `obd_resp_continue_case3` | [high/e3_d] pager state 3 -> Mode 07 (new in E3) |
| 0x12394C | `obd_resp_continue_case4` | [high/e3_d] pager states 4-8 -> Mode 09; replaces wrong port name os_power_off |
| 0x123952 | `obd_resp_continue_case9` | [high/e3_d] pager states 9-16 -> Mode 09 |
| 0x123958 | `obd_resp_continue_case17` | [high/e3_d] pager state 0x11: re-issue Mode 09 INFOTYPE 06 (CVN pending); replaces wrong port name obd_m01_pid1c_case |
| 0x12396A | `obd_resp_finish_tx` | [med/b17] finalizes a queued OBD response: restores saved len/fc6a from f6b1/f6b2, 11a9d2(5), clears fd06.7, sets fd06.6 if StopComm pending |
| 0x1239AC | `obd_svc_stopcomm_clear` | [med/b17] clears StopCommunication-pending flag fd16.9 and, if cal 0x33c.0, queues msg via 11a9d2(6) |
| 0x1239BE | `obd_calc_pid04_load` | [med/b17] computes OBD PID 0x04 calculated engine load byte into e09e from baro curve, e484 and divisor curve |
| 0x123A52 | `obd_mode01_read_current_data` | [high/e3_d] OBD Mode 01: PID compare chain 00,01,03-07,0B-0F,11,13,14,15,1C,20,21,30,31 |
| 0x123D8E | `obd_mode02_read_freeze_frame` | [high/b17] OBD-II Mode 02 (service 0x02) ReadFreezeFrameData handler; frame# must be 0, switch on PID (fc1e), resp SID 0x42 |
| 0x123DB4 | `obd_m02_pid00_case` | [high/e3_d] Mode 02 PID 00: support mask cal 0x00E2-0x00E5; replaces wrong port name obd_m01_pid00_case |
| 0x123DDE | `obd_m02_sub02_case` | [med/b17] Mode02 PID 0x02 case: DTC that caused the stored freeze frame (e710) |
| 0x123DF8 | `diag_m02_pid03_fuelsys` | [low/b18] Mode02 PID0x03 freeze-frame fuel-system status from FDD2.15 flag (2 bytes) |
| 0x123E2A | `diag_m02_pid04_load` | [med/b18] Mode02 PID0x04 freeze-frame calculated load = diag_ff_load (e68c) |
| 0x123E44 | `diag_m02_pid05_coolant` | [med/b18] Mode02 PID0x05 freeze-frame coolant temp via diag_pid_temp_conv(2) |
| 0x123E60 | `diag_m02_pid06_stft` | [med/b18] Mode02 PID0x06 freeze-frame short fuel trim = diag_ff_stft (e68d) |
| 0x123E7A | `diag_m02_pid07_ltft` | [med/b18] Mode02 PID0x07 freeze-frame long fuel trim = diag_ff_ltft (e68e) |
| 0x123E94 | `diag_m02_pid0b_map` | [med/b18] Mode02 PID0x0B freeze-frame intake MAP via diag_pid_load_conv(1) |
| 0x123EB0 | `diag_m02_pid0c_rpm` | [med/b18] Mode02 PID0x0C freeze-frame RPM via diag_pid0c_rpm_conv(1), 2 bytes |
| 0x123ED6 | `diag_m02_pid0d_speed` | [med/b18] Mode02 PID0x0D freeze-frame vehicle speed via diag_pid_byte_select(2) |
| 0x123EF2 | `diag_m02_pid_unsupported_a` | [med/b18] Mode02 unsupported-PID stub: negative response 0x12 (jump-table filler) |
| 0x123EF6 | `diag_m02_pid_unsupported_b` | [med/b18] Mode02 unsupported-PID stub: negative response 0x12 |
| 0x123F08 | `diag_mode03_read_dtc` | [high/b18] OBD Mode0x03 read stored DTCs (resp SID 0x43), multi-frame via diag_resp_cont_state |
| 0x123F4E | `diag_mode04_clear_dtc` | [high/b18] OBD Mode0x04 clear DTCs (resp SID 0x44); calls clear-DTC fn when not inhibited |
| 0x123F7E | `diag_mode06_test_results` | [med/b18] OBD Mode0x06 on-board monitor test results (resp SID 0x46) |
| 0x124158 | `obd_mode07_read_pending_dtc` | [high/e3_d] OBD Mode 07 (new in E3): pending DTCs, 3 per frame, via 0x134F78 |
| 0x12419E | `diag_mode09_vehicle_info` | [high/b18] OBD Mode0x09 vehicle information dispatcher (resp SID 0x49), INFOTYPE sub-handler |
| 0x1241BA | `diag_m09_infotype00_case` | [high/e3_d] Mode 09 INFOTYPE 00: support mask cal 0x00E7-0x00EA (FC 00 00 00) |
| 0x1241EA | `diag_m09_infotype01_case` | [high/e3_d] Mode 09 INFOTYPE 01: VIN message count 5 |
| 0x1241FA | `diag_m09_infotype02_case` | [high/e3_d] Mode 09 INFOTYPE 02: VIN frame dispatch by 0xE0B6 via table 0x1115AE |
| 0x12420C | `diag_m09_vin_msg1` | [high/b18] Mode09 INFOTYPE02 VIN message 1 (3 pad + VIN[0]=diag_vin 0x110110) |
| 0x124230 | `diag_m09_vin_msg2` | [high/b18] Mode09 INFOTYPE02 VIN message 2 (diag_vin 0x110111..114) |
| 0x124260 | `diag_m09_vin_msg3` | [high/b18] Mode09 INFOTYPE02 VIN message 3 (diag_vin 0x110115..118) |
| 0x124290 | `diag_m09_vin_msg4` | [high/b18] Mode09 INFOTYPE02 VIN message 4 (diag_vin 0x110119..11c) |
| 0x1242C0 | `diag_m09_vin_msg5` | [high/b18] Mode09 INFOTYPE02 VIN message 5 (diag_vin 0x11011d..120), ends sequence |
| 0x1242EE | `diag_m09_seq_reset` | [high/b18] Mode09 sequence terminator: clears cont-state/boot bit7 (VIN table entry) |
| 0x1242FE | `diag_m09_infotype03_count` | [med/b18] Mode09 INFOTYPE03 CALID message count = 8 |
| 0x12430E | `diag_m09_cvn_frame` | [med/b18] Mode09 CVN frame builder: bytes from diag_calid_cvn_data rendered ASCII-hex |
| 0x124324 | `diag_m09_cvn_msg1` | [med/b18] Mode09 INFOTYPE04 CVN message 1: ASCII-hex of cvn bytes 0x2372/0x2373 |
| 0x1243CE | `diag_m09_cvn_msg2` | [med/b18] Mode09 INFOTYPE04 CVN message 2: ASCII-hex of cvn bytes 0x2374/0x2375 |
| 0x124478 | `diag_m09_calid_msg3` | [med/b18] Mode09 INFOTYPE04 CALID message 3: ASCII-hex of cal 0x2376 |
| 0x1244DC | `diag_m09_calid_msg4` | [med/b18] Mode09 INFOTYPE04 CALID message 4 (all zero) |
| 0x1244FC | `diag_m09_calid_msg5` | [med/b18] Mode09 INFOTYPE04 CALID message 5 (cal 0x237c..237f) |
| 0x12452C | `diag_m09_calid_msg6` | [med/b18] Mode09 INFOTYPE04 CALID message 6 (cal 0x2380..2383) |
| 0x12455C | `diag_m09_calid_msg7` | [med/b18] Mode09 INFOTYPE04 CALID message 7 (cal 0x2384..2387) |
| 0x12458C | `diag_m09_calid_msg8` | [med/b18] Mode09 INFOTYPE04 CALID message 8 (cal 0x2388..238b), ends sequence |
| 0x1245BA | `diag_m09_calid_seq_reset` | [high/b18] Mode09 CALID sequence terminator (clears cont-state/boot bit7) |
| 0x1245C8 | `diag_m09_infotype05_count` | [med/b18] Mode09 INFOTYPE05 CVN message count = 1 |
| 0x1245D6 | `diag_m09_infotype06_cvn` | [high/e3_d] Mode 09 INFOTYPE 06 CVN = boot checksum 0xFC7E; pending -> NRC 0x78 + pager state 0x11 retry (E2 name diag_m09_infotype06_perf was a misreading) |
| 0x124640 | `kwp_send_response` | [high/b18] Finalize diag response: status 0=positive(SID), 1/2/3=negative 0x22/0x12/0x78 |
| 0x124686 | `diag_pid_temp_conv` | [high/b18] Temperature PID byte = min(round(raw*0.625),255); src 0 coolant,1 e227,2 diag_ff_temp |
| 0x1246D0 | `diag_pid_load_conv` | [med/b18] Load/MAP PID byte = min(round(raw*0.359)+10,255); src 0 e26f,1 diag_ff_map |
| 0x124718 | `diag_pid0c_rpm_conv` | [high/b18] RPM PID word = raw<<2 to resp buffer; src 0 live e438, 1 diag_ff_rpm |
| 0x124736 | `ign_obd_pid0e_convert` | [high/b18] OBD PID 0x0E timing advance: round(0.75*ign_adv_next)+82 |
| 0x124764 | `diag_pid_o2_conv` | [med/b18] O2 voltage PID byte = min(round(raw*1.953),255); src 1 lam_o2_up, 0 lam_o2_down |
| 0x1247A6 | `diag_pid_byte_select` | [high/b18] Return raw PID byte: src 0 sens_tps_raw4, 1 vss_speed, 2 diag_ff_speed(e68f) |
| 0x1247CE | `obd_mode04_mil_off` | [high/e3_d] after Mode 04: clear MIL status FD6C.10, request FD5A.8, lamp output FDB6.9 unless FD5A.7 |
| 0x1247DE | `crank_phase_test` | [med/b19] no-cam 720-deg phase verification state machine, per-180deg |
| 0x1253B4 | `crank_phase_test_init` | [high/b19] init-list2 hook: reset test, count phase-in-doubt start E6F0 |
| 0x1253E4 | `crank_phase_test_keyon` | [high/b19] key-on hook: reset test + refresh option mirrors |
| 0x1253EE | `crank_phase_stats_clear` | [high/b19] clear phase stat counters E6E4..E6F8, sync counters E720/E722 |
| 0x12542E | `diag_option_mirror_update` | [high/b19] build diag option-status bytes E0A3/E0A4 from cal |
| 0x125468 | `crank_phase_test_reset` | [high/b19] put phase test back to initial state (state 0x10) |
| 0x12555A | `crank_phase_test_conditions` | [med/b19] per-event: compute enable/part-load/idle steady flags FD18 |
| 0x1258EA | `crank_phase_acc_add` | [high/b19] E310 = sat16(E310 + r12) signed |
| 0x1258FE | `crank_phase_acc_sub` | [high/b19] E310 = sat16(E310 - r12) signed |
| 0x125912 | `fan_init` | [high/b19] init-list1 hook: calls fan_reset |
| 0x125918 | `lamp_coolant_keyon` | [high/b19] key-on bulb check of coolant over-temp warning lamp |
| 0x125942 | `fan_keyoff_hold` | [high/b19] key-off: request ECU power hold for fan after-run |
| 0x125950 | `fan_afterrun_flag_clear` | [high/b19] clear FDD2.4 fan-after-run-started flag |
| 0x125954 | `fan_control` | [high/b19] cooling-fan state machine E0B0 incl after-run + fan idle-up E314 |
| 0x125C82 | `lamp_coolant_logic` | [high/b19] coolant over-temp warning lamp request FD70.9 |
| 0x125CFA | `lamp_coolant_can_flag` | [high/b19] coolant over-temp hysteresis -> FD54.0 for CAN message |
| 0x125D2E | `fan_afterrun_start` | [high/b19] decide/start fan after-run when engine stopped |
| 0x125D80 | `fan_reset` | [high/b19] fan module reset: clear timers/state/requests |
| 0x125DA2 | `os_init_stub_12638e` | [high/b19] empty init hook (single rets) |
| 0x125DA4 | `lam_purge_keyon` | [high/b19] purge key-on: reset + arm PWM0 interrupt |
| 0x125DB2 | `lam_purge_keyoff` | [high/b19] purge key-off: lam_purge_reset |
| 0x125DB8 | `lam_purge_init` | [high/b19] purge init-list2 hook: lam_purge_reset |
| 0x125DBE | `lam_purge_control` | [high/b19] canister-purge controller: mode/state/flow/duty |
| 0x1264B6 | `lam_purge_adapt_fast` | [high/b19] 32ms purge adaptation step (concentration + valve ramp) |
| 0x1264EC | `lam_purge_adapt_slow` | [high/b19] 512ms purge adaptation step (complement of fast) |
| 0x126534 | `lam_purge_learn` | [high/b19] fast vapour-concentration learning at a lambda event |
| 0x12664E | `lam_purge_reset` | [high/b19] full purge reset (flows/state/factors/flags/PWM) |
| 0x1266F8 | `lam_purge_duty_schedule` | [low/b20] select purge duty/flow limit from run/transient flags, write E0BA/E322/E31C |
| 0x12684C | `lam_purge_conc_adapt` | [med/b20] while purging (FD1A.10) nudge vapour conc E320 toward lambda mean by rate cal 0x37B |
| 0x126898 | `lam_purge_duty_ramp` | [med/b20] ramp purge duty E31E toward E0BA*256 in steps of E322 |
| 0x1268F2 | `lam_purge_pair_split_calc` | [med/b20] E0B3 = 65536/(E0B2+256), per-pair purge fuel split |
| 0x12690E | `lam_purge_factor` | [med/b20] purge fuel factor E0B2/E0B8 ramp (curve 0x037F) or direct from duty |
| 0x1269F0 | `out_pwm0_set_freq_duty` | [med/b20] set CAPCOM PWM channel 0 (PT0/PW0) frequency+duty, purge valve |
| 0x126B88 | `ign_base_advance_init` | [med/b20] E0BF = 0x3F (about TDC) |
| 0x126B92 | `ign_base_advance_calc` | [high/b20] base spark map select + after-start/coolant blend -> E0BF; fuel VE map -> E0BE |
| 0x126D16 | `ign_rpm_axis_search` | [med/b20] search ignition RPM axis cal 0x2550 with RPMx8 E43E, save/restore axis ctx |
| 0x126D28 | `os_init_stub_nop` | [high/b20] empty init-list1 stub |
| 0x126D2A | `crank_accel_a_reset_hook1` | [med/b20] init-list1 hook: reset channel-A accel state + clear E334/E336/E338 |
| 0x126D3C | `crank_accel_a_reset_hook2` | [med/b20] init-list2 hook: reset channel-A accel state + clear E334/E336/E338 |
| 0x126D4E | `crank_accel_a_calc_e32c` | [low/b20] channel-A crank accel at teeth 20/50/80/110 from seg30 hist, minus adaptive E7C4/E7C6 -> E32C |
| 0x127012 | `crank_accel_a_calc_e32a` | [low/b20] channel-A crank accel at teeth 15/45/75/105 -> E32E, filtered signed accel E32A (gain cal 0x26FC) |
| 0x1272F0 | `crank_accel_adapt_ab_nvm_init` | [med/b20] NVM default/restore of accel adaptives E7C4/E7C6 and learn flag E7F1 (mode param) |
| 0x127492 | `crank_accel_a_calc_e334` | [low/b20] channel-A accel scaled by crank_t180^2*(MAP+28)*cal 0x1D8 -> E334/E336 (gain 0 here: dormant) |
| 0x127790 | `crank_accel_adapt_c_nvm_init` | [med/b20] NVM default/restore of accel adaptive E7C8 and learn flag E7F2 (mode param) |
| 0x12786C | `crank_accel_adapt_e7c8` | [low/b20] learn adaptive E7C8 from channel-A pair difference E338 (gain cal 0x1DA = 0: dormant) |
| 0x127A6C | `crank_accel_a_state_reset` | [med/b20] clear E32A/E32C/E32E/E330/E332 and FD1C.5/.6 (set .5/.6 invalid) |
| 0x127A8A | `os_init_stub_nop2` | [high/b20] empty init-list1 stub |
| 0x127A8C | `crank_accel_b_reset_hook1` | [med/b20] init-list1 hook: reset channel-B accel state (calls 128608) |
| 0x127A92 | `crank_accel_b_reset_hook2` | [med/b20] init-list2 hook: reset channel-B accel state (calls 128608) |
| 0x127A98 | `crank_accel_adapt_de_nvm_init` | [med/b20] NVM default/restore of accel adaptives E7CA/E7CC and learn flag E7F3 (mode param) |
| 0x127D16 | `crank_accel_b_calc_e33a` | [med/b20] per-180deg crank angular accel E33A from seg30 hist*RPMx8, minus adaptive E7CA/E7CC (phase-test input) |
| 0x127ECA | `crank_accel_b_calc_e348` | [low/b20] channel-B second term E346 from prior segment accel; E348 = E33A + E346 |
| 0x12806E | `crank_accel_adapt_de` | [low/b20] learn adaptives E7CA/E7CC (via E71C/E71E) from channel-B accel (gain cal 0x1DC = 0: dormant) |
| 0x128224 | `crank_accel_b_state_reset` | [med/b20] clear E348/E33A/E346/E33C/E33E/E340/E342/E344 and FD1C.11/.13/.14/.15 flags |
| 0x12824E | `start_feature_gate_e009` | [low/b20] at crank-sync init set E009 = cal 0x300A (23) when immo-ok/boot flags allow, else 0 |
| 0x128274 | `immo_lamp_driver` | [high/immo_full] blink immo telltale fd70.0x100 (reload e0c0=0x1F) when immo_flags.0x10 clear and rpm in window |
| 0x12830E | `dtc_scan_init` | [high/b21] [high/diag] clears all fault-reaction outputs over the 22x0x22 fault table (cal ~0x1B42) |
| 0x128378 | `dtc_scan_publish` | [high/b21] [high/diag] sets/clears reaction-output words from each fault status&mask |
| 0x1283C4 | `fault_react` | [high/g_prog11b] evaluates fault-reaction table 0x111b42, sets/clears status bits and logs DTCs via 0x12a1a4 |
| 0x128654 | `crank_output_enable_seq` | [high/b21] [high/crank_isr] re-enables injector CC13/14/11/12 then coil CC1/CC2 interrupts after sync, state 0xE34A |
| 0x1286F0 | `crank_output_enable_seq_done` | [high/e3_e] tail of crank_output_enable_seq 0x128654: state E37A = 0, rets (split off by Ghidra) |
| 0x1286F6 | `pwr_hook_12ff0e` | [high/b21] [high/os] wrapper calling FUN_12ff0e(cal 0x0346) |
| 0x128700 | `init_engine_sw` | [med/b21] [med/os] software init: NV restore, module init lists, alarm init |
| 0x1287C0 | `reset_counters_clear` | [med/b21] [med/os] clears reset-cause counters E64D/E64E/E64C and restored u32 E702/E704 on init code 0/5 |
| 0x1287DE | `pwr_state_machine` | [med/b21] [med/os] ECU power/key state machine 0xE34E (init/run/afterrun/shutdown+EEPROM write) |
| 0x128A24 | `nvm_write_guard_clear` | [high/b21] [high/nvm] clears flash write-in-progress guard E7B6/E7B7 |
| 0x128A34 | `nvm_write_guard_check` | [high/b21] [high/nvm] checks guard E7B6/E7B7, returns value<<8/carry |
| 0x128A48 | `afterrun_poweroff_check` | [med/b21] [med/os] after-run timer E057 (cal 0x9E3); calls os_power_off when power gone and timer expires |
| 0x128A62 | `pump_handler_powerdown` | [high/e3_e] init-list hook: clear pump-prime flag FD18.A, pump_off 0x128B46, pump_relay_output 0x11FF4C (= E2 0x128E5A, reported new by the port) |
| 0x128A6E | `pump_handler_powerdown2` | [high/e3_e] key-off hook: if FD18.A clear it and stop pump, else stop pump unless immo_status_word.15; push pump output (= E2 0x128E66, reported new by the port) |
| 0x128A88 | `pump_keyon_prime` | [med/b21] [med/sensors_idle_ac] key-on: main relay on, fuel pump prime cal 0x9E5 |
| 0x128AB4 | `pump_handler_run` | [med/b21] [med/sensors_idle_ac] run-state pump hook, immo-gated (FUN_13d960) |
| 0x128ADA | `pump_prime_req_latch` | [med/b21] [med/sensors_idle_ac] sets/clears pump-prime request latch FDD8.0/.1 |
| 0x128AEA | `main_relay_off_wrap` | [high/b21] [high/sensors_idle_ac] wrapper -> main_relay_output(0), no callers |
| 0x128AF0 | `pump_relay_logic` | [med/b21] [med/sensors_idle_ac] fuel pump run timer E00A / RPM condition |
| 0x128B46 | `pump_off` | [high/b21] [high/sensors_idle_ac] pump_timer E00A=0, clear FD70.14 |
| 0x128B4E | `pump_on_for` | [high/b21] [high/sensors_idle_ac] timed pump run: pump_timer=n, set FD70.14 (if FUN_12aff2 ok) |
| 0x128B62 | `main_relay_off` | [high/b21] [high/sensors_idle_ac] main_relay_output(0) |
| 0x128B6A | `main_relay_on` | [high/b21] [high/sensors_idle_ac] main_relay_output(1) |
| 0x128B72 | `stub_empty_128f6a` | [high/b21] [high/os] empty RET stub, no callers |
| 0x128B74 | `ign_transient_reset_wrap1` | [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset |
| 0x128B7A | `stub_empty_128f72` | [high/b21] [high/os] empty RET stub hook |
| 0x128B7C | `ign_transient_reset_wrap2` | [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset |
| 0x128B82 | `antijerk_fault_cnt_clear` | [med/b21] [med/ignition] clears anti-jerk fault accumulators E64F/E650 on init code 0/5/2 |
| 0x128B9C | `ign_antijerk_calc` | [med/b21] [med/ignition] anti-jerk/dashpot transient spark corrector E354 (gain E0C8, integrators E356/E358); raises DTC 0x26 |
| 0x128D58 | `ign_transient_enable_eval` | [med/b21] [med/ignition] evaluates soft-transition/alt-map enable (FD1E.9) and operands E0C5/E0C6/E0CA |
| 0x129020 | `fuel_corr_e352` | [low/b21] [low/fuel] ramped base-fuel correction E352 (map 0x0A3A, rate 0x0A8C) |
| 0x1290A2 | `ign_adv_offset_filter` | [low/b21] [low/ignition] filters E0CA (map 0x09E6) into E350 |
| 0x1290D6 | `ign_transient_reset` | [med/b21] [med/ignition] resets soft-transition/anti-jerk state to neutral (E354=cal 0x273A, clear FD72.7/FD1E 8-11) |
| 0x129108 | `ign_antijerk_integ_up` | [med/b21] [med/ignition] up integrator E356 from MAP curve 0x0B08/0x0B11 vs E35A deadband 0x0B06 |
| 0x129196 | `ign_antijerk_integ_down` | [med/b21] [med/ignition] down integrator E358 from MAP curve 0x0B1A/0x0B23 vs deadband 0x0B07 |
| 0x129248 | `ign_run_state_reset` | [med/b21] [med/ignition] run-state entry reset of ignition/transient flags; optional coil disable if cal 0x353.0 |
| 0x12929A | `out_p85_enable_on` | [med/b22] [med/out] drive aux output P8.5 high when cal 0x33f.5 set |
| 0x1292B0 | `crank_run_reinit` | [med/b22] [med/crank_isr] re-init run state after restart: arm FD1E.14, exit fuel cut, clear substate |
| 0x1292CA | `crank_run_reinit_outputs` | [med/b22] [med/crank_isr] reset-list variant of crank_run_reinit, forces output nibble F730=0xf0 |
| 0x1292E0 | `nvm_fdd2_clear_variant` | [med/b22] [med/nvm] mode-dependent clear of FDD2.6/.7/.8/.9 on NVM restore/init |
| 0x129302 | `engine_run_gate` | [high/immo_full] crank/run state machine (e35c): advances to run and sets fuel-pump latch immo_status_word.0x8000 only when immo disabled OR authorized |
| 0x129608 | `ign_firstsync_crank_adv_latch` | [med/b22] [med/ignition] latch crank advance E00B at first sync, set FD1E.12, copy cyl index |
| 0x12962C | `fuel_cut_logic` | [high/fuel] crank exit, overrun cut FD20.0, rev limiter FD20.7, flood clear FD20.8, full-load FD20.9 |
| 0x129950 | `out_p85_disable_logic` | [med/b22] [med/out] drive aux output P8.5 low near rev limit (FD22.9)/E00C; counterpart of out_p85_enable_on |
| 0x129988 | `crank_run_rearm` | [med/b22] [med/crank_isr] on run-confirmed: clear immo/FD1E bits and re-run module reset list |
| 0x1299A4 | `fuel_cut_gear_invalid` | [med/b22] [med/fuel] returns 1 when gear not plausible (vss_nv_ratio out of band or FD90.7) |
| 0x1299C6 | `fuel_cut_closed_throttle` | [med/fuel] closed-throttle / low-MAP test for overrun cut |
| 0x129A32 | `fuel_cut_entry_check` | [med/fuel] coolant and RPM-above-idle entry test |
| 0x129A6A | `fuel_cut_exit` | [high/fuel] leave overrun cut |
| 0x129A78 | `fuel_cut_substate_clear` | [high/b22] [high/fuel] clear fuel-cut substep bits in FD20/FD22 |
| 0x129A8A | `fuel_fullload_detect` | [med/fuel] full-load threshold E0CE (curves 0x0B7A/0x0B8E/0x0B66) vs E164 |
| 0x129B64 | `crank_restart_permit` | [med/b22] [med/crank_isr] set FD22.0 hot-restart permit when coolant in band and throttle closed |
| 0x129B84 | `crank_run_inhibit_code` | [med/b22] [med/crank_isr] write engine-enable reason code E0CF (0x33 block / 0xf0 immo / 0xcc run) |
| 0x129BCE | `dtc_clear_adapt_on_fault` | [high/g_prog12] clears adaptive block 0xE651 entries for faults set in 0xFDDA, via parallel tables 0x1120F6/0x112132/0x11216E |
| 0x129C66 | `dtc2_cycle_maturation` | [med/b22] [med/dtc] drive-cycle fault aging: decrement matured E651 counters, clear active bits |
| 0x129D88 | `knk_window_cal_load` | [low/b22] [low/knk] copy 4 cal words 0x2758.. into RAM F918/F91A/F91C/F91E |
| 0x129DAA | `dtc2_set_clear_fault` | [med/b22] [med/dtc] generic set/clear fault in E651 engine: counter, latch, freeze-frame capture |
| 0x129E74 | `immo_fault_flag_set` | [med/b22] [med/immo] set/clear FD90.3 immo-comm fault and capture freeze frame |
| 0x129E94 | `dtc2_counter_e653_inc` | [med/b22] [med/dtc] increment fault counter E653, latch FDDA.13 and capture at saturation |
| 0x129EE4 | `dtc2_set_clear_fault_simple` | [med/b22] [med/dtc] set/clear a fault pending+latch bit, freeze-frame except self-test ids |
| 0x129F82 | `dtc2_counter_e654_inc` | [med/b22] [med/dtc] increment fault counter E654, latch FDDA.12 and capture at saturation |
| 0x129FB2 | `dtc2_fault_e66a_set` | [med/b22] [med/dtc] on FD62.8 force E66A=0xff, set FD92.3/FDDC.3, capture |
| 0x129FCE | `dtc2_fault_e66b_set` | [med/b22] [med/dtc] on FD62.9 force E66B=0xff, set FD92.2/FDDC.2, capture |
| 0x129FEA | `dtc2_status_rollup` | [med/b22] [med/dtc] background roll-up of E651 engine: warm-up count, FD78 summary bits |
| 0x12A14C | `dtc2_selftest_timer` | [med/b22] [med/dtc] per-segment debounce timers E35E/E360 -> FD22.12/.13 self-test result |
| 0x12A1C8 | `cks_report_callback` | [final/zz_resolved] boot CRC checker report call-back: boot/program/calibration CRC faults 0x38/0x37/0x36 via 0xFC78 state; FD56.2 forces 0x36 passed |
| 0x12A264 | `extmod_config_load` | [low/b22] [low/out] serial external-module init: load 24-byte config E0D1.. from cal 0xc0f |
| 0x12A362 | `extmod_enable` | [low/b22] [low/out] enable serial external module, seed E0F4/E362 from cal |
| 0x12A3BC | `extmod_activate` | [low/b22] [low/out] activation step for serial external module (one-shot E0F5.1) |
| 0x12A3F4 | `extmod_timer_preset` | [low/b22] [low/out] preset E0EC/F689 to 0x32 on reset |
| 0x12A406 | `extmod_reset_variant` | [low/b22] [low/out] mode-dependent reset of serial module state/faults |
| 0x12A44E | `extmod_frame_decode_a` | [low/b22] [low/out] decode received serial frame (F697-F6AB) into module state and comm faults |
| 0x12A63C | `extmod_fault_mask_lookup` | [high/b22] [high/out] return mask 0xfd (in 0,1) else 0xfb |
| 0x12A65A | `extmod_duty_calc` | [low/b22] [low/out] compute module duty/position E0EB/E0EC from MAP x density map and load |
| 0x12A77C | `extmod_fault_debounce` | [low/b22] [low/out] 100ms debounce of serial-module channel faults E63B/E63C |
| 0x12A8AE | `extmod_timer_decrement` | [high/b22] [high/out] decrement module timer E0E9 toward 0 |
| 0x12A8BE | `net_immo_presence_eval` | [low/b23] process network/immo presence char F6AC ('i'/'j'/'h'/'2'), set FD26.3 and DTC 0x0F, write E0F1/E0F2 |
| 0x12A93A | `cond_speed_rpm_window` | [low/b23] set FD24.12 when FD26.1 and idle FD6C.5 and vss_speed>=cal0x0D0D and E169>=cal0x0D0E and not FD90 blocked |
| 0x12A966 | `immo_input_status_update` | [low/b23] call 0x13D618 (immo) then set E0D0.1 from F6A1.1 (immo line status) |
| 0x12A98C | `vss_network_speed` | [low/b23] E281/vss_speed from network message F7A2/100 (reused existing name) |
| 0x12AA6C | `diag_ecu_reset_service` | [med/b23] on KWP command F6A2=='T' & F6A3==cal0x0C2A: power down outputs, restore NVM, erase immo key-count words, reset ECU |
| 0x12AB86 | `diag_comm_mode_select` | [low/b23] set F68B comm state to 3/0/1 from cal0x033F.4 and FD52.15 |
| 0x12ABAA | `inst_signals_update` | [med/b23] instrument/network periodic: fuel-count (0x12B380), 0x126288, 0x12FE00; set engine-run state F68F from E438(rpm) vs cal0x2768(500) |
| 0x12ABF6 | `diag_tick_wrap_13d7e8` | [low/b23] thin wrapper calling 0x13D7E8 |
| 0x12ABFC | `immo_auth_complete_query` | [low/b23] return 1 if E0F3==0x0F (authorization/handshake complete marker) |
| 0x12AC0E | `tmr_e0f4_dec` | [low/b23] decrement byte timer E0F4 if non-zero (100 ms) |
| 0x12AC1E | `os_shutdown_sequencer` | [med/b23] after key-off (not FD6C.8, E680==0xF0): count E362 down then arm reset markers F6A2/F6A3=0xFF, E0F3/F721=0xF0, call 0x12FF16(3) |
| 0x12AC70 | `net_diag_state_reset` | [med/b23] reset network/diagnostic state: clear many FD24/FD26/FD6C bits and E0xx vars at init |
| 0x12AD08 | `cond_fd24_4_eval` | [low/b23] set/clear FD24.4 from FD28.5, FD24.3, idle FD6C.5, vss_speed vs cal0x0C2C, E00D; write E00D=cal0x0C2D |
| 0x12AD44 | `adc_convert_desc` | [high/b23] generic sensor conversion via 16-byte descriptor (reused existing name) |
| 0x12AE54 | `out_fuel_consumption_pulse_32ms` | [med/b23] divide 32-bit injector-time accumulator E36A/E36C by out_fuel_pulse_div -> F6FC CC28 fuel pulse count, carry remainder |
| 0x12AEA2 | `inst_fuel_rate_calc` | [low/b23] instantaneous fuel-rate E370 from inj_pw_max*E438, lerp filter E36E, distance delta E590 from F8BA; disabled when cal0x0D11==0 |
| 0x12AF4A | `fuel_consumption_accumulate` | [med/b23] per-180deg add inj_pw_max into 32-bit accumulators E36A/E36C and E372/E374 when injectors active and not overrun |
| 0x12AF8A | `out_fuel_count_update` | [low/b23] divide accumulator E372/E374 by cal0x276C, add to F68D consumption count |
| 0x12AFD8 | `ign_altin_apply_118bae` | [low/b23] if FDD2.13 set, call 0x118BAE (alt-map input module init apply) |
| 0x12AFE2 | `ign_altmap_input_reset` | [med/b23] reset alt-map A/D ch12 input state: debounce E05D/E05E/E05C, clear FD26/FD28 bits, clear DTC 0x16 |
| 0x12B038 | `ign_altmap_latch_clear` | [med/b23] clear FDD2.13 and FD7A.0 (alt-map input latch) |
| 0x12B03E | `ign_altin_apply_13dba6` | [low/b23] if FDD2.13 set, call 0x13DBA6 (alt-map input module apply) |
| 0x12B048 | `adc_ch12_threshold_input` | [med/q_io] option-gated (cal 0x338.2) thresholded analog input on ADC ch12 (0xF980), 2.25V hysteresis, on/off durations; sets FD26.6/.9 to select alternate spark map |
| 0x12B2BC | `out_dash_gauge_pwm_update` | [med/b23] compute CC28 dashboard gauge PWM out_dash_pwm_period/high from coolant (x8+0x80) or load_map_pred, plus shadow E378/E37A |
| 0x12B44C | `ign_crank_mode_init` | [med/b23] crank-mode ignition init: ign_mode=0, compute crank advance, fill ign_adv_cyl[4], ign_adv_next=0x3F, out_ign_load_isr_vars, dwell_calc, clear history |
| 0x12B4B0 | `ign_blend_state_reset` | [low/b23] reset ignition transition blend state E0FF=0x3F, E108=0 |
| 0x12B4BE | `ign_final_advance` | [high/b23] E380 from mode sum, per-cyl knock retard, clamp -> E0FB..E0FE, E100 (reused existing name; patch point 0x12B954) |
| 0x12B664 | `ign_crank_adv_refresh` | [med/b23] when not FD1E.12: recompute crank advance and refill ign_adv_cyl[4], out_ign_load_isr_vars (256 ms) |
| 0x12B688 | `lib_mask_select_fdfb` | [low/b23] unreferenced helper: return 0xFD for arg 0x10/0x20 else 0xFB (dead code) |
| 0x12B6AA | `ign_mode_advance_sum` | [high/b23] ignition mode E382 state machine and per-mode advance correction sum (reused existing name) |
| 0x12B9B2 | `out_ign_load_isr_vars` | [high/b23] F756..F759 = 0xFF - per-cyl advance E0FB..E0FE (reused existing name) |
| 0x12B9FE | `dwell_calc` | [high/b23] dwell F912 = 16*(curve0x0E9C(Ubatt)*curve0x0E98(RPM)/128) T1 ticks (reused existing name) |
| 0x12BB42 | `ign_evt_timer_dec` | [low/b23] decrement event timer E109 per 180 deg if non-zero |
| 0x12BB50 | `ign_idlecorr_reset_b` | [low/b23] module-reset entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) |
| 0x12BB56 | `ign_idlecorr_reset_a` | [low/b23] module-init entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) |
| 0x12BB5C | `ign_idlecorr_state_reset` | [low/b23] clear E109 and FD28.9 (idle-correction/load-step state) |
| 0x12BB64 | `ign_antijerk_flags_reset` | [low/b23] clear FD28 bits 10,11,12,13,14,15 (anti-jerk/idle-corr edge latches) |
| 0x12BB72 | `ign_antijerk_idle_corr` | [med/b23] anti-jerk correction E10A (mode1) and idle-speed spark PID E10B (mode2) (reused existing name) |
| 0x12C034 | `ign_antijerk_filt_reset` | [med/b23] reset anti-jerk RPM filter E386 = E43E |
| 0x12C03E | `os_overrun_dashpot_eval` | [med/b24] [med/os] 16ms: maintains FD28 overrun/dashpot-enable flags from RPM/MAP/coolant and MAP prediction |
| 0x12C0E6 | `ign_retard_evt_reset` | [high/b24] [high/ignition] resets event-retard outputs E114/E115 and FD2A bit0 |
| 0x12C0F6 | `ign_retard_terms_calc` | [med/ignition] event/closed-throttle retards E10D,E10E,E10F,E110,E111 |
| 0x12C3CA | `os_worker_list_a` | [high/b24] [high/os] fixed-order dispatcher calling ~56 subsystem workers |
| 0x12C4AC | `os_worker_list_b` | [high/b24] [high/os] second worker dispatcher (~26 functions incl dtc_monitor) |
| 0x12C516 | `init_modules_list1` | [med/os] calls ~42 module init functions |
| 0x12C5D8 | `os_wrap_128eac` | [high/b24] [high/os] thin wrapper calling FUN_128EAC |
| 0x12C5DE | `os_wrap_128ada_1377ac` | [high/b24] [high/os] wrapper calling FUN_128ADA then FUN_1377AC |
| 0x12C5E8 | `init_modules_list2` | [med/os] calls ~42 module reset functions (also from 0x129D82) |
| 0x12C69A | `os_wrap_128ed2` | [high/b24] [high/os] thin wrapper forwarding arg to FUN_128ED2 |
| 0x12C6A6 | `os_dispatch_group_a` | [high/b24] [high/os] dispatcher calling 6 handlers (event/mode id) |
| 0x12C6CA | `os_dispatch_group_b` | [high/b24] [high/os] dispatcher calling 11 handlers, ends dtc_build_active_list |
| 0x12C712 | `os_wrap_12204a` | [high/b24] [high/os] thin wrapper calling FUN_12204A |
| 0x12C71C | `idle_worker_a` | [med/b24] [med/sensors_idle_ac] idle worker: reset-common, E118 from cal 0x913B, phase set(3) |
| 0x12C742 | `idle_worker_b` | [med/b24] [med/sensors_idle_ac] idle worker: phase set(2), FD2A bit6 |
| 0x12C74C | `idle_init` | [med/b24] [med/sensors_idle_ac] idle-air init: clears flags, E38E=3, NV restore, one actuator cmd |
| 0x12C772 | `idle_step_cnt_reset` | [high/b24] [high/sensors_idle_ac] event hook: clears stepper counters E682/E683/E684 (id 0/5) |
| 0x12C798 | `idle_step_state_machine` | [med/b24] [med/sensors_idle_ac] stepper startup/homing/run state machine (E38E states 0..4) |
| 0x12CAF2 | `idle_actuator_cmd` | [med/sensors_idle_ac] E38C/F874 actuator command, stepper diag, test modes |
| 0x12CCC4 | `idle_diag_set_50` | [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x50, FD2A bit9 |
| 0x12CCD0 | `idle_diag_set_20` | [high/b24] [high/sensors_idle_ac] diag E2AC=0x20, clears step counters, flags |
| 0x12CCEA | `idle_diag_set_60` | [high/b24] [high/sensors_idle_ac] diag E2AC=0x60, clears step counters, flags |
| 0x12CD04 | `idle_diag_set_70` | [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x70 |
| 0x12CD0E | `idle_step_reset_common` | [high/b24] [high/sensors_idle_ac] clears FD2A bit1, loads E119 step delay from cal 0x9139 |
| 0x12CD1A | `idle_wrap_12de1c_a` | [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C |
| 0x12CD20 | `idle_wrap_12de1c_b` | [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C |
| 0x12CD26 | `idle_init_12de1c` | [high/b24] [high/sensors_idle_ac] init: clears E398 and FD2C bits2/3, calls FUN_12DE1C |
| 0x12CD34 | `idle_reset_12de1c` | [high/b24] [high/sensors_idle_ac] thin reset wrapper calling FUN_12DE1C |
| 0x12CD3A | `idle_adapt_nv_save` | [med/b24] [med/sensors_idle_ac] writes learned idle-air adapt E7CE to EEPROM on event |
| 0x12CD7A | `idle_air_closed_loop` | [med/b24] [med/sensors_idle_ac] closed-loop idle-air integrator E390 (RPM error, gains 0x91D9/0x91DA) |
| 0x12D18E | `idle_air_feedforward` | [med/sensors_idle_ac] feed-forward air E392 incl. A/C E078, fan E314, adaptation E7CE |
| 0x12D3BC | `idle_air_dashpot` | [med/b24] [med/sensors_idle_ac] dashpot/rpm-error air term E394 (cal 0x9213-0x9217, clamp 0xA7AC/AE) |
| 0x12D494 | `idle_air_start` | [med/b24] [med/sensors_idle_ac] start/warm-up idle-air term E396 from rpm error and coolant |
| 0x12D526 | `idle_air_offidle` | [med/b24] [med/sensors_idle_ac] off-idle/anti-stall transient air E398 (32ms task) |
| 0x12D726 | `idle_air_ac_ramp` | [med/b24] [med/sensors_idle_ac] A/C-compressor idle setpoint/pre-load ramp E39A/E3A2 |
| 0x12D880 | `idle_adaptation` | [med/sensors_idle_ac] learns E7CE when warm idling |
| 0x12D9A8 | `idle_air_stall_reset` | [med/b24] [med/sensors_idle_ac] re-seeds E390/E39A from coolant tables + baro term |
| 0x12D9F8 | `idle_air_start_clear` | [high/b24] [high/sensors_idle_ac] clears start-air term E396=0 |
| 0x12D9FE | `idle_ac_flag_clear` | [high/b24] [high/sensors_idle_ac] clears A/C latch E051 when FD10 bit5 set |
| 0x12DA08 | `idle_in_band_query` | [high/b24] [high/sensors_idle_ac] returns 1 if idle active and rpm within deadband |
| 0x12DA36 | `idle_pi_terms_reset` | [high/b25] zero idle air PI accumulator/correction terms (E392/E390/E39A/E394/E396) and FD2C.0/.1 |
| 0x12DA58 | `idle_rpm_over_target_x2` | [med/b25] return 2*floor0(E169 - idle_target_rpm32), saturated (rpm above idle target, rpm/32) |
| 0x12DA78 | `idle_disable` | [high/b25] idle off: idle_pi_disable, idle_state=0, idle_air_default_calc |
| 0x12DA86 | `idle_disable_2` | [high/b25] duplicate of idle_disable, second entry (caller 0x12C90C) |
| 0x12DA94 | `idle_control` | [med/b25] top idle governor state machine E3A8 (start/closed-loop/off-idle), task bit6 16ms |
| 0x12DC9E | `idle_fast_governor` | [med/b25] fast proportional correction to idle air pos E121 from signed rpm error E16C (deadband 0x126F, gain 0x1270) |
| 0x12DCFC | `idle_air_default_calc` | [med/b25] default idle air command when PI inactive = curve0x1255(ect)*curve0x1266(load) Q8 |
| 0x12DD54 | `idle_pi_disable` | [high/b25] disable idle PI loop, clear FD2C.4/.5/.6/.8 FD6E.6 and E3A4/E047/E048/E121/E024/E3A6 |
| 0x12DD78 | `idle_offidle_outputs` | [med/b25] off-idle output helper: 12D160(1),132414,12D7A2(1),12D87A,idle_air_command |
| 0x12DD92 | `idle_closed_loop_state` | [med/b25] closed-loop sub-state machine E3AA, gates off-idle vs closed-loop by E121 vs cal 0x1253/0x1254 |
| 0x12DE86 | `idle_cl_enter_outputs` | [med/b25] closed-loop entry output helper (12D160(2),132414,12D7A2(1),air_command) |
| 0x12DEAE | `idle_cl_outputs_a` | [high/b25] closed-loop output helper (12D160(0),132414,12D7A2(0),air_command) |
| 0x12DEC4 | `idle_cl_outputs_b` | [high/b25] duplicate of idle_cl_outputs_a, second entry |
| 0x12DEDA | `idle_air_command` | [med/b25] assemble idle air cmd E3A4 = ff+terms+PI (E3A6=E390+E44A+E394); fallback curve 0x27B8 when FD24.12 |
| 0x12DF5A | `idle_target_rpm_call` | [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C7C0) |
| 0x12DF60 | `idle_target_rpm_call2` | [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C9D6) |
| 0x12DF66 | `idle_batt_adapt_reset` | [med/b25] reset idle-up adaptation counter E685=0 on mode 0 or 5 |
| 0x12DF74 | `idle_target_rpm` | [high/b25] idle target E124 (rpm/16) from coolant curve 0x127B plus A/C/decel/battery/floor idle-ups |
| 0x12E1F6 | `ign_idle_advance_calc` | [med/b25] closed-throttle ignition advance E127 (target-rise term + ect curve 0x129D + A/C - subs) |
| 0x12E2CC | `idle_batt_adapt_step` | [med/b25] step idle-up adapt counter E685 within cal 0x12C7..0x12C8 by state (0x10 up/0x20 down); DEAD CODE (no callers) |
| 0x12E348 | `idle_batt_adapt_clamp` | [med/b25] reset E685=0 if it exceeds band (cal 0x12C8 - cal 0x12C7) |
| 0x12E360 | `inj_prime_publish` | [med/b25] publish hand priming pulse E234->F960, copy FD4A.7-.10 enable bits to FDB8.0-.3 |
| 0x12E390 | `inj_load_isr_vars` | [high/b25] load PW E522/E524->F96A/F972, start offsets E238/E239->F962/F966, raise XP2 (CC15IC) |
| 0x12E458 | `inj_clear_pulses` | [high/b25] zero ISR injection buffers and drop injector pins (hw_outputs_off_cc11_14) |
| 0x12E48E | `inj_output_test_apply` | [med/b25] injector actuator-test/cut: force off (FD2C.11,FDBA) when 13D960 true else release |
| 0x12E4A8 | `inj_force_off_wrap` | [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x12C8A2) |
| 0x12E4AE | `inj_fire_async_pulse` | [med/b25] fire extra async injection pulse on cyl param_1 width param_2 (FDBE mask, XP2) |
| 0x12E4F6 | `inj_force_off_wrap2` | [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x13D980) |
| 0x12E4FC | `inj_release_wrap` | [high/b25] wrapper tail-calling inj_outputs_release (caller 0x13D980) |
| 0x12E502 | `inj_outputs_force_off` | [high/b25] force injector outputs off: set FD2C.11, mask FDBC.0-.3 and FDBA.0-.3, refresh (117F3A) |
| 0x12E51A | `inj_outputs_release` | [high/b25] release injector outputs: clear FD2C.11 and FDBA.0-.3 |
| 0x12E526 | `knk_eval_cylinder` | [high/b25] per-segment knock normalise/background/ratio/detect FD2C.13 + next window setup + chip param calc |
| 0x12E992 | `knk_adapt_store_wrap` | [med/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C90C |
| 0x12E9A6 | `knk_adapt_store_wrap2` | [high/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C7C0 |
| 0x12E9AC | `knk_full_reset` | [high/b25] full knock subsystem re-init: window, chip params+shadows, signals/ratio/background, E12B limp max, flags |
| 0x12EABE | `knk_adapt_reset` | [med/b25] reset knock adaptives: zero E7F4..7 (unless mode 5), gains=cal 0x12CE, E12B=0, calls knk_reset |
| 0x12EB1A | `knk_adapt_clamp_store` | [high/b25] clamp fast retard E140[] to 0x141A and adaptive E7F4[] to cal 0x1424/0x1426, NVM store |
| 0x12EB74 | `knk_chip_param_calc` | [high/b25] compute chip band-pass F724, gain F725, integrator TC F726, channel F723; freq self-search (disabled) |
| 0x12EE72 | `knk_reset` | [high/b25] reset dynamic knock retard state: E140/E144/E12C=0, E138=cal 0x12D4, clear E148 lock mask |
| 0x12EEA6 | `knk_recovery_delay_set` | [med/b25] set per-cyl recovery delay E060[] from cal 0x141C[count] or cal 0x1421 (load transient) |
| 0x12EED2 | `knk_retard_control` | [med/b26] per-cylinder knock retard scheduler (fast E140, adaptive E7F4, applied, limit/fallback) |
| 0x12F444 | `knk_adapt_multicyl_flag` | [med/b26] FD2E.0 = >=2 cylinders with non-zero adaptive knock retard |
| 0x12F470 | `knk_sensor_diag` | [med/b26] knock sensor noise/open-circuit plausibility and DTC debounce |
| 0x12F69A | `lam_rear_adapt_save` | [med/b26] latch and NVM-backup the downstream-trim adaptive pair E7F4-E7F7 (min-select) |
| 0x12F6F4 | `knk_oct_adapt_update` | [med/e3_f] new E3 knock adaptation: per-cylinder step (cell select, restore/recover/learn E170[cyl], store E6FF cell, global factor E686/E174); called from knk_retard_control when cal 0x0137.5 |
| 0x12F7A4 | `knk_oct_adapt_publish` | [med/e3_f] F78E = E686 high byte, 0xFF if FD8C.9 (KWP LID 0xAA byte 12) |
| 0x12F7BA | `knk_oct_adapt_reset` | [high/e3_f] knock adaptation module reset (init_modules_list2): E170[]=0x80, E174/E175=0x80, timers; E686=cal 0x2D52 if cal 0x0137.6 |
| 0x12F828 | `knk_oct_adapt_keyon` | [med/e3_f] key-on: relax cells E6FF[16] toward 0x80 by cal 0x1479 (or reset if cal 0x0137.6), coolant scaling of E686 (cal 0x1476/0x1477/0x1482/0x1483) |
| 0x12F8E6 | `knk_oct_adapt_init` | [high/e3_f] knock adaptation module init (init_modules_list1, knk_adapt_store_wrap); replaces wrong port name obd_m01_pid20_case |
| 0x12F940 | `knk_oct_adapt_clear` | [high/e3_f] clear learned values: E686=cal 0x2D52, E6FF[16]=0x80 (from knk_adapt_reset when cal 0x0137.5) |
| 0x12F976 | `knk_oct_map_lookup` | [high/e3_f] 2-D map cal 0x13B1 over saved rpm axis x MAP (prog axis 0x5DC5); replaces wrong port name out_main_relay_hold |
| 0x12F990 | `knk_oct_cell_select` | [med/e3_f] cell F78F = idx(rpm, axis 0x1360)*2 + idx(MAP, axis 0x1363); marks cell change in F790 bit cyl, last cell E17A[cyl] |
| 0x12F9DC | `knk_oct_cyl_recover` | [med/e3_f] low-retard cylinder: after timer F7A2[cyl] reaches curve 0x2D12, E170[cyl] += curve 0x1379 (cap 0x80) |
| 0x12FA5C | `knk_oct_cyl_learn` | [med/e3_f] knocking cylinder: E170[cyl] -= curve 0x1381/0x1389 vs threshold map 0x1391, floor cal 0x147C, timer F79A[cyl] vs curve 0x2D22 |
| 0x12FB92 | `knk_oct_cyl_restore` | [med/e3_f] blend E170[cyl] with stored cell E6FF[F78F+cyl*4] (cal 0x1478/0x147A/0x147B), write-back to cell |
| 0x12FCD0 | `knk_oct_global_steps` | [high/e3_f] global step sizes F794/F792 = curves 0x2D3A/0x2D32 (rpm) / cal 0x1475 |
| 0x12FD24 | `knk_oct_global_update` | [med/e3_f] E686 up by F794 when mean E175 < cal 0x1480, down by F792 when > cal 0x1481, paced by F796/F798 |
| 0x12FDCC | `knk_oct_global_factor` | [med/e3_f] E174 = min(0x80, 0x80 + (map 0x13B1 - 0x80)*E686/0x10000) |
| 0x12FE2E | `knk_oct_global_limit` | [high/e3_f] E686 <= map 0x1465(coolant, fuel_charge_temp)*256 |
| 0x12FE62 | `knk_oct_mean_calc` | [high/e3_f] E175 = mean of E170[0..3] |
| 0x12FE8E | `mil_lamp_timer_arm` | [final/zz_resolved] load lamp request counters E015/E016 from cal 0x1732 (MIL/lamp state logic; formerly read as alt-ignition mode) |
| 0x12FEA0 | `mil_lamp_output_gate` | [final/zz_resolved] if cal 0x0150 bit 0 clear run mil_lamp_output, else set FD36.2 |
| 0x12FEB2 | `mil_lamp_state_calc` | [final/zz_resolved] lamp state F68E (0 off / 1 steady / 2 flashing) from E015/E016/E438/FD3E; FDB6.9 / FD6C.10 most likely the MIL |
| 0x12FEFC | `mil_lamp_output` | [final/zz_resolved] on/off driver for out_driver_image bit 9 (FDB6.9), likely the MIL; enabled in E3 by cal 0x013B bit 6 |
| 0x12FFA6 | `out_stage_fdb0_3` | [low/b26] generic output stage to FDB0.3, request FD70.11, gate FD36.14, shadow FD60 |
| 0x12FFC2 | `out_stage_fdb0_2` | [low/b26] generic output stage to FDB0.2, request FD72.13, gate FD38.6, shadow FD60 |
| 0x12FFDE | `hw_init_os_tick_cc26` | [high/e3_f] OS tick compare setup (E2 0x13DCEA, byte-identical, moved), called from init_main at 0x1185AC |
| 0x12FFF6 | `os_stub_ret_a` | [high/b38] empty stub (RET), function-pointer-table placeholder |
| 0x12FFF8 | `stub_ret0_12fff8` | [high/e3_f] unreferenced movb RL4,#0; rets; replaces wrong port name pwr_relay_mode_set |
| 0x130000 | `stub_ret_130000` | [high/b26] empty function (single RET), module-init table slot |
| 0x130002 | `lam_reset_with_timer` | [med/b26] lam_reset then seed closed-loop timer E3F0 (cal 0x2810 if FD90.11 else 0) |
| 0x13001A | `lam_reset_wrap_13001a` | [high/b26] wrapper calling lam_reset |
| 0x130020 | `lam_reset_wrap_130020` | [high/b26] wrapper calling lam_reset |
| 0x130026 | `lam_state_machine` | [high/b26] closed-loop enable + state machine E3E0, open-loop full-load ramp |
| 0x1302E4 | `lam_controller` | [high/b26] PI controller dispatcher (jump/integrate/excursion/limp), display codes |
| 0x1304AE | `lam_mean_update` | [med/b26] update mean lambda factor E3D8 (filtered/open/limp) and CL delay/timer counters |
| 0x1305D0 | `lam_cl_wait_dec` | [med/b26] decrement closed-loop wait counter E3E4 (floor 0) |
| 0x1305EC | `lam_reset` | [high/b26] reset primary closed-loop lambda to open-loop neutral (0x8000) and clear flags |
| 0x13062A | `lam_calc_ol_target` | [med/b26] open-loop/full-load lambda target E156 (curves 0x15AE/0x15C2 + component protection) |
| 0x130718 | `lam_cl_start` | [med/b26] initialise closed-loop controller (set immo.7, seed mean/counters) |
| 0x13075C | `lam_calc_pjump` | [high/b26] proportional jump E158 at sensor switch (curves 0x158F/0x159A/0x15A3) |
| 0x130812 | `lam_fullload_delay` | [med/b27] full-load open-loop request FD30.0 with delay curve 0x15DE |
| 0x1308C2 | `lam_on_switch_simple` | [med/b27] O2-switch P jump without load/speed bias |
| 0x13090A | `lam_overrun_check` | [low/b27] O2 lean debounce during overrun cut -> FD30.11 |
| 0x13094C | `lam_on_switch` | [high/b27] apply P jump and load/speed bias on O2 switch |
| 0x130B0E | `lam_integrate` | [high/b27] lambda integrator ramp between switches |
| 0x130BC4 | `lam_forced_excursion` | [low/b27] forced rich/lean step (cat/2nd-O2 test), maps 0x15EA/0x15F3 |
| 0x130CA6 | `lam_on_switch_avg` | [med/b27] symmetric O2-switch P jump with running switch mean E3DE (no bias map) |
| 0x130D80 | `lam_forced_excursion_end` | [low/b27] end forced excursion, fold accumulator back into lam_factor |
| 0x130E64 | `lam_calc_int_step` | [high/b27] integrator step E2B9 from RPMxload maps 0x157B/0x1584, windowed; also purge learn |
| 0x130F7E | `lam_test_enable` | [low/b27] enable conditions for forced excursion FD30.12 |
| 0x131002 | `lam_clamp` | [med/b27] clamp lam_factor_next to +/-cal 0x1607/0x1608 authority |
| 0x131036 | `lam_rear_reset` | [med/b26] reset downstream O2 trim controller (clears E3F4/E3FA/E3FC/E3F6, flags, re-arms delay) |
| 0x131052 | `lam_rear_control` | [med/b26] downstream (post-cat) O2 trim PI controller: error E3FE-E15C -> trim E3F4 |
| 0x131272 | `lam_rear_learn` | [med/b26] transfer rear integral E3FC into learned offset E3F6 when stable / forced at full load |
| 0x131366 | `lam_rear_delay_dec` | [med/b26] decrement rear-loop startup delay counter E3F8 while running |
| 0x13137C | `lam_rear_enable` | [med/b26] set immo_status_word.5 (rear trim active) when RPM/load/fault/CL conditions met |
| 0x1313D4 | `lam_rear_delay_set` | [med/b26] load rear delay E3F8 from coolant curve 0x2862, clamp to cal 0x2860 when FD74.3 |
| 0x131414 | `lam_init_stub1` | [high/b27] empty init stub (init_modules_list1 slot) |
| 0x131416 | `lam_poweron_reset_flags` | [high/b27] power-on clear of lambda status bits in FD30/FD32/FD34 |
| 0x13143A | `lam_read_sensors` | [high/b27] read both O2 ADCs, rich/lean flag FD30.14, range diag DTC 0x10/0x11/0x14 |
| 0x131904 | `lam_o2_down_slew_filt` | [med/b27] slew-limited filter of downstream O2 into E3FE (FD20.13 gate) |
| 0x131946 | `lam_init_stub2` | [high/b27] empty init stub (init_modules_list1 slot) |
| 0x131948 | `lam_heater_reset_both` | [med/b27] reset both O2-heater controllers to off/preset |
| 0x13198A | `lam_heater_control` | [med/b27] O2 heater 1/2 manager + heater-resistance diag DTC 0x29/0x2B (4 ms) |
| 0x131D1E | `lam_heater2_delay_tick` | [high/b27] decrement downstream-heater startup delay E410 per 180deg |
| 0x131D34 | `lam_heater1_reset` | [med/b27] reset upstream heater state/timer to off/preset |
| 0x131D6C | `lam_heater2_reset` | [high/b27] reset downstream heater state/timer to off/preset |
| 0x131D80 | `lam_heater1` | [med/b27] upstream O2 heater soft-start/PWM driver -> FD72.3 |
| 0x131ECE | `lam_heater2` | [low/b27] downstream O2 heater soft-start/PWM driver -> FD72.4 |
| 0x131F82 | `load_init_capture_state` | [med/b27] load-model init: seed FD36.0 from capture flag FDDA.12 |
| 0x131F88 | `load_model_reset_thunk1` | [high/b27] tail-call load_model_reset (init_modules_list2) |
| 0x131F8E | `load_model_reset_thunk2` | [high/b27] tail-call load_model_reset (power-on list) |
| 0x131F94 | `load_transient_model` | [med/b27] throttle/IAC air model: area E436, air mass E434, pred MAP E164, lead E426, tip-in E165, vacuum corr E166 |
| 0x13227C | `load_pred_filt` | [med/b27] filter predicted load E428/E42A, pred-curve out E167, vacuum E2BC (per 180deg) |
| 0x132352 | `load_pred_map_cmp` | [med/b27] set/clear pred-MAP rising latch FD34.14 from E42E vs E430 |
| 0x132368 | `load_pred_map` | [low/b27] predicted MAP E430 = air mass * pred curve, limited by map 0x16C0 |
| 0x1323A4 | `load_model_reset` | [high/b27] reset air/load model to baro full-scale refs, clear lead/vacuum/latches |
| 0x1323CE | `crank_stop_handler` | [med/b27] engine-stop: mark stopped, invalidate T180, substitute coolant RPM, reload filter coef |
| 0x132420 | `crank_calc_rpm` | [high/b27] RPMx8 E43E=0x3938000/T180, RPM E438, axis E16A, RPM history, decel flag FD36.6 |
| 0x13253C | `crank_rpm_filt` | [med/b27] reload RPM map-filter coef F76A, blend filtered RPM E444 toward E438 |
| 0x132584 | `ign_crank_advance_calc` | [high/b27] cranking advance E16B from warm/cold curves 0x173F/0x1748 over RPM |
| 0x1325EA | `crank_rpm_substitute` | [med/b27] engine not running: RPM vars = 2*table(cal 0x1733, coolant) |
| 0x132638 | `crank_stall_update` | [med/b27] stall/resync hysteresis on FD36.5, report running status code 0x0A |
| 0x1326AE | `crank_sync_reset_thunk1` | [high/b27] tail-call crank_sync_reset (power-on list) |
| 0x1326B4 | `crank_sync_reset_thunk2` | [high/b27] tail-call crank_sync_reset (periodic list) |
| 0x1326BA | `crank_sync_reset_thunk3` | [high/b27] tail-call crank_sync_reset (init_modules_list1) |
| 0x1326C0 | `idle_decel_reset_entry` | [high/b28] wrapper: reset idle decel crank-accel state via 0x132594 |
| 0x1326C6 | `idle_calc_crank_accel` | [med/b28] compute crank angular acceleration (e16c) and decel-detect flags from t180 derivative |
| 0x1327F2 | `idle_calc_decel_airboost` | [med/b28] compute idle-air decel dashpot term e44a from accel/coolant/persistence tables |
| 0x1328CA | `idle_update_decel_counter` | [med/b28] update decel persistence counter e16d from RPM table minus /accel/ |
| 0x13296C | `idle_clear_decel_airboost` | [high/b28] e44a = 0 |
| 0x132972 | `idle_decel_reset` | [high/b28] reset idle decel accel state (e44a/e44e/e16c/e16d, FD36 bits) |
| 0x132988 | `diag_act_check_abort` | [med/b28] abort running actuator test if descriptor precondition bit0 clears |
| 0x13299C | `diag_act_runner` | [med/b28] cyclic actuator-test state machine: toggle forced output per class/channel for on/off time and cycles |
| 0x132B66 | `diag_act_stop` | [med/b28] stop/teardown actuator test and restore forced output per class |
| 0x132BBC | `diag_act_get_active` | [high/b28] return actuator-test-active flag FD36.9 in low byte |
| 0x132BC4 | `diag_act_validate_descriptor` | [med/b28] validate/filter actuator descriptor by id, immo-option gated; returns flags byte or 0 |
| 0x132C12 | `diag_act_start` | [med/b28] start actuator test (latch channel/class/descriptor, init timer/cycles); ret 1 ok/0 reject/2 busy |
| 0x132C84 | `diag_act_stop_byid` | [med/b28] stop actuator test if request id matches active descriptor |
| 0x132CA2 | `diag_act_query` | [med/b28] query actuator test status by id; ret 5 active / 4 not |
| 0x132CB8 | `diag_act_force_on` | [med/b28] force selected output (e16f 0..0x0B) to active level via driver image/ports |
| 0x132CCE | `diag_act_force_on_ch0` | [high/e3_g] [b28/e3] Force channel 0 on: set FD5A.0; if FD58.15 clear, set FDB6.12 |
| 0x132CD8 | `diag_act_force_on_ch1` | [high/e3_g] [b28/e3] set FD5A.4; if FD5A.3 clear, set FDB6.13 |
| 0x132CE2 | `diag_act_force_on_ch2` | [high/e3_g] [b28/e3] set FD5C.2; if FD5C.1 clear, set FDB2.3 |
| 0x132CEC | `diag_act_force_on_ch3` | [high/e3_g] [b28/e3] set FD5C.6; if FD5C.5 clear, set FDB2.1 |
| 0x132CF6 | `diag_act_force_on_ch4` | [high/e3_g] [b28/e3] set FD5A.12; if FD5A.11 clear, set FDB6.8 |
| 0x132D00 | `diag_act_force_on_ch5` | [high/e3_g] [b28/e3] set FD5A.6; if FD5A.5 clear, set FDB6.14 |
| 0x132D0A | `diag_act_force_on_ch6` | [high/e3_g] [b28/e3] set FD58.12; if FD58.11 clear, set FDB6.10 |
| 0x132D14 | `diag_act_force_on_ch7` | [high/e3_g] [b28/e3] set FD5A.8; if FD5A.7 clear, set FDB6.9 |
| 0x132D1E | `diag_act_force_on_ch8` | [high/e3_g] [b28/e3] clear FD58.6; if FD58.5 clear, clear P8.0 (active-low) |
| 0x132D28 | `diag_act_force_on_ch9` | [high/e3_g] [b28/e3] clear FD58.8; if FD58.7 clear, clear P8.5 (active-low) |
| 0x132D32 | `diag_act_force_on_ch10` | [high/e3_g] [b28/e3] set FD5C.4; if FD5C.3 clear, set FDB2.2 |
| 0x132D3C | `diag_act_force_on_ch11` | [high/e3_g] [b28/e3] clear FD5A.10; if FD5A.9 clear, clear P7.3 (active-low); 0x132D44 is the shared `RETS`. Trigger: 0x132CB8 |
| 0x132D46 | `diag_act_force_off` | [med/b28] drive selected output to inactive level (off half-cycle) |
| 0x132DD4 | `diag_act_save_state` | [med/b28] capture pre-test output level and mark channel under-test in FD36/FD38 |
| 0x132DEA | `diag_act_save_ch0` | [high/e3_g] [b28/e3] FD34.0 = FDB6.12; set FD32.2 |
| 0x132DF2 | `diag_act_save_ch1` | [high/e3_g] [b28/e3] FD34.0 = FDB6.13; set FD32.3 |
| 0x132DFA | `diag_act_save_ch2` | [high/e3_g] [b28/e3] FD34.0 = FDB2.3; set FD32.4 |
| 0x132E02 | `diag_act_save_ch3` | [high/e3_g] [b28/e3] FD34.0 = FDB2.1; set FD32.5 |
| 0x132E0A | `diag_act_save_ch4` | [high/e3_g] [b28/e3] FD34.0 = FDB6.8; set FD32.6 |
| 0x132E12 | `diag_act_save_ch5` | [high/e3_g] [b28/e3] FD34.0 = FDB6.14; set FD32.7 |
| 0x132E1A | `diag_act_save_ch6` | [high/e3_g] [b28/e3] FD34.0 = FDB6.10; set FD32.8 |
| 0x132E22 | `diag_act_save_ch7` | [high/e3_g] [b28/e3] FD34.0 = FDB6.9; set FD32.9 |
| 0x132E2A | `diag_act_save_ch8` | [high/e3_g] [b28/e3] FD34.0 = NOT P8.0; set FD32.10 |
| 0x132E36 | `diag_act_save_ch9` | [high/e3_g] [b28/e3] FD34.0 = NOT P8.5; set FD32.11 |
| 0x132E42 | `diag_act_save_ch10` | [high/e3_g] [b28/e3] FD34.0 = FDB2.2; set FD32.12 |
| 0x132E4A | `diag_act_save_ch11` | [high/e3_g] [b28/e3] FD34.0 = NOT P7.3; set FD32.13 |
| 0x132E56 | `diag_act_restore` | [med/b28] restore class-1 output to saved pre-test level, clear under-test bit |
| 0x132FA6 | `diag_act_off_class2` | [high/b28] class-2 output off: FDB0.0 / P7.0 clear |
| 0x132FB8 | `diag_act_on_class2` | [high/b28] class-2 output on: FDB0.0 / P7.0 set |
| 0x132FCA | `diag_act_start_class2` | [med/b28] start class-2 actuator; channel 2 reconfigures PWM3 on P7.3 from cal |
| 0x133034 | `diag_act_restore_class2_a` | [med/b28] restore class-2 PWM output (immo_comm_state<2 variant) |
| 0x133088 | `diag_act_restore_class2_b` | [med/b28] restore class-2 PWM output (immo_comm_state>=2 variant) |
| 0x1330D6 | `dtc_clear_heal_timer` | [high/b28] e017 = 0 (clear fault-heal delay timer) |
| 0x1330DC | `dtc_monitor_init_entry` | [high/b28] wrapper: init fault-monitor framework via 0x1332f4 |
| 0x1330E2 | `dtc_clear_fd74_bit3` | [med/b28] clear FD74 bit3 monitor latch |
| 0x1330E6 | `dtc_sensor_monitor_task` | [med/b28] generic 4-slot sensor/rationality fault monitor: enable cond, build fault bytes, confirm/heal |
| 0x13349C | `dtc_decrement_debounce` | [med/b28] decrement 6 monitor debounce counters (floor 0) while FD20.0x4000 set |
| 0x1334F6 | `dtc_find_highest_prio` | [med/b28] return pending monitor slot with highest priority byte |
| 0x133530 | `dtc_confirm_fault` | [med/b28] confirm fault for slot: set bit in e17c, update FD3A, ret store-flag |
| 0x1335D0 | `dtc_clear_fault` | [med/b28] clear/heal slot when no pending bits; optional NVM store and heal-timer reload |
| 0x13363C | `dtc_find_first_confirmed` | [med/b28] return first slot set in confirmed-bits value plus its mask |
| 0x13365E | `dtc_reload_debounce` | [med/b28] reload debounce counters from cal per FD74 result bits (hot/cold variant) |
| 0x1336D2 | `dtc_monitor_init` | [high/b28] init fault framework: clear flags, seed slot masks 1/2/4/8, load 4 monitor reset far-ptrs into e464..e472 |
| 0x133784 | `dtc_catmon_clear_result` | [med/b28] clear NVM-stored catalyst-monitor result and ready flag on drive-cycle reset |
| 0x1337A8 | `diag_catmon_reset_entry_a` | [high/b28] wrapper: reset lambda/catalyst monitor via 0x133a5c (from 0x12c9d6) |
| 0x1337AE | `diag_catmon_reset_entry_b` | [high/b28] wrapper: reset lambda/catalyst monitor via 0x133a5c (from 0x12c7c0) |
| 0x1337B4 | `diag_catmon_task` | [med/b28] lambda-forcing O2/catalyst monitor state machine; integrates downstream O2 response, stores result to NVM |
| 0x133E3E | `diag_catmon_reset` | [high/b28] reset catalyst/O2 monitor state and seed working regs to 0x8000 (slot-2 reset vector) |
| 0x133E9E | `diag_catmon_capture_lambda_ref` | [med/b28] capture lambda reference e474 at controller crossing during monitor |
| 0x133ECA | `diag_steadystate_window_a` | [high/b29] steady-state enable window (no hysteresis), sets FD76.5 |
| 0x133FA4 | `diag_steadystate_window_b` | [high/b29] steady-state enable window with hysteresis margins, sets FD76.5 |
| 0x1340BA | `diag_monitor_master_gate` | [med/b29] global monitor precondition gate, sets FD3C.6 |
| 0x134110 | `diag_slew_value_track` | [med/b29] slews E474 toward target E47C by rate cal 0x2910 |
| 0x134154 | `diag_slew_target_update` | [med/b29] updates slew target E47C up/down vs cal 0x17E1 |
| 0x1341A2 | `diag_slew_lambda_sync` | [low/b29] syncs E474 to limit E476 on lambda condition, sets FD3A.12/.13/FDD2.14 |
| 0x13420C | `diag_scale_helper` | [high/b29] rate*(1+x/256)/1.5 scaling helper (muldiv by 0x180) |
| 0x134230 | `diag_nop_stub` | [high/b29] empty stub (single RET) |
| 0x134232 | `diag_clear_sensor_window` | [high/b29] clears FD3E.7/FD3C.14 then runs monitor-counter reset |
| 0x13423C | `diag_model_load` | [med/b29] modeled load/air estimate -> E48E/E18D/E484 (16ms) |
| 0x1343CE | `diag_model_exh_temp` | [med/b29] modeled exhaust-temp-like signal E490 with window flag FD3C.7 (1s) |
| 0x1344B4 | `diag_o2_down_filt1` | [high/b29] fast low-pass of lam_o2_down -> E486 (8ms) |
| 0x1344E2 | `diag_o2_down_filt2` | [high/b29] slow low-pass of lam_o2_down -> E488 (32ms) |
| 0x134510 | `diag_lambda_dev_filt` | [med/b29] filters lambda deviation (lam_factor-E3DC) -> E48A |
| 0x13454A | `diag_map_filt` | [high/b29] low-pass of sens_map -> E48C |
| 0x134574 | `diag_sensor_fault_debounce` | [high/b29] debounces 6 sensor faults into E191-E196, publishes FD3C.8-13 (4ms) |
| 0x134734 | `diag_fast_latch_update` | [high/b29] 180-deg companion: sample bits + dual-rate latch (0x5A) |
| 0x134742 | `diag_conditions_ok` | [med/b29] returns 1 when generic diagnostic preconditions hold |
| 0x134762 | `diag_monitor_counters_reset` | [high/b29] clears FD3E/FD3C monitor bits and counters E191-E198 |
| 0x1347A0 | `diag_dualrate_latch` | [med/b29] dual-rate latch for FD3E.0/FD3C.15 via counters E197/E198 |
| 0x13482C | `diag_sample_bits` | [high/b29] samples two condition bits into FD3E.3/.5 |
| 0x134842 | `diag_debounce_counter` | [high/b29] generic set-immediate/clear-after-N debounce counter helper |
| 0x13486A | `dtc_build_active_list` | [high/b29] init/reset DTC machinery: active list, status arrays, FF, MIL counters |
| 0x13491A | `diag_set_warmup_init` | [low/b29] writes cal 0x1977 into warm-up latch E054 |
| 0x134928 | `dtc_set_status` | [high/b29] clearDiagnosticInformation: clears FD9C status array + E199 counters, recomputes MIL |
| 0x134964 | `dtc_monitor` | [high/b29] fault/DTC debounce engine over 10-slot active list |
| 0x134AC0 | `diag_warmup_latch` | [med/b29] warm-up/drive-cycle gate, manages E054 latch, sets FD40.0/.1 (128ms) |
| 0x134AFC | `dtc_report_fault` | [high/b29] central fault report/set entry (present flag, fault id, counter step) |
| 0x134D40 | `dtc_update_mil` | [med/b29] recompute MIL request from latched faults vs mask table 0x10A95C |
| 0x134D7E | `dtc_count_stored` | [med/b29] count distinct stored DTCs (KWP readNumberOfDTC) |
| 0x134E4A | `dtc_read_stored_list` | [med/b29] page stored DTC codes into caller buffer (KWP readDTC) |
| 0x134F78 | `dtc_pending_read_list` | [high/e3_g] E3 new: pages pending-DTC codes 0xE69A[] (count 0xE742) 3 per call into OBD mode-07 response buffer; returns more-flag |
| 0x135008 | `dtc_mil_distance_counter` | [low/b29] accumulates distance while MIL on -> E714/E70C (1s) |
| 0x1350B2 | `dtc_debounce` | [med/b29] consolidate fault bits into grouped summaries FD3E.10-15 |
| 0x135160 | `dtc_check_enable_cond` | [med/b29] map enable-condition ids 0x1E-0x24 to status-bit tests, return PSW.C |
| 0x13533C | `dtc_confirm` | [high/b29] confirm/age one fault slot; set confirmed bit, MIL, freeze frame |
| 0x1354D8 | `dtc_update_status` | [med/b29] per-fault heal/aging on pending path; frees slot when healed |
| 0x13559C | `dtc_freeze_frame_capture_2` | [med/e3_g] [b29/e3] captures a freeze-frame snapshot when a fault confirms (with a priority arbitration on FDD4 bits so a higher-priority freeze frame is not overwritten) |
| 0x13565C | `dtc_freeze_frame_clear_if_match` | [high/b29] clear freeze frame if healed fault id == stored E712 |
| 0x13566C | `dtc_freeze_frame_reset` | [high/b29] reset freeze-frame block to defaults (adaptives=0x80) |
| 0x1356AA | `dtc_get_code` | [med/b29] map internal fault id -> stored DTC code word (table 0x10A912; O2 special) |
| 0x13573E | `dtc_pending_add` | [high/e3_g] E3 new: add newly set fault (if cal 0x1843[id*3]!=0) to pending-DTC list 0xE69A/0xE743, count 0xE742 (max 10) |
| 0x1357F8 | `dtc_pending_prune` | [high/e3_g] E3 new: remove pending-DTC entries whose fault ids all pass dtc_pending_monitor_passed; called from dtc_monitor |
| 0x1358A8 | `dtc_pending_monitor_passed` | [high/e3_g] E3 new: 1 if fault id absent and its monitor completed (0x20:FD36.2, 0x1E:FD3C.4, 0x24:FD3C.1, 0x22/23:FD3C.15, else FD3A.8) |
| 0x13596E | `diag_nop_135162` | [high/b30] empty stub (single RET) |
| 0x135970 | `diag_mon_a_reset_alias1` | [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c9d6 |
| 0x135976 | `diag_mon_a_reset_alias2` | [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c7c0 |
| 0x13597C | `diag_mon_a_reset` | [high/b30] clears monitor-A counters/state (e4aa,e4a8,e1bc) and its FD40/FD76/FD78 enable bits |
| 0x135994 | `diag_mon_a_run` | [med/b30] monitor-A state machine (state e1bc 0/0x10/0x20), gated by steady-state + enable, 32 ms task 13895c |
| 0x135C02 | `diag_mon_a_timer_dec` | [med/b30] on FD30.15 set, floor-decrements monitor-A timer e1b9 |
| 0x135C16 | `diag_mon_a_enable_cond` | [med/b30] evaluates monitor-A enable conditions -> FD76.4 (immo/coolant/iat/baro/run-ok gated) |
| 0x135C5E | `diag_steady_state_detect` | [med/b30] detects stable operating point (MAP/RPM32/air-charge within cal tolerances) -> FD40.6/.8, latches e1ba/e1bb |
| 0x135CE0 | `diag_clr_fdd4_b5_on_event` | [med/b30] on engine event code 0/2/3/5 clears readiness bit FDD4.5 |
| 0x135D08 | `diag_nop_1354e8` | [high/b30] empty stub (single RET) |
| 0x135D0A | `lam_adapt_reset_alias1` | [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c9d6 |
| 0x135D10 | `lam_adapt_reset_alias2` | [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c7c0 |
| 0x135D16 | `lam_adapt_run` | [med/b30] lambda/mixture adaptation monitor state machine (state e1c0); learns add/mul trims from e080/e081 vs cal, reports DTC 0x24 when a cell flag stays 0 |
| 0x135F86 | `lam_adapt_reset_2` | [med/e3_g] [b30/e3] Resets the fuel-system monitor: clears FD74.8 and FD72.0, reloads E1EC/E1ED from `lam_adapt_add_nv` 0xE7E0 / `lam_adapt_mul_nv` 0xE7E1, state E1EE = 0, clears FD3C.1 and FD3C.2 |
| 0x135FA4 | `lam_adapt_enable_cond` | [med/b30] evaluates lambda-adapt enable conditions -> FD76.0 (immo/fault-word gated, e462==0) |
| 0x135FD6 | `diag_clr_fdd4_b6_on_event` | [med/b30] on engine event code 0/2/3/5 clears FDD4.6 and monitor vars e6bc/e6bb/e70a |
| 0x135FFA | `diag_mon_c_reset_alias1` | [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c9d6 |
| 0x136000 | `diag_mon_c_reset_alias2` | [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c7c0 |
| 0x136006 | `diag_mon_c_run` | [med/b30] monitor-C state machine (state e1cc), cruise-window based accumulation + DTC report, 8 ms task 138802 |
| 0x136256 | `diag_mon_c_reset` | [high/b30] clears monitor-C counters/state (e4ac,e4ae,e1c2..e1ca,e1cc) and its FD40/FD42/FD76/FD78 bits |
| 0x13628C | `diag_mon_c_enable_cond` | [med/b30] checks cruise window (vss/map/rpm32/coolant within cal band, with hysteresis) -> FD76.7 |
| 0x136400 | `diag_mon_c_accumulate` | [low/b30] accumulates sample/time counters e4ac/e4ae/e4b0, derives ratio e1c5, trips FD40.13/.14 |
| 0x1364FA | `diag_mon_c_precond` | [med/b30] secondary precondition (FD3c/immo/e45a/activation-count) -> FD42.1 |
| 0x13652A | `diag_clr_fdd4_mon_d_on_event` | [med/b30] on engine event code clears monitor-D readiness bits FDD4.7..11 (and e6bd) |
| 0x136556 | `diag_mon_d_reset_alias1` | [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c9d6 |
| 0x136560 | `diag_mon_d_reset_alias2` | [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c7c0 |
| 0x13656A | `diag_mon_d_run` | [med/b30] misfire-type monitor state machine (state e1d0); derives rpm-derived index e1ce/e1cf, runs per-cylinder counters, reports via 13462e |
| 0x136D68 | `diag_copy_fdd4_fdd2_to_fd76` | [med/b30] mirrors readiness bits from FDD4(.11/.6/.5/.0) and FDD2.14 into FD76 bits |
| 0x136D7E | `diag_mon_d_enable_cond` | [med/b30] evaluates monitor-D enable (coolant/rpm-window/knock/fault gated) -> FD76.1 |
| 0x136E3A | `diag_mon_d_reset` | [med/b30] clears monitor-D state/counters (e1d0,e4b2..e4d4,e1d2..e1db), reports/updates DTC 0x23, copies FDD4 option bits into FD74 |
| 0x136EC2 | `diag_misfire_percyl_ratio` | [med/b30] for 4 cylinders computes count/total ratio (e1d7..e1da) vs cal 109aea, sets per-cyl flags FDD4.7..10, mirrors to FD74.15..12 |
| 0x136F4E | `diag_mon_d_reset_history` | [high/b30] clears monitor-D history shift-register e4c0..e4d2 and FD42/FD44 result bits |
| 0x136F90 | `diag_mon_d_compute` | [low/b30] computes monitor-D thresholds via 2D maps (0x29e6/0x2ba0) -> e4d2, shifts history e4c0->e4c8, updates FD42/FD44 flags |
| 0x137178 | `diag_misfire_m06_count_reset` | [med/e3_g] (new E3) clears Mode06 misfire count E6B4 when FD1C.0 and stored FD40.2 set; FD40.2 = FD1A.15 |
| 0x137190 | `diag_mon_e_reset_alias1` | [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c9d6 |
| 0x137196 | `diag_mon_e_reset_alias2` | [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c7c0 |
| 0x13719C | `diag_mon_e_run` | [med/b30] monitor-E state machine (state e1de 0x10..0x50) with counter e4d6 vs cal 10ad5a, reports DTC 0x1f, 8 ms task 138802 |
| 0x1372B4 | `diag_mon_e_reset` | [high/b30] clears monitor-E state/counters (e1de,e03c,e4d6) and its FD44/FD76/FD78 bits |
| 0x1372D0 | `diag_mon_e_restart` | [high/b30] re-arms monitor-E to state 0x10 and clears FD44.7 |
| 0x1372DC | `diag_mon_e_enable_cond_strict` | [med/b30] strict (<) enable-window check (coolant/rpm/map-vs-baro/throttle) -> FD76.6 |
| 0x13736C | `diag_mon_e_enable_cond` | [med/b30] enable-window check (<=) (coolant/rpm/map-vs-baro/throttle) -> FD76.6 |
| 0x1373F4 | `inj_seq_gate_fd44_8` | [low/b31] [low/inj] condition gate; sets/clears FD44.8 from enable/inhibit flags |
| 0x137422 | `inj_seq_enr_monitor` | [low/b31] [low/fuel] enrichment-monitor threshold E1DC/E1DD, sets FD44.9 when enrich below it |
| 0x137494 | `inj_seq_phase_task7` | [low/b31] [low/inj] per-cylinder sequencing phase (task7 8ms); E1E1 counter, E4Dx words, FD44 bits |
| 0x137560 | `inj_seq_init_a` | [med/b31] [med/inj] init: set FD44.11, preload E4DC from cal 0x2D62/0x2D66 |
| 0x13757E | `inj_seq_init_b` | [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) |
| 0x137584 | `inj_seq_init_c` | [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) |
| 0x13758A | `inj_seq_substep1` | [low/b31] [low/inj] E4DA nibble counter/compare vs E1FE/E1FF, FD44.14/.15 |
| 0x1375E2 | `inj_seq_substep2` | [low/b31] [low/inj] E1E0 sub-state machine; E4D8/E03F, FD44.12/.13 |
| 0x137656 | `inj_seq_clear_e4d8` | [high/b31] [high/inj] clear E4D8 when cal 0x33D.0 and FD44.11 set |
| 0x137668 | `fuel_start_reset` | [high/b31] [high/fuel] reset start/after-start block (E4E2,E1EA/EB,E1E3,E1E8,E1E5,E1E6,E1F0) |
| 0x1376A2 | `ign_afterstart_weight_update` | [med/ignition] after-start blend weight E1E5, per-cyl trim E1E4, start timers |
| 0x137982 | `fuel_start_classify` | [med/b31] [med/fuel] classify start into code E1E8 vs coolant-start curves; FD46 class bits |
| 0x137B70 | `fuel_afterstart_idle_air` | [med/b31] [med/fuel] after-start idle air term = curve[coolant/time] x E1F0 |
| 0x137D40 | `fuel_afterstart_idle_spark` | [med/b31] [med/fuel] after-start idle spark term = curve x (E1EC+1)>>8 |
| 0x137DEA | `fuel_afterstart_idle_term` | [med/b31] [med/fuel] after-start idle fuel/target term by FD46 class and fuel_options.7 |
| 0x137ED2 | `fuel_start_flags_clear` | [high/b31] [high/fuel] clear FD46 start-class bits 0..6 |
| 0x137EE2 | `cool_sm_init_a` | [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) |
| 0x137EE8 | `cool_sm_init_b` | [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) |
| 0x137EEE | `cool_sm_init_c` | [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) |
| 0x137EF4 | `cool_sm_init_d` | [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) |
| 0x137EFA | `cool_sm_clear_fdd4_12` | [high/b31] [high/out] clear FDD4.12 request bit |
| 0x137EFE | `cool_output_ramp_sm` | [med/b31] [med/out] 16ms coolant-input/output-ramp SM; P2.8 debounce, E4E4 duty, E1F2 ramp |
| 0x1381B8 | `lib_cyl_portmask_const` | [low/b31] [low/lib] returns 0xFD (idx 0/1) or 0xFB (else); unreferenced dead code |
| 0x1381D6 | `cool_sm_reset` | [high/b31] [high/out] reset cool_output_ramp_sm (E1F1,E4E4,E1F2,E4E8,FD46.7/.8) |
| 0x1381EC | `pwr_relay_mode_init` | [high/e3_f] E059=0, out_main_relay_hold(1) (E2 0x12FEF4, byte compare); replaces wrong port name restart_coolant_capture_deferred |
| 0x1381F8 | `out_main_relay_hold` | [high/e3_f] forwards to out_main_relay_hold_drive 0x11FFD8 (E2 0x12FF00); replaces wrong port name restart_counter_init |
| 0x138206 | `pwr_relay_mode_set` | [med/e3_f] E059 = param (E2 0x12FF0E); replaces wrong port name restart_mode_select |
| 0x13820E | `diag_event_counter_bump` | [med/b26] inc/dec saturating diag counters E1F7/E1F8 by param; else bump bad-param sentinel E58A |
| 0x13826A | `restart_coolant_capture_deferred` | [high/e3_f] if FD42.8: E768 = coolant E253, clear FD42.8 (E2 0x13778C); replaces wrong port name crank_phase_state_reset |
| 0x13827A | `restart_counter_init` | [high/e3_f] E2 0x13779C, called by os_worker_list_b |
| 0x13828A | `restart_mode_select` | [high/e3_f] E2 0x1377AC, called by os_wrap_128ada_1377ac |
| 0x138296 | `restart_factor_arm` | [med/b31] [med/fuel] arm restart factor; clear FD46.10, run fuel_restart_factor, E1FA=cal 0x1CC4 |
| 0x1382AA | `restart_state_reset` | [high/b31] [high/fuel] reset restart state; E6BF/E6C0=0xFF, capture E6BE or request deferred |
| 0x1382CC | `restart_fuel_decay_tdc` | [med/b31] [med/fuel] per-TDC restart-fuel E1FB decay via curve 0x1CC6 |
| 0x13833A | `restart_fuel_manage_slow` | [med/b31] [med/fuel] 256ms restart-fuel manager, immo gated |
| 0x138380 | `restart_fuel_update_4ms` | [med/b31] [med/fuel] 4ms restart enrichment E1FB from coolant curve 0x1CD4 + lerp |
| 0x138454 | `restart_counter_tick` | [high/b31] [high/fuel] tick: reload E1FA and bump E6BF by 1+param, else decrement |
| 0x13847A | `fuel_restart_factor` | [low/fuel] hot-restart start fuel factor E1F9 (curve 0x1CC6) |
| 0x138518 | `aux_mode_init_stub` | [high/b31] [high/os] empty init stub (no-op) |
| 0x13851A | `aux_mode_init_a` | [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) |
| 0x138520 | `aux_mode_init_b` | [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) |
| 0x138526 | `aux_mode_state_machine` | [low/b31] [low/out] coolant/MAP/speed gated aux mode SM (state E4EC); FD70.11, out FDB0.3 (EGR/cat-heat?) |
| 0x13878C | `ign_retard_fd70_calc` | [low/ignition] E1FC = 0x1CF4(load) when FD70.B |
| 0x1387AC | `aux_mode_reset` | [high/b31] [high/out] reset aux_mode_state_machine; clears E4EC/E2C0/FD70.11, runs 0x12FF98 |
| 0x1387C6 | `nvm_startup_load` | [med/e3_k] start-up NVM load: nv_checksum_check, then nvm_read_snapshot with group B (0x11225C) or group A (0x112238), failure handling (clear E61E block, clear bank). Replaces ported name nvm_powerdown_save; no direct caller (task/init table) |
| 0x1389F6 | `nvm_reset_request_dispatch` | [med/b32] 1s job: edge-scan app table 0x10AE14 reset-request masks vs prev, fire matching NV group-clear helpers |
| 0x138BBA | `nvm_mark_save_pending` | [high/b32] arm FD70.7 NV-write-pending + reload delay 0xE1FD from cal 0x1CFD; param0 counts down and clears flag |
| 0x138BDE | `nvm_clear_group_a_full` | [med/b32] clear/re-init full adaptive group then nv_checksum_update |
| 0x138C16 | `nvm_clear_group_misc` | [med/b32] clear sub-block 0x12CAB4 then mark save pending |
| 0x138C28 | `nvm_clear_sensor_lambda_block` | [med/b32] aggregate clear of sensor/lambda/output sub-blocks (138174/138186/1381b0/1381ce/1382c8) |
| 0x138C52 | `nvm_clear_sub_120ed6` | [med/b32] clear sub-block via 0x120ED6 then mark save pending |
| 0x138C64 | `nvm_clear_lambda_trim` | [med/b32] clear lambda/fuel-trim adaptive block (12d120/12cb58/12e34c), clear FD48.0x80 |
| 0x138C8E | `nvm_clear_block_127` | [med/b32] clear sub-block 127e7c/1276d4/127b74 then mark save pending |
| 0x138CAC | `nvm_clear_sub_12ee8c` | [med/b32] clear sub-block via 0x12EE8C then mark save pending |
| 0x138CBE | `dtc_clear_and_rebuild` | [med/b32] clear+rebuild DTC/active-fault structures (incl dtc_build_active_list) |
| 0x138CEE | `nvm_integrity_check` | [med/b32] 512ms job: NV checksum+wrap+immo integrity watchdog, os_fatal on mismatch |
| 0x138D22 | `cal_bitmask_compare` | [med/b32] compare two cal word arrays via cal[a]&(cal[b]^ram[a]); return first-mismatch flag |
| 0x138D50 | `nvm_clear_bank_b` | [med/b32] clear/re-init NV bank B (group 5) incl DTC rebuild, then mark save pending |
| 0x138D7A | `nvm_clear_bank_a` | [med/b32] clear/re-init NV bank A (group 0) incl DTC rebuild, mark save pending, nv_checksum_update |
| 0x138DA6 | `nvm_clear_block_outputs` | [med/b32] clear output/actuator+aux adaptive blocks (incl ac_reset_flags), then mark save pending |
| 0x138E06 | `dtc_status_array_clear` | [high/b32] zero dtc_status_array[30] (E201) and dtc_oneshot_flags[4] (E21F), set FD48.0x100 |
| 0x138E32 | `diag_set_mode_fd48_200` | [high/b32] set FD48.0x200, clear FD48.0x100 (reset-list mode select) |
| 0x138E38 | `dtc_scan_and_latch` | [med/b32] scan 30-entry fault table + one-shots, latch confirmed DTC code into E200 and set lamp-latch FD48.0x400 |
| 0x138F42 | `lamp_fault_priority_a` | [med/b32] warning-lamp fault-source priority state machine variant A (via table 0x111F46 per cal 0x33D) |
| 0x138F6A | `lamp_fault_priority_a_case10` | [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_a 0x138464 |
| 0x138F7A | `lamp_fault_priority_a_case11` | [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_a 0x138464 |
| 0x138F86 | `lamp_fault_priority_a_case1` | [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_a 0x138464 |
| 0x138F94 | `lamp_fault_priority_a_case2` | [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_a 0x138464 |
| 0x138FA0 | `lamp_fault_priority_a_case3` | [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_a 0x138464 |
| 0x138FAC | `lamp_fault_priority_a_case4` | [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_a 0x138464 |
| 0x138FB4 | `lamp_fault_priority_a_case5` | [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_a 0x138464 |
| 0x138FBC | `lamp_fault_priority_a_case0` | [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_a 0x138464 |
| 0x13904C | `lamp_fault_priority_b` | [med/b32] warning-lamp fault-source priority state machine variant B (via table 0x111F46 per cal 0x33D) |
| 0x139074 | `lamp_fault_priority_b_case10` | [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_b 0x13856E |
| 0x139084 | `lamp_fault_priority_b_case11` | [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_b 0x13856E |
| 0x139090 | `lamp_fault_priority_b_case1` | [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_b 0x13856E |
| 0x139098 | `lamp_fault_priority_b_case2` | [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_b 0x13856E |
| 0x1390A0 | `lamp_fault_priority_b_case3` | [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_b 0x13856E |
| 0x1390A8 | `lamp_fault_priority_b_case4` | [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_b 0x13856E |
| 0x1390B0 | `lamp_fault_priority_b_case5` | [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_b 0x13856E |
| 0x1390B8 | `lamp_fault_priority_b_case0` | [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_b 0x13856E |
| 0x139148 | `os_task15_tdc` | [high/os] task bit15, every 180 deg crank (teeth 15/45/75/105), 2 phases |
| 0x1391EE | `os_task14_cc0` | [med/os] task bit14, CC0 event -> 0x12E90C |
| 0x1391F8 | `os_task13_tdc` | [med/os] task bit13, every 180 deg crank (teeth 20/50/80/110) |
| 0x139228 | `os_task10_33ms` | [high/os] task bit10, every 8 CC27 samples (32.8 ms) -> 0x121BA4 |
| 0x13922E | `os_task0_cc22` | [high/os] task bit0, end of CC22 sequence, 3 phases |
| 0x139276 | `os_task9_4ms` | [med/os] task bit9, 4 ms tick, 3 phases |
| 0x13932A | `os_task7_8ms` | [high/os] task bit7, 8 ms, 4 phases (0xE504) |
| 0x1393EA | `os_task8_10ms` | [high/os] task bit8, 10 ms from CC26 |
| 0x1393F4 | `os_task6_16ms` | [high/os] task bit6, 16 ms, 3 phases |
| 0x13947E | `os_task5_32ms` | [high/os] task bit5, 32 ms |
| 0x139484 | `os_task4_32ms` | [high/os] task bit4, 32 ms |
| 0x1394BA | `os_job0_32ms` | [high/os] job0, 32 ms queue B |
| 0x1394D8 | `os_task3_64ms` | [high/os] task bit3, 64 ms |
| 0x1394EE | `os_job1_64ms` | [high/os] job1, 64 ms queue B |
| 0x1394FC | `os_task1_100ms` | [med/os] task bit1, 100 ms |
| 0x13951C | `os_job2_128ms` | [high/os] job2, 128 ms queue B |
| 0x139560 | `os_job3_256ms` | [high/os] job3, 256 ms queue B |
| 0x13956A | `os_job5_256ms` | [high/os] job5, 256 ms queue C |
| 0x139578 | `os_job6_512ms` | [high/os] job6, 512 ms queue C |
| 0x13959A | `os_job7_1s` | [high/os] job7, 1 s queue C |
| 0x1395D6 | `os_job8_4s` | [high/os] job8, 4 s queue C |
| 0x1395E0 | `os_stub_ret_138aaa` | [high/b33] empty stub (RET only), unused hook slot |
| 0x1395E2 | `os_job_dummy` | [high/e3_h] [high/e3_h] empty RET for background jobs 9-15 (job table 0x110772); E2 0x138AAC (port named os_stub_ret_b) |
| 0x1395E4 | `sens_temp_reset_pair` | [high/e3_f] calls 0x1396F0 and 0x1397D2 (E2 0x138AAE, init_modules_list1 slot) |
| 0x1395EE | `crank_stall_timeout_init` | [low/b33] init: set stall tooth timeout 0xF9E8=0x208d and coolant FD6A.3/.4/.7 flags |
| 0x139624 | `crank_sync_flags_reset` | [med/b33] clear 0xE229 and FD48.12/.13 sync flags (reset path) |
| 0x13962E | `ign_iat_corr_calc` | [med/ignition] E228 = EQ1D 0x1CFE(IAT)-128 |
| 0x13964C | `crank_stall_coolant_flags` | [low/b33] job3 256ms: coolant process + FD6A.3/.4/.7 coolant threshold flags |
| 0x139674 | `ign_iat_corr_select` | [med/ignition] E223 = E228 above load 0x1D0F and not closed throttle |
| 0x1396AA | `crank_stall_timeout_set` | [med/b33] task9: when running, pick stall tooth timeout 0xF9E8 by coolant/battery (FD6A.5) |
| 0x1396F0 | `sens_iat_process` | [high/sensors_idle_ac] IAT ch11 -> E224, DTC 5, substitutes |
| 0x1397D2 | `sens_coolant_process` | [high/sensors_idle_ac] coolant ch6 -> E225 with ramp and limp/warm-up model, DTC 4 |
| 0x13995A | `os_age_counter_blocks_32ms` | [high/g_prog12] 32ms task: ages RAM counter blocks via lib_decrement_block using pointer tables 0x112230/0x112256 |
| 0x1399D0 | `diag_debounce_tick_8ms` | [med/b33] task7 ph0: decrement timer block(s), round-robin idx 0xE22C |
| 0x139A06 | `lib_dec_byte_timers` | [high/b33] thunk of 0x138f1a: decrement a block of byte down-counters toward 0 |
| 0x139A16 | `lib_dec_byte_timers_impl` | [high/b33] decrement a block of byte down-counters toward 0 (floor at 0) |
| 0x139A1C | `out_pwm3_gauge_init` | [med/b33] if cfg 0x341 bit7 set, set up P7.3 PWM3 output; copy IAT to 0xE22F |
| 0x139A4A | `out_pwm3_gauge_reset1` | [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc |
| 0x139A50 | `out_pwm3_gauge_reset2` | [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc |
| 0x139A56 | `out_gauge_thermal_model` | [low/b33] job2 128ms: IAT/coolant/battery thermal-warning model -> level 0xE22D (0..3), out 0xE50C |
| 0x139D22 | `out_pwm3_gauge_drive` | [med/b33] task4 32ms: drive P7.3 PWM3 period/pulse from gauge level 0xE22D (gated by cfg 0x341 bit7) |
| 0x139DB8 | `out_gauge_model_reset` | [high/b33] reset gauge thermal model state (integrators, level, FD4A bits) |
| 0x139DD4 | `os_stub_ret_1392d8` | [high/b33] empty stub (RET only), unused init slot |
| 0x139DD6 | `fuel_inj_reset_pw` | [high/b34] zero E518/E51A/E51C/E520 and clear FD4A.5 at reset |
| 0x139DEA | `inj_calc_prime` | [med/b34] priming pulse E234 from curves 0x1D4E/0x1D59 |
| 0x139EDA | `fuel_calc_pulse` | [high/b34] cranking fuel E51E / running fuel, vacuum corr, E518, dead time E51A, max E51C |
| 0x13A018 | `fuel_crank_decay` | [med/b34] decay cranking fuel E51E, EOI blend E237 ramp |
| 0x13A08C | `inj_calc_eoi_angle` | [med/b34] end-of-injection angle E236 blend of curves 0x1D97/0x1DAB |
| 0x13A0DE | `inj_calc_extra_pulse` | [med/b34] per-cyl accel tip-in extra injection E59A from predicted-vs-cyl load |
| 0x13A162 | `fuel_apply_corrections` | [high/b34] base fuel x lambda/purge + wall film x enrichment x adaptives -> E520 |
| 0x13A20A | `fuel_inj_nop1` | [high/b34] empty stub (RET) in init_modules_list1 |
| 0x13A20C | `inj_prime_reset_and_fire` | [med/b34] reset inj state/arrays and fire priming pulse at key-on restart |
| 0x13A2AA | `inj_prime_fire_poweron` | [med/b34] fire priming pulse once at power-on (FD4A.6) |
| 0x13A2CE | `inj_clear_common_pulse` | [high/b34] zero inj_pw_common E536, set FD4C.1 at power-down |
| 0x13A2D6 | `inj_state_machine` | [med/b34] injection state E534: prime/run/overrun-cut resume |
| 0x13A41C | `inj_start_sequence` | [med/b34] crank-synchronous start-phase per-cylinder enable sequence |
| 0x13A630 | `fuel_pw_common_filter` | [low/b34] first-order filter of inj_pw_common into E54A (cal 0x1EC5) |
| 0x13A648 | `os_task12_cyl` | [high/b34] task bit12, per-cylinder extra-injection every 180 deg |
| 0x13A692 | `inj_calc_cyl_pulses` | [high/b34] fuel-cut gating, min pulse, per-cyl split, dead time, start/early angles |
| 0x13AD82 | `inj_capture_cyl_load` | [med/b34] snapshot predicted load E164 into per-cyl E242..E245 per FDC2 bits |
| 0x13ADB4 | `fuel_inj_nop2` | [high/b34] empty stub (RET) in init_modules_list1 |
| 0x13ADB6 | `fuel_wallfilm_init` | [med/b34] reset wall-film (X-tau) model state at key-on restart |
| 0x13ADFA | `fuel_wallfilm_params` | [med/b34] coolant-banded film mass/time-constant maps -> E258/E259/E25A |
| 0x13B0C8 | `fuel_calc_base` | [high/b34] base fuel E54C from MAP/baro/density/E352/VE; wall-film transient E54E |
| 0x13B36E | `fuel_wallfilm_update` | [med/b34] integrate film state E554/E550, accel/decel flags, progress E260 |
| 0x13B51A | `fuel_wallfilm_poweron` | [high/b34] set FD4C.13 wall-film power-on flag |
| 0x13B51E | `fuel_warmup_alt_reset` | [med/b34] reset warm-up alt timers E074/E075, clear FD4E.0/.2 |
| 0x13B534 | `fuel_enrich_release_vote` | [med/b34] power-down release of enable vote counter E1F7 (via 0x12FF16) |
| 0x13B542 | `fuel_calc_enrich` | [med/b34] after-start/warm-up/full-load enrichment E262; charge-temp density E263 |
| 0x13B86C | `fuel_afterstart_decay` | [med/b34] decay after-start enrichment E55C every E264 ticks |
| 0x13B8C4 | `load_map_init` | [med/b34] MAP+TPS read/filter at init -> E55E/E26C/E26B, F990 |
| 0x13B966 | `fuel_inj_reset_tail` | [high/b34] trampoline to FUN_13B614 fuel sub-init |
| 0x13B96C | `load_baro_reset` | [med/b35] key-on/stop reset of MAP-plausibility & baro-learn state (calls 13b614, clears E277/E562/E27C/E279, E27B=0xff) |
| 0x13B98C | `load_baro_force_store` | [low/b35] shutdown: force closed TPS to max and store baro into NVM E7F8 unless pass==5 |
| 0x13B9A8 | `load_baro_learn` | [med/b35] baro learn at idle (curve 0x2267), altitude offset E26A, MAP plausibility DTC 0x15 |
| 0x13BAD2 | `load_map_update` | [med/b35] MAP filter E55E/E26C, baro learn at standstill, MAP diag DTC 2/9 |
| 0x13BCA6 | `sens_tps_process` | [med/b35] TPS closed-position learning E6C1, idle switch FD6C.5, TPS->MAP substitute |
| 0x13BFB8 | `sens_tps_map_diff_inc` | [high/b35] E274 += 1 (saturating) TPS-vs-MAP plausibility timer, 180deg task |
| 0x13BFC8 | `sens_coolant_warm_flag` | [med/b35] coolant-warm latch FD4E.13 vs cal 0x227B/0x227C; advances E27B (dormant: 0x227B=0xff) |
| 0x13BFFA | `sens_tps_read` | [high/b35] TPS ch4 conversion desc 0x607C, DTC 3, E26D/E270/E272 |
| 0x13C0A2 | `sens_tps_relative` | [med/b35] E26E relative throttle, WOT FD6C.6, full-load FD4E.12 |
| 0x13C156 | `load_baro_state_reset` | [med/b35] reset E274, baro-learn arm FD4E.4, E278=cal 0x2270, fuel_alt_offset=0 |
| 0x13C16C | `batt_adapt_out_recalc1` | [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c90c) |
| 0x13C172 | `batt_adapt_out_recalc2` | [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c7c0) |
| 0x13C178 | `batt_adapt_out_recalc3` | [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c9d6) |
| 0x13C17E | `batt_adapt_reset` | [high/b35] E6C2=0xff then recompute batt_adapt_out (shutdown list 1382c8) |
| 0x13C18C | `inj_calc_deadtime` | [high/b35] dead time E27E = curve 0x2297(battery) after adc_battery_filter |
| 0x13C1A8 | `dtc_nvm_fault_check` | [med/b35] latch/clear DTC 1 from NVM/EEPROM status FD56.2/.3 and nvm_block_dtc.0 |
| 0x13C1DA | `batt_slow_filter` | [med/b35] E56A slow-filtered battery (lerp coeff 0x2289), init mode E01C from cal 0x228A |
| 0x13C20E | `batt_adapt_update` | [med/b35] adapt E6C2 up/down vs E56A threshold 0x228B (rates 0x228C/0x228D) then recalc E27F |
| 0x13C272 | `adc_battery_filter` | [med/b35] battery ch8/key ch13 conversion -> E56C/E568/E566/E564/E280/E27D |
| 0x13C344 | `batt_adapt_out_calc` | [high/b35] E27F = curve 0x228E(E6C2) |
| 0x13C35A | `load_lowflag_init` | [med/b35] init low-load flag FD72.11 vs curve 0x22A0 (no hysteresis), drive via 12ffb4 |
| 0x13C390 | `load_lowflag_update` | [med/b35] 16ms low-load flag FD72.11 hysteresis curves 0x22A0/0x22B1, drive via 12ffb4 |
| 0x13C3DC | `vss_network_init` | [med/b35] init network-speed/gear path: E282/E289=0xff, FDD6.1->FD7A.1, opt bit6 calls 119214 |
| 0x13C3F8 | `vss_gear_reset` | [med/b35] reset gear detect: E283=0, E28A=cal 0x22D7, FD50.5/.6, network vars if opt bit6 |
| 0x13C43C | `vss_state_reset` | [med/b35] full VSS reset: FD50 bits, E285/E286/E287/E288/E28B, F6F8, network vars |
| 0x13C492 | `vss_clear_fd4c_2` | [high/e3_i] clear VSS pulse-established flag FD4C.2 (E2 vss_clear_fd50_6 @0x13b950; ported name file put that name on 0x13e998) |
| 0x13C496 | `vss_speed_flags_reset` | [med/b35] clear inter-module speed-valid flags FDD6.0, FDD6.1, FD7A.1 |
| 0x13C49E | `vss_pulse_monitor` | [med/b35] P2.6/CC6 edge monitoring; FD50.0 gear-map flag from E282 (option 0x33A.7) |
| 0x13C596 | `vss_gear_task` | [high/b35] 100ms VSS task: vss_speed_calc (wired, !opt bit6) then vss_gear_detect |
| 0x13C5AA | `vss_nv_ratio` | [med/b35] E282 = filtered RPM/speed ratio (network speed path, dormant unless opt bit6) |
| 0x13C744 | `vss_plausibility` | [med/b35] VSS plausibility vs RPM/load, counters E287/E288, DTC 8 |
| 0x13C884 | `vss_speed_calc` | [med/b35] vehicle speed E284/E281 and N/V ratio E282 from wired VSS (CC6 period) |
| 0x13CA06 | `vss_gear_detect` | [med/b35] gear index E2C9 from N/V ratio via 6-entry table 0x22DE (table empty in this cal) |
| 0x13CB04 | `vss_plaus_counter_inc` | [med/b35] increment RAM counter at arg (E287/E288), trip DTC 8 at limit; decompiler flash addr is DPP artifact |
| 0x13CB3C | `out_altmode_p73` | [low/b35] drive P7.3 output from FD72.11 (gated FD38.7/FD60.4/.5); opt bit7 uses F8E4.6/FD8E.8 |
| 0x13CB6E | `ign_altmode_reset_trampoline1` | [high/b35] trampoline -> ign_altmode_reset (reset list 12c90c) |
| 0x13CB74 | `ign_altmode_reset_trampoline2` | [high/b35] trampoline -> ign_altmode_reset (reset list 12c7c0) |
| 0x13CB7A | `ign_altmode_reset_trampoline3` | [high/b35] trampoline -> ign_altmode_reset (reset list 12c9d6) |
| 0x13CB80 | `ign_altmode_switch` | [med/b35] dormant (cal 0x33E.0=0) staged switch to alt spark/fuel maps FD50.8/9 via timer E290; not knock |
| 0x13CCA0 | `ign_altmode_timer_tick` | [high/b35] E290 += 1 (saturating) |
| 0x13CCB0 | `ign_altmode_reset` | [high/ignition] clears FD50.8/9/A/B, FD72.B, E290 |
| 0x13CCC4 | `vss_aux_chan_enable` | [low/b36] enable aux-speed capture channel (CC4/20/30) at power-on, gated by ac_option_bits.0 |
| 0x13CD68 | `vss_aux_init` | [low/b36] init aux-speed detection state and select active capture channel from FDD6 bits |
| 0x13CE5C | `vss_aux_disable` | [low/b36] disable all three aux-speed capture channels (shutdown list) |
| 0x13CEDA | `vss_aux_scan_task` | [med/b36] 100 ms driver that steps the aux-speed channel-detection state machine |
| 0x13D000 | `vss_aux_signal_monitor` | [med/b36] 8 ms: process captured aux-speed periods, compute variation, set/clear DTC 0xB |
| 0x13D20A | `vss_aux_plausibility` | [low/b36] correlate aux-input period against CC6 vehicle-speed period to lock a channel |
| 0x13D332 | `vss_aux_detect_reset` | [med/b36] reset aux-speed detection min/max and sample counters |
| 0x13D356 | `idle_aux_load_clear_a` | [high/b36] wrapper: clear idle aux-load air (E588) |
| 0x13D35C | `idle_aux_load_clear_b` | [high/b36] wrapper: clear idle aux-load air (E588) |
| 0x13D362 | `os_nop_stub_13c65c` | [high/b36] empty stub (single RET), placeholder in init list |
| 0x13D364 | `idle_aux_load_clear_c` | [high/b36] wrapper: clear idle aux-load air (E588) |
| 0x13D36A | `idle_aux_load_reset` | [med/b36] clear FDD6.5 (idle aux-load request flag) |
| 0x13D36E | `idle_aux_load_input` | [med/b36] P2.9 accessory input -> idle-air feedforward term E588 |
| 0x13D3A0 | `idle_aux_load_clear` | [high/b36] set idle aux-load air term E588 = 0 |
| 0x13D3A6 | `immo_seed_init` | [med/e3_i] immobilizer; E3 location of E2 0x13c794 |
| 0x13D3C4 | `immo_challenge_gen` | [med/e3_i] immobilizer; E3 location of E2 0x13c7b2 |
| 0x13D3E2 | `immo_response_check` | [low/b36] compare received key words (args) against computed response E5F0/E5F2 |
| 0x13D3F6 | `immo_response_compute` | [med/b36] compute expected immobilizer response words E5F0/E5F2/E5EE (crypto, documented at purpose level only) |
| 0x13D748 | `immo_seed_const` | [med/e3_i] immobilizer; E3 location of E2 0x13cb36 |
| 0x13D792 | `immo_challenge_build` | [med/e3_i] immobilizer; E3 location of E2 0x13cb80 |
| 0x13D82C | `immo_byte_add` | [high/b36] non-saturating 8-bit add helper used by immo response computation |
| 0x13D83C | `immo_mod256` | [high/b36] modular-reduce helper (treats 0 as 256) used by immo response computation |
| 0x13D870 | `immo_gf_mul` | [high/b36] GF(256) multiply primitive (reduction poly 0x69) used by immo response computation |
| 0x13D8AE | `immo_auth_task` | [med/b36] driving-authorization / learn state machine with EEPROM-emulation counter writes |
| 0x13DA14 | `immo_auth_count_reset` | [high/b36] zero auth counter E797 and adapt-block index on EEPROM init |
| 0x13DA22 | `immo_auth_flag_clear` | [med/b36] clear engine_authorize_flags.2, set handshake bytes E7A4=1/E7A5=2 |
| 0x13DA32 | `immo_auth_count_inc` | [med/b36] increment auth attempt counter E797 (bounded by cal 0x300d) |
| 0x13DA72 | `immo_auth_level_eval` | [med/b36] derive authorization level from EEPROM record, set FD52.5 if >= cal 0x300d |
| 0x13DAB8 | `immo_auth_count_dec` | [high/b36] decrement auth counter E797 by cal 0x300e (recovery), clamp at 0 |
| 0x13DAD2 | `immo_auth_count_clear` | [high/b36] set auth counter E797 = 0 |
| 0x13DAD8 | `immo_auth_state_check` | [med/b36] plausibility check of handshake bytes E7A4/E7A5 against authorize flag |
| 0x13DB0E | `immo_auth_grant` | [med/b36] write authorization record to EEPROM emulation and set granted state |
| 0x13DB64 | `immo_eep_record_valid` | [med/b36] check active EEPROM-emulation record word at +4 matches the +8 copy |
| 0x13DBA0 | `immo_auth_set_granted` | [med/b36] set engine_authorize_flags.2, handshake E7A4=2/E7A5=3, call os_reset_clean |
| 0x13DBB4 | `immo_secret_shadow_init` | [med/b36] on EEPROM init zero E620-E625 and store complement E626-E62B, set immo_disabled_authorize.0 |
| 0x13DBE6 | `immo_alt_init_lock` | [med/b37] [med/immo] alt-immo key-on init: clear flags/rx buf, E614=0, E5D0 coded authorize, run state machine (gated cal 0x341 bit5) |
| 0x13DCCA | `immo_alt_init_wait` | [med/b37] [med/immo] alt-immo key-on init to state 0x50 (timed self-authorize), E61D from cal 0x3010 |
| 0x13DD06 | `immo_alt_state_machine` | [med/b37] [med/immo] alt-immo 10ms state machine (E614 0..0x50): challenge/response/compare/learn, timers, authorize |
| 0x13E23A | `immo_alt_rx_unpack` | [med/b37] [med/immo] unpack immo line samples F69D-F6A0 into flags E60B/E612, rx code E60C, challenge E616/E618 (100ms) |
| 0x13E40A | `immo_alt_build_tx` | [med/b37] [med/immo] build immo response buffer F690-F696 from status bits and E5E2-E5EC |
| 0x13E4F0 | `immo_alt_check_stored` | [med/b37] [med/immo] verify stored code E620-E625 vs complement E626-E62B, set E299 bits and E60B.0 |
| 0x13E582 | `immo_alt_is_authorized` | [high/b37] [high/immo] returns 1 if coded authorize byte E5D0==0x0F, else 0 (0xF0=locked) |
| 0x13E5A2 | `immo_alt_apply_authorize` | [low/b37] [med/immo] set E5D0 authorized(0x0F)/locked(0xF0) by timer E61A + immo_disabled_authorize, notify enable/telltale hooks |
| 0x13E5FE | `in_clear_debounce` | [med/b37] [med/sens] clear input debounce state FD6C.8, FD52.7, counter E29B (no callers) |
| 0x13E608 | `out_clear_fd76_2_fdd6_5` | [high/e3_i] clear output-image bits FD76.2 and FDD6.5 set by in_debounce_p29 (E2 out_clear_fd7a2_fdd66) |
| 0x13E60E | `in_debounce_p29` | [med/b37] [med/sens] 4ms 3-count debounce of io_p2_debounced bit9 (P2.9) -> FD52.7 + output bits FD7A.2/FDD6.6 |
| 0x13E65A | `lib_interp1d_u8_equidistant` | [high/os] 1D byte table, equidistant axis |
| 0x13E69A | `lib_interp2d_u8_equidistant` | [high/os] 2D byte map, equidistant axes |
| 0x13E746 | `lib_axis_save_x` | [high/os] save X search state |
| 0x13E764 | `lib_axis_restore_x` | [high/os] restore X search state |
| 0x13E782 | `hw_init_cc28_dash_pwm` | [med/b37] [med/out] init CC28 compare PWM on P7.4 (dash/tacho) from out_dash_pwm_high/period on T8 |
| 0x13E7C8 | `hw_cc28_irq_disable` | [high/b37] [high/out] clear CC28IC bit6 (disable CC28 compare interrupt / dash PWM) |
| 0x13E7CE | `stub_ret_12ffd0` | [high/b26] empty function (single RET), module-table slot |
| 0x13E7D4 | `stub_ret_12ffd6` | [high/b26] empty function (single RET), no-op hook |
| 0x13E7DA | `stub_ret_12ffdc` | [high/b26] empty function (single RET), no-op hook |
| 0x13E7E0 | `stub_ret_12ffe2` | [high/b26] empty function (single RET), no-op hook |
| 0x13E7E6 | `crank_cc15_capture_ready` | [med/b26] arm CC15 capture latch; return 1 when a crank edge captured and not yet synced |
| 0x13E7FE | `os_reset_clean` | [high/os] clear run marker and SRST |
| 0x13E808 | `os_nop_stub` | [high/b37] [high/os] empty function (return only), no callers |
| 0x13E80A | `os_run_marker_clear` | [high/os] 0xE7B0/0xE7B2 = 0 |
| 0x13E818 | `nv_check_eep_wrap` | [med/os] calls 0x118D72, returns USR0 |
| 0x13E828 | `lib_clr_usr0` | [high/os] clear PSW.USR0 |
| 0x13E82C | `os_reinit_idle_crank_wdt` | [med/b37] [med/os] soft re-init: reload idle stepper (118cf2), clear crank_phase_saved+nvm bit1, clear wdt reset count |
| 0x13E83A | `kwp_clear_proto_flags` | [med/b37] [med/kwp] wrapper clearing kline_proto_flags bits 0-3 via 11bcba |
| 0x13E844 | `os_clear_diag_counters` | [med/b37] [med/os] clear diag/reset counters: E720/E722, E62E-E633, E63E-E641, nvm_block_dtc.0 |
| 0x13E85A | `out_ign_knock_off` | [med/b37] [med/out] disable ignition/knock outputs: P8.7=0, hw_ign_outputs_off(0x80), boot_mode_bits&=~0x400, cc0 off |
| 0x13E870 | `os_hook_power_on` | [med/os] power-state hook: PWM0 init, boot svc [0x21E], CC outputs enable (DP2) |
| 0x13E8A2 | `os_hook_power_down` | [med/os] PWM0 off, DP2 outputs to input |
| 0x13E8B8 | `os_hook_task9_ph0` | [med/os] 4 ms hook: boot svc 0x216, P2 debounce, SPI refresh, vbat params |
| 0x13E8CE | `os_hook_task7` | [med/os] 8 ms hook: boot svc [0x222], 0x11B6CE |
| 0x13E8E8 | `os_hook_task6` | [med/os] 16 ms hook: 0x117DDC, 0x119034 |
| 0x13E8F6 | `os_hook_task4` | [med/os] 32 ms hook: 0x11A09E, 0x11B76C |
| 0x13E904 | `os_hook_task3` | [med/os] 64 ms hook: 0xF772 <- cal 0x25E |
| 0x13E912 | `os_hook_job2` | [med/os] 128 ms hook: 0x11B7A4 |
| 0x13E91C | `os_nop_stub2` | [high/b37] [high/os] empty function (return only), no callers |
| 0x13E922 | `os_hook_job6` | [high/os] empty hook |
| 0x13E928 | `os_hook_job7` | [med/os] 1 s hook: decrement 0xF6D9 |
| 0x13E936 | `os_hook_job8` | [high/os] empty hook |
| 0x13E93C | `hw_init_cc27_sampler` | [high/e3_i] init CC27 as 4.1 ms P2.10 sampler (E2 0x13dd02); port map wrongly named it hw_init_os_tick_cc26 |
| 0x13E956 | `hw_cc24_26_mode_off` | [high/e3_i] CCM6 &= 0x0FFF: disable CC24..CC26 modes (E2 0x13dd1c; no Ghidra entry in E3) |
| 0x13E95C | `hw_engine_outputs_off` | [high/e3_i] outputs-off marker 0xF6F6=0xA5 then injector/coil/knock outputs off (E2 0x13dd22; no Ghidra entry) |
| 0x13E972 | `os_srst_loop` | [high/e3_i] SRST in an endless loop (E2 0x13dd38; no Ghidra entry) |
| 0x13E978 | `os_stub_ret_a_2` | [high/e3_i] single RETS after os_srst_loop (E2 0x13dd3e; no Ghidra entry) |
| 0x13E97A | `hw_init_cc7_capture` | [high/e3_i] CC7/P2.7 falling-edge capture init; clears FD54.5, sets FD54.6, clears FD54.4, zeroes 0xF8B4/0xF8B6 (E2 0x13dd40) |
| 0x13E998 | `hw_cc7_int_disable` | [high/e3_i] CC7IC &= ~0x40 (E2 0x13dd5e) |
| 0x13E99C | `os_power_off` | [high/e3_i] controlled shutdown: IEN off, ADC single channel, clear run markers, release P6.6, wait for supply decay, SRST (E2 0x13dd62) |
| 0x13E9CE | `os_stub_ret_b` | [high/e3_i] single RETS after os_power_off (E2 0x13dd94; no Ghidra entry) |
| 0x13E9D0 | `os_power_off_voltage_low` | [high/e3_i] average 8 ADC samples, return avg>>3 < 0x8E (E2 0x13dd96) |
| 0x13EA04 | `crank_phase_bit_set` | [high/e3_i] nvm_status_word (0xFDFA) /= 2 (E2 0x13ddca) |
| 0x13EA08 | `crank_phase_bit_clear` | [high/b38] clear nvm_status_word.1 (crank half/phase select bit) |
| 0x13EA0C | `crank_phase_cnt_clear` | [high/e3_i] 0xE778 = 0xE77A = 0 (E2 0x13ddd2, counters were 0xE720/0xE722) |
| 0x13EA16 | `crank_phase_state_reset` | [high/e3_i] crank_phase_saved 0xE791 = 0, clear FDFA.1 (E2 0x13dddc) |
| 0x13EA1E | `flash_program_copy` | [high/e3_i] stage 4 args at 0xFC8C..0xFC92, far-call flash program routine, set FD52.15 unless boot (E2 0x13dde4) |
| 0x13EA52 | `flash_erase_page` | [med/nvm] erase an EEPROM sub-page/bank |
| 0x13EA72 | `nv_write_u8_cs` | [high/e3_i] write byte into NVM RAM and keep 0xE780 checksum consistent (E2 0x13de40) |
| 0x13EA8A | `nv_write_u16_cs` | [high/e3_i] write word into NVM RAM and keep 0xE780 checksum consistent (E2 0x13de58) |
| 0x13EAB2 | `lib_store_triple_w` | [high/e3_i] store v, v+1, v+2 words to three addresses (E2 0x13de80); not obd_m01_pid_unsupported_case |
| 0x13EAC2 | `lib_store_pair_6393` | [high/e3_i] store v and v-0x6393 (E2 0x13de90) |
| 0x13EACE | `lib_check_triple_w` | [high/e3_i] check word triple, PSW.USR0 = bad (E2 0x13de9c; no Ghidra entry) |
| 0x13EAEA | `lib_check_pair_6393` | [high/os] check [a]==[b]+0x6393 (USR0=bad) |
| 0x13EAFE | `lib_store_triple_b` | [high/e3_i] store v, v+1, v+2 bytes (E2 0x13decc) |
| 0x13EB10 | `lib_store_pair_93_b` | [high/e3_i] store byte v and v-0x93 (E2 0x13dede) |
| 0x13EB1E | `lib_check_triple_b` | [med/os] check byte triple (USR0) |
| 0x13EB3A | `lib_check_pair_93_b` | [high/os] byte pair check |
| 0x13EB4E | `nv_checksum_check` | [high/os] verify 0xE780 + sum(0xE7C0..0xE7FF) == 0x539C (PSW.USR0=bad) |
| 0x13EB64 | `nv_checksum_update` | [high/os] recompute 0xE780 |
| 0x13EB74 | `nv_clear_e7c0` | [high/os] clear 0xE7C0..0xE7FF, cs=0xFFFF |
| 0x13EB8E | `nv_clear_e780` | [high/os] clear 0xE780..0xE79F and 0xFDFA |
| 0x13EBB8 | `nv_clear_e7a0` | [high/os] clear 0xE7A0..0xE7BF and 0xFDFC.. |
| 0x13EBE2 | `nv_clear_e61e` | [high/os] clear 0xE61E..0xE77D and 0xFDD0..0xFDF9 |
| 0x13EC0C | `os_fatal_64_a` | [high/os] trap 0x64 wrapper |
| 0x13EC10 | `os_fatal_64_b` | [high/os] trap 0x64 wrapper |
| 0x13EC14 | `os_fatal_64_c` | [high/os] trap 0x64 wrapper |
| 0x13EC18 | `nv_checksum_sum` | [high/os] byte sum 0xE7C0..0xE7FF |
| 0x13EC30 | `os_reset_reason_update` | [high/os] updates reset-reason counters 0xE62E..0xE632 from 0xE7AC pair / run marker 0xE7B0 |
| 0x13ECBA | `os_reset_counters_clear` | [high/os] clear 0xE62E..0xE633 |
| 0x13ECD0 | `lib_memcpy_b` | [high/b39] [os] copy r14 bytes from r13 to r12 in 0x108000 window |
| 0x13ECF4 | `lib_rand` | [high/b39] [os] LCG rand, mult 0x41C64E6D inc 0x3039, state 0xF79C/0xF79E |
| 0x13ED42 | `lib_srand` | [high/b39] [os] seed LCG: 0xF79C=r12, 0xF79E=0 |
| 0x13ED50 | `lib_memcpy_w` | [high/b39] [os] copy r14 words from r13 to r12 in 0x108000 window |
| 0x13ED60 | `os_far_call` | [high/b39] [os] far indirect call to r5:r4 (push r5; push r4; rets) |
| 0x13ED66 | `lib_read_far_u32` | [high/b39] [os] r11:r10 = *(u32 far*)r5:r4 |
| 0x13ED74 | `lib_mul32` | [high/b39] [os] 32x32 -> low 32 multiply |
| 0x13ED94 | `lib_div_s32` | [high/b39] [os] signed 32/32 divide quotient |
| 0x13EDFA | `lib_div_u32` | [high/b39] [os] unsigned 32/32 divide quotient |
| 0x13EE14 | `lib_div_u32_long` | [high/b39] [os] 32/32 divide normalise/estimate helper |
| 0x13EE6C | `lib_mod_s32` | [high/b39] [os] signed 32-bit remainder |
| 0x13EF24 | `lib_mod_u32` | [high/b39] [os] unsigned 32-bit remainder |
| 0x13EFA4 | `lib_axis_search_u8_x` | [high/b39] [os] byte X axis search -> idx 0xF687, frac 0xF792/0xF794, clip FD52.8 |
| 0x13EFF4 | `lib_axis_search_u8_y` | [high/b39] [os] byte Y axis search -> idx 0xF686, cols 0xF688, frac 0xF78E/0xF790, clip FD52.9 |
| 0x13F048 | `lib_axis_search_u16_x` | [high/b39] [os] word X axis search |
| 0x13F096 | `lib_interp1d_u8` | [high/b39] [os] 1D byte table lookup with X interpolation |
| 0x13F0B2 | `lib_interp1d_u16` | [high/b39] [os] 1D word table lookup with X interpolation |
| 0x13F0CC | `lib_interp2d_u8` | [high/b39] [os] 2D byte map bilinear interpolation |
| 0x13F11A | `lib_interp2d_u16` | [high/b39] [os] 2D word map bilinear interpolation |
| 0x13F164 | `lib_interp_x` | [high/b39] [os] a+(b-a)*fracX using 0xF792/0xF794 |
| 0x13F186 | `lib_interp_y` | [high/b39] [os] a+(b-a)*fracY using 0xF78E/0xF790 |
| 0x13F1A8 | `lib_axis_search_u8_noint` | [high/b39] [os] byte axis search, index only (no frac/clip) |
| 0x13F1CE | `lib_axis_search_u8_noint_y` | [high/e3_i] new in E3: byte-axis search, index only, Y axis (0xF686 idx, 0xF688 count); called by new code 0x12f990 |
| 0x13F1F8 | `lib_table_u16_at_index` | [high/b39] [os] *(word*)(ptr + idx_x*2) |
| 0x13F204 | `lib_add_s16_sat` | [high/b39] [os] signed 16-bit saturating add |
| 0x13F22E | `lib_add_s16_sat_pos` | [high/b39] [os] add clamp up to 0x7FFF |
| 0x13F23E | `lib_add_u8_s8_sat` | [high/b39] [os] u8 + s8 delta clamp 0..255 |
| 0x13F25E | `lib_add_u8_sat` | [high/b39] [os] u8 + u8 clamp 255 |
| 0x13F26C | `lib_add_u16_s16_sat` | [high/b39] [os] u16 + s16 clamp 0..0xFFFF |
| 0x13F290 | `lib_add_u16_sat` | [high/b39] [os] u16 + u16 clamp 0xFFFF |
| 0x13F2A0 | `lib_add_s32_sat` | [high/b39] [os] signed 32-bit saturating add |
| 0x13F2C2 | `lib_sub_s8_offset_sat` | [high/b39] [os] signed byte subtract clamp -0x80 |
| 0x13F2E4 | `lib_sub_u8_to_s8_sat` | [high/b39] [os] u8-u8 -> s8 saturate |
| 0x13F314 | `lib_sub_offset16_sat` | [high/b39] [os] signed 16-bit subtract clamp -0x8000 |
| 0x13F32E | `lib_sub_u16_to_s16_sat` | [high/b39] [os] u16-u16 -> s16 saturate |
| 0x13F34C | `lib_absdiff_u8` | [high/b39] [os] /a-b/ bytes |
| 0x13F36C | `lib_sub_u8_floor0` | [high/b39] [os] max(a-b,0) bytes |
| 0x13F384 | `lib_absdiff_u16` | [high/b39] [os] /a-b/ words |
| 0x13F394 | `lib_sub_u16_floor0` | [high/b39] [os] max(a-b,0) words |
| 0x13F3A2 | `lib_sub_s16_sat` | [high/b39] [os] signed 16-bit saturating subtract |
| 0x13F3BE | `lib_ret_stub` | [med/b39] [os] lone rets with no callers; dead/alignment padding between lib routines |
| 0x13F3C0 | `lib_mul_s16_u16_sat` | [high/os] s16*u16 -> s16 sat |
| 0x13F410 | `lib_mul_s16_u16_hi` | [high/os] (s16*u16)>>16 |
| 0x13F428 | `lib_ret_stub_13e7cc` | [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns |
| 0x13F42A | `lib_mul_u16_q8_sat` | [high/os] (a*b)>>8 clamp 0x7FFF |
| 0x13F452 | `lib_mul_u8_q8` | [high/os] (a*b)>>8 bytes |
| 0x13F468 | `lib_mul_u8_q7_sat` | [high/os] (a*b)>>7 clamp 255 |
| 0x13F48E | `lib_mul_u16_hi` | [high/os] (a*b)>>16 |
| 0x13F496 | `lib_mul_u16_q8_sat_b` | [high/e3_i] new in E3: (a*b)>>8 saturated to 0xFFFF without divide unit; called by new code 0x12f828 |
| 0x13F4B0 | `lib_ret_stub_13f4b0` | [high/e3_i] new in E3: lone RETS filler after lib_mul_u16_q8_sat_b |
| 0x13F4B2 | `lib_mul_u16_q12_sat` | [high/e3_i] (a*b)/0x1000 saturated (E2 0x13e83a); ported name file put this name on 0x13f496 |
| 0x13F4C6 | `lib_mul_u16_q15_sat` | [high/e3_i] (a*b)>>15 saturated (E2 0x13e84e) |
| 0x13F4EE | `lib_mul_u16_q8_sat16` | [med/os] (a*b)/256 sat |
| 0x13F502 | `lib_mul_u32_u16_sat` | [high/os] u32*u16 sat |
| 0x13F526 | `lib_mul_u16_q14_sat` | [high/os] (a*b)>>14 sat |
| 0x13F54E | `lib_mul_s16_q14_sat` | [high/os] (s*u)/0x4000 sat |
| 0x13F58E | `lib_ret_stub_13e916` | [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns |
| 0x13F590 | `lib_div_u16_q8` | [high/os] ((a<<16)/b)>>8 sat |
| 0x13F5A8 | `lib_div_u32_u16_sat` | [high/os] (r13:r12)/r14 sat |
| 0x13F5C0 | `lib_muldiv_u16_sat` | [high/os] a*b/c sat |
| 0x13F5D2 | `lib_clamp_s16` | [high/os] clamp signed (x,lo,hi) |
| 0x13F5E6 | `lib_clamp_u8` | [high/os] clamp bytes |
| 0x13F602 | `lib_clamp_u16` | [high/os] clamp unsigned words |
| 0x13F616 | `lib_lerp_u16` | [high/os] a+(b-a)*f>>16 |
| 0x13F630 | `lib_limit_u8` | [high/os] min(x,255) |
| 0x13F640 | `lib_ret_stub_13e9c8` | [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns |
| 0x13F642 | `lib_shr_u32_sat16` | [high/os] u32>>n clamp 0xFFFF |
| 0x13F660 | `lib_shl3_s16_sat` | [high/os] x*8 clamp +-0x8000 |

## RAM variables / SFR images

| Address | Name | Description |
| --- | --- | --- |
| 0x0208 | `boot_export_table_data_208` | [high/e3_a1] NOT code: bytes 0x208-0x20D of boot_export_table (slots 0x206/0x20A); E3 Ghidra artefact |
| 0x0210 | `boot_export_table_data_210` | [high/e3_a1] NOT code: bytes 0x210-0x21D of boot_export_table (slots 0x20E-0x21A); E3 Ghidra artefact |
| 0x027A | `kwp_command_table` | [high/e3_a1] flash data (boot): KWP2000 sub-function tables 0x27A-0x369, 6-byte entries {match, flags, len, 0, handler} |
| 0x0308 | `kwp_command_table_data_308` | [high/e3_a1] NOT code: bytes inside the SID 0x27 sub-function table (0x2F8-0x315); E3 Ghidra artefact |
| 0x0310 | `kwp_command_table_data_310` | [high/e3_a1] NOT code: last entry of the SID 0x27 sub-table (catch-all -> 0x135E); E3 Ghidra artefact |
| 0x036A | `kwp_service_dispatch_map` | [high/e3_a1] flash data (boot): 8 x {SID, count, far ptr sub-table} at 0x36A-0x399 |
| 0x039A | `kline_init_state_jmptbl` | [high/e3_a1] flash data (boot): 16 state handler words of kline_init_sm, 0x39A-0x3B9 |
| 0x03BA | `asc0_rx_state_table` | [high/e3_a1] flash data (boot): 7 rx state handler words 0x3BA-0x3C7 |
| 0x03C8 | `asc0_tx_state_table` | [high/e3_a1] flash data (boot): 8 tx state handler words 0x3C8-0x3D7 |
| 0x3D72 | `boot_sec_param_word` | [high/e3_a1] flash data (boot): security parameter word, written once by SID 0x34/0x88 (0x10CA); identical in E2/E3 |
| 0x3D74 | `boot_progrec_table` | [high/e3_a1] flash data (boot): programming-history table 8 x 0x30 bytes 0x3D74-0x3EF3, status byte +0x2D (0x5C used) |
| 0x3EF4 | `boot_crc_stamp` | [high/e3_a1] flash data (boot): {crc 0x3229 (E3), 1, start 0, end 0x36BD} checked by cks_bg_verify_step |
| 0x3F20 | `boot_ecu_id_strings` | [high/e3_a1] flash data (boot): ID strings 0x3F20-0x3FE5 copied by kwp_rdlid_sw_ident 0x9B0 (LID 0x9A/0x9B/0x9C); 0x3F22 is misread as FUN_003f22 in the E3 export |
| 0x3F22 | `data_foix_string` | [high/e3_a2] not code: ASCII 'FOIX    ' ECU-id field (0x3F20) + erased bytes |
| 0x3FE6 | `boot_crc_init_word` | [high/e3_a1] flash data (boot): ASCII 'A0' = 0x3041, init of the boot-block CRC (pointer at 0x110442) |
| 0xB800 | `ccp_seed` | [med/e3_d] 4-byte seed of last GET_SEED (security access) |
| 0xB804 | `ccp_res_avail` | [high/e3_d] CCP resource availability mask (CAL=1, DAQ=2) |
| 0xB805 | `ccp_seed_resource` | [med/e3_d] resource of the pending GET_SEED |
| 0xB806 | `ccp_res_unlocked` | [high/e3_d] CCP unlocked privilege mask |
| 0xB807 | `ccp_session_status` | [high/e3_d] CCP session status (SET_S_STATUS) |
| 0xB808 | `ccp_last_bytes` | [low/e3_d] copy of 0xBF32-0xBF35 after DNLOAD (4 B) |
| 0xB80C | `ccp_daq_sized_mask` | [high/e3_d] bit n = DAQ list n initialised by GET_DAQ_SIZE |
| 0xB80E | `ccp_daq_pending_mask` | [high/e3_d] DAQ lists pending transmission (bit 15-n) |
| 0xB810 | `ccp_daq_ptr` | [high/e3_d] SET_DAQ_PTR cursor: list 0xB810, ODT 0xB811, element 0xB812 |
| 0xBEF4 | `ccp_daq_state` | [high/e3_d] 6 x 8 B DAQ list state {state 0/1/2/3, last ODT, cur ODT, -, prescaler, counter} |
| 0xBF24 | `ccp_slave_id_buf` | [high/e3_d] EXCHANGE_ID slave ID buffer |
| 0xBF48 | `ccp_mta0` | [high/e3_d] CCP MTA0 32-bit address |
| 0xBF4C | `ccp_mta1` | [high/e3_d] CCP MTA1 32-bit address |
| 0xBFEE | `daq_raster_rr_idx` | [low/e3_h] [low/e3_h] round-robin index 0..3 for FD56.2-gated measurement capture in os_task9_4ms (new in E3; outside normal RAM, probably emulator RAM) |
| 0xC001 | `can2_drv_err_cnt` | [high/e3_c] [e3_c] CAN2 driver unexpected-input counter |
| 0xC002 | `can2_if_err_cnt` | [high/e3_c] [e3_c] CAN2 interface unexpected-input counter |
| 0xC003 | `can2_obj_status` | [high/e3_c] [5] per-object status 0 idle/1 rx/2 read/3 tx done/4 tx busy |
| 0xC008 | `can2_svc_err_cnt` | [high/e3_c] [e3_c] CAN2 service demux error counter |
| 0xC009 | `ccp_net_err_cnt` | [high/e3_c] [e3_c] CCP network SM error counter |
| 0xC00A | `ccp_mirror_err_cnt` | [high/e3_c] [e3_c] network mirror error counter |
| 0xC00B | `ccp_session_err_cnt` | [high/e3_c] [e3_c] CCP session SM error counter |
| 0xC010 | `can2_busoff_cnt` | [high/e3_c] [e3_c] CAN2 bus-off event counter (saturating) |
| 0xC012 | `ccp_resume_req` | [high/e3_c] [e3_c] CCP RESUME pending flag (NV copy 0xE642) |
| 0xC013 | `ccp_resume_tries` | [high/e3_c] [e3_c] RESUME restore attempt counter (NV copy 0xE643) |
| 0xC014 | `ccp_page_ofs_lo` | [med/e3_c] [e3_c] low word of the address offset added to CCP memory accesses (always 0) |
| 0xC016 | `ccp_page_ofs_hi` | [med/e3_c] [e3_c] high word of address offset (0 RAM page / 0xF8 flash page) |
| 0xC018 | `ccp_connected` | [high/e3_d] CCP connection state 0/1 |
| 0xC01A | `can2_task_buf` | [high/e3_c] [e3_c] CAN2 task primitive buffer; +2 (0xC01C) ISR event flags 1 tx/2 rx/4 busoff/8 busoff-left |
| 0xC01E | `can2_txdone_mask` | [high/e3_c] [e3_c] pending TX-done object mask |
| 0xC020 | `can2_rx_mask` | [high/e3_c] [e3_c] pending RX object mask |
| 0xC022 | `can2_obj15_arb` | [med/e3_c] [e3_c] arbitration of last frame in object 15 |
| 0xC036 | `can2_drv_state` | [high/e3_c] [e3_c] CAN2 driver state 0/0x20/0x30 |
| 0xC038 | `can2_obj_cfg_mask` | [high/e3_c] [e3_c] configured CAN2 objects (0x1F) |
| 0xC03A | `can2_txq_head` | [high/e3_c] [15] per-object TX queue head pointers |
| 0xC058 | `can2_obj_desc` | [high/e3_c] [15] per-object descriptor pointers (program 0x110902..) |
| 0xC088 | `can2_if_state` | [high/e3_c] [e3_c] CAN2 interface state 0/0x20 |
| 0xC08A | `can2_rx_buf` | [high/e3_c] [e3_c] per-object RX buffer, 10 B stride (len + 8 data) |
| 0xC09E | `ccp_cro_cmd` | [high/e3_c] [e3_c] CRO command code; 0xC09F counter, 0xC0A0..A5 params, 0xC0A6 DLC |
| 0xC0A6 | `ccp_cro_len` | [high/e3_d] CCP CRO length (DLC) |
| 0xC0A8 | `ccp_crm_buf` | [high/e3_c] [e3_c] CRM being built: FF, return code, counter, 5 data; 0xC0B0 send length |
| 0xC0B0 | `ccp_dto_len` | [high/e3_d] CCP DTO length to send (0 = none) |
| 0xC0B2 | `ccp_crm_elem` | [high/e3_c] [e3_c] 16-byte TX element for CRM |
| 0xC0C2 | `ccp_event_elem` | [high/e3_c] [e3_c] 16-byte TX element for DAQ-overload event frame |
| 0xC0D2 | `ccp_daq_pool0` | [high/e3_c] [e3_c] 16x12 B TX element pool, DAQ lists 0-4 |
| 0xC192 | `ccp_daq_pool5` | [high/e3_c] [e3_c] 8x12 B TX element pool, DAQ list 5 |
| 0xC1F2 | `ccp_daq_pool6` | [high/e3_c] [e3_c] 1x12 B TX element pool, DAQ list 6 |
| 0xC20E | `ccp_mirror_state` | [med/e3_c] [e3_c] network mirror state |
| 0xC210 | `ccp_session_state` | [high/e3_c] [e3_c] CCP session state 0/0x20/0x30 |
| 0xC212 | `ccp_net_state` | [high/e3_c] [e3_c] CCP network state 0/0x20/0x30 |
| 0xE000 | `cksum_req_crc` | [med/diag_comm_boot] checksum RoutineControl: expected CRC-16 (word), compared by kwp_checksum_routine |
| 0xE004 | `cksum_req_start` | [med/diag_comm_boot] checksum RoutineControl: start far-pointer of range |
| 0xE007 | `immo_ref_runtime` | [med/b15] runtime copy of immo reference const (cal 0x3008); gate in state machine |
| 0xE008 | `cksum_req_end` | [med/diag_comm_boot] checksum RoutineControl: end address (len = end-start+1) |
| 0xE009 | `start_feature_e009` | [low/b20] start-time feature byte set to cal 0x300A (23) or 0 by 128632 |
| 0xE00A | `pump_timer` | [med/sensors_idle_ac] fuel pump run timer |
| 0xE00B | `ign_firstsync_crank_timer` | [med/b22] [med/ignition] crank-advance/exit timer seeded from cal 0xb31 vs coolant at first sync |
| 0xE00C | `crank_e00c_flag` | [low/b22] [low/crank_isr] restart/aux flag seeded from cal 0xbab, gates out_p85_disable_logic |
| 0xE00D | `cond_e00d_state` | [low/b23] state/flag byte for FD24.4 condition; set to cal0x0C2D |
| 0xE00F | `ign_altin_e00f` | [low/b23] alt-map ch12 condition hold byte; init cal0x0D1A |
| 0xE010 | `idle_ac_ramp_timer` | [med/b25] A/C idle-up ramp interval counter (reload cal 0x1277) |
| 0xE011 | `idle_decel_ramp_timer` | [med/b25] decel idle-up ramp interval counter (reload cal 0x12C9) |
| 0xE012 | `cksum_req_sig` | [med/diag_comm_boot] checksum RoutineControl: 'MT' signature (0x4D 0x54), also CRC init word |
| 0xE013 | `lam_heater1_diag_cnt` | [low/b27] upstream-heater resistance diag debounce latch (DTC 0x29) |
| 0xE014 | `boot_ram_routine_entry` | [high/b01] entry point of tester-downloaded RAM routine (jumped to by 0x13E8) |
| 0xE015 | `mil_lamp_cnt_a` | [final/zz_resolved] lamp request counter A (init cal 0x1732) |
| 0xE016 | `mil_lamp_cnt_b` | [final/zz_resolved] lamp request counter B (init cal 0x1732) |
| 0xE017 | `dtc_heal_timer` | [med/b28] fault-heal delay timer (reload cal 0x17c9) |
| 0xE019 | `aux_mode_flag` | [low/b31] [low/out] aux-mode sub-step flag/timer |
| 0xE01A | `gauge_batt_init_flag` | [low/b33] flag: battery filter initialised (from cal 0x1d32) |
| 0xE01B | `gauge_level_hold_flag` | [low/b33] flag gating level up/down counting (from cal 0x1d34) |
| 0xE01C | `batt_filt_init_mode` | [low/b35] slow battery filter init/instant select (seeded cal 0x228A on FD1E.14) |
| 0xE020 | `ac_fan_timer` | [med/sensors_idle_ac] fan stage-3 hold (cal 0x29A) |
| 0xE021 | `fuel_cut_inhibit_timer` | [med/fuel] after-start overrun cut inhibit |
| 0xE022 | `idle_step_var22` | [low/b24] [low/sensors_idle_ac] idle state byte (init from cal 0x913C) |
| 0xE023 | `idle_step_var23` | [low/b24] [low/sensors_idle_ac] idle state byte (init from cal 0x9140) |
| 0xE024 | `idle_hold_cnt` | [low/b25] idle hold counter seeded from cal 0x124B |
| 0xE025 | `lam_adapt_cond_timer0` | [med/e3_g] fuel-system test-1 persistence timer (preset cal 0x18C4); 0 => fault id 0x24 |
| 0xE026 | `lam_adapt_cond_timer1` | [med/e3_g] fuel-system test-2 persistence timer (preset cal 0x18C5); 0 => fault |
| 0xE027 | `lam_adapt_cond_timer2` | [med/e3_g] fuel-system test-3 persistence timer (preset cal 0x18C6); 0 => fault |
| 0xE028 | `lam_adapt_eval_timer` | [med/e3_g] fuel-system evaluation time (preset cal 0x18C4); 0 => evaluation finished (FD3C.1) |
| 0xE029 | `aux_mode_timer` | [low/b31] [low/out] aux-mode timer (0x137A48) |
| 0xE02A | `gauge_immo_ok_flag` | [low/b33] flag used in FD4A.4 (immo/enable) gating (from cal 0x1d33) |
| 0xE02B | `fuel_film_rpm_gate_state` | [low/b34] wall-film RPM-gate latch byte (set from cal 0x2036 on crank) |
| 0xE02C | `fuel_film_crank_window` | [med/b34] wall-film crank-window counter (curve over CLT) |
| 0xE02D | `vss_fault_hold` | [med/b35] VSS fault hold countdown after timeout (reload cal 0x22CB) |
| 0xE02E | `vss_aux_timer1` | [low/b36] aux-speed state timer (reload cal 0x2355) |
| 0xE02F | `vss_aux_timer2` | [low/b36] aux-speed state timer (reload cal 0x2356) |
| 0xE030 | `ac_init_byte` | [low/b14] [low/sensors_idle_ac] set to cal 0x28f (=0x1d) on A/C module init/reset |
| 0xE032 | `ac_request_delay` | [med/sensors_idle_ac] A/C request delay (cal 0x295) |
| 0xE033 | `fan_on_delay_timer` | [med/b19] fan low/high switch on/off delay timer (64ms group) |
| 0xE034 | `knk_adapt_delay` | [med/ignition] adaptive decay delay per cylinder [4] |
| 0xE038 | `lam_o2_up_diag_hi` | [low/b27] upstream O2 high-range diag debounce latch |
| 0xE039 | `lam_o2_up_diag_lo` | [low/b27] upstream O2 low-range diag debounce latch |
| 0xE03A | `lam_o2_down_diag` | [low/b27] downstream O2 range diag debounce latch |
| 0xE03B | `diag_catmon_delay` | [low/b28] catalyst-monitor settle/delay counter (cal 0x17e3/0x17e4) |
| 0xE03C | `diag_mon_e_flag0` | [low/b30] monitor-E flag/preset (from cal 0x1b22) |
| 0xE03D | `diag_mon_e_flag1` | [low/b30] monitor-E flag/preset (from cal 0x1b23) |
| 0xE03F | `inj_seq_phase` | [low/b31] [low/inj] sequencing phase value copied from E1E2 |
| 0xE040 | `lamp_fault_debounce` | [low/b32] debounce counter (reloaded to 8) for warning-lamp fault sources 10/11 |
| 0xE041 | `fuel_film_tipin_timer` | [med/b34] big-tip-in hold counter (cal 0x200E init) |
| 0xE042 | `lam_cl_hold_timer_a` | [low/b14] [low/fuel] lambda closed-loop condition hold timer (reload cal 0x2a0/0x29e) |
| 0xE043 | `lam_cl_hold_timer_b` | [low/b14] [low/fuel] lambda closed-loop condition hold timer (reload cal 0x2a1/0x29f) |
| 0xE044 | `dtc_reaction_timer` | [med/b21] [med/diag] limp-code 0x24 debounce timer (reload cal 0x9E1) |
| 0xE045 | `fuel_cut_entry_delay` | [high/b22] [high/fuel] overrun-cut entry delay counter (cal 0xb58/0xb59) |
| 0xE047 | `idle_dashpot_timer` | [med/b25] idle dashpot/hold timer seeded from cal 0x1248/0x1249/0x124A |
| 0xE048 | `idle_hold_timer` | [low/b25] idle hold timer seeded from cal 0x124C |
| 0xE049 | `vss_present_timer` | [med/b35] vehicle-speed-present hold timer (reload cal 0x22D5) |
| 0xE04A | `vss_aux_var_fault_timer` | [low/b36] variation-fault debounce timer (reload cal 0x2358) |
| 0xE04B | `lam_adapt_enable_dly` | [low/b14] [low/fuel] closed-loop adaptation enable delay counter, reload cal 0x2c8 (=0) |
| 0xE04C | `lam_purge_relearn_timer` | [med/b19] purge re-learn timer (4.096s group) |
| 0xE04D | `lam_purge_learn_min_timer` | [med/b19] purge learn minimum-time timer |
| 0xE04E | `lam_purge_learn_max_timer` | [med/b19] purge learn maximum-time timer |
| 0xE04F | `lam_purge_holdoff_timer` | [med/b19] purge learn hold-off timer |
| 0xE050 | `fuel_coldstart_timer` | [med/b22] [med/fuel] cold-start rev-limit/flood timer from cal 0xb5c vs coolant-at-start |
| 0xE051 | `idle_flag_e051` | [low/b25] idle flag byte cleared with PI terms |
| 0xE052 | `lam_cl_armed_flag` | [low/b26] closed-loop armed flag used by lam_controller |
| 0xE053 | `lam_heater_time_inc_flag` | [low/b27] guard so lam_heater_time increments once per enable |
| 0xE054 | `diag_warmup_latch` | [med/b29] warm-up/trip latch counter, inits to cal 0x1977 (0x1345F6) |
| 0xE055 | `fan_afterrun_window` | [med/b19] fan after-run monitor window timer (16.4s group) |
| 0xE056 | `fan_afterrun_timer` | [med/b19] fan after-run run timer (16.4s group) |
| 0xE057 | `afterrun_poweroff_timer` | [med/b21] [med/os] after-run power-off countdown (reload cal 0x9E3) |
| 0xE058 | `pwr_run_delay` | [low/b21] [med/os] power-state run entry delay/flag (init cal 0x9E2) |
| 0xE059 | `pwr_shutdown_hold` | [low/b21] [low/os] shutdown hold threshold used by pwr_state_machine |
| 0xE05A | `fan_switchon_startup_timer` | [med/b19] fan idle-up startup timer (16ms group, ~1s) |
| 0xE05B | `inst_speedstate` | [low/b23] instrument speed-state byte; set to cal0x0C2B |
| 0xE05C | `ign_altin_debounce_c` | [low/b23] alt-map ch12 debounce byte; init cal0x0D1B |
| 0xE05D | `ign_altin_debounce_a` | [low/b23] alt-map ch12 debounce byte; init cal0x0D12 |
| 0xE05E | `ign_altin_debounce_b` | [low/b23] alt-map ch12 debounce byte; init cal0x0D13 |
| 0xE060 | `knk_recovery_delay` | [med/ignition] recovery delay per cylinder [4] |
| 0xE064 | `load_adapt_state` | [low/b21] [low/fuel] load/baro adaptation state, cleared on run-state reset |
| 0xE065 | `crank_state_flag` | [low/b22] [low/crank_isr] state-machine flag seeded from cal 0xba9 |
| 0xE067 | `diag_catmon_inhibit` | [low/b28] catalyst-monitor inhibit flag |
| 0xE069 | `vss_aux_sample_timer` | [low/b36] aux-speed sample reload counter (0x1f) |
| 0xE06A | `fuel_fullload_crank_inhibit` | [med/b22] [med/fuel] full-load detect RPM-floor inhibit flag after crank exit (seeded cal 0xba4) |
| 0xE06B | `knk_diag_acc` | [low/b25] per-cylinder knock sensor-diagnosis accumulator base [4] (0xE06B..0xE06E), init cal 0x1547 |
| 0xE06D | `knk_diag_dbnc_d` | [low/b26] knock diagnostic DTC debounce flag |
| 0xE06E | `knk_diag_dbnc_e` | [low/b26] knock diagnostic noise DTC debounce flag |
| 0xE06F | `lam_fullload_delay_timer` | [med/b27] full-load open-loop delay counter (curve 0x15DE) |
| 0xE070 | `lam_rear_init_flag` | [low/b26] downstream-trim one-shot init flag |
| 0xE072 | `diag_mon_c_opt0` | [low/b30] monitor-C option byte (from cal 0x1990/0x1991 by FD74.3) |
| 0xE073 | `diag_mon_c_opt1` | [low/b30] monitor-C option byte (from cal 0x1992/0x1993 by FD74.3) |
| 0xE074 | `fuel_warmup_alt_timer` | [med/b34] warm-up alternate-curve delay counter (cal 0x2087) |
| 0xE075 | `fuel_warmup_alt_hold` | [med/b34] warm-up alternate-curve hold counter (cal 0x2088) |
| 0xE076 | `ac_torque` | [med/sensors_idle_ac] compressor torque/load estimate (clamped 15..255) |
| 0xE077 | `ac_cut_block_cool` | [med/e3_c] [e3_c] A/C cut-off byte (E2 FD10.11): coolant/RPM/load block |
| 0xE078 | `ac_cut_rpm_hi` | [med/e3_c] [e3_c] A/C cut-off byte (E2 FD10.12): RPM > cal 0x06D |
| 0xE079 | `ac_cut_torque_hi` | [med/e3_c] [e3_c] A/C cut-off byte (E2 FD10.13): high compressor torque |
| 0xE07A | `ac_cut_e07a` | [low/e3_c] [e3_c] A/C cut-off byte (E2 FD10.14) |
| 0xE07B | `ac_cut_any` | [med/e3_c] [e3_c] A/C compressor cut, any condition (E2 FD10.15) |
| 0xE07C | `ac_cut_noengage_blk` | [med/e3_c] [e3_c] A/C no-engage block (E2 FD12.0) |
| 0xE07D | `ac_cut_noengage_rpm` | [med/e3_c] [e3_c] no engagement above cal 0x074 (E2 FD12.1) |
| 0xE07E | `ac_cut_rpm_delay` | [med/e3_c] [e3_c] RPM > cal 0x075 after delay (E2 FD12.2) |
| 0xE07F | `ac_cut_accel` | [med/e3_c] [e3_c] acceleration cut (E2 FD12.3) |
| 0xE080 | `ac_cut_press_lo` | [med/e3_c] [e3_c] low-pressure cut (E2 FD12.4) |
| 0xE081 | `ac_cut_press_hi` | [med/e3_c] [e3_c] high-pressure cut (E2 FD12.5) |
| 0xE082 | `ac_cut_e082` | [low/e3_c] [e3_c] A/C cut byte (E2 FD12.6) |
| 0xE083 | `ac_cut_e083` | [low/e3_c] [e3_c] A/C cut byte (E2 FD12.7) |
| 0xE084 | `ac_cut_rpm_lo` | [med/e3_c] [e3_c] RPM < cal 0x088 (E2 FD12.8) |
| 0xE085 | `ac_clutch_delay` | [med/e3_c] [e3_c] clutch pre-engage delay timer (E2 0xE079) |
| 0xE086 | `ac_clutch_state_e3` | [med/e3_c] [e3_c] clutch state 0..3 (E2 0xE07A) |
| 0xE087 | `ac_req_input` | [med/e3_c] [e3_c] A/C request input (E2 FD12.9) |
| 0xE088 | `ac_req_permitted` | [med/e3_c] [e3_c] A/C request permitted (E2 FD12.10) |
| 0xE089 | `ac_on_flag` | [med/e3_c] [e3_c] A/C on, mirrored to FD68.15 (E2 FD12.11) |
| 0xE08A | `ac_flag_e08a` | [low/e3_c] [e3_c] A/C status (E2 FD12.12) |
| 0xE08B | `ac_fan_low_req` | [med/e3_c] [e3_c] fan low request -> FD10.3 (E2 FD12.13) |
| 0xE08C | `ac_fan_high_req` | [med/e3_c] [e3_c] fan high request -> FD10.4 (E2 FD12.14) |
| 0xE08D | `ac_flag_e08d` | [low/e3_c] [e3_c] A/C status (E2 FD12.15) |
| 0xE08E | `ac_flag_e08e` | [low/e3_c] [e3_c] A/C status (E2 FD14.0) |
| 0xE08F | `ac_flag_e08f` | [low/e3_c] [e3_c] A/C status (E2 FD14.1) |
| 0xE092 | `ac_flag_e092` | [low/e3_c] [e3_c] A/C status (E2 FD14.2) |
| 0xE093 | `ac_fan_stage` | [high/sensors_idle_ac] fan stage 0..3 from A/C pressure |
| 0xE094 | `lam_adapt_add` | [med/fuel] additive adaptive in use, 128 neutral |
| 0xE095 | `lam_adapt_mul` | [med/fuel] multiplicative adaptive in use, 128 neutral |
| 0xE096 | `lam_adapt_add_fast` | [med/b14] [med/fuel] working/fast additive adaptive (-> E07E) |
| 0xE097 | `lam_adapt_mul_fast` | [med/b14] [med/fuel] working/fast multiplicative adaptive (-> E07F) |
| 0xE098 | `lam_adapt_band_idx` | [med/b14] [med/fuel] current load band index 0..4 (from load E428 hi byte) |
| 0xE099 | `lam_adapt_band_center` | [med/b14] [med/fuel] 5-byte per-band learned center = mean of hi/lo cells |
| 0xE09E | `lam_adapt_settle_cnt` | [med/b14] [med/fuel] per-band settle/confirm counter, reload cal 0x2a5 |
| 0xE09F | `kwp_status_block` | [med/b16] 17-byte measurement/fault status block E089..E099 built by 123f24 for ReadDataByLocalId default LID |
| 0xE0B0 | `kwp_tbl_idx` | [high/b16] scratch index into KWP service/record/routine dispatch tables |
| 0xE0B1 | `kwp_ddli_e1_count` | [med/b16] number of entries currently defined for DynamicallyDefineLocalId identifier 0xE1 |
| 0xE0B2 | `kwp_ddli_e1_id` | [med/b16] defined-identifier marker, set 0xE1 when dynamic LID 0xE1 active, 0 when cleared |
| 0xE0B3 | `kwp_status_immo_byte` | [low/b16] packed immo/engine status byte (from e299, immo_disabled_authorize) in RDLI default block |
| 0xE0B4 | `obd_pid04_load` | [high/b17] Mode01 PID 0x04 calculated engine load byte (0-255) |
| 0xE0B6 | `diag_resp_cont_state` | [high/b18] OBD multi-message response continuation state (0=idle, 1..0x10 resume index) |
| 0xE0B8 | `obd_pid01_byte_d` | [high/e3_d] Mode 01 PID 01 byte D (readiness incomplete bits) |
| 0xE0B9 | `diag_option_status0` | [high/b19] diag option-status byte 0 (cal 0x340 + phase-source bit6) |
| 0xE0BA | `diag_option_status1` | [high/b19] diag option-status byte 1 (cal 0x342 + no-cam bit3) |
| 0xE0BB | `crank_phase_event_cnt` | [high/b19] settle/measure event countdown (per 180deg) |
| 0xE0BC | `crank_phase_retry_pl` | [med/b19] part-load retry counter |
| 0xE0BD | `crank_phase_retry_idle` | [med/b19] idle retry counter |
| 0xE0BE | `crank_phase_ref_adv` | [med/b19] reference spark-advance snapshot |
| 0xE0BF | `crank_phase_ref_map` | [med/b19] reference MAP/load snapshot |
| 0xE0C0 | `crank_phase_ref_pw` | [med/b19] reference injection PW high-byte snapshot |
| 0xE0C1 | `crank_phase_ref_rpm32` | [med/b19] reference RPM/32 snapshot |
| 0xE0C2 | `crank_phase_cyl_adv` | [low/b19] advance of current cylinder during test |
| 0xE0C3 | `crank_phase_inj_base` | [med/b19] injection-angle base offset (teeth) |
| 0xE0C4 | `crank_phase_inj_ramp` | [high/b19] injection-angle phase-flip ramp accumulator (teeth, to 60) |
| 0xE0C5 | `crank_phase_test_flags_a` | [high/e3_e] phase-test byte flags (E2 FD18.3-.A): .7 conditions met, .6 part-load steady, .5 general enable, .4 window running, .3-.0 snapshot of FD6E.D/FD68.F/FD6E.A/FD6C.D |
| 0xE0C6 | `crank_phase_test_flags_b` | [high/e3_e] phase-test byte flags (E2 FD18.B-.F, FD1A.0/.1): .7 snapshot FD6C.C, .6 snapshot closed loop, .5 snapshot part-load mode, .4 stall/resync event, .3 part-load test mode, .2 idle test mode, .0 result split flag |
| 0xE0C8 | `fan_state` | [high/sensors_idle_ac] cooling fan state machine |
| 0xE0CA | `lam_purge_factor` | [med/fuel] purge vapour fuel factor, 255 = none |
| 0xE0CB | `lam_purge_pair_split` | [med/b20] 1/(1+E0B2/256) pair split factor (Q8) |
| 0xE0CC | `lam_purge_learn_remainder` | [med/b19] learn-step amount cut off by the clamp |
| 0xE0CD | `lam_purge_timer_copy0` | [low/b19] frozen copy of a purge timer |
| 0xE0CE | `lam_purge_timer_copy1` | [low/b19] frozen copy of a purge timer |
| 0xE0CF | `lam_purge_timer_copy2` | [low/b19] frozen copy of a purge timer |
| 0xE0D0 | `lam_purge_flags` | [high/e3_e] purge byte flags (E2 FD1A.E/.F, FD1C.0-.4): .7 not FD48.1 and not FD26.A, .6 part-load purge mode, .5 no-learning purge mode, .4 idle purge mode, .3 learning done, .2 fixed (no-correction) mode, .1 engine running (PWM frequency) |
| 0xE0D1 | `lam_purge_factor_raw` | [med/b19] purge fuel-correction factor (0xFF = none) |
| 0xE0D2 | `lam_purge_flow_scaled` | [med/b19] purge flow used as learn divisor |
| 0xE0D3 | `lam_purge_ramp_target` | [low/b19] valve-ramp target (<<8) |
| 0xE0D4 | `lam_purge_open_delay` | [med/b19] purge valve open-delay timer (cal 0x372) |
| 0xE0D5 | `lam_purge_pwm_freq` | [med/b19] purge PWM frequency selector |
| 0xE0D6 | `pwm0_settle_cnt` | [low/b20] PWM ch0 settle/hold-off counter after a frequency change |
| 0xE0D7 | `fuel_ve` | [high/fuel] VE map output (0x086F/0x0923) |
| 0xE0D8 | `ign_base_adv` | [high/ignition] base advance incl. coolant/after-start, 0.375 deg/bit, deg = 0.375*raw-23 |
| 0xE0D9 | `immo_lamp_blink_timer` | [high/immo_full] down-counter (reload 0x1F) for immo telltale blink in immo_lamp_driver |
| 0xE0DA | `dtc_scan_phase` | [med/b21] [med/diag] fault-reaction scan phase (0,7,0xE,0x16) |
| 0xE0DB | `dtc_scan_idx` | [med/b21] [med/diag] fault-reaction scan record index |
| 0xE0DC | `ign_transient_base` | [low/b21] [low/ignition] transient base offset (source of E0C5/E0CC) |
| 0xE0DD | `ign_transient_dtc_delay` | [low/b21] [low/ignition] DTC 0x26 re-arm delay counter (reload cal 0x0B2E) |
| 0xE0DE | `ign_transient_offset_out` | [med/b21] [med/ignition] transient advance offset output (source of signed E35A) |
| 0xE0DF | `ign_transient_load` | [med/b21] [med/ignition] latched transient/torque-reserve load byte |
| 0xE0E0 | `ign_transient_hold_cnt` | [low/b21] [low/ignition] transient hold-down counter (reload cal 0x0B2F) |
| 0xE0E1 | `ign_antijerk_gain` | [med/b21] [med/ignition] anti-jerk gain byte from curve 0x0AFD over E0C6 |
| 0xE0E2 | `ign_antijerk_fault_cnt` | [med/b21] [med/ignition] consecutive over-threshold sample count (vs cal 0x0B2C) |
| 0xE0E3 | `ign_adv_offset_target` | [low/ignition] target for E350 from map 0x09E6 |
| 0xE0E4 | `fuel_corr_e352_byte` | [low/b21] [low/fuel] current E352 correction target byte (map 0x0A3A) |
| 0xE0E5 | `ign_transient_base_latched` | [low/b21] [low/ignition] latched transient base added to E0C6 for E0C5 |
| 0xE0E6 | `ign_cyl_idx` | [med/ignition] current cylinder index (firing order) |
| 0xE0E7 | `fuel_fullload_thresh` | [med/fuel] full-load MAP threshold |
| 0xE0E8 | `crank_run_inhibit_code` | [med/b22] [med/crank_isr] engine-enable reason code (0x33 block / 0xf0 immo-deny / 0xcc run) |
| 0xE0E9 | `extmod_status_flags` | [low/b22] [low/out] serial-module status byte; bit0x40 = data valid |
| 0xE0EB | `kwp_status_defaults` | [low/b16] default/substitute status bytes E0D2..E0DF copied into kwp_status_block when fault not latched |
| 0xE102 | `extmod_timer` | [low/b22] [low/out] serial-module timer, preset cal 0xc28, decremented by extmod_timer_decrement |
| 0xE104 | `extmod_duty` | [low/b22] [low/out] serial-module duty/position output from extmod_duty_calc |
| 0xE105 | `extmod_duty2` | [low/b22] [low/out] serial-module secondary duty/position (also copied to F689) |
| 0xE10A | `net_immo_byte1` | [low/b23] network/immo frame byte (from F69A) |
| 0xE10B | `net_immo_byte2` | [low/b23] network/immo frame byte (from F69B) |
| 0xE10C | `immo_auth_marker` | [low/b23] authorization/handshake nibble marker (0x0F=ok,0xF0=reset) |
| 0xE10D | `tmr_e0f4` | [low/b23] 100 ms down-counter byte |
| 0xE10E | `os_shutdown_flags` | [low/b23] shutdown-sequencer flag byte (.1) |
| 0xE10F | `inst_dist_hold` | [low/b23] distance-calc hold counter (cal0x0D11) |
| 0xE110 | `ign_altin_cnt_hi` | [low/b23] alt-map ch12 high-level edge count |
| 0xE111 | `ign_altin_cnt_lo` | [low/b23] alt-map ch12 low-level edge count |
| 0xE112 | `ign_altin_edge_a` | [low/b23] alt-map ch12 transient edge counter |
| 0xE113 | `ign_altin_edge_b` | [low/b23] alt-map ch12 transient edge counter |
| 0xE114 | `ign_adv_cyl` | [high/crank_isr] per-cylinder final advance [4], 0.375 deg/bit |
| 0xE119 | `ign_adv_next` | [high/ignition] final advance of next cylinder (OBD PID 0x0E) |
| 0xE11A | `ign_adv_delta_hist` | [low/ignition] E101..E106 history of (E0BF+E350>>8-E100) for torque model |
| 0xE120 | `ign_state_e107` | [low/b23] ignition state byte cleared at crank init |
| 0xE121 | `ign_blend_e108` | [low/b23] ignition transition-blend state (with E0FF) |
| 0xE122 | `ign_evt_timer` | [low/b23] ignition event down-counter (per 180 deg) |
| 0xE123 | `ign_antijerk_corr` | [med/ignition] anti-jerk spark correction (signed, mode 1) |
| 0xE124 | `ign_idle_speed_corr` | [med/ignition] idle-speed spark correction (signed, mode 2) |
| 0xE125 | `ign_antijerk_rpm_err` | [low/b23] signed (E43E-E386)/8 interim for anti-jerk table index |
| 0xE126 | `ign_retard_evt_fd20_6` | [low/ignition] event retard (FD20.6) decaying |
| 0xE127 | `ign_retard_evt_fd20_4` | [low/ignition] event retard (FD20.4) 80 raw decaying |
| 0xE128 | `ign_retard_evt_fd1e_f` | [low/ignition] one-shot retard (FD1E.F) decaying |
| 0xE129 | `ign_retard_closed_throttle` | [low/ignition] closed-throttle ramp retard |
| 0xE12A | `ign_retard_e282` | [low/ignition] retard when E282 in window |
| 0xE131 | `idle_step_home_cnt` | [med/b24] [med/sensors_idle_ac] stepper home/calibration step down-counter (reload cal 0x913B) |
| 0xE132 | `idle_step_delay` | [med/b24] [med/sensors_idle_ac] stepper step-delay counter (reload cal 0x9139) |
| 0xE133 | `idle_step_timer` | [low/b24] [low/sensors_idle_ac] stepper 16ms timer (reload 0x3E) |
| 0xE135 | `idle_offidle_ramp_cnt` | [low/b24] [low/sensors_idle_ac] off-idle air ramp step counter |
| 0xE137 | `idle_ac_air_cnt` | [low/b24] [low/sensors_idle_ac] A/C-compressor air ramp counter |
| 0xE138 | `idle_ac_air_cnt2` | [low/b24] [low/sensors_idle_ac] A/C-compressor air ramp sub-counter |
| 0xE139 | `idle_ac_air_add` | [low/b24] [low/sensors_idle_ac] A/C-compressor air add (ramped) |
| 0xE13A | `idle_cl_air_pos` | [med/b25] idle closed-loop air position accumulator (cmp cal 0x1253/0x1254) |
| 0xE13B | `idle_air_default_load` | [med/b25] 2x inverse-baro load used by idle_air_default_calc |
| 0xE13C | `idle_cmd_fallback_idx` | [med/b25] rpm-derived index into fallback idle-air curve 0x27B8 |
| 0xE13D | `idle_target` | [high/sensors_idle_ac] target idle rpm/16 |
| 0xE13E | `idle_target_rpm32` | [high/sensors_idle_ac] target idle rpm/32 |
| 0xE13F | `idle_target_base` | [high/sensors_idle_ac] coolant-based base target (curve 0x127B) |
| 0xE140 | `ign_idle_adv` | [med/ignition] idle/closed-throttle advance (mode 2) |
| 0xE141 | `idle_up_ac` | [med/b25] A/C idle-up ramp value (toward cal 0x1275, step 0x1278) |
| 0xE142 | `idle_target_decay` | [med/b25] idle-target decay term from 0x13738A |
| 0xE143 | `idle_up_decel` | [med/b25] deceleration idle-up ramp value (toward cal 0x12CB, step 0x12CA) |
| 0xE144 | `knk_retard_limp` | [med/b25] limp applied retard = max of adaptive E7F4..E7F7 |
| 0xE145 | `knk_retard_applied` | [high/ignition] applied knock retard per cylinder [4] |
| 0xE149 | `knk_oct_fast_factor` | [med/e3_f] [4] per-cylinder 0x80 - fast knock retard (knock adaptation input, written by knk_retard_control when cal 0x0137.5) |
| 0xE14D | `knk_cyl` | [high/ignition] cylinder being evaluated |
| 0xE14E | `knk_settle_count` | [med/b25] knock settle/skip counter (loaded to 4 while disabled, forces background=signal) |
| 0xE14F | `knk_load_transient` | [med/b25] knock load-transient magnitude = /load_map_pred - E428>>8/ |
| 0xE150 | `knk_signal` | [high/ignition] normalised knock integrator per cylinder [4] |
| 0xE154 | `knk_detect_count` | [med/b25] knock detection-enabled consecutive-segment counter |
| 0xE159 | `knk_gain_snapshot` | [low/b25] per-cylinder gain snapshot [4] to detect knk_cyl_gain change |
| 0xE15D | `knk_retard_fast` | [high/ignition] fast knock retard per cylinder [4], max 30 |
| 0xE161 | `knk_count` | [med/ignition] knock event count per cylinder [4] (max 4) |
| 0xE165 | `knk_limit_mask` | [high/ignition] cylinders that hit retard limit -> fixed cal 0x34F retard |
| 0xE166 | `knk_freq_trim` | [med/ignition] result of (disabled) frequency search |
| 0xE167 | `knk_fs_code` | [med/b25] knock freq self-search current band-pass code candidate |
| 0xE168 | `knk_fs_code_best` | [med/b25] knock freq self-search best band-pass code |
| 0xE169 | `knk_fs_dwell_timer` | [med/b25] knock freq self-search dwell/settle timer |
| 0xE16A | `knk_gain_cyl` | [med/b25] per-cylinder knock chip gain code [4] (-> F725) |
| 0xE16E | `knk_noise_ref` | [med/b26] knock noise reference (curve 0x154A + gain adj) |
| 0xE16F | `knk_diag_ok_cnt` | [med/b26] knock sensor diagnostic ok counter |
| 0xE170 | `knk_oct_cyl_factor` | [med/e3_f] [4] per-cylinder learned knock factor, 0x80 = neutral; adaptive retard = 0x100 - (E170+E174) |
| 0xE174 | `knk_oct_global_factor` | [med/e3_f] global knock factor 0x80 = neutral, from E686 and map 0x13B1 |
| 0xE175 | `knk_oct_cyl_mean` | [high/e3_f] mean of E170[0..3] |
| 0xE176 | `knk_oct_cyl_state` | [med/e3_f] [4] per-cylinder step state 0 restore/1 mild/2 strong/3 recover/4 none |
| 0xE17A | `knk_oct_cyl_cell` | [med/e3_f] [4] last load cell per cylinder |
| 0xE17E | `lam_factor_hi_prev` | [med/b27] high byte of lam_factor captured at last O2 switch |
| 0xE17F | `lam_cl_delay` | [med/b26] closed-loop entry delay counter (seeded cal 0x1556/0x1557) |
| 0xE180 | `lam_cl_delay2` | [low/b26] secondary closed-loop delay counter |
| 0xE181 | `lam_ol_target` | [med/fuel] open-loop lambda target (128 = 1) |
| 0xE182 | `lam_mean_rate` | [med/b26] mean-factor PT1 filter rate (from cal 0x1562) |
| 0xE183 | `lam_pjump` | [high/fuel] proportional jump |
| 0xE184 | `lam_overrun_lean_cnt` | [med/b27] count of O2-lean samples during overrun cut |
| 0xE185 | `lam_flag_e15a` | [low/b26] closed-loop misc flag cleared at cl_start |
| 0xE186 | `lam_forced_dir` | [med/b26] forced-excursion direction/state (0x10/0x20) |
| 0xE187 | `lam_rear_target` | [med/b26] downstream O2 target (map 0x160E over load/RPM) |
| 0xE188 | `lam_o2_down` | [med/fuel] second O2 byte (A/D F98E) |
| 0xE189 | `lam_o2_up` | [high/fuel] upstream O2 byte (A/D F98A) |
| 0xE18A | `lam_o2_up_diag` | [med/q_io] upstream O2 (0xE40E high byte) used for range diagnostics / DTC 0x10 |
| 0xE18B | `lam_heater_time` | [med/fuel] heater-on time |
| 0xE18C | `lam_heater1_duty_cnt` | [med/b27] upstream-heater soft-start/PWM duty counter |
| 0xE18D | `lam_heater2_duty_cnt` | [low/b27] downstream-heater soft-start/PWM duty counter |
| 0xE18E | `load_air_charge` | [low/fuel] throttle-model air charge byte |
| 0xE18F | `load_map_pred` | [med/fuel] predicted (transient) MAP byte |
| 0xE190 | `ign_tipin_retard` | [med/ignition] load-transient retard |
| 0xE191 | `fuel_vacuum_corr` | [low/fuel] fuel reduction proportional to (baro - E164) |
| 0xE192 | `load_pred_curve_out` | [med/b27] output of pred-curve 0x16E7 (indexed by vacuum), scales air mass to pred MAP |
| 0xE193 | `ign_altmode_dbnc` | [low/b26] alt-mode output debounce counter (reload 3) |
| 0xE194 | `eng_speed_rpm32` | [high/b23] engine speed RPM/32 (mode/idle comparisons) |
| 0xE195 | `crank_rpm_axis` | [high/b27] RPM axis index for equidistant maps = 2*E169-0x32 clamp 0..255 |
| 0xE196 | `ign_crank_adv` | [high/ignition] cranking advance |
| 0xE197 | `idle_rpm_error` | [med/b25] signed idle speed error (actual vs target), rpm/32 |
| 0xE198 | `crank_sync_var1` | [low/b27] crank sync working byte, cleared by crank_sync_reset 0x132594 |
| 0xE199 | `diag_act_class` | [med/b28] actuator-test class bitmask (1/2/4/8/0x10) selecting output group |
| 0xE19A | `diag_act_channel` | [med/b28] actuator-test output channel index 0..0x0B |
| 0xE19B | `diag_act_timer` | [med/b28] actuator-test on/off half-cycle countdown (reload from descriptor) |
| 0xE19C | `diag_act_cycles` | [med/b28] actuator-test remaining cycle count |
| 0xE19D | `dtc_mon_prio_0` | [med/b28] monitor slot 0 priority (from cal 0x17cd) |
| 0xE19E | `dtc_mon_prio_1` | [med/b28] monitor slot 1 priority (from cal 0x17ca) |
| 0xE19F | `dtc_mon_prio_2` | [med/b28] monitor slot 2 priority (from cal 0x17cc) |
| 0xE1A0 | `dtc_mon_prio_3` | [med/b28] monitor slot 3 priority (from cal 0x17cb) |
| 0xE1A1 | `dtc_mon_mask_0` | [med/b28] monitor slot 0 bit mask (=1) |
| 0xE1A2 | `dtc_mon_mask_1` | [med/b28] monitor slot 1 bit mask (=2) |
| 0xE1A3 | `dtc_mon_mask_2` | [med/b28] monitor slot 2 bit mask (=4) |
| 0xE1A4 | `dtc_mon_mask_3` | [med/b28] monitor slot 3 bit mask (=8) |
| 0xE1A5 | `dtc_mil_bits` | [low/b28] monitor MIL/result bitfield (from FD74) |
| 0xE1A6 | `dtc_fault_pending` | [med/b28] monitor pending-fault bitfield (4 slots) |
| 0xE1A7 | `dtc_fault_confirmed` | [med/b28] monitor confirmed-fault bitfield (4 slots) |
| 0xE1A8 | `dtc_fault_aux` | [low/b28] monitor auxiliary-condition bitfield (4 slots) |
| 0xE1A9 | `dtc_obd_bits` | [low/b28] monitor OBD-feature bitfield (from cal 0x33b, =0 here) |
| 0xE1AA | `diag_catmon_threshold` | [low/b28] catalyst-monitor pass/fail threshold (result -> e68b) |
| 0xE1AB | `diag_catmon_timer` | [med/b28] catalyst-monitor measurement/step timer |
| 0xE1AC | `diag_catmon_cycle` | [med/b28] catalyst-monitor cycle/step index |
| 0xE1AD | `diag_catmon_ref_sample` | [low/b28] catalyst-monitor reference sample (copy of e18d) |
| 0xE1AE | `diag_catmon_setpoint` | [low/b28] catalyst-monitor commanded lambda setpoint (interp) |
| 0xE1AF | `diag_catmon_level` | [low/b28] catalyst-monitor computed level (result -> e708) |
| 0xE1B7 | `diag_catmon_entry_count` | [low/b28] catalyst-monitor entry/attempt counter (saturating) |
| 0xE1B8 | `diag_model_load` | [med/b29] modeled load/air-charge byte, clamped 0..255 (from 0x133E1E) |
| 0xE1B9 | `diag_model_exh_base` | [low/b29] exhaust-model base term from vss curve, byte (0x133FB0) |
| 0xE1BA | `diag_model_exh_corr` | [low/b29] exhaust-model load correction term, byte (0x133FB0) |
| 0xE1BB | `diag_model_exh_delta` | [low/b29] exhaust-model map output minus base, byte (0x133FB0) |
| 0xE1BC | `diag_sensor_debounce_ctr1` | [high/b29] sensor-fault debounce counter 1 (0x134156) |
| 0xE1BD | `diag_sensor_debounce_ctr2` | [high/b29] sensor-fault debounce counter 2 (0x134156) |
| 0xE1BE | `diag_sensor_debounce_ctr3` | [high/b29] sensor-fault debounce counter 3 (0x134156) |
| 0xE1BF | `diag_sensor_debounce_ctr4` | [high/b29] sensor-fault debounce counter 4 (0x134156) |
| 0xE1C0 | `diag_sensor_debounce_ctr5` | [high/b29] sensor-fault debounce counter 5 (0x134156) |
| 0xE1C1 | `diag_sensor_debounce_ctr6` | [high/b29] sensor-fault debounce counter 6 (0x134156) |
| 0xE1C2 | `diag_latch_ctr_slow` | [med/b29] slow-release latch counter (0x134382) |
| 0xE1C3 | `diag_latch_ctr_fast` | [med/b29] fast-release latch counter (0x134382) |
| 0xE1C4 | `dtc_occurrence_ctr` | [med/b29] per-fault occurrence/aging counter array (30 bytes, 0x13462E) |
| 0xE1E2 | `dtc_readout_count` | [med/b29] count of distinct DTCs found during KWP readout |
| 0xE1E3 | `dtc_pending_read_idx` | [high/e3_g] E3 new: read index for dtc_pending_read_list |
| 0xE1E4 | `dtc_pending_read_cnt` | [high/e3_g] E3 new: count snapshot for dtc_pending_read_list |
| 0xE1E5 | `ign_altmode_load_mult` | [low/b21] [low/ignition] q7 multiplier applied to alt-mode load map (map 0x0AAC) |
| 0xE1E6 | `diag_mon_a_timer` | [med/b30] monitor-A countdown timer, init from cal 0x1982, dec in 1353f6 |
| 0xE1E7 | `diag_mon_a_last_rpm32` | [med/b30] latched RPM/32 at last steady point |
| 0xE1E8 | `diag_mon_a_last_aircharge` | [med/b30] latched air charge at last steady point |
| 0xE1EA | `diag_mon_a_state` | [med/b30] monitor-A state (0/0x10/0x20) |
| 0xE1EC | `lam_adapt_add_work` | [med/b30] working copy of additive lambda adaptation (from lam_adapt_add_nv) |
| 0xE1ED | `lam_adapt_mul_work` | [med/b30] working copy of multiplicative lambda adaptation (from lam_adapt_mul_nv) |
| 0xE1EE | `lam_adapt_state` | [med/b30] lambda-adapt monitor state (0/0x10/0x40) |
| 0xE1F0 | `diag_m06_val_a` | [low/b18] Mode06 test value (reported with -0x80 bias as signed) |
| 0xE1F1 | `diag_m06_val_min` | [low/b18] Mode06 test min limit (reported with -0x80 bias) |
| 0xE1F2 | `diag_m06_val_max` | [low/b18] Mode06 test max limit (reported with -0x80 bias) |
| 0xE1F3 | `diag_mon_c_period` | [med/e3_g] monitor-C mean upstream O2 switch period (E4DE/E4E0)>>1, 8 ms ticks/2 |
| 0xE1F4 | `diag_mon_c_period_limit` | [med/e3_g] monitor-C period limit = curve cal 0x18EA over E2EE |
| 0xE1F5 | `diag_mon_c_ctr0` | [low/b30] monitor-C counter |
| 0xE1F6 | `diag_mon_c_ctr1` | [low/b30] monitor-C counter |
| 0xE1F7 | `diag_mon_c_activation_count` | [low/b30] monitor-C activation count (sat-inc), vs cal 0x1998 |
| 0xE1F8 | `diag_mon_c_latch` | [low/b30] monitor-C latched value from e18d |
| 0xE1FA | `diag_mon_c_state` | [med/b30] monitor-C state (0/0x10/0x20/0x30) |
| 0xE1FC | `diag_mon_d_idx_hi` | [low/b30] index derived from e43a (RPM word) - high byte |
| 0xE1FD | `diag_mon_d_idx_q8` | [low/b30] fractional index derived from e43a (q8) |
| 0xE1FE | `diag_mon_d_state` | [med/b30] monitor-D (misfire) state (0/0x10/0x20/0x40) |
| 0xE200 | `diag_mon_d_enable_flag` | [low/b30] monitor-D enable/preset flag (from cal 0x19db) |
| 0xE204 | `diag_mon_d_decrement` | [low/b30] monitor-D decrement amount applied to e4ba/e4b8 |
| 0xE205 | `diag_misfire_count_cyl1` | [med/b30] monitor-D per-cylinder counter 1 |
| 0xE206 | `diag_misfire_count_cyl2` | [med/b30] monitor-D per-cylinder counter 2 |
| 0xE207 | `diag_misfire_count_cyl3` | [med/b30] monitor-D per-cylinder counter 3 |
| 0xE208 | `diag_misfire_count_cyl4` | [med/b30] monitor-D per-cylinder counter 4 |
| 0xE20A | `fuel_corr_e352_hold` | [low/b21] [low/fuel] held E0CB target when FD44.7 (fuel_corr_e352) |
| 0xE20B | `diag_mon_e_index` | [low/b30] monitor-E index from e484 scaled by cal 0x1b25 |
| 0xE20C | `diag_mon_e_state` | [med/b30] monitor-E state (0x10..0x50) |
| 0xE20E | `inj_seq_substate` | [low/b31] [low/inj] 0x136C20 sub-state 0/1/2 |
| 0xE20F | `inj_seq_cyl_ctr` | [low/b31] [low/inj] cylinder counter mod 6 (0x136AD2) |
| 0xE210 | `inj_seq_param` | [low/b31] [low/inj] selected param = cal 0x1B3E/0x1B3F |
| 0xE211 | `sens_coolant_at_start` | [med/b31] [med/fuel] coolant temp latched at engine start (byte) |
| 0xE212 | `ign_cyl_trim` | [med/ignition] per-cylinder trim (disabled) |
| 0xE213 | `ign_afterstart_weight` | [med/ignition] 255 after start decaying; blends 0x0680 vs 0x0722 corrections |
| 0xE214 | `fuel_fullload_blend` | [med/fuel] blend part/full-load enrichment |
| 0xE216 | `fuel_start_class` | [med/b31] [med/fuel] start classification code 0x10..0x60 (0x136F84) |
| 0xE218 | `fuel_start_time_div16` | [med/b31] [med/fuel] time-since-start = E4E2>>4, clamp 0xFF |
| 0xE219 | `fuel_start_time_div32` | [med/b31] [med/fuel] time-since-start = E4E2>>5, clamp 0xFF |
| 0xE21A | `fuel_afterstart_idle_spark_wt` | [med/b31] [med/fuel] decaying after-start idle-spark weight (x in 0x1372E0) |
| 0xE21B | `fuel_afterstart_w_subctr` | [low/b31] [low/fuel] 4-step sub-counter for E1E5 decay |
| 0xE21C | `fuel_fullload_blend_up_ctr` | [low/b31] [low/fuel] 4-step up sub-counter for E1E6 blend |
| 0xE21D | `fuel_fullload_blend_dn_ctr` | [low/b31] [low/fuel] 4-step down sub-counter for E1E6 blend |
| 0xE21E | `fuel_afterstart_idle_air_wt` | [med/b31] [med/fuel] decaying after-start idle-air weight (x in 0x137110) |
| 0xE21F | `idle_up_e1f1` | [low/b25] idle target max-input term (identity unresolved) |
| 0xE220 | `ign_idle_adv_sub` | [low/b25] term subtracted in closed-throttle ignition advance |
| 0xE221 | `cool_timer2` | [low/b31] [low/out] cool_output_ramp_sm timer 2 |
| 0xE222 | `cool_timer3` | [low/b31] [low/out] cool_output_ramp_sm timer 3 |
| 0xE223 | `cool_target` | [low/b31] [low/out] cool_output_ramp_sm target = coolant curve 0x1CB8 |
| 0xE224 | `cool_ramp_tick` | [low/b31] [low/out] cool_output_ramp_sm ramp tick (reload cal 0x1CC1) |
| 0xE225 | `pwr_cycle_counter` | [med/e3_h] [med/e3_h] counter bumped once per power cycle by restart_counter_init via diag_event_counter_bump(0), decremented by restart_fuel_manage_slow (E2 0xE1F7) |
| 0xE226 | `pwr_hold_refcount` | [high/b19] ECU power-hold reference count read by pwr_state_machine |
| 0xE227 | `fuel_restart_factor_out` | [med/b31] [med/fuel] restart fuel factor output (0x13799C) |
| 0xE228 | `restart_fuel_tick` | [low/b31] [low/fuel] restart counter tick (0x137976) |
| 0xE229 | `restart_fuel_value` | [med/b31] [med/fuel] restart enrichment value (0..0xFF) |
| 0xE22A | `ign_retard_fd70` | [low/b31] [low/ign] aux-mode spark retard term = curve 0x1CF4[load] when FD70.11 |
| 0xE22B | `nvm_save_pending_delay` | [med/b32] NV-write-pending hold-off counter; reloaded from cal 0x1CFD, FD70.7 cleared at 0 |
| 0xE22C | `lamp_fault_active_code` | [med/b32] currently-active warning-lamp fault code (0xFF = none) |
| 0xE22D | `lamp_fault_scan_idx` | [med/b32] warning-lamp fault-source scan index (1..5,10,11) being polled |
| 0xE22E | `dtc_latched_code` | [med/b32] last latched DTC display code (from code table 0x11119D) |
| 0xE22F | `dtc_status_array` | [med/b32] per-fault latch/status state, 30 bytes (cleared by dtc_status_array_clear) |
| 0xE24D | `dtc_oneshot_flags` | [med/b32] 4-byte one-shot latch flags for special faults (E21F/E220/E221/E222) in dtc_scan_and_latch |
| 0xE251 | `ign_iat_corr` | [med/ignition] IAT spark correction applied |
| 0xE252 | `sens_iat` | [med/sensors_idle_ac] intake air temp, degC ~ 0.625*raw-40 |
| 0xE253 | `sens_coolant` | [med/sensors_idle_ac] coolant temp, degC ~ 0.625*raw-40 |
| 0xE254 | `sens_coolant_raw_conv` | [high/sensors_idle_ac] unfiltered coolant (same scale) |
| 0xE255 | `sens_iat_conv` | [med/q_kwp_app] intake-air-temp processed byte (OBD PID0x0F temp conv source, A-40C) |
| 0xE256 | `ign_iat_corr_raw` | [med/ignition] EQ1D 0x1CFE(IAT)-128 |
| 0xE257 | `crank_e229_state` | [low/b33] byte cleared during crank stall/sync init; role unidentified |
| 0xE25A | `diag_debounce_idx8` | [med/b33] round-robin index for 0x138ed4 timer-block tick |
| 0xE25B | `gauge_warn_level` | [low/b33] thermal-warning level 0..3 produced by 0x138f5a |
| 0xE25C | `idle_up_e22e` | [low/b25] idle target max-input term (identity unresolved) |
| 0xE25D | `gauge_iat_peak` | [low/b33] IAT copy with peak-hold, input to thermal-warning model |
| 0xE25E | `gauge_threshold` | [low/b33] interp threshold (table 0x1d25) for integrator comparison |
| 0xE25F | `gauge_iat_index` | [low/b33] heating index from IAT ((IAT-0x18)*4 clamp 0..255) |
| 0xE260 | `gauge_rpm_index` | [low/b33] heating index from 0xE169 ((v*3-0x3c) clamp 0..255) |
| 0xE261 | `gauge_level_factor` | [low/b33] per-level factor (cal 0x1d35/36/37 = 10/20/30) |
| 0xE262 | `inj_prime_pw` | [med/fuel] priming pulse |
| 0xE263 | `inj_prime_const_1d4c` | [low/b34] constant mirror of cal 0x1D4C written in inj_calc_prime |
| 0xE264 | `inj_eoi_angle` | [med/fuel] end-of-injection angle, 3 deg CA units |
| 0xE265 | `inj_eoi_blend` | [med/fuel] blend between EOI curves |
| 0xE266 | `inj_angle_early0` | [med/b34] per-cyl early-injection start angle, cyl0 (stride 2) |
| 0xE267 | `inj_angle_start0` | [med/b34] per-cyl injection start angle, cyl0 (stride 2) |
| 0xE26E | `inj_resume_cyl` | [med/b34] overrun-resume cylinder index being re-enabled |
| 0xE26F | `inj_resume_timer` | [med/b34] overrun-resume step countdown (curve 0x1DCE) |
| 0xE270 | `inj_load_cap0` | [med/b34] captured predicted load E164, FDC2.0 cylinder |
| 0xE271 | `inj_load_cap1` | [med/b34] captured predicted load E164, FDC2.1 cylinder |
| 0xE272 | `inj_load_cap2` | [med/b34] captured predicted load E164, FDC2.2 cylinder |
| 0xE273 | `inj_load_cap3` | [med/b34] captured predicted load E164, FDC2.3 cylinder |
| 0xE274 | `inj_src_ptr_early0` | [med/b34] per-cyl early-pulse source RAM pointer, cyl0 (stride 4) |
| 0xE276 | `inj_src_ptr_main0` | [med/b34] per-cyl main-pulse source RAM pointer, cyl0 (stride 4) |
| 0xE284 | `inj_start_event_cnt` | [med/b34] start-phase event countdown (curve 0x1DD8 over CLT) |
| 0xE285 | `inj_start_delay_cnt` | [med/b34] start-phase per-cylinder enable delay counter (cal 0x1DE1) |
| 0xE286 | `fuel_film_mass_factor` | [med/fuel] film mass factor |
| 0xE287 | `fuel_film_rate` | [med/fuel] film time constant |
| 0xE288 | `fuel_film_gain` | [low/fuel] film gain |
| 0xE289 | `fuel_film_rate_lo` | [low/b34] wall-film rate, lower coolant-band interp value |
| 0xE28A | `fuel_film_rate_hi` | [low/b34] wall-film rate, upper coolant-band interp value |
| 0xE28B | `fuel_film_mass_lo` | [low/b34] wall-film mass factor, lower coolant-band interp value |
| 0xE28C | `fuel_film_mass_hi` | [low/b34] wall-film mass factor, upper coolant-band interp value |
| 0xE28D | `fuel_film_as_counter` | [low/b34] after-start wall-film enrichment outer counter (cal 0x2010) |
| 0xE28E | `fuel_trans_progress` | [med/b34] transient/after-start progress byte = E55A/cal 0x2016 (0..255) |
| 0xE28F | `fuel_film_tipin_add` | [med/b34] wall-film tip-in extra gain (curve 0x1FFD over CLT) |
| 0xE290 | `fuel_enrich` | [med/fuel] total enrichment, 32 = neutral |
| 0xE291 | `fuel_density_corr` | [med/fuel] density correction curve 0x222E(E2C6) |
| 0xE292 | `fuel_afterstart_timer` | [med/fuel] decay step timer |
| 0xE293 | `fuel_warmup` | [med/fuel] warm-up enrichment curve value |
| 0xE294 | `fuel_warmup_load` | [med/b34] warm-up load trim, row of map 0x2089 (RPM x E26B) |
| 0xE295 | `fuel_warmup_load_wt` | [med/b34] warm-up load-trim weight (curve 0x213D over CLT) |
| 0xE296 | `fuel_enrich_part` | [med/fuel] after-start + warm-up enrichment |
| 0xE297 | `fuel_enrich_full` | [med/fuel] full-load enrichment |
| 0xE298 | `fuel_alt_offset` | [med/fuel] altitude offset cal 0x227A * E7F8 / 256 |
| 0xE299 | `load_map_rel` | [med/b34] MAP relative to baro = E26C + E7F8 (255 = ambient) |
| 0xE29A | `sens_map` | [high/sensors_idle_ac] MAP raw/4 filtered (engine load) |
| 0xE29B | `sens_tps` | [high/sensors_idle_ac] TPS 0..255 (0x80 on fault) |
| 0xE29C | `sens_tps_rel` | [med/sensors_idle_ac] TPS minus learned closed position |
| 0xE29D | `sens_map_obd` | [med/q_kwp_app] MAP byte used by RDLI blocks and OBD PID0x0B (diag_pid_load_conv source) |
| 0xE29E | `sens_tps_raw4` | [high/sensors_idle_ac] TPS raw/4 |
| 0xE29F | `load_map_cranking_ref` | [med/b35] MAP snapshot captured when FD4E.7 first set |
| 0xE2A0 | `tps_step` | [med/b35] TPS change magnitude (/new-old/ per read) |
| 0xE2A1 | `load_map_from_tps` | [low/b35] MAP estimate from TPS table 0x223A when MAP sensor substituted |
| 0xE2A2 | `tps_map_diff_cnt` | [med/b35] TPS-vs-MAP plausibility timer/counter (saturating, limit 0x2247) |
| 0xE2A3 | `tps_learn_cnt1` | [med/b35] TPS closed-learn debounce counter 1 (reload cal 0x2257) |
| 0xE2A4 | `tps_learn_cnt2` | [med/b35] TPS closed-learn debounce counter 2 (reload cal 0x2258) |
| 0xE2A5 | `tps_init_cnt` | [med/b35] TPS closed-position init sample counter (0..7) |
| 0xE2A6 | `baro_learn_delay` | [med/b35] idle baro-learn arming delay countdown (init cal 0x2270) |
| 0xE2A7 | `map_plaus_ref` | [med/b35] stored MAP reference (E26F snapshot) for plausibility ramp |
| 0xE2A8 | `map_plaus_diff` | [med/b35] MAP plausibility difference (E279 - E26F, floored) |
| 0xE2A9 | `map_plaus_ramp_timer` | [low/b35] elapsed timer indexing MAP-plaus curve 0x227D, reset at cal 0x2286; also advanced by coolant-warm |
| 0xE2AA | `map_plaus_fault_cnt` | [med/b35] MAP standstill-plausibility fault counter (DTC 9, limit 0x224D) |
| 0xE2AB | `fuel_batt_corr` | [med/b34] scaled battery index for cranking/priming battery curves |
| 0xE2AC | `inj_deadtime_batt` | [high/fuel] curve 0x2297(battery) |
| 0xE2AD | `idle_up_e27f` | [low/b25] idle target max-input term (identity unresolved) |
| 0xE2AE | `batt_volt_norm` | [low/b35] battery voltage normalised (sens_batt_volt-0x4000, q12 sat) |
| 0xE2AF | `vss_speed` | [med/sensors_idle_ac] vehicle speed km/h |
| 0xE2B0 | `vss_nv_ratio` | [high/sensors_idle_ac] engine speed / vehicle speed ratio (gear indicator), 0xFF invalid; NOT A/C pressure |
| 0xE2B1 | `trans_gear_index` | [low/b23] gear/ratio index used to pick anti-jerk and idle coeffs (from E282) |
| 0xE2B2 | `vss_speed_raw` | [med/sensors_idle_ac] unfiltered speed from VSS period |
| 0xE2B3 | `vss_timeout_cnt` | [med/b35] VSS no-pulse timeout counter (limit cal 0x22C2) |
| 0xE2B4 | `vss_sample_cnt` | [med/b35] VSS speed averaging window counter (2-sample) |
| 0xE2B5 | `vss_plaus_cnt_a` | [med/b35] VSS plausibility counter A (DTC 8, limit cal 0x22C9) |
| 0xE2B6 | `vss_plaus_cnt_b` | [med/b35] VSS plausibility counter B (DTC 8, limit cal 0x22CA) |
| 0xE2B7 | `vss_nv_ratio_held` | [med/b35] validated/held N/V gear ratio for debounce |
| 0xE2B8 | `vss_gear_debounce` | [med/b35] gear-detect debounce countdown (reload cal 0x22D7) |
| 0xE2B9 | `vss_edge_cnt` | [med/b35] VSS pulse-presence debounce counter (P2.6) |
| 0xE2BA | `vss_pulse_prev` | [med/b35] previous vss_pulse_cnt (F6F9) for edge detection |
| 0xE2BB | `vss_nv_ratio_inst` | [low/b35] instantaneous RPMx8/network-speed ratio (network path) |
| 0xE2BC | `vss_nv_ratio_z1` | [low/b35] N/V ratio history z-1 (network path) |
| 0xE2BD | `vss_nv_ratio_z2` | [low/b35] N/V ratio history z-2 (network path) |
| 0xE2BE | `ign_altmode_timer` | [med/ignition] timer of dormant alt spark/fuel map switch (not knock) |
| 0xE2BF | `vss_aux_ratio_min` | [med/b36] min observed aux ratio over the window (init 0xff) |
| 0xE2C0 | `vss_aux_ratio_max` | [med/b36] max observed aux ratio over the window |
| 0xE2C1 | `vss_aux_ratio` | [med/b36] aux-freq / vehicle-speed ratio byte (plausibility) |
| 0xE2C2 | `vss_aux_chan_idx` | [med/b36] channel index being tested during detection (0/1/2) |
| 0xE2C3 | `vss_aux_settle_cnt` | [med/b36] settle sample counter before plausibility runs |
| 0xE2C4 | `vss_aux_match_cnt` | [med/b36] count of in-window samples for channel lock |
| 0xE2C5 | `vss_aux_chan_active` | [med/b36] currently armed capture channel (0xff = none) |
| 0xE2C6 | `vss_aux_flags` | [high/e3_i] new in E3: aux-speed status byte. .0 channel locked (E2 FD52.3), .1 aux armed (FD52.2), .2 scan request (FD52.1), .3 candidate (FD52.0), .4 mirror FDD6.3, .5 mirror .6 (E2 FD50.14), .6 channel CC (E2 FDD6.3), .7 mirror FDD6.2 |
| 0xE2C7 | `vss_aux_ring_rd_idx` | [med/b36] read index into the aux-speed capture ring (working copy of F6F7) |
| 0xE2C8 | `immo_integrity_flags` | [med/b36] immo integrity/tamper flags: bit1 mismatch, bit0 learned-ok |
| 0xE2C9 | `immo_alt_tick_prescale` | [med/b37] [med/immo] alt-immo 10-count prescaler gating timer E61B/E61D ageing |
| 0xE2CA | `in_debounce_cnt` | [med/b37] [med/sens] 3-count debounce counter for in_debounce_p29 (P2.9) |
| 0xE2CC | `ac_clutch_state_diag` | [med/b14] [med/sensors_idle_ac] clutch state x 0x10 (diagnostic mirror of E07A) |
| 0xE2CF | `obd_pid04_baro_arg` | [med/b17] ~load_baro_inv, interpolation x-input used by obd_calc_pid04_load |
| 0xE2D0 | `crank_phase_map_comp` | [low/b19] part-load MAP+baro compensation (debug, no reader) |
| 0xE2D1 | `lam_purge_state_lo` | [med/b19] copy of purge-state low byte (read by 0x126B1A) |
| 0xE2D2 | `ign_rpm_zoom_axis` | [med/ignition] sat(2*E16A) input of 0x0680/0x06D1 |
| 0xE2D3 | `ign_load_norm_axis` | [med/ignition] E26C/(255-E7F8) input of 0x0680/0x06D1 |
| 0xE2D4 | `ign_antijerk_gain_up` | [med/b21] [med/ignition] up integrator gain (interp output in 0x129500) |
| 0xE2D5 | `ign_antijerk_gain_dn` | [med/b21] [med/ignition] down integrator gain (interp output in 0x12958E) |
| 0xE2D6 | `fuel_cut_state` | [high/b22] [high/fuel] published overrun-cut state 0/0x10/0x20/0x30 |
| 0xE2D7 | `ign_state_e2a7` | [low/b23] ignition state byte cleared at crank init |
| 0xE2D9 | `ign_antijerk_filt_coef` | [low/b23] anti-jerk lerp coefficient from crank_t180*coef>>5 |
| 0xE2DC | `idle_step_diag` | [med/b24] [med/sensors_idle_ac] stepper diagnostic/status code (0x20..0x70, immo codes 0x30-0x42) |
| 0xE2DD | `idle_rpm_hi_idx` | [low/b24] [low/sensors_idle_ac] (E169*3-0x5A) clamped, used as table index in feed-forward |
| 0xE2DE | `idle_offidle_idx` | [low/b24] [low/sensors_idle_ac] off-idle table index (from FUN_12DE3E) |
| 0xE2DF | `idle_rpm_err_idx` | [low/b24] [low/sensors_idle_ac] rpm-error index for start-air tables ((E169-target)*2) |
| 0xE2E0 | `idle_target_floor_dbg` | [low/b25] selected idle-target minimum floor (debug copy from idle_target_rpm) |
| 0xE2E1 | `idle_target_batt_dbg` | [low/b25] battery idle-up term cal 0x12C7 - E685 (debug copy) |
| 0xE2E2 | `knk_load_at_event` | [low/b26] load byte captured at knock event |
| 0xE2E3 | `knk_window_start` | [high/ignition] window start, deg |
| 0xE2E4 | `knk_window_len` | [high/ignition] window length, deg |
| 0xE2E5 | `knk_chip_freq_dbg` | [med/b25] shadow copy of chip band-pass code F724 (reporting) |
| 0xE2E6 | `knk_chip_channel_dbg` | [med/b25] shadow copy of chip channel F723 (reporting) |
| 0xE2E7 | `knk_chip_gain_dbg` | [med/b25] shadow copy of chip gain code F725 (reporting) |
| 0xE2E8 | `knk_chip_int_tc_dbg` | [med/b25] shadow copy of chip integrator TC F726 (reporting) |
| 0xE2E9 | `lam_int_step` | [high/fuel] integral step |
| 0xE2EA | `lam_state_disp` | [med/b26] lambda state display/status code |
| 0xE2EB | `lam_ctrl_disp` | [med/b26] lambda controller mode display/status code |
| 0xE2EC | `load_vacuum` | [med/b27] manifold vacuum byte = (full-scale - pred MAP)/cal 0x16E6 |
| 0xE2ED | `diag_catmon_state_pub` | [med/b28] published catalyst-monitor progress (copy of e482; 0x20 while 0x21) |
| 0xE2EE | `diag_mon_c_load_idx` | [med/e3_g] monitor-C load index = 2*hi(E4B4) (sat) |
| 0xE2EF | `coolant_at_start_rescaled` | [med/b31] [med/fuel] E1E3 rescaled (2*E1E3-0x40 clamp) axis for start curves |
| 0xE2F0 | `aux_mode_code` | [low/b31] [low/out] published aux-mode state code |
| 0xE2F3 | `fuel_dbg_crank_rpm_idx` | [low/b34] cranking-fuel RPM axis byte (RPM-64)/4 (debug mirror) |
| 0xE2F4 | `inj_dbg_resume_step` | [low/b34] overrun-resume step value (debug mirror of E241 reload) |
| 0xE2F5 | `inj_dbg_pair_split_map` | [low/b34] pair-split MAP axis value = sens_map + baro term (debug) |
| 0xE2F6 | `fuel_charge_temp` | [med/fuel] charge temperature estimate |
| 0xE2F7 | `fuel_dbg_fullload_clt_idx` | [low/b34] full-load enrichment CLT axis 2*CLT-0x40 (debug mirror) |
| 0xE2F8 | `load_tps_map_idx` | [low/b35] index into TPS->MAP table 0x223A (E42C / cal 0x2243, clamped 0xFF) |
| 0xE2F9 | `vss_gear_idx` | [med/b35] gear/step index 0..5 from N/V ratio table 0x22DE |
| 0xE2FA | `ign_altmode_load` | [med/b35] alt-map load = sens_map/(255-baro_inv) |
| 0xE2FB | `vss_aux_speed_index` | [med/b36] byte axis index derived from vehicle speed (vss*3-30, clamped) |
| 0xE2FC | `ac_pressure` | [high/sensors_idle_ac] A/C pressure = (raw*64-2359)/172 ~ (V-0.18)*76.1; 0 when not read/fault confirmed |
| 0xE2FE | `ac_pressure_half` | [high/sensors_idle_ac] E2CC/2 |
| 0xE302 | `ac_pressure_raw64` | [high/sensors_idle_ac] ch10 raw*64 |
| 0xE304 | `lam_adapt_state_2` | [med/b14] [med/fuel] lambda adaptation state machine 0..3 |
| 0xE306 | `runtime_sec_in_min` | [med/b15] [med/diag] seconds counter 0..59 feeding runtime_minutes |
| 0xE308 | `kwp_ddli_e1_def` | [med/b16] DynamicallyDefineLocalId 0xE1 definition array, 12 x {addr word @e2d8+4i, len word @e2da+4i} |
| 0xE338 | `kwp_ddli_e1_mode_mask` | [med/b16] per-entry bitmask for DDLI 0xE1: 1=memory-address item, 0=literal/local item |
| 0xE33A | `diag_perf_state` | [low/b18] Mode09 INFOTYPE06 in-use performance accessor state (reset to 0) |
| 0xE33C | `diag_perf_counter` | [low/b18] Mode09 INFOTYPE06 performance counter word (snapshot of tp_crc_acc2) |
| 0xE33D | `diag_perf_counter_hi` | [low/b18] Mode09 INFOTYPE06 performance counter high byte |
| 0xE33E | `crank_phase_acc_ref` | [high/b19] reference crank-accel sample latched at window start |
| 0xE340 | `crank_phase_sum` | [high/b19] signed accumulated per-180deg crank accel over the two windows |
| 0xE342 | `crank_phase_test_state` | [high/b19] phase-test state machine 0x10..0x90 |
| 0xE344 | `fan_idle_load` | [med/sensors_idle_ac] idle air add for fan load |
| 0xE346 | `lam_purge_idle_air` | [med/b19] purge air feed-forward for idle controller |
| 0xE348 | `lam_purge_flow_req` | [med/b19] requested purge flow from map 0x2582 |
| 0xE34A | `lam_purge_duty` | [low/fuel] purge valve duty |
| 0xE34C | `lam_purge_flow` | [med/b19] current purge flow |
| 0xE34E | `lam_purge_ramp` | [med/b19] valve-opening ramp value |
| 0xE350 | `lam_purge_conc` | [low/fuel] learned vapour concentration |
| 0xE352 | `lam_purge_ramp_step` | [low/b19] valve-ramp step size |
| 0xE354 | `lam_purge_state` | [high/b19] canister-purge state machine 0x10..0x40 |
| 0xE356 | `lam_purge_lam_ref` | [med/b19] lambda-factor reference for vapour learning |
| 0xE358 | `lam_purge_pwm_scale` | [low/b19] purge PWM scale word (from cal 0x26F6/0x26F8) |
| 0xE35A | `crank_accel_a` | [med/b20] filtered channel-A crank angular accel (signed); read by torque model 135C52/1365E6 |
| 0xE35C | `crank_accel_a_t20` | [low/b20] channel-A accel intermediate, teeth 20/50/80/110 |
| 0xE35E | `crank_accel_a_t15` | [low/b20] channel-A accel intermediate, teeth 15/45/75/105 |
| 0xE360 | `crank_accel_a_tmp1` | [low/b20] channel-A accel temp (cleared on reset) |
| 0xE362 | `crank_accel_a_tmp2` | [low/b20] channel-A accel temp (cleared on reset) |
| 0xE364 | `crank_accel_a_scaled1` | [low/b20] channel-A accel scaled by speed/load (gain 0: dormant) |
| 0xE366 | `crank_accel_a_scaled2` | [low/b20] channel-A accel scaled, 2nd (gain 0: dormant) |
| 0xE368 | `crank_accel_a_pairdiff` | [low/b20] channel-A per-cylinder-pair accel difference, learn input |
| 0xE36A | `crank_accel_180` | [high/b19] per-180deg crank acceleration sample (from 0x1280FA) |
| 0xE36C | `crank_accel_b_seg` | [low/b20] channel-B accel intermediate from seg30 hist |
| 0xE36E | `crank_accel_b_prev_be` | [low/b20] previous segment sample F9BE (channel B) |
| 0xE370 | `crank_accel_b_prev_c0` | [low/b20] previous segment sample F9C0 (channel B) |
| 0xE372 | `crank_accel_b_odd` | [low/b20] channel-B accel for odd cylinder segment |
| 0xE374 | `crank_accel_b_even` | [low/b20] channel-B accel for even cylinder segment |
| 0xE376 | `crank_accel_b_term2` | [low/b20] channel-B second accel term (zero in this cal) |
| 0xE378 | `crank_accel_b_sum` | [low/b20] E33A + E346 channel-B accel sum |
| 0xE37A | `crank_output_enable_state` | [high/b21] [high/crank_isr] CAPCOM output-enable sequencer state 0..6 |
| 0xE37C | `immo_comm_state` | [med/immo_full] immo communication state (1 handshake, 2 compare) |
| 0xE37E | `pwr_state` | [high/b21] [med/os] ECU power/key state (0 init,1 run,2 power-down,3 shutdown) |
| 0xE380 | `ign_adv_offset_filt` | [low/ignition] filtered advance offset (high byte added) |
| 0xE382 | `fuel_corr_e352` | [low/fuel] ramped base-fuel correction |
| 0xE384 | `ign_antijerk_corr_2` | [med/b21] [med/ignition] anti-jerk/dashpot transient spark correction (E0C8*256+3*E356+E358) |
| 0xE386 | `ign_antijerk_integ_up_val` | [med/b21] [med/ignition] anti-jerk up integrator |
| 0xE388 | `ign_antijerk_integ_dn_val` | [med/b21] [med/ignition] anti-jerk down integrator |
| 0xE38A | `ign_transient_delta` | [med/b21] [med/ignition] signed transient delta from E0C5 |
| 0xE38C | `crank_run_state` | [med/b22] [med/crank_isr] run enable FSM: 0 stopped, 0x10 start, 0x20 run, 0x30 run-confirmed |
| 0xE38E | `dtc2_selftest_timer_a` | [med/b22] [med/dtc] self-test up/down debounce timer (cyl seg 0/2) -> FD22.12 |
| 0xE390 | `dtc2_selftest_timer_b` | [med/b22] [med/dtc] self-test up/down debounce timer (cyl seg 1/3) -> FD22.13 |
| 0xE392 | `eng_off_delay_cnt` | [med/b23] key-off shutdown countdown counter (0x12B014) |
| 0xE394 | `adc_conv_scratch` | [low/b34] ADC descriptor-conversion scratch word |
| 0xE396 | `adc_conv_result` | [low/b34] ADC descriptor-conversion result word (hi byte = value) |
| 0xE39A | `out_fuel_injtime_acc_lo` | [med/b23] low word of 32-bit injector on-time accumulator A -> F6FC pulse |
| 0xE39C | `out_fuel_injtime_acc_hi` | [med/b23] high word of 32-bit injector on-time accumulator A |
| 0xE39E | `inst_fuel_rate_filt` | [low/b23] lerp-filtered instantaneous fuel rate (weight cal0x0D0F) |
| 0xE3A0 | `inst_fuel_rate` | [low/b23] instantaneous fuel rate = inj_pw_max*E438 scaled by cal0x0D10 |
| 0xE3A2 | `out_fuel_injtime_acc2_lo` | [med/b23] low word of 32-bit injector on-time accumulator B -> F68D |
| 0xE3A4 | `out_fuel_injtime_acc2_hi` | [med/b23] high word of 32-bit injector on-time accumulator B |
| 0xE3A6 | `inst_dist_prev` | [low/b23] previous distance count F8BA for delta |
| 0xE3A8 | `out_dash_gauge_period` | [low/b08] engine-derived dash gauge period loaded into CC28 |
| 0xE3AA | `out_dash_gauge_high` | [low/b08] engine-derived dash gauge high-time loaded into CC28 |
| 0xE3AC | `out_dash_pwm_period` | [med/b23] CC28 dashboard gauge PWM period (reused existing name) |
| 0xE3AE | `out_dash_pwm_high` | [med/b23] CC28 dashboard gauge PWM high time (reused existing name) |
| 0xE3B0 | `ign_adv_sum` | [high/ignition] advance before per-cylinder knock retard (word) |
| 0xE3B2 | `ign_mode` | [high/ignition] 0 crank, 1 run, 2 closed-throttle/idle spark control |
| 0xE3B6 | `ign_antijerk_rpm_filt` | [med/b23] anti-jerk filtered engine-speed reference (lerp of E43E) |
| 0xE3B8 | `ign_antijerk_rpm_dev` | [med/b23] anti-jerk fast RPM deviation E43E-E386, clamped cal -0x278E..0x2790 |
| 0xE3BA | `ign_antijerk_rpm_dev_slow` | [med/b23] anti-jerk slow-filtered RPM deviation |
| 0xE3BC | `idle_step_cmd` | [med/b24] [med/sensors_idle_ac] stepper actuator output command (position/duty), E38C |
| 0xE3BE | `idle_step_state` | [med/b24] [med/sensors_idle_ac] IAC stepper state machine state (0..4) |
| 0xE3C0 | `idle_air_integrator` | [med/b24] [med/sensors_idle_ac] closed-loop idle-air integrator term |
| 0xE3C2 | `idle_air_ff` | [med/sensors_idle_ac] idle air feed-forward |
| 0xE3C4 | `idle_air_dashpot` | [med/b24] [med/sensors_idle_ac] dashpot/rpm-error proportional air term |
| 0xE3C6 | `idle_air_start` | [med/b24] [med/sensors_idle_ac] start/warm-up idle-air term |
| 0xE3C8 | `idle_air_offidle` | [med/b24] [med/sensors_idle_ac] off-idle/anti-stall transient air term |
| 0xE3CA | `idle_air_setpoint` | [med/b24] [med/sensors_idle_ac] closed-loop idle-air setpoint/reference |
| 0xE3CC | `idle_air_offidle_tgt` | [med/b24] [med/sensors_idle_ac] off-idle transient air target (ramp destination) |
| 0xE3CE | `idle_air_integ_hold` | [low/b24] [low/sensors_idle_ac] integrator hold/limit value for E390 |
| 0xE3D2 | `idle_air_ac_ref` | [med/b24] [med/sensors_idle_ac] A/C-compressor idle-air reference (baro-table ramped) |
| 0xE3D4 | `idle_air_cmd` | [med/sensors_idle_ac] idle air command |
| 0xE3D8 | `idle_state` | [med/sensors_idle_ac] 0 start,1 closed loop,2 off-idle |
| 0xE3DC | `idle_target_rpm` | [high/sensors_idle_ac] target idle rpm |
| 0xE3DE | `knk_signal_avg` | [med/b25] overall knock-signal filtered output (lerp cal 0x12D8, cyl0) |
| 0xE3E0 | `knk_signal_scaled` | [med/ignition] scaled integrator sample |
| 0xE3E2 | `knk_background` | [high/ignition] knock background per cylinder [4] (words) |
| 0xE3EA | `knk_ratio` | [high/ignition] knock ratio per cylinder [4] (words), threshold 0x4000 |
| 0xE3F2 | `knk_adapt_hold_cnt` | [med/b26] adaptive knock hold counter (reload cal 0x27DE) |
| 0xE3F4 | `knk_fs_state` | [med/b25] knock freq self-search state machine state (0..5) |
| 0xE3F6 | `knk_fs_acc0` | [med/b25] knock freq self-search signal accumulator (code-1) |
| 0xE3F8 | `knk_fs_acc1` | [med/b25] knock freq self-search signal accumulator (code) |
| 0xE3FA | `knk_fs_acc2` | [med/b25] knock freq self-search signal accumulator (code+1) |
| 0xE3FC | `knk_fs_score_best` | [med/b25] knock freq self-search best score |
| 0xE3FE | `knk_fs_score` | [med/b25] knock freq self-search current score (acc differences) |
| 0xE400 | `knk_noise_filt` | [med/b26] filtered knock integrator (running mean, lerp) |
| 0xE402 | `knk_noise_dev` | [med/b26] abs deviation of knock integrator from mean |
| 0xE404 | `knk_signal_avg_state` | [med/b25] knock-signal filter state (persisted between segments) |
| 0xE406 | `lam_factor` | [high/fuel] lambda controller factor, 0x8000 = 1.0 |
| 0xE408 | `lam_factor_mean` | [med/fuel] mean lambda factor |
| 0xE40A | `lam_noswitch_accum` | [med/b26] accumulator for time without lambda sensor switch (cap cal 0x280E) |
| 0xE40C | `lam_step_last` | [med/b27] last applied lambda factor step |
| 0xE40E | `lam_factor_mean_hold` | [med/b26] held mean lambda factor used in open loop |
| 0xE410 | `lam_state` | [high/fuel] closed-loop state |
| 0xE412 | `lam_cl_wait_init` | [med/b26] closed-loop initial wait count (from CLT curve 0x27F4) |
| 0xE414 | `lam_cl_wait` | [med/b26] closed-loop wait countdown (decremented by lam_cl_wait_dec) |
| 0xE416 | `lam_factor_at_lean` | [med/b27] lam_factor snapshot at lean->rich switch |
| 0xE418 | `lam_factor_at_rich` | [med/b27] lam_factor snapshot at rich->lean switch |
| 0xE41A | `lam_pjump_prev` | [med/b27] previous proportional jump value |
| 0xE41C | `lam_bias` | [med/b27] load/speed-dependent mixture bias term (asymmetry) |
| 0xE41E | `lam_mean_corr_b` | [low/b26] mean-update correction term B |
| 0xE420 | `lam_cl_timer` | [med/b26] closed-loop active-time counter (cap cal 0x2810) |
| 0xE422 | `lam_factor_next` | [high/b27] candidate lambda factor before lam_clamp |
| 0xE424 | `lam_rear_trim` | [med/b26] downstream O2 total trim (PI output, 0x8000=neutral) |
| 0xE426 | `lam_rear_offset` | [med/b26] learned downstream-trim offset |
| 0xE428 | `lam_rear_delay` | [med/b26] downstream-loop startup delay counter |
| 0xE42A | `lam_rear_prop` | [med/b26] downstream trim proportional term |
| 0xE42C | `lam_rear_integ` | [med/b26] downstream trim integral accumulator |
| 0xE42E | `lam_o2_down_filt` | [med/b26] filtered downstream O2 sensor value (word, from lam_o2_down) |
| 0xE430 | `lam_rich_integral` | [low/b27] integrated rich dwell during closed loop |
| 0xE432 | `lam_o2b_raw` | [low/b27] ch7 O2 processed word (E364 copy) |
| 0xE434 | `lam_o2_up_val` | [med/b27] upstream O2 processed word, lam_o2_up=high byte |
| 0xE436 | `lam_o2_down_val0` | [low/b27] downstream O2 processed word (normal-mode path) |
| 0xE438 | `lam_o2_down_val1` | [low/b27] downstream O2 processed word (normal-mode path) |
| 0xE43A | `lam_o2_down_val2` | [low/b27] downstream O2 processed word (alt-mode path) |
| 0xE43C | `lam_o2_down_val3` | [low/b27] downstream O2 processed word (alt-mode path) |
| 0xE43E | `lam_o2b_val` | [low/b27] 2nd O2 (ch7) processed word (E366 copy) |
| 0xE440 | `lam_heater2_delay_timer` | [med/b27] downstream-heater startup delay (decremented per 180deg in 0x131940) |
| 0xE442 | `lam_heater2_res_adc` | [low/b27] downstream heater resistance ADC numerator word |
| 0xE444 | `lam_heater1_res_adc` | [low/b27] upstream heater resistance ADC denominator word |
| 0xE446 | `lam_heater1_res_adc2` | [low/b27] upstream heater resistance ADC word |
| 0xE448 | `lam_heater2_res_adc2` | [low/b27] downstream heater resistance ADC word |
| 0xE44A | `lam_heater2_active` | [low/b27] downstream heater active flag |
| 0xE44C | `lam_heater1_timer` | [med/b27] upstream heater soft-start/period timer |
| 0xE44E | `lam_heater2_timer` | [med/b27] downstream heater soft-start/period timer |
| 0xE450 | `lam_heater_res` | [low/fuel] heater resistance ratio |
| 0xE452 | `lam_heater2_res_filt` | [low/b27] downstream heater resistance (0xFFFF = invalid) |
| 0xE454 | `lam_heater1_res_filt` | [med/b27] filtered upstream heater resistance |
| 0xE456 | `load_map_lead` | [med/fuel] signed MAP lead for transients |
| 0xE458 | `load_map_ref` | [low/b23] load reference (high byte compared to load_map_pred in dash PWM) |
| 0xE45A | `load_pred_filt_slow` | [low/b27] slow-filtered predicted load |
| 0xE45C | `load_vacuum_amt` | [med/b27] baro(full-scale) minus predicted MAP (manifold vacuum) |
| 0xE45E | `load_map_pred_lo` | [med/b27] predicted-MAP low/working accumulator |
| 0xE460 | `load_map_pred_hi` | [med/b27] predicted MAP from load_pred_map (limited by curve 0x16C0) |
| 0xE462 | `load_map_pred_filt` | [med/b27] filtered predicted MAP (coef cal 0x1730) |
| 0xE464 | `load_air_mass` | [med/b27] air charge raw before /load_air_charge_div (-> load_air_charge) |
| 0xE466 | `load_flow_area` | [med/b27] throttle (map 0x28B6) + IAC (map 0x28D8) effective flow area |
| 0xE468 | `crank_rpm_word` | [high/q_kwp_app] engine RPM word (crank_calc_rpm output) feeding OBD PID0x0C (=rpm, encoded rpm*4) |
| 0xE46A | `crank_rpm_hist1` | [med/b27] RPM history FIFO (prev 180deg) |
| 0xE46C | `crank_rpm_hist2` | [med/b27] RPM history FIFO |
| 0xE46E | `crank_rpm_x8` | [high/b20] engine speed x8 = 0x3938000 / T180 (0x132042) |
| 0xE470 | `crank_t180` | [high/crank_isr] 180 deg period (0xFFFF if >16 bit) |
| 0xE472 | `crank_t180_prev` | [high/crank_isr] previous 180 deg period |
| 0xE474 | `crank_rpm_filt` | [med/b27] low-pass filtered RPM (blend in 0x13215E) |
| 0xE476 | `crank_rpm_hist3` | [med/b27] RPM history FIFO (newest, = E438) |
| 0xE478 | `crank_rpm_hist4` | [med/b27] RPM history FIFO |
| 0xE47A | `idle_p_error` | [med/b25] idle proportional error term (written by 0x132414/0x13258E) |
| 0xE47C | `crank_accel_raw` | [med/b28] raw crank angular acceleration (t180-t180_prev)*2*RPM/32 |
| 0xE47E | `crank_accel_filt` | [med/b28] leaky-filtered crank angular acceleration (weight cal 0x175d) |
| 0xE480 | `diag_act_value` | [low/b28] actuator-test class-4 output value (from cal 0x28ee/0x28f0) |
| 0xE482 | `diag_act_pwm_period` | [low/b28] actuator-test PWM period (cal 0x28f2+0x28f4) |
| 0xE484 | `diag_act_pwm_duty` | [low/b28] actuator-test PWM duty (cal 0x28f4) |
| 0xE486 | `diag_act_descriptor_ptr` | [med/b28] 16-bit pointer into calibration to the active actuator-test descriptor |
| 0xE488 | `dtc_debounce_2` | [med/b28] monitor debounce down-counter (reload cal 0x2904) |
| 0xE48A | `dtc_debounce_0` | [med/b28] monitor debounce down-counter (reload cal 0x28f6/0x28f8) |
| 0xE48C | `dtc_debounce_1` | [med/b28] monitor debounce down-counter (reload cal 0x28fa/0x28fc) |
| 0xE48E | `dtc_debounce_3` | [med/b28] monitor debounce down-counter (reload cal 0x2902) |
| 0xE490 | `dtc_debounce_4` | [med/b28] monitor debounce down-counter (reload cal 0x28fe/0x2900) |
| 0xE492 | `dtc_debounce_5` | [med/b28] monitor debounce down-counter (reload cal 0x2906) |
| 0xE494 | `dtc_mon_reset_vec_0` | [high/b28] far pointer to monitor slot 0 reset routine (=0x135170) |
| 0xE498 | `dtc_mon_reset_vec_1` | [high/b28] far pointer to monitor slot 1 reset routine (=0x135948) |
| 0xE49C | `dtc_mon_reset_vec_2` | [high/b28] far pointer to monitor slot 2 reset routine (=0x133a5c diag_catmon_reset) |
| 0xE4A0 | `dtc_mon_reset_vec_3` | [high/b28] far pointer to monitor slot 3 reset routine (=0x1368f2) |
| 0xE4A4 | `diag_catmon_lambda_ref` | [med/b28] catalyst-monitor lambda reference (midpoint 0x8000) |
| 0xE4A6 | `lam_factor_mean_limp` | [low/b26] mean lambda factor limp value (FD30.8 path) |
| 0xE4A8 | `diag_catmon_integrator` | [med/b28] catalyst-monitor O2 response integrator (result -> e706) |
| 0xE4AA | `diag_slew_input` | [low/b29] input level driving slew-target direction (0x133D70) |
| 0xE4AC | `diag_catmon_lambda_tmp` | [low/b28] catalyst-monitor lambda intermediate (midpoint 0x8000) |
| 0xE4B2 | `diag_catmon_state` | [high/b28] catalyst/O2 monitor state (0/0x10/0x20/0x21/0x30/0x40/0x50) |
| 0xE4B4 | `diag_model_load_filt` | [med/b29] low-pass filtered modeled load, 16-bit (0x133E1E) |
| 0xE4B6 | `diag_o2_down_filt1` | [high/b29] fast-filtered downstream O2 (0x134096) |
| 0xE4B8 | `diag_o2_down_filt2` | [high/b29] slow-filtered downstream O2 (0x1340C4) |
| 0xE4BA | `diag_lambda_dev_filt` | [med/b29] filtered closed-loop lambda deviation (0x1340F2) |
| 0xE4BC | `diag_map_filt` | [high/b29] low-pass filtered MAP (0x13412C) |
| 0xE4BE | `diag_model_load_raw` | [med/b29] 16-bit raw modeled load before scaling (0x133E1E) |
| 0xE4C0 | `diag_model_exh_temp` | [low/b29] 16-bit modeled exhaust/cat-temp-like signal (0x133FB0) |
| 0xE4C2 | `dtc_readout_index` | [med/b29] fault-id scan index for KWP DTC readout |
| 0xE4C4 | `dtc_readout_buf` | [med/b29] 10-word dedup list of DTC codes during readout |
| 0xE4D8 | `obd_distance_since_clear_accum` | [high/e3_g] E3 new: sub-km accumulator (vss km/h summed per second) for 0xE694; zeroed at power-on |
| 0xE4DA | `diag_mon_a_ctr0` | [low/b30] monitor-A counter, cleared at reset |
| 0xE4DC | `diag_mon_a_ctr1` | [low/b30] monitor-A counter, cleared at reset |
| 0xE4DE | `diag_mon_c_accum` | [low/b30] monitor-C accumulated sum (sat-add) |
| 0xE4E0 | `diag_mon_c_sample_count` | [low/b30] monitor-C sample count |
| 0xE4E2 | `diag_mon_c_timer` | [low/b30] monitor-C interval counter |
| 0xE4EA | `diag_mon_d_ctr_b8` | [low/b30] monitor-D counter (saturating -0x10 window) |
| 0xE4EC | `diag_mon_d_ctr_ba` | [low/b30] monitor-D counter (decremented by e1d6) |
| 0xE4F2 | `diag_mon_d_hist0` | [low/b30] monitor-D history shift-register stage 0 |
| 0xE4F4 | `diag_mon_d_hist1` | [low/b30] monitor-D history shift-register stage 1 |
| 0xE4F6 | `diag_mon_d_hist2` | [low/b30] monitor-D history shift-register stage 2 |
| 0xE4F8 | `diag_mon_d_hist3` | [low/b30] monitor-D history shift-register stage 3 |
| 0xE4FA | `diag_mon_d_hist4` | [low/b30] monitor-D history shift-register stage 4 |
| 0xE504 | `diag_mon_d_threshold` | [low/b30] monitor-D threshold from 2D map (0x29e6/0x2ba0) |
| 0xE508 | `diag_mon_e_counter` | [med/b30] monitor-E dwell counter, compared to cal 0x2d5a |
| 0xE50A | `kwp_resp_pending` | [low/b15] [low/diag] pending-response counter decremented by RDBLI builder |
| 0xE50C | `inj_seq_w_e4da` | [low/b31] [low/inj] sequencing bitfield/nibble counter |
| 0xE50E | `inj_seq_w_e4dc` | [low/b31] [low/inj] sequencing selected word (from E4DE/E4E0) |
| 0xE510 | `inj_seq_w_e4de` | [low/b31] [low/inj] sequencing param set A (cal 0x2D66/0x2D62) |
| 0xE512 | `inj_seq_w_e4e0` | [low/b31] [low/inj] sequencing param set B (cal 0x2D64/0x2D60) |
| 0xE514 | `fuel_start_time_ctr` | [med/b31] [med/fuel] start-time counter (++ per TDC while running) |
| 0xE516 | `cool_out_duty` | [low/b31] [low/out] cool_output_ramp_sm output value (<<6 duty) |
| 0xE518 | `cool_in_code` | [low/b31] [low/out] cool_output_ramp_sm 4-way input code 0..3 |
| 0xE51A | `cool_ramp_state` | [low/b31] [low/out] cool_output_ramp_sm ramp state 0..3 |
| 0xE51C | `aux_mode_duty` | [low/b31] [low/out] aux-mode duty/time (<<6) |
| 0xE51E | `aux_mode_state` | [low/b31] [low/out] aux-mode state 0x10..0x13/0x20 (0x137A48) |
| 0xE532 | `os_task15_phase` | [high/os] phase of task 0x13866A |
| 0xE534 | `os_task9_phase` | [high/os] phase of task 0x138780 |
| 0xE536 | `os_task7_phase` | [high/os] phase of task 0x138802 |
| 0xE538 | `os_task6_phase` | [high/os] phase of task 0x1388CC |
| 0xE53A | `os_task0_phase` | [high/os] phase of task 0x138738 |
| 0xE53C | `diag_debounce_idx32` | [med/b33] round-robin bitmask/index for 0x138e5e timer-block tick |
| 0xE53E | `gauge_model_out` | [low/b33] model output = interp(0x1d38)*gauge_level_factor |
| 0xE540 | `gauge_batt_filt` | [low/b33] filtered battery for gauge model (from adc_batt_filt, lerped) |
| 0xE542 | `gauge_integ_up` | [low/b33] gauge model up-integrator (sat u16) |
| 0xE544 | `gauge_integ_dn` | [low/b33] gauge model down-integrator (sat u16) |
| 0xE546 | `pwm3_period` | [med/b33] PWM3 (P7.3) period value written to PP3 |
| 0xE548 | `pwm3_pulse` | [med/b33] PWM3 (P7.3) pulse width written to PW3 |
| 0xE54A | `inj_eff_pw` | [high/fuel] effective injection time (T1 counts, ~4 us) |
| 0xE54C | `inj_deadtime` | [high/fuel] injector dead time |
| 0xE54E | `inj_pw_max` | [low/fuel] max pulse |
| 0xE550 | `fuel_crank` | [high/fuel] cranking fuel |
| 0xE552 | `fuel_eff_pw` | [high/fuel] effective pulse before vacuum corr |
| 0xE554 | `inj_pw_early_slot0` | [med/fuel] early/second pulse slot 0 (stride 4) |
| 0xE556 | `inj_pw_slot0` | [high/fuel] final pulse slot 0 (E528/E52C/E530 = slots 1-3) |
| 0xE558 | `inj_pw_early_slot1` | [med/b34] early/second injection pulse, cylinder slot1 |
| 0xE55A | `inj_pw_slot1` | [med/b34] final injection pulse, cylinder slot1 |
| 0xE55C | `inj_pw_early_slot2` | [med/b34] early/second injection pulse, cylinder slot2 |
| 0xE55E | `inj_pw_slot2` | [med/b34] final injection pulse, cylinder slot2 |
| 0xE560 | `inj_pw_early_slot3` | [med/b34] early/second injection pulse, cylinder slot3 |
| 0xE562 | `inj_pw_slot3` | [med/b34] final injection pulse, cylinder slot3 |
| 0xE564 | `inj_pw_common` | [med/fuel] common pulse (0 = cut) |
| 0xE566 | `inj_state` | [med/fuel] injection state machine |
| 0xE568 | `inj_pw_ref_half` | [med/b34] reference pulse = inj_eff_pw/2 (start-slot default source) |
| 0xE56A | `inj_pw_ref_early` | [med/b34] reference early pulse = inj_eff_pw*cal 0x1DE2/256 |
| 0xE56C | `inj_pw_calc_early0` | [med/b34] pre-deadtime early-pulse working buffer, cyl0 (stride 4) |
| 0xE56E | `inj_pw_calc_main0` | [med/b34] pre-deadtime main-pulse working buffer, cyl0 (stride 4) |
| 0xE570 | `inj_pw_calc_early1` | [med/b34] pre-deadtime early-pulse working buffer, cyl1 |
| 0xE572 | `inj_pw_calc_main1` | [med/b34] pre-deadtime main-pulse working buffer, cyl1 |
| 0xE574 | `inj_pw_calc_early2` | [med/b34] pre-deadtime early-pulse working buffer, cyl2 |
| 0xE576 | `inj_pw_calc_main2` | [med/b34] pre-deadtime main-pulse working buffer, cyl2 |
| 0xE578 | `inj_pw_calc_early3` | [med/b34] pre-deadtime early-pulse working buffer, cyl3 |
| 0xE57A | `inj_pw_calc_main3` | [med/b34] pre-deadtime main-pulse working buffer, cyl3 |
| 0xE57C | `fuel_pw_common_filt` | [low/b34] filtered common injection pulse (diagnostic) |
| 0xE57E | `fuel_base` | [high/fuel] base fuel quantity |
| 0xE580 | `fuel_wallfilm` | [med/fuel] signed wall-film transient fuel |
| 0xE582 | `fuel_film_mass` | [med/fuel] wall-film state |
| 0xE584 | `fuel_film_target` | [med/fuel] target wall film |
| 0xE586 | `fuel_film_integ` | [med/b34] wall-film mass integrator state |
| 0xE588 | `fuel_film_deadband` | [low/fuel] transient deadband |
| 0xE58A | `fuel_film_as_subtimer` | [low/b34] after-start wall-film inner reload counter (cal 0x2F14) |
| 0xE58C | `fuel_trans_decay_cnt` | [low/b34] transient progress free-running counter (fed to E260) |
| 0xE58E | `fuel_afterstart` | [med/fuel] after-start enrichment (decaying) |
| 0xE590 | `load_map_w` | [high/fuel] filtered MAP word (ADC*64), high byte = E26C |
| 0xE592 | `load_map_w_raw` | [med/b34] unfiltered MAP word (ADC*64) at init |
| 0xE594 | `tps_closed_accum` | [med/b35] closed-throttle TPS averaging accumulator (word, value<<8) |
| 0xE596 | `adc_batt_filt` | [med/fuel] filtered battery voltage word |
| 0xE598 | `adc_ubatt` | [med/b35] selected supply voltage: max(key-0x20D4, battery) |
| 0xE59A | `sens_key_volt` | [med/b35] key/second supply voltage * 2048 (ch13 via desc 0x60C2) |
| 0xE59C | `batt_volt_slow` | [med/b35] slow-filtered battery voltage (filter coeff cal 0x2289) |
| 0xE59E | `sens_batt_volt` | [high/sensors_idle_ac] battery voltage * 2048 |
| 0xE5A0 | `vss_nv_ratio_filt` | [low/b35] filtered N/V ratio word (network path), high byte = E282 |
| 0xE5A2 | `vss_nv_ratio_filt_z1` | [low/b35] N/V ratio filter state z-1 word (network path) |
| 0xE5A4 | `vss_nv_ratio_filt_z2` | [low/b35] N/V ratio filter state z-2 word (network path) |
| 0xE5A6 | `vss_nv_filt_acc0` | [low/b35] N/V ratio filter 32-bit accumulator term (network path) |
| 0xE5AA | `vss_nv_filt_acc1` | [low/b35] N/V ratio filter 32-bit accumulator term (network path) |
| 0xE5AE | `vss_nv_filt_acc2` | [low/b35] N/V ratio filter 32-bit accumulator term (network path) |
| 0xE5B2 | `vss_aux_period` | [med/b36] latest captured aux-speed input period |
| 0xE5B4 | `vss_aux_period_prev` | [med/b36] previous captured aux-speed period |
| 0xE5B6 | `vss_aux_period_var` | [med/b36] relative period variation (/new-prev/*k/prev) |
| 0xE5B8 | `vss_aux_var_filt` | [med/b36] filtered aux-speed period variation (lerp, cal 0x2357) |
| 0xE5BA | `idle_aux_load_air` | [med/b36] idle-air feedforward term from P2.9 accessory input (<<6 scaled) |
| 0xE5BC | `err_bad_param_cnt` | [med/b26] bad-parameter sentinel counter (invalid dispatch arg) |
| 0xE5C2 | `inst_dist_delta` | [low/b23] distance count delta per 128 ms (F8BA - prev) |
| 0xE5C4 | `lam_factor_dev` | [med/b27] /lam_factor - (lam_factor_hi_prev<<8)/ switch deviation |
| 0xE5CC | `inj_extra_pulse` | [med/b34] per-cyl asynchronous accel tip-in injection pulse |
| 0xE5CE | `sens_tps_adc_w` | [low/b34] throttle ADC descriptor result word |
| 0xE5D2 | `immo_compare_mode` | [high/b15] selects immo compare sub-handler: 1=learn,2=compare,3=relearn |
| 0xE5D4 | `immo_rx_code` | [high/immo_full] assembled received immobilizer code word |
| 0xE5D6 | `immo_rx_code_prev` | [high/immo_full] previous reception for double-read stability |
| 0xE5D8 | `immo_shift_reg` | [high/immo_full] frame-decode bit shift register |
| 0xE5DA | `immo_shift_reg_save` | [med/b15] saved copy of immo_shift_reg (e5d8) across frame-decode calls |
| 0xE5DC | `immo_bit_state` | [high/immo_full] frame bit-decoder sub-state (switch 0..7) |
| 0xE5DE | `immo_bit_count` | [high/immo_full] received bit counter |
| 0xE5DF | `immo_bit_timer` | [med/immo_full] bit timing countdown (reloads 0x65/0xE) |
| 0xE5E0 | `immo_rx_byte_count` | [med/b15] received-byte counter in frame decode (states 3/4) |
| 0xE5E1 | `immo_rx_bit_count` | [med/b15] bit counter within a received byte (frame decode state 3) |
| 0xE5E2 | `immo_challenge_buf` | [med/b36] immobilizer challenge buffer (6+ bytes from timer/sensors) |
| 0xE5E7 | `immo_alt_resp_alt` | [low/b37] [low/immo] alt-immo response bytes E5E7-E5EC (direct copy into TX buffer) |
| 0xE5EE | `immo_response_c` | [low/b36] immobilizer computed response word (part 3) |
| 0xE5F0 | `immo_response` | [med/b36] immobilizer expected response (low word) |
| 0xE5F2 | `immo_response_hi` | [low/b36] immobilizer expected response (nibble/high part) |
| 0xE5F4 | `immo_keyblock` | [low/b36] immobilizer key/working block (E5F4..E607) |
| 0xE60B | `immo_alt_flags_b` | [med/b37] [med/immo] alt-immo handshake flags B: bit0 stored-code valid, bit2 mode, bits3/4/5/6/7 sequence |
| 0xE60C | `immo_alt_rx_code` | [med/b37] [med/immo] alt-immo received 6-byte code buffer E60C-E611 |
| 0xE612 | `immo_alt_flags_a` | [med/b37] [med/immo] alt-immo handshake flags A: bit0 match, bit4 request-pending, bits1/2/3/5/6/7 sequence |
| 0xE613 | `immo_alt_authorize_prev` | [med/b37] [med/immo] previous value of E5D0 saved by immo_alt_apply_authorize for change detection |
| 0xE614 | `immo_alt_state` | [med/b37] [med/immo] alt-immo state machine state: 0/0x10/0x20/0x30/0x40(locked)/0x50(timed-authorize) |
| 0xE616 | `immo_alt_challenge_lo` | [med/b37] [med/immo] alt-immo challenge word low (assembled from line bytes F6A0/F69F) |
| 0xE618 | `immo_alt_challenge_hi` | [med/b37] [med/immo] alt-immo challenge high nibble (F69E & 0xF) |
| 0xE61A | `immo_alt_timer_a` | [med/b37] [med/immo] alt-immo countdown timer A (reload cal 0x3012=130); 0 triggers authorize |
| 0xE61B | `immo_alt_timer_b` | [med/b37] [med/immo] alt-immo countdown timer B (reload cal 0x300F=2) |
| 0xE61C | `immo_alt_timer_c` | [med/b37] [med/immo] alt-immo countdown timer C (reload cal 0x3011/0x3013/0x3014) |
| 0xE61D | `immo_alt_timer_d` | [med/b37] [med/immo] alt-immo countdown timer D (reload cal 0x3010=100) |
| 0xE61E | `nvm_adapt_block` | [high/nvm] 352-byte main learned-adaptation block (saved group A/B) |
| 0xE620 | `immo_secret_shadow` | [med/b36] 6-byte immo shadow value (E620-E625) |
| 0xE626 | `immo_secret_shadow_cpl` | [med/b36] bitwise complement copy of the immo shadow (E626-E62B) |
| 0xE62E | `os_reset_cnt_trap65` | [high/os] fatal trap 0x65 counter |
| 0xE62F | `os_reset_cnt_trap66` | [high/os] fatal trap 0x66 (invalid state) counter |
| 0xE630 | `os_reset_cnt_unexpected` | [high/os] watchdog / unexpected reset counter |
| 0xE631 | `os_reset_cnt_trap64` | [high/os] fatal trap 0x64 counter |
| 0xE634 | `can_lamp_latch_a` | [low/b13] NVM-saved lamp group A latch byte |
| 0xE635 | `can_lamp_latch_b` | [low/b13] NVM-saved lamp group B latch byte |
| 0xE636 | `can_lamp_latch_arr` | [low/b13] NVM-saved per-lamp latch array (5 bytes) |
| 0xE63B | `can_net_req_bits1` | [low/b13] received network request bit field tested by timeout hooks |
| 0xE63C | `can_net_req_bits2` | [low/b13] received network request bit field tested by 32 ms timeout hook |
| 0xE63E | `hw_driver_err_cnt_a` | [med/b10] coil/driver A error accumulator (aged by hw_ign_outputs_off) |
| 0xE640 | `hw_driver_err_cnt_b` | [med/b10] coil/driver B error accumulator (aged by hw_ign_outputs_off) |
| 0xE642 | `ccp_resume_req_nv` | [high/e3_c] [e3_c] NV-saved copy of 0xC012 |
| 0xE643 | `ccp_resume_tries_nv` | [high/e3_c] [e3_c] NV-saved copy of 0xC013 |
| 0xE644 | `runtime_minutes_lo` | [med/b15] [med/diag] engine run-time minutes counter, low word (inc each 60 s) |
| 0xE646 | `runtime_minutes_hi` | [med/b15] [med/diag] engine run-time minutes counter, high word |
| 0xE648 | `poweron_count_lo` | [med/b15] [med/diag] power-on / key-cycle counter, low word |
| 0xE64A | `poweron_count_hi` | [med/b15] [med/diag] power-on / key-cycle counter, high word |
| 0xE64C | `ff_runtime_lo` | [med/b15] [med/diag] run-time minutes snapshot copied into freeze frame, low word |
| 0xE64E | `ff_runtime_hi` | [med/b15] [med/diag] run-time minutes snapshot copied into freeze frame, high word |
| 0xE650 | `kwp_ddli_e0_def` | [med/b16] DynamicallyDefineLocalId 0xE0 definition array, 4 x {addr word @e6d0+4i, 2nd word @e6d2+4i} (NVM region) |
| 0xE652 | `diag_counter_e6d2` | [low/b15] [low/diag] counter cleared by diag_counters_reset |
| 0xE654 | `dtc_env_array0` | [low/b15] [low/diag] DTC-environment word array (4 entries), cleared by dtc_env_clear |
| 0xE656 | `dtc_env_array1` | [low/b15] [low/diag] DTC-environment word array (4 entries), cleared by dtc_env_clear |
| 0xE664 | `crank_phase_cnt_pl_ok` | [high/b19] NVM counter: part-load phase confirmed |
| 0xE666 | `crank_phase_cnt_idle_ok` | [high/b19] NVM counter: idle phase confirmed |
| 0xE668 | `crank_phase_cnt_pl_wrong` | [high/b19] NVM counter: part-load phase wrong |
| 0xE66A | `crank_phase_cnt_idle_wrong` | [high/b19] NVM counter: idle phase wrong |
| 0xE66C | `crank_phase_cnt_inconcl_pl` | [high/b19] NVM counter: inconclusive part-load |
| 0xE66E | `crank_phase_cnt_inconcl_idle` | [high/b19] NVM counter: inconclusive idle |
| 0xE670 | `crank_phase_cnt_doubt` | [high/b19] NVM counter: phase-in-doubt starts after stall/resync |
| 0xE672 | `crank_phase_cnt_event_pl0` | [med/b19] NVM counter: part-load result after event, FD1A.1=0 |
| 0xE674 | `crank_phase_cnt_event_pl1` | [med/b19] NVM counter: part-load result after event, FD1A.1=1 |
| 0xE676 | `crank_phase_cnt_event_idle0` | [med/b19] NVM counter: idle result after event, FD1A.1=0 |
| 0xE678 | `crank_phase_cnt_event_idle1` | [med/b19] NVM counter: idle result after event, FD1A.1=1 |
| 0xE67A | `crank_accel_adapt_a_cnt` | [low/b20] learn-event counter (channel A adaptive) |
| 0xE67C | `crank_accel_adapt_b_cnt` | [low/b20] learn-event counter (channel A adaptive) |
| 0xE67E | `crank_accel_adapt_c_cnt` | [low/b20] learn-event counter for E7C8 (threshold cal 0x2714) |
| 0xE680 | `crank_accel_adapt_de_cnt` | [low/b20] learn-event counter for E7CA/E7CC (threshold cal 0x2730) |
| 0xE682 | `eep_restored_u32_lo` | [low/b21] [low/nvm] low word of u32 restored from active EEPROM record at init |
| 0xE684 | `eep_restored_u32_hi` | [low/b21] [low/nvm] high word of u32 restored from active EEPROM record at init |
| 0xE686 | `knk_oct_global` | [med/e3_f] global knock-adaptation weight (16-bit, 0x10000 = full map 0x13B1); not the E2 0xE686 (that is E3 0xE6FA) |
| 0xE688 | `diag_catmon_result_integ` | [med/b28] NVM-stored catalyst-monitor integrator result (=e478) |
| 0xE68A | `diag_catmon_result_b` | [med/e3_g] catalyst monitor stored result word (E1AF), NVM-backed; cleared by 0x133784 |
| 0xE68C | `diag_mon_c_load_at_end` | [med/e3_g] monitor-C copy of diag_model_load_filt E4B4 at evaluation end |
| 0xE68E | `obd_mil_distance` | [high/e3_d] Mode 01 PID 0x21 word (E68F:E68E) |
| 0xE690 | `diag_ff_rpm` | [med/b18] freeze-frame engine RPM word (Mode02 PID0C source) |
| 0xE692 | `diag_ff_dtc` | [high/e3_d] freeze-frame DTC word (E693:E692), Mode 02 PID 02 |
| 0xE694 | `obd_dist_since_clear` | [high/e3_d] Mode 01 PID 0x31 source word (E695:E694) |
| 0xE696 | `diag_ff_owner` | [high/e3_d] freeze-frame present word; Mode 02 PIDs 03-0D answer only when non-zero |
| 0xE698 | `dtc_mil_distance_accum` | [med/b29] sub-km speed-integral accumulator while MIL on (0x134A58) |
| 0xE69A | `dtc_pending_codes` | [high/e3_g] E3 new: pending-DTC list, 10 x DTC code word (OBD mode 07) |
| 0xE6AE | `diag_m06_fuelsys_value` | [high/e3_g] (new E3) Mode06 TID 0x84 test value = lam_factor_mean at capture (reset 0x8000) |
| 0xE6B0 | `diag_m06_fuelsys_min` | [high/e3_g] (new E3) Mode06 TID 0x84 min limit = cal 0x2F18 (reset 0) |
| 0xE6B2 | `diag_m06_fuelsys_max` | [high/e3_g] (new E3) Mode06 TID 0x84 max limit = cal 0x2F1A (reset 0xFFFF) |
| 0xE6B4 | `diag_m06_misfire_count` | [med/e3_g] (new E3) Mode06 TID 0x83: count of misfire segments (FD3C.13), sat 0xFFFF; cleared by 0x137178 and event handler 0x13652A |
| 0xE6B6 | `immo_key_count_eep` | [med/immo_full] EEPROM-mirrored key count (saturating increment on learn) |
| 0xE6B7 | `ff_fault_id` | [med/b15] [med/diag] freeze-frame: captured fault id (start of e643 snapshot block) |
| 0xE6B8 | `ff_rpm32` | [high/b15] freeze-frame: engine speed RPM/32 (copy of e194 eng_rpm_div32; capture 0x11FCB4) |
| 0xE6B9 | `ff_map` | [med/b15] [med/diag] freeze-frame: MAP (copy of sens_map) |
| 0xE6BA | `ff_coolant` | [med/b15] [med/diag] freeze-frame: coolant temp (copy of sens_coolant) |
| 0xE6BB | `ff_batt` | [med/b15] [med/diag] freeze-frame: battery voltage high byte (adc_batt_filt) |
| 0xE6BC | `ff_speed` | [med/b15] [med/diag] freeze-frame: vehicle speed (copy of vss_speed) |
| 0xE6BD | `ff_iat` | [med/b15] [med/diag] freeze-frame: intake air temp (copy of sens_iat) |
| 0xE6BE | `kwp_session_mask` | [high/b16] current diagnostic session bitmask (1<<session index from 122a8e); 0 before StartDiagnosticSession |
| 0xE6BF | `kwp_ddli_e0_mode_mask` | [med/b16] per-item bitmask for DynamicallyDefineLocalId identifier 0xE0 (memory-address vs literal) |
| 0xE6C0 | `reset_count_c` | [low/b21] [low/os] reset-cause counter cleared by reset_counters_clear |
| 0xE6C1 | `reset_count_boot400` | [low/b21] [low/os] incremented at init when boot bit 0x400 set |
| 0xE6C2 | `reset_count_cause` | [low/b21] [low/os] reset-cause counter incremented on WDT/ext-RAM reset |
| 0xE6C3 | `ign_antijerk_fault_cnt_neg` | [low/b21] [low/ignition] accumulator incremented (cal 0x0BF4) on negative transient fault |
| 0xE6C4 | `ign_antijerk_fault_cnt_pos` | [low/b21] [low/ignition] accumulator incremented (cal 0x0BF4) on positive transient fault |
| 0xE6C5 | `dtc2_fault_counter` | [high/b22] [high/dtc] base of per-fault debounce counter array (0x2e+ entries) of second fault engine |
| 0xE6C7 | `dtc2_counter_e653` | [med/b22] [med/dtc] fault counter in E651 array, incremented by cal 0xc09 (0x12a28e) |
| 0xE6C8 | `dtc2_counter_e654` | [med/b22] [med/dtc] fault counter in E651 array, incremented by cal 0xc08 (0x12a37c) |
| 0xE6F3 | `dtc2_warmup_counter` | [med/b22] [med/dtc] drive-cycle/warm-up event counter for E651 fault maturation |
| 0xE6F4 | `extmod_present_state` | [low/b22] [low/out] serial-module present/active state byte (0xf0 vs 0x0f/-0x10) |
| 0xE6F5 | `os_shutdown_marker2` | [low/b23] shutdown/reset marker byte |
| 0xE6F6 | `idle_step_total` | [med/b24] [med/sensors_idle_ac] total commanded stepper step count |
| 0xE6F7 | `idle_step_cnt_a` | [med/b24] [med/sensors_idle_ac] stepper step counter, direction/bank A |
| 0xE6F8 | `idle_step_cnt_b` | [med/b24] [med/sensors_idle_ac] stepper step counter, direction/bank B |
| 0xE6F9 | `idle_batt_adapt` | [low/b25] idle-up adaptation counter clamped to cal 0x12C7..0x12C8, reset on mode 0/5 |
| 0xE6FA | `knk_diag_e686` | [low/b25] knock sensor-diagnosis counter (shared with 0x12F738), reset on mode 0/5 |
| 0xE6FB | `knk_cyl_gain` | [med/ignition] per-cylinder normalisation divisor [4] (adaptive) |
| 0xE6FF | `knk_oct_cell_store` | [med/e3_f] [16] learned factor per cell (F78F) and cylinder, index cell + cyl*4, 0x80 neutral |
| 0xE70F | `diag_catmon_result` | [high/e3_g] catalyst monitor stored result byte (copy of E1AA at state 0x40->0x50, 0x1337B4); E2 0xE68B; cleared by 0x133784 |
| 0xE710 | `diag_catmon_ready_cnt` | [high/e3_g] E3 new: catalyst readiness counter after a fail result (+= cal 0x18A3 per test); FDD2.14 set at 0xFF |
| 0xE711 | `obd_ff_load` | [med/b17] freeze-frame stored calculated load (Mode02 PID 0x04) |
| 0xE712 | `diag_ff_stft` | [med/b18] freeze-frame short-term fuel trim byte (Mode02 PID06) |
| 0xE713 | `diag_ff_ltft` | [med/b18] freeze-frame long-term fuel trim byte (Mode02 PID07) |
| 0xE714 | `diag_ff_speed` | [med/b18] freeze-frame vehicle speed byte (Mode02 PID0D) |
| 0xE715 | `diag_ff_temp` | [med/b18] freeze-frame coolant temp raw byte (Mode02 PID05 source) |
| 0xE716 | `diag_ff_map` | [med/b18] freeze-frame MAP raw byte (Mode02 PID0B source) |
| 0xE717 | `obd_warmups_since_clear` | [high/e3_d] Mode 01 PID 0x30 source |
| 0xE718 | `dtc_confirm_ctr` | [high/b29] per active-list slot confirm counter (10 bytes, 0x134D60) |
| 0xE722 | `dtc_heal_ctr` | [high/b29] per active-list slot heal counter (10 bytes, 0x134EFC) |
| 0xE72C | `dtc_active_code` | [med/b29] per-slot external DTC id (from table 0x11119D, 10 bytes) |
| 0xE736 | `dtc_active_list` | [high/diag_comm_boot] 10-entry active-fault index list consumed by dtc_monitor |
| 0xE740 | `dtc_ff_lam_add` | [med/b29] freeze-frame additive lambda adaptive (0x134FC0) |
| 0xE741 | `obd_readiness_force_cnt` | [high/e3_g] E3 new: += cal 0x18B6 per drive cycle; at 0xFF forces all readiness bits; 0 when all complete |
| 0xE742 | `dtc_pending_count` | [med/e3_d] number of pending DTCs for Mode 07 |
| 0xE743 | `dtc_pending_ids` | [high/e3_g] E3 new: 3x10 bytes, fault ids per pending entry, index k*10+i, 0xFF = free |
| 0xE761 | `diag_rdy_failcnt_fuelsys` | [high/e3_g] (new E3) fuel-system readiness fail counter (+= cal 0x18AF per failed completion; FDD4.5 at 0xFF) |
| 0xE762 | `diag_m06_o2_period` | [high/e3_g] Mode06 TID 0x81 copy of monitor-C mean switch period E1F3 (E2 0xE6BB) |
| 0xE763 | `diag_m06_o2_period_limit` | [high/e3_g] Mode06 TID 0x81 copy of monitor-C limit E1F4 (E2 0xE6BC) |
| 0xE764 | `diag_rdy_failcnt_o2` | [high/e3_g] (new E3) monitor-C (O2 sensor) readiness fail counter (+= cal 0x189D; FDD4.6 at 0xFF) |
| 0xE765 | `diag_misfire_fault_cnt` | [low/e3_g] (new E3) count of misfire id-0x23 faults while FD38.5 set, sat 0xFF |
| 0xE766 | `diag_rdy_failcnt_misfire_23` | [high/e3_g] (new E3) misfire readiness fail counter for id 0x23 (+= cal 0x18AC; FDD4.11 at 0xFF) |
| 0xE767 | `diag_rdy_failcnt_misfire_22` | [high/e3_g] (new E3) misfire readiness fail counter for id 0x22 (+= cal 0x18A9; FDD4.11 at 0xFF) |
| 0xE768 | `sens_coolant_at_restart` | [med/b31] [med/fuel] coolant latched at key-on/restart |
| 0xE769 | `restart_fuel_counter` | [med/b31] [med/fuel] restart counter, index into restart curve 0x1CC6 |
| 0xE76A | `restart_fuel_base` | [med/b31] [med/fuel] restart enrichment lerp endpoint for E1FB |
| 0xE76B | `sens_tps_closed_learn` | [med/sensors_idle_ac] learned closed-throttle TPS |
| 0xE76C | `batt_adapt_state` | [low/b35] NVM-backed slow battery-adaptation state 0..255 (-> curve 0x228E) |
| 0xE76E | `crank_accel_adapt_a_hold` | [low/b20] channel-A adaptive hold/offset default-loaded in 1276D4 |
| 0xE770 | `crank_accel_adapt_b_hold` | [low/b20] channel-B adaptive hold/offset default-loaded in 1276D4 |
| 0xE772 | `crank_accel_adapt_c_work` | [low/b20] working accumulator learned into NVM E7C8 |
| 0xE774 | `crank_accel_adapt_d_work` | [low/b20] working accumulator (x16) learned into NVM E7CA |
| 0xE776 | `crank_accel_adapt_e_work` | [low/b20] working accumulator (x16) learned into NVM E7CC |
| 0xE778 | `crank_phase_agree_cnt_a` | [med/b06] count of P8.1-vs-chosen-phase agreement (NVM bank A) |
| 0xE77A | `crank_phase_agree_cnt_b` | [med/b06] count of P8.1-vs-chosen-phase agreement (NVM bank B) |
| 0xE780 | `nvm_shared_block` | [high/immo_full] 32-byte NVM block: checksum + idle-stepper (e786-e791) + immo fields e795-e79d + other (e79e) |
| 0xE786 | `idle_stepper_pos` | [high/sensors_idle_ac] stepper position 0..204 |
| 0xE787 | `idle_stepper_pos_p1` | [low/b08] stepper phase index pos+1 shadow |
| 0xE788 | `idle_stepper_pos_p2` | [low/b08] stepper phase index pos+2 shadow |
| 0xE78B | `idle_stepper_ph1_idx` | [low/b08] stepper drive table index, phase group 1 (triplet e78b..e78d) |
| 0xE78E | `idle_stepper_ph2_idx` | [low/b08] stepper drive table index, phase group 2 (triplet e78e..e790) |
| 0xE791 | `crank_phase_saved` | [med/crank_isr] segment/phase kept across stop for no-cam phase guess |
| 0xE794 | `immo_timeout` | [low/nvm_immo] immo comm timeout countdown |
| 0xE795 | `immo_key_count` | [med/immo_full] learned-key/code count = 0x11 - leadingzeros(~seed); stored in e780 block |
| 0xE796 | `immo_fault_penalty` | [med/b15] immo plausibility fault penalty counter; steps cal 0x3005-7; saturates 0xFF -> locked/DTC |
| 0xE797 | `immo_auth_counter` | [med/b36] driving-authorization attempt counter (EEPROM-backed) |
| 0xE798 | `immo_disabled_authorize` | [med/immo_full] authorize source (bit0) when immo disabled; =1 in this image |
| 0xE79A | `immo_code_stored` | [high/immo_full] learned immobilizer code = 0x298D (file +0x1a of e780 NVM block) |
| 0xE79C | `immo_code_stored_inv` | [high/immo_full] one's-complement 0xD672 = ~code, integrity copy |
| 0xE79E | `immo_seed` | [med/b36] immobilizer challenge seed / running state word |
| 0xE7A0 | `immo_authorize_coded_a0` | [high/immo_full] coded mirror of fdfc.0: locked=1 / authorized=2 |
| 0xE7A1 | `immo_authorize_coded_a1` | [high/immo_full] coded mirror of fdfc.0: locked=2 / authorized=3 |
| 0xE7A2 | `immo_authorize_coded_a2` | [high/immo_full] coded mirror of fdfc.1 (learn-pending) |
| 0xE7A3 | `immo_authorize_coded_a3` | [high/immo_full] coded mirror of fdfc.1 (learn-pending) |
| 0xE7A4 | `immo_authorize_coded_a4` | [med/immo_full] coded mirror of fdfc.2 (disabled-mode branch) |
| 0xE7A5 | `immo_authorize_coded_a5` | [med/immo_full] coded mirror of fdfc.2 (disabled-mode branch) |
| 0xE7AC | `os_fatal_reason_ptr` | [high/os] pointer to reset-reason counter set by fatal trap |
| 0xE7AE | `os_fatal_reason_chk` | [high/os] = ptr-0x6393 |
| 0xE7B0 | `os_run_marker` | [high/os] =0xE630 while running, cleared on orderly shutdown |
| 0xE7B2 | `os_run_marker_chk` | [high/os] = marker-0x6393 |
| 0xE7B6 | `nvm_write_guard_lo` | [med/b21] [med/nvm] flash write-in-progress guard low byte (set around nvm_restore_all) |
| 0xE7B7 | `nvm_write_guard_hi` | [med/b21] [med/nvm] flash write-in-progress guard high byte |
| 0xE7C0 | `nvm_sensor_adapt_block` | [med/nvm] 64-byte NVM block, sensor/fuel adaptation values |
| 0xE7C2 | `boot_poweron_count_nv` | [med/b15] NV power-on counter word (0xE780 block) incremented in boot mode |
| 0xE7C4 | `crank_accel_adapt_a` | [med/b20] NVM-stored crank-accel adaptive A (E7C0 block) |
| 0xE7C6 | `crank_accel_adapt_b` | [med/b20] NVM-stored crank-accel adaptive B (E7C0 block) |
| 0xE7C8 | `crank_accel_adapt_c` | [med/b20] NVM-stored crank-accel adaptive C (E7C0 block) |
| 0xE7CA | `crank_accel_adapt_d` | [med/b20] NVM-stored crank-accel adaptive D, x16 (E7C0 block) |
| 0xE7CC | `crank_accel_adapt_e` | [med/b20] NVM-stored crank-accel adaptive E, x16 (E7C0 block) |
| 0xE7CE | `idle_adapt` | [med/sensors_idle_ac] learned idle air offset |
| 0xE7E0 | `lam_adapt_add_nv` | [med/fuel] stored additive adaptive |
| 0xE7E1 | `lam_adapt_mul_nv` | [med/fuel] stored multiplicative adaptive |
| 0xE7E7 | `lam_adapt_band_hi` | [med/fuel] 5 band upper learn cells (E7E7..E7EB) |
| 0xE7EC | `lam_adapt_band_lo` | [med/fuel] 5 band lower learn cells (E7EC..E7F0) |
| 0xE7F1 | `crank_accel_adapt_ab_learned` | [low/b20] flag: adaptives A/B learned complete |
| 0xE7F2 | `crank_accel_adapt_c_learned` | [low/b20] flag: adaptive C learned complete |
| 0xE7F3 | `crank_accel_adapt_de_learned` | [low/b20] flag: adaptives D/E learned complete |
| 0xE7F4 | `knk_retard_adapt` | [high/ignition] adaptive knock retard per cylinder [4], backed-up RAM |
| 0xE7F8 | `load_baro_inv` | [med/fuel] 255 - baro in MAP byte units, EEPROM-backed |
| 0xE7FE | `os_hwtrap_tfr_record` | [high/b03] TFR copy written by hw-trap handler 0x369A before reset; last word of NVM block 0xE7C0 (write breaks 0xE780 checksum); never read by address |
| 0xF686 | `lib_axis_idx_y` | [high/os] Y axis search index |
| 0xF687 | `lib_axis_idx_x` | [high/os] X axis search index |
| 0xF688 | `lib_map_cols` | [high/os] 2D map row length |
| 0xF68B | `diag_comm_mode` | [low/b23] communication mode state (0/1/3) |
| 0xF68D | `out_fuel_count2` | [low/b23] secondary fuel-consumption count output |
| 0xF68E | `ign_altmode_state` | [med/b26] alt-ignition-mode state (0/1/2) |
| 0xF68F | `inst_engine_run_state` | [low/b23] engine running/stall state from E438 vs 500 rpm |
| 0xF690 | `immo_alt_tx_status` | [med/b37] [med/immo] alt-immo TX status byte (3 PSW-derived bits) at head of response buffer |
| 0xF691 | `immo_alt_tx_buf` | [med/b37] [med/immo] alt-immo response data bytes F691-F696 |
| 0xF69D | `immo_alt_line_buf` | [med/b37] [med/immo] alt-immo raw line-sample bytes F69D-F6A0 (consumed by immo_alt_rx_unpack) |
| 0xF6A2 | `diag_reset_cmd_byte1` | [med/b23] KWP reset command byte1 ('T' triggers reset service) |
| 0xF6A3 | `diag_reset_cmd_byte2` | [med/b23] KWP reset command byte2 (must equal cal0x0C2A) |
| 0xF6A4 | `diag_dbnc_blk` | [low/b16] DTC debounce/state bytes F6A4..F6B0 compared (0x64/0x68/0xFF) when assembling kwp_status_block |
| 0xF6B1 | `obd_saved_resp_len` | [med/b17] saved copy of kwp_resp_ready (length) during OBD multi-frame response |
| 0xF6B2 | `obd_saved_resp_buf` | [med/b17] saved copy of response/request bytes (fc1c..) during OBD multi-frame response |
| 0xF6BA | `can_nm_err_cnt` | [med/b13] error/event counter for NM handler 0x11AAAA (incremented on unexpected frame) |
| 0xF6BB | `can_smb_err_cnt` | [med/b13] error/event counter for app state machine B 0x11AF20 |
| 0xF6BC | `can_smc_err_cnt` | [med/b13] error/event counter for app state machine C 0x11B1C2 |
| 0xF6BD | `can_req_timer_x` | [low/b13] network-request watchdog counter (bit5), reloaded from cal 0x2FBE |
| 0xF6BE | `can_req_timer_0` | [low/b13] network-request watchdog counter, reloaded from cal 0x2FBF |
| 0xF6BF | `can_req_timer_1` | [low/b13] network-request watchdog counter, reloaded from cal 0x2FC0 |
| 0xF6C0 | `can_req_timer_2` | [low/b13] network-request watchdog counter, reloaded from cal 0x2FC1 |
| 0xF6C1 | `can_req_timer_4` | [low/b13] network-request watchdog counter, reloaded from cal 0x2FC2 |
| 0xF6C2 | `can_tx_timer_7` | [med/b13] TX period counter for frame 7 (reloaded in 0x11B8EE from app flash 0x11081C) |
| 0xF6C3 | `can_tx_timer_6` | [med/b13] TX period counter for frame 6 (reloaded in 0x11B94A from app flash 0x11080C) |
| 0xF6C4 | `can_tx_timer_8` | [med/b13] TX period counter for frame 8 (reloaded in 0x11BA06 from app flash 0x11082C) |
| 0xF6C5 | `can_nm_sub_cnt` | [low/b13] sub-counter in NM handler for lamp ramp timing |
| 0xF6C6 | `can_nm_seq` | [low/b13] NM sequence/diag counter used in frames (0x11A9D2/0x11B1C2) |
| 0xF6C7 | `can_tps_timer` | [low/b13] TPS/network validity countdown, reloaded from cal 0x2FC3 (0x11A962/0x11B7D4) |
| 0xF6C8 | `can_tps_scaled` | [med/b13] throttle position raw>>2 staged for TX frame (0x11B7D4) |
| 0xF6C9 | `can_drv_err_cnt` | [med/b13] error/event counter for CAN driver dispatch 0x11A832 |
| 0xF6CA | `can_if_err_cnt` | [med/b13] error/event counter for CAN interface handler 0x11A1EC |
| 0xF6CB | `can_obj_state` | [med/b13] 10-byte per-message-object state array (0=free,1/2/4 in-use states) |
| 0xF6D5 | `can_demux_err_cnt` | [low/b13] error/event counter for service dispatch 0x11A134 |
| 0xF6D6 | `pwr_mon_state` | [low/b12] supply-monitor fault debounce stage (0..4) |
| 0xF6D7 | `pwr_mon_delay` | [low/b12] supply-monitor re-arm countdown (reload cal 0x2F95) |
| 0xF6D8 | `idle_stepper_target` | [high/sensors_idle_ac] stepper target position |
| 0xF6D9 | `idle_park_timer_1s` | [low/b12] stepper park/reference countdown decremented every 1 s, reload cal 0x2F87 |
| 0xF6DA | `idle_stepper_aux` | [low/b08] CC19 stepper auxiliary/direction state |
| 0xF6E4 | `eep_bankA_subpage_status` | [high/nvm] 8 bytes; 0xFF=blank 0x00=written for bank A sub-pages |
| 0xF6EC | `eep_bankB_subpage_status` | [high/nvm] 8 bytes; blank/written status for bank B sub-pages |
| 0xF6F4 | `ssc_p65_rx` | [low/b08] P6.5 SSC device received byte (from SSCRB) |
| 0xF6F5 | `ssc_p65_tx` | [low/b08] P6.5 SSC device byte to transmit |
| 0xF6F6 | `os_poweroff_flag` | [med/b06] 0xA5 = power-down/stop in progress (set by 0x13DD22); gates crank tooth and injection handlers |
| 0xF6F7 | `crank_freq_ring_idx` | [med/b08] CC4 period ring write index (0..7) |
| 0xF6F8 | `vss_edge_count` | [med/b08] CC6 vehicle-speed edge counter (0..8 window) |
| 0xF6FA | `knock_win_cyl` | [med/crank_isr] knock window cylinder index |
| 0xF6FB | `knock_win_tooth` | [med/crank_isr] knock window base tooth |
| 0xF6FC | `out_fuel_pulse_count` | [med/b23] CC28 fuel-consumption pulse count to instrument cluster |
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
| 0xF721 | `inj_run_state` | [med/b06] injection run-state tag written by fuel code (0x0F off / 0xF0 on); gates trap-0x7D injection re-init |
| 0xF723 | `knk_chip_channel` | [high/ignition] channel-select bits (cal 0x1534) |
| 0xF724 | `knk_chip_freq` | [high/ignition] band-pass frequency code (6 bit) |
| 0xF725 | `knk_chip_gain` | [high/ignition] gain code (6 bit) |
| 0xF726 | `knk_chip_int_tc` | [high/ignition] integrator time-constant code (5 bit) |
| 0xF727 | `knk_spi_frame` | [high/ignition] 5-byte SPI frame F727..F72B: 0x46, 0xE0/ch, freq, 0x80/gain, 0xC0/tc |
| 0xF72C | `spi_out_f72c` | [low/b10] SPI driver channel-A working flag (build) |
| 0xF72D | `spi_out_f72d` | [low/b10] SPI driver channel-B working flag (build) |
| 0xF72F | `out_diag_debounce_cnt` | [low/b12] output-driver fault debounce counter (0..2) |
| 0xF730 | `out_enable_nibble` | [med/b22] [med/out] injector/coil driver enable nibble (0xf0 off / 0x0f on), fed to SPI image 0x117c98 |
| 0xF731 | `spi_diag_cnt1` | [low/b10] SPI driver diag-frame rotation counter 1 |
| 0xF732 | `spi_diag_cnt2` | [low/b10] SPI driver diag-frame rotation counter 2 |
| 0xF733 | `ssc_p62_state` | [low/b08] P6.2 SSC device transfer state/pointer (register-bank arg) |
| 0xF740 | `out_spi_frame_b0` | [high/b09] SSC output frame byte 0: FDB4 nibble0 / tag 0x20 |
| 0xF741 | `out_spi_frame_b1` | [high/b09] SSC output frame byte 1: FDB4 nibble1 / tag 0x30 |
| 0xF742 | `out_spi_frame_b2` | [high/b09] SSC output frame byte 2: FDB4 nibble2 / tag 0x40 |
| 0xF743 | `out_spi_frame_b3` | [high/b09] SSC output frame byte 3: FDB4 nibble3 / tag 0x50 |
| 0xF744 | `out_spi_frame_b4` | [med/b09] SSC output frame trailer byte = 0xBF |
| 0xF74D | `out_spi_frame_len` | [med/b09] SSC output frame length/count = 5 |
| 0xF752 | `out_spi_refresh_cnt` | [med/b11] [med/out] SPI output-driver refresh countdown (reload 0x21 = 33 x 4 ms ~= 132 ms) in out_spi_refresh_4ms |
| 0xF754 | `out_fault_debounce_cnt` | [med/b10] debounce counter for FD62.5 fault (init 32) |
| 0xF756 | `ign_adv_isr_k0` | [high/crank_isr] 0xFF - advance cyl k0 (coil A), 1/16 tooth |
| 0xF757 | `ign_adv_isr_k1` | [high/crank_isr] 0xFF - advance cyl k1 (coil B) |
| 0xF758 | `ign_adv_isr_k2` | [high/crank_isr] 0xFF - advance cyl k2 (coil A) |
| 0xF759 | `ign_adv_isr_k3` | [high/crank_isr] 0xFF - advance cyl k3 (coil B) |
| 0xF75C | `ign_coil_diag_timer` | [low/b08] coil-diag countdown (decremented each trap 0x7F / 1 ms) |
| 0xF760 | `inj_phase_teeth` | [med/crank_isr] injection phase angle offset, teeth |
| 0xF761 | `inj_start_window` | [low/crank_isr] start-update window (120) |
| 0xF762 | `inj_dead_time` | [low/crank_isr] byte added to PW (dead time?) |
| 0xF764 | `inj_ref_tooth` | [high/crank_isr] per-injector reference tooth [4] |
| 0xF768 | `pwr_vbat_avg` | [med/b12] battery voltage (ADC ch8 0xF988) 4-sample average, byte (raw>>2) |
| 0xF769 | `pwr_volt2_avg` | [low/b12] second supply voltage 4-sample average byte (used by supply monitor) |
| 0xF76A | `crank_map_filter_coef` | [med/b06] byte filter coefficient (gain/256) for the crank-synchronous MAP IIR filter |
| 0xF76B | `crank_map_hist` | [med/b06] 5-deep history ring of the filtered MAP value low byte (0xF76B..0xF76F) |
| 0xF76C | `map_div4_1` | [med/b10] MAP raw/4 snapshot [1] |
| 0xF76D | `map_div4_2` | [med/b10] MAP raw/4 snapshot [2] |
| 0xF76E | `map_div4_3` | [med/b10] MAP raw/4 snapshot [3] |
| 0xF76F | `map_div4_4` | [med/b10] MAP raw/4 snapshot [4] |
| 0xF772 | `sync_phase_tooth_threshold` | [med/b06] no-cam phase decision threshold compared with (teeth-before-sync - 60) |
| 0xF773 | `crank_cyl_seg_tooth` | [med/crank_isr] segment counter 0..3 (phase by tooth count) |
| 0xF774 | `crank_cyl_seg_p81` | [med/crank_isr] segment counter 0..3 (phase from P8.1) |
| 0xF775 | `sync_teeth_before_sync` | [med/crank_isr] teeth counted before sync |
| 0xF777 | `crank_cyl_seg` | [med/crank_isr] selected cylinder segment index used by fuel/ign |
| 0xF778 | `sync_presync_call_count` | [med/b06] pre-sync CC24 call counter, saturating at 0xFF; parallels sync_teeth_before_sync (0xF775) |
| 0xF77A | `diag_prog_id_buf` | [med/b16] 20-byte RAM staging buffer for ECU-ID/programming record; written by WriteDataByLocalId 0x81, flashed by 1229fe |
| 0xF78D | `diag_prog_id_marker` | [med/b16] validity marker byte in prog-ID buffer, set 0x5C when ID written (mirrors 0x110123) |
| 0xF78E | `kwp_lid_aa_byte12` | [low/e3_d] new 13th byte of RDLI LID 0xAA: high byte of 0xE686 or 0xFF if FD8C.9 (writer 0x12F7A4) |
| 0xF78F | `knk_oct_cell` | [med/e3_f] current load cell 0..3 |
| 0xF790 | `knk_oct_cell_changed` | [med/e3_f] bit per cylinder: cell changed since last restore |
| 0xF792 | `knk_oct_step_down` | [high/e3_f] global factor down step |
| 0xF794 | `knk_oct_step_up` | [high/e3_f] global factor up step |
| 0xF796 | `knk_oct_up_timer` | [med/e3_f] countdown between up steps (curve 0x2D4A) |
| 0xF798 | `knk_oct_down_timer` | [med/e3_f] countdown between down steps (curve 0x2D42) |
| 0xF79A | `knk_oct_learn_timer` | [med/e3_f] [4] word, per-cylinder learn pacing (curve 0x2D22) |
| 0xF7A2 | `knk_oct_recover_timer` | [med/e3_f] [4] word, per-cylinder recovery pacing (curve 0x2D12) |
| 0xF7AA | `lib_frac_y_num` | [high/os] Y interp numerator |
| 0xF7AC | `lib_frac_y_den` | [high/os] Y interp denominator |
| 0xF7AE | `lib_frac_x_num` | [high/os] X interp numerator |
| 0xF7B0 | `lib_frac_x_den` | [high/os] X interp denominator |
| 0xF7B6 | `tbl_saved_rpm_row` | [final/zz_resolved] saved RPM-axis row index (written 0x13E778), reused by the knock tables |
| 0xF7B8 | `lib_rand_seed` | [high/e3_j] 32-bit LCG seed of lib_rand 0x13ECF4 (x1103515245+12345), initial value from cal 0x3544 |
| 0xF7BA | `lib_rand_seed_hi` | [high/b39] [os] high 16 bits of 32-bit LCG PRNG state (low word at 0xF79C) |
| 0xF7BC | `can_tps_tx_word` | [low/b13] 16-bit TPS/network value staged for TX (compared to cal 0x2FC4) |
| 0xF7BE | `vss_can_speed_raw` | [low/q_io] vehicle speed received on CAN object 4 (0.01 km/h?); only when cal 0x341.6=1 |
| 0xF7C0 | `can_tps_lo_thr` | [low/b13] TPS lower validity threshold (word) |
| 0xF7C2 | `can_tps_hi_thr` | [low/b13] TPS upper validity threshold (word) |
| 0xF7C4 | `can_lamp_pending` | [low/b13] pending lamp-command flag consumed by 0x11BB34 |
| 0xF7C6 | `can_buf_cfg` | [med/b13] work buffer for config/data primitives passed to can_if_handler (0x11A1EC) |
| 0xF7D6 | `can_smb_state` | [med/b13] app state machine B state (0 / 0x20) |
| 0xF7D8 | `can_smc_state` | [med/b13] app state machine C state (0 / 0x20) |
| 0xF7DA | `can_nm_state` | [med/b13] NM handler state (0 / 0x10 / 0x20) |
| 0xF808 | `can_tps_out_word` | [low/b13] TPS output value published to TX frame 7 (0x11B8EE) |
| 0xF80A | `can_task2_buf` | [med/b13] command buffer processed by os_task2_can (0x11A12A) |
| 0xF822 | `can_rx_dlc` | [low/b13] received frame data length used by can_rx_poll_fifo (0x11A71A) |
| 0xF824 | `can_buf_rx` | [med/b13] work buffer for RX indication primitives to can_if_handler |
| 0xF834 | `can_rx_check_state` | [low/b13] output state byte set by can_rx_check_obj (0x11A7D4) |
| 0xF836 | `can_drv_state` | [med/b13] CAN driver state (0=closed, 0x20=open) |
| 0xF846 | `can_if_state` | [med/b13] CAN interface/transport state (0 / 0x20) |
| 0xF848 | `can_obj_dlc_tbl` | [low/b13] per-object stored DLC/length table (stride 10 bytes) used by interface layer |
| 0xF890 | `idle_actuator_cmd` | [med/sensors_idle_ac] command passed to stepper positioning |
| 0xF89C | `idle_stepper_step_interval` | [low/b08] CC19 stepper step interval added to CC19 compare |
| 0xF8A6 | `eep_write_counter` | [high/nvm] u32 monotonic snapshot counter (newest = highest) |
| 0xF8A8 | `eep_write_counter_hi` | [high/e3_k] high word of the u32 snapshot counter eep_write_counter 0xF8A6 |
| 0xF8AA | `eep_counter_complement` | [high/nvm] u32 footer value = 0x5CB4A746 - counter |
| 0xF8AC | `eep_counter_complement_hi` | [high/e3_k] high word of the footer value eep_counter_complement 0xF8AA (0x5CB4 - counter_hi - borrow) |
| 0xF8AE | `eep_active_data_ptr` | [high/e3_k] u32 pointer to the discrete record area of the live snapshot (= base+0x1F2), 0 if no valid snapshot |
| 0xF8B0 | `eep_active_data_ptr_hi` | [med/b15] high/page-cross part paired with eep_active_data_ptr (f892) |
| 0xF8B2 | `eep_desc_cursor` | [med/nvm] descriptor-table walk cursor during save/restore |
| 0xF8B4 | `cc7_high_time` | [med/b10] CC7/P2.7 captured high duration (T1 counts) |
| 0xF8B6 | `cc7_low_time` | [med/b10] CC7/P2.7 captured low duration (T1 counts) |
| 0xF8B8 | `immo_line_sample_reg` | [high/immo_full] 16-bit shift register of P2.10 immo-line samples (CC27 ISR) |
| 0xF8BA | `crank_freq_ring` | [low/b08] CC4/CC20/CC30 period ring buffer base (8 words) |
| 0xF8CA | `crank_freq_in_period` | [med/crank_isr] frequency input period (CC4/20/30) |
| 0xF8CC | `crank_freq_prev` | [med/b08] previous CC4/CC20/CC30 capture timestamp |
| 0xF8CE | `crank_cc6_period` | [med/crank_isr] CC6 input period (8-edge avg) |
| 0xF8D0 | `crank_cc6_eng_ref` | [med/crank_isr] engine period sum over same window |
| 0xF8D2 | `knk_window_start_ticks` | [high/ignition] window start 1/16 tooth |
| 0xF8D4 | `knk_window_end_ticks` | [high/ignition] window end 1/16 tooth |
| 0xF8D6 | `out_dash_pulse_ctr` | [low/b08] CC28 emitted pulse counter (pulse-train mode) |
| 0xF8D8 | `pwm0_freq_lo` | [low/b20] PWM ch0 frequency setpoint low word (Hz) |
| 0xF8DA | `pwm0_freq_hi` | [low/b20] PWM ch0 frequency setpoint high word |
| 0xF8DC | `pwm0_freq_prev_lo` | [low/b20] PWM ch0 previous frequency low word |
| 0xF8DE | `pwm0_freq_prev_hi` | [low/b20] PWM ch0 previous frequency high word |
| 0xF8E0 | `pwm0_period` | [med/b10] PWM0 period value -> PP0 |
| 0xF8E2 | `pwm0_width_delta` | [med/b10] PWM0 width offset: PW0 = period - this |
| 0xF8F0 | `crank_t1_ovf` | [high/crank_isr] T1 overflow extension |
| 0xF8F2 | `crank_t8_ovf` | [high/crank_isr] T8 overflow extension |
| 0xF8FC | `out_driver_status_raw` | [med/b09] raw status word read from SPI smart driver, debounced by trap 0x62 |
| 0xF8FE | `out_driver_status_deb` | [med/b09] debounced SPI smart-driver status bits (output of trap 0x62) |
| 0xF900 | `out_driver_fault` | [med/b09] per-output latched fault status from SPI smart driver (bit per channel: open-load/short) |
| 0xF904 | `spi_driver_status` | [med/b10] SPI low-side driver status accumulator (reset by hw_spi_diag_reset) |
| 0xF906 | `out_diag_enable_mask` | [med/b12] SPI output-driver per-channel enable/diag command word, built by out_diag_build_cmd, used as AND-mask in debounce |
| 0xF908 | `out_diag_active` | [med/b09] per-output active-measurement/diagnostic-result word, cleared at sequence start (0x116E82) |
| 0xF90A | `out_driver_status_deb_cnt0` | [low/b09] debounce down-counter for status bit 0x100, reload 0x178 |
| 0xF90C | `out_driver_status_deb_cnt1` | [low/b09] debounce down-counter for status bit 0x1000, reload 0x178 |
| 0xF90E | `out_driver_status_deb_cnt2` | [low/b09] debounce down-counter for status bit 0x4000, reload 0x178 |
| 0xF910 | `out_driver_status_deb_cnt3` | [low/b09] debounce down-counter for status bit 0x400, reload 0x178 |
| 0xF912 | `ign_diag_f8f6` | [low/b10] ignition-diag value (-1 = ok guard) used by coil diag and fault debounce |
| 0xF922 | `knk_integrator_adc` | [high/ignition] A/D ch2 injection result: knock integrator output |
| 0xF924 | `adc_batt_snap` | [med/q_io] CC26-ISR snapshot of ADC ch8 battery, reference for O2 heater resistance ratio |
| 0xF926 | `adc_ch0_snap` | [med/q_io] CC26-ISR snapshot of ADC ch0 (O2 heater-1 feedback) for heater resistance calc |
| 0xF928 | `adc_ch1_snap` | [med/q_io] CC26-ISR snapshot of ADC ch1 (O2 heater-2 feedback) |
| 0xF92A | `adc_ign_key_volt_copy` | [high/q_os_rest] [high/os] CC26 ISR copy of 0xF97E (ignition key voltage, masked 0x3FF) used for the ignition-off debounce |
| 0xF92C | `adc_map_crank_sample` | [high/sensors_idle_ac] crank-synchronous MAP sample (ch9) |
| 0xF92E | `ign_dwell_time` | [high/crank_isr] dwell time, T1 ticks |
| 0xF930 | `ign_coil_a_test_on` | [low/b07] coil A actuator-test pulse on-time (T1 ticks) |
| 0xF932 | `ign_coil_a_test_off` | [low/b07] coil A actuator-test pulse off/period (T1 ticks) |
| 0xF934 | `ign_coil_diag_thresh` | [med/b10] ign-coil diagnostic threshold words F918..F91E (from cal 0x2758) |
| 0xF948 | `ign_coil_a_adv16` | [med/crank_isr] coil A advance <<4 |
| 0xF94A | `ign_coil_a_spark_pos` | [med/b07] coil A spark position: high byte = whole-tooth offset from anchor, used to arm CC1 spark compare |
| 0xF94C | `ign_coil_a_anchor_tooth` | [high/crank_isr] coil A anchor tooth (90/30) |
| 0xF94E | `ign_coil_a_ref_tooth` | [high/crank_isr] coil A spark reference tooth (19/79) |
| 0xF950 | `ign_dwell_a_used` | [med/crank_isr] coil A dwell actually used (min with 180 deg) |
| 0xF954 | `ign_coil_a_dwell_save` | [low/b07] coil A dwell/spark bookkeeping word saved by dwell-start state |
| 0xF956 | `ign_coil_b_adv16` | [med/b07] coil B advance <<4 (analog of ign_coil_a_adv16 0xF92C) |
| 0xF958 | `ign_coil_b_spark_pos` | [med/b07] coil B spark position: high byte = whole-tooth offset from anchor, used to arm CC2 spark compare |
| 0xF95A | `ign_coil_b_anchor_tooth` | [high/crank_isr] coil B anchor tooth (0/60) |
| 0xF95C | `ign_coil_b_ref_tooth` | [high/crank_isr] coil B spark reference tooth (49/109) |
| 0xF95E | `ign_dwell_b_used` | [high/b07] coil B dwell actually used (min of ign_dwell_time and 30-tooth time), analog of ign_dwell_a_used 0xF934 |
| 0xF964 | `ign_coil_a_dwell_start` | [med/crank_isr] T1 time of coil A dwell start |
| 0xF966 | `ign_coil_a_spark_time` | [med/crank_isr] T1 time of coil A spark |
| 0xF96A | `ign_coilb_test_time` | [low/b08] coil B test-pulse CC2 start timestamp |
| 0xF96C | `ign_coil_b_spark_time` | [low/crank_isr] T1 time of coil B spark |
| 0xF974 | `adc_track_min` | [low/b10] A/D min tracker (init 0x3FF) |
| 0xF976 | `adc_track_max` | [low/b10] A/D max tracker (init 0x3FF) |
| 0xF978 | `inj_pw_delta` | [med/crank_isr] in-flight PW correction |
| 0xF97A | `inj_extra_pulse_2` | [low/crank_isr] extra pulse length |
| 0xF97C | `inj_prime_pw_2` | [med/crank_isr] simultaneous start/prime pulse length |
| 0xF97E | `inj_start_ofs_a` | [med/crank_isr] start offset teeth [4] (mode FD66.4) |
| 0xF982 | `inj_start_ofs_b` | [med/crank_isr] start offset teeth [4] |
| 0xF986 | `inj_pw_a` | [high/crank_isr] injector PW set A [4], 4 us |
| 0xF98E | `inj_pw_b` | [high/crank_isr] injector PW set B [4], 4 us |
| 0xF996 | `adc_scan_buf` | [high/os] ADC scan results, ch n at 0xF998-2n (PEC0) |
| 0xF99A | `adc_ign_key_volt` | [high/q_os_rest] [high/os] ADC channel 13 result = ignition/key-line voltage (10-bit); CC26 1 ms ISR debounces it vs 0x8E into FD62.4 (ignition-off detect) |
| 0xF99C | `adc_ch12_thresh_in` | [low/q_io] ADC ch12 = option-gated 2.25V thresholded digital-level input (alt spark map select) |
| 0xF99E | `adc_ch11_iat` | [high/sensors_idle_ac] ADC ch11 intake air temperature |
| 0xF9A0 | `adc_ch10_ac_pressure` | [high/sensors_idle_ac] ADC ch10 A/C pressure sensor, ECU pin 18 |
| 0xF9A2 | `adc_ch9_map` | [high/sensors_idle_ac] ADC ch9 MAP |
| 0xF9A4 | `adc_ch8_battery` | [high/sensors_idle_ac] ADC ch8 battery voltage (28.2 mV/count) |
| 0xF9A6 | `adc_ch7_o2_up` | [high/q_io] ADC ch7 = UPSTREAM/pre-cat/closed-loop-control O2 sensor (desc 0x5E4A -> 0xE40E -> E15E); drives rich/lean switch vs cal 0x34E. (Corrects prior 'second O2' label) |
| 0xF9A8 | `adc_ch6_coolant` | [high/sensors_idle_ac] ADC ch6 coolant temperature |
| 0xF9AA | `adc_ch5_o2_down` | [high/q_io] ADC ch5 = DOWNSTREAM/post-cat/catalyst-monitor O2 sensor (desc 0x5E5C -> 0xE408 -> E15D); used in cat-test branch vs cal 0x15FE/0x15FF. (Corrects prior 'upstream' label) |
| 0xF9AC | `adc_ch4_tps` | [high/sensors_idle_ac] ADC ch4 throttle position |
| 0xF9AE | `adc_ch3_coil_fb` | [med/q_io] ADC ch3 = ignition coil primary/flyback feedback, sampled around coil edges -> 0xF954/0xF956/0xF958 |
| 0xF9B2 | `adc_ch1_o2htr_fb2` | [med/q_io] ADC ch1 = O2 heater-2 current/voltage feedback (snap 0xF90C; heater resistance, DTC 0x2B) |
| 0xF9B4 | `adc_ch0_o2htr_fb1` | [med/q_io] ADC ch0 = O2 heater-1 current/voltage feedback (snap 0xF90A; desc 0x5E88 -> 0xE414; heater resistance, DTC 0x29) |
| 0xF9B6 | `adc_batt_avg` | [high/sensors_idle_ac] battery ch8 4-sample average |
| 0xF9B8 | `adc_ch13_key_avg4` | [final/zz_resolved] 4 ms average of A/D ch13 (key voltage) |
| 0xF9BA | `adc_inject_req` | [high/os] ADC injection request mask |
| 0xF9BC | `adc_scan_start_t1` | [med/os] T1 timestamp of last ADC scan start |
| 0xF9C0 | `crank_map_sync_filt` | [med/crank_isr] filtered synchronous MAP sample |
| 0xF9C2 | `map_adc_hist2` | [high/b10] MAP A/D history (oldest of 3) |
| 0xF9C4 | `map_adc_hist1` | [high/b10] MAP A/D history (middle of 3) |
| 0xF9C6 | `map_adc_latest` | [high/b10] MAP A/D latest 10-bit sample |
| 0xF9C8 | `adc_inject_cur` | [high/os] current injection descriptor ptr |
| 0xF9CE | `crank_seg30_hist` | [med/crank_isr] 6 x 30 deg segment times of last 180 deg |
| 0xF9DE | `crank_seg30_gap_x2` | [med/b06] 30 deg segment time scaled x2 across the missing-tooth gap |
| 0xF9E0 | `crank_seg30_times` | [med/crank_isr] 30 deg segment times 0xF9C4,F9CA..F9D4 (0.5 us) |
| 0xF9E2 | `crank_seg30_capprev` | [high/b06] previous CAPREL (T5) capture used to difference 30 deg segment times |
| 0xF9E4 | `crank_seg30_ovfprev` | [high/b06] previous T5 overflow count paired with crank_seg30_capprev |
| 0xF9E6 | `crank_seg30_ca` | [high/b06] 30 deg segment time slot (element of crank_seg30_times) |
| 0xF9E8 | `crank_seg30_cc` | [high/b06] 30 deg segment time slot written with the ADC-trigger segment |
| 0xF9EA | `crank_seg30_ce` | [high/b06] 30 deg segment time slot (also written x3 across the gap) |
| 0xF9EC | `crank_seg30_d0` | [high/b06] 30 deg segment time slot written with the ADC-trigger segment |
| 0xF9EE | `crank_seg30_d2` | [high/b06] 30 deg segment time slot |
| 0xF9F2 | `crank_t180_lo` | [high/crank_isr] 180 deg period low word, 4 us ticks |
| 0xF9F4 | `crank_t180_hi` | [high/crank_isr] 180 deg period high word |
| 0xF9F6 | `crank_seg_start_lo` | [high/crank_isr] T1 time at last segment tooth (low) |
| 0xF9F8 | `crank_seg_start_hi` | [high/crank_isr] extended T1 time at last segment tooth |
| 0xF9FE | `crank_phase_input_angle` | [med/crank_isr] P8.1 edge angle in degrees |
| 0xFA00 | `crank_t0_at_seg1` | [med/b07] T0 (tooth counter) latched at segment 1; zero reference for CC17 phase-input angle |
| 0xFA04 | `crank_stall_tooth_timeout` | [high/b33] per-tooth stall timeout, 4us ticks (0x208d=33.3ms default); read by CC15 crank ISR |
| 0xFA06 | `crank_tooth_period` | [high/crank_isr] last valid tooth period, T1 ticks (4 us) |
| 0xFA08 | `crank_tooth_time_prev` | [high/crank_isr] previous tooth capture time (PEC7) |
| 0xFA0A | `crank_t7_snapshot` | [high/crank_isr] T7 value for stall watchdog |
| 0xFA0C | `crank_stall_ovf_count` | [high/crank_isr] T5 overflows without tooth |
| 0xFA0E | `crank_t5_ovf` | [high/crank_isr] T5 overflow extension |
| 0xFA10 | `crank_gap_edge_time` | [med/crank_isr] T1 time of last edge (gap mode) |
| 0xFA12 | `crank_t4_delay` | [med/crank_isr] T4 reload for PEC ordering delay (init 3) |
| 0xFA14 | `crank_tooth_time` | [high/crank_isr] latest CC15 tooth capture (PEC1) |
| 0xFA16 | `crank_tooth_period_sync` | [high/crank_isr] valid tooth period used by sync/gap code |
| 0xFA18 | `sync_abort_count` | [high/crank_isr] count of stalls/sync aborts |
| 0xFA1A | `sync_gap_ratio` | [med/crank_isr] gap*256/previous period |
| 0xFA1C | `sync_gap_ratio_max` | [med/crank_isr] copy of cal 0x2F64 |
| 0xFA1E | `sync_tooth_ratio_max` | [med/crank_isr] copy of cal 0x2F66 |
| 0xFA20 | `sync_tooth_ratio` | [med/crank_isr] T(n-1)*256/T(n-2) |
| 0xFA22 | `out_dash_cc28_high` | [low/b08] CC28 current output high-time (live) |
| 0xFA24 | `out_dash_cc28_period` | [low/b08] CC28 current output period (live) |
| 0xFA26 | `out_dash_cc28_update_ms` | [low/b08] ms timestamp of last CC28 gauge update (1 s cadence) |
| 0xFA2A | `can_lamp_active_arr` | [low/b13] per-lamp active flags (5 bytes) used by lamp manager |
| 0xFC16 | `boot_key_adc_cnt` | [high/b02] AN13 sample down-counter (reload 8) |
| 0xFC17 | `cks_prog_region_idx` | [high/b02] current region index of program-area CRC check |
| 0xFC18 | `cks_cal_region_idx` | [high/b02] current region index of cal-area CRC check |
| 0xFC19 | `boot_mode_flag` | [high/diag_comm_boot] 0x10=run app, 0x20=security granted/programming, 0x30=boot loop |
| 0xFC1D | `kwp_resp_sid` | [high/diag_comm_boot] response SID byte: 0x7F neg, 0x67 (0x27+0x40), 0x71 (0x31+0x40) |
| 0xFC1E | `kwp_req_subfn` | [med/diag_comm_boot] saved request sub-function/type byte |
| 0xFC1F | `kwp_resp_byte0` | [high/diag_comm_boot] first response data byte / NRC code when fc1d==0x7F |
| 0xFC20 | `kwp_resp_byte1` | [med/diag_comm_boot] response data byte 1 (e.g. seed/key byte) |
| 0xFC21 | `kwp_resp_byte2` | [med/diag_comm_boot] response data byte 2 |
| 0xFC22 | `kwp_resp_byte3` | [med/diag_comm_boot] response data byte 3 |
| 0xFC23 | `kwp_resp_byte4` | [high/b16] response/request data byte 4 (fc1d+6) |
| 0xFC24 | `kwp_resp_byte5` | [high/b16] response/request data byte 5 (fc1d+7) |
| 0xFC25 | `kwp_resp_byte6` | [high/b16] response/request data byte 6 (fc1d+8) |
| 0xFC27 | `boot_flash_byte_buf` | [high/b00] 1-byte source buffer for boot_flash_write_byte / progrec marker (overlaps response byte 10) |
| 0xFC5C | `kwp_resp_ready` | [high/b00] KWP message length: request length on entry to dispatcher, response length (bytes from fc1d) on output |
| 0xFC5D | `kline_init_state` | [high/diag_comm_boot] K-line slow-init state machine state (0..15) |
| 0xFC5E | `kline_sample_acc` | [high/b01] 5-baud sample accumulator: low nibble = P3.7 high count, high nibble = P3.11 high count (also idle-line level) |
| 0xFC5F | `kline_5baud_bitidx` | [high/b01] 5-baud decode: low nibble bit index 0..9, high nibble sample count within bit |
| 0xFC60 | `kline_5baud_addr_k` | [high/b01] 5-baud address byte decoded from P3.11 (RXD0); inverted copy sent as ack |
| 0xFC61 | `kline_5baud_addr_p37` | [high/b01] 5-baud address byte decoded from P3.7; must equal fc60 |
| 0xFC62 | `kline_session_presc` | [high/b01] session timeout prescaler, 4 ms ticks, reload 0x3F (256 ms) |
| 0xFC63 | `kline_session_timeout` | [high/b01] session timeout in 256 ms units (0x14 = 5.12 s, 1 = 256 ms); 0 -> session end |
| 0xFC64 | `kline_p2_timing` | [med/diag_comm_boot] computed P2/inter-byte timing for the detected baud |
| 0xFC65 | `kline_rx_byte` | [med/b01] last handshake byte received by ASC0 rx states 1/3 (0x55 sync / keybyte checks) |
| 0xFC66 | `asc0_rx_state` | [high/diag_comm_boot] index into rx handler table 0x3BA (0..6) |
| 0xFC67 | `asc0_tx_state` | [high/diag_comm_boot] index into tx handler table 0x3C8 (0..7) |
| 0xFC68 | `kline_fc68` | [low/b01] set to 0x0F when app has more response data (FD06.7) before state 15; consumer not traced in this batch |
| 0xFC6A | `kwp_obd_src_addr` | [med/b02] ECU source address sent in OBD (fdfe.2) mode, written by app 0x12432E |
| 0xFC6C | `boot_key_adc_sum` | [high/b02] sum of AN13 samples (8 per average) |
| 0xFC6E | `boot_key_adc_avg` | [med/b02] average of 8 AN13 (key voltage) samples, 10-bit raw; <0x8E = key off |
| 0xFC78 | `cks_memcheck_flags` | [high/b00] memory CRC engine (0x2810) state, not transport protocol: 0x1000/0x800/0x2000/0x400 boot start/run/done/match; 0x80/0x40/0x100/0x20 app; 0x4/0x2/0x8/0x1 cal |
| 0xFC7A | `cks_prog_crc` | [high/b02] program-area CRC-16/A001 accumulator (init word at 0x110070) |
| 0xFC7C | `cks_boot_crc` | [high/b02] boot-block CRC accumulator (init word at 0x3FE6) |
| 0xFC7E | `cks_cal_crc` | [high/b02] cal-area CRC accumulator (init word at cal 0x005A) |
| 0xFC80 | `cks_prog_addr` | [high/b02] dword current address of program CRC check |
| 0xFC84 | `cks_boot_addr` | [high/b02] dword current address of boot CRC check |
| 0xFC88 | `cks_cal_addr` | [high/b02] dword current address of cal CRC check |
| 0xFC8C | `flash_op_addr` | [high/b02] dword flash target address (logical in, converted to write window 0x14xxxx) |
| 0xFC90 | `flash_op_src` | [high/b02] near pointer to source data for flash program |
| 0xFC92 | `flash_op_len` | [high/b02] byte count for flash program; after failure, bytes done |
| 0xFC96 | `os_ms_counter` | [high/b02] 1 ms counter (boot loop T1 tick or app CC26); used for K-line gap timing |
| 0xFC98 | `boot_div4_cnt` | [high/b02] boot loop 1 ms->4 ms divider (reload 4) |
| 0xFC9A | `boot_div8_cnt` | [high/b02] boot loop 4 ms->8 ms divider (reload 2) |
| 0xFC9C | `boot_unused_cnt128` | [high/b02] 4 ms counter reload 0x20, never read (vestigial) |
| 0xFC9E | `boot_unused_cnt1s` | [high/b02] 4 ms counter reload 0xFA, never read (vestigial) |
| 0xFCA0 | `boot_t1_last` | [high/b02] T1 value of last 1 ms tick |
| 0xFCA2 | `boot_unused_fca2` | [high/b02] set to 1 by boot_main_loop, never read |
| 0xFCA6 | `kwp_sec_retry_delay` | [high/b00] security-access retry delay countdown (1250 ticks); loaded on session start if cal 0x7FF0 != 0xFF and on every sendKey; requestSeed refused while nonzero; decremented by boot 0x3230 |
| 0xFCA8 | `boot_reset_selftest_status` | [high/e3_a1] reset self-test result r15: bit0 WDTR, bit1 int RAM, bit2 ext RAM, bit4 byte lanes EFxx, bit10 byte lanes EExx (variant B); E3 no longer writes 0xFCAA |
| 0xFCAC | `kline_rx_timestamp` | [med/diag_comm_boot] timestamp of last rx byte (for P2/P3 timeout) |
| 0xFCB0 | `boot_erase_status` | [high/b00] flash erase action status for routine 0x81 option 1: 1 running, 2 ok, 4 cal/EEPROM erase failed, 8 program erase failed |
| 0xFCB1 | `boot_memcheck_status` | [high/b00] routine 0x82 memory CRC check status: 1 running, 2 pass, 4 calibration CRC bad, 8 application CRC bad |
| 0xFCB2 | `boot_post_resp_action` | [high/b00] deferred action after response (0x624): 1 erase, 2 run RAM routine 0xE014, 3 clear FD06.8 |
| 0xFCB6 | `kwp_seed_w0` | [med/b01] security seed word 0 (kwp_get_seed) |
| 0xFCB8 | `kwp_seed_w1` | [med/b01] security seed word 1 (kwp_get_seed) |
| 0xFCBA | `kwp_key1_tmp0` | [med/b01] level-1 key calculation intermediate |
| 0xFCBC | `kwp_key1_tmp1` | [med/b01] level-1 key calculation intermediate |
| 0xFCBE | `kwp_key1_exp_hi` | [high/b01] expected level-1 key, high word (compared by 0x1534) |
| 0xFCC0 | `kwp_key1_exp_lo` | [high/b01] expected level-1 key, low word |
| 0xFCC2 | `kwp_key1_mix_in` | [high/b01] input word of level-1 mixing steps 0x1558/0x15DA |
| 0xFCC4 | `kwp_key1_mix_out` | [high/b01] output word of level-1 mixing steps 0x1558/0x15DA |
| 0xFCC6 | `kwp_key_w0` | [med/diag_comm_boot] security key word 0 (kwp_key_algo) |
| 0xFCC8 | `kwp_key_w1` | [med/diag_comm_boot] security key word 1 |
| 0xFCCA | `kwp_key_w2` | [med/diag_comm_boot] security key word 2 (XOR-combined result) |
| 0xFCCC | `kwp_key_w3` | [med/diag_comm_boot] security key word 3 (XOR-combined result) |
| 0xFCD0 | `flash_unlock_key` | [high/nvm] 4-byte 65 AC F0 5A unlock written before flash program, cleared after |
| 0xFCD1 | `flash_unlock_key_1` | [med/b16] flash unlock key sequence byte 1 (0x96), part of flash_unlock_key word at fcd0 |
| 0xFCD2 | `flash_write_key_hi` | [high/b00] flash write enable key byte 1, must be 0xF0 (from erase request byte 4) else 0x2E70 executes srst |
| 0xFCD3 | `flash_write_key_lo` | [high/b00] flash write enable key byte 2, must be 0x5A (from erase request byte 5) |
| 0xFCD6 | `kline_isr_regbank` | [high/b02] register bank (CP) of ASC0 ISRs, 0xFCD6-0xFCF5: RL0 count, RH0 prev byte, RL1 last byte, RH1 checksum, r2 buf ptr |
| 0xFD00 | `os_task_pending` | [high/os] pending task bit mask (bit15 = highest priority) |
| 0xFD02 | `os_task_enable` | [high/os] task enable mask (0xFFFF after init) |
| 0xFD04 | `os_task_overrun` | [high/os] task overrun flags (activated while pending) |
| 0xFD06 | `boot_mode_bits` | [high/b00] .4 boot loader active (set 0x3246; NOT app-present), .6 stopCommunication requested, .8 entered boot from app via requestSeed, .9 post-response action pending, .13 rx frame complete, .14 cleared by trap 0x61 |
| 0xFD08 | `kline_rx_flags` | [high/b02] .0 frame reception in progress |
| 0xFD0A | `diag_session_flags` | [high/b00] .0 seed issued, .1 level 0x82 unlocked (programming), .2 cal+EEPROM erased ok, .3 program erased ok, .4 erase done this session, .5 post-erase CRC verified, .6 security access entered, .7 erase incl. program area, .8 level 0xFE unlocked |
| 0xFD0C | `immo_line_flags` | [med/immo_full] immo bit-engine/line sample flags |
| 0xFD0E | `immo_flags` | [high/immo_full] central immo flags: 0x200 rx-arm, 0x40 got-code, 0x80 mismatch, 0x400 learned, 0x10 authorized, 0x1000 compare-fail, 0x1/0x2/0x4 decode |
| 0xFD12 | `immo_notauth_lamp_flag` | [high/immo_full] bit0x8000 set by immo_propagate_runflag when immo not authorized; read only by immo_lamp_driver |
| 0xFD18 | `immo_comm_flags` | [med/b15] immo/diag comm sub-state flags (bit1 comm active, bit2/4 relearn, bit6 lamp, bit7) |
| 0xFD1A | `fuel_cut_flags` | [med/b34] fuel-cut flags: .0 overrun cut, .7 rev-limit cut, .8 flood clear |
| 0xFD1C | `sys_mode_fd1e` | [low/b15] [low/diag] mode/state word used by immo init and KWP comm-control reset |
| 0xFD24 | `idle_stepper_flags` | [low/b08] CC19 stepper control flags (.14 selects move path) |
| 0xFD26 | `out_dash_src_flag` | [low/b08] .8 selects dash gauge source (engine value vs calibrated default) for CC28 |
| 0xFD38 | `diag_status_word2` | [med/b29] diagnostic monitor status: .0 slow latch, .8 MIL, .10-.15 group summaries |
| 0xFD42 | `fuel_start_flags` | [low/b31] [low/fuel] start/after-start/restart state word (bits 0..6 class, 7/8 cool SM, 9..13 restart) |
| 0xFD44 | `eep_flags_fd48` | [low/b15] EEPROM status flags; bit3 tested in immo key-on manager |
| 0xFD46 | `fuel_film_flags` | [med/b34] fuel/wall-film state: .0 base valid, .1 common valid, .2 prime valid, .3 resume done, .4 run, .5 small pulse, .6 angle valid, .7 min-clamp, .8 start, .9 as-film, .10/.11 accel/decel dir, .12 film reset, .13 power-on, .14 rpm gate, .15 tip-in |
| 0xFD4E | `can_status_flags` | [low/b13] CAN status/handshake bit word (per-channel active, lamp latch guards, TPS range) |
| 0xFD52 | `eep_status_flags` | [med/nvm] EEPROM health flags (0x1000 CRC-ok, 0x2000/0x4000 err/virgin, 0x0800 range err) |
| 0xFD56 | `ssc_state_flags` | [med/b08] SSC/SPI driver state word: .15 dispatch busy, .14 transfer in progress, .10/.1 device requests |
| 0xFD60 | `ign_coil_dwell_flags` | [med/b07] coil dwell/spark-guard state flags: coil A .0/.1/.2/.9, coil B .4/.5/.6/.14 (CC8/CC9 guard armed, re-anchor state) |
| 0xFD64 | `out_dash_flags` | [low/b08] CC28 dashboard output mode flags: .11 pulse mode, .12/.13 gauge-source select |
| 0xFD66 | `flags_fd66` | [high/e3_c] [e3_c] E3 flag word: .2 CAN2 first frame, .3 CRO pending, .4 DTO sent, .5 CCP session active, .6 CAN2 bus-off, .7 STORE req, .8 RESUME req, .9 RESUME restore pending (.0/.1/.10 other code) |
| 0xFD68 | `eng_throttle_flags` | [low/b34] throttle/sync flags: .5 closed throttle, .6 full throttle, .7 running/synced |
| 0xFD6A | `immo_status_word` | [high/immo_full] bit0x400=authorize copy of fdfc.0; bit0x8000=engine-run/fuel-pump enable latch (set in engine_run_gate) |
| 0xFD6C | `diag_lamp_status` | [low/b15] diag/telltale status word; bit4 = immo fault indicator |
| 0xFD70 | `diag_monitor_enable_flags` | [high/e3_g] E3: bits 0/1/4/5/6/7 = per-monitor enable (fuel system/misfire/mon A/catalyst/mon E/O2 sensor) copied from cal 0x140 by 0x1330E6; bit 3 = alternate-threshold select (set 0x1330E6, cleared 0x1330E2). Ported name diag_flags_fd74 kept the E2 word |
| 0xFD76 | `status_fd7a` | [low/b15] [low/diag] status word; bit8 mirrors ff_capture_flags(fdd2) bit2 |
| 0xFD98 | `dtc_status_array_2` | [med/diag_comm_boot] base of fault-status bit words (indexed by table 0x111178); confirmed copies at 0xFDE4/FDE8/FDEC/FDF0 |
| 0xFDA0 | `nvm_reset_req_word` | [low/b32] scratch: current NV reset-request mask word processed in nvm_reset_request_dispatch |
| 0xFDA2 | `nvm_reset_req_snapshot` | [low/b32] 4-word snapshot of app reset-request table 0x10AE14 |
| 0xFDAA | `os_task_pending_hi` | [high/e3_a2] NEW E3: second OS pending-task word; bits 15..0 -> task table 0x1106E6+4i, dispatched after FD00 is empty; clear mask table 0x11078E |
| 0xFDAC | `os_task_enable_hi` | [high/e3_a2] NEW E3: enable mask for os_task_pending_hi (set to 0xFFFF at 0x118220) |
| 0xFDAE | `os_task_overrun_hi` | [high/e3_a2] NEW E3: overrun mask for os_task_pending_hi (bor FDAE.n,FDAA.n idiom) |
| 0xFDB0 | `ssc_req_mask` | [med/b08] SSC/SPI device request/priority bitmask; tx ISR LZCOUNTs high byte, callbacks set/clear per-device bits |
| 0xFDB6 | `out_diag_state_a` | [high/b09] per-output busy/drive shadow bits group A (bit8 lamp, bit9 output, bit14 fan high) |
| 0xFDB8 | `io_p2_debounced` | [med/os] debounced P2 inputs (mask 0x3A8) |
| 0xFDC4 | `crank_intake_flags` | [low/b34] per-cylinder intake-window markers (.0-.3) triggering load capture |
| 0xFDC6 | `inj_prime_flags` | [med/b07] injection prime/sync flags set/tested by XP1 prime states (.9/.10/.11 region) |
| 0xFDC8 | `inj_prime_disable_mask` | [med/b07] per-injector disable mask (bits 0-3) gating whether each pin is driven low in the prime pulse |
| 0xFDCA | `inj_skip_flags` | [med/b07] per-injector skip flags (bits 8-11) gating whether each pin is set high at prime end |
| 0xFDCC | `sync_status` | [high/crank_isr] crank sync flag word (.9 synced, .7 stopped, .6 abort, .15 low-speed) |
| 0xFDD0 | `nvm_block_dtc` | [med/nvm] 42-byte internal-RAM NVM block (DTC/fault & key-cycle counters, init by 0x11a00a) |
| 0xFDD2 | `ff_capture_flags` | [med/b15] [med/diag] freeze-frame capture flags; bit2 = snapshot captured |
| 0xFDD4 | `dtc_ff_control_word` | [med/b29] freeze-frame / DTC storage control bits (0x134FC0/0x135090) |
| 0xFDDA | `diag_fault_flags` | [low/b15] [low/diag] diagnostic fault flags; bit3 set when a stored fault is captured (FUN_12a26e) |
| 0xFDE4 | `dtc_status_confirmed` | [high/b29] confirmed-status word array FDE4/FDE8/FDEC/FDF0 (stride 4) |
| 0xFDE6 | `dtc_status_pending` | [high/b29] pending/aging status word array FDE6/FDEA/FDEE/FDF2 (stride 4) |
| 0xFDF8 | `immo_status2_flags` | [med/b15] immo status flags: bit0 code-integrity, bit1 penalty/locked |
| 0xFDFA | `nvm_status_word` | [med/nvm] 2-byte NVM status word (saved in group A) |
| 0xFDFC | `engine_authorize_flags` | [high/immo_full] bit0=authorized, bit1=learn-pending, bit2=disabled-mode; mirrored by e7a0-e7a5 |
| 0xFDFE | `kline_proto_flags` | [high/b00] .0 5-baud init address 0x7A (programming link, required for security access), .1 address 0xFA, .2 address 0x33 (ISO 9141/OBD) |

## Calibration items (offset; file = 0x8000 + offset)

| Address | Name | Description |
| --- | --- | --- |
| 0x005A | `cal_crc_init_word` | [high/e3_a1] init word of the calibration CRC (E3 ASCII '43' = 0x3334), pointer at 0x110462 |
| 0x005F | `sync_nocam_phase_enable` | [med/e3_b] no-cam phase guess enable read by isr_cc0_knock_window (E2 cal 0x025F, value 0x01) |
| 0x008F | `ac_init_e030` | [low/e3_c] [e3_c] value loaded into E030 on A/C init (0x1D) |
| 0x0095 | `ac_request_delay` | [med/e3_c] [e3_c] A/C on delay (0x20) |
| 0x0096 | `ac_fan_speed_thr` | [med/e3_c] [e3_c] fan request speed thresholds 0x96..0x99 |
| 0x009A | `ac_fan_hold_time` | [med/e3_c] [e3_c] fan stage-3 hold time |
| 0x009C | `ac_torque_min` | [med/e3_c] [e3_c] compressor torque clamp min (15) |
| 0x009E | `lam_cl_hold_reload_a0` | [med/e3_c] [e3_c] moved from E2 cal 0x29e (value 0x00, unchanged). [low/b14] [low/fuel] lam CL timer E043 reload, branch a (0) |
| 0x009F | `lam_cl_hold_reload_b0` | [med/e3_c] [e3_c] moved from E2 cal 0x29f (value 0x00, unchanged). [low/b14] [low/fuel] lam CL timer E043 reload, branch b (0) |
| 0x00A0 | `lam_cl_hold_reload_a1` | [med/e3_c] [e3_c] moved from E2 cal 0x2a0 (value 0x20, unchanged). [low/b14] [low/fuel] lam CL timer E042 reload (32) |
| 0x00A1 | `lam_cl_hold_reload_b1` | [med/e3_c] [e3_c] moved from E2 cal 0x2a1 (value 0x20, unchanged). [low/b14] [low/fuel] lam CL timer E042 reload (32) |
| 0x00A2 | `lam_adapt_coolant_min` | [med/e3_c] [e3_c] moved from E2 cal 0x2a2 (value 0xb8, unchanged). [med/b14] [med/fuel] min coolant (sens_coolant) to allow adaptation (184) |
| 0x00A3 | `lam_adapt_rpm32_max` | [med/e3_c] [e3_c] moved from E2 cal 0x2a3 (value 0x85, unchanged). [med/b14] [med/fuel] max RPM/32 (E169) for adaptation (133 ~= 4256 rpm) |
| 0x00A4 | `lam_adapt_load_stab` | [med/e3_c] [e3_c] moved from E2 cal 0x2a4 (value 0x10, unchanged). [med/b14] [med/fuel] max /load - predicted/ for stable-load gate (16) |
| 0x00A5 | `lam_adapt_settle_reload` | [med/e3_c] [e3_c] moved from E2 cal 0x2a5 (value 0x10, unchanged). [med/b14] [med/fuel] settle counter E088 reload (16) |
| 0x00A6 | `lam_adapt_band_start` | [med/e3_c] [e3_c] moved from E2 cal 0x2a6 (value 0x2a, unchanged). [med/b14] [med/fuel] load-band axis start (42) |
| 0x00A7 | `lam_adapt_band_start_ofs` | [med/e3_c] [e3_c] moved from E2 cal 0x2a7 (value 0x29, unchanged). [med/b14] [med/fuel] band axis start offset added to 0x2a6 (41) |
| 0x00A8 | `lam_adapt_band_width` | [med/e3_c] [e3_c] moved from E2 cal 0x2a8 (value 0x20, unchanged). [med/b14] [med/fuel] load-band width (32) |
| 0x00A9 | `lam_adapt_band_hi_limit` | [med/e3_c] [e3_c] moved from E2 cal 0x2a9 (value 0xd0, unchanged). [med/b14] [med/fuel] upper load bound for adaptation (208) |
| 0x00AA | `lam_adapt_band_gain` | [med/e3_c] [e3_c] moved from E2 cal 0x2aa (value 0x81, unchanged). [med/b14] [med/fuel] 5-byte per-band target gain (0x81 0x54 0x3f 0x32 0x2a) |
| 0x00B0 | `lam_adapt_cycle_step` | [med/e3_c] [e3_c] moved from E2 cal 0x2b0 (value 0x02, unchanged). [low/b14] [low/fuel] cell adjust step used in E7C0-cycle wrap (2) |
| 0x00B1 | `lam_adapt_band_step` | [med/e3_c] [e3_c] moved from E2 cal 0x2b1 (value 0x19, unchanged). [med/b14] [med/fuel] 5-byte per-band learn step (25 26 21 18 17) |
| 0x00B6 | `lam_adapt_band_mindelta` | [med/e3_c] [e3_c] moved from E2 cal 0x2b6 (value 0x01, unchanged). [low/b14] [low/fuel] 5-byte per-band min cell span (1 0 0 0 1) |
| 0x00BB | `lam_adapt_cycle_max` | [med/e3_c] [e3_c] moved from E2 cal 0x2bb (value 0x02, unchanged). [med/b14] [med/fuel] max value of E7C0 cycle counter (2) |
| 0x00BC | `lam_adapt_mul_change_thr` | [med/e3_c] [e3_c] moved from E2 cal 0x2bc (value 0x05, unchanged). [med/b14] [med/fuel] min mul-fit change to commit (5) |
| 0x00BD | `lam_adapt_add_change_thr` | [med/e3_c] [e3_c] moved from E2 cal 0x2bd (value 0x05, unchanged). [med/b14] [med/fuel] min add-fit change to commit (5) |
| 0x00BE | `lam_adapt_add_lo` | [med/e3_c] [e3_c] moved from E2 cal 0x2be (value 0x40, unchanged). [med/b14] [med/fuel] stored additive trim lower clamp (64) |
| 0x00BF | `lam_adapt_add_hi` | [med/e3_c] [e3_c] moved from E2 cal 0x2bf (value 0xc0, unchanged). [med/b14] [med/fuel] stored additive trim upper clamp (192) |
| 0x00C0 | `lam_adapt_mul_lo` | [med/e3_c] [e3_c] moved from E2 cal 0x2c0 (value 0x40, unchanged). [med/b14] [med/fuel] stored multiplicative trim lower clamp (64) |
| 0x00C1 | `lam_adapt_mul_hi` | [med/e3_c] [e3_c] moved from E2 cal 0x2c1 (value 0xc0, unchanged). [med/b14] [med/fuel] stored multiplicative trim upper clamp (192) |
| 0x00C2 | `lam_adapt_add_gate_lo` | [med/e3_c] [e3_c] moved from E2 cal 0x2c2 (value 0x40, unchanged). [med/b14] [med/fuel] E080 window lower bound to allow per-band learn (64) |
| 0x00C3 | `lam_adapt_add_gate_hi` | [med/e3_c] [e3_c] moved from E2 cal 0x2c3 (value 0xc0, unchanged). [med/b14] [med/fuel] E080 window upper bound (192) |
| 0x00C4 | `lam_adapt_mul_gate_lo` | [med/e3_c] [e3_c] moved from E2 cal 0x2c4 (value 0x40, unchanged). [med/b14] [med/fuel] E081 window lower bound (64) |
| 0x00C5 | `lam_adapt_mul_gate_hi` | [med/e3_c] [e3_c] moved from E2 cal 0x2c5 (value 0xc0, unchanged). [med/b14] [med/fuel] E081 window upper bound (192) |
| 0x00C6 | `lam_adapt_add_default` | [med/e3_c] [e3_c] moved from E2 cal 0x2c6 (value 0x80, unchanged). [med/fuel] default additive adaptive (128) |
| 0x00C7 | `lam_adapt_mul_default` | [med/e3_c] [e3_c] moved from E2 cal 0x2c7 (value 0x80, unchanged). [med/fuel] default multiplicative adaptive (128) |
| 0x00C8 | `lam_adapt_enable_dly_reload` | [med/e3_c] [e3_c] moved from E2 cal 0x2c8 (value 0x00, unchanged). [low/b14] [low/fuel] E04B enable-delay reload (0) |
| 0x00C9 | `lam_adapt_coolant_min2` | [med/e3_c] [e3_c] moved from E2 cal 0x2c9 (value 0xd0, unchanged). [med/b14] [med/fuel] coolant threshold gating FD14.14 in lam_adapt (208) |
| 0x00CA | `lam_adapt_band_hi_default` | [med/e3_c] [e3_c] moved from E2 cal 0x2ca (value 0x80, unchanged). [med/b14] [med/fuel] 5-byte default band upper cells (all 128) |
| 0x00CF | `lam_adapt_band_lo_default` | [med/e3_c] [e3_c] moved from E2 cal 0x2cf (value 0x80, unchanged). [med/b14] [med/fuel] 5-byte default band lower cells (all 128) |
| 0x00D4 | `lam_adapt_mul_default2` | [med/e3_c] [e3_c] moved from E2 cal 0x2d4 (value 0x00, unchanged). [low/b14] [low/fuel] default written to E7E1 by NV restore modes 1/4 (0) |
| 0x00D5 | `lam_adapt_add_default2` | [med/e3_c] [e3_c] moved from E2 cal 0x2d5 (value 0x00, unchanged). [low/b14] [low/fuel] default written to E7E0 by NV restore modes 1/4 (0) |
| 0x00D6 | `obd_m01_pid00_support` | [high/e3_d] Mode 01 PIDs 01-20 mask = 9E 3E B8 10 (E2 0x2D6) |
| 0x00DA | `obd_m01_pid20_support` | [high/e3_d] Mode 01 PIDs 21-40 mask = 80 00 00 00 (PID 0x30/0x31 coded but not advertised) |
| 0x00DE | `obd_m01_pid01_monitor_support` | [high/e3_d] PID01 byte B support bits = 0x05 |
| 0x00DF | `obd_m01_pid01_readiness_support` | [high/e3_d] PID01 byte C = 0x21 |
| 0x00E0 | `obd_m01_pid1c_obd_standard` | [high/e3_d] PID 1C = 0x06 (EOBD) |
| 0x00E1 | `obd_m01_pid13_o2_present` | [high/e3_d] PID 13 = 0x03 (B1S1, B1S2) |
| 0x00E2 | `obd_m02_pid00_support` | [high/e3_d] Mode 02 mask = 7E 38 00 00 |
| 0x00E6 | `obd_m06_tid80_support` | [high/e3_d] Mode 06 TID 0x80 mask byte = 0xF0 (TIDs 81-84) |
| 0x00E7 | `obd_m09_infotype00_support` | [high/e3_d] Mode 09 mask 0xE7-0xEA = FC 00 00 00 (INFOTYPE 01-06) |
| 0x0108 | `crank_phase_cond_min_coolant` | [med/b19] min coolant for part-load steady (96=20C) |
| 0x0109 | `crank_phase_idle_coolant_lo` | [med/b19] idle coolant window low (255=disabled here) |
| 0x010A | `crank_phase_idle_coolant_hi` | [med/b19] idle coolant window high (255) |
| 0x010B | `crank_phase_idle_cold_temp` | [med/b19] coolant thr (128=40C) for extended idle settle |
| 0x010C | `crank_phase_baro_num` | [low/b19] MAP baro compensation numerator (0) |
| 0x010D | `crank_phase_baro_den` | [low/b19] MAP baro compensation (0) |
| 0x010E | `crank_phase_map_comp_gain` | [low/b19] E2A0 MAP+E7F8 compensation gain /256 |
| 0x010F | `crank_phase_map_lo` | [med/b19] MAP steady window low (64) |
| 0x0110 | `crank_phase_map_hi` | [med/b19] MAP steady window high (255) |
| 0x0111 | `crank_phase_rpm32_lo` | [med/b19] RPM/32 steady window low (44=1408rpm) |
| 0x0112 | `crank_phase_idle_rpm_tol` | [med/b19] idle RPM/32 tolerance vs target (2) |
| 0x0113 | `crank_phase_rpm32_hi` | [med/b19] RPM/32 steady window high (125=4000rpm) |
| 0x0114 | `crank_phase_vss_max` | [med/b19] max E282 (vss nv ratio) for steady (152) |
| 0x0116 | `crank_phase_lam_hi` | [med/b19] mean-lambda-high window high (0xAA) |
| 0x0117 | `crank_phase_lam_min` | [low/b19] min lam_factor high byte (0) |
| 0x0118 | `crank_phase_drpm_max` | [med/b19] max /delta RPM/32/ vs snapshot (16) |
| 0x0119 | `crank_phase_dpw_frac` | [med/b19] max /delta PW/ as fraction /256 |
| 0x011A | `crank_phase_dadv_max` | [med/b19] max /delta advance/ (53=19.9deg) |
| 0x011B | `crank_phase_settle_events_pl` | [med/b19] settle events (x4) part-load |
| 0x011C | `crank_phase_settle_events_idle` | [med/b19] settle events (x4) idle |
| 0x011D | `crank_phase_settle_b_pl` | [low/b19] second settle length part-load (x4) |
| 0x011E | `crank_phase_settle_b_idle` | [low/b19] second settle length idle (x4) |
| 0x011F | `crank_phase_meas_events_pl` | [med/b19] measurement window events (x4) part-load =24 |
| 0x0120 | `crank_phase_meas_events_idle` | [med/b19] measurement window events (x4) idle =4 |
| 0x0121 | `crank_phase_max_retry_pl` | [med/b19] max part-load retries before give-up =10 |
| 0x0122 | `crank_phase_max_retry_idle` | [med/b19] max idle retries =10 |
| 0x0123 | `crank_phase_tester_min_coolant` | [med/b19] min coolant for tester start (96=20C) |
| 0x0124 | `crank_phase_min_rpm32` | [med/b19] min RPM/32 to allow phase flip (44=1408rpm) |
| 0x0125 | `crank_phase_min_map` | [med/b19] min MAP to allow phase flip (72) |
| 0x0126 | `crank_phase_ramp_step_num` | [low/b19] injection ramp step numerator (3 teeth) |
| 0x0127 | `crank_phase_ramp_step_den` | [low/b19] injection ramp step denominator (3) |
| 0x0128 | `crank_phase_dmap_curve` | [med/b19] max /delta MAP/ vs MAP curve |
| 0x0132 | `fuel_options` | [high/e3_g] fuel option bits; bit 3 = downstream O2 trim enable (0x13137C/0x131272), bit 4 used by 0x130812; E3 = 0x88 (trim on), E2 cal 0x335 = 0x80 |
| 0x0133 | `ign_mode2_opt_byte` | [low/b23] mode-2 idle-corr option bits (bit3 selects table branch) |
| 0x0134 | `immo_option2` | [med/immo_full] secondary immo option 0xC504, bit2 used in finalize |
| 0x0135 | `ign_knk_opts` | [med/ignition] bit0 adaptive knock +3 mode, bit2 FD26.6 input, bit6 disables cyl trim |
| 0x0136 | `crank_phase_opts` | [med/b19] phase-test option bits .1/.2/.3/.4/.6/.7 |
| 0x0137 | `knk_oct_options` | [high/e3_f] bit5 enables the E3 knock adaptation in knk_retard_control/knk_adapt_*; bit6 resets E686/cells at reset/key-on; 0x00 in S110140023A |
| 0x0138 | `diag_obd_feature_word` | [med/b28] OBD monitor feature-enable bits (bits 4/8/0x20/0x40/0x80); =0 in this cal -> non-OBD path |
| 0x0139 | `obd_iso_tx_enable` | [med/b17] flag word; bit0 enables queuing OBD responses to the comm TX path via 11a9d2 (=0 here) |
| 0x013A | `inj_seq_opts` | [low/b31] [low/inj] sequencing option bitfield (bit0/bit1 select param sets) |
| 0x013B | `cfg_opt_013b` | [high/e3_g] option byte (E2 0x33E): bit 0 = alternate ignition map switch, bit 1 = downstream O2 heater enable (0x13198A at 0x131B8E); E3 = 0xC6, E2 = 0x84. Ported name ign_altmode_enable covered bit 0 only |
| 0x013C | `out_p85_option` | [med/b22] [med/out] option byte; bit0x20 enables P8.5 aux output, bit0x40 used by extmod |
| 0x013D | `sens_opt_byte_13d` | [high/e3_h] [high/e3_h] option byte (E2 cal 0x340): bit1 selects IAT descriptor 0x112320, bit7 enables battery-scaled prime pulse; E3 value 0x02 |
| 0x013E | `immo_option_byte` | [high/immo_full] immo option word 0x1210; bit5(0x20)=1 disables immobilizer (active here) |
| 0x013F | `ac_option_bits` | [med/e3_j] option byte, E3 = 0x72 (E2 0x12): bit1 A/C pressure sensor (1); new bit5 = 1: dtc_update_mil 0x134D6C also lights the MIL (FD38.15) when FD68.9; new bit6 = 1: dtc_report_fault 0x134B7C sets FD3A.0 from FD70.9 (FD3A.0 feeds the aux lamp/state output) |
| 0x0140 | `diag_monitor_enable_mask` | [high/e3_g] E3: OBD monitor enable mask copied to FD70 by 0x1330E6 (bit7 O2 sensor mon C, bit5 catalyst, bit1 misfire, bit0 fuel system, bit4 mon A, bit6 mon E); E3 = 0xA2, E2 (cal 0x343) = 0x00 |
| 0x0141 | `immo_alt_option` | [med/b37] [med/immo] alt-immo option bits (bit1/bit2/bit4 gate learn/authorize branches); =0 in E2 |
| 0x0142 | `ign_afterstart_ect_thr` | [med/ignition] coolant-at-start threshold 0x0680/0x06D1 (and E1E5 logic) |
| 0x0143 | `pwr_mod_param_0346` | [low/b21] [low/os] parameter passed to FUN_12ff0e by power-state hooks |
| 0x0145 | `fuel_corr_e352_default` | [low/fuel] default E352 value (x256) |
| 0x0146 | `fuel_base_offset` | [low/fuel] additive base-fuel offset (x8) |
| 0x0147 | `lam_adapt_add_fast_lo` | [med/b14] [med/fuel] fast additive E080 lower clamp (0) |
| 0x0148 | `lam_adapt_mul_fast_lo` | [med/b14] [med/fuel] fast multiplicative E081 lower clamp (0) |
| 0x0149 | `lam_adapt_add_fast_hi` | [med/b14] [med/fuel] fast additive E080 upper clamp (255) |
| 0x014A | `lam_adapt_mul_fast_hi` | [med/b14] [med/fuel] fast multiplicative E081 upper clamp (255) |
| 0x014B | `lam_o2_threshold` | [high/fuel] O2 rich/lean switching threshold (46) |
| 0x014C | `knk_fallback_retard` | [high/ignition] fixed retard 14 (5.25 deg) on knock-limit/sensor fault |
| 0x014D | `ign_final_mode_opts` | [high/ignition] option bits of 0x12B8B4 (0 = normal path) |
| 0x014E | `inj_start_opts` | [med/b34] start-sequence option byte; bit4 disables sequential cyl-enable (=0) |
| 0x0150 | `ign_fixed_adv_override_opt` | [med/ignition] bits0+1: advance = E26F (dead here, region reused by patch) |
| 0x0151 | `lamp_coolant_bulbcheck_time` | [med/b19] key-on lamp bulb-check time (23 x128ms) |
| 0x0152 | `fan_coolant_on` | [med/sensors_idle_ac] 218 (~96 C) low fan; offsets 0x358/0x360/0x361/0x362/0x363/0x364/0x365 |
| 0x0153 | `fan_afterrun_on` | [med/sensors_idle_ac] 227 (~102 C) after-run fan |
| 0x0154 | `fan_coolant_off` | [med/b19] low-fan off coolant threshold (218=96.3C) |
| 0x0156 | `fan_afterrun_hyst` | [med/b19] after-run coolant hysteresis (6) |
| 0x0157 | `fan_afterrun_monitor_time` | [med/b19] after-run monitor window (12 x16.4s ~197s) |
| 0x0159 | `fan_afterrun_max_time` | [med/b19] after-run max run time (38 x16.4s ~10.4min) |
| 0x015A | `fan_afterrun_fault_time` | [med/b19] after-run run time with coolant-sensor fault (11 x16.4s) |
| 0x015B | `fan_low_off_delay` | [med/b19] low-fan off delay (3 x64ms) |
| 0x015C | `fan_low_on_delay` | [med/b19] low-fan on delay (2 x64ms) |
| 0x0161 | `lamp_coolant_on_offset` | [med/b19] lamp-on coolant offset above fan_coolant_on (+32) |
| 0x0162 | `lamp_coolant_off_offset` | [med/b19] lamp-off coolant offset above fan_coolant_on (+29) |
| 0x0163 | `fan_idle_load_vals` | [med/sensors_idle_ac] fan idle air adds 0x366..0x36A |
| 0x0169 | `lamp_coolant_rpm_thr` | [med/b19] RPM/32 threshold for FD84.8 (94=3008rpm) |
| 0x016A | `lam_purge_relearn_decr` | [low/b19] holdoff decrement while valve off (1) |
| 0x016D | `lam_purge_holdoff_time` | [med/b19] learn hold-off reload (60) |
| 0x016E | `lam_purge_relearn_time` | [med/b19] re-learn timer reload (30) |
| 0x016F | `lam_purge_open_delay_time` | [med/b19] valve open-delay reload (63 x64ms ~4s) |
| 0x0171 | `lam_purge_min_coolant` | [med/b19] min coolant to allow purge (160=60C) |
| 0x0172 | `lam_purge_min_iat` | [med/b19] min IAT to allow purge (80=10C) |
| 0x0174 | `lam_purge_idle_coolant_thr` | [med/b19] idle-purge coolant threshold (255=never) |
| 0x0175 | `lam_purge_idle_iat_thr` | [med/b19] idle-purge IAT threshold (255=never) |
| 0x0178 | `lam_purge_adapt_gain` | [med/b19] concentration adaptation gain /4096 |
| 0x0179 | `lam_purge_conc_scale` | [low/b20] purge conc scale in 126cf6 |
| 0x017A | `lam_purge_flow_scale` | [low/b20] purge flow scale factor (byte, <<8 in muldiv) |
| 0x017B | `lam_purge_partload_load_max` | [med/b19] max load (E164+E7F8) for part-load purge (255) |
| 0x017C | `lam_purge_ramp_rpm` | [med/fuel] purge fuel factor ramp rate vs RPM zoom |
| 0x0185 | `lam_purge_duty_tab` | [low/b20] purge duty/flow limit table selected by FD1C bits (126b1a) |
| 0x018A | `lam_purge_learn_step_gain` | [med/b19] learn step gain x RPM/32 (8) |
| 0x018B | `lam_purge_learn_step_max` | [med/b19] learn step clamp max (100) |
| 0x018C | `lam_purge_learn_lam_thr` | [med/b19] learn lambda-shift threshold (24) |
| 0x018D | `lam_purge_learn_lam_thr2` | [med/b19] learn lambda-shift threshold 2 x256 (24) |
| 0x0194 | `lam_purge_pwm_freq_idle` | [med/b19] purge PWM frequency idle (8) |
| 0x0195 | `lam_purge_pwm_freq_run` | [med/b19] purge PWM frequency running (20) |
| 0x0196 | `lam_purge_run_rpm32` | [med/b19] RPM/32 running threshold (9=288rpm) |
| 0x0198 | `lam_purge_idle_air_gain` | [med/b19] idle-air E316 gain (69) /256 |
| 0x0199 | `ign_base_map` | [high/ignition] base advance RPM x load (normal) |
| 0x024D | `ign_base_map_alt` | [high/ignition] base advance when FD50.8 (dormant), 63 = about TDC |
| 0x02AF | `lam_adapt_learn_deadband` | [med/b14] [med/fuel] learn deadband on /target - cell/ (3) |
| 0x02EA | `diag_m09_infotype00_support` | [med/b18] Mode09 supported INFOTYPE bitmask 0x30000000 |
| 0x0301 | `ign_base_map_fd26` | [high/ignition] base advance when FD26.6 (A/D ch0 input) |
| 0x03B5 | `ign_base_map_alt_fd26` | [high/ignition] base advance FD50.8 && FD26.6 (dormant) |
| 0x0469 | `ign_rpm_add_curve` | [high/ignition] additive advance over RPM (FD6C.6 && FD2E.B) |
| 0x047D | `ign_afterstart_corr_map` | [med/ignition] after-start correction (value-128), coolant-at-start > 0x345 |
| 0x04CE | `ign_afterstart_corr_map_cold` | [med/ignition] after-start correction, coolant-at-start <= 0x345 |
| 0x051F | `ign_coolant_corr_map` | [high/ignition] coolant x load correction (value-128) |
| 0x05B8 | `ign_base_map_fd50_0` | [high/ignition] base advance when FD50.0 (dormant, option 0x33A.7) |
| 0x066C | `fuel_ve_map` | [high/fuel] VE map RPM x MAP, factor (256+2v)/256 on base fuel |
| 0x0720 | `fuel_ve_map_alt` | [med/fuel] VE map used when FD50.9 |
| 0x07D4 | `crank_accel_a_gear_mask` | [high/e3_e] per-gear enable bitmask of channel-A scaled acceleration 0x127492 (0x3C = gears 2-5); E2 0x9D7 (E2 doc misread as 0x1D7) |
| 0x07D5 | `crank_accel_a_scale` | [med/e3_e] scale of crank_t180^2*(MAP+28) term in 0x127492 (122) |
| 0x07D6 | `crank_accel_ab_learn_gain` | [med/e3_e] slow-tracking gain of adaptives E7C4/E7C6 after first learn (16) |
| 0x07D7 | `crank_accel_c_learn_gain` | [med/e3_e] learn gain of adaptive E7C8 in 0x12786C (16) |
| 0x07D8 | `crank_accel_b_scale` | [med/e3_e] scale of crank_t180^2*(MAP+28) term in 0x12806E (116) |
| 0x07D9 | `crank_accel_de_learn_gain` | [med/e3_e] learn gain of adaptives E7CA/E7CC in 0x12806E (16) |
| 0x07DE | `dtc_reaction_hold` | [med/b21] [med/diag] limp-code 0x24 debounce reload for 0xE044 |
| 0x07DF | `pwr_run_delay_init` | [low/b21] [low/os] init value for 0xE058 in pwr_state_machine |
| 0x07E0 | `afterrun_poweroff_time` | [med/b21] [med/os] after-run power-off duration (32 ms units) |
| 0x07E3 | `ign_adv_offset_map` | [low/ignition] map for E0CA/E350 (all 0) |
| 0x0834 | `ign_adv_offset_rate_up` | [low/b21] [low/ignition] rising lerp rate for E350 (ign_adv_offset_filter) |
| 0x0835 | `ign_adv_offset_rate_dn` | [low/b21] [low/ignition] falling lerp rate for E350 |
| 0x0836 | `ign_adv_offset_altmode_val` | [low/b21] [low/ignition] fixed advance-offset target when FD40.4 |
| 0x0837 | `fuel_corr_e352_map` | [low/fuel] target of E352 (RPM zoom x air charge), all 0 |
| 0x0889 | `fuel_corr_e352_rate` | [low/fuel] E352 filter rate vs RPM |
| 0x0892 | `ign_altmode_load_default` | [low/b21] [low/ignition] default alt-mode load byte when FD40.4 |
| 0x0893 | `ign_altmode_coolant_thr` | [low/b21] [low/ignition] coolant threshold for alt-mode enable |
| 0x0894 | `ign_altmode_coolant_hyst` | [low/b21] [low/ignition] coolant hysteresis for alt-mode enable |
| 0x0895 | `ign_altmode_iat_thr` | [low/b21] [low/ignition] IAT threshold for alt-mode enable |
| 0x0896 | `ign_altmode_iat_hyst` | [low/b21] [low/ignition] IAT hysteresis for alt-mode enable |
| 0x0897 | `ign_altmode_baro_limit` | [low/b21] [low/ignition] baro(inv) limit for alt-mode enable |
| 0x0898 | `ign_altmode_rpm_curve` | [low/b21] [low/ignition] 1-D rpm-zoom curve (TPS gate) for alt-mode enable |
| 0x08A1 | `ign_altmode_tps_offset` | [low/b21] [low/ignition] TPS offset for alt-mode enable |
| 0x08A2 | `ign_altmode_batt_thr` | [low/b21] [low/ignition] battery-voltage threshold for alt-mode enable |
| 0x08A3 | `ign_altmode_batt_hyst` | [low/b21] [low/ignition] battery hysteresis for alt-mode enable |
| 0x08A4 | `ign_altmode_vssratio_limit` | [low/b21] [low/ignition] vss/rpm-ratio limit for alt-mode enable |
| 0x08A5 | `ign_altmode_speed_thr` | [low/b21] [low/ignition] vehicle-speed threshold for alt-mode enable |
| 0x08A6 | `ign_altmode_speed_hyst` | [low/b21] [low/ignition] vehicle-speed hysteresis for alt-mode enable |
| 0x08A7 | `ign_altmode_load_thr` | [low/b21] [low/ignition] load threshold for alt-mode enable |
| 0x08A8 | `ign_altmode_load_hyst` | [low/b21] [low/ignition] load hysteresis for alt-mode enable |
| 0x08A9 | `ign_altmode_load_map` | [low/b21] [low/ignition] 2-D rpm-zoom x air-charge alt-mode load map |
| 0x08FA | `ign_antijerk_gain_curve` | [med/b21] [med/ignition] 1-D gain curve over E0C6 for anti-jerk (E0C8) |
| 0x0903 | `ign_antijerk_db_up` | [med/b21] [med/ignition] /E35A/ deadband for up integrator |
| 0x0904 | `ign_antijerk_db_dn` | [med/b21] [med/ignition] /E35A/ deadband for down integrator |
| 0x0905 | `ign_antijerk_rate_up_pos` | [med/b21] [med/ignition] up integrator gain curve over MAP (delta>0) |
| 0x090E | `ign_antijerk_rate_up_neg` | [med/b21] [med/ignition] up integrator gain curve over MAP (delta<0) |
| 0x0917 | `ign_antijerk_rate_dn_pos` | [med/b21] [med/ignition] down integrator gain curve over MAP (delta>0) |
| 0x0920 | `ign_antijerk_rate_dn_neg` | [med/b21] [med/ignition] down integrator gain curve over MAP (delta<0) |
| 0x0929 | `ign_antijerk_fault_cnt_thr` | [med/b21] [med/ignition] consecutive-sample threshold raising DTC 0x26 |
| 0x092A | `ign_antijerk_fault_mag_thr` | [med/b21] [med/ignition] /E35A/ magnitude threshold for the fault |
| 0x092B | `ign_antijerk_dtc_delay` | [low/b21] [low/ignition] reload for DTC re-arm delay 0xE0C4 |
| 0x092C | `ign_transient_hold_init` | [low/b21] [low/ignition] init value for transient hold counter 0xE0C7 |
| 0x092D | `ign_transient_load_forced` | [low/b21] [low/ignition] forced E0C6 value when ign_final_mode_opts bit1 |
| 0x092E | `ign_firstsync_crank_timer_curve` | [med/b22] [med/ignition] E00B seed vs coolant at first sync (axis 0x5ac2) |
| 0x0937 | `fuel_crank_exit_rpm32` | [med/fuel] crank exit RPM/32 (19 = 608 rpm) |
| 0x0938 | `fuel_cut_inhibit_after_start` | [med/fuel] overrun cut inhibit time vs coolant |
| 0x0941 | `fuel_cut_vss_ratio_max` | [med/b22] [med/fuel] upper bound of gear-detect vss_nv_ratio band |
| 0x0942 | `fuel_cut_vss_ratio_min` | [med/b22] [med/fuel] lower bound of gear-detect vss_nv_ratio band |
| 0x0943 | `fuel_cut_map_frac` | [med/fuel] MAP < baro*k/256 counts as closed throttle |
| 0x0944 | `fuel_cut_min_clt` | [med/fuel] min coolant for overrun cut (123) |
| 0x0945 | `fuel_cut_min_clt_gear` | [med/b22] [med/fuel] min coolant for overrun cut when gear valid |
| 0x0946 | `fuel_cut_entry_rpm32_alt` | [med/b22] [med/fuel] alt entry rpm32 offset, no gear (26, re-arm) |
| 0x0947 | `fuel_cut_entry_rpm32_gear_alt` | [med/b22] [med/fuel] entry rpm32 offset, gear valid, FD22.1 path (98=+3136 rpm) |
| 0x0948 | `fuel_cut_entry_rpm32_gear` | [med/b22] [med/fuel] entry rpm32 offset, gear valid (98=+3136 rpm) |
| 0x0949 | `fuel_cut_hold_rpm32_alt` | [med/b22] [med/fuel] cut-kept rpm32 offset when FD22.2 |
| 0x094A | `fuel_cut_entry_rpm32_alt_ac` | [med/b22] [med/fuel] alt entry rpm32 offset with A/C (30) |
| 0x094B | `fuel_cut_entry_rpm32` | [med/fuel] entry RPM above idle target /32 (30 = 960 rpm) |
| 0x094C | `fuel_cut_map_max` | [med/b22] [med/fuel] max MAP allowing overrun cut |
| 0x094D | `fuel_cut_map_hold_offset` | [low/b22] [low/fuel] MAP margin added in closed-throttle hold test |
| 0x094E | `fuel_cut_min_rpm32_margin` | [med/b22] [med/fuel] min rpm above idle before cut is even considered |
| 0x094F | `fuel_cut_exit_rpm32` | [med/fuel] resume RPM above idle /32 (27 = 864 rpm) |
| 0x0950 | `fuel_cut_exit_rpm32_ac` | [med/b22] [med/fuel] resume rpm32 offset with A/C |
| 0x0951 | `fuel_cut_exit_e16c_thr` | [med/b22] [med/fuel] E16C threshold allowing resume |
| 0x0952 | `fuel_cut_hold_rpm32` | [med/fuel] cut kept above idle + 16*32 rpm |
| 0x0953 | `fuel_cut_hold_rpm32_ac` | [med/b22] [med/fuel] cut-kept rpm32 offset with A/C |
| 0x0954 | `fuel_cut_ac_torque_thr` | [med/b22] [med/fuel] ac_torque threshold selecting A/C overrun thresholds |
| 0x0955 | `fuel_cut_entry_delay_alt` | [high/b22] [high/fuel] entry delay (E045) when FD90.12/.7 |
| 0x0956 | `fuel_cut_entry_delay` | [high/b22] [high/fuel] entry delay (E045) default |
| 0x0957 | `fuel_revlim_vss_thr` | [med/b22] [med/fuel] vss_nv_ratio threshold selecting rev-limit set B vs C |
| 0x0958 | `fuel_coldstart_clt_thr` | [med/b22] [med/fuel] coolant threshold enabling cold-start rev-limit/FD52.15 logic |
| 0x0959 | `fuel_revlim_cold_timer` | [low/fuel] timer vs coolant-at-start for rev-limit set selection |
| 0x0962 | `fuel_flood_clt_thr` | [high/b22] [high/fuel] coolant threshold above which flood-clear FD20.8 is cleared |
| 0x0963 | `fuel_fullload_thresh_corr` | [low/fuel] full-load threshold correction vs RPM |
| 0x0977 | `fuel_fullload_thresh` | [med/fuel] full-load MAP threshold vs RPM |
| 0x098B | `fuel_fullload_thresh_alt` | [med/fuel] full-load threshold when FD50.0 (all 0) |
| 0x099F | `fuel_fullload_hyst` | [med/fuel] full-load detection hysteresis |
| 0x09A0 | `fuel_fullload_min_rpm` | [med/b22] [med/fuel] min RPM/32 for full-load detect while crank inhibit holds |
| 0x09A1 | `fuel_fullload_crank_inhibit_init` | [med/b22] [med/fuel] seed of E06A full-load crank inhibit at crank exit |
| 0x09A2 | `crank_run_confirm_rpm` | [med/b22] [med/crank_isr] RPM/32 above which run state advances to 0x30 |
| 0x09A3 | `crank_restart_clt_lo` | [med/b22] [med/crank_isr] low coolant bound for hot-restart permit FD22.0 |
| 0x09A4 | `crank_restart_clt_hi` | [med/b22] [med/crank_isr] high coolant bound for hot-restart permit FD22.0 |
| 0x09A5 | `crank_run_rpm_thr` | [med/b22] [med/crank_isr] RPM/32 threshold for run-state transitions |
| 0x09A6 | `crank_state_flag_init` | [low/b22] [low/crank_isr] seed of E065 |
| 0x09A7 | `crank_state_timer_init` | [low/b22] [low/crank_isr] seed of E064 |
| 0x09A8 | `crank_e00c_init` | [low/b22] [low/crank_isr] seed of E00C |
| 0x09A9 | `dtc2_counter_step_tbl` | [high/e3_j] 46 x {step, ageing period mask (0x55 = none)} indexed by 2 x fault slot (prog 0x63E0); dtc2_set_clear_fault 0x129DFC adds, 0x129D34 subtracts on ageing |
| 0x09F1 | `ign_antijerk_fault_step` | [low/b21] [low/ignition] increment added to E64F/E650 per transient fault |
| 0x0A05 | `dtc2_counter_e654_step` | [med/b22] [med/dtc] increment step for fault counter E654 |
| 0x0A06 | `dtc2_counter_e653_step` | [med/b22] [med/dtc] increment step for fault counter E653 |
| 0x0A0A | `net_immo_count_thr1` | [low/b23] threshold for F6A7 immo-presence counter (=0x32) |
| 0x0A24 | `extmod_e0f4_default` | [low/b22] [low/out] default of E0F4 (serial-module battery-fault debounce) |
| 0x0A25 | `extmod_timer_init` | [low/b22] [low/out] preset of module timer E0E9 |
| 0x0A26 | `extmod_e046_init` | [low/b22] [low/out] seed of E046 in frame decode |
| 0x0A27 | `diag_reset_match_byte` | [med/b23] required F6A3 value to trigger ECU reset service (=0xAB) |
| 0x0A28 | `inst_speedstate_val` | [low/b23] value stored to inst_speedstate E05B (=6) |
| 0x0A29 | `cond_vss_thr` | [low/b23] vss_speed threshold for FD24.4 condition (=8) |
| 0x0A2A | `cond_e00d_val` | [low/b23] value stored to E00D (=2) |
| 0x0A2B | `extmod_duty_map` | [med/e3_j] RPM x MAP map read by extmod_duty_calc 0x12A670, all 0 (E2 0x0C2E); lost in the E3 Ghidra export |
| 0x0ADF | `extmod_duty_curve_b` | [med/e3_j] curve over saved RPM row, read at 0x12A706, all 0 (E2 0x0CE2) |
| 0x0AF3 | `extmod_duty_curve_a` | [med/e3_j] curve over saved RPM row, read at 0x12A6B2, all 0 (E2 0x0CF6) |
| 0x0B0A | `cond_vss_thr2` | [low/b23] vss_speed threshold for FD24.12 window (=128) |
| 0x0B0B | `cond_rpm32_thr` | [low/b23] E169 (rpm/32) threshold for FD24.12 window (=128) |
| 0x0B0C | `inst_fuelrate_lerp_w` | [low/b23] lerp weight for fuel-rate filter E36E (=0x10) |
| 0x0B0D | `inst_fuelrate_mul` | [low/b23] multiplier for instantaneous fuel rate E370 |
| 0x0B0E | `inst_dist_enable` | [med/b23] distance/consumption-rate enable+hold; =0 disables block here |
| 0x0B0F | `ign_altin_debounce_a_init` | [low/b23] alt-map ch12 debounce E05D init (=0xFF) |
| 0x0B10 | `ign_altin_debounce_b_init` | [low/b23] alt-map ch12 debounce E05E init (=0x3F) |
| 0x0B11 | `ign_altin_hi_lo` | [low/b23] alt-map ch12 high-count lower bound |
| 0x0B12 | `ign_altin_hi_hi` | [low/b23] alt-map ch12 high-count upper bound |
| 0x0B13 | `ign_altin_lo_lo` | [low/b23] alt-map ch12 low-count lower bound |
| 0x0B14 | `ign_altin_lo_hi` | [low/b23] alt-map ch12 low-count upper bound |
| 0x0B15 | `ign_altin_lo2_lo` | [low/b23] alt-map ch12 low-count secondary lower bound |
| 0x0B16 | `ign_altin_lo2_hi` | [low/b23] alt-map ch12 low-count secondary upper bound |
| 0x0B17 | `ign_altin_e00f_init` | [low/b23] alt-map ch12 E00F hold init (=0x27) |
| 0x0B18 | `ign_altin_e05c_init` | [low/b23] alt-map ch12 E05C debounce init (=0x7D) |
| 0x0B19 | `out_dash_load_change_thr` | [low/b23] load-change threshold for dash PWM update (=0x10) |
| 0x0B1C | `ign_spare_cyl_offsets` | [high/e3_j] 4 per-cylinder offsets (all 0), added in ign_final_advance 0x12B53E only when cal 0x014D bits 4, 3 and 2 are all set; 0x014D = 0, so unused (E2 0x0D1F, option 0x0350). Corrects the E2 addresses in the ported description |
| 0x0B20 | `ign_fixed_adv` | [med/ignition] fixed advance 63 (0x350.3 path, dead) |
| 0x0B21 | `ign_mode_thresholds` | [med/ignition] 0x0D24..0x0D2E ignition-mode state-machine thresholds/ramps |
| 0x0B26 | `ign_idle_spark_band` | [med/e3_j] idle-spark-mode band above idle target, x32 rpm (E3 5 = 160 rpm, E2 0x0D29 = 2), read by ign_mode_advance_sum 0x12B6AA |
| 0x0C94 | `ign_out_f755` | [low/ignition] copied to F755 at output latch |
| 0x0C95 | `dwell_rpm_factor` | [high/ignition] dwell factor over RPM (x/128), axis 0x2770 |
| 0x0C99 | `dwell_ubatt_curve` | [high/ignition] dwell over battery voltage (x16 T1 ticks), axis 0x277A |
| 0x0CA1 | `ign_dwell_map` | [med/crank_isr] dwell map (battery x RPM/32), 64 us/bit |
| 0x0CF2 | `ign_dwell_map_alt` | [med/crank_isr] alternate dwell map |
| 0x0D46 | `dashpot_arr_0d46` | [med/e3_j] 7-byte array (all 0x10) read [r4+#0xD46] by os_overrun_dashpot_eval 0x12C07E |
| 0x0D51 | `ign_antijerk_rpm_off` | [low/b23] offset above idle_target_rpm32 to arm anti-jerk (FD28.14) |
| 0x0D52 | `ign_antijerk_rpm_hi` | [low/b23] upper E169 bound; clamp E386 to this<<8 |
| 0x0D54 | `ign_antijerk_arr_0d54` | [med/e3_j] 7-byte array read [r4+#0xD54] by ign_antijerk_idle_corr 0x12BC0A |
| 0x0DDC | `ign_antijerk_arr_0ddc` | [med/e3_j] 7-byte array read [r4+#0xDDC] by ign_antijerk_idle_corr 0x12BF58 |
| 0x0F2F | `idle_coolant_thr2` | [low/b24] [low/sensors_idle_ac] coolant threshold (state machine) |
| 0x0F30 | `idle_step_cnt_thr` | [low/b24] [low/sensors_idle_ac] step-counter threshold for FD2A bit2 |
| 0x0F31 | `idle_step_init_cmd` | [low/b24] [low/sensors_idle_ac] initial stepper command high byte (E38C) |
| 0x0F32 | `idle_vss_thr_lo` | [low/b24] [low/sensors_idle_ac] vss low threshold (homing gate) |
| 0x0F33 | `idle_vss_ratio_thr` | [low/b24] [low/sensors_idle_ac] vss ratio threshold (homing gate) |
| 0x0F34 | `idle_map_thr` | [low/b24] [low/sensors_idle_ac] MAP threshold (homing gate) |
| 0x0F35 | `idle_step_cnt_target` | [low/b24] [low/sensors_idle_ac] step-counter target (E683/E684 compare) |
| 0x0F36 | `idle_step_delay_reload` | [med/b24] [med/sensors_idle_ac] stepper step-delay counter reload (E119) |
| 0x0F37 | `idle_coolant_thr` | [low/b24] [low/sensors_idle_ac] coolant threshold in stepper enable logic |
| 0x0F38 | `idle_step_home_steps` | [med/b24] [med/sensors_idle_ac] stepper home/calibration step count (E118) |
| 0x0F39 | `idle_var22_init` | [low/b24] [low/sensors_idle_ac] E022 init value |
| 0x0F3A | `idle_step_home_margin` | [low/b24] [low/sensors_idle_ac] step-count margin vs E118 (state 1) |
| 0x0F3B | `idle_step_pos_lo` | [low/b24] [low/sensors_idle_ac] stepper position window low (vs E26B) |
| 0x0F3C | `idle_step_pos_hi` | [low/b24] [low/sensors_idle_ac] stepper position window high add (vs E26B) |
| 0x0F3D | `idle_var23_init` | [low/b24] [low/sensors_idle_ac] E023 init value |
| 0x0F3E | `idle_ff_tgt_gain` | [med/b24] [med/sensors_idle_ac] feed-forward target-error gain (FD24.2 clear) |
| 0x0F3F | `idle_ff_tgt_gain_alt` | [med/b24] [med/sensors_idle_ac] feed-forward target-error gain (FD24.2 set) |
| 0x0F40 | `idle_ac_air_decay` | [low/b24] [low/sensors_idle_ac] A/C air ramp decay step |
| 0x0F41 | `idle_ac_air_reload` | [low/b24] [low/sensors_idle_ac] A/C air ramp counter reload |
| 0x0FD6 | `idle_cl_gain_up` | [med/b24] [med/sensors_idle_ac] closed-loop integrator up gain (rpm below target) |
| 0x0FD7 | `idle_cl_gain_dn` | [med/b24] [med/sensors_idle_ac] closed-loop integrator down gain (rpm above target) |
| 0x0FF6 | `idle_ac_lerp_a` | [low/b24] [low/sensors_idle_ac] A/C setpoint lerp rate |
| 0x0FF7 | `idle_ac_lerp_b` | [low/b24] [low/sensors_idle_ac] A/C setpoint lerp rate |
| 0x0FF8 | `idle_ac_lerp_c` | [low/b24] [low/sensors_idle_ac] A/C setpoint lerp rate |
| 0x0FF9 | `idle_ac_lerp_d` | [low/b24] [low/sensors_idle_ac] A/C setpoint lerp rate |
| 0x0FFA | `idle_setpoint_lerp` | [low/b24] [low/sensors_idle_ac] setpoint lerp rate toward cal 0xA7A6 |
| 0x0FFB | `idle_baro_add_gain` | [med/b24] [med/sensors_idle_ac] baro (load_baro_inv) air-add gain in stall-reset |
| 0x100E | `idle_ac_latch_val` | [low/b24] [low/sensors_idle_ac] value latched to E051 on A/C ramp |
| 0x100F | `idle_ac_ref_rate` | [med/b24] [med/sensors_idle_ac] A/C air-reference E3A2 ramp rate |
| 0x1010 | `idle_dashpot_dn_m0` | [low/b24] [low/sensors_idle_ac] dashpot step, rpm-low, mode0 |
| 0x1011 | `idle_dashpot_up_m0` | [low/b24] [low/sensors_idle_ac] dashpot step, rpm-high, mode0 |
| 0x1012 | `idle_dashpot_dn_m1` | [low/b24] [low/sensors_idle_ac] dashpot step, rpm-low, mode1 |
| 0x1013 | `idle_dashpot_up_m1` | [low/b24] [low/sensors_idle_ac] dashpot step, rpm-high, mode1 |
| 0x1014 | `idle_dashpot_rpm_thr` | [med/b24] [med/sensors_idle_ac] rpm-error threshold to enable dashpot term |
| 0x1015 | `idle_adapt_coolant_thr` | [med/b24] [med/sensors_idle_ac] coolant threshold to allow idle adaptation |
| 0x1016 | `idle_adapt_gain` | [med/b24] [med/sensors_idle_ac] adaptation gain (FD24.2 clear) |
| 0x1017 | `idle_adapt_gain_alt` | [med/b24] [med/sensors_idle_ac] adaptation gain (FD24.2 set) |
| 0x103D | `idle_offidle_rpm_off1` | [low/b24] [low/sensors_idle_ac] off-idle rpm offset above target (enable) |
| 0x103E | `idle_offidle_rpm_off2` | [low/b24] [low/sensors_idle_ac] off-idle rpm offset (decay gate) |
| 0x103F | `idle_offidle_tps_thr` | [low/b24] [low/sensors_idle_ac] off-idle TPS threshold |
| 0x1040 | `idle_offidle_vss_ratio_thr` | [low/b24] [low/sensors_idle_ac] off-idle vss-ratio threshold |
| 0x1041 | `idle_offidle_vss_thr` | [low/b24] [low/sensors_idle_ac] off-idle vss-speed threshold |
| 0x1042 | `idle_offidle_decay_init` | [low/b24] [low/sensors_idle_ac] E11D decay counter init |
| 0x1043 | `idle_offidle_ramp_steps` | [low/b24] [low/sensors_idle_ac] off-idle air ramp-up step count (E11C) |
| 0x1044 | `idle_offidle_ramp_div` | [low/b24] [low/sensors_idle_ac] off-idle air ramp divisor |
| 0x1045 | `idle_dashpot_t_start` | [med/b25] idle dashpot timer E047 init at start-to-closed-loop entry |
| 0x1046 | `idle_dashpot_t_ac` | [low/b25] idle dashpot timer E047 reinit value (A/C stage) |
| 0x1047 | `idle_dashpot_t_noac` | [low/b25] idle dashpot timer E047 reinit value (no A/C) |
| 0x1048 | `idle_hold_e024_init` | [low/b25] idle hold counter E024 init |
| 0x1049 | `idle_hold_e048_init` | [low/b25] idle hold timer E048 init |
| 0x104A | `idle_cl_offidle_band_ac` | [low/b25] rpm band above target to leave closed loop (A/C stage) |
| 0x104B | `idle_cl_offidle_band_noac` | [low/b25] rpm band above target to leave closed loop (no A/C) |
| 0x104C | `idle_cl_offidle_band2` | [low/b25] second rpm band above target for off-idle exit |
| 0x104D | `idle_start_exit_band` | [med/b25] rpm band above idle target to switch start->closed-loop |
| 0x104E | `idle_e047_reinit_ac` | [low/b25] idle dashpot timer E047 reinit (state2, A/C stage) |
| 0x104F | `idle_e047_reinit_noac` | [low/b25] idle dashpot timer E047 reinit (state2, no A/C) |
| 0x1050 | `idle_cl_enter_thr` | [med/b25] idle air pos E121 threshold to enter/confirm closed loop |
| 0x1051 | `idle_cl_exit_thr` | [med/b25] idle air pos E121 threshold for closed-loop sub-state exit |
| 0x1052 | `idle_air_init_ect_curve` | [med/b25] default idle-air coolant curve (idle_air_default_calc) |
| 0x1063 | `idle_air_init_load_curve` | [med/b25] default idle-air load curve (equidistant, axis 0x5AC2) |
| 0x106C | `idle_fast_deadband` | [med/b25] deadband subtracted from /idle rpm error/ in fast governor |
| 0x106D | `idle_fast_gain` | [med/b25] gain applied to idle rpm error in fast governor (>>6) |
| 0x106E | `idle_target_min` | [med/sensors_idle_ac] 752 rpm floor (0x1272 864 rpm power steering cold, 0x1273/74 alt) |
| 0x1072 | `idle_target_ac` | [med/sensors_idle_ac] A/C idle target 848 rpm (0x1276 alt), ramp 0x1277/0x1278 |
| 0x1073 | `idle_target_ac_alt` | [low/b25] A/C idle-up target used in alt branch (FD24.2) |
| 0x1074 | `idle_ac_ramp_interval` | [med/b25] A/C idle-up ramp interval (E010 reload) |
| 0x1075 | `idle_ac_ramp_step` | [med/b25] A/C idle-up ramp step per interval |
| 0x1077 | `idle_min_ect_thr` | [med/b25] coolant threshold selecting warm vs cold idle-target min floor |
| 0x1078 | `idle_target_curve` | [high/sensors_idle_ac] idle rpm/16 vs coolant (17 pts, step 16) |
| 0x1089 | `idle_target_curve_alt` | [med/sensors_idle_ac] idle target when FD24.2 |
| 0x109A | `ign_idle_adv_ect` | [med/ignition] idle advance over coolant |
| 0x10A5 | `ign_idle_adv_ect_alt` | [low/b25] closed-throttle advance extra coolant curve (FD24.2) |
| 0x10C2 | `ign_idle_adv_tgt_max` | [med/b25] max of the target-rise term in closed-throttle advance |
| 0x10C3 | `ign_idle_adv_tgt_gain` | [med/b25] gain on (idle_target - idle_target_base) in advance (>>8) |
| 0x10C4 | `idle_batt_up_base` | [med/b25] battery idle-up base (term = cal 0x12C7 - E685) |
| 0x10C5 | `idle_batt_up_max` | [med/b25] battery idle-up max/span for E685 clamp |
| 0x10C6 | `idle_decel_ramp_interval` | [med/b25] deceleration idle-up ramp interval (E011 reload) |
| 0x10C7 | `idle_decel_ramp_step` | [med/b25] deceleration idle-up ramp step per interval |
| 0x10C8 | `idle_decel_ramp_target` | [med/b25] deceleration idle-up ramp target (E12A) |
| 0x10C9 | `knk_recovery_step` | [high/ignition] fast retard decay step (2) |
| 0x10CA | `knk_adapt_decay_step` | [high/ignition] adaptive decay step (2) |
| 0x10CB | `knk_signal_divisor` | [med/ignition] integrator normalisation (64) |
| 0x10CC | `knk_adapt_rpm_max` | [med/b25] max rpm/32 (E169) for knock gain adaptation |
| 0x10CD | `knk_adapt_rpm_min` | [med/b25] min rpm/32 (E169) for knock gain adaptation |
| 0x10CE | `knk_count_ect_min` | [med/b25] min coolant for knock gain adaptation |
| 0x10CF | `knk_detect_count_min` | [med/b25] min detection-enabled count (E137) for gain adaptation |
| 0x10D0 | `knk_adapt_loadtrans_max` | [med/b25] max load-transient (E132) for knock gain adaptation |
| 0x10D1 | `knk_rearm_delay_reload` | [med/b25] per-cyl gain-adapt re-arm delay reload (E138) |
| 0x10D2 | `knk_gain_adapt_slope` | [med/b25] slope on (background - cal 0x27CA) for per-cyl gain adaptation |
| 0x10D3 | `knk_gain_min` | [med/b25] per-cylinder knock gain clamp min |
| 0x10D4 | `knk_gain_max` | [med/b25] per-cylinder knock gain clamp max |
| 0x10D5 | `knk_signal_avg_coef` | [med/b25] lerp coefficient for overall knock-signal filter E3AE/E3D4 |
| 0x10D6 | `knk_ratio_bg_add` | [med/b25] addend to background in knock ratio denominator |
| 0x10D7 | `knk_ratio_offset` | [med/ignition] per-RPM-index offset [20] |
| 0x10EB | `knk_ratio_gain` | [med/ignition] per-RPM-index gain [20] |
| 0x10FF | `knk_ect_min` | [high/ignition] coolant min for detection (160) |
| 0x1100 | `knk_rpm_max` | [high/ignition] RPM/32 max for detection |
| 0x1101 | `knk_bg_hyst` | [med/b25] hysteresis added to background>>8 selecting up/down follow rate |
| 0x1102 | `knk_bg_rate_up` | [med/b25] knock background follow rate (signal above background) |
| 0x1103 | `knk_bg_rate_down` | [med/b25] knock background follow rate (signal below background) |
| 0x1104 | `knk_step_load_thr` | [high/ignition] 0x1307/0x1308 load thresholds selecting step tables |
| 0x1106 | `knk_step_map_lo` | [high/ignition] retard step intensity x RPM, low load (0) |
| 0x1157 | `knk_step_map_mid` | [high/ignition] retard step, mid load |
| 0x11A8 | `knk_step_map_hi` | [high/ignition] retard step, high load |
| 0x11F9 | `knk_intensity_axis` | [high/ignition] knock intensity axis |
| 0x1203 | `knk_hiload_thr` | [high/ignition] load threshold per RPM index [20] for adaptive zone FD2C.F |
| 0x1217 | `knk_retard_max` | [high/ignition] max fast retard (30 = 11.25 deg) |
| 0x1218 | `knk_loadtrans_thr` | [med/b25] load-transient threshold (E132) selecting recovery-delay path |
| 0x1219 | `knk_recovery_delays` | [med/ignition] recovery delay by knock count [5]; 0x1421 transient delay |
| 0x121E | `knk_recovery_delay_trans` | [med/b25] short knock recovery delay during load transient (=7) |
| 0x1220 | `knk_adapt_params` | [med/ignition] 0x1422..0x1426 adaptive delay/caps (12, 19) / spread (13) |
| 0x1221 | `knk_adapt_cap_multi` | [med/b25] adaptive retard cap when >=2 cylinders have adaptive (=19) |
| 0x1223 | `knk_adapt_cap_single` | [med/b25] adaptive retard cap single-cylinder (=12) |
| 0x1224 | `knk_apply_ect_min` | [high/ignition] coolant min for applying retard |
| 0x1225 | `knk_limit_thr` | [high/ignition] fast retard >= 27 + knock -> fallback |
| 0x1227 | `knk_window_start_cyl` | [high/ignition] window start per cylinder (0x142A/0x143E/0x1452/0x1466) [20 RPM idx] |
| 0x123B | `knk_window_start_cyl2` | [med/b25] knock window start base table cyl2 [rpm index F79A] |
| 0x124F | `knk_window_start_cyl3` | [med/b25] knock window start base table cyl3 [rpm index F79A] |
| 0x1263 | `knk_window_start_cyl4` | [med/b25] knock window start base table cyl4 [rpm index F79A] |
| 0x1277 | `knk_window_start_load` | [high/ignition] window start add over load |
| 0x1280 | `knk_window_len` | [high/ignition] window length [20 RPM idx] |
| 0x1294 | `knk_freq_curve` | [high/ignition] band-pass code over RPM (0x1497/0x14A0/0x14A9 by load 0x14B2/0x14B3) |
| 0x129D | `knk_freq_curve_mid` | [med/b25] band-pass freq curve vs rpm, mid load band |
| 0x12A6 | `knk_freq_curve_high` | [med/b25] band-pass freq curve vs rpm, high load band |
| 0x12AF | `knk_freq_load_thr1` | [med/b25] load threshold selecting low vs mid freq curve |
| 0x12B0 | `knk_freq_load_thr2` | [med/b25] load threshold selecting mid vs high freq curve |
| 0x12B1 | `knk_freq_cyl_ofs` | [high/ignition] per-cyl frequency offsets [4] |
| 0x12B5 | `knk_gain_cyl_ofs` | [high/ignition] per-cyl gain offsets [4] |
| 0x12B9 | `knk_gain_map` | [high/ignition] gain code RPM x load |
| 0x131D | `knk_int_tc` | [high/ignition] integrator time constant [20 RPM idx] |
| 0x1331 | `knk_chip_channel` | [high/ignition] channel select bits (1) |
| 0x1332 | `knk_freq_search_params` | [med/ignition] 0x1535..0x1542 frequency search (disabled) |
| 0x1333 | `knk_fs_detcount_min` | [low/b25] freq self-search: min detection count (E137) |
| 0x1334 | `knk_fs_rpm_min` | [low/b25] freq self-search: min rpm/32 (=0, disabled) |
| 0x1335 | `knk_fs_rpm_max` | [low/b25] freq self-search: max rpm/32 (=0, disabled) |
| 0x1336 | `knk_fs_load_min` | [low/b25] freq self-search: min load |
| 0x1337 | `knk_fs_load_max` | [low/b25] freq self-search: max load |
| 0x1338 | `knk_fs_loadtrans_max` | [low/b25] freq self-search: max load transient (E132) |
| 0x1339 | `knk_fs_ect_min` | [low/b25] freq self-search: min coolant |
| 0x133A | `knk_fs_iat_min` | [low/b25] freq self-search: min intake air temp |
| 0x133B | `knk_fs_code_start` | [low/b25] freq self-search: start band-pass code |
| 0x133C | `knk_fs_code_max` | [low/b25] freq self-search: max band-pass code |
| 0x133D | `knk_fs_code_step` | [low/b25] freq self-search: code step |
| 0x133E | `knk_fs_code_final_step` | [low/b25] freq self-search: final code increment |
| 0x133F | `knk_fs_dwell` | [low/b25] freq self-search: dwell/settle count (E14C reload) |
| 0x1344 | `knk_diag_acc_init` | [low/b25] init value for knock sensor-diag accumulators E06B..E06E |
| 0x1346 | `knk_signal_fault_default` | [med/b25] knk_signal default when sensor fault FD90.9 (E133) |
| 0x1351 | `knk_cyl_zone_thr` | [med/e3_j] threshold for the 0x13B1 map result -> FD26.15 (0x12F272); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1352 | `knk_cyl_rpm_axis8` | [high/e3_j] 8-point RPM/32 axis (0..7, degenerate) of 0x1379/0x1381/0x1389/0x1391/0x2D12/0x2D22; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x135B | `knk_cyl_rpm_axis4` | [high/e3_j] 4-point RPM/32 axis (0..3, degenerate) of 0x2D32..0x2D4A; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1360 | `knk_cyl_zone_rpm_axis` | [high/e3_j] 2-point index-only RPM/32 axis (0,1) for the 2x2 learning zone (FUN_12f990); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1363 | `knk_cyl_zone_map_axis` | [high/e3_j] 2-point index-only MAP axis (0,1), searched by new routine 0x13F1CE; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1366 | `knk_cyl_thr_map_axis` | [high/e3_j] 4-point MAP column axis (0..3) of 0x1391; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x136B | `knk_cyl_lim_clt_axis` | [high/e3_j] 4-point coolant axis (0..3) of 0x1465; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1370 | `knk_cyl_lim_tchg_axis` | [high/e3_j] 4-point charge-temperature axis (0..3) of 0x1465; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1379 | `knk_cyl_inc_curve` | [med/e3_j] increment of per-cylinder value 0xE170[cyl] (cap 0x80) on knock (FUN_12f9dc); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1381 | `knk_cyl_dec_curve_a` | [med/e3_j] decrement of 0xE170[cyl], state 2 (FUN_12fa5c); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1389 | `knk_cyl_dec_curve_b` | [med/e3_j] decrement of 0xE170[cyl], state 1 (FUN_12fa5c); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1391 | `knk_oct_learn_thr_map` | [med/e3_f] 2-D map (axes 0x1352 rpm, 0x1366 MAP) learn threshold for E149 |
| 0x13B1 | `knk_oct_weight_map` | [med/e3_f] 2-D map rpm x MAP (prog axis 0x5DC5), 0x80 = neutral; also used in the limp retard |
| 0x1465 | `knk_oct_global_limit_map` | [med/e3_f] 2-D map coolant (axis 0x136B) x charge temp (axis 0x1370), upper limit of E686 high byte |
| 0x1475 | `knk_cyl_step_div` | [low/e3_j] divisor of the 0x2D32/0x2D3A steps (FUN_12fcd0; 0 disables); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x147C | `knk_cyl_floor` | [low/e3_j] lower bound of 0xE170[cyl] (FUN_12fa5c); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x147D | `knk_cyl_thr_offset` | [low/e3_j] signed offset (value-128) added to map 0x1391; part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x147F | `knk_cyl_hi_thr` | [low/e3_j] knock-intensity level above which the increment path runs (FUN_12f6f4); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x1485 | `lam_wait_clt_axis` | [med/e3_f] 13-point coolant axis for lam_state_machine state-0 wait curve cal 0x2D54 (new in E3) |
| 0x1493 | `lam_ol_default` | [med/fuel] open-loop lambda factor (0x99) |
| 0x1494 | `lam_cl_delay_a` | [med/b26] closed-loop entry delay value A (E154) |
| 0x1495 | `lam_cl_delay_b` | [med/b26] closed-loop entry delay value B (E154) |
| 0x1497 | `lam_cl_max_rpm32` | [high/fuel] closed loop below RPM/32 160 (5120 rpm) |
| 0x149C | `lam_cl_min_clt` | [high/fuel] closed loop min coolant |
| 0x149E | `lam_cl_guard_cal` | [low/b26] closed-loop arm guard counter seed (E012) |
| 0x14A0 | `lam_mean_rate_cal` | [med/b26] mean-factor PT1 filter rate seed (E157) |
| 0x14A2 | `lam_bias_load` | [med/fuel] lambda bias vs load |
| 0x14AB | `lam_bias_load_hot` | [med/fuel] lambda bias vs load when E281 high |
| 0x14B5 | `lam_bias_halve_cal` | [low/b27] loaded into lam_bias_halve_flag E155 |
| 0x14B6 | `lam_switch_detect_thr` | [med/b27] /lam_factor hi - prev/ threshold to detect integrator-slow latch |
| 0x14B7 | `lam_ramp_rpm_gain` | [low/b27] RPM slope used for the integrator ramp in lam_integrate |
| 0x14B8 | `lam_int_step_fixed` | [low/b27] fixed integrator step in overrun/alt branch |
| 0x14B9 | `lam_int_rpm` | [high/fuel] integrator step vs RPM zoom |
| 0x14C2 | `lam_int_load` | [high/fuel] integrator step factor vs load |
| 0x14CD | `lam_pjump_rpm` | [high/fuel] P jump vs RPM zoom |
| 0x14D6 | `lam_int_map_dev_pos` | [low/b27] pred-MAP deviation deadband (positive) |
| 0x14D7 | `lam_int_map_dev_neg` | [low/b27] pred-MAP deviation deadband (negative) |
| 0x14D8 | `lam_pjump_trans_a` | [med/fuel] P jump during transient (0) |
| 0x14E1 | `lam_pjump_trans_b` | [med/fuel] P jump during transient (0) |
| 0x14EA | `lam_int_boost_out` | [low/b27] integrator-step boost factor (>>5) outside deadband |
| 0x14EB | `lam_int_boost_in` | [low/b27] integrator-step boost factor (>>5) at deadband edge |
| 0x14EC | `lam_ol_target_curve` | [high/e3_j] open-loop / full-load lambda target over RPM (FD4A.12 = 0), via ptr prog 0x612E (E2 0x15AE); changed values in E3 |
| 0x1500 | `lam_ol_target_curve_alt` | [high/e3_j] open-loop lambda target when FD4A.12 (gear map), all 0 (E2 0x15C2) |
| 0x1517 | `fuel_fullload_baro_thr` | [low/b27] full-load entry: load_baro_inv max |
| 0x1518 | `fuel_fullload_e12b_thr` | [low/b27] full-load entry threshold on 0xE12B |
| 0x1519 | `fuel_fullload_ect_thr` | [low/b27] full-load entry: coolant max |
| 0x151A | `fuel_fullload_rpm_hi` | [low/b27] full-load entry: RPM upper bound |
| 0x151B | `fuel_fullload_rpm_lo` | [low/b27] full-load entry: RPM lower bound |
| 0x151C | `lam_fullload_delay` | [med/fuel] full-load open-loop delay vs RPM zoom |
| 0x1526 | `lam_overrun_o2_lean_thr` | [low/b27] O2 level above which overrun lean counts |
| 0x1527 | `lam_overrun_lean_cnt_max` | [low/b27] overrun lean count to set FD30.11 |
| 0x1528 | `lam_test_step_rpm` | [low/fuel] forced excursion step vs RPM (0) |
| 0x1531 | `lam_test_step_load` | [low/fuel] forced excursion step vs load (0) |
| 0x153A | `lam_excursion_lim_lo` | [low/b27] forced-excursion accumulator lower limit |
| 0x153B | `lam_excursion_lim_hi` | [low/b27] forced-excursion accumulator upper limit |
| 0x153C | `lam_o2_down_hi` | [med/q_io] downstream/cat O2 upper threshold (forced-excursion/cat-monitor branch of lam_controller) |
| 0x153D | `lam_o2_down_lo` | [med/q_io] downstream/cat O2 lower threshold (cat-monitor branch) |
| 0x153E | `lam_o2_down_hi2` | [low/q_io] downstream O2 forced-excursion end threshold (high) |
| 0x153F | `lam_o2_down_lo2` | [low/q_io] downstream O2 forced-excursion end threshold (low) |
| 0x1540 | `lam_test_rpm_lo` | [low/b27] forced-excursion enable: RPM lower bound |
| 0x1541 | `lam_test_rpm_hi` | [low/b27] forced-excursion enable: RPM upper bound |
| 0x1542 | `lam_test_load_lo` | [low/b27] forced-excursion enable: load lower bound |
| 0x1543 | `lam_test_load_hi` | [low/b27] forced-excursion enable: load upper bound |
| 0x1544 | `lam_test_ect_min` | [low/b27] forced-excursion enable: coolant minimum |
| 0x1545 | `lam_authority_hi` | [med/b27] lambda factor upper authority (x128 about 0x8000) |
| 0x1546 | `lam_authority_lo` | [med/b27] lambda factor lower authority (x128 about 0x8000) |
| 0x1548 | `lam_rear_kp` | [low/b26] downstream O2 trim proportional gain |
| 0x154C | `lam_rear_target_map` | [med/b26] downstream O2 target map (load x RPM-axis 0x5AC7) |
| 0x15A5 | `lam_rear_learn_rate` | [low/b26] rear integral -> learned offset transfer rate |
| 0x15A6 | `lam_rear_init_val` | [low/b26] downstream-trim init value (E070) |
| 0x15A7 | `lam_rear_target_default` | [low/b26] downstream target default (cal 0x0351.5 path) |
| 0x15B0 | `lam_o2_down_hi_thr` | [high/e3_g] downstream O2 high-voltage fault threshold (0x13143A, FD2C.14); E3 0xF6, E2 0xFF (disabled) |
| 0x15B2 | `lam_o2_down_lo_thr` | [high/e3_g] downstream O2 low-voltage fault threshold while trim active (0x13143A, FD2C.15); E3 0x02, E2 0x00 (disabled) |
| 0x15B3 | `lam_o2_down_overrun_thr` | [med/e3_g] downstream O2 must fall below this in overrun after integral > cal 0x2DE2, else FD2E.0 (0x13143A); E3 0x25, E2 0xFF (disabled); 0x15B4 = FD70.3 variant |
| 0x15B5 | `lam_o2_down_filt_coeff` | [low/b26] downstream O2 filter coefficient (E3FE) |
| 0x15B6 | `lam_o2_down_overrun_gain` | [med/e3_g] overrun airflow integral gain for the downstream lean-response check (0x13143A); E3 1, E2 0 |
| 0x15C5 | `lam_heater1_map_limit` | [med/fuel] heater 1 off above this MAP vs RPM |
| 0x15D1 | `lam_heater2_map_limit` | [low/fuel] heater 2 MAP limit vs RPM |
| 0x15DD | `lam_heater1_period` | [low/b27] upstream-heater PWM period count |
| 0x15DE | `lam_heater1_duty_preset` | [low/b27] upstream-heater duty preset |
| 0x15DF | `lam_heater1_step_up` | [low/b27] upstream-heater soft-start increment |
| 0x15E1 | `lam_heater2_duty_preset` | [low/b27] downstream-heater duty preset |
| 0x15E2 | `lam_heater2_step_up` | [low/b27] downstream-heater soft-start increment |
| 0x15E3 | `lam_heater_duty_top` | [low/b27] heater duty upper endpoint |
| 0x15E4 | `lam_heater_duty_bot` | [low/b27] heater duty lower endpoint |
| 0x15E5 | `lam_heater_res_filt_up` | [low/b27] heater-resistance filter coef (rising) |
| 0x15E6 | `lam_heater_res_filt_dn` | [low/b27] heater-resistance filter coef (falling) |
| 0x15E9 | `load_air_charge_div` | [low/fuel] E434 / k -> E163 |
| 0x15EC | `load_flow_gain_rpm` | [low/fuel] throttle model gain vs RPM |
| 0x15F5 | `load_flow_gain_rpm_alt` | [low/fuel] same, FD72.13 |
| 0x15FE | `load_pred_map_max` | [low/fuel] predicted MAP limit vs RPM |
| 0x1607 | `load_lead_gain_load` | [low/fuel] MAP lead gain vs load |
| 0x1610 | `load_lead_gain_decel` | [low/fuel] MAP lead gain vs RPM (falling) |
| 0x1619 | `load_lead_gain_accel` | [low/fuel] MAP lead gain vs RPM (rising) |
| 0x1622 | `load_pred_filt_coef_fast` | [med/b27] fast predicted-load filter coefficient |
| 0x1623 | `load_pred_blend_coef` | [med/b27] blend coef E42E/E430 -> pred MAP |
| 0x1624 | `load_vacuum_div` | [med/b27] divisor turning MAP vacuum into pred-curve index |
| 0x1625 | `load_pred_curve` | [low/fuel] used by 131e9e for E42E |
| 0x1630 | `load_trans_rpm_arr_a` | [high/e3_j] 20-byte RPM-index array read by load_transient_model 0x132200 |
| 0x1644 | `load_trans_rpm_arr_b` | [high/e3_j] 20-byte RPM-index array read by load_transient_model 0x1321E8 |
| 0x1658 | `load_trans_rpm_arr_c` | [high/e3_j] 20-byte RPM-index array read by load_transient_model 0x1321DA |
| 0x166E | `load_map_pred_filt_coef` | [med/b27] filter coef for E432 filtered pred MAP |
| 0x166F | `fuel_vacuum_corr_gain` | [low/fuel] E166 gain |
| 0x1670 | `ign_altmode_arm_count` | [med/b26] alt-ignition-mode request arm count (E015/E016) |
| 0x1671 | `crank_crank_rpm_vs_clt` | [med/crank_isr] substitute RPM vs coolant when not running |
| 0x167A | `crank_rpm_blend_thr` | [med/b27] RPM below which filtered RPM E444 blends |
| 0x167B | `crank_rpm_blend_coef` | [med/b27] blend coefficient for filtered RPM E444 |
| 0x167C | `ign_crank_ect_thr` | [high/ignition] coolant threshold warm/cold cranking curve |
| 0x167D | `ign_crank_adv_warm` | [high/ignition] cranking advance over RPM, warm |
| 0x1686 | `ign_crank_adv_cold` | [high/ignition] cranking advance over RPM, cold |
| 0x168F | `crank_rpm_drop_thr` | [low/crank_isr] T180 high-byte limit for sudden-period-change flag |
| 0x1690 | `crank_map_filt_coef` | [low/crank_isr] MAP sync-sample filter coefficient vs RPM/32 |
| 0x1699 | `ign_crank_adv_fixed` | [med/ignition] cranking advance when FD22.0 |
| 0x169A | `crank_running_rpm_thr` | [med/b27] coarse-RPM (E169) threshold engine running vs stopped |
| 0x169B | `idle_crank_accel_filt_coeff` | [med/b28] leaky-filter weight for crank accel e44e (=0x3A) |
| 0x169C | `idle_decel_accel_min` | [med/b28] min /crank accel/ to enable decel airboost (=8) |
| 0x169D | `idle_decel_accel_tbl` | [med/b28] 1D equidistant u8 table: airboost vs crank accel |
| 0x16A6 | `idle_decel_coolant_tbl` | [med/b28] 1D equidistant u8 table: airboost factor vs coolant |
| 0x16AF | `idle_decel_persist_tbl` | [med/b28] 1D equidistant u8 table: airboost factor vs persistence e16d |
| 0x16B8 | `idle_decel_persist_step` | [med/b28] persistence counter increment step (=0x7F) |
| 0x16B9 | `idle_decel_persist_gain` | [med/b28] gain applied to /accel/ in persistence update (=0x67) |
| 0x16BA | `idle_decel_enter_thr` | [med/b28] crank accel threshold to set decel flag FD36.0x100 (=0x0B) |
| 0x16BB | `idle_decel_exit_thr` | [med/b28] crank accel threshold to clear decel flag (=1) |
| 0x16BC | `idle_decel_persist_rpm_tbl` | [med/b28] 1D equidistant u8 table: persistence decay vs RPM/32 |
| 0x16C6 | `kwp_io_ctrl_params` | [med/e3_j] SID 0x30 actuator parameter records (4 B each, 0x16C6..0x16FE) pointed to by prog pool 0x1121B0; kwp_io_control 0x122FD6 |
| 0x1702 | `dtc_enable_coolant_hi` | [med/b28] coolant above this enables monitor (=0x34) |
| 0x1703 | `dtc_disable_coolant_lo` | [low/b28] coolant below this sets FD3A.0x100 (=0xFF) |
| 0x1704 | `dtc_enable_iat_hi` | [med/b28] IAT above this enables monitor (=0x34) |
| 0x1705 | `dtc_disable_iat_lo` | [low/b28] IAT below this sets FD3A.0x100 (=0xFF) |
| 0x1706 | `dtc_enable_baro_lo` | [med/b28] load_baro_inv below this enables monitor (=0x4A) |
| 0x1707 | `dtc_heal_timer_reload` | [med/b28] reload value for heal timer e017 (=0x49) |
| 0x1708 | `dtc_mon_prio_cal_1` | [med/b28] priority for monitor slot 1 -> e173 (=0x85) |
| 0x1709 | `dtc_mon_prio_cal_3` | [med/b28] priority for monitor slot 3 -> e175 (=0) |
| 0x170A | `dtc_mon_prio_cal_2` | [med/b28] priority for monitor slot 2 -> e174 (=0x45) |
| 0x170B | `dtc_mon_prio_cal_0` | [med/b28] priority for monitor slot 0 -> e172 (=0) |
| 0x170C | `diag_ss_vss_min_a` | [med/b29] steady-state vss lower bound, set A |
| 0x170D | `diag_ss_vss_max_a` | [med/b29] steady-state vss upper bound, set A |
| 0x170E | `diag_ss_vss_min_b` | [med/b29] steady-state vss lower bound, set B |
| 0x170F | `diag_ss_vss_max_b` | [med/b29] steady-state vss upper bound, set B |
| 0x1710 | `diag_ss_vss_margin` | [med/b29] steady-state vss hysteresis margin |
| 0x1711 | `diag_ss_rpm_min_a` | [med/b29] steady-state rpm (E169) lower bound, set A |
| 0x1712 | `diag_ss_rpm_max_a` | [med/b29] steady-state rpm upper bound, set A |
| 0x1713 | `diag_ss_rpm_min_b` | [med/b29] steady-state rpm lower bound, set B |
| 0x1714 | `diag_ss_rpm_max_b` | [med/b29] steady-state rpm upper bound, set B |
| 0x1715 | `diag_ss_rpm_margin` | [med/b29] steady-state rpm hysteresis margin |
| 0x1716 | `diag_ss_load_min_a` | [med/b29] steady-state model-load lower bound, set A |
| 0x1717 | `diag_ss_load_max_a` | [med/b29] steady-state model-load upper bound, set A |
| 0x1718 | `diag_ss_load_min_b` | [med/b29] steady-state model-load lower bound, set B |
| 0x1719 | `diag_ss_load_max_b` | [med/b29] steady-state model-load upper bound, set B |
| 0x171A | `diag_ss_load_margin` | [med/b29] steady-state model-load hysteresis margin |
| 0x171B | `diag_ss_load_dev_a` | [med/b29] max instant-vs-filtered load deviation, set A |
| 0x171C | `diag_ss_load_dev_b` | [med/b29] max instant-vs-filtered load deviation, set B |
| 0x171D | `diag_ss_coolant_min_a` | [med/b29] steady-state coolant minimum, set A |
| 0x171E | `diag_ss_coolant_min_b` | [med/b29] steady-state coolant minimum, set B |
| 0x171F | `diag_catmon_o2_mid_thr` | [low/b28] catalyst-monitor O2/lambda midpoint threshold (=0x40) |
| 0x1723 | `diag_catmon_timer_reload` | [low/b28] catalyst-monitor step timer reload e180 (=0x0A) |
| 0x1724 | `diag_catmon_meas_time` | [low/b28] catalyst-monitor measurement window timer (=0x0A) |
| 0x1725 | `diag_catmon_max_cycles` | [low/b28] catalyst-monitor max cycle count (=0x0C) |
| 0x172A | `diag_catmon_tol_cold` | [low/b28] catalyst-monitor stability tolerance (cold) |
| 0x172B | `diag_catmon_tol_hot` | [low/b28] catalyst-monitor stability tolerance (hot) |
| 0x172C | `diag_catmon_setpoint_default` | [low/b28] catalyst-monitor default setpoint when OBD path |
| 0x172D | `diag_ss_counter_limit` | [low/b29] upper limit for steady-state stability counter 0xE18C |
| 0x172E | `diag_catmon_setpoint_tbl` | [low/b28] 1D equidistant u8 table: lambda setpoint vs level (axis flash 0x5ac3) |
| 0x173F | `diag_catmon_threshold_tbl` | [low/b28] 1D equidistant u8 table: pass threshold vs level (axis flash 0x5ac3) |
| 0x1751 | `diag_model_load_gain` | [med/b29] scaling gain applied to modeled load byte |
| 0x1752 | `diag_model_load_filt_k` | [med/b29] low-pass filter constant for 0xE484 |
| 0x1832 | `diag_model_exh_corr_default` | [low/b29] default for 0xE18F exhaust-model correction |
| 0x1833 | `diag_model_exh_window_lo` | [med/b29] exhaust-model plausibility window low (FD3C.7) |
| 0x1834 | `diag_model_exh_window_hi` | [med/b29] exhaust-model plausibility window high (FD3C.7) |
| 0x1835 | `diag_o2_down_filt1_k` | [high/b29] fast O2-downstream filter constant (0xE486) |
| 0x1836 | `diag_o2_down_filt2_k` | [high/b29] slow O2-downstream filter constant (0xE488) |
| 0x1837 | `diag_lambda_dev_filt_k` | [med/b29] lambda-deviation filter constant (0xE48A) |
| 0x1838 | `diag_map_filt_k` | [high/b29] MAP filter constant (0xE48C) |
| 0x1839 | `diag_sensor_debounce_reload1` | [high/b29] reload for sensor debounce counter E191 |
| 0x183A | `diag_sensor_debounce_reload2` | [high/b29] reload for sensor debounce counter E192 |
| 0x183B | `diag_sensor_debounce_reload3` | [high/b29] reload for sensor debounce counter E193 |
| 0x183C | `diag_sensor_debounce_reload4` | [high/b29] reload for sensor debounce counter E194 |
| 0x183D | `diag_sensor_debounce_reload5` | [high/b29] reload for sensor debounce counter E195 |
| 0x183E | `diag_sensor_debounce_reload6` | [high/b29] reload for sensor debounce counter E196 |
| 0x183F | `diag_e071_value_a` | [low/b29] 0xE071 state value A (0x134156) |
| 0x1840 | `diag_e071_value_b` | [low/b29] 0xE071 state value B (0x134156) |
| 0x1841 | `diag_latch_reload_slow` | [med/b29] reload for slow latch counter E197 |
| 0x1842 | `diag_latch_reload_fast` | [med/b29] reload for fast latch counter E198 |
| 0x1843 | `dtc_debounce_cfg` | [med/b29] per-fault debounce config, 3 bytes/fault: +0 confirm thr, +1 default count, +2 step |
| 0x1844 | `dtc_debounce_cfg_cnt` | [high/e3_j] field +1 of dtc_debounce_cfg (default count), read [r5+#0x1844] by dtc_confirm 0x1353BE/0x13540A. Correction: not an ignition step table |
| 0x18B2 | `dtc_heal_reload` | [med/b29] heal-counter reload value (0x134EFC) |
| 0x18B3 | `diag_warmup_coolant_delta` | [low/b29] coolant rise above baseline for warm-up gate |
| 0x18B4 | `diag_warmup_coolant_min` | [low/b29] absolute coolant minimum for warm-up gate |
| 0x18B5 | `diag_warmup_latch_init` | [med/b29] init/default value for warm-up latch 0xE054 |
| 0x18B6 | `obd_readiness_force_step` | [high/e3_g] E3 new: per-cycle step added to 0xE741 (=0, feature inert) |
| 0x18B7 | `diag_mon_a_coolant_min` | [med/b30] monitor-A min coolant enable threshold |
| 0x18B8 | `diag_mon_a_iat_min` | [med/b30] monitor-A min IAT enable threshold |
| 0x18B9 | `diag_mon_a_baro_inv_max` | [med/b30] monitor-A max baro-inv (min altitude pressure) threshold |
| 0x18BA | `diag_steady_aircharge_tol` | [med/b30] steady-state air-charge tolerance |
| 0x18BB | `diag_steady_rpm_tol` | [med/b30] steady-state RPM/32 tolerance |
| 0x18BC | `diag_steady_rpm_tol2` | [low/b30] steady-state RPM/32 tolerance (branch 2) |
| 0x18BD | `diag_steady_rpm_ref` | [low/b30] steady-state RPM/32 reference |
| 0x18BE | `diag_steady_map_tol` | [med/b30] steady-state MAP tolerance |
| 0x18BF | `diag_steady_map_ref` | [med/b30] steady-state MAP reference |
| 0x18C0 | `diag_mon_a_altmode_mult` | [med/e3_g] value for ign_altmode_load_mult E1E5 when cal 0x138 bits 3 and 4 set |
| 0x18C1 | `diag_mon_a_timer_init` | [med/b30] monitor-A timer preload (e1b9) |
| 0x18C2 | `diag_mon_a_timer2_init` | [med/e3_g] monitor-A phase-2 time (E1E6) |
| 0x18C4 | `lam_adapt_timer_init` | [med/e3_g] fuel-system persistence/evaluation timer preset (30) |
| 0x18C5 | `lam_adapt_cell_init1` | [low/b30] lambda-adapt cell init value 1 |
| 0x18C6 | `lam_adapt_cell_init2` | [low/b30] lambda-adapt cell init value 2 |
| 0x18C7 | `lam_adapt_in_add_lo` | [low/b30] lambda-adapt add window low |
| 0x18C8 | `lam_adapt_in_add_hi` | [low/b30] lambda-adapt add window high |
| 0x18C9 | `lam_adapt_in_mul_lo` | [low/b30] lambda-adapt mul window low |
| 0x18CA | `lam_adapt_in_mul_hi` | [low/b30] lambda-adapt mul window high |
| 0x18CB | `lam_adapt_add_delta0` | [low/b30] lambda-adapt add delta threshold |
| 0x18CC | `lam_adapt_mul_delta0` | [low/b30] lambda-adapt mul delta threshold |
| 0x18CD | `lam_adapt_add_delta1` | [low/b30] lambda-adapt add delta threshold 2 |
| 0x18CF | `diag_mon_c_opt0_a` | [low/b30] monitor-C option value (FD74.3=0) |
| 0x18D0 | `diag_mon_c_opt0_b` | [low/b30] monitor-C option value (FD74.3=1) |
| 0x18D1 | `diag_mon_c_opt1_a` | [low/b30] monitor-C option value (FD74.3=0) |
| 0x18D2 | `diag_mon_c_opt1_b` | [low/b30] monitor-C option value (FD74.3=1) |
| 0x18D3 | `diag_mon_c_accum_limit_a` | [low/b30] monitor-C accumulator limit (*256), FD74.3=0 |
| 0x18D4 | `diag_mon_c_accum_limit_b` | [low/b30] monitor-C accumulator limit (*256), FD74.3=1 |
| 0x18D5 | `diag_mon_c_count_limit_a` | [low/b30] monitor-C count limit, FD74.3=0 |
| 0x18D6 | `diag_mon_c_count_limit_b` | [low/b30] monitor-C count limit, FD74.3=1 |
| 0x18D7 | `diag_mon_c_activation_max` | [low/b30] monitor-C activation-count ceiling (e1c9) |
| 0x191A | `diag_mon_d_start_delay` | [med/e3_g] misfire monitor start delay preset (E200) |
| 0x1A23 | `diag_misfire_win_b_repeat` | [med/e3_g] consecutive long windows over threshold before id 0x22 fault |
| 0x1A29 | `diag_misfire_ratio_threshold` | [med/b30] per-cylinder misfire ratio flag threshold (q8) |
| 0x1A61 | `diag_mon_e_flag0_init` | [low/b30] monitor-E flag0 preload (e03c) |
| 0x1A62 | `diag_mon_e_flag1_init` | [low/b30] monitor-E flag1 preload (e03d) |
| 0x1A63 | `diag_mon_e_e56a_min` | [low/b30] monitor-E min for e56a high byte |
| 0x1A64 | `diag_mon_e_e484_scale` | [low/b30] monitor-E scale on e484 high byte (>>7) |
| 0x1A65 | `diag_mon_e_map_lo_off` | [low/b30] monitor-E MAP low offset vs baro-inv |
| 0x1A66 | `diag_mon_e_map_hi_off` | [low/b30] monitor-E MAP high offset vs baro-inv |
| 0x1A67 | `diag_mon_e_map_dev_max` | [low/b30] monitor-E /map-e48c/ max deviation |
| 0x1A68 | `diag_mon_e_throttle_lo` | [low/b30] monitor-E min throttle (e18d) |
| 0x1A69 | `diag_mon_e_throttle_hi` | [low/b30] monitor-E max throttle (e18d) |
| 0x1A6A | `diag_mon_e_coolant_min` | [low/b30] monitor-E min coolant |
| 0x1A6B | `diag_mon_e_threshold_off` | [low/b30] monitor-E threshold offset (e1dd) |
| 0x1A7D | `inj_seq_param_b` | [low/b31] [low/inj] E1E2 value when cal 0x33D.0 clear |
| 0x1A7E | `inj_seq_param_a` | [low/b31] [low/inj] E1E2 value when cal 0x33D.0 set |
| 0x1A7F | `fuel_start_cond_map_lo` | [med/b31] [med/fuel] MAP lower bound for start class 0x40 FD46.0 arm |
| 0x1A80 | `fuel_start_cond_map_hi` | [med/b31] [med/fuel] MAP upper bound for start class 0x40 |
| 0x1A81 | `fuel_start_cond_rpm_lo` | [med/b31] [med/fuel] RPM/32 lower bound for start class 0x40 |
| 0x1A82 | `fuel_start_cond_rpm_hi` | [med/b31] [med/fuel] RPM/32 upper bound for start class 0x40 |
| 0x1A83 | `ign_cyl_trim_ol` | [high/e3_h] [high/e3_h] after-start per-cylinder spark trim, idle closed-loop inactive (FD26.7=0), bytes 0x1A83/0x1A87/0x1A89/0x1A85 for cyl idx 0..3; interleaved with ign_cyl_trim (0x1A84..) set for FD26.7=1; all 0 (new layout in E3) |
| 0x1A84 | `ign_cyl_trim` | [med/ignition] per-cylinder trims [4] (disabled by 0x338.6) |
| 0x1A9C | `fuel_afterstart_air_curve_a` | [med/e3_j] after-start idle-air curve over time since start /16 (0xE218), read by 0x137B70 at 0x137D10 (E2 0x1B59). First 4 points 0A 16 16 15 differ from stock 8201010375 (00 02 05 0A) |
| 0x1BA3 | `ign_afterstart_decay` | [med/ignition] E1E5 decay step |
| 0x1BA4 | `ign_afterstart_recover_step` | [low/b31] [low/ign] E1E5 recover (+) step |
| 0x1BA5 | `fuel_afterstart_spark_step` | [low/b31] [low/fuel] E1EC decay/recover step |
| 0x1BA6 | `fuel_fullload_blend_step` | [low/b31] [low/fuel] E1E6 blend up/down step |
| 0x1BA7 | `fuel_afterstart_spark_curve_a` | [med/e3_j] after-start idle-spark term over time since start /16 (0xE218), FD1E.5 clear, read by 0x137D40 at 0x137DAE (E2 0x1C64, all 0). First 4 points 13 13 13 13 differ from stock 8201010375 (00 03 05 0D) |
| 0x1BEB | `fuel_afterstart_air_dn_step` | [low/b31] [low/fuel] E1F0 down step |
| 0x1BEC | `fuel_afterstart_air_up_step` | [low/b31] [low/fuel] E1F0 up step |
| 0x1BED | `fuel_start_class_exit_en` | [med/e3_h] [med/e3_h] fuel_start_classify: if nonzero and FD6E.10 set -> start class 0x60 (new in E3, value 0) |
| 0x1BFB | `cool_sm_coolant_thr` | [low/b31] [low/out] coolant threshold gating FD46.7 in cool_output_ramp_sm |
| 0x1C05 | `cool_ramp_tick_reload` | [low/b31] [low/out] E1F6 ramp tick reload |
| 0x1C06 | `restart_tick_reload_lo` | [low/b31] [low/fuel] restart tick reload (E6BF<=0x80) |
| 0x1C07 | `restart_tick_reload_hi` | [low/b31] [low/fuel] restart tick reload (E6BF>0x80) |
| 0x1C08 | `restart_tick_reload_dflt` | [low/b31] [low/fuel] restart tick reload (E1FA default) |
| 0x1C09 | `restart_coolant_limit` | [med/b31] [med/fuel] coolant above which restart enrichment is disabled |
| 0x1C0A | `fuel_restart_factor_curve` | [low/fuel] hot-restart start fuel factor |
| 0x1C13 | `restart_counter_end` | [low/b31] [low/fuel] E6BF end threshold (0x13785C) |
| 0x1C14 | `restart_coolant_win_lo` | [low/b31] [low/fuel] lower delta vs E6BE for FD46.9 |
| 0x1C15 | `restart_coolant_win_hi` | [low/b31] [low/fuel] upper delta vs E6BE for FD46.9 |
| 0x1C16 | `restart_lerp_f1` | [low/b31] [low/fuel] lerp factor (first entry, 0x1378A2) |
| 0x1C17 | `restart_lerp_f2` | [low/b31] [low/fuel] lerp factor (subsequent, 0x1378A2) |
| 0x1C21 | `restart_factor_scale` | [low/b31] [low/fuel] E1F9 scale when FDD4.14 set and FDD2.6 clear |
| 0x1C22 | `aux_mode_coolant_hi` | [low/b31] [low/out] aux-mode coolant window upper bound |
| 0x1C23 | `aux_mode_coolant_lo` | [low/b31] [low/out] aux-mode coolant window lower bound |
| 0x1C24 | `aux_mode_vss_thr` | [low/b31] [low/out] aux-mode vehicle-speed threshold |
| 0x1C25 | `aux_mode_map_hyst_on` | [high/e3_h] [high/e3_h] aux_mode_state_machine: FD42.13 set when sens_map > this; cleared below this minus cal 0x1C26 (E2 0x1CE1/0x1CE2) |
| 0x1C41 | `nvm_save_pending_delay_init` | [med/b32] reload value (=16) for nvm_save_pending_delay 0xE1FD |
| 0x1C42 | `ign_iat_corr_curve` | [med/ignition] IAT correction (value-128) |
| 0x1C53 | `ign_iat_corr_load_min` | [med/ignition] load threshold for IAT correction |
| 0x1C55 | `sens_iat_default` | [med/sensors_idle_ac] 96 (20 C); 0x1D10 limit 144 |
| 0x1C57 | `sens_coolant_default` | [med/sensors_idle_ac] 96 (20 C) limp; 0x1D12 warm-up target 208 |
| 0x1C5A | `coolant_thr_fd6a3` | [med/b33] coolant threshold: below -> set FD6A.3 |
| 0x1C5B | `coolant_thr_fd6a4` | [med/b33] coolant threshold: below -> set FD6A.4 |
| 0x1C5C | `crank_stall_coolant_thr` | [med/b33] coolant threshold: below -> keep long stall timeout (FD6A.5) |
| 0x1C5D | `crank_stall_coolant_thr2` | [med/b33] coolant threshold: below -> use timeout 0x2eac else 0x2eae |
| 0x1C70 | `gauge_integ_up_gain` | [low/b33] gauge up-integrator gain (128) |
| 0x1C71 | `gauge_integ_dn_gain` | [low/b33] gauge down-integrator gain (13) |
| 0x1C72 | `gauge_batt_lerp` | [low/b33] gauge battery filter lerp factor (76) |
| 0x1C73 | `gauge_iat_thr` | [low/b33] param for IAT-index floor compare (0) |
| 0x1C74 | `gauge_batt_init` | [low/b33] init value for gauge_batt_init_flag (78) |
| 0x1C75 | `gauge_immo_ok_init` | [low/b33] init value for gauge_immo_ok_flag (0) |
| 0x1C76 | `gauge_level_hold_init` | [low/b33] init value for gauge_level_hold_flag (0) |
| 0x1C77 | `gauge_level_factor_1` | [low/b33] level-1 factor (10) |
| 0x1C78 | `gauge_level_factor_2` | [low/b33] level-2 factor (20) |
| 0x1C79 | `gauge_level_factor_3` | [low/b33] level-3 factor (30) |
| 0x1C8C | `inj_prime_default` | [low/fuel] priming pulse on sensor fault |
| 0x1C8D | `fuel_crank_baro_gain` | [med/fuel] cranking/prime altitude reduction |
| 0x1C8E | `inj_prime_const_1d4c` | [low/b34] priming constant mirrored to E235 (=13) |
| 0x1C8F | `inj_prime_restart_gain` | [low/b34] restart-factor gain in prime calc (=128) |
| 0x1C90 | `inj_prime_clt` | [med/fuel] priming pulse vs coolant |
| 0x1C9B | `inj_prime_batt` | [med/fuel] priming battery correction |
| 0x1CA4 | `fuel_crank_clt` | [high/fuel] cranking fuel vs coolant |
| 0x1CB5 | `fuel_crank_rpm` | [high/fuel] cranking fuel factor vs RPM |
| 0x1CBE | `fuel_crank_decay` | [med/fuel] cranking fuel decay after start vs coolant |
| 0x1CCF | `fuel_crank_batt` | [med/fuel] cranking battery correction |
| 0x1CD8 | `inj_prime_batt_clt_thresh` | [med/b34] CLT/IAT threshold to apply prime battery correction (=0) |
| 0x1CD9 | `inj_eoi_angle_b` | [med/fuel] end-of-injection angle vs RPM (E237 = 255) |
| 0x1CED | `inj_eoi_angle_a` | [med/fuel] end-of-injection angle vs RPM (E237 = 0) |
| 0x1D01 | `inj_eoi_blend_up_rate` | [high/b34] EOI blend E237 ramp-up step at full throttle (=4) |
| 0x1D02 | `inj_eoi_blend_dn_rate` | [high/b34] EOI blend E237 ramp-down step (=2) |
| 0x1D03 | `inj_eoi_blend_clt_thresh` | [high/b34] CLT threshold for EOI blend ramp-up (=176) |
| 0x1D04 | `inj_eoi_angle_fixed` | [high/b34] fixed EOI angle when option 0x350.7 set (=28, 3deg) |
| 0x1D05 | `inj_extra_load_diff_thresh` | [med/b34] predicted-vs-cyl load diff to trigger extra injection (=28) |
| 0x1D06 | `inj_extra_load_ratio` | [low/b34] load ratio gate for extra injection (=205/256) |
| 0x1D10 | `fuel_cut_resume_step` | [med/fuel] cylinder re-enable delay after overrun cut vs RPM/32 |
| 0x1D1A | `inj_start_events` | [low/fuel] start-phase event count vs coolant |
| 0x1D23 | `inj_start_cyl_delay` | [med/b34] start-sequence per-cylinder enable delay (=0) |
| 0x1D24 | `inj_pw_early_factor` | [med/b34] early/reference pulse factor E538 = eff*cal/256 (=64=0.25) |
| 0x1D25 | `inj_start_rpm_thresh` | [med/b34] RPM/32 threshold during start state 0x30 (=16, ~512 rpm) |
| 0x1D26 | `inj_pair_split_baro_gain` | [low/b34] baro weighting for pair-split MAP axis (=0) |
| 0x1D27 | `inj_cyl_trim` | [low/fuel] per-cylinder trims 0x1DE5..0x1DE8 (128) |
| 0x1D28 | `inj_cyl_trim_cl` | [high/e3_h] [high/e3_h] class-0x40 start per-cylinder fuel trim set for idle closed-loop active (FD26.7=1): 0x1D28/0x1D2A/0x1D2C/0x1D2E; inj_cyl_trim 0x1D27/29/2B/2D is the FD26.7=0 set; all 0x80 (x1.0) |
| 0x1D29 | `inj_cyl_trim1` | [med/b34] fixed per-cylinder trim, cyl1 (FD46.0 path, =128) |
| 0x1D2B | `inj_cyl_trim2` | [med/b34] fixed per-cylinder trim, cyl2 (=128) |
| 0x1D2D | `inj_cyl_trim3` | [med/b34] fixed per-cylinder trim, cyl3 (=144) |
| 0x1D2F | `inj_pair_split_b_map` | [low/fuel] pair split factor B (load x RPM) |
| 0x1D80 | `inj_pair_split_a_map` | [low/fuel] pair split factor A (load x RPM) |
| 0x1DD1 | `inj_pair_split_fixed_b` | [low/b34] fixed pair-split factor B (FD16.10, =108) |
| 0x1DD2 | `inj_pair_split_fixed_a` | [low/b34] fixed pair-split factor A (FD16.10, =140) |
| 0x1DD3 | `inj_pair_split_purge_gain` | [med/b34] purge-split scale applied with E0B3 (=128) |
| 0x1DD4 | `inj_pair_split_a_clt2` | [low/fuel] pair split A vs coolant (FD6E.7) |
| 0x1DDD | `inj_pair_split_b_clt2` | [low/fuel] pair split B vs coolant (FD6E.7) |
| 0x1DE6 | `inj_pair_split_a_clt` | [low/fuel] pair split A vs coolant |
| 0x1DEF | `inj_pair_split_b_clt` | [low/fuel] pair split B vs coolant |
| 0x1DF8 | `inj_pair_split_b_cold` | [low/fuel] pair split B vs enrichment (cold) |
| 0x1E01 | `inj_pair_split_a_cold` | [low/fuel] pair split A vs enrichment (cold) |
| 0x1E0A | `inj_pair_split_clt_thresh` | [low/b34] CLT threshold for cold pair-split path (=128) |
| 0x1E0B | `fuel_pw_common_filt_k` | [low/b34] filter coefficient for E54A (=0 -> inert) |
| 0x1E0C | `inj_test_rpm_thresh` | [low/b34] RPM/32 threshold for test injection override (=0) |
| 0x1F18 | `fuel_film_gain_decel` | [med/fuel] film gain when film shrinks vs coolant |
| 0x1F29 | `fuel_film_tau_decel` | [med/fuel] film time constant when film shrinks |
| 0x1F3A | `fuel_film_crank_window` | [low/fuel] crank deadband window E02C vs coolant |
| 0x1F43 | `fuel_film_tipin_extra` | [low/fuel] E261 vs coolant after big tip-in |
| 0x1F54 | `fuel_film_tipin_init` | [med/b34] wall-film tip-in hold counter init (=235) |
| 0x1F55 | `fuel_film_tipin_thresh` | [low/b34] wall-film tip-in active threshold (=16) |
| 0x1F56 | `fuel_film_as_count_init` | [low/b34] after-start wall-film outer counter init (=0) |
| 0x1F57 | `fuel_film_mass_fixed` | [low/b34] fixed wall-film mass factor (option 0x2F18 path, =0) |
| 0x1F59 | `fuel_film_gain_fixed_dn` | [low/b34] fixed wall-film gain, draining (=0) |
| 0x1F5A | `fuel_film_rate_fixed_up` | [low/b34] fixed wall-film rate, filling (=0) |
| 0x1F5B | `fuel_film_rate_fixed_dn` | [low/b34] fixed wall-film rate, draining (=0) |
| 0x1F5C | `fuel_trans_progress_div` | [low/b34] divisor for transient progress E260 = E55A/cal (=9) |
| 0x1F67 | `fuel_trans_as_add` | [low/fuel] alt transient add vs after-start timer (0) |
| 0x1F70 | `fuel_trans_as_sub` | [low/fuel] alt transient sub vs after-start timer (0) |
| 0x1F79 | `fuel_trans_as_scale` | [low/b34] transient after-start scale (option 0x2F18 path, =0) |
| 0x1F7A | `fuel_film_rpm_gate_hyst` | [med/b34] wall-film RPM gate hysteresis (=3) |
| 0x1F7B | `fuel_film_rpm_gate` | [med/b34] wall-film RPM/32 gate (=26, ~832 rpm) |
| 0x1F7C | `fuel_film_crank_gate_init` | [low/b34] wall-film crank-gate latch init (=8) |
| 0x1F7D | `fuel_afterstart_clt` | [med/fuel] after-start enrichment initial vs coolant |
| 0x1F8E | `fuel_afterstart_hot_iat` | [med/fuel] after-start enrichment, hot restart, vs IAT |
| 0x1F9F | `fuel_as_hot_clt_thr` | [med/b34] hot-restart after-start CLT threshold, no-restart-flag (=255) |
| 0x1FA0 | `fuel_as_hot_iat_thr` | [med/b34] hot-restart after-start IAT threshold, no-restart-flag (=255) |
| 0x1FA1 | `fuel_as_hot_clt_thr2` | [med/b34] hot-restart after-start CLT threshold, restart-flag (=192) |
| 0x1FA2 | `fuel_as_hot_iat_thr2` | [med/b34] hot-restart after-start IAT threshold, restart-flag (=152) |
| 0x1FA3 | `fuel_afterstart_decay_period` | [med/fuel] decay step period vs coolant |
| 0x1FAE | `fuel_afterstart_period_hot` | [med/fuel] decay period, hot restart |
| 0x1FAF | `fuel_afterstart_decay` | [med/fuel] decay multiplier /256 (252) |
| 0x1FB0 | `fuel_as_restart_gain` | [low/b34] restart-factor gain for after-start seed (=200) |
| 0x1FB1 | `fuel_enrich_gate_runtime_off` | [low/b34] runtime offset for after-start enable gate (=0) |
| 0x1FB2 | `fuel_enrich_gate_clt` | [low/b34] CLT threshold for after-start enable gate (=255) |
| 0x1FB3 | `fuel_warmup_clt_alt` | [med/fuel] warm-up enrichment vs coolant (FD70.11 path) |
| 0x1FBC | `fuel_warmup_clt` | [med/fuel] warm-up enrichment vs coolant (32 neutral) |
| 0x1FCD | `fuel_warmup_alt_timer_init` | [low/b34] warm-up alt-curve delay counter init (=0) |
| 0x1FCE | `fuel_warmup_alt_hold_init` | [low/b34] warm-up alt-curve hold counter init (=128) |
| 0x1FCF | `fuel_warmup_load_map` | [med/fuel] warm-up load correction RPM x rel. MAP |
| 0x2083 | `fuel_warmup_load_weight` | [med/fuel] weight of 0x2089 vs coolant |
| 0x2094 | `fuel_fullload_enrich_map` | [med/fuel] full-load enrichment RPM x rel. MAP (32 neutral) |
| 0x2148 | `fuel_fullload_enrich_clt` | [med/fuel] full-load enrichment coolant term (128 neutral) |
| 0x2159 | `fuel_chargetemp_rpm` | [med/fuel] charge temp blend vs RPM |
| 0x216A | `fuel_chargetemp_map` | [med/fuel] charge temp blend vs MAP |
| 0x2173 | `fuel_chargetemp_offset` | [med/fuel] charge temp blend offset |
| 0x217D | `load_map_diag_min` | [low/b35] MAP high-byte min for rate diag (DTC 2), =5 |
| 0x217F | `load_map_diag_maxdiff` | [low/b35] max MAP step before DTC 2, =2 |
| 0x2189 | `sens_tps_map_div` | [low/b35] divisor for TPS->MAP table index (E42C/div), =71 |
| 0x218A | `sens_tps_map_rel_min` | [low/b35] min sens_tps_rel for TPS-MAP recovery, =3 |
| 0x218B | `sens_tps_map_rpm_min` | [low/b35] min engine_rpm_div32 for TPS-MAP recovery, =19 |
| 0x218C | `load_map_diag_debounce` | [low/b35] DTC 2 debounce count, =1 |
| 0x218D | `sens_tps_map_diff_lim` | [low/b35] E274 limit before TPS-MAP recovery, =24 |
| 0x218E | `sens_tps_map_load_hi` | [low/b35] upper MAP byte for TPS-MAP recovery window, =160 |
| 0x218F | `sens_tps_map_load_lo` | [low/b35] lower MAP byte for TPS-MAP recovery window, =3 |
| 0x2190 | `load_map_baro_hi` | [low/b35] standstill baro-learn upper limit (used as ~value), =11 |
| 0x2191 | `load_map_baro_diff_lo` | [low/b35] standstill baro-learn min delta, =6 |
| 0x2192 | `load_map_baro_lo` | [low/b35] standstill baro-learn lower limit, =96 |
| 0x2193 | `load_map_baro_cnt` | [low/b35] standstill baro-learn confirm count (E27C limit), =3 |
| 0x2194 | `sens_tps_closed_max` | [med/sensors_idle_ac] max learned closed TPS (63) |
| 0x2195 | `sens_tps_closed_fault_off` | [low/b35] offset added to closed_learn on fault (clamp to max), =3 |
| 0x2196 | `sens_tps_closed_win` | [low/b35] TPS closed-window width (with 0x2253), =2 |
| 0x2197 | `sens_tps_learn_win1` | [med/b35] TPS closed-learn window 1, =4 |
| 0x2198 | `sens_tps_learn_win2` | [med/b35] TPS closed-learn window 2, =31 |
| 0x2199 | `sens_tps_closed_hyst` | [med/b35] TPS closed/idle-switch hysteresis, =2 |
| 0x219A | `sens_tps_learn_step_max` | [low/b35] max TPS step (E272) to allow closed lerp, =2 |
| 0x219B | `sens_tps_closed_jump` | [med/b35] TPS jump above closed to reset averaging, =3 |
| 0x219C | `sens_tps_closed_lerp` | [med/b35] TPS closed-average lerp coefficient, =16 |
| 0x219D | `sens_tps_learn_cnt1_init` | [med/b35] TPS closed-learn counter 1 reload (E275), =4 |
| 0x219E | `sens_tps_learn_cnt2_init` | [med/b35] TPS closed-learn counter 2 reload (E276), =30 |
| 0x219F | `sens_tps_rel_hyst` | [med/b35] relative-throttle / full-load hysteresis, =6 |
| 0x21A0 | `sens_tps_wot_thr` | [med/b35] WOT relative-throttle threshold (FD6C.6), =158 |
| 0x21A1 | `sens_tps_fullload_curve` | [med/sensors_idle_ac] full-load TPS threshold vs RPM |
| 0x21AA | `load_baro_subst` | [med/b35] baro substitute value when MAP faulted (FDDA.13), =8 |
| 0x21AB | `load_baro_rpm32_max` | [low/b35] max engine_rpm_div32 for idle baro learn, =172 |
| 0x21AC | `load_map_baro_maxdiff` | [low/b35] max /ref-map/ for standstill baro learn, =2 |
| 0x21AD | `load_baro_idle_offset` | [low/fuel] MAP-to-baro offset at idle vs RPM |
| 0x21B6 | `load_baro_learn_delay` | [med/b35] idle baro-learn arming delay (init of E278), =23 |
| 0x21B7 | `sens_tps_subst_curve` | [med/sensors_idle_ac] TPS substitute vs RPM |
| 0x21C0 | `fuel_alt_offset_gain` | [low/b35] altitude fuel offset gain (E26A = gain*baro_inv/256) |
| 0x21C1 | `coolant_warm_thr` | [med/b35] coolant-warm latch threshold (FD4E.13); =0xFF (dormant) |
| 0x21C2 | `coolant_warm_hyst` | [med/b35] coolant-warm latch hysteresis; =0 |
| 0x21C3 | `load_map_plaus` | [low/fuel] MAP plausibility limit |
| 0x21CC | `map_plaus_ramp_reset` | [low/b35] E27B value at which MAP-plaus ramp resets, =30 |
| 0x21CD | `batt_filt_coeff` | [med/b35] fast battery filter (adc_batt_filt) lerp coefficient, =96 |
| 0x21CE | `batt_filt_init` | [low/b35] adc_batt_filt init value on key voltage lost, =191 |
| 0x21CF | `batt_slow_filt_coeff` | [med/b35] slow battery filter (E56A) lerp coefficient, =4 |
| 0x21D0 | `batt_filt_init_mode` | [low/b35] init value for E01C (slow-filter mode) on first pass, =78 |
| 0x21D1 | `batt_adapt_thr` | [low/b35] E56A high-byte setpoint for E6C2 adaptation, =150 |
| 0x21D2 | `batt_adapt_rate_dn` | [low/b35] E6C2 down-adaptation rate (q8 mul), =128 |
| 0x21D3 | `batt_adapt_rate_up` | [low/b35] E6C2 up-adaptation rate (q8 mul), =192 |
| 0x21D4 | `batt_adapt_out_curve` | [low/b35] curve E6C2 -> E27F (equidistant axis 0x5AC2) |
| 0x21DD | `inj_deadtime_batt` | [high/fuel] dead time vs battery (x2 counts) |
| 0x21E6 | `load_lowflag_thr_hi_curve` | [med/b35] load upper threshold vs RPM to clear FD72.11 (axis 0x5AC3) |
| 0x21F7 | `load_lowflag_thr_lo_curve` | [med/b35] load lower threshold vs RPM to set FD72.11 (axis 0x5AC3) |
| 0x2208 | `vss_timeout_limit` | [med/b35] VSS no-pulse timeout count -> DTC 8 / zero speed, =32 |
| 0x220A | `vss_plaus_rpm32_lo` | [med/b35] lower engine_rpm_div32 for VSS plausibility window, =62 |
| 0x220B | `vss_plaus_rpm32_hi` | [med/b35] upper engine_rpm_div32 for VSS plausibility window, =188 |
| 0x220C | `vss_plaus_map_min` | [med/b35] min MAP for VSS plausibility check A, =128 |
| 0x220D | `vss_plaus_rpm_diff` | [low/b35] max RPM change allowed in plausibility window, =5 |
| 0x220E | `vss_plaus_speed_min` | [med/b35] min raw speed considered valid in check A, =10 |
| 0x220F | `vss_plaus_cnt_a_lim` | [med/b35] VSS plausibility counter A limit (DTC 8), =39 |
| 0x2210 | `vss_plaus_cnt_b_lim` | [med/b35] VSS plausibility counter B limit (DTC 8), =255 |
| 0x2211 | `vss_fault_hold_reload` | [med/b35] E02D reload after VSS fault, =16 |
| 0x2212 | `vss_plaus_load_curve` | [med/b35] load-vs-RPM curve for VSS plausibility check B (axis 0x5AC2) |
| 0x221B | `vss_present_hold_reload` | [med/b35] E049 speed-present hold reload, =12 |
| 0x221C | `vss_speed_valid_thr` | [med/b35] vss_speed above which FDD6.0/FD7A.7 set, =40 |
| 0x221D | `vss_gear_debounce_init` | [med/b35] gear-detect debounce reload (E28A), =3 |
| 0x221E | `vss_gear_idle_margin` | [low/b35] RPM/32 margin above idle target for gear detect, =6 |
| 0x221F | `vss_gear_band_lo1` | [low/b35] gear-detect tolerance band (ratio<=0x22DD), =8 |
| 0x2220 | `vss_gear_band_lo2` | [low/b35] gear-detect tolerance band (ratio<=0x22DD), =28 |
| 0x2221 | `vss_gear_band_hi1` | [low/b35] gear-detect tolerance band (ratio>0x22DD), =4 |
| 0x2222 | `vss_gear_band_hi2` | [low/b35] gear-detect tolerance band (ratio>0x22DD), =8 |
| 0x2223 | `vss_gear_band_sel` | [low/b35] N/V ratio above which the high bands apply, =90 |
| 0x2224 | `vss_gear_table` | [low/b35] 6-entry gear N/V-ratio threshold pairs (all 0 in this cal) |
| 0x222A | `vss_speed_ratelimit_curve` | [med/b35] vss_speed slew-rate limit vs speed (axis 0x5AC2), =16 at 0 |
| 0x2233 | `vss_nv_gear_thr` | [med/b35] E282 threshold for FD50.0 gear-map flag (existing name) |
| 0x2234 | `vss_nv_gear_off_thr` | [low/b35] N/V ratio at/below which FD50.0 gear-map flag clears |
| 0x2235 | `vss_nv_ratio_scale` | [med/e3_i] ratio scale for vss_nv_ratio (E2 cal 0x22ef) |
| 0x2236 | `ign_altmode_params` | [med/ignition] 0x22F0..0x22FA thresholds/delays of alt-map switch |
| 0x2241 | `ign_altmode_enable_map` | [med/ignition] RPM x load enable map of alt-map switch (all 0) |
| 0x2292 | `vss_aux_speed_lo_invalid` | [med/b36] vehicle speed <= this disables aux detection (0xff here = always, dormant) |
| 0x2293 | `vss_aux_speed_hi_invalid` | [med/b36] vehicle speed >= this disables aux detection |
| 0x2294 | `vss_aux_nvratio_max` | [med/b36] max N/V ratio for aux detection |
| 0x2295 | `vss_aux_ratio_mul` | [med/b36] multiplier in freq/speed ratio (muldiv numerator) |
| 0x2296 | `vss_aux_ratio_win_lo` | [med/b36] lower bound of valid aux ratio window |
| 0x2297 | `vss_aux_ratio_win_hi` | [med/b36] upper bound of valid aux ratio window |
| 0x2298 | `vss_aux_min_factor` | [med/b36] factor applied to ratio_min (>>4) for channel-lock compare |
| 0x2299 | `vss_aux_min_samples` | [med/b36] minimum in-window samples before channel lock |
| 0x229A | `vss_aux_speed_enable` | [med/b36] vehicle speed above this enables aux signal monitoring (0x17=23) |
| 0x229B | `vss_aux_timer1_reload` | [low/b36] reload for vss_aux_timer1 E02E (0xdc) |
| 0x229C | `vss_aux_timer2_reload` | [low/b36] reload for vss_aux_timer2 E02F (0xe3) |
| 0x229D | `vss_aux_var_filter_k` | [med/b36] lerp coefficient for variation filter (<<8), 0xda |
| 0x229E | `vss_aux_var_fault_reload` | [low/b36] reload for variation fault timer E04A (0x05) |
| 0x229F | `vss_aux_var_speed_min` | [low/b36] min vehicle speed for variation evaluation (0x06) |
| 0x22A0 | `idle_aux_load_air_a` | [med/b36] idle aux-load air value (FD24.2 clear path), 0x0c |
| 0x22A1 | `idle_aux_load_air_b` | [med/b36] idle aux-load air value (FD24.2 set path), 0xd8 |
| 0x22A2 | `kwp_lid80_id_block` | [high/e3_d] 24-byte LID 0x80 block (E2 0x235C) |
| 0x22B8 | `diag_m09_calid_bcd` | [med/e3_j] Mode 09 CALID: 5 BCD bytes (8200846794) sent as 10 hex-ASCII chars by 0x124324/0x1243CE/0x124478; 0x22C2-0x22D1 (16 B, ASCII 8200915312 + zeros) sent raw by 0x1244FC-0x12458C |
| 0x22BD | `diag_m09_spare_bcd` | [med/e3_j] BCD 8200661124, not read (E2 slot also unread) |
| 0x2900 | `ign_spark_cut_test_cfg` | [med/e3_b] spark-cut test bytes 0x2900..0x2903 read by both coil ISRs (E2 cal 0x23E2..0x23E5, values 00 00 00 FF unchanged) |
| 0x2A04 | `ac_low_press_cut` | [high/sensors_idle_ac] 20 (0.44 V), hyst 0x24E8 |
| 0x2A08 | `ac_high_press_cut` | [high/sensors_idle_ac] 280 (3.86 V), hyst 0x24EC |
| 0x2A30 | `ac_fan_press_thr` | [med/e3_c] [e3_c] fan stage pressure thresholds 110/180/240, hyst 0x2A36=40 (E2 110/210/230/20) |
| 0x2A38 | `ac_high_load_thr` | [high/sensors_idle_ac] FD6C.13 on 120 / off 0x251C 90 |
| 0x2A46 | `lam_mean_valid_lo` | [low/b14] [low/fuel] lambda mean lower validity bound (0x3000, ~0.375) |
| 0x2A48 | `lam_mean_valid_hi` | [low/b14] [low/fuel] lambda mean upper validity bound (0xc000, ~1.5) |
| 0x2A4A | `lam_adapt_ls_coeff_a` | [med/b14] [med/fuel] 5-word LS-fit coefficient table A (sign in hi byte) |
| 0x2A54 | `lam_adapt_ls_coeff_b` | [med/b14] [med/fuel] 5-word LS-fit coefficient table B (sign in hi byte) |
| 0x2A5E | `lam_adapt_cycle_cnt_default` | [low/b14] [low/fuel] default for E7C0 cycle counter (word, 0) |
| 0x2A62 | `crank_phase_dacc_max` | [med/b19] max /E33A-E30E/ (5000) |
| 0x2A64 | `crank_phase_confirm_thr_pl` | [high/b19] sum threshold confirm part-load (240) |
| 0x2A66 | `crank_phase_confirm_thr_idle` | [high/b19] sum threshold confirm idle (200) |
| 0x2A68 | `crank_phase_wrong_thr_pl` | [high/b19] sum threshold wrong part-load (-190) |
| 0x2A6A | `crank_phase_wrong_thr_idle` | [high/b19] sum threshold wrong idle (-200) |
| 0x2A6C | `crank_phase_afterstart_max` | [med/b19] max after-start enrichment E55C for idle (7500) |
| 0x2A98 | `lam_purge_fixed_duty` | [low/b19] fixed-duty word when opt 0x350.0 (0) |
| 0x2A9A | `lam_purge_closed_duty_idle` | [med/b19] closed/idle valve duty word (787) |
| 0x2A9C | `lam_purge_closed_duty_run` | [med/b19] closed valve duty while running (1967) |
| 0x2A9E | `lam_purge_flow_limit` | [low/b20] purge flow upper limit (word) |
| 0x2AA0 | `lam_purge_flow_map` | [med/fuel] purge flow word map RPM x MAP |
| 0x2C08 | `lam_purge_word_tab` | [low/b20] purge flow word params selected by FD1C bits (126b1a) |
| 0x2C12 | `lam_purge_fixed_step` | [low/b19] fixed-mode concentration step word (0) |
| 0x2C14 | `lam_purge_pwm_scale_off` | [low/b19] PWM scale word, engine not running (1024) |
| 0x2C16 | `lam_purge_pwm_scale_run` | [low/b19] PWM scale word, engine running (2570) |
| 0x2C18 | `lam_purge_pwm_default_duty` | [low/b20] default PWM duty (Q16) when purge reset |
| 0x2C1A | `crank_accel_a_gain` | [med/b20] channel-A crank accel gain (Q15 ~0.625, =0x4FFE) |
| 0x2C1C | `crank_accel_a_rpm_min` | [low/b20] channel-A accel RPM window min (=300) |
| 0x2C1E | `crank_accel_a_rpm_max` | [low/b20] channel-A accel RPM window max (=5000) |
| 0x2C20 | `crank_accel_a_rpm_sub` | [low/b20] channel-A secondary RPM threshold (=2500) |
| 0x2C22 | `crank_accel_adapt_ab_default` | [med/b20] default for E7C4/E7C6 (=0x0462=1122) |
| 0x2C28 | `crank_accel_b_rpm_min` | [low/b20] 127876 RPM window min (=3000) |
| 0x2C2A | `crank_accel_b_rpm_max` | [low/b20] 127876 RPM window max (=3500) |
| 0x2C30 | `crank_accel_c_rpm_max` | [low/b20] 127c50 learn RPM window max (=2400) |
| 0x2C32 | `crank_accel_c_count_thr` | [low/b20] 127c50 learn-complete event count (=100) |
| 0x2C34 | `crank_accel_adapt_a_restore` | [low/b20] restore value for E7C4 (=0) |
| 0x2C36 | `crank_accel_adapt_b_restore` | [low/b20] restore value for E7C6 (=0) |
| 0x2C38 | `crank_accel_adapt_a_hold_val` | [low/b20] E716 default (=0) |
| 0x2C3A | `crank_accel_adapt_b_hold_val` | [low/b20] E718 default (=0) |
| 0x2C3C | `crank_accel_adapt_c_hold_val` | [low/b20] E71A default (=0) |
| 0x2C3E | `crank_accel_adapt_c_restore` | [low/b20] restore value for E7C8 (=0) |
| 0x2C40 | `crank_accel_b_gain` | [med/b20] channel-B crank accel gain (=0x61B0) |
| 0x2C42 | `crank_accel_b2_rpm_min` | [low/b20] 1280fa RPM window min (=320) |
| 0x2C44 | `crank_accel_b2_rpm_max` | [low/b20] 1280fa RPM window max (=4032) |
| 0x2C46 | `crank_accel_b2_rpm_thr` | [low/b20] 1282ae RPM threshold (=0: term disabled) |
| 0x2C48 | `crank_accel_adapt_de_default` | [med/b20] default for E7CA/E7CC (=0x041C=1052) |
| 0x2C4A | `crank_accel_e_rpm_min` | [low/b20] 128452 learn RPM window min (=3000) |
| 0x2C4C | `crank_accel_e_rpm_max` | [low/b20] 128452 learn RPM window max (=3500) |
| 0x2C4E | `crank_accel_de_count_thr` | [low/b20] 128452 learn-complete event count (=0x0900) |
| 0x2C58 | `ign_transient_neutral` | [med/b21] [med/ignition] neutral/clamp value for E354 transient correction |
| 0x2C5A | `ign_transient_clamp_hi` | [low/b21] [low/ignition] upper clamp word for E354 (down integrator bound) |
| 0x2C60 | `fuel_revlim_alt` | [high/fuel] rev limit when FD50.0, 5500 rpm |
| 0x2C62 | `fuel_revlim` | [high/fuel] rev limit, 6000 rpm |
| 0x2C64 | `fuel_revlim_b` | [med/fuel] rev limit FD22.6 (E282 low), 6000 |
| 0x2C66 | `fuel_revlim_c` | [med/fuel] rev limit FD22.6 (E282 high), 6000 |
| 0x2C68 | `fuel_revlim_hyst` | [high/fuel] rev limit hysteresis, 9 rpm |
| 0x2C6A | `fuel_revlim_warn` | [med/fuel] near-limit margin, 100 rpm (FD22.9) |
| 0x2C6C | `dtc2_rollup_words` | [med/e3_j] 5-word array read [r6+#0x2C6C] by dtc2_status_rollup 0x12A006 (all 0) |
| 0x2C76 | `ign_coil_diag_thresh_cal` | [low/b10] 4 words (200,75,13,161) copied to F918.. for ign-coil diagnostic |
| 0x2C7E | `dtc2_selftest_step_up` | [med/b22] [med/dtc] up step for self-test debounce timers E35E/E360 |
| 0x2C80 | `dtc2_selftest_step_down` | [med/b22] [med/dtc] down step for self-test debounce timers E35E/E360 |
| 0x2C82 | `extmod_batt_thr` | [low/b22] [low/out] battery-voltage threshold gating module data-valid flag |
| 0x2C84 | `extmod_e362_init` | [low/b22] [low/out] seed of E362 when module present |
| 0x2C86 | `inst_rpm_run_thr` | [med/b23] engine-run rpm threshold for F68F state (=500) |
| 0x2C88 | `out_fuel_pulse_div` | [low/crank_isr] divisor for CC28 fuel pulse output |
| 0x2C8A | `out_fuel_count_div` | [low/b23] divisor for secondary fuel count F68D (=5120) |
| 0x2C8C | `ign_altin_batt_thr` | [low/b23] battery threshold gating alt-map ch12 eval (=0xFFFF) |
| 0x2CAC | `ign_antijerk_dev_lo_clamp` | [low/b23] lower clamp magnitude for anti-jerk RPM deviation E388 (=497) |
| 0x2CAE | `ign_antijerk_dev_hi_clamp` | [low/b23] upper clamp for anti-jerk RPM deviation E388 (=0) |
| 0x2CB0 | `idle_step_cmd_base` | [med/b24] [med/sensors_idle_ac] stepper base command value (E38C) |
| 0x2CB2 | `idle_step_cmd_delta` | [med/b24] [med/sensors_idle_ac] stepper command +/- delta per phase step |
| 0x2CB8 | `idle_setpoint_offset` | [low/b24] [low/sensors_idle_ac] setpoint offset added in closed loop |
| 0x2CBA | `idle_cl_gain_sel_a` | [low/b24] [low/sensors_idle_ac] closed-loop gain select (FD4E.15 set) |
| 0x2CBC | `idle_cl_gain_sel_b` | [low/b24] [low/sensors_idle_ac] closed-loop gain select (FD4E.15 clear) |
| 0x2CC2 | `idle_rpm_deadband` | [med/b24] [med/sensors_idle_ac] rpm-error deadband (/E438-target/) for in-band/adapt |
| 0x2CC4 | `idle_setpoint_base` | [med/b24] [med/sensors_idle_ac] base idle-air setpoint target |
| 0x2CC6 | `idle_integ_marker` | [low/b24] [low/sensors_idle_ac] special E390 marker value (in-band bypass) |
| 0x2CC8 | `idle_ac_setpoint` | [med/b24] [med/sensors_idle_ac] A/C idle-air setpoint |
| 0x2CCA | `idle_dashpot_clamp_lo` | [med/b24] [med/sensors_idle_ac] dashpot term clamp low (E394) |
| 0x2CCC | `idle_dashpot_clamp_hi` | [med/b24] [med/sensors_idle_ac] dashpot term clamp high (E394) |
| 0x2CCE | `idle_adapt_clamp_lo` | [med/b24] [med/sensors_idle_ac] adaptation clamp low (E7CE) |
| 0x2CD0 | `idle_adapt_clamp_hi` | [med/b24] [med/sensors_idle_ac] adaptation clamp high (E7CE) |
| 0x2CD2 | `idle_adapt_default` | [med/b24] [med/sensors_idle_ac] default idle adaptation value for NV save |
| 0x2CD4 | `idle_cmd_min_thr` | [med/b25] idle-air-cmd threshold setting FD2C.7 (idle near minimum) |
| 0x2CD6 | `idle_ff_fallback_curve` | [low/b25] open-loop idle-air fallback curve vs rpm (axis 0x5ADB) |
| 0x2CE8 | `knk_gain_bg_offset` | [med/b25] background offset subtracted before per-cyl gain adaptation slope |
| 0x2CEA | `knk_threshold_alt` | [high/ignition] ratio threshold per cyl when FD6C.6 (words) |
| 0x2CF2 | `knk_threshold` | [high/ignition] ratio threshold per cyl (words, 0x4000) |
| 0x2CFA | `knk_bg_step_on_knock` | [med/b25] background increment applied when knock flagged (FD2C.13) |
| 0x2CFE | `knk_diag_open_thr` | [med/ignition] integrator min for sensor plausibility |
| 0x2D00 | `knk_diag_noise_curve` | [med/ignition] noise limit over RPM |
| 0x2D12 | `knk_cyl_inc_cnt_thr` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D22 | `knk_cyl_dec_cnt_thr` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D32 | `knk_cyl_e686_dec_step` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D3A | `knk_cyl_e686_inc_step` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D42 | `knk_cyl_f798_reload` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D4A | `knk_cyl_f796_reload` | [med/e3_j] word curve over RPM/32 (all 0); part of the per-cylinder adaptive knock path (new in E3), active only with cal 0x0137.5 = 1 (0 here) |
| 0x2D52 | `knk_oct_global_default` | [med/e3_f] word, default for E686 |
| 0x2D54 | `lam_cl_delay_clt` | [low/fuel] closed-loop wait (word curve) vs coolant |
| 0x2D6E | `lam_ol_ramp` | [med/fuel] open-loop ramp step of E3D6 |
| 0x2D70 | `lam_cl_min_pw` | [med/fuel] min E518 for closed loop |
| 0x2D78 | `lam_cl_timer_max` | [med/b26] closed-loop active-time counter cap (E3F0) |
| 0x2D7A | `lam_int_window_lo` | [low/fuel] integrator boost window start vs coolant-at-start |
| 0x2D9C | `lam_int_window_hi` | [low/fuel] integrator boost window end vs coolant-at-start |
| 0x2DC0 | `lam_rear_trim_lim_lo_a` | [low/b26] downstream trim lower limit (FD40.12=0,FD2C.4=0) |
| 0x2DC2 | `lam_rear_trim_lim_hi_b` | [low/b26] downstream trim upper limit (FD40.12 path) |
| 0x2DC4 | `lam_rear_trim_lim_lo_b` | [low/b26] downstream trim lower limit (FD40.12 path) |
| 0x2DC6 | `lam_rear_trim_lim_hi_a` | [low/b26] downstream trim upper limit (FD40.12=0,FD2C.4=0) |
| 0x2DC8 | `lam_rear_delay_max` | [low/b26] max rear startup delay (E3F8 clamp when FD74.3) |
| 0x2DCA | `lam_rear_delay_clt_curve` | [med/b26] rear startup delay vs coolant curve (E3F8) |
| 0x2DDC | `lam_rear_trim_lim_lo_c` | [low/b26] downstream trim lower limit (FD2C.4 path) |
| 0x2DDE | `lam_rear_trim_lim_hi_c` | [low/b26] downstream trim upper limit (FD2C.4 path) |
| 0x2DE0 | `lam_rear_offset_forced` | [low/b26] forced learned offset value (cal 0x0351.6 set) |
| 0x2DF4 | `lam_heater2_delay` | [low/fuel] heater 2 start delay vs coolant |
| 0x2E1E | `load_throttle_area` | [low/fuel] effective area vs throttle E26E |
| 0x2E40 | `load_iac_area` | [low/fuel] effective area vs idle valve position |
| 0x2E52 | `ign_altmode_time_thresh` | [med/b26] alt-ignition-mode timer threshold (E438) |
| 0x2E54 | `idle_decel_airboost_min` | [med/b28] lower clamp of idle decel airboost e44a (word, 0xFD00 = -768) |
| 0x2E56 | `diag_act_value_a` | [low/b28] actuator-test class-4 value A (=0xCCCC) |
| 0x2E58 | `diag_act_value_b` | [low/b28] actuator-test class-4 value B (=0x3333) |
| 0x2E5A | `diag_act_pwm_period_cal` | [low/b28] actuator-test PWM period base |
| 0x2E5C | `diag_act_pwm_duty_cal` | [low/b28] actuator-test PWM duty base |
| 0x2E5E | `dtc_debounce0_reload_cold` | [med/b28] debounce slot0 reload (cold, FD74.3=0) |
| 0x2E60 | `dtc_debounce0_reload_hot` | [med/b28] debounce slot0 reload (hot, FD74.3=1) |
| 0x2E62 | `dtc_debounce1_reload_cold` | [med/b28] debounce slot1 reload (cold) |
| 0x2E64 | `dtc_debounce1_reload_hot` | [med/b28] debounce slot1 reload (hot) |
| 0x2E66 | `dtc_debounce4_reload_cold` | [med/b28] debounce slot4 reload (cold) |
| 0x2E68 | `dtc_debounce4_reload_hot` | [med/b28] debounce slot4 reload (hot) |
| 0x2E6A | `dtc_debounce3_reload` | [med/b28] debounce slot3 reload |
| 0x2E6C | `dtc_debounce2_reload` | [med/b28] debounce slot2 reload |
| 0x2E6E | `dtc_debounce5_reload` | [med/b28] debounce slot5 reload |
| 0x2E74 | `diag_slew_rate_up` | [low/b29] slew-up rate for 0xE47C (0x133D70) |
| 0x2E76 | `diag_slew_rate_down` | [low/b29] slew-down rate for 0xE47C (0x133D70) |
| 0x2E78 | `diag_slew_rate_track` | [low/b29] slew rate for value-tracks-target (0x133D2C) |
| 0x2E7A | `dtc_code_table` | [med/b29] fault id -> 2-byte DTC/P-code lookup table (id*2) |
| 0x2EBE | `dtc_code_misfire_cyl1` | [high/e3_j] P-code word 0x0301 (P0301) returned by dtc_get_code 0x1356AA for fault ids 0x22/0x23 when only FDD4.7 is set (cylinder 1). Corrects ported name dtc_code_o2_1 (code values are misfire codes) |
| 0x2EC0 | `dtc_code_misfire_cyl2` | [high/e3_j] P-code word 0x0302 (P0302), selected by FDD4.8 in dtc_get_code 0x1356AA |
| 0x2EC4 | `dtc_mil_mask` | [med/b29] per-status-word MIL-enable bit mask, 4 words (0x134820/0x134A58) |
| 0x2ECC | `dtc_code_misfire_cyl3` | [high/e3_j] P-code word 0x0303 (P0303), selected by FDD4.9 in dtc_get_code 0x1356AA. Corrects ported dtc_code_o2_3 |
| 0x2ECE | `dtc_code_misfire_cyl4` | [high/e3_j] P-code word 0x0304 (P0304), selected by FDD4.10 in dtc_get_code 0x1356AA |
| 0x2ED0 | `dtc_code_misfire_multi` | [high/e3_j] P-code word 0x0300 (P0300), used by dtc_get_code 0x1356AA when zero or several of FDD4.7-.10 are set. Corrects ported dtc_code_o2_default |
| 0x2ED2 | `diag_mon_a_lam_dev_max` | [med/e3_g] monitor-A abort limit /lam_factor_mean - lam_factor_switch_mean/ (word) |
| 0x2ED4 | `diag_mon_a_shift_max_pos` | [med/e3_g] monitor-A curve: max (phase1 - phase2) mean lambda vs air charge |
| 0x2EF6 | `diag_mon_a_shift_max_neg` | [med/e3_g] monitor-A curve: max (phase2 - phase1) mean lambda vs air charge |
| 0x2F18 | `lam_adapt_mean_lo` | [high/e3_g] fuel-system mean lambda window low (0x5DC0); also Mode06 TID 0x84 min |
| 0x2F1A | `lam_adapt_mean_hi` | [high/e3_g] fuel-system mean lambda window high (0x9C40); also Mode06 TID 0x84 max |
| 0x2F3E | `diag_mon_d_rpm_min` | [low/b30] monitor-D min RPM (e438) |
| 0x2F40 | `diag_mon_d_rpm_max` | [low/b30] monitor-D max RPM (e438) |
| 0x2F44 | `diag_misfire_win_a_len` | [low/e3_g] misfire short window length (E4E4/E4E6) |
| 0x2F46 | `diag_misfire_win_a_thr` | [low/e3_g] misfire short window count threshold (E4E8) -> id 0x23 |
| 0x2F48 | `diag_misfire_win_b_len` | [low/e3_g] misfire long window length (E4EA) |
| 0x2F4A | `diag_misfire_win_b_thr` | [low/e3_g] misfire long window count threshold (E4EC) -> id 0x22 |
| 0x2F4C | `diag_mon_d_rpm_delta_max` | [low/b30] monitor-D max /e438-e43c/ RPM delta |
| 0x32C2 | `diag_mon_e_count_target` | [med/b30] monitor-E dwell count target (e4d6) |
| 0x32C4 | `diag_mon_e_rpm_min` | [low/b30] monitor-E strict min RPM (e438) |
| 0x32C6 | `diag_mon_e_rpm_max` | [low/b30] monitor-E strict max RPM (e438) |
| 0x337A | `fuel_start_cl_time_offs` | [med/e3_h] [med/e3_h] word subtracted from start curve 0x3314 for the idle-closed-loop time gate of the FD40.12 arm (new in E3) |
| 0x337C | `fuel_start_time_limit` | [med/b31] [med/fuel] max start-time counter E4E2 before forcing class 0x60 (word) |
| 0x3382 | `crank_accel_adapt_block_default_sel` | [low/b20] FDA4 default-select source (=0) |
| 0x3386 | `sens_desc_param_words` | [med/e3_j] 4 words 0x3386-0x338D referenced by sensor descriptors prog 0x62CC/0x6320 (IAT) and 0x6332 (coolant) |
| 0x3414 | `crank_stall_ubatt_thr` | [med/b33] battery threshold (word ~0x4400); below -> keep long stall timeout |
| 0x3416 | `crank_stall_timeout_a` | [med/b33] stall tooth timeout, warm/colder branch (0x1388=5000 ticks=20ms) |
| 0x3418 | `crank_stall_timeout_b` | [med/b33] stall tooth timeout, warmest branch (0x1194=4500 ticks=18ms) |
| 0x341A | `gauge_integ_up_thr` | [low/b33] gauge up-integrator threshold (0x8000) |
| 0x341C | `gauge_integ_dn_thr` | [low/b33] gauge down-integrator threshold (0x8000) |
| 0x341E | `inj_deadtime_base` | [high/fuel] dead time base, 133 counts |
| 0x3420 | `inj_pw_max_offset` | [low/fuel] offset for max pulse |
| 0x3422 | `inj_pw_min` | [high/fuel] min effective pulse, 133 counts |
| 0x3424 | `inj_pw_small` | [med/fuel] small-pulse flag threshold |
| 0x3426 | `inj_pw_test` | [low/fuel] fixed pulse when option 0x350.6 |
| 0x3428 | `load_map_cap` | [med/fuel] base fuel MAP cap = (k - E7F8)*8, 256 = baro |
| 0x3436 | `fuel_film_deadband_crank` | [med/fuel] transient deadband (start) vs coolant |
| 0x3448 | `fuel_film_deadband_up` | [med/fuel] transient deadband vs coolant |
| 0x345A | `fuel_film_deadband_down` | [med/fuel] transient deadband vs coolant |
| 0x346C | `fuel_film_tipin_thresh_2` | [low/fuel] big tip-in threshold vs coolant (word) |
| 0x347E | `fuel_film_as_subtimer_init` | [low/b34] after-start wall-film inner counter reload (=0) |
| 0x3480 | `fuel_trans_map_div_thresh` | [low/b34] predicted-MAP estimate divergence threshold word (=0) |
| 0x3482 | `fuel_film_model_opts` | [med/b34] wall-film model option byte; bits select fixed/alt model (=0) |
| 0x3484 | `load_map_filt_init_hi` | [low/b34] MAP filter limit init word (>>6 to F7A4) |
| 0x3486 | `load_map_filt_init_lo` | [low/b34] MAP filter limit init word (>>6 to F7A6) |
| 0x3488 | `vss_cc6_period_min` | [med/b35] min CC6 period (word) below which speed count valid, =0x0273 |
| 0x348C | `vss_nv_filt_c0` | [low/b35] network N/V-ratio filter coefficient 0 (runtime 0x10AF22) |
| 0x348E | `vss_nv_filt_c1` | [low/b35] network N/V-ratio filter coefficient 1 (runtime 0x10AF24) |
| 0x3490 | `vss_nv_filt_c2` | [low/b35] network N/V-ratio filter coefficient 2 (runtime 0x10AF26) |
| 0x3492 | `ign_altmode_batt_min` | [med/b35] min adc_batt_filt to enter alt-map switch (word, runtime 0x10AF28) |
| 0x3494 | `ign_altmode_rpm_axis` | [low/b35] RPMx8 (E43E) axis for alt-map enable map 0x22FB |
| 0x34A8 | `vss_aux_period_max` | [med/b36] max aux-input period before DTC 0xB (word 0x57e4) |
| 0x34CC | `vss_aux_var_enable` | [med/b36] period threshold enabling variation calc (0 here = disabled) |
| 0x34F1 | `idle_park_timer_reload` | [low/b12] reload for idle_park_timer_1s (F6D9) |
| 0x34F3 | `vbat_filter_coef` | [low/b12] IIR filter coefficient for filtered supply 0xF87A (vbat_params_4ms) |
| 0x34F4 | `vbat_filter_rpm_thr` | [low/b12] RPM (0xE438) threshold above which supply is filtered vs. seeded |
| 0x34FA | `pwr_vbat_lo` | [low/b12] battery avg F768 low threshold (supply monitor window) |
| 0x34FB | `pwr_vbat_hi` | [low/b12] battery avg F768 high threshold (supply monitor window) |
| 0x34FC | `pwr_vbat_relay_thr` | [low/b12] battery avg F768 threshold for relay self-test pass/fail |
| 0x34FD | `pwr_volt2_lo` | [low/b12] second voltage F769 low threshold |
| 0x34FE | `pwr_volt2_hi` | [low/b12] second voltage F769 high threshold |
| 0x34FF | `pwr_mon_delay_reload` | [low/b12] reload for pwr_mon_delay (F6D7) |
| 0x3500 | `can_msgobj_cfg` | [high/e3_j] 10 dwords, one per CAN message object, referenced by table prog 0x1107AE (CAN init 0x11A4F2) |
| 0x3528 | `can_cal_req_reload_x` | [low/b13] network request watchdog reload (=8) |
| 0x3529 | `can_cal_req_reload_0` | [low/b13] network request watchdog reload (=8) |
| 0x352A | `can_cal_req_reload_1` | [low/e3_c] [e3_c] network request watchdog reload (=0x20) |
| 0x352B | `can_cal_req_reload_2` | [low/b13] network request watchdog reload (=0x3F) |
| 0x352C | `can_cal_req_reload_4` | [low/b13] network request watchdog reload (=8) |
| 0x352D | `can_cal_tps_timer` | [low/b13] TPS/network validity timer reload (=10) |
| 0x352E | `can_cal_tps_thr` | [low/b13] TPS TX threshold word (=0x0960=2400) |
| 0x3530 | `can_cal_frame6_cfg` | [low/b13] config nibble packed into TX frame 6 byte (=5) |
| 0x3531 | `can_cal_lamp_decay` | [low/b13] lamp timer decay step (=1) |
| 0x3532 | `diag_seq_incr_step` | [low/b14] [low/diag] step added to counter 0xF6A4 in diag_seq_level_ramp (1) |
| 0x3533 | `can_cal_lamp_down` | [low/b13] NM lamp ramp-down step (=13) |
| 0x3534 | `can_cal_lamp_up` | [low/b13] NM lamp ramp-up step (=38) |
| 0x3535 | `can_cal_lamp_cnt` | [low/b13] NM lamp ramp sub-count threshold (=3) |
| 0x3536 | `can_cal_lamp_latch` | [low/b13] lamp latch value written to NVM latch bytes (=0xFF) |
| 0x3537 | `diag_cnt_floor` | [low/b14] [low/diag] floor the decay in diag_cnt_decay_floor clamps to (38) |
| 0x3538 | `diag_cnt_decay_step` | [low/b14] [low/diag] decrement step in diag_cnt_decay_floor (3) |
| 0x3539 | `can_nm_dec_steps` | [high/e3_j] 5 per-channel decrement steps (can_nm_handler 0x11AEEA) |
| 0x353E | `can_nm_inc_steps` | [high/e3_j] 5 per-channel increment steps (can_nm_handler 0x11AF26) |
| 0x3544 | `crt_rand_seed_init` | [med/e3_j] initial value 0x00000001 of the lib_rand seed RAM 0xF7B8 (C-runtime init data) |
| 0x3548 | `crt_init_record` | [med/e3_j] copy record {6, dst 0x0003:37B8, src 0x0042:3544, len 4}; consumer not located |
| 0x3F82 | `immo_sentinel_reject` | [high/immo_full] reject sentinel code 0x7FFF |
| 0x3F84 | `immo_eep_record_id` | [med/immo_full] immo EEPROM record-id marker 0x404E |
| 0x3F85 | `immo_penalty_inc_a` | [med/b15] immo fault-penalty step added when no/mismatch code (=0x40); note: overlaps high byte of record-id word at 0x3004 |
| 0x3F86 | `immo_penalty_dec` | [med/b15] immo fault-penalty step subtracted on matching code (=0x10) |
| 0x3F87 | `immo_penalty_inc_b` | [med/b15] immo fault-penalty step added on non-reject mismatch (=0x10) |
| 0x3F88 | `immo_ref_const` | [med/immo_full] relearn reference constant 0x0375 (-> e007) |
| 0x3F89 | `immo_min_code_bits` | [low/immo_full] minimum valid code-bit threshold (byte 0x17 region) |
| 0x3F8A | `start_feature_e009_val` | [low/b20] value written to E009 by 128632 (=23) |
| 0x3F8B | `immo_lamp_rpm_lo` | [low/b21] [low/immo] rpm-byte window low bound for immo lamp blink |
| 0x3F8C | `immo_lamp_rpm_hi` | [low/b21] [low/immo] rpm-byte window high bound for immo lamp blink |
| 0x3F8D | `immo_auth_count_max` | [med/b36] max driving-authorization attempt count (0x05) |
| 0x3F8E | `immo_auth_count_dec` | [med/b36] authorization counter decrement step (0x02) |
| 0x3F8F | `immo_alt_timer_b_reload` | [med/b37] [med/immo] alt-immo timer B reload -> E61B (=2) |
| 0x3F90 | `immo_alt_timer_d_reload` | [med/b37] [med/immo] alt-immo timer D reload -> E61D (=100) |
| 0x3F91 | `immo_alt_timer_c_reload1` | [med/b37] [med/immo] alt-immo timer C reload -> E61C (=30) |
| 0x3F92 | `immo_alt_timer_a_reload` | [med/b37] [med/immo] alt-immo timer A reload -> E61A (=130) |
| 0x3F93 | `immo_alt_timer_c_reload2` | [med/b37] [med/immo] alt-immo timer C reload -> E61C (=100) |
| 0x3F94 | `immo_alt_timer_c_reload3` | [med/b37] [med/immo] alt-immo timer C reload -> E61C (=130) |
| 0x77DC | `cal_end_marker` | [high/e3_j] bytes 9B CA DB 00, last 4 bytes inside the CRC range (same value as E2 0x7FCC); not read |
| 0x77F0 | `cal_crc_descriptor` | [high/e3_a1] E3 calibration CRC descriptor {0x7E7B, 1, 0x10805E, 0x10F7DF}, pointed to by 0x11045E (E2 at cal 0x7FE0) |
| 0x7FF0 | `boot_key_fail_marker` | [high/e3_a1] 0xFF = no security key failure recorded; boot writes 0x00 on a wrong key (0xBF8); E3 value 0xFF |
| 0x7FF2 | `boot_programmed_marker` | [high/e3_a1] 0xF0..0xFE = application valid (boot_check_programmed); E3 value 0xF0 |
