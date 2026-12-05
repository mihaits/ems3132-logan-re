# OS / scheduler / startup (EMS3132 S110140011A E2)

Static analysis only. Clock: **fCPU = 16 MHz**. Evidence: the K-line baud register S0BG = 0x2F gives 16e6/(32·48) = 10417 Bd
(KWP2000 uses 10400 Bd). With T1I = T8I = 3 the CAPCOM timers count at 16 MHz/64 = **4 µs per tick** (high confidence).

## 1. Boot → application handover

| item | value |
|---|---|
| Reset | 0x0019F4 (boot block) runs the register/RAM tests. The result is written to **0xFCA8/0xFCAA** (`boot_reset_status`): bit0 = watchdog reset (WDTCON.WDTR), bit1 = internal RAM test failed, bit2 = external RAM test failed, bit4 = byte test failed. The RAM test skips the preserved areas above [0x110410] = 0xE77E (ext) and [0x110414] = 0xFDF8 (int) |
| 0x110400.. | application trap stubs: `JMPS 0x110400` (endless loop, so the watchdog resets the CPU), JMPS 0x114E3E / 0x1159DE / 0x115B18 |
| 0x110416 | far-pointer table that the boot block reads: [0] **0x118576 application init**, [1] 0x1228C8, [2] 0x1228D2, [3] 0x124342, [4] 0x124320, [5] 0x124404, [6] 0x12A5C2, [7] 0x124476, [8] 0x13DE38 (`rets`), … These are diagnostic/KWP call-backs that the boot K-line loop calls (kwp subsystem) |
| 0x110472 | second boot→application call-back table (18 entries), called from boot code 0x0400-0x0466 when FD06.4 is clear: 0x122812, 0x122868, 0x1228B0, 0x122988, 0x12298A, **0x118624 (outputs to safe state before reprogramming)**, 0x1228F2, 0x13DE38 … (kwp) |
| 0x000202 (page 0) | boot-block service table that the **application** calls through `extp #0` and `FUN_13e12e`: +0x206 → 0x2810 (background K-line/flash service, called from the idle loop), +0x20A → 0x269C and +0x20E → 0x24CC (protected flash/EEPROM-emulation write services, unlocked by the magic bytes 0xFCD0..3 = 'S'/'e', 0xAC/0x96, 0xF0, 0x5A), +0x212 → 0x1E0C (K-line protocol processing = body of task bit 11), +0x216 → 0x1DF2 (4 ms K-line housekeeping), +0x21A → 0x1D78 (ASC0/K-line init), +0x21E → 0x1DA6 (K-line re-init), +0x222 → 0x3230 (8 ms: decrements comm timer 0xFCA6) |
| app vector table | 0x110210 + 4n: JMPS stubs. Vector 0 → 0x13DE3E (`reti`). Unused vectors jump to themselves (watchdog reset) |

## 2. Application init 0x118576 (`init_main`)

Called once from the boot block. The calls are in this order:

| addr | name | what it does (SFRs) | conf |
|---|---|---|---|
| — | | `bset FD5A.12` (init in progress; cleared on the first call of 0x13DC1E) | |
| 0x118058 | `hw_init_capcom_timers` | stops T1/T8 (T01CON/T78CON high byte), T1 = 0 and T8 = 0, T1IC = 0x74, T8IC = 0x75 (ILVL 13, overflow ISRs 0x1163B0/0x1163B6 extend the timers in 0xF8D4/0xF8D6), then starts T1 and T8 with TxI = 3 (4 µs, free-running, synchronous). **T1 (0xFE52) is the system µs time base** | high |
| 0x13DCEA | `hw_init_os_tick_cc26` | CC26IC = 0x5B (ILVL 6), CCM6.CC26 = 0xD (compare mode 1, timer T8), CC26 = T1 + 250 → **1 ms system interrupt** | high |
| 0x11795E | `hw_init_adc_pec` | PEC0: SRCP0 = ADDAT (0xFEA0), DSTP0 = 0xF97A, PECC0 = 0x2FF (word, increment destination, count 255); ADCIC = 0x78 (ILVL 14/GLVL 0, PEC channel 0); ADEIC = 0x67; ADCON = 0x2AF (auto-scan single, channels 15→0, ADWR, start). Result: **channel n lands in 0xF998 − 2n** (ch15 at 0xF97A … ch0 at 0xF998), with the channel number in bits 12-15 (code masks with 0x3FF). Note: CONTEXT.md assumed 0xF980 + 2n. That is not correct | high |
| 0x11803A | `hw_init_ssc` | SSCTIC = 0x26, SSCRIC = 0x65, SSCEIC = 0x64, SSCCON = 0x4610 (master, MSB first, not yet enabled); P3.13 (SCLK) and P3.9 (MTSR) set as outputs | high |
| 0x118CD4 | `hw_init_ssc_cs` | P6.5 (chip select) output high, push-pull; latches P6 in 0xF6F5; if FD5C.14 is clear, sets SSCTIC IR+IE to start the SPI transfer chain | med |
| — | | `bset PSW.IEN` (**interrupts enabled from here**) | |
| 0x117FE6 | `hw_init_ports` | P3/P4/P6/P7/P8 data, direction and open-drain set up (atomic), 0xFDB0 = 0; output image 0xFDB4 = 0x0800 is sent to the SPI low-side driver through 0x117C98 (`hw_spi_out_build`: fills the command bytes 0xF740..0xF747) | med |
| 0x117FC0 | `init_wait_supply` | waits (with `srvwdt`) up to 37500 T1 ticks = 150 ms until A/D 0xF988 (channel 8) ≥ 0xD5. Most likely a battery/supply voltage threshold | med |
| 0x117EB0 | `hw_outputs_off_cc11_14` | CC11..CC14 (P2.11-14) driven high, CCx = 0xFFF, interrupts off and modes 0. These are probably the 4 injector outputs, switched off. CC25 = 0xFFF, CCM6.CC25 = 5, CC25IC = 0x1A + IE; XP1IC = 0x0A, XP2IC = 0x0B (software interrupts, ILVL 2); 0xF761 = 120 | med |
| 0x11A11C | `can_init` | clears the CAN driver state (0xF6CB[10], 0xF81A, 0xF7BA..). XP0 (vector 0x40) is the on-chip CAN (registers 0xEF00/0xEF02, message objects 0xEF10 + 16n) | med |
| 0x117DD0 | `init_supply_debounce` | 0xF754 = 32, clears FD62.5 | low |
| 0x117E9A | `init_adc_minmax` | 0xF958 = 0xF95A = 0x3FF | low |
| 0x117980 | `os_stub` | empty | high |
| 0x13DD02 | `hw_init_cc27_sampler` | CC27IC = 0x55, CCM6.CC27 = 0xD, CC27 = T1 + 0x401 (4.1 ms), P2.10 set as input | high |
| 0x117F58 | `io_debounce_p2_inputs` | samples P2 bits 3, 5, 7, 8, 9 (mask 0x3A8, inverted 0x180) twice, 40 µs apart, and stores them in 0xFDB6. Also called every 4 ms | med |
| 0x118C04 | `init_probe_cc15_input` | CC15 (P2.15) capture on rising edge. Waits up to 6 ms per edge (T1). If two consecutive periods are ≥ 2 ms, it sets FD06.10 (counted in 0xE64D by 0x128AE4) | low |
| — | | far call of boot service [0x21A] = 0x1D78 (K-line/ASC0 init) | |
| — | | FD5A.13 = (flash 0x10FFFE, cal 0x7FFE ≠ 0xFFFF) | med |
| 0x128AE4 | `init_engine_sw` | software init: 0x137CE8 `init_nvram_restore` (checks the RAM checksum and the EEPROM image with descriptors 0x111F4E/0x111F72, restores from emulated EEPROM, sets the error codes 0x39/0x3A/0x3B through 0x12A2DE), 0x120000 (clears flag bytes 0xFD6C-0xFD7B), 0x12C90C (init list of about 42 module init functions), 0x12C9D6 (second list of about 42 module resets), RAM-error DTC from FCA8 bits 1/2, 0x128BAA (power/ECU state machine, first step), **0x118250 `os_init_alarms`** | med |
| 0x13DFFE | `os_reset_reason_update` | see §5 | high |
| 0x117E4E(0x80) | `hw_ign_outputs_off` | calls 0x117D78 (P2.1/P2.2 = CC1/CC2 outputs low, CC8/CC9 interrupts off: probably the two ignition coil drivers) and decrements the counters 0xE63E/0xE640 (flags FD62.8/.9) | low |
| 0x118BB4 | `hw_init_cc0_output` | P2.0 = CC0 output low, CC0IC = 0x19 (IE off), CCM0.CC0 = 0 | med |
| — | | 0xF772 ← cal 0x025E | |
| 0x117A1E | `hw_init_crank_timers` | `trap #0x5F` (pre-loads the register bank 0xFA14), GPT1 T4 (count down, PEC1 on underflow copies CC15 → 0xF9F8), PEC6 (0xF9F6 → T4, triggered by CC15IC = 0x7E), GPT2 T5/CAPREL (T5CON = 0x9000, CRIC = 0x7F → PEC7 0xF9F8 → 0xF9EC), T6CON = 0x84/T6IC = 0x71, CC24 = 0x8001 (compare mode 1 on T7, CC24IC = 0x72), CC17 capture on both edges (CCM4, CC17IC = 0x6C), T0 = 0x8000 (T0IC = 5), **T7 = 0x8000 started (tooth counter)**. This is the crank/cam front end (crank subsystem) | med |
| 0x1191FA | `hw_init_cc6_capture` | P2.6 input, CCM1.CC6 = 9 (capture on rising edge, T1), CC6IC = 0x54 (ISR 0x11686A) | high |
| 0x13DD40 | `hw_init_cc7_capture` | P2.7 input, CCM1.CC7 = 0xA (capture on falling edge, T1), CC7IC = 0x4F (ISR 0x11778C); clears 0xF898/0xF89A | high |
| 0x118B4C | `hw_init_pwm0` | P7.0 output, PT0 = 0xFFFF, PP0 = 0, PWMCON0 \|= 0x11, PWMCON1 \|= 1, PWMIC = 0xCE. Also called again by 0x13DC1E | med |
| 0x118B82 | `hw_init_cc28_output` | P7.4 (CC28IO) output, CCM7.CC28 = 0xE (compare mode 2, T8), CC28 = T8 + 250, CC28IC = 4 + IE (ISR 0x1163BC) | med |
| 0x118778 | `hw_init_spi_inputs` | 0x118B0C (clears the SPI diagnostic state 0xF8DA..0xF8EC and sends 0xFDB4 through 0x117B32), 0xF752 = 33, `trap #0x60` (0x116D42: CC22 sequencer bank 0xFAE0) | low |
| 0x118E06 | `init_vbat_params` | copies cal 0x2F6E..0x2F8E to 0xF87C..0xF888, 0xF87A = A/D 0xF99A·64 (filtered supply voltage), `trap #0x48` (0x11692A: CC19 register bank) | low |
| 0x118284 | `os_init_prescalers` | 0xF706 = 2, 0xF707 = 33, 0xF708 = 250 | high |
| — | | `bset FD5A.14` (the CC26 ISR then (re)arms the crank CAPCOM channels and runs T0/T1/T7/T8 every 1 ms), `bclr FD5A.8`, waits for the first tick, then **0x11845E** | high |

