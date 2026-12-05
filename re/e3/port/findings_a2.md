# E3 port findings — scope a2 (boot tail, application header, interrupt redirect table, early application code)

Scope: functions 0x003640-0x113CFF (b03-b06), ledger file 0x10000-0x13CFF. All addresses are E3 (`S110140023A`) unless
marked E2. File offset = address − 0x100000 for 0x11xxxx.

## 1. Functional E3-vs-E2 differences in scope

| what | where (E3) | effect | conf |
|---|---|---|---|
| XP1 interrupt now serves a **second on-chip CAN node** | slot 0x110314 → `JMPS 0x11D262` (E2 → 0x114CEA); XP1IC = 0x16 at 0x11C0DA | new CAN2 driver (module 0xEE00, BTR 0x4900 = 500 kbit/s at 16 MHz; CAN1 0xEF00 stays at BTR 0x2B01 = 250 kbit/s); its ISR activates OS task FDAA.15 | high (wiring), med (bit rate) |
| injection software interrupt moved XP1 → **XP3** | slot 0x11031C → `JMPS 0x114CD4` (E2 self-loop); XP3IC = 0x0A at 0x117EF2, IR+IE every 4 ms at 0x1161B6, IE cleared at 0x114CDC | same behaviour as E2 XP1 (isr_xp1_inj_prime), different vector | high |
| app vector 0 slot | 0x110210 `JMPS 0x11FFFE` (lone RETI at end of seg 0x11); E2 `JMPS 0x13DE3E` | none (boot vector 0 = reset) | high |
| **OS has a second 16-bit task word** | pending 0xFDAA / enable 0xFDAC (= 0xFFFF at 0x118220) / overrun 0xFDAE; task table grew 17 → 32 entries (0x1106A6-0x110725) | after FD00 is empty, `os_scheduler_loop` 0x118428 dispatches FDAA bits (highest first, same clear-mask table 0x11078E, entry `[0x1106E6+4i]`) until FDAA is empty, then jobs | high |
| OS tables after the task table shifted +0x40 | alarm L0..L3 0x110726/0x11072C/0x11073E/0x110748, job table 0x11074E, clear mask 0x11078E, CAN1 tables 0x1107AE.. | address relocation only; contents equivalent | high |
| `sync_gap_verify` | 0x11334E: ratio-test failure jumps to 0x1133B6 instead of 0x1133B4 | an implausible gap ratio (0xFA1A > 0xFA1C) still drops sync but **no longer sets FDCC.12** (sync-error flag; read at 0x1295E4, 0x12A0CC, 0x1323DC, copied to FD64.7 at 0x113E62) | high (code), med (effect) |
| `sync_gained` | 0x1135A6: E2 FD6A.7 test / FD66.11 set-clear and final `bclr FD6A.8` removed | `trap #0x7E` (ignition sync re-init) always raised on sync gain (still skipped when 0xF721 or 0xE5D0 = 0x0F) | high (code), med (effect) |
| crank code after 0x1136DB moved −0x0C | `crank_segment_180` 0x1136DC .. `crank_seg30_time_gap` 0x113CA4 | relocation; cal operands 0x25F/0x260 → 0x05F/0x060 (same values 01 01) | high |
| boot reset RAM test rewritten (outside my functions, observed) | boot 0x1A06-0x1D75 | uses immediates (0xF626..0xFDF8, 0xE000..0xE77E, 0xEF00..0xEFFF, **0xC000..0xD7FE** new) instead of reading header words 0x110410/0x110414 | med |
| application header | 0x110000-0x110073 | id "RE043000"/"RE0430" (E2 "RE1F0000"), "10086355AA  ", "111RE0004300" ×3, check word 0x110010 = 0xBDFB (E2 0x2FBA); segment table seg 0x12 ends **0x12FFFB** (E2 0x12FFFF) | high (bytes), med (roles) |
| VIN | 0x110110 | "X7LLSRABH8H137285", trailer CB 1C 5C | high |
| diag permitted flash window | 0x111D54 entry 1: 0x10805E len **0x3F22** (E2 0x2DA2) | calibration readable by memory-read services up to 0x10BF7F (calibration area grew) | high |
| **OBD mode 07** added | OBD dispatch table 0x111D74 (9 entries, E2 8): `07 → 0x124158` | pending-DTC service (Euro 3 OBD) | high (table), med (service meaning) |
| new CRC-16/CCITT + memory-range permission + record tables | 0x111224-0x111501 (see §5) | support data for the new E3 code at 0x120000-0x121150 (the CCP 2.1 slave, see findings_d.md: its error codes 0x31/0x33 and the calibration-page records at 0x10FEF4+8·idx; resolved in phase 2, high) and the CAN2/flash-record code 0x11CECE-0x11D214 | med |
| DTC/MIL routine array (E2 doc wrong) | 0x112228 {0x138E38 dtc_scan_and_latch ×2, 0x138F42 lamp_fault_priority_a, 0x13904C lamp_fault_priority_b}, called by 0x137494 | E2 ledger called these "NVM group save/restore routines"; they are the DTC/MIL evaluation routines | med |
| `flash_program_copy` gone | E2 0x13DDE4 | E3 calls boot service [0x20E] only from 0x11CF88 (0x11D024/0x11D0A6) and 0x11D0D4 (0x11D160/0x11D1B2/0x11D1E8), which program the RAM blocks of table 0x1114D4 to flash | med |

