# OS / scheduler / startup (EMS3132 S110140023A, E3)

Static analysis only. Image `firmware/extracted/logan16_S110140023A_E3_full.bin`; all addresses are E3 unless marked
E2. Per-function evidence: `re/e3/fn_docs/b11.md` (OS core), `b37.md`/`b38.md` (hooks, power-off, reset reason),
`b39.md`/`b40.md` (library), `b14.md` (second task group, CAN2/CCP). E3-vs-E2 port data: `re/e3/port/findings_a2.md`,
`findings_b.md`.

Clock: **fCPU = 16 MHz**. Evidence: the K-line baud register S0BG = 0x2F gives 16e6/(32·48) = 10417 Bd (KWP2000 uses
10400 Bd). With T1I = T8I = 3 the CAPCOM timers count at 16 MHz/64 = **4 µs per tick** (high).

Flag-word note: E3 packs the RAM bit words 0xFD10..0xFD6E differently from E2 (most bits sit 5-6 bit positions
lower, `re/e3/port/bit_map.tsv`). The OS flags are: E2 `os_flags` 0xFD5A.8 (4 ms tick) = **E3 FD54.13**; .9/.10/.11
(queue A/B/C overflow) = FD54.14/FD54.15/FD56.0; .12 (init) = FD56.1; .13 = FD56.2 (meaning changed, see §2);
.14 (crank hardware armed) = FD56.3; .15 = FD56.4.

## 1. Boot → application handover

The boot block (0x0000-0x3FFF) keeps every E2 entry address; only the reset self-test, the SID 0x3D window, one
K-line state and data changed (`findings_a1.md`). Boot addresses below are the same in E2 and E3.

| item | value | conf |
|---|---|---|
| Reset | `boot_reset_entry` 0x0019F4 reads RP0H (ESFR 0xF108) bits 1-2 (CSSEL strap) and selects one of **two bus set-ups** (variant A: RP0H & 6 ≠ 0; variant B: = 0, PSW.USR0 set, XPERCON = 0x0C03, BUSCON0..4 = 0x45AF/0x85AF/0x052F/0x85BF/0x85BF). It then tests the registers and RAM and writes **0xFCA8** (`boot_reset_selftest_status`): bit0 = watchdog reset (WDTCON.WDTR), bit1 = internal RAM 0xF626..0xFDF8 failed, bit2 = external RAM 0xE000..0xE77E failed (variant B also 0xC000..0xD7FE), bit4 = byte-lane test 0xEF00..0xEFFF failed, bit10 = byte-lane test 0xEE00..0xEEFF failed (variant B only). The RAM limits are now immediates in the boot code; the header words 0x110410/0x110414 (0xE77E, 0xFDF8) are no longer read, and 0xFCAA is no longer written | high |
| 0x110210 + 4n | application interrupt redirect table (`JMPS` per vector n). Vector 0 → **0x11FFFE** (`os_isr_dummy_reti`, lone `reti`; E2 0x13DE3E). Unused vectors jump to themselves (watchdog reset). Full list: §3.7 | high |
| 0x110404 / 0x110408 / 0x11040C | trap 0x7D/0x7E/0x7F slots → 0x114E28 / 0x1159CC / 0x115ABE | high |
| 0x110416 | boot→application far-pointer table 1 (12 entries): [0] **0x11858E `init_main`** (jumped to by `boot_decide` 0x1901 when cal 0x7FF2 marks the image programmed), [1] 0x121FCE `diag_lamp_on_req`, [2] 0x121FD8 `diag_lamp_off_req`, [3] 0x123860 `obd_service_dispatch`, [4] 0x12383E `obd_svc_session_abort`, [5] 0x123922 `obd_resp_continue`, [6] 0x12A1C8 `tps_selftest_debounce` (memory-check report call-back), [7] 0x1239AC `obd_svc_stopcomm_clear`, [8] 0x12FFF6 (`rets`), [9] 0x110010, [10] 0x110070 (header data words), [11] 0x003FE6. Slots 1-7 are the K-line/OBD call-backs of the boot K-line loop (diag subsystem) | high (pointers), med (roles) |
| 0x110472 | boot→application far-pointer table 2 (18 entries), called from boot 0x0400-0x0466 when FD06.4 is clear: 0x121F18 `dtc_ff_init`, 0x121F6E `kwp_service_dispatch`, 0x121FB6 `kwp_session_cleanup`, 0x12208E (`rets`), 0x122090 (LID 0x80 ident fill), **0x118650 `hw_outputs_safe_state`** (outputs to safe state before reprogramming), 0x121FF8 `kwp_read_data_by_lid`, 0x12FFF6 ×3 (`rets`), 0x11FDCC, 0x11FDD6, 0x11FDEE, 0x11FE1E, 0x11FE36, 0x11FE0A (KWP/OBD condition gates), 0x12FFF8 ×2 (`movb RL4,#0; rets`) | high |
| 0x000202 (page 0) | boot export table, called by the application with `extp #0,#2` and `os_far_call` 0x13ED60: +0x206 → **0x2810 `cks_bg_verify_step`** (background flash CRC checker, one byte per call; called from the idle loop), +0x20A → 0x269C `boot_flash_erase_sector` and +0x20E → 0x24CC `boot_flash_program` (unlocked by 0xFCD0..3 = 'S'/'e', 0xAC/0x96, 0xF0, 0x5A), +0x212 → 0x1E0C `kline_init_sm` (body of task bit 11), +0x216 → 0x1DF2 `kline_init_tick` (4 ms K-line housekeeping), +0x21A → 0x1D78 `kline_io_setup` (ASC0/K-line init), +0x21E → 0x1DA6 `kline_io_setup2` (K-line re-init), +0x222 → 0x3230 `kwp_sa_delay_tick` (8 ms: decrements the security-access delay 0xFCA6), +0x226/+0x22A → 0x33D0 (`rets`), +0x22E → 0x2BD2 `crc16_a001` | high |

## 2. Application init 0x11858E (`init_main`)

Called once from the boot block. Order verified on the E3 bytes 0x11858E-0x11864E (the head 0x11858E-0x1185CF is not
decoded in the export).