## 3. Scheduler

### 3.1 Time base
* **CC26 compare ISR 0x11614C** (vector 0x3A, own register bank 0xFA8C, ILVL 6): `CC26 += 250` → **every 1.000 ms**.
  In each call it does the following:
  - if FD5A.14 is set, re-arms CC24IC/CCM6.CC24 (unless FDCA.7 is set), CC19IC/CCM4.CC19, T1IC/T8IC, and the T0/T1/T7/T8 run bits;
  - runs the K-line byte timing (0xFC68, 45 ms inter-byte, writes S0TBUF);
  - divider 0xF720 (0..3): **every 4th call sets FD5A.8 = OS tick (4 ms)**;
  - divider RL2 (bank register): every 4 ms triggers the XP1 software interrupt (0x114CEA, unless 0xF721 = 0x0F, 0xE5D0 = 0x0F or 0xF6F6 = 0xA5);
  - samples ADC ch 0xF97E and 0xF988, sums them over 4 calls (0xF9B0/0xF9AE → 0xF99C/0xF99A = 4 ms averages), keeps supply-voltage threshold counters (0xD5/0x163) in 0xF8F6..0xF904;
  - `trap #0x7F` → 0x115B18 (1 ms software routine, bank 0xFA5A);
  - divider RH2 (0..9): **every 10 ms activates task bit 8**;
  - restarts the ADC auto scan (DSTP0 = 0xF97A, ADCON = 0x2AF, timestamp 0xF9A0) unless an injected conversion is pending (FD68.3 → FD68.2).
* T1/T8 overflow ISRs 0x1163B0/0x1163B6 count the overflows in 0xF8D4/0xF8D6.

### 3.2 Task activation model (OSEK-like, basic tasks, 16 priority bits)
* `FD00` = **pending mask**, `FD02` = **enable mask** (set to 0xFFFF by 0x118250; bit 12 is toggled by 0x13992A; boot sets bit 11), `FD04` = **overrun mask** (bit set when a task is activated again while still pending).
* Activation idiom (used everywhere, also in ISRs): `bor FD04.n, FD00.n ; bmov FD00.n, FD02.n`.
* Idle/dispatch loop 0x11845E/0x11846E (`os_scheduler_loop`):
  1. If FD5A.8 (tick) is set → clear it → **0x11829C `os_tick`**.
  2. While FD00 ≠ 0: `prior` (count leading zeros) → index i (bit 15 = i 0 = highest priority) → `FD00 &= [0x11074E + 2i]` (mask table 0x7FFF, 0xBFFF, … 0xFFFE) → far call of `[0x1106A6 + 4i]`. The tick is checked again after each task. Tasks are run-to-completion with no preemption between tasks; only ISRs preempt.
  3. If no task is pending, run **one job** from the job queues in the order A > B > C (job id → far call of `[0x11070E + 4·id]`), then go back to 1.
  4. When all queues are empty: 0x118282 (empty hook), then the boot background service [0x206] = **0x2810**.