## 2. E3 OS tables (for the OS document)

Dispatcher `os_scheduler_loop` 0x118428 (entry bytes undecoded in the export; decoded by hand from 0x18428): tick check FD54.13 → `os_tick` 0x118266;
`prior` on FD00 → `FD00 &= [0x11078E+2i]` → far call `[0x1106A6+4i]`; when FD00 = 0: `prior` on FDAA → `FDAA &= [0x11078E+2i]` → far call `[0x1106E6+4i]`, repeated until FDAA = 0;
then one job from queue A (0xF709/0xF70A, buffer 0xF70F), B (0xF70B/0xF70C, 0xF710[8]) or C (0xF70D/0xF70E, 0xF718[8]) via `[0x11074E+4·id]`; idle: 0x11824C, then boot background service [0x206].

### 2.1 Task table 0x1106A6 (32 × far pointer)

| index | bit | E3 task | E2 task | note |
|---|---|---|---|---|
| 0 | FD00.15 | 0x139148 os_task15_tdc | 0x13866A | crank 180° |
| 1 | FD00.14 | 0x1391EE os_task14_cc0 | 0x138706 | |
| 2 | FD00.13 | 0x1391F8 os_task13_tdc | 0x13870C | |
| 3 | FD00.12 | 0x13A648 os_task12_cyl | 0x139B56 | |
| 4 | FD00.11 | 0x11BD72 os_task11_kline | 0x11BC96 | K-line |
| 5 | FD00.10 | 0x139228 os_task10_33ms | 0x138732 | |
| 6 | FD00.9 | 0x139276 os_task9_4ms | 0x138780 | 4 ms tick |
| 7 | FD00.8 | 0x1393EA os_task8_10ms | 0x1388C2 | |
| 8 | FD00.7 | 0x13932A os_task7_8ms | 0x138802 | |
| 9 | FD00.6 | 0x1393F4 os_task6_16ms | 0x1388CC | |
| 10 | FD00.5 | 0x13947E os_task5_32ms | 0x138956 | |
| 11 | FD00.4 | 0x139484 os_task4_32ms | 0x13895C | |
| 12 | FD00.3 | 0x1394D8 os_task3_64ms | 0x1389B0 | |
| 13 | FD00.2 | 0x11A1FA os_task2_can | 0x11A12A | CAN1 |
| 14 | FD00.1 | 0x1394FC os_task1_100ms | 0x1389D4 | |
| 15 | FD00.0 | 0x13922E os_task0_cc22 | 0x138738 | |
| 16 | **FDAA.15** | **0x11BDB4** (`calls 0x11C470` with r12 = 0xC01A) | (E2: entry 16 = L0 alarm 0x118090, never dispatched) | NEW: CAN2 task; activated by `bor FDAE.15,FDAA.15; bmov FDAA.15,FDAC.15` at 0x11C602 (FUN_11C470) and 0x11D356 (XP1/CAN2 ISR 0x11D262) |
| 17 | **FDAA.14** | **0x120ED2** (on FD66.3 → 0x12007A, on FD66.4 → 0x12100C) | — | NEW; no static activation of FDAA.14 found (low) |
| 18-31 | FDAA.13..0 | 0x1395E0 (RETS dummy) | — | unused |