| addr | name | what it does (SFRs) | conf |
|---|---|---|---|
| — | | `bset FD56.1` (init in progress; cleared on the first call of `os_hook_power_on` 0x13E870) | high |
| 0x118756 | `init_hw_variant_probe` | **new in E3.** If RP0H (0xF108) bits 1-2 = 0 (board variant B, same strap test as the boot reset): sets **FD56.2**, ADDRSEL2 = 0x1083 (chip select CS2 = external RAM over 0x108000-0x10FFFF, i.e. over the calibration flash) and write/read-tests 0x10FFF0/0x10FFFE (0x5555 + 0x5555 = 0xAAAA); a failed test hangs (watchdog reset). Otherwise returns with FD56.2 clear | high (code), med (meaning: calibration-RAM / CCP development board) |
| — | (only if FD56.2) | 0x11CD30 `calram_copy_flash_to_ram` (cal flash 0x108000..0x10F7FF → CS2 RAM), 0x11CD7A `calram_copy_tail` (0x10FFF0..0x10FFFF), 0x11CD0A `calram_clear_ccp_area` (zero 0x10F800..0x10FFEE), 0x11BDA6 `ccp_stack_init` (CAN2/CCP stack reset) | high |
| 0x11801E | `hw_init_capcom_timers` | stops T1/T8, T1 = T8 = 0, T1IC = 0x74, T8IC = 0x75 (ILVL 13; overflow ISRs 0x116376/0x11637C extend the timers in 0xF8F0/0xF8F2), starts T1 and T8 with TxI = 3 (4 µs, free-running). **T1 (0xFE52) is the system µs time base** | high |
| 0x12FFDE | `hw_init_os_tick_cc26` | CC26IC = 0x5B (ILVL 6), CCM6.CC26 = 0xD (compare mode 1, timer T8), CC26 = T1 + 250 → **1 ms system interrupt**. Moved from E2 0x13DCEA (byte-identical) | high |
| 0x117924 | `hw_init_adc_pec` | PEC0: SRCP0 = ADDAT (0xFEA0), DSTP0 = 0xF996, PECC0 = 0x2FF; ADCIC = 0x78 (ILVL 14, PEC channel 0); ADEIC = 0x67; ADCON = 0x2AF (auto-scan ch15→0). **Channel n lands in 0xF9B4 − 2n** (ch15 at 0xF996 … ch0 at 0xF9B4), channel number in bits 12-15 (code masks 0x3FF). E2: 0xF998 − 2n | high |
| 0x118000 | `hw_init_ssc` | SSCTIC = 0x26, SSCRIC = 0x65, SSCEIC = 0x64, SSCCON = 0x4610 (master, MSB first, not yet enabled); P3.13 (SCLK), P3.9 (MTSR) outputs; clears FD58.3 | high |
| 0x118D8C | `hw_init_ssc_cs` | P6.5 (stepper-driver chip select) output high; `ssc_p65_tx` 0xF6F5 = 0; sets FDB0.13; if FD58.3 is clear, raises SSCTIC to start the SPI chain | med |
| — | | `bset PSW.IEN` (**interrupts enabled from here**) | high |
| 0x117FAC | `hw_init_ports` | port data/direction/open-drain (see `questions/q_io.md` §4), 0xFDB2 = 0, `out_driver_image` 0xFDB6 = 0x0800 sent through `hw_spi_out_build` 0x117C5E (bytes 0xF740..0xF74D). E3: P3.15 now starts high | med |
| — | | `bclr P3.15` unless FD56.2 (P3.15 is the alternative chip select of the SSC "P6.2 device" on variant B) | high |
| 0x117F86 | `init_wait_supply` | waits (with `srvwdt`) up to 37500 T1 ticks = 150 ms until `adc_ch8_battery` 0xF9A4 ≥ 0xD5 (supply voltage) | med |
| 0x117E76 | `hw_outputs_off_cc11_14` | CC11..CC14 (P2.11-14, injectors) driven high, CCx = 0xFFF, interrupts and modes off; CC25 = 0xFFF, CCM6.CC25 = 5, CC25IC = 0x1A + IE; **XP3IC = 0x0A** (E2 XP1IC), XP2IC = 0x0B (software interrupts, ILVL 2); `inj_start_window` 0xF761 = 120 | med |
| 0x11A1EC | `can_init` | clears the CAN1 driver state (`can_obj_state` 0xF6CB[10], 0xF846, `can_drv_state` 0xF836, `can_smb_state` 0xF7D6..). CAN1 = on-chip module 0xEF00, XP0 (vector 0x40), 15 message objects 0xEF10 + 16n | med |
| 0x117D96 | `init_supply_debounce` | 0xF754 = 32, clears FD5C.10 | low |
| 0x117E60 | `init_adc_minmax` | 0xF974 = 0xF976 = 0x3FF | low |
| 0x117946 | `os_stub` | empty | high |
| 0x13E93C | `hw_init_cc27_sampler` | CC27IC = 0x55, CCM6.CC27 = 0xD, CC27 = T1 + 0x401 (4.1 ms), P2.10 input (immobilizer line sampler; quarantine stub) | high |
| 0x117F1E | `io_debounce_p2_inputs` | samples P2 bits 3, 5, 7, 8, 9 (mask 0x3A8, bits 7/8 inverted) twice 40 µs apart → `io_p2_debounced` 0xFDB8. Also every 4 ms | med |
| 0x118CBC | `init_probe_cc15_input` | CC15 (P2.15) capture; times two edges (6 ms time-outs); result in FD06.10 (counted in `reset_count_boot400` 0xE6C1 by 0x128700) | low |
| — | | far call of boot export [0x21A] = 0x1D78 `kline_io_setup` | high |
| 0x128700 | `init_engine_sw` | software init: 0x1387C6 `nvm_startup_load` (EEPROM-image checks and restore, descriptors program 0x112238/0x11225C, error codes 0x39/0x3A/0x3B through `dtc2_set_clear_fault_simple` 0x129EE4), 0x11E000 `init_clear_flags_fd68` (flag bytes 0xFD68..0xFD77), 0x12C516 `init_modules_list1` and 0x12C5E8 `init_modules_list2` (module init/reset lists), RAM-error DTC from FCA8 bits 1/2, 0x1287DE `pwr_state_machine` (first step), **0x118216 `os_init_alarms`** | med |
| 0x13EC30 | `os_reset_reason_update` | see §5 | high |
| 0x117E14 (r12 = 0x80) | `hw_ign_outputs_off` | `hw_ign_outputs_init` 0x117D3E (P2.1/P2.2 coil outputs low, CC8/CC9 interrupts off), ages the driver-error counters 0xE63E/0xE640, latches FD5C.13/.14 | low |
| 0x118C6C | `hw_init_cc0_output` | P2.0 = CC0 output low, CC0IC = 0x19 (IE off), CCM0.CC0 = 0 | med |
| — | | `sync_phase_tooth_threshold` 0xF772 ← cal 0x005E (= 0x21; E2 cal 0x025E, same value) | high |
| 0x1179E4 | `crank_init` | `trap #0x5F` (pre-loads crank register bank 0xFA30), GPT1 T4 / PEC1 / PEC6 / GPT2 T5-CAPREL / PEC7 / T6 / CC24 / CC17 / T0 / T7 set-up (crank front end, `subsys/crank_isr.md` §1) | med |
| 0x1192B2 | `hw_init_cc6_capture` | P2.6 input, CCM1.CC6 = 9 (rising-edge capture on T1), CC6IC = 0x54 (ISR 0x116830) | high |
| 0x13E97A | `hw_init_cc7_capture` | P2.7 input, CCM1.CC7 = 0xA (falling-edge capture on T1), CC7IC = 0x4F (ISR 0x117752); clears FD54.5/.4, sets FD54.6, zeroes 0xF8B4/0xF8B6. (E2 0x13DD40; the E3 export names 0x11CA3A `hw_init_cc7_capture`, wrong) | high |
| 0x118C04 | `hw_init_pwm0` | P7.0 output, PT0 = 0xFFFF, PP0 = 0, PWMCON0 \|= 0x11, PWMCON1 \|= 1, PWMIC = 0xCE. Also called by `os_hook_power_on` 0x13E870 | med |
| 0x118C3A | `hw_init_cc28_output` | P7.4 (CC28IO) output, CCM7.CC28 = 0xE (compare mode 2, T8), CC28 = T8 + 250, CC28IC = 4 + IE (ISR 0x116382) | med |
| 0x118830 | `hw_init_spi_inputs` | `hw_spi_diag_reset` 0x118BC4 (clears the SPI driver diagnostic state 0xF8F6..0xF908 and sends 0xFDB6 through 0x117AF8), clears FD58.1/.2, `out_spi_refresh_cnt` 0xF752 = 33, `trap #0x60` (0x116D08: CC22 sequencer bank 0xFAFC) | low |
| 0x118EBE | `init_vbat_params` | idle-stepper / supply parameter set: cal 0x34D8..0x34F8 → 0xF89E/0xF8A0/0xF8A2/0xF8A4/0xF898/0xF89A/0xF89C, 0xF896 = `adc_batt_avg` 0xF9B6 · 64, `trap #0x48` (0x1168F0: CC19 stepper bank 0xFAD2) | low |
| 0x11C6AA (r12 = 0) | `ccp_net_cmd` | **only if FD56.2**: CCP network start (CAN2) | high |
| 0x11824E | `os_init_prescalers` | 0xF706 = 2, 0xF707 = 33, 0xF708 = 250 | high |
| — | | `bset FD56.3` (the CC26 ISR then (re)arms the crank CAPCOM channels and runs T0/T1/T7/T8 every 1 ms), `bclr FD54.13`, waits for the first tick, then **`os_scheduler_loop` 0x118428** | high |

