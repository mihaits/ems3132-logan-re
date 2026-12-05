# E3 port findings, scope c (E3 0x118844-0x11FBFF)

Scope: output-driver diagnosis, NVM save/restore, EEPROM emulation, main-relay self-test (b12); CAN1 stack (b13);
CAN1 tail, OS stubs, **new CAN2 driver + CCP calibration slave + calibration-RAM page management**, fatal-trap
handlers, A/C module, closed-loop lambda adaptation (b14). Docs: `re/e3/fn_docs/b12.md`-`b14.md`; names:
`re/e3/names/e3_c.json`.

E3 functions (fn_status.tsv, 0x118844-0x11FBFF): **179 = 84 identical, 48 "changed", 47 new**, 0 E2-only. Of the
48 "changed": 7 are false port matches and really new code (see §5), 8 are the `caseD_n` bodies that only the E3
export lists as functions, the rest are relocation-only or export gaps except the real changes in §1. Four code
entries are missing from the Ghidra export (0x11CA40, 0x11CAA4, 0x11D246, 0x11D260) and are documented from the
bytes. All addresses are E3 unless marked E2; bit numbers decimal.

## 1. Functional E3-vs-E2 differences

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| **New second CAN controller stack (CAN2 at 0xEE00) and CCP slave** | 0x11BDA6-0x11D213, 0x11D262, 0x11EECC-0x11EFB1 (54 functions, §2) | calibration/measurement tool interface on CAN2; active only on hardware variant FD56.2 | high (code), med-high (CCP identification) |
| **Calibration served from RAM on the FD56.2 variant** | `calram_copy_flash_to_ram` 0x11CD30, `calram_copy_tail` 0x11CD7A, from `init_main` 0x118598/0x11859C behind `jnb FD56.2` at 0x118594 | flash cal 0x108000-0x10FFFF copied to external RAM 0x088000.., then ADDRSEL2 = 0x1083 maps the RAM over the calibration addresses; every calibration read of the firmware then hits the editable RAM copy | high |
| **Calibration flash erase/program at power-down** | `calram_store_at_powerdown` 0x11CDCC (called only from `pwr_state_machine` 0x128A10 behind `bmov r4.0,FD56.2` at 0x128A08) → `calram_program_flash` 0x11CF88, `ccp_resume_save` 0x11D0D4 (only callers 0x11CEA4 / 0x11CEAE) | on CCP STORE (FD66.7) the RAM page is written back to the calibration flash sector after a check of the three ID strings (cal 0x1E/0x2E/0x3E vs program 0x11004C/58/64); on RESUME (FD66.8) the DAQ setup is saved to flash 0x10F800.. Uses the boot flash service (request byte 0xC000 = 0x20) | high |
| CAN1 controller config writes PCIR | `can_hw_config` 0x11A4F2, asm 0x11A516-0x11A522 | new: after CSR = 0x74B, `0xEF02 = 0` when FD56.2 (CAN1 port-control/interrupt register forced to default on the CAN2 variant) | high (code), med (PCIR meaning) |
| `nvm_save_all` snapshot length | 0x119898, asm 0x119B40-0x119B5A | constant 0x1EC replaced by the sum 0x40+0x20+0x160+0x2A+2 (= 0x1EC); same value, no functional change | high |
| A/C module flags moved to bytes | 0x11E03E-0x11EFCD | E2 bit flags FD10.11-FD14.2 → E3 RAM bytes 0xE077-0xE092 (module recompiled); logic unchanged | high |
| A/C calibration values | `ac_cutoff_conditions` 0x11E694, `ac_fan_task` 0x11E0BA | see §3: RPM cut 7008 → 6592 rpm, engage limits 5472/6208 → 5952 rpm, low-RPM cut 608 → 640 rpm; fan-stage pressure thresholds 110/210/230 hyst 20 → 110/180/240 hyst 40 | high (values), med (physical scaling) |
| XP1 interrupt re-used | vector 0x104 → 0x110314 → `isr_xp1_can2` 0x11D262 | E2 XP1 jumped to the injector-priming software interrupt 0x114CEA; in E3 that moved to XP3 (0x11031C → 0x114CD4) and XP1 is the CAN2 interrupt | high |
| Second OS task word | FDAA/FDAC/FDAE (pending/enable/overrun), task table entries 16/17 at program 0x1106E6 (→ 0x11BDB4) / 0x1106EA (→ 0x120ED2) | new in E3: bit 15 = `can2_task` 0x11BDB4, bit 14 = `ccp_task` 0x120ED2 (scope d) | high |
| Fatal-trap handlers moved | 0x11D214 / 0x11D22E / 0x11D248 (E2 0x11BCCA / 0x11BCE4 / 0x11BCFE) | identical bytes; vector jumps at 0x1103A0/A4/A8 | high |
| Everything else in b12, b13, lambda adaptation 0x11F10A-0x11FBFF | — | address/flag relocation only (each section has its `E3 vs E2` line) | high |