### 2.2 Alarm tables (os_tick 0x118266, every 4 ms)

| level | table | count byte | entries (E3) | E2 |
|---|---|---|---|---|
| L0 (4 ms) | 0x110726 | 0x11072A = 1 | 0x118056 os_alarm_100ms | 0x1106E6: 0x118090 |
| L1 (8 ms prescaler) | 0x11072C | 0x11073C = 4 | 0x118072 (16 ms), 0x118082 (32 ms), 0x1180C4 (64 ms), NULL | 0x1106EC: 0x1180AC, 0x1180BC, 0x1180FE, NULL |
| L2 (128 ms) | 0x11073E | 0x110746 = 2 | 0x11812A (256 ms), 0x118186 (512 ms) | 0x1106FE: 0x118164, 0x1181C0 |
| L3 (1 s) | 0x110748 | 0x11074C = 1 | 0x1181E4 (4 s) | 0x110708: 0x11821E |

Periods as in E2 (reload constants not re-verified one by one; the alarm call-backs are matched 1:1 by func_map, med).

### 2.3 Job table 0x11074E (16 × far pointer) and clear mask 0x11078E

job 0 0x1394BA (32 ms, B), 1 0x1394EE (64 ms, B), 2 0x13951C (128 ms, B), 3 0x139560 (256 ms, B), 4 0x11F858 `lam_adapt_learn` (not posted, as E2),
5 0x13956A (256 ms, C), 6 0x139578 (512 ms, C), 7 0x13959A (1 s, C), 8 0x1395D6 (4 s, C), 9-15 0x1395E2 (dummy).
Priority clear-mask 0x11078E = 16 × u16 0x7FFF..0xFFFE (shared by FD00 and FDAA dispatch).

### 2.4 Other OS/boot interface tables

| table | E3 | content |
|---|---|---|
| boot→app far-callback table 1 | 0x110416 (12 far pointers) | [0] 0x11858E init_main … [8] 0x12FFF6 (RETS stub), [9] 0x110010, [10] 0x110070, [11] 0x00003FE6 |
| boot→app far-callback table 2 | 0x110472 (18 entries) | 0x121F18, 0x121F6E, 0x121FB6, 0x12208E, 0x122090, 0x118650, 0x121FF8, 0x12FFF6 ×3, 0x11FDCC, 0x11FDD6, 0x11FDEE, 0x11FE1E, 0x11FE36, 0x11FE0A, 0x12FFF8 ×2 (`movb RL4,#0; rets`) |
| crank pre-sync list | 0x1104F2 (header word 0x1104F0 = 0xF070) | {check,action} pairs, r8 = 0x44F4 from isr_trap5f_sync_reset 0x1140AA |
| crank tooth tables A/B | 0x110504 / 0x110582 | 21 × {tooth, check_off, action_off} each; tooth numbers identical to E2 |
| ADC injection descriptors | 0x110600 | {0x9000 → 0xF92C (MAP)}, {0x2000 → 0xF922 (knock)} |
| angle-event dispatch table | 0x110608 (79 × u16) | same size as E2; CC25 0x114538, XP3 0x114CD4 (default 0x110612), CC22 0x116E48 (0x11064E-0x11069E), PWM 0x117896 (0x11069E) |

## 3. Interrupt vector → handler list (E3)

Boot vector table 0x0000-0x01FF is byte-identical to E2. Slot n of the application redirect table is at 0x110210 + 4n.