E2 set FD5A.13 (= E3 FD56.2) from flash word 0x10FFFE ≠ 0xFFFF and never read it; E3 drops that read and sets FD56.2
from the strap probe. FD56.2 is read in E3 by: init_main, the SSC P6.2/P3.15 chip select (0x115FD4, 0x116010,
0x11605C), 0x118650, `can_init_2` 0x11A518 (CAN1 PCIR = 0), `ccp_txpool_reset` 0x11CC5C, `pwr_state_machine`
0x1288EA/0x128A06, `cks_report_callback` 0x12A1C8 (test at 0x12A224) (calibration-CRC fault forced to "passed"), the tasks 15/13/9/1
(CCP DAQ triggers `ccp_daq_event_e0e6` 0x120F8E, `ccp_daq_event_list4` 0x120FAA, `ccp_daq_list_send` 0x120EE8,
`ccp_daq_list5_step` 0x120FBE) (high).

## 3. Scheduler

### 3.1 Time base
* **CC26 compare ISR `isr_cc26_tick_1ms` 0x116112** (vector 0x3A, own register bank 0xFAA8, ILVL 6): `CC26 += 250` →
  **every 1.000 ms**; `os_ms_counter` 0xFC96 += 1. In each call:
  - if FD56.3 is set, re-arms CC24IC/CCM6.CC24 (unless FDCC.7 is set), CC19IC/CCM4.CC19, T1IC/T8IC and the
    T0/T1/T7/T8 run bits;
  - K-line byte timing (0xFC68, 0xFD08, S0TBUF);
  - divider `os_cc26_div4` 0xF720 (0..3): **every 4th call sets FD54.13 = OS tick (4 ms)**;
  - divider RL2 (bank register): every 4 ms requests the **XP3** software interrupt (0xF19E IR+IE → 0x114CD4), unless
    `inj_run_state` 0xF721 = 0x0F, 0xE5D0 = 0x0F or `os_poweroff_flag` 0xF6F6 = 0xA5. **E3: XP3 (E2: XP1)**;
  - samples `adc_ign_key_volt` 0xF99A (ch13) and `adc_ch8_battery` 0xF9A4, sums over 4 calls (0xF9CC/0xF9CA →
    `adc_ch13_key_avg4` 0xF9B8 / `adc_batt_avg` 0xF9B6 = 4 ms averages), shifts the comparisons of ch13 and ch8 with 0xD5 / 0x163
    into 32-bit histories 0xF912..0xF920 and debounces the key line into FD5C.9 (`questions/q_os_rest.md` §6.1);
  - `trap #0x7F` → 0x115ABE (1 ms coil-diagnosis routine, bank 0xFA76);
  - divider RH2 (0..9): **every 10 ms activates task bit 8**;
  - restarts the ADC auto scan (DSTP0 = 0xF996, ADCON = 0x2AF, timestamp `adc_scan_start_t1` 0xF9BC) unless an
    injected conversion is pending (FD62.8 → FD62.7, med).
* T1/T8 overflow ISRs 0x116376/0x11637C count the overflows in `crank_t1_ovf` 0xF8F0 / `crank_t8_ovf` 0xF8F2.

### 3.2 Task activation model (OSEK-like basic tasks, **two 16-bit priority groups in E3**)
* Group 1 (as E2): `FD00` = **pending**, `FD02` = **enable** (0xFFFF from 0x118216; bit 12 is set/cleared by
  `inj_start_sequence` 0x13A41C at 0x13A622/0x13A626; the boot loop sets bit 11 at 0x328C; `os_alarm_100ms` sets
  bit 1), `FD04` = **overrun** (set when a task is activated again while still pending).
* **Group 2 (new in E3)**: `0xFDAA` pending (`os_task_pending_hi`), `0xFDAC` enable (= 0xFFFF from 0x118216),
  `0xFDAE` overrun. Same activation idiom.
* Activation idiom (everywhere, also in ISRs): `bor FD04.n, FD00.n ; bmov FD00.n, FD02.n` (group 2:
  `bor FDAE.n, FDAA.n ; bmov FDAA.n, FDAC.n`).
* Dispatch loop `os_scheduler_loop` 0x118428 (inner entry 0x118438 `os_dispatch`):
  1. If FD54.13 (tick) is set → clear it → **0x118266 `os_tick`**.
  2. While FD00 ≠ 0: `prior` → index i (bit 15 = i 0 = highest) → `FD00 &= [0x11078E + 2i]` (masks 0x7FFF, 0xBFFF,
     … 0xFFFE) → far call of `[0x1106A6 + 4i]`. The tick is checked again after each task.
  3. **(E3)** When FD00 = 0: while FDAA ≠ 0, same `prior`/mask (same table 0x11078E) → far call of
     `[0x1106E6 + 4i]` (task-table entries 16-31), tick re-checked after each. Group 2 therefore runs below every
     group-1 task and above the job queues.
  4. If no task is pending, run **one job** from the queues in the order A > B > C (job id → far call of
     `[0x11074E + 4·id]`), then back to 1.
  5. When FD00, FDAA and all queues are empty: `os_idle_hook` 0x11824C (empty), then (0x118578
     `os_idle_boot_tp_poll`) the boot export [0x206] = **0x2810 `cks_bg_verify_step`**, then back to the loop head.
* Run-to-completion, no preemption between tasks; only ISRs preempt.
* **Long tasks are split into phases** (phase variables `os_task15_phase` 0xE532, `os_task9_phase` 0xE534,
  `os_task7_phase` 0xE536, `os_task6_phase` 0xE538, `os_task0_phase` 0xE53A). A task runs one phase, increments its
  phase variable and re-activates its own bit; higher-priority tasks can run between phases. All phases run once per
  activation; the last phase resets the variable to 0.

### 3.3 Tick 0x118266 / 0x118272 (`os_tick`), every 4 ms
1. 0x118044 `os_tick_wdt`: **WDTCON = 0xF101 (WDTIN = 1 → fCPU/128, reload 0xF1 → timeout (0x10000−0xF100)·8 µs =
   30.7 ms), `srvwdt`**, then activates **task bit 9**. Only regular watchdog service of the application.
2. Level 0 alarm: counter 0xF6FD, table **0x110726** (count byte 0x11072A = 1): 0x118056 `os_alarm_100ms`
   (activates bit 1, sets FD02.1, reload 25 → **100 ms**, first after 13 ticks).
3. Prescaler 0xF706 (reload 2 → 8 ms): 0x118068 `os_presc_8ms` activates **bit 7**; level 1 alarms, counters
   0xF6FE..0xF701, table **0x11072C** (count byte 0x11073C = 4; entry 3 is NULL, its counter 0xF701 is never loaded):
   - 0x118072 `os_alarm_16ms` (reload 2) → **bit 6, 16 ms**
   - 0x118082 `os_alarm_32ms` (reload 4) → **bits 5 + 4, 32 ms** + **job 0** to queue B
   - 0x1180C4 `os_alarm_64ms` (reload 8) → **bit 3, 64 ms** + **job 1** to queue B
4. Prescaler 0xF707 (reload 32 → 128 ms): 0x1180FE `os_presc_128ms` posts **job 2** (B); level 2 alarms, counters
   0xF702/0xF703, table **0x11073E** (count byte 0x110746 = 2):
   - 0x11812A `os_alarm_256ms` (reload 2) → **job 3** (B) + **job 5** (C), every 256 ms
   - 0x118186 `os_alarm_512ms` (reload 4) → **job 6** (C), every 512 ms
5. Prescaler 0xF708 (reload 250 → 1 s): 0x1181B8 `os_presc_1s` posts **job 7** (C); level 3 alarm, counter 0xF704,
   table **0x110748** (count byte 0x11074C = 1): 0x1181E4 `os_alarm_4s` (reload 4) → **job 8** (C), every 4 s.

Initial alarm phases (0x118216): F6FD = 13, F6FE = 2, F6FF = 3, F700 = 5, F702 = 2, F703 = 3, F704 = 3. All reloads
are code constants (not calibration). The tick code is identical to E2; only the table addresses moved (+0x40,
because the task table in front of them grew from 16 to 32 entries).

In E2 the level-0 alarm table 0x1106E6 doubled as "task-table entry 16"; in E3 0x1106E6 is a real task entry
(group 2, bit 15) and the alarm table is separate at 0x110726.