## 2. New feature: CAN2 driver + ASAP CCP 2.1 slave (scope c part)

The 47 "new" functions plus the 7 mis-matched entries form one module. Grouped by layer:

| Layer | Functions (E3) | Notes |
|---|---|---|
| Hardware variant gate | FD56.2, set by 0x118756 when RP0H (0xF108) bits 1..2 = 00; the same routine sets ADDRSEL2 = 0x1083 | every entry point below is reached only when FD56.2 = 1: `init_main` 0x118594 (cal-RAM copy + `ccp_stack_init`), 0x118634 (`ccp_net_cmd(0)` at 0x11863A), `pwr_state_machine` 0x1288EC (`ccp_resume_flags_save`) and 0x128A08 (`calram_store_at_powerdown`), `ccp_txpool_reset` 0x11CC5C. Other FD56.2 tests outside scope: 0x115FF8-0x116064, 0x1185C2, 0x118682, 0x120004, 0x1216AA, 0x12A224, 0x13DE50 |
| Init | `ccp_stack_init` 0x11BDA6 (→ 0x11C664, 0x11C616, 0x11C68A), `ccp_net_cmd` 0x11C6AA | |
| CAN2 hardware driver | `can2_hw_enable` 0x11C0D2, `can2_hw_config` 0x11C0E2 (CSR 0xEE00 = 0x74B, BTR 0xEE04 = 0x4900, objects 1-15 from descriptors 0x110902), `can2_hw_disable` 0x11C202, `can2_msgobj_transmit` 0x11C214, `can2_tx_queue_frames` 0x11C244, `can2_busoff_query` 0x11C2D2, `can2_pop_highest_bit` 0x11C2F0, `can2_tx_done_poll` 0x11C314, `can2_rx_poll` 0x11C368, `can2_status_change` 0x11C412, `can2_drv_dispatch` 0x11C470 (state 0xC036), `can2_desc_init` 0x11C616 | twin of the CAN1 driver, written for module 0xEE00 |
| Interrupt + task | `isr_xp1_can2` 0x11D262 (XP1, register bank 0xFB2E; sets event flags in 0xC01C and activates FDAA.15), `can2_task` 0x11BDB4 (`can2_drv_dispatch(0xC01A)`) | |
| CAN2 interface / service | `can2_if_handler` 0x11BE96 (state 0xC088, object records 0x110934), `can2_svc_dispatch` 0x11BDBE, `can2_if_reset` 0x11C664, `can2_memcpy_b` 0x11C684 (+ thunk 0x11C67E) | |
| CCP network / session | `ccp_session_reset` 0x11C68A, `ccp_net_sm` 0x11C6DC (0xC212), `ccp_net_mirror` 0x11C7C2 (0xC20E), `ccp_session_sm` 0x11C82A (0xC210, FD66.5 = session active), `ccp_net_notify` 0x11C962, `ccp_net_clr_c00c` 0x11C992, `ccp_net_busoff` 0x11C9AA, `ccp_net_stop` 0x11C9D6, `ccp_busoff_count_inc` 0x11CA02, `ccp_net_abort` 0x11CA1E (dead: no caller, no pointer) | |
| CCP frames | `ccp_cro_rx_callback` 0x11CA40 (object-1 callback: CRO → 0xC09E..0xC0A6, sets FD66.3, calls `ccp_task` 0x120ED2), `ccp_dto_tx_callback` 0x11CAA4 (objects 2-5: sets FD66.4, activates FDAA.14), `ccp_send_crm` 0x11CAB0, `ccp_daq_send_odts` 0x11CACA (DAQ: PID + 7 bytes per ODT; overload event `FE 01 00 <PID> 'DEAD'`), `ccp_txpool_reset_wrap` 0x11CA3A, `ccp_txpool_reset` 0x11CC5C, `ccp_build_crm_frame` 0x11CCA0 (CRM 0xFF / return code / counter) | |
| Calibration page / STORE / RESUME | `calram_clear_ccp_area` 0x11CD0A, `calram_copy_flash_to_ram` 0x11CD30, `calram_copy_tail` 0x11CD7A, `ccp_resume_restore_if_req` 0x11CDC2, `calram_store_at_powerdown` 0x11CDCC, `calram_select_ram_page` 0x11CEC0, `ccp_resume_restore` 0x11CECE (list program 0x1114D4), `calram_program_flash` 0x11CF88, `ccp_resume_save` 0x11D0D4, `ccp_select_cal_page` 0x11EEE2, `ccp_cal_page_ram` 0x11EF3E, `ccp_get_cal_page` 0x11EF4C (ADDRSEL2 0xFE1A = 0x883 → flash page) | |
| CCP helpers called by the command processor (scope d) | `ccp_station_id` 0x11EECC (returns 0x54454544, "DEET" in memory order), `ccp_stub_true_a/b/c` 0x11EED6/0x11EEDA/0x11EEDE, `ccp_resume_startup` 0x11EF6C (from `init_modules_list1` 0x12C5D2), `ccp_resume_flags_save` 0x11EFA0 | |