* **Long tasks are split into phases** (RAM phase variables 0xE500/0xE502/0xE504/0xE506/0xE508). A task runs one phase, increments its phase variable and re-activates its own bit. Higher-priority tasks can run between the phases. **All phases run once per activation**. This is cooperative time slicing, not a round robin across activations. The last phase resets the phase variable to 0.

### 3.3 Tick 0x11829C / 0x1182A8 (`os_tick`), every 4 ms
1. 0x11807E `os_tick_wdt`: **WDTCON = 0xF101 (WDTIN = 1 → fCPU/128, reload 0xF1 → timeout (0x10000−0xF100)·8 µs = 30.7 ms), `srvwdt`**, then activates **task bit 9**. This is the only regular watchdog service in the application. If the tick stops, the WDT resets the CPU after about 31 ms.
2. Level 0 alarms: counters 0xF6FD+i, table 0x1106E6 (n = byte 0x1106EA = 1): 0xF6FD → **0x118090** (activates bit 1 and enables FD02.1, reload 25 → **100 ms**, first after 13 ticks).
   (0x1106E6 is also entry 16 of the task table. The dispatcher never reaches entry 16, so 0x118090 is only an alarm call-back.)
3. Prescaler 0xF706 (reload 2 → 8 ms): 0x1180A2 activates **bit 7**; level 1 alarms decremented every 8 ms, counters 0xF6FE..0xF701, table **0x1106EC** (count byte [0x1106FC] = 4; entry 3 is a NULL pointer and its counter 0xF701 is never loaded, so it never fires):
   - 0x1180AC (reload 2) → **bit 6, 16 ms**
   - 0x1180BC (reload 4) → **bits 5 + 4, 32 ms** + posts **job 0** to queue B
   - 0x1180FE (reload 8) → **bit 3, 64 ms** + posts **job 1** to queue B
4. Prescaler 0xF707 (reload 32 → 128 ms): 0x118138 posts **job 2** (B); level 2 alarms (decremented every 128 ms), counters 0xF702/0xF703, table 0x1106FE (n = [0x110706] = 2):
   - 0x118164 (reload 2) → **job 3** (B) + **job 5** (C), every 256 ms
   - 0x1181C0 (reload 4) → **job 6** (C), every 512 ms
5. Prescaler 0xF708 (reload 250 → 1 s): 0x1181F2 posts **job 7** (C); level 3 alarm, counter 0xF704, table 0x110708 (n = [0x11070C] = 1):
   - 0x11821E (reload 4) → **job 8** (C), every 4 s

Initial alarm phases (0x118250, spread the load): F6FD = 13, F6FE = 2, F6FF = 3, F700 = 5, F702 = 2, F703 = 3, F704 = 3.
All reload values are **constants in code** (not calibration).

### 3.4 Job queues
| queue | read/write index | buffer | size | overflow flag | post function |
|---|---|---|---|---|---|
| A (highest) | 0xF709 / 0xF70A | 0xF70F | 1 (the index is forced to 0) | FD5A.9 | 0x1183DA (no static caller) |
| B | 0xF70B / 0xF70C | 0xF710[8] | 8 (mod 8) | FD5A.10 | 0x118406 (alarms inline the same code) |
| C | 0xF70D / 0xF70E | 0xF718[8] | 8 | FD5A.11 | 0x118432 |

On overflow the oldest entry is dropped (the read index is advanced) and the flag is set. Job table 0x11070E (16 entries): 0 0x138992, 1 0x1389C6, 2 0x1389E6, 3 0x138A2A, 4 0x121610, 5 0x138A34, 6 0x138A42, 7 0x138A64, 8 0x138AA0, 9-15 0x138AAC (dummy).
Job 4 (0x121610, adaptive table learning with checksummed NV writes) is not posted by any code found: queue A and job 4 are probably unused (low).

### 3.5 Task and job table (fCPU = 16 MHz)