| vec | source | boot vector (file 4n) | app slot | E3 handler | E2 handler | change |
|---|---|---|---|---|---|---|
| 0x00 | reset | JMPS 0x0019F4 (boot handler) | 0x110210 (unused: 0x11FFFE) | 0x0019F4 boot_reset_entry | same | none |
| 0x02 | NMI | JMPS 0x00368A (boot handler) | 0x110218 (unused: self) | 0x00368A isr_vec02_nmi_boot | same | none |
| 0x04 | STKOF | JMPS 0x00368E (boot handler) | 0x110220 (unused: self) | 0x00368E isr_vec04_stkof_boot | same | none |
| 0x06 | STKUF | JMPS 0x003692 (boot handler) | 0x110228 (unused: self) | 0x003692 isr_vec06_stkuf_boot | same | none |
| 0x0A | class B | JMPS 0x003696 (boot handler) | 0x110238 (unused: self) | 0x003696 isr_vec0a_classb_boot | same | none |
| 0x10 | CC0 | JMPS 0x110250 | 0x110250 | 0x1164B2 isr_cc0_knock_window | 0x1164EC | relocated |
| 0x11 | CC1 | JMPS 0x110254 | 0x110254 | 0x114E70 isr_cc1_ign_coil_a | 0x114E86 | relocated |
| 0x12 | CC2 | JMPS 0x110258 | 0x110258 | 0x11541E isr_cc2_ign_coil_b | 0x115432 | relocated |
| 0x14 | CC4 | JMPS 0x110260 | 0x110260 | 0x116C30 isr_cc4_freq_capture | 0x116C6A | relocated |
| 0x16 | CC6 | JMPS 0x110268 | 0x110268 | 0x116830 isr_cc6_speed_capture | 0x11686A | relocated |
| 0x17 | CC7 | JMPS 0x11026C | 0x11026C | 0x117752 isr_cc7_pwm_capture | 0x11778C | relocated |
| 0x18 | CC8 | JMPS 0x110270 | 0x110270 | 0x115A5E isr_cc8_dwell_limit | 0x115A70 | relocated |
| 0x19 | CC9 | JMPS 0x110274 | 0x110274 | 0x115A8E isr_cc9_dwell_limit | 0x115AC4 | relocated |
| 0x1B | CC11 | JMPS 0x11027C | 0x11027C | 0x11432C isr_cc11_inj2 | 0x11433A | relocated |
| 0x1C | CC12 | JMPS 0x110280 | 0x110280 | 0x114432 isr_cc12_inj3 | 0x11443C | relocated |
| 0x1D | CC13 | JMPS 0x110284 | 0x110284 | 0x114120 isr_cc13_inj0 | 0x114136 | relocated |
| 0x1E | CC14 | JMPS 0x110288 | 0x110288 | 0x114226 isr_cc14_inj1 | 0x114238 | relocated |
| 0x1F | CC15 | JMPS 0x11028C | 0x11028C | 0x114042 isr_cc15_crank_tooth | 0x114058 | relocated |
| 0x21 | T1 | JMPS 0x110294 | 0x110294 | 0x116376 isr_t1_overflow | 0x1163B0 | relocated |
| 0x25 | T5 | JMPS 0x1102A4 | 0x1102A4 | 0x113FD0 isr_t5_stall_watchdog | 0x113FE6 | relocated |
| 0x26 | T6 | JMPS 0x1102A8 | 0x1102A8 | 0x113F48 isr_t6_gap_tooth | 0x113F5E | relocated |
| 0x29 | ADC inject (ADEINT) | JMPS 0x1102B4 | 0x1102B4 | 0x1140BC adc_isr_inject_done | 0x1140D2 | relocated |
| 0x2A | ASC0 TX | JMPS 0x0035AA (boot handler) | 0x1102B8 (unused: self) | 0x0035AA asc0_tx_isr | same | none |
| 0x2B | ASC0 RX | JMPS 0x003406 (boot handler) | 0x1102BC (unused: self) | 0x003406 asc0_rx_isr | same | none |
| 0x2D | SSC TX | JMPS 0x1102C4 | 0x1102C4 | 0x115F4A hw_ssc_tx_isr | 0x115FA4 | relocated |
| 0x2E | SSC RX | JMPS 0x1102C8 | 0x1102C8 | 0x115F88 hw_ssc_tx_cont_isr | 0x115FE2 | relocated |
| 0x2F | SSC error | JMPS 0x1102CC | 0x1102CC | 0x115FA4 hw_ssc_err_isr | 0x115FFE | relocated |
| 0x31 | CC17 | JMPS 0x1102D4 | 0x1102D4 | 0x113EB0 isr_cc17_phase_capture | 0x113EC6 | relocated |
| 0x33 | CC19 | JMPS 0x1102DC | 0x1102DC | 0x116952 idle_stepper_isr_cc19 | 0x11698C | relocated |
| 0x34 | CC20 | JMPS 0x1102E0 | 0x1102E0 | 0x116CA4 isr_cc20_freq_capture | 0x116CDE | relocated |
| 0x36 | CC22 | JMPS 0x1102E8 | 0x1102E8 | 0x116E48 isr_cc22_out_sequencer | 0x116E82 | relocated |
| 0x38 | CC24 | JMPS 0x1102F0 | 0x1102F0 | 0x113000 isr_cc24_tooth_scheduler | 0x113000 | none |
| 0x39 | CC25 | JMPS 0x1102F4 | 0x1102F4 | 0x114538 isr_cc25_inj_scheduler | 0x11453E | relocated |
| 0x3A | CC26 | JMPS 0x1102F8 | 0x1102F8 | 0x116112 isr_cc26_tick_1ms | 0x11614C | relocated |
| 0x3B | CC27 | JMPS 0x1102FC | 0x1102FC | 0x116CDE immo_line_sample_isr | 0x116D18 | relocated |
| 0x3C | CC28 | JMPS 0x110300 | 0x110300 | 0x116382 isr_cc28_dash_output | 0x1163BC | relocated |
| 0x3E | T8 | JMPS 0x110308 | 0x110308 | 0x11637C isr_t8_overflow | 0x1163B6 | relocated |
| 0x3F | PWM | JMPS 0x11030C | 0x11030C | 0x117896 isr_pwm_dispatch | 0x1178D0 | relocated |
| 0x40 | XP0 (CAN1 0xEF00) | JMPS 0x110310 | 0x110310 | 0x1177C2 isr_xp0_can | 0x1177FC | relocated |
| 0x41 | XP1 (CAN2 0xEE00) | JMPS 0x110314 | 0x110314 | 0x11D262 FUN_11d262 | 0x114CEA | **retargeted** (E2 0x114CEA isr_xp1_inj_prime) |
| 0x42 | XP2 (sw int) | JMPS 0x110318 | 0x110318 | 0x114A06 isr_xp2_inj_update | 0x114A0C | relocated |
| 0x43 | XP3 (sw int) | JMPS 0x11031C | 0x11031C | 0x114CD4 isr_xp1_inj_prime | self | **retargeted** |
| 0x45 | CC30 | JMPS 0x110324 | 0x110324 | 0x116C6A isr_cc30_freq_capture | 0x116CA4 | relocated |
| 0x48 | trap 0x48 | JMPS 0x110330 | 0x110330 | 0x1168F0 os_trap48_cc19_init | 0x11692A | relocated |
| 0x5F | trap 0x5F | JMPS 0x11038C | 0x11038C | 0x1140AA isr_trap5f_sync_reset | 0x1140C0 | relocated |
| 0x60 | trap 0x60 | JMPS 0x110390 | 0x110390 | 0x116D08 os_trap60_cc22_seq_start | 0x116D42 | relocated |
| 0x61 | trap 0x61 | JMPS 0x003672 (boot handler) | 0x110394 (unused: self) | 0x003672 isr_trap61_kwp_rx_hdr_reset | same | none |
| 0x62 | trap 0x62 | JMPS 0x110398 | 0x110398 | 0x116D26 os_trap62_spi_diag_debounce | 0x116D60 | relocated |
| 0x63 | trap 0x63 | JMPS 0x11039C | 0x11039C | 0x1167D8 isr_trap63_knock_init | 0x116812 | relocated |
| 0x64 | trap 0x64 | JMPS 0x1103A0 | 0x1103A0 | 0x11D214 isr_trap64_fatal_reset | 0x11BCCA | relocated |
| 0x65 | trap 0x65 | JMPS 0x1103A4 | 0x1103A4 | 0x11D22E isr_trap65_fatal_reset | 0x11BCE4 | relocated |
| 0x66 | trap 0x66 | JMPS 0x1103A8 | 0x1103A8 | 0x11D248 isr_trap66_fatal_reset | 0x11BCFE | relocated |
| 0x7D | trap 0x7D | JMPS 0x110404 | 0x110404 | 0x114E28 isr_trap7d_inj_init | 0x114E3E | relocated |
| 0x7E | trap 0x7E | JMPS 0x110408 | 0x110408 | 0x1159CC isr_trap7e_ign_sync_init | 0x1159DE | relocated |
| 0x7F | trap 0x7F | JMPS 0x11040C | 0x11040C | 0x115ABE isr_ign_coil_adc_diag | 0x115B18 | relocated |