CAN2 message objects (descriptors at program 0x110902, standard identifiers):

| Object | ID | Dir | Use |
|---|---|---|---|
| 1 | 0x7E8 | RX | CRO (commands from the tool), callback 0x11CA40 |
| 2 | 0x7EA | TX | CRM replies, event frames |
| 3 | 0x7EB | TX | DAQ (descriptor indexes 0-4, shared pool 0xC0D2, 16 elements) |
| 4 | 0x7EC | TX | DAQ (index 5, pool 0xC192, 8 elements) |
| 5 | 0x7ED | TX | DAQ (index 6, pool 0xC1F2, 1 element) |

Bit timing: BTR 0x4900 vs CAN1 0x2B01 = same 16 tq per bit, prescaler 1 vs 2, so CAN2 runs at twice the CAN1 bit
rate (med; absolute rate not derived).

**Check of the description given by the other agents.** Confirmed: a second CAN controller at 0xEE00; the CAN2
task is 0x11BDB4 (OS task FDAA.15); the flash erase/program users are 0x11CDCC (erase + dispatch), 0x11CF88
(calibration program) and 0x11D0D4 (RESUME data program), and they are gated by FD56.2 (the only caller of
0x11CDCC is behind the FD56.2 test at 0x128A08; 0x11CF88 and 0x11D0D4 are called only from 0x11CDCC). Correction:
0x11D262 is the **CAN2 interrupt service routine**, not the CCP command handler. The CCP command processor is in
scope d (dispatcher 0x12007A, `ccp_task` 0x120ED2). CCP over CAN2 is identified from the frame layouts (CRM 0xFF,
event 0xFE, DAQ PID + 7 bytes, error code 0x01 = DAQ overload) and the command set in scope d (med-high).
The 47 new functions are not limited to 0x11C244-0x11FBFF: they span 0x11BDBE-0x11D262 (42) and
0x11EED6-0x11EF6C (5).

Resolves an open item of `findings_d.md`: FD66.3 (CRO received) is set by `ccp_cro_rx_callback` 0x11CA40 and
FD66.4 (DTO sent) by `ccp_dto_tx_callback` 0x11CAA4; both are reached by far pointers in the CAN2 object records
(program 0x110938 / 0x110950 / 0x11095C / 0x110968), not by a direct bit operation (high).

Related E2 feature: E2 had a dormant calibratable RAM-capture (E2 0x13C6A0-0x13C792, scope i) that also wrote a
status byte to 0xC000. It is removed in E3; whether the CCP module replaces it is not established (low).

## 3. Calibration-structure changes (scope c)