### 3.4 Job queues
| queue | read / write index | buffer | size | overflow flag | post function |
|---|---|---|---|---|---|
| A (highest) | 0xF709 / 0xF70A | 0xF70F | 1 (index forced to 0) | FD54.14 | 0x1183A4 `os_post_job_a` (no static caller) |
| B | 0xF70B / 0xF70C | 0xF710[8] | 8 (mod 8) | FD54.15 | 0x1183D0 `os_post_job_b` (alarms inline the same code) |
| C | 0xF70D / 0xF70E | 0xF718[8] | 8 | FD56.0 | 0x1183FC `os_post_job_c` |

On overflow the oldest entry is dropped (read index advanced) and the flag is set. Job table **0x11074E** (16
entries, E2 0x11070E): 0 0x1394BA, 1 0x1394EE, 2 0x13951C, 3 0x139560, 4 0x11F858 `lam_adapt_learn`, 5 0x13956A,
6 0x139578, 7 0x13959A, 8 0x1395D6, 9-15 0x1395E2 `os_job_dummy`. Queue A and job 4 are unreachable, as in E2
(`questions/q_os_rest.md` §5).

### 3.5 Task and job table (task table 0x1106A6, 32 far pointers; fCPU = 16 MHz)

Top-level callees from the E3 call graph; names from `re/e3/names/merged.tsv`.

| entry / bit | task fn | trigger | top-level calls (E3) |
|---|---|---|---|
| 0 / FD00.15 | 0x139148 `os_task15_tdc` (2 phases, 0xE532) | **every 180° crank (each TDC)**: `crank_segment_180` 0x1136DC at teeth 15/45/75/105 (activation at 0x113868) | `crank_calc_rpm` 0x132420, `ign_afterstart_weight_update` 0x1376A2, `ign_iat_corr_select` 0x139674, `crank_phase_test` 0x1247DE, `crank_accel_a_calc_e32a` 0x127012, `crank_accel_b_calc_e33a` 0x127D16, `crank_accel_adapt_de` 0x12806E, `ign_retard_terms_calc` 0x12C0F6, `ign_adv_offset_filter` 0x1290A2, `ign_final_advance` 0x12B4BE, `fuel_wallfilm_update` 0x13B36E, `inj_start_sequence` 0x13A41C, `restart_fuel_decay_tdc` 0x1382CC, `lam_mean_update` 0x1304AE, … ; **E3:** `ccp_daq_event_e0e6` 0x120F8E (CCP DAQ trigger, only if FD56.2 and cal 0x135.1 clear; E2 called `diag_capture_180deg`) |
| 1 / FD00.14 | 0x1391EE `os_task14_cc0` | CC0 knock-window ISR 0x1164B2 (activation at 0x11673A) | `knk_eval_cylinder` 0x12E526, **E3 new:** `knk_oct_adapt_publish` 0x12F7A4 (0xF78E = high byte of the knock/octane adaptation 0xE686, 0xFF when FD8C.9; reported in KWP LID 0xAA) |
| 2 / FD00.13 | 0x1391F8 `os_task13_tdc` | **every 180° crank**: `crank_seg30_irq_enable` 0x113ADA at teeth 20/50/80/110 (activation at 0x113B44) | `diag_fast_latch_update` 0x134734, `crank_accel_b_calc_e348` 0x127ECA, `crank_accel_a_calc_e32c` 0x126D4E, `crank_accel_a_calc_e334` 0x127492, `crank_accel_adapt_e7c8` 0x12786C, `diag_mon_d_run` 0x13656A; **E3:** `ccp_daq_event_e0e6` 0x120F8E if FD56.2 and cal 0x135.1 set |
| 3 / FD00.12 | 0x13A648 `os_task12_cyl` | **every 180° crank**: 0x113A62 (teeth 26/86) and 0x113DEC (teeth 56/116). Enabled/disabled through FD02.12 by 0x13A41C | `inj_calc_extra_pulse` 0x13A0DE, `inj_fire_async_pulse` 0x12E4AE (per-cylinder extra injection pulse) |
| 4 / FD00.11 | 0x11BD72 `os_task11_kline` | boot-block ASC0 (K-line) RX/TX ISRs 0x3406/0x35AA (activations 0x3434..0x3666) | boot export [0x212] = 0x1E0C `kline_init_sm` |
| 5 / FD00.10 | 0x139228 `os_task10_33ms` | CC27 P2.10 sampler ISR 0x116CDE (immobilizer, quarantined), every 8 samples ≈ 32.8 ms | `immo_frame_decode` 0x1213A8 (stub) |
| 6 / FD00.9 | 0x139276 `os_task9_4ms` (3 phases, 0xE534) | **tick, 4 ms** | `os_hook_task9_ph0` 0x13E8B8 (boot [0x216], P2 debounce, `out_spi_refresh_4ms`, vbat), `pwr_state_machine` 0x1287DE, `pump_relay_logic` 0x128AF0, `vss_pulse_monitor` 0x13C49E, `engine_run_gate` 0x129302, `inj_calc_deadtime` 0x13C18C, `adc_ch12_threshold_input` 0x12B048, `crank_stall_timeout_set` 0x1396AA, `restart_fuel_update_4ms` 0x138380, `immo_lamp_blink` 0x128274, `lam_heater_control` 0x13198A, `diag_sensor_fault_debounce` 0x134574, `in_debounce_p29` 0x13E60E, `extmod_timer_decrement` 0x12A8AE; **E3:** `ccp_daq_event_list4` 0x120FAA / `ccp_daq_list_send` 0x120EE8 (FD56.2 only) |
| 7 / FD00.8 | 0x1393EA `os_task8_10ms` | **10 ms** (CC26 ISR, RH2 divider; activation 0x116348) | `can_tx_build_10ms` 0x11B8B0, `immo_alt_state_machine` 0x13DD06 (dormant, stub) |
| 8 / FD00.7 | 0x13932A `os_task7_8ms` (4 phases, 0xE536) | **8 ms** (prescaler 0xF706) | `os_hook_task7` 0x13E8CE (boot [0x222], `can_timeout_8ms`), `sens_tps_process` 0x13BCA6, `fuel_cut_logic` 0x12962C, `lam_read_sensors` 0x13143A, `lam_controller` 0x1302E4, `lam_adapt` 0x11F50C, `inj_state_machine` 0x13A2D6, `inj_seq_phase_task7` 0x137494, `diag_catmon_task` 0x1337B4, `dtc_sensor_monitor_task` 0x1330E6, `diag_mon_c_run` 0x136006, `diag_mon_e_run` 0x13719C, `diag_act_runner` 0x13299C, `out_dash_gauge_pwm_update` 0x12B2BC, … |
| 9 / FD00.6 | 0x1393F4 `os_task6_16ms` (3 phases, 0xE538) | **16 ms** | `os_hook_task6` 0x13E8E8, **`ign_base_advance_calc` 0x126B92**, `dwell_calc` 0x12B9FE, `idle_control` 0x12DA94, `idle_step_state_machine` 0x12C798, `ac_fan_task` 0x11E0BA, `fuel_wallfilm_params` 0x13ADFA, `lamp_coolant_logic` 0x125C82, `idle_aux_load_input` 0x13D36E (cal 0x13C.4 = 0 → runs), `crank_output_enable_seq` 0x128654, … |
| 10 / FD00.5 | 0x13947E `os_task5_32ms` | **32 ms** | `os_age_counter_blocks_32ms` 0x13995A |
| 11 / FD00.4 | 0x139484 `os_task4_32ms` | **32 ms** | `os_hook_task4` 0x13E8F6, `lam_state_machine` 0x130026, `fuel_calc_enrich` 0x13B542, `inj_calc_eoi_angle` 0x13A08C, `ign_altmode_switch` 0x13CB80, `out_pwm3_gauge_drive` 0x139D22, `out_fuel_consumption_pulse_32ms` 0x12AE54, `afterrun_poweroff_check` 0x128A48, `diag_mon_a_run` 0x135994, … |
| 12 / FD00.3 | 0x1394D8 `os_task3_64ms` | **64 ms** | `os_hook_task3` 0x13E904 (0xF772 ← cal 0x05E), `lam_purge_control` 0x125DBE, `lam_rear_control` 0x131052, `vss_gear_task` 0x13C596, `vss_aux_scan_task` 0x13CEDA |
| 13 / FD00.2 | 0x11A1FA `os_task2_can` | CAN1: XP0 ISR 0x1177C2 (activation 0x11788A) and `can_drv_dispatch` 0x11A90E (0x11AA0E) | `can_drv_dispatch`(0xF80A) |
| 14 / FD00.1 | 0x1394FC `os_task1_100ms` | **100 ms** (alarm 0xF6FD) | `extmod_fault_debounce` 0x12A77C, `immo_input_status_update` 0x12A966, `tmr_e0f4_dec` 0x12AC0E, `diag_copy_fdd4_fdd2_to_fd76` 0x136D68; **E3:** `ccp_daq_list5_step` 0x120FBE (FD56.2 only) |
| 15 / FD00.0 | 0x13922E `os_task0_cc22` (3 phases, 0xE53A) | end of the CC22 output-driver diagnostic sequence (ISR 0x116E48 at step pointer 0x469E, activation 0x116E7C; sequence started by `trap #0x60`) | `fault_react` 0x1283C4 ×3 |
| **16 / FDAA.15** | **0x11BDB4 `can2_task`** (new) | CAN2 ISR `isr_xp1_can2` 0x11D262 (0x11D356) and `can2_drv_dispatch` 0x11C470 (0x11C602) | `can2_drv_dispatch`(0xC01A) |
| **17 / FDAA.14** | **0x120ED2 `ccp_task`** (new) | `ccp_dto_tx_callback` 0x11CAA4 (CAN2 objects 2-5 transmit done: `bset FD66.4`, activation of FDAA.14) | FD66.3 → `ccp_cro_process` 0x12007A; FD66.4 → `ccp_daq_service_pending` 0x12100C |
| 18-31 / FDAA.13..0 | 0x1395E0 (`rets`) | never activated | — |
| job 0 | 0x1394BA `os_job0_32ms` | 32 ms, queue B | `crank_rpm_filt` 0x13253C, `idle_fast_governor` 0x12DC9E, `vss_network_speed` 0x12A98C, `fuel_pw_common_filter` 0x13A630, `lam_o2_down_slew_filt` 0x131904, … |
| job 1 | 0x1394EE `os_job1_64ms` | 64 ms, B | `batt_slow_filter` 0x13C1DA, `load_map_update` 0x13BAD2, `crank_stall_update` 0x132638 |
| job 2 | 0x13951C `os_job2_128ms` | 128 ms, B | `os_hook_job2` 0x13E912 (`can_timeout_128ms`), `idle_target_rpm` 0x12DF74, `vss_plausibility` 0x13C744, `ign_iat_corr_calc` 0x13962E, `fuel_start_classify` 0x137982, `mil_lamp_output_gate` 0x12FEA0, `immo_state_machine` 0x1211C4, `load_baro_learn` 0x13B9A8, … |
| job 3 | 0x139560 `os_job3_256ms` | 256 ms, B | `crank_stall_coolant_flags` 0x13964C, `fan_control` 0x125954 |
| job 5 | 0x13956A `os_job5_256ms` | 256 ms, C | `restart_fuel_manage_slow` 0x13833A, `ign_crank_adv_refresh` 0x12B664, `crank_rpm_substitute` 0x1325EA |
| job 6 | 0x139578 `os_job6_512ms` | 512 ms, C | `os_hook_job6` 0x13E922 (empty), `lam_rear_learn` 0x131272, `nvm_integrity_check` 0x138CEE, `knk_adapt_clamp_store` 0x12EB1A, … |
| job 7 | 0x13959A `os_job7_1s` | 1 s, C (some workers every other second, FD44.7) | `os_hook_job7` 0x13E928 (0xF6D9 −1), `batt_adapt_update` 0x13C20E, `diag_runtime_minute_tick` 0x11FC98, `dtc_mil_distance_counter` 0x135008, `os_shutdown_sequencer` 0x12AC1E, … |
| job 8 | 0x1395D6 `os_job8_4s` | 4 s, C | `os_hook_job8` 0x13E936 (empty), `idle_adaptation` 0x12D880 |
| job 4 | 0x11F858 `lam_adapt_learn` | not posted | band least-squares learning (0xE096-0xE099, NV 0xE7E0..) |