Unused vectors (slot = JMPS self in E2 and E3, watchdog-reset trap): 0x01, 0x03, 0x05, 0x07, 0x08, 0x09, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x13, 0x15, 0x1A, 0x20, 0x22, 0x23, 0x24, 0x27, 0x28, 0x2C, 0x30, 0x32, 0x35, 0x37, 0x3D, 0x44, 0x46, 0x47, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C.

## 4. Program-data map 0x110000-0x112FFF, E3 vs E2

| structure | E3 | E2 | change |
|---|---|---|---|
| app header id / check word / segment table / id strings | 0x110000-0x110073 | same | contents (§1) |
| VIN + trailer | 0x110110-0x110123 | same | contents |
| interrupt redirect table | 0x110210-0x11040F | same | §3 |
| RAM-bound words (unused in E3) | 0x110410-0x110415 | same | no longer read |
| boot→app callback tables | 0x110416 / 0x110472 | same | targets relocated |
| crank pre-sync / tables A,B | 0x1104F0 / 0x110504 / 0x110582 | same | offsets relocated |
| ADC inj. descriptors, dispatch table | 0x110600 / 0x110608-0x1106A5 | same | relocated |
| OS task table | 0x1106A6-0x110725 (32) | 0x1106A6-0x1106E9 (17) | +15 entries |
| OS alarm L0-L3, job table, clear mask | 0x110726-0x1107AD | 0x1106E6-0x11076D | +0x40 |
| CAN1 msg-object config / 16B descriptors / RX handler offsets / clear mask / pad / node id / app-cmd jump table | 0x1107AE / 0x1107EA / 0x110888 / 0x1108A8 / 0x1108C8 / 0x1108D0 / 0x1108D2-0x1108E1 | 0x11076E / 0x1107AA / 0x110848 / 0x110868 / 0x110888 / 0x110890 / 0x110892 | +0x40 |
| **CAN2** clear mask / msg-object config (5×10 B) / descriptors (5×12 B) / default data / params / tx buffer-pool table (6×6 B) | 0x1108E2 / 0x110902 / 0x110934 / 0x110970 / 0x110978 / 0x11097C-0x11099F | — | NEW |
| DTC tables (chained id, freeze code, status idx, display code, monitor type, scan list) | 0x111100-0x111223 | same | (ported) |
| **new: default record, id copy list, mem-range tables A/B, CRC-16 table, record-block table, RAM block list, id table** | 0x111224 / 0x111228 / 0x11124C, 0x11126A / 0x1112B0 / 0x1114B0 / 0x1114D4 / 0x1114FC | — | NEW (0x2DE bytes) |
| diag jump-table pool | 0x111502-0x1116AF | 0x111224-0x1113CD | +0x2DE |
| ADC descriptor (A/C pressure) | 0x1116B0 | 0x1113CE | +0x2E2 |
| RDLI source pointer pool | 0x1116C2-0x111AD7 (null sentinel 0x56C0) | 0x1113E0-0x1117F3 (0x53DE) | +0x2E2 |
| session sub-fn codes / KWP service table / RDLI table / SID 3B, 11, 31, 32 tables / IO-control map | 0x111AD8 / 0x111ADC / 0x111B24 / 0x111BE4, 0x111BF4, 0x111C14, 0x111C50 / 0x111C58 | 0x1117F4 / 0x1117F8 / 0x111840 / 0x111900.. / 0x111974 | +0x2E4 |
| LID ranges / RAM regions / flash regions | 0x111D00 / 0x111D0C / 0x111D54 | 0x111A1C / 0x111A28 / 0x111A70 | +0x2E4, flash len changed |
| OBD dispatch | 0x111D74 (9 entries) | 0x111A90 (8) | +mode 07 |
| bit masks, scaling curves, fault reaction table, converter descriptors, IO actuator pool, DTC/MIL routine array, NVM descriptors, interp descriptors, DTC bit-mask tables | 0x111DAA-0x112561 | 0x111ABC-0x112277 | +0x2EA |