| Item | E2 | E3 | Values |
|---|---|---|---|
| A/C scalars | cal 0x262-0x29B | cal 0x062-0x09B (−0x200) | changed: 0x063 0x35→0x4E, 0x065 0x14→0x1E, 0x06D 0xDB→0xCE, 0x072 0x07→0x03, 0x074 0xAB→0xBA, 0x075 0xC2→0xBA, 0x081 0x3F→0x75, 0x088 0x13→0x14 |
| A/C fan thresholds | cal 0x2512-0x2518 | cal 0x2A30-0x2A36 (+0x51E) | 0x2A32 0xD2→0xB4, 0x2A34 0xE6→0xF0, 0x2A36 0x14→0x28 |
| A/C / option bytes | cal 0x340 / 0x342 | cal 0x13D / 0x13F (−0x203) | 0x13F 0x12→0x72 (bits 5, 6 added; A/C code reads bits 1 and 7, unchanged) |
| Lambda adaptation scalars | cal 0x29E-0x2D5, 0x334 | cal 0x09E-0x0D5, 0x131 | unchanged |
| Lambda adaptation tables | cal 0x2528.., 0x2540.. | cal 0x2A46.., 0x2A5E.. | unchanged |
| Lambda option byte | cal 0x33E | cal 0x13B | 0x84→0xC6 (bit 2 read here is unchanged) |
| CAN1 calibration | cal 0x2FBE-0x2FDD | cal 0x3528-0x3547 (+0x56A) | unchanged |
| CAN1 program-data tables | program 0x110848-0x1108D1 (object table 0x1107A0) | 0x110888-0x110911 (0x1107E0), +0x40 | layout and contents equivalent |
| New: CAN2 descriptors, object records, DAQ descriptors | — | program 0x110902 (5×10 B), 0x110934 (12 B per object), 0x110979/0x11097A (bus-off step/limit), 0x11097C (7×6 B), RESUME list 0x1114D4 | new |
| New: CCP work area | — | external RAM 0x10F800-0x10FFEF (top 2 KB of the cal-RAM window), RESUME image in flash 0x10F800.. | new |
| New: NV bytes | — | 0xE642/0xE643 (CCP RESUME flag / attempt counter) | new |

## 4. New RAM / flags (scope c)

External RAM 0xC000-0xC22F (CAN2/CCP state, buffers, TX pools; table in b14 intro), FD66.2-.9 (CAN2/CCP flags),
FDAA/FDAC/FDAE (second OS task word), FD56.2 (CS2 hardware variant), A/C bytes 0xE077-0xE092. Names in
`re/e3/names/e3_c.json`.

## 5. Mapping errors found (port tables)

| E3 | Port pairing (`func_map.tsv`) | Reality |
|---|---|---|
| 0x11BDA6 | E2 0x13DD22 `hw_engine_outputs_off` (similar) | new `ccp_stack_init`; E2 function is at E3 0x13E95C |
| 0x11BDB4 | E2 0x12FEF4 `pwr_relay_mode_init` (similar) | new `can2_task`; E2 function is at E3 0x1381EC |
| 0x11CA3A | E2 0x13DD40 `hw_init_cc7_capture` (gap_sim) | new `ccp_txpool_reset_wrap`; E2 function is at E3 0x13E97A |
| 0x11EECC | E2 0x13DE90 `lib_store_pair_6393` (similar) | new `ccp_station_id`; E2 function is at E3 0x13EAC2 |
| 0x11EF3E | E2 0x13C754 `diag_capture_block6` (hash_L2) | new `ccp_cal_page_ram`; E2 function removed in E3 |
| 0x11EF4C | E2 0x13C762 `diag_capture_walk` (neighbour) | new `ccp_get_cal_page`; E2 function removed in E3 |
| 0x11EFA0 | E2 0x124738 `obd_m01_pid13_case` (similar) | new `ccp_resume_flags_save`; E2 function is E2-only (b17). Ported name in `b17.json` is wrong |
| 0x11AAC2-0x11AB68 | "changed", no E2 body | export artefact: E2 export keeps the 8 case bodies inside `can_app_cmd_dispatch` 0x11A9D2 |
| program 0x1107A0.. → 0x1107E0.. | `port_addr.py d16 0x47B2` → no match | CAN1 object-descriptor table moved +0x40; not in `addr_map.tsv` |

Corrected names are in `e3_c.json` (they override the ported names).

## 6. Unresolved

- CCP DAQ numbering: the transmit side has 7 descriptors (indexes 0-6) at 0x11097C, `findings_d.md` lists 6 CCP
  DAQ lists (1, 2, 3, 4, 0x1E, 0x1F); the index ↔ list mapping was not checked here.
- Absolute CAN2 bit rate (needs the CPU clock); whether the car's harness wires CAN2 at all, and whether the
  owner's ECU is an FD56.2 variant (RP0H bits 1..2 = 00) — needs the car / board.
- `ccp_net_mirror` 0xC20E and the counters 0xC00C-0xC00F have no reader (placeholder for a second CAN2 user? low).
- Meaning of the PCIR write in `can_hw_config` (pin re-routing vs interrupt line) — med.
- The CAN1 byte-sequence engine around 0x11AB86/0x11BCA8 (unchanged from E2) is still documented mechanically only.