| prio bit | task fn | trigger | top-level calls |
|---|---|---|---|
| 15 | 0x13866A (2 phases, 0xE500) | **crank event, every 180° crank (each TDC)**: tooth handler 0x1136E8 at teeth 15/45/75/105 | ph0: 129A02 132042 12A546 131E9E 136CE0 138B78 1280FA 128452 1273F6 13C15E; ph1: 12C4EC 12949A 12B8B4 1250A6 13A82C 139526 13992A 12B340 1304AE 13AD2A 1322E8 1377EE 13B476 131940 12FCEC 12BF38, 13C6A0 if cal 0x338.1 = 0 |
| 14 | 0x138706 | CC0 compare ISR 0x1164EC (P2.0 output event) | 12E90C |
| 13 | 0x13870C | **every 180° crank**: tooth handler 0x113AE6 at teeth 20/50/80/110 (reads CAPREL) | 134316 1282AE 127132 127876 127C50 135C52, 13C6A0 if cal 0x338.1 |
| 12 | 0x139B56 | **every 180° crank**: 0x113A6E (teeth 26/86) and 0x113E02 (teeth 56/116). Enabled/disabled through FD02.12 by 0x13992A | cylinder select by 0xF777 → 0xE242..0xE245, 1395EC, 12E894 (per-cylinder processing, probably knock) |
| 11 | 0x11BC96 | boot-block ASC0 (K-line) RX/TX ISRs 0x3406/0x35AA | boot service [0x212] = 0x1E0C (KWP2000 protocol) |
| 10 | 0x138732 | CC27 ISR 0x116D18: CC27 += 0x401 (4.1 ms), shifts P2.10 into a byte; after 8 samples (32.8 ms) stores 0xF89C | 121BA4 |
| 9 | 0x138780 (3 phases, 0xE502) | **tick, 4 ms** | ph0: 13DC66 (hook: boot [0x216], 117F58 P2 debounce, 118724 SPI output refresh + trap 0x62, 118EC8 supply-voltage params), 128BAA (power/ECU state machine), 1296FC, 128EE8, 13B95C (A/C), 12ACA4; ph1: 13B64A 1378A2 12B43E 138BAE, 13D9EC if cal 0x33F.4; ph2: 128658 1315AC 134156 13C6E8 |
| 8 | 0x1388C2 | **10 ms** (CC26 ISR, RH2 divider) | 11B7D4, 13D0E4 (large engine state machine: 0xE5D0) |
| 7 | 0x138802 (4 phases, 0xE504) | **8 ms** (prescaler 0xF706) | ph0: 138ED4, 13DC7C (boot [0x222] + 11B6CE), 1270FA, 13B164, 131BB6; ph1: 12B6B2 129A26 13105C 13C328 13412C 1340F2 134096 1367DA 1333D2 1354F6 13573A 132D08 136AD2; ph2: 120DA0 1302E4 126916 1212C4 1353F6 12A844 12ACB4; ph3: 128F94 1397E4 1325BE |
| 6 | 0x1388CC (3 phases, 0xE506) | **16 ms** | ph0: 13DC96 (117DDC, 119034), 12C434, 13B84E, **126F76 (ignition advance)**, 128A38, 129D4A; ph1: 13A2B8 1200A8 133E1E 129418 13749E, 13C668 if cal 0x33F.4 = 0; ph2: 12DE7A 12CB7E 12BDF4 12AD30 126210 |
| 5 | 0x138956 | **32 ms** | 138E5E |
| 4 | 0x13895C | **32 ms** | 13DCA4 (11A09E, 11B76C), 13959A 131F74 130026 13AA00 135188 129150 12B24A 12D90C 13C03E 139226 12AA50 128DF8 |
| 3 | 0x1389B0 | **64 ms** | 13DCB2 (0xF772 ← cal 0x25E), 1263AA 13BA54 13C28E 12F9D8 |
| 2 | 0x11A12A | CAN: XP0 ISR 0x1177FC (CAN 0xEF00) and 0x11A832 | 11A832(0xF7EE) CAN message state machine |
| 1 | 0x1389D4 | **100 ms** (alarm 0xF6FD) | 12AB72 12AD5C 12B004 1363C0 |
| 0 | 0x138738 (3 phases, 0xE508) | end of the CC22 compare sequence (ISR 0x116E82 when the step pointer reaches 0x469E; the sequence is started by `trap #0x60`) | 1287A8 ×3 |
| job 0 | 0x138992 | 32 ms, queue B | 1324EC 12E084 13215E 139B3E 131526 1340C4 12AD82 |
| job 1 | 0x1389C6 | 64 ms, B | 13225A 13AF90 13B698 |
| job 2 | 0x1389E6 | 128 ms, B | 13DCC0(11B7A4) 138B18 136F84 13AE66 137A48 137CAE 138F5A 12E35A 13BC02 12A3E4 12B298 1219C0 1380DC(0) 1345F6 12FDEE 13B666 |
| job 3 | 0x138A2A | 256 ms, B | 138B36 125EE2 |
| job 5 | 0x138A34 | 256 ms, C | 13220C 12BA5A 13785C |
| job 6 | 0x138A42 | 512 ms, C | 13DCD0 (empty hook) 126948 12DB0C 1330BE 1305D0 12FBF8 12EEDA 138210 |
| job 7 | 0x138A64 | 1 s, C | 13DCD6 (decrements 0xF6D9) 12E72E 13B6CC 137F18 13B486 133FB0 1227A4 12B014 134A58 121A90 125B14 13D8CE |
| job 8 | 0x138AA0 | 4 s, C | 13DCE4 (empty hook) 12DC66 |
| job 4 | 0x121610 | not posted (see above) | adaptation cell learning (0xE080-0xE082, NV 0xE7E2..) |