## 5. New E3 data structures (details)

| address | layout | user | conf |
|---|---|---|---|
| 0x1108E2 | 16 × u16 single-bit clear masks | FUN_11C2F0 (CAN2 pending-object pop) | high |
| 0x110902 | 5 × 10 B {UAR/LAR word, 0, msg object 0xEE10+16n, descriptor ptr, RAM slot 0xC03A+2n}; arbitration words decode to standard IDs 0x7E8 (object 0, DIR = receive) and 0x7EA..0x7ED (objects 1-4, DIR = transmit) | FUN_11C616 (index 0xC058, enable mask 0xC038), FUN_11C0E2 (CAN2 init) | med (ID decode), low (purpose of the IDs) |
| 0x110934 | 5 × 12 B {idx, flags, ?, DLC 8, handler far ptr, 0x0001, back ptr} | FUN_11C0E2, FUN_11C82A (`calls [0x110938+12n]`) | med |
| 0x11097C | 6 × 6 B {RAM pool 0xC0D2/0xC192/0xC1F2, slots, id, word} | FUN_11CACA | med |
| 0x111228 | 8 × {src16, len16} + 0 | FUN_12106C (copies id bytes incl. header strings 0x110032/0x11003A) | med |
| 0x11124C / 0x11126A | 3 / 7 × 10 B {start32, end32, access, flag} | FUN_12109A (returns access byte, else 0xBC) | med |
| 0x1112B0 | CRC-16/CCITT table (poly 0x1021), init 0xFFFF | FUN_12111E | high |
| 0x1114B0 | 6 × 6 B {RAM block 0xB814+0xA0n.., count, id..} | FUN_120A4A/0x120B86/0x120EE8/0x12041E/0x120AF4/0x120FBE | med |
| 0x1114D4 | 9 × {RAM base, len} + 0 (0xB808-0xBF23) | FUN_11CECE / FUN_11D0D4 (flash programming via boot [0x20E]) | med |
| 0x1114FC | 6 B id list {01,02,03,04,1E,1F} | FUN_12114E (id → index) | med |