Crank schedule (crank subsystem; listed because it drives tasks 12, 13 and 15): CC24 ISR 0x113000 walks the table
**0x110504** of 6-byte entries {tooth (1..120, 60-2 wheel, 720°), check fn, action fn} (alternate table 0x110582).
See `subsys/crank_isr.md` §2.

### 3.6 Other software interrupts and register-bank traps
* **XP3 0x114CD4 `isr_xp3_inj_prime`** (vector 0x43, XP3IC = 0x0A, ILVL 2, requested every 4 ms by the CC26 ISR):
  continuation dispatcher, `jmpi [r12]` in bank 0xFA5A (default state list 0x110612). Bank 0xFA5A is shared with
  XP2 0x114A06 and trap 0x7D 0x114E28. Injection-prime / injector driver background (`q_os_rest.md` §3). **E2 used XP1
  for this; E3 gives XP1 to CAN2.**
* **XP1 0x11D262 `isr_xp1_can2`** (vector 0x41, new): CAN2 (module 0xEE00) interrupt, bank 0xFB2E; activates FDAA.15.
* Register-bank pre-load traps (`scxt CP` to a bank and load its registers so the ISR that uses the bank starts with
  valid pointers): `trap 0x5F` → 0x1140AA (bank 0xFA30, r8 = 0x44F4 pre-sync list), `trap 0x60` → 0x116D08 (bank
  0xFAFC, r0 = 0x464E, arms CC22 via CCM5/CC22IC), `trap 0x48` → 0x1168F0 (bank 0xFAD2, stepper triplets 0xE786..,
  arms CC19), `trap 0x63` → 0x1167D8 (bank 0xFAB6, CC0 knock window re-arm from 0xF8D2), `trap 0x62` → 0x116D26
  (bank 0xFAFC, debounce counters for SPI-driver status 0xF8FC → 0xF8FE).
* `trap 0x7D` → 0x114E28: re-arms CC11..CC14 (T0 compare mode 6, IE on, P2.11-14 high), clears 0xFDBA/0xFDC6/0xFDCA,
  sets FD60.15 / clears FD60.14. Raised by `sync_reset_start_counters` 0x113578 (when 0xF721 ≠ 0x0F and 0xF6F6 ≠
  0xA5) and the forwarder 0x117E72 (med).
* `trap 0x7E` → 0x1159CC: CC1/CC2 ±60-tooth phase adjustment (FD5E.7/.11), CC8IC/CC9IC re-arm. Raised at
  `sync_gained` 0x1136B8 (unconditional in E3), `crank_cycle_start` 0x113D70 (FD56.4) and 0x117D3A.
* `trap 0x7F` → 0x115ABE `isr_ign_coil_adc_diag`: 1 ms coil-diagnosis routine from the CC26 ISR (A/D 0xF9AE, P2.1/P2.2
  state, dwell/supply logic) (low).
* Vector 0x29 → 0x1140BC `adc_isr_inject_done` is **not** a software trap: ADEINT, **ADC channel injection complete**.
  Stores ADDAT2 into the destination of descriptor [0xF9C8], starts the next request from mask 0xF9BA (`prior` →
  descriptor table 0x110600, 4 bytes {channel word, destination}: {0x9000 → 0xF92C MAP}, {0x2000 → 0xF922 knock}).
  FD62.6 = injection busy (high).
* Vector 0x45 → 0x116C6A = CC30 capture ISR (same period/ring logic as CC4 0x116C30, ring 0xF8BA[8], period 0xF8CA).

### 3.7 Interrupt vector → handler list (E3)

Boot vector table 0x0000-0x01FF is byte-identical to E2; slot n of the application redirect table is 0x110210 + 4n.
Source: `findings_a2.md` §3 (re-checked against the table). "boot" = the boot vector points into the boot block and
the application slot is unused.