Crank schedule (crank subsystem, listed here because it drives tasks 12, 13 and 15): CC24 ISR 0x113000 walks the table
**0x110504** of 6-byte entries {tooth (1..120, 60-2 wheel, 720°), handler A, handler B} (alternate table 0x110582 for the
other cam phase). Handler B 0x1136E8/0x113AE6/0x113A6E/0x113E02 are the task activations listed above.

### 3.6 Other software interrupts
* XP1 0x114CEA (vector 0x41, ILVL 2→7, triggered every 4 ms from the CC26 ISR): a continuation dispatcher, `jmpi [r12]` in bank 0xFA3E (default 0x110612). It shares bank 0xFA3E with XP2 0x114A0C and trap 0x7D. Probably the injection driver background (low).
* Register-bank "pre-load" traps: these do `scxt CP` to a bank and load its registers, so that a later ISR that uses the same bank starts with valid pointers. `trap 0x5F` → 0x1140C0 (bank 0xFA14, r8 = 0x44F8 crank table), `trap 0x60` → 0x116D42 (bank 0xFAE0, r0 = 0x464E, also arms CC22 = CCM5/CC22IC), `trap 0x48` → 0x11692A (bank 0xFAB6, copies 0xE786.., arms CC19), `trap 0x63` → 0x116812 (bank 0xFA9A, CC0 compare re-arm from 0xF8B6), `trap 0x62` → 0x116D60 (bank 0xFAE0, debounce counters 0xF8F0..0xF8F4 for SPI-driver status bits 0xF8E0 → 0xF8E2, reload 0x178).
* `trap 0x7D` → 0x114E3E: re-arms CC11..CC14 (compare mode 6 on T0, IE on, P2.11-14 high), clears 0xFDB8/0xFDC4/0xFDC8. Used when 0xF6F6 ≠ 0xA5 (injection outputs reset, med).
* `trap 0x7E` → 0x1159DE: CC1/CC2 ±60 ticks adjustment (FD64.1/.5), CC8IC = 0x68 / CC9IC = 0x69 re-arm (ignition coils, med).
* `trap 0x7F` → 0x115B18: 1 ms routine from CC26 (1164 bytes): A/D 0xF992, P2.1 (FD64.10-12), ignition dwell/supply-voltage logic (low).
* Vector 0x29 → 0x1140D2 is **not** a software trap. It is ADEINT, used for **ADC channel injection complete**: it stores ADDAT2 into the destination of descriptor [0xF9AC] and starts the next injection request from the bit mask 0xF99E (prior → descriptor table 0x110600, 4 bytes per entry {channel word, destination}). FD68.3 = injection busy (high).
* Vector 0x45 → 0x116CA4 = CC30 capture ISR (PECC4 = 4, period of CC30 into ring 0xF89E[8], 0xF8AE last period).

## 4. Watchdog
* Boot: WDTCON = 0xB601 (152 ms), 0x3301 (420 ms during flash work), 0x6D01 (301 ms), 0xFF00 (forced reset in 32 µs).
* Application: WDTCON = 0xF101 (**30.7 ms**) serviced in each 4 ms tick (0x11807E); `init_wait_supply` 0x117FC0 and `os_power_off` 0x13DD62 service it in their busy loops. 0x118698 (power-down outputs off) sets 0xD801 (82 ms).

## 5. Fatal errors and reset reason
* `trap 0x64` → **0x11BCCA**, `trap 0x65` → 0x11BCE4, `trap 0x66` → 0x11BCFE (`os_fatal_*`): writes 0xE7AC = address of a counter byte (0xE631 / 0xE62E / 0xE62F) and 0xE7AE = address − 0x6393 (complement-style check), then `srst` (software reset).
  - trap 0x64 is used for plausibility failures (0x1169B6.. checks in CC19 ISR, PSW.USR0 flag; 0x13DFDA/0x13DFE2 called by 0x138210).
  - trap 0x66 is used for an invalid state in a switch (0x113944, 0x1166F2).
* `os_reset_reason_update` 0x13DFFE at init: if the pair 0xE7AC/0xE7AE is valid (0x13DEB8: [a] == [b]+0x6393) and points into 0xE62E..0xE632, it increments that counter (saturating at 0xFF). Otherwise, if FCA8.0 (watchdog reset seen by the boot block) is set, or the "running" marker 0xE7B0/0xE7B2 is still valid (no orderly power-down), it increments **0xE630 = unexpected/WDT reset counter**. Then it clears 0xE7AC/0xE7AE and arms the marker 0xE7B0 = 0xE630 / 0xE7B2 = 0xE630 − 0x6393.
  The marker is cleared at a controlled shutdown (0x13DD62 `os_power_off`, 0x13DBB8 called by 0x13DBAC = `os_reset_clean`).