## 6. Ledger

`re/e3/ledger/explained_e3_a2.tsv`: 82 entries, all 54 unexplained runs in 0x10000-0x13CFF (**5504 bytes**) explained;
`ledger.py --ver e3` reports 0 unexplained bytes in this range afterwards.

Ledger artefacts to fix at the next re-export (not editable by me): the bogus E3 export functions **0x003F22** (string
"FOIX" + erased bytes), **0x110000** (header id) and **0x110410** (RAM-bound words) make the ledger count those bytes as code.
They are data; delete these three function entries.

## 7. Name corrections (in `re/e3/names/e3_a2.json`)

- All redirect-slot functions 0x110214-0x11040C: the E3 export / ported names are shifted by one slot (+4); e3_a2.json gives
  the name of the real vector at each address (= E2 name at the same address), plus `isr_vec41_xp1_can2` (0x110314) and
  `isr_vec43_xp3_inj_prime` (0x11031C).
- 0x003F22 `data_foix_string`, 0x110000 `app_header_id`, 0x110410 `app_ramtest_bounds` (not code).
- RAM 0xFDAA `os_task_pending_hi`, 0xFDAC `os_task_enable_hi`, 0xFDAE `os_task_overrun_hi`.
- Outside my function range, seen while porting (for the owners): 0x11BDB4 is named `pwr_relay_mode_init` but is the FDAA.15
  CAN2 task; 0x12FFF8 is named `pwr_relay_mode_set` but is a return-0 stub (`movb RL4,#0; rets`); 0x121030 is named
  `os_srst_loop` but is a record-initialise loop (writes default pointer 0x5224 into 16-byte RAM records); 0x12114E is named
  `lib_check_triple_w` but maps a record id via table 0x1114FC; 0x11FFFE (vector-0 RETI) and 0x11D262 (CAN2/XP1 ISR) have no names.

## 8. Unresolved

- Purpose of the CAN2 node (receive ID 0x7E8, transmit 0x7EA-0x7ED, 500 kbit/s, session byte checks 0x22/0x6E/0x6F/0x70 in
  FUN_11C82A, FD66.5 "connected" flag): looks like a diagnostic/data session; cannot tell statically whether it is on-board
  diagnostics, a test-bench link or a link to another module. Needs a bus capture (§18-type item).
- Activation of OS task FDAA.14 (0x120ED2): no static writer of FDAA.14 found.
- Field roles in the header id strings ("10086355AA", "111RE0004300") and the VIN trailer bytes CB 1C.
- Effect of the dropped FDCC.12 set in `sync_gap_verify` on the FDCC.12 consumers.
- The 0x111224-0x111501 tables serve new code at 0x120000-0x121150 whose service semantics were not analysed (other scope).