| vec | source | E3 handler | E2 handler | change |
|---|---|---|---|---|
| 0x00 | reset | 0x0019F4 `boot_reset_entry` (app slot → 0x11FFFE `reti`) | same (slot → 0x13DE3E) | slot target moved |
| 0x02 / 0x04 / 0x06 / 0x0A | NMI / STKOF / STKUF / class B | boot 0x368A / 0x368E / 0x3692 / 0x3696 | same | none |
| 0x10 | CC0 | 0x1164B2 `isr_cc0_knock_window` | 0x1164EC | relocated, tooth-wrap fix |
| 0x11 / 0x12 | CC1 / CC2 | 0x114E70 `isr_cc1_ign_coil_a` / 0x11541E `isr_cc2_ign_coil_b` | 0x114E86 / 0x115432 | relocated |
| 0x14 / 0x16 / 0x17 | CC4 / CC6 / CC7 | 0x116C30 / 0x116830 / 0x117752 | 0x116C6A / 0x11686A / 0x11778C | relocated |
| 0x18 / 0x19 | CC8 / CC9 | 0x115A5E / 0x115A8E `isr_cc8/9_dwell_limit` | 0x115A70 / 0x115AC4 | one guard per coil |
| 0x1B..0x1E | CC11..CC14 | 0x11432C / 0x114432 / 0x114120 / 0x114226 (injectors k2/k3/k0/k1) | 0x11433A / 0x11443C / 0x114136 / 0x114238 | cut path disables channel |
| 0x1F | CC15 | 0x114042 `isr_cc15_crank_tooth` | 0x114058 | relocated |
| 0x21 / 0x3E | T1 / T8 overflow | 0x116376 / 0x11637C | 0x1163B0 / 0x1163B6 | relocated |
| 0x25 / 0x26 | T5 / T6 | 0x113FD0 `isr_t5_stall_watchdog` / 0x113F48 `isr_t6_gap_tooth` | 0x113FE6 / 0x113F5E | relocated |
| 0x29 | ADEINT | 0x1140BC `adc_isr_inject_done` | 0x1140D2 | relocated |
| 0x2A / 0x2B | ASC0 TX / RX | boot 0x35AA / 0x3406 | same | none |
| 0x2D / 0x2E / 0x2F | SSC TX / RX / error | 0x115F4A / 0x115F88 / 0x115FA4 | 0x115FA4 / 0x115FE2 / 0x115FFE | relocated |
| 0x31 / 0x33 / 0x34 | CC17 / CC19 / CC20 | 0x113EB0 / 0x116952 / 0x116CA4 | 0x113EC6 / 0x11698C / 0x116CDE | relocated |
| 0x36 / 0x38 / 0x39 | CC22 / CC24 / CC25 | 0x116E48 / 0x113000 / 0x114538 | 0x116E82 / 0x113000 / 0x11453E | relocated |
| 0x3A / 0x3B / 0x3C | CC26 / CC27 / CC28 | 0x116112 / 0x116CDE (immobilizer sampler, quarantined) / 0x116382 | 0x11614C / 0x116D18 / 0x1163BC | relocated |
| 0x3F | PWM | 0x117896 `isr_pwm_dispatch` | 0x1178D0 | relocated |
| 0x40 | XP0 (CAN1 0xEF00) | 0x1177C2 `isr_xp0_can` | 0x1177FC | relocated |
| **0x41** | **XP1 (CAN2 0xEE00)** | **0x11D262 `isr_xp1_can2`** | 0x114CEA (injection prime) | **retargeted** |
| 0x42 | XP2 (sw) | 0x114A06 `isr_xp2_inj_update` | 0x114A0C | relocated |
| **0x43** | **XP3 (sw)** | **0x114CD4 `isr_xp3_inj_prime`** | unused (self) | **new use** |
| 0x45 | CC30 | 0x116C6A | 0x116CA4 | relocated |
| 0x48 / 0x5F / 0x60 / 0x62 / 0x63 | traps | 0x1168F0 / 0x1140AA / 0x116D08 / 0x116D26 / 0x1167D8 | 0x11692A / 0x1140C0 / 0x116D42 / 0x116D60 / 0x116812 | relocated |
| 0x61 | trap | boot 0x3672 | same | none |
| 0x64 / 0x65 / 0x66 | fatal traps | 0x11D214 / 0x11D22E / 0x11D248 | 0x11BCCA / 0x11BCE4 / 0x11BCFE | moved, bytes identical |
| 0x7D / 0x7E / 0x7F | traps | 0x114E28 / 0x1159CC / 0x115ABE | 0x114E3E / 0x1159DE / 0x115B18 | relocated |

All other vectors are unused (slot = `JMPS` to itself, watchdog reset), same set as E2 (list in `findings_a2.md` §3).

## 4. Watchdog
* Boot (unchanged): WDTCON = 0xB5C7 (152 ms), 0xB601 (reset entry), 0x3301 (420 ms during flash work), 0x6D01 (301 ms),
  0xFF00 (forced reset in 32 µs).
* Application: WDTCON = 0xF101 (**30.7 ms**) serviced in each 4 ms tick (0x118044); `init_wait_supply` 0x117F86 and
  `os_power_off` 0x13E99C service it in their busy loops. `hw_outputs_off_powerdown` 0x1186CA and
  `pwr_main_relay_selftest` 0x11A0DA set 0xD801 (82 ms); 0x11A0DA also sets 0x6D01.

## 5. Fatal errors and reset reason
* `trap 0x64` → **0x11D214**, `trap 0x65` → 0x11D22E, `trap 0x66` → 0x11D248 (`isr_trap6x_fatal_reset`): write 0xE7AC
  (`os_fatal_reason_ptr`) = address of a counter byte (0xE631 / 0xE62E / 0xE62F) and 0xE7AE = address − 0x6393, then
  `srst`. Moved from E2 0x11BCCA.. with identical bytes.
  - trap 0x64: CC19 stepper ISR plausibility (0x11697C, 0x1169BE, 0x1169DC; triple-copy RAM check) and
    `os_fatal_64_a/_b/_c` 0x13EC0C/0x13EC10/0x13EC14 (callers: `nvm_integrity_check` 0x138CEE).
  - trap 0x66: invalid tooth/state in `crank_segment_180` (0x113938) and the CC0 ISR (0x1166B8).
  - trap 0x65: no code site; the only `9B CA` words are the guards `trap #0x65; rets` after the end of code at
    0x11DFFC and 0x13FFFC (E2: 0x11FFFC, 0x13FFFC), which catch execution running off a code area (med).
* `os_reset_reason_update` 0x13EC30 at init: if the pair 0xE7AC/0xE7AE is valid (`lib_check_pair_6393` 0x13EAEA:
  [a] == [b] + 0x6393) and points into 0xE62E..0xE632, it increments that counter (saturating at 0xFF). Otherwise,
  if FCA8.0 (watchdog reset) is set or the running marker `os_run_marker` 0xE7B0 / 0xE7B2 is still valid (no orderly
  power-down), it increments **0xE630 `os_reset_cnt_unexpected`**. Then it clears 0xE7AC/0xE7AE and re-arms the marker
  (0xE7B0 = 0xE630, 0xE7B2 = 0xE630 − 0x6393, `lib_store_pair_6393` 0x13EAC2).
  The marker is cleared at a controlled shutdown (`os_power_off` 0x13E99C, `os_run_marker_clear` 0x13E80A called by
  `os_reset_clean` 0x13E7FE).
* Counters 0xE62E..0xE632 are cleared by `os_reset_counters_clear` 0x13ECBA (via `os_clear_diag_counters` 0x13E844)
  and by the KWP counter reset `diag_counters_reset` 0x11FC2A (0xE62E/0xE631/0xE630, at 0x11FC52..0x11FC8E);
  0xE630 alone by `os_wdt_reset_cnt_clear` 0x11BDA0.
* `os_power_off` **0x13E99C** (E2 0x13DD62): disables interrupts, ADC single conversions, clears the running marker,
  releases **P6.6 (main-relay hold)**, waits (watchdog serviced) until the 8-sample ADC average
  (`os_power_off_voltage_low` 0x13E9D0) is < 0x8E, then `srst`. `os_srst_loop` 0x13E972 and `os_reset_clean`
  0x13E7FE are plain `srst` loops. (In E3 0x12394C is `obd_resp_continue_case4`, and 0x121030 is a CCP routine.)