* Counters 0xE62E..0xE632 are cleared by 0x13E088 (diagnostic clear through 0x13DBF2) and 0x12275E (KWP).
* `os_power_off` 0x13DD62: disables interrupts, ADC ch 13 single conversions, clears the marker, releases P6.6 (**main relay**, med), waits (watchdog serviced) until the 8-sample average of the ADC < 0x8E, then `srst`. 0x13DD38 / 0x13DBAC = plain `srst` loops.
* RAM areas preserved over reset: 0xE780..0xE7FF (checksummed: 0xE780 = 0x539C − Σbytes 0xE7C0..0xE7FF; 0x13DF1C checks it, 0x13DF32 recomputes it, 0x13DE40/0x13DE58 = byte/word write with checksum update), 0xE61E..0xE77C and 0xFDD0..0xFDFF (NV image, cleared by 0x13DFB0/0x13DF5C/0x13DF86/0x13DF42).

## 6. Library routines 0x13D000-0x13FFFF
Register convention: args r12, r13, r14, r15 (32-bit values in r4:r5 or r12:r13 / r10:r11), result r4 (r5 high). MDH = 0xFE0C, MDL = 0xFE0E.

| addr | name | semantics |
|---|---|---|
| 0x13E12E | `os_far_call` | `push r5; push r4; rets` → jumps to r5:r4 (segment:offset); the callee's `rets` returns to the caller of 0x13E12E |
| 0x13E134 | `lib_read_far_u32` | r11:r10 = *(u32 far *)(r5:r4) |
| 0x13E11E | `lib_memcpy_w` | copy r14 words from r13 to r12 |
| 0x13E09E | `lib_memcpy_b` | copy r14 bytes from r13 to r12, returns r12 |
| 0x13E142 | `lib_mul32` | r5:r4 · r11:r10 (low 32 bits) |
| 0x13E162 | `lib_div_s32` | signed 32/32 divide (r5:r4 / r11:r10) |
| 0x13E1C8 | `lib_div_u32` | unsigned 32/32 divide (fast path for a 16-bit divisor, else 0x13E1E2) |
| 0x13E1E2 | `lib_div_u32_long` | 32/32 by normalisation (helper) |
| 0x13E23A | `lib_mod_s32` | signed 32-bit remainder |
| 0x13E2F2 | `lib_mod_u32` | unsigned 32-bit remainder |
| 0x13E0C2 | `lib_rand` | LCG: seed 0xF79C = seed·0x41C64E6D + 0x3039, returns (seed >> 16) mod 0x8000 |
| 0x13E110 | `lib_srand` | seed 0xF79C = r12 |
| 0x13E372 | `lib_axis_search_u8_x` | byte axis search (X): index 0xF687, offsets 0xF792/0xF794, flag FD52.8 = clamped |
| 0x13E3C2 | `lib_axis_search_u8_y` | byte axis search (Y): index 0xF686, size 0xF688, offsets 0xF78E/0xF790, FD52.9 |
| 0x13E416 | `lib_axis_search_u16_x` | word axis search (X) |
| 0x13E576 | `lib_axis_search_u8_noint` | byte axis search without interpolation fraction |
| 0x13E464 | `lib_interp1d_u8` | 1D byte table interpolation (uses the X search result) |
| 0x13E480 | `lib_interp1d_u16` | 1D word table interpolation |
| 0x13E49A | `lib_interp2d_u8` | 2D byte map bilinear |
| 0x13E4E8 | `lib_interp2d_u16` | 2D word map bilinear |
| 0x13E532 | `lib_interp_x` | a + (b−a)·0xF792/0xF794 |
| 0x13E554 | `lib_interp_y` | a + (b−a)·0xF78E/0xF790 |
| 0x13E59C | `lib_table_lookup_u16_noint` | word at the searched index |
| 0x13DA38 | `lib_interp1d_u8_equidistant` | 1D byte table with equidistant axis (step byte) |
| 0x13DA78 | `lib_interp2d_u8_equidistant` | 2D equidistant byte map |
| 0x13DB24 | `lib_axis_save_x` / 0x13DB42 `lib_axis_restore_x` | save/restore the X search state (0xF792/0xF794/0xF687/FD52.8) |
| 0x13E5A8 | `lib_add_s16_sat` | signed saturating add |
| 0x13E5D2 | `lib_add_s16_sat_pos` | add, clamp to 0x7FFF |
| 0x13E5E2 | `lib_add_u8_s8_sat` | u8 + s8 clamped 0..255 |
| 0x13E602 | `lib_add_u8_sat` | u8 + u8 clamped to 255 |
| 0x13E610 | `lib_add_u16_s16_sat` | u16 + s16 clamped 0..0xFFFF |
| 0x13E634 | `lib_add_u16_sat` | u16 + u16 clamped |
| 0x13E644 | `lib_add_s32_sat` | s32 + s32 saturating |
| 0x13E666 | `lib_sub_s8_offset_sat` | (a+0x80)−b with clamp (offset-0x80 bytes) |
| 0x13E688 | `lib_sub_u8_to_s8_sat` | u8 − u8 → s8 saturating |
| 0x13E6B8 | `lib_sub_offset16_sat` | 0x8000 + a − b saturating |
| 0x13E6D2 | `lib_sub_u16_to_s16_sat` | u16 − u16 → s16 saturating |
| 0x13E6F0 | `lib_absdiff_u8` | \|a−b\| bytes |
| 0x13E710 | `lib_sub_u8_floor0` | max(a−b, 0) bytes |
| 0x13E728 | `lib_absdiff_u16` | \|a−b\| words |
| 0x13E738 | `lib_sub_u16_floor0` | max(a−b, 0) words |
| 0x13E746 | `lib_sub_s16_sat` | signed saturating subtract |
| 0x13E764 | `lib_mul_s16_u16_sat` | s16 · u16 → s16 saturating |
| 0x13E7B4 | `lib_mul_s16_u16_hi` | (s16 · u16) >> 16 |
| 0x13E7CE | `lib_mul_u16_q8_sat` | (a·b) >> 8, clamp 0x7FFF |
| 0x13E7F6 | `lib_mul_u8_q8` | (a·b) >> 8 bytes |
| 0x13E80C | `lib_mul_u8_q7_sat` | (a·b) >> 7, clamp 255 |
| 0x13E832 | `lib_mul_u16_hi` | (a·b) >> 16 |
| 0x13E83A | `lib_mul_u16_q12_sat` | (a·b)/4096 saturating |
| 0x13E84E | `lib_mul_u16_q15_sat` | (a·b) >> 15 saturating |
| 0x13E876 | `lib_mul_u16_q8_sat16` | (a·b)/256 saturating |
| 0x13E88A | `lib_mul_u32_u16_sat` | u32 · u16 → u32 saturating |
| 0x13E8AE | `lib_mul_u16_q14_sat` | (a·b) >> 14 saturating |
| 0x13E8D6 | `lib_mul_s16_q14_sat` | (s·u)/0x4000 saturating |
| 0x13E918 | `lib_div_u16_q8` | ((a<<16)/b) >> 8 saturating |
| 0x13E930 | `lib_div_u32_u16_sat` | (r13:r12)/r14 saturating |
| 0x13E948 | `lib_muldiv_u16_sat` | a·b/c saturating |
| 0x13E95A | `lib_clamp_s16` | clamp(x, lo r13, hi r14) signed |
| 0x13E96E | `lib_clamp_u8` | clamp bytes |
| 0x13E98A | `lib_clamp_u16` | clamp unsigned words |
| 0x13E99E | `lib_lerp_u16` | a + (b−a)·f >> 16 |
| 0x13E9B8 | `lib_limit_u8` | min(x, 255) |
| 0x13E9CA | `lib_shr_u32_sat16` | (r13:r12) >> n, clamp to 0xFFFF |
| 0x13E9E8 | `lib_shl3_s16_sat` | x·8 clamped to ±0x8000 |
| 0x13DE40 | `nv_write_u8_cs` | *p = v, adjusts checksum 0xE780 |
| 0x13DE58 | `nv_write_u16_cs` | word version |
| 0x13DE80/0x13DECC | `lib_store_triple` | store v, v+1, v+2 (redundant copies, word/byte) |
| 0x13DE9C/0x13DEEC | `lib_check_triple` | check v, v+1, v+2 (PSW.USR0 = error) |
| 0x13DE90/0x13DEDE | `lib_store_pair_6393` | store v and v−0x6393 (word) / v−0x93 (byte) |
| 0x13DEB8/0x13DF08 | `lib_check_pair_6393` | check such a pair (PSW.USR0 = 1 if bad) |

## Open questions
* 0x2810 boot background service: exact job (K-line vs. flash emulation) → kwp/boot subsystem.
* XP1 continuation dispatcher (bank 0xFA3E): which state functions; owner subsystem.
* CC22 sequencer (trap 0x60, table 0x11064E..0x11069E) driving task bit 0. Probably a bit-banged peripheral (immobilizer/transponder? low).
* Whether queue A/job 4 is reachable (only through a pointer not found).
* 0x111F3E is **not** an OS alarm table: it is a far-pointer dispatch used by 0x136AD2 (8 ms task, phase 1), indexed by cal 0x33D bits: 0x111F3E = {0x13835A, 0x13835A}, 0x111F46 = {0x138464, 0x13856E}; 0x111F4E/0x111F72 are NV-RAM/EEPROM image descriptors (0xE61E/0x160, 0xFDD0/0x2A, 0xE780/0x20 …).
