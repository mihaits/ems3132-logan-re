# E3 port findings — scope b (0x113D00–0x11883F)

CAPCOM / timer ISRs, crank and synchronisation, ignition/injection output scheduling, OS core. E3 `S110140023A`
vs E2 `S110140011A`. Docs: `../fn_docs/b07.md`–`b11.md`. Names: `../names/e3_b.json`. Ledger:
`../ledger/explained_e3_b.tsv` (14 runs, 900 bytes, 0 unexplained left in file 0x13D00–0x1883F).
Method: fdiff for every changed function; where the E3 export has no/cut body, full E2/E3 disassemblies compared.
(Saved from the scope-b agent's report.)

## 1. Interrupt/trap handlers (E3 vector table 0x110210 + vector)

| trap | vec | E3 handler | E2 | change |
| --- | --- | --- | --- | --- |
| 0x10 | 0x040 | 0x1164B2 isr_cc0_knock_window | 0x1164EC | tooth-wrap fix, cal move |
| 0x11 | 0x044 | 0x114E70 isr_cc1_ign_coil_a | 0x114E86 | cal move |
| 0x12 | 0x048 | 0x11541E isr_cc2_ign_coil_b | 0x115432 | cal move |
| 0x14 | 0x050 | 0x116C30 isr_cc4_freq_capture | 0x116C6A | – |
| 0x16 | 0x058 | 0x116830 isr_cc6_speed_capture | 0x11686A | – |
| 0x17 | 0x05C | 0x117752 isr_cc7_pwm_capture | 0x11778C | relocation |
| 0x18 | 0x060 | 0x115A5E isr_cc8_dwell_limit | 0x115A70 | coil A only |
| 0x19 | 0x064 | 0x115A8E isr_cc9_dwell_limit | 0x115AC4 | coil B only |
| 0x1B–0x1E | 0x06C–0x078 | 0x11432C / 0x114432 / 0x114120 / 0x114226 injector ISRs (CC11/12/13/14) | 0x11433A / 0x11443C / 0x114136 / 0x114238 | cut path |
| 0x1F | 0x07C | 0x114042 isr_cc15_crank_tooth | 0x114058 | – |
| 0x21 | 0x084 | 0x116376 isr_t1_overflow | 0x1163B0 | – |
| 0x25 | 0x094 | 0x113FD0 isr_t5_stall_watchdog | 0x113FE6 | – |
| 0x26 | 0x098 | 0x113F48 isr_t6_gap_tooth | 0x113F5E | – |
| 0x29 | 0x0A4 | 0x1140BC adc_isr_inject_done | 0x1140D2 | – |
| 0x2D/2E/2F | 0x0B4–0x0BC | 0x115F4A / 0x115F88 / 0x115FA4 SSC | 0x115FA4 / 0x115FE2 / 0x115FFE | – |
| 0x31 | 0x0C4 | 0x113EB0 isr_cc17_phase_capture | 0x113EC6 | – |
| 0x33 | 0x0CC | 0x116952 idle_stepper_isr_cc19 | 0x11698C | – |
| 0x34 | 0x0D0 | 0x116CA4 isr_cc20_freq_capture | 0x116CDE | – |
| 0x36 | 0x0D8 | 0x116E48 isr_cc22_out_sequencer | 0x116E82 | – |
| 0x38 | 0x0E0 | 0x113000 isr_cc24_tooth_scheduler | 0x113000 | (scope a2) |
| 0x39 | 0x0E4 | 0x114538 isr_cc25_inj_scheduler | 0x11453E | – |
| 0x3A | 0x0E8 | 0x116112 isr_cc26_tick_1ms | 0x11614C | requests XP3 instead of XP1 |
| 0x3B | 0x0EC | 0x116CDE immobilizer line sampling ISR (quarantined) | 0x116D18 | not analysed |
| 0x3C | 0x0F0 | 0x116382 isr_cc28_dash_output | 0x1163BC | – |
| 0x3E | 0x0F8 | 0x11637C isr_t8_overflow | 0x1163B6 | – |
| 0x3F | 0x0FC | 0x117896 isr_pwm_dispatch | 0x1178D0 | – |
| 0x40 | 0x100 | 0x1177C2 isr_xp0_can (CAN1) | 0x1177FC | – |
| 0x41 | 0x104 | 0x11D262 NEW (CAN2 at 0xEE00) | 0x114CEA prime ISR | moved |
| 0x42 | 0x108 | 0x114A06 isr_xp2_inj_update | 0x114A0C | FD66.11 tests gone |
| 0x43 | 0x10C | 0x114CD4 isr_xp3_inj_prime | unused | new use |
| 0x45 | 0x114 | 0x116C6A isr_cc30_freq_capture | 0x116CA4 | – |
| 0x48 | 0x120 | 0x1168F0 os_trap48_cc19_init | 0x11692A | – |
| 0x5F | 0x17C | 0x1140AA isr_trap5f_sync_reset | 0x1140C0 | – |
| 0x60/62/63 | 0x180–0x18C | 0x116D08 / 0x116D26 / 0x1167D8 | 0x116D42 / 0x116D60 / 0x116812 | – |
| 0x64/65/66 | 0x190–0x198 | 0x11D214 / 0x11D22E / 0x11D248 | 0x11BCCA.. | moved (other scope) |
| 0x7D | 0x1F4 | 0x114E28 isr_trap7d_inj_init | 0x114E3E | relocation |
| 0x7E | 0x1F8 | 0x1159CC isr_trap7e_ign_sync_init | 0x1159DE | – |
| 0x7F | 0x1FC | 0x115ABE isr_ign_coil_adc_diag | 0x115B18 | – |
| slot 0x110210 | – | 0x11FFFE os_isr_dummy_reti | 0x13DE3E | moved (scope d) |

"–" = identical after relocation (high).

## 2. Functional differences

| # | What | Where (E3) | Effect | Conf |
| --- | --- | --- | --- | --- |
| 1 | Prime SW interrupt XP1→XP3 | vec 0x11031C→0x114CD4; request 0x116112 (0xF19E IR+IE); XP3IC=0x0A in 0x117E76 | XP1 reused by new CAN2 handler 0x11D262 | high |
| 2 | E2 FD66.11 (deferred phase change) and FD6A.8 removed | 0x113D02; 4 injector ISRs; 0x114A06 ×4; 0x1136B4 traps 0x7E directly | phase change re-inits ignition at once; injection no longer blocked by FD66.11; tooth-1/61 action serves FD56.4 only | high |
| 3 | Injector cut path disables channel | 0x1141F0 / 0x1142F6 / 0x1143FC / 0x114502 | cut/skip (FDCA.n/FDBC.n) → CC mode 0 + CCxIR cleared (E2 left compare armed) | high |
| 4 | CC8/CC9 guard one per coil | 0x115A5E (FD5E.6), 0x115A8E (FD5E.10); toggle FD5E.5 in 0x115108/0x1156B6 | E2 tested the guard owner; E3 relies on A/B alternation (cross-coil case possible if the order breaks; static only) | high/med |
| 5 | Knock window wrap | 0x1164D6, 0x116648, 0x11665E | tooth 120 → 0 (E2 could program a never-matching tooth 120) | high |
| 6 | Variant probe, FD56.2 | new 0x118756 | ESFR 0xF108 bits 1–2 = 0 → FD56.2, ADDRSEL2 = 0x1083 (window 0x108000–0x10FFFF), RAM test 0x10FFF0/0x10FFFE, fail = hang. E2 set FD5A.13 from flash 0x10FFFE≠0xFFFF and never used it | high code / med meaning |
| 7 | FD56.2 behaviour in scope | init_main 0x118594/0x1185C2/0x118634; SSC 0x115FF8/0x116014/0x116044/0x116064; 0x118682; hw_init_ports P3.15 starts high | extra init 0x11CD30/0x11CD7A/0x11CD0A/0x11BDA6/0x11C6AA(0); SSC P6.2 device CS → P3.15. Fits a calibration-RAM / CCP development unit (scope d: CCP resource 3 if FD56.2) | med |
| 8 | Second OS task group | dispatch 0x118472–0x1184AC; 0xFDAC = 0xFFFF at 0x118220; task table 0x1106A6 16→32 entries | FDAA/FDAC/FDAE pending/enable/overrun; run after the main group, before job queues; FDAA.15→0x11BDB4, FDAA.14→0x120ED2 (rest → empty 0x1395E0); activated at 0x11C602/0x11D356 | high |
| 9 | OS tables +0x40 | alarms 0x110726/0x11072C/0x11073E/0x110748 (counts 0x11072A/0x11073C/0x110746/0x11074C), jobs 0x11074E, masks 0x11078E | relocation | high |
| 10 | Spark-cut test cal | 0x23E2..0x23E5 → 0x2900..0x2903 | values 00 00 00 FF unchanged | high |
| 11 | Other cal moves | 0x2F64/0x2F66→0x34CE/0x34D0 (crank_init); 0x2758..0x275E→0x2C76..0x2C7C (0x117DF2); 0x025F→0x005F; 0x025E→0x005E | values unchanged | high |
| 12 | os_flags.15 consumer | 0x118748 sets FD56.4 → 0x113D02 clears it, trap 0x7E | resolves an E2 open question | high/med |

No Euro 3 OBD monitor logic is in this range; segment times (0xF9E0, 0xF9EC, 0xF9C0..0xF9C6) are computed as in E2.

## 3. Crank/tooth logic E3 vs E2

| Item | E3 | Change |
| --- | --- | --- |
| Tooth actions 0x113D02/0x113D76/0x113DEC/0x113E6A (teeth 1/61, 5/65, 56/116, 57/117); tables 0x110504, 0x1104F4 | same addresses | only 0x113D02 changed |
| T6 gap 0x113F48, T5 stall 0x113FD0, CC15 0x114042, CC17 0x113EB0 | same thresholds | relocation |
| Crank RAM +0x1C (t5_ovf 0xFA0E, tooth prev 0xFA08, period 0xFA06, t4 delay 0xFA12, abort cnt 0xFA18, seg 0xF9E0/2/4, phase 0xF9FE); sync_status 0xFDCC | | relocation |
| Bits E2 FD68.12/.13/.15→FD64.1/.2/.4; FD66.10→FD62.0; FD5A.14→FD56.3 | | relocation |

## 4. Data structure changes
- 0x110600–0x1106A5 program tables (ADC descriptors, CC25/prime/coil lists, SSC tables 0x110636/0x11063E/0x110646,
  CC22 steps 0x11064E, PWM 0x11069E) keep E2 addresses with updated pointers.
- OS tables from 0x1106A6 on: +0x40 (item 9).
- Flag bits FD56..FD6A packed 5–6 bits lower (`bit_map.tsv`); masks near 0xFDB0–0xFDCA +2 bytes.

## 5. Mapping errors found

| Item | Correct | Note |
| --- | --- | --- |
| E2 0x13DCEA hw_init_os_tick_cc26 | E3 0x12FFDE | func_map says 0x13E93C (wrong) |
| E2 0x13DD02 hw_init_cc27_sampler | E3 0x13E93C | export name hw_init_os_tick_cc26 wrong |
| E2 0x13DD40 hw_init_cc7_capture | E3 0x13E97A | func_map says 0x11CA3A |
| 0x115996 | out_ign_b_state_exit | os_isr_restore_psw wrong (pops MD registers) |
| 0x114CD4 + states | isr_xp3_* | XP1→XP3 |
| 0x117D3E | hw_ign_outputs_init | export: 1-instruction FUN_117d3e |
| bit_map fd66.11→fdca.0 | none | spurious; bit removed |
| E2 cal 0x033E.6 (output bit 9 option) | 0x013B by operand mapping | E3 0xC6 bit 6 set vs E2 0x84 clear; unverified |

## 6. Unresolved
- ESFR 0xF108 meaning; whether production units set FD56.2 (bench read of FD56 / ADDRSEL2).
- Identity of the SSC P6.2/P3.15 device (0xF740 tx / 0xF733 rx).
- Purpose of second-group tasks 0x11BDB4 / 0x120ED2 (other scopes).
- CC8/CC9 cross-coil case (static only).