* RAM preserved over reset: 0xE780..0xE7FF (checksummed: 0xE780 = 0x539C − Σ bytes 0xE7C0..0xE7FF; `nv_checksum_check`
  0x13EB4E checks, `nv_checksum_update` 0x13EB64 recomputes, `nv_write_u8_cs` 0x13EA72 / `nv_write_u16_cs` 0x13EA8A
  write with checksum update), 0xE61E..0xE77C and 0xFDD0..0xFDFF (NV image; cleared by `nv_clear_e61e` 0x13EBE2,
  `nv_clear_e780` 0x13EB8E, `nv_clear_e7a0` 0x13EBB8, `nv_clear_e7c0` 0x13EB74).
* **E3 RAM not in E2**: external RAM 0xC000..0xC22F (CAN2/CCP driver state, `fn_docs/b14.md`) and, on variant B
  only, the CS2 calibration RAM 0x108000..0x10FFFF with the CCP work area 0x10F800..0x10FFEE (DPP2 0xB808..0xBF23).

## 6. Library routines 0x13E65A-0x13E764 and 0x13ECD0-0x13F660
Register convention: args r12, r13, r14, r15 (32-bit values in r4:r5 or r12:r13 / r10:r11), result r4 (r5 high).
MDH = 0xFE0C, MDL = 0xFE0E; 0xFF1E/0xFF1C = constant 0xFFFF/0x0000. Byte-identical to E2 (E2 0x13E09E..0x13E9E8)
except the two insertions marked "new".

| addr | name | semantics |
|---|---|---|
| 0x13ED60 | `os_far_call` | `push r5; push r4; rets` → jumps to r5:r4; the callee's `rets` returns to the caller of 0x13ED60 |
| 0x13ED66 | `lib_read_far_u32` | r11:r10 = *(u32 far *)(r5:r4) |
| 0x13ED50 | `lib_memcpy_w` | copy r14 words from r13 to r12 |
| 0x13ECD0 | `lib_memcpy_b` | copy r14 bytes from r13 to r12, returns r12 |
| 0x13ED74 | `lib_mul32` | r5:r4 · r11:r10 (low 32 bits) |
| 0x13ED94 | `lib_div_s32` | signed 32/32 divide |
| 0x13EDFA | `lib_div_u32` | unsigned 32/32 divide (fast path for a 16-bit divisor, else 0x13EE14) |
| 0x13EE14 | `lib_div_u32_long` | 32/32 by normalisation |
| 0x13EE6C | `lib_mod_s32` | signed 32-bit remainder |
| 0x13EF24 | `lib_mod_u32` | unsigned 32-bit remainder |
| 0x13ECF4 | `lib_rand` | LCG: seed 0xF7B8 = seed·0x41C64E6D + 0x3039, returns (seed >> 16) mod 0x8000 |
| 0x13ED42 | `lib_srand` | seed 0xF7B8 = r12 |
| 0x13EFA4 | `lib_axis_search_u8_x` | byte axis search (X): index 0xF687, fraction 0xF7AE/0xF7B0, flag FD4C.13 = clamped |
| 0x13EFF4 | `lib_axis_search_u8_y` | byte axis search (Y): index 0xF686, size 0xF688, fraction 0xF7AA/0xF7AC, FD4C.14 |
| 0x13F048 | `lib_axis_search_u16_x` | word axis search (X) |
| 0x13F1A8 | `lib_axis_search_u8_noint` | byte axis search, index only (X) |
| 0x13F1CE | `lib_axis_search_u8_noint_y` | **new in E3**: index-only search for the Y axis (0xF686/0xF688); caller 0x12F990 (new E3 module) |
| 0x13F096 / 0x13F0B2 | `lib_interp1d_u8` / `lib_interp1d_u16` | 1-D byte / word table interpolation |
| 0x13F0CC / 0x13F11A | `lib_interp2d_u8` / `lib_interp2d_u16` | 2-D byte / word map, bilinear |
| 0x13F164 / 0x13F186 | `lib_interp_x` / `lib_interp_y` | a + (b−a)·0xF7AE/0xF7B0, a + (b−a)·0xF7AA/0xF7AC |
| 0x13F1F8 | `lib_table_u16_at_index` | word at the searched index |
| 0x13E65A / 0x13E69A | `lib_interp1d_u8_equidistant` / `lib_interp2d_u8_equidistant` | equidistant-axis byte table / map |
| 0x13E746 / 0x13E764 | `lib_axis_save_x` / `lib_axis_restore_x` | save/restore the X search state |
| 0x13F204 | `lib_add_s16_sat` | signed saturating add |
| 0x13F22E | `lib_add_s16_sat_pos` | add, clamp to 0x7FFF |
| 0x13F23E | `lib_add_u8_s8_sat` | u8 + s8 clamped 0..255 |
| 0x13F25E | `lib_add_u8_sat` | u8 + u8 clamped to 255 |
| 0x13F26C | `lib_add_u16_s16_sat` | u16 + s16 clamped 0..0xFFFF |
| 0x13F290 | `lib_add_u16_sat` | u16 + u16 clamped |
| 0x13F2A0 | `lib_add_s32_sat` | s32 + s32 saturating |
| 0x13F2C2 | `lib_sub_s8_offset_sat` | (a+0x80)−b with clamp |
| 0x13F2E4 | `lib_sub_u8_to_s8_sat` | u8 − u8 → s8 saturating |
| 0x13F314 | `lib_sub_offset16_sat` | 0x8000 + a − b saturating |
| 0x13F32E | `lib_sub_u16_to_s16_sat` | u16 − u16 → s16 saturating |
| 0x13F34C / 0x13F384 | `lib_absdiff_u8` / `lib_absdiff_u16` | \|a−b\| |
| 0x13F36C / 0x13F394 | `lib_sub_u8_floor0` / `lib_sub_u16_floor0` | max(a−b, 0) |
| 0x13F3A2 | `lib_sub_s16_sat` | signed saturating subtract |
| 0x13F3C0 | `lib_mul_s16_u16_sat` | s16 · u16 → s16 saturating |
| 0x13F410 | `lib_mul_s16_u16_hi` | (s16 · u16) >> 16 |
| 0x13F42A | `lib_mul_u16_q8_sat` | (a·b) >> 8, clamp 0x7FFF |
| 0x13F452 | `lib_mul_u8_q8` | (a·b) >> 8 bytes |
| 0x13F468 | `lib_mul_u8_q7_sat` | (a·b) >> 7, clamp 255 |
| 0x13F48E | `lib_mul_u16_hi` | (a·b) >> 16 |
| 0x13F496 | `lib_mul_u16_q8_sat_b` | **new in E3**: (a·b) >> 8 clamped 0xFFFF without the divide unit; caller 0x12F828 (new E3 module) |
| 0x13F4B2 | `lib_mul_u16_q12_sat` | (a·b)/4096 saturating |
| 0x13F4C6 | `lib_mul_u16_q15_sat` | (a·b) >> 15 saturating |
| 0x13F4EE | `lib_mul_u16_q8_sat16` | (a·b)/256 saturating |
| 0x13F502 | `lib_mul_u32_u16_sat` | u32 · u16 → u32 saturating |
| 0x13F526 | `lib_mul_u16_q14_sat` | (a·b) >> 14 saturating |
| 0x13F54E | `lib_mul_s16_q14_sat` | (s·u)/0x4000 saturating |
| 0x13F590 | `lib_div_u16_q8` | ((a<<16)/b) >> 8 saturating |
| 0x13F5A8 | `lib_div_u32_u16_sat` | (r13:r12)/r14 saturating |
| 0x13F5C0 | `lib_muldiv_u16_sat` | a·b/c saturating |
| 0x13F5D2 / 0x13F5E6 / 0x13F602 | `lib_clamp_s16` / `lib_clamp_u8` / `lib_clamp_u16` | clamp(x, lo r13, hi r14) |
| 0x13F616 | `lib_lerp_u16` | a + (b−a)·f >> 16 |
| 0x13F630 | `lib_limit_u8` | min(x, 255) |
| 0x13F642 | `lib_shr_u32_sat16` | (r13:r12) >> n, clamp 0xFFFF |
| 0x13F660 | `lib_shl3_s16_sat` | x·8 clamped to ±0x8000 |
| 0x13F3BE, 0x13F428, 0x13F4B0, 0x13F58E, 0x13F640 | `lib_ret_stub*` | lone `rets` fillers (0x13F4B0 new) |
| 0x13EA72 / 0x13EA8A | `nv_write_u8_cs` / `nv_write_u16_cs` | *p = v, checksum 0xE780 adjusted |
| 0x13EAB2 / 0x13EAFE | `lib_store_triple_w` / `lib_store_triple_b` | store v, v+1, v+2 |
| 0x13EACE / 0x13EB1E | `lib_check_triple_w` / `lib_check_triple_b` | check such a triple (PSW.USR0 = error) |
| 0x13EAC2 / 0x13EB10 | `lib_store_pair_6393` / `lib_store_pair_93_b` | store v and v − 0x6393 (word) / v + 0x6D (byte) |
| 0x13EAEA / 0x13EB3A | `lib_check_pair_6393` / `lib_check_pair_93_b` | check such a pair (PSW.USR0 = 1 if bad) |

## Open questions
* FD56.2 / board variant B: whether a production unit ever has RP0H bits 1-2 = 0 (needs RP0H or a board check).
  With FD56.2 clear the CAN2/CCP stack, the calibration-RAM copy and task FDAA.14's work never start, but the CAN2
  driver code is still present (task FDAA.15 only runs when the CAN2 ISR or driver activates it).
* XP3 continuation states: covered by `fn_docs/b07.md` (0x114CEE, 0x114DB0, 0x114DF6, 0x114E20).
* Queue A / job 4 reachable only through a pointer not found (both dead, `q_os_rest.md` §5).

## E3 vs E2

| what | E3 | E2 | effect | conf |
|---|---|---|---|---|
| Second task priority group | pending/enable/overrun 0xFDAA/0xFDAC/0xFDAE; dispatch 0x118472-0x1184AC; task table 0x1106A6 grew to 32 entries | 16 tasks, 0x1106A6-0x1106E5 | two new tasks below all E2 tasks, above the job queues | high |
| Task FDAA.15 | 0x11BDB4 `can2_task` | — | services the CAN2 driver events | high |
| Task FDAA.14 | 0x120ED2 `ccp_task` (activated by 0x11CAA4) | — | CCP command / DAQ processing | high |
| Enable mask of group 2 | `mov 0xFDAC,#0xFFFF` in `os_init_alarms` 0x118216 | — | group 2 enabled at init | high |
| OS tables after the task table | alarms 0x110726/0x11072C/0x11073E/0x110748, jobs 0x11074E, masks 0x11078E | 0x1106E6/0x1106EC/0x1106FE/0x110708, 0x11070E, 0x11074E | relocation (+0x40) | high |
| OS flag bits | tick FD54.13, queue overflow FD54.14/.15/FD56.0, init FD56.1, variant FD56.2, armed FD56.3, FD56.4 | FD5A.8..FD5A.15 | relocation | high |
| Variant probe | 0x118756 sets FD56.2 from RP0H bits 1-2 = 0, ADDRSEL2 = 0x1083, RAM test 0x10FFF0/0x10FFFE | FD5A.13 = (flash 0x10FFFE ≠ 0xFFFF), never read | calibration-RAM board support; many FD56.2-gated paths | high (code), med (meaning) |
| FD56.2 init block | 0x11CD30, 0x11CD7A, 0x11CD0A, 0x11BDA6 at start; `ccp_net_cmd(0)` 0x11C6AA at end | — | CS2 calibration RAM filled from flash, CCP/CAN2 started (variant B only) | high |
| P3.15 | starts high in `hw_init_ports`; init_main / 0x118650 clear it unless FD56.2 | always low | alternative SSC chip select on variant B | high |
| Injection-prime software interrupt | XP3 (vector 0x43, XP3IC 0xF19E), request in CC26 ISR | XP1 (0x41) | XP1 freed for CAN2 | high |
| XP1 vector | 0x11D262 `isr_xp1_can2` (CAN2 module 0xEE00, 500 kbit/s by BTR 0x4900 at 16 MHz) | injection prime | new CAN2 node (CCP) | high (wiring), med (bit rate) |
| CC26 tick init | 0x12FFDE | 0x13DCEA | moved, identical | high |
| CC7 capture init | 0x13E97A | 0x13DD40 | moved | high |
| Vector 0 target | 0x11FFFE | 0x13DE3E | moved `reti` | high |
| Fatal trap handlers | 0x11D214/0x11D22E/0x11D248 | 0x11BCCA/0x11BCE4/0x11BCFE | moved, identical | high |
| Trap 0x65 guard words | 0x11DFFC, 0x13FFFC | 0x11FFFC, 0x13FFFC | follows the end of the code area in segment 0x11 | med |
| Register banks | crank 0xFA30, injection 0xFA5A, coils/trap 7F 0xFA76, CC26 0xFAA8, CC22 0xFAFC, CAN2 0xFB2E | 0xFA14, 0xFA3E, 0xFA5A, 0xFA8C, 0xFAE0, — | relocation (+0x1C) | high |
| `os_power_off` | 0x13E99C | 0x13DD62 | moved | high |
| Boot reset self-test | variant A/B bus set-up, RAM limits as immediates, extra 0xC000..0xD7FE RAM test and 0xEE00..0xEEFF lane test (FCA8 bit 10) | reads 0x110410/0x110414 | header words unused; FCAA not written | high |
| ADC result block | 0xF996..0xF9B4 (ch n at 0xF9B4 − 2n) | 0xF97A..0xF998 | relocation | high |
| Library | +`lib_axis_search_u8_noint_y` 0x13F1CE, +`lib_mul_u16_q8_sat_b` 0x13F496 | — | helpers for the new knock/octane adaptation code (0x12F828, 0x12F990) | high |
| Measurement capture in tasks 15/13/9/1 | CCP DAQ triggers 0x120F8E / 0x120FAA / 0x120EE8 / 0x120FBE (FD56.2 only) | `diag_capture_180deg` / `diag_capture_4ms` (dormant) | CCP DAQ rasters on variant B | med |
| Task 14 extra callee | `knk_oct_adapt_publish` 0x12F7A4 | — | publishes the new knock/octane adaptation factor (0xF78E) every knock window | high (call), med (purpose) |
| CAN1 PCIR | `can_init_2` writes 0xEF02 = 0 when FD56.2 | — | CAN1 pin assignment forced on variant B | high (code), med (meaning) |
| Power-down additions | `pwr_state_machine` calls 0x11EFA0 and `calram_store_at_powerdown` 0x11CDCC when FD56.2 | — | CCP STORE/RESUME saved to flash at shutdown (variant B) | high |

## Corrections to the E2 document

| E2 statement | correction | conf |
|---|---|---|
| Boot export +0x206 → "0x2D78 (background K-line/flash service)"; `q_os_rest` called it the TP state machine | the pointer is **0x2810 `cks_bg_verify_step`**, the background flash CRC checker (one byte per idle call; inert until fc78 starts a check). Same in E2 | high |
| +0x222 → 0x3230 "decrements comm timer 0xFCA6" | 0x3230 `kwp_sa_delay_tick`: 0xFCA6 is the security-access delay (1250 × 8 ms = 10 s) | med |
| +0x20A → "0x2BBA", +0x212 → "0x1D52", +0x21A → "0x1CBA" (as ported) | boot addresses do not move: 0x269C, 0x1E0C, 0x1D78 | high |
| Mask table "0x7FFF, 0xBFC5, …" | 0x7FFF, 0xBFFF, 0xDFFF, … 0xFFFE (single-bit clear masks) | high |
| `init_main` "FD5A.13 = (flash 0x10FFFE ≠ 0xFFFF)" described as a feature flag | in E2 the flag is written and never read | high |
| Fatal traps: "trap 0x65" listed without users | trap 0x65 is only raised by the end-of-code guard words (E2 0x11FFFC, 0x13FFFC) | med |
| Library: 0x13E83A `lib_mul_u16_q12_sat` and 0x13E84E `lib_mul_u16_q15_sat` | correct in E2; the port map paired them with the wrong E3 addresses (correct E3: 0x13F4B2 / 0x13F4C6) | high |
