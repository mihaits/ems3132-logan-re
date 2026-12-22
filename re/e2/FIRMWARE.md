# Siemens EMS3132 — Dacia Logan 1.6 8V (K7M), software S110140011A ("E2"), cal 8200488276

Complete reverse-engineering reference for the 256 KB flash image
`firmware/extracted/logan16_S110140011A_E2_full.bin`, the program code of the owner's car (byte for byte, with its own
calibration 8200483739: `../../projects/dumper_flasher/CAR_VS_E2.md`). Static analysis of this image, checked on the car
where §18 says so; nothing has been flashed. Consolidates the first pass,
the per-function docs (`re/e2/fn_docs/b00..b40.md`), the byte-gap decodes (`re/e2/gaps/g_*.md`), the subsystem docs (`re/e2/subsys/*.md`)
and the four deep-dives (`re/e2/questions/q_*.md`).

**Confidence tags:** **high** = the code shows it directly; **med** = consistent evidence from more than one place;
**low** = a reasoned guess. Where a later deep-dive overturned an earlier doc, this file gives the corrected value and
§17 lists the correction.

**Address conventions.** Functions and program data are CPU addresses `0x11xxxx..0x13xxxx` (file = addr − 0x100000);
boot code is `0x00xxxx` (file = addr). "cal 0xNNNN" = calibration offset (file 0x8000 + off, CPU 0x108000 + off,
16-bit operand 0x0000-0x3FFF via DPP0). RAM/SFRs are 16-bit (`0xE26C`, `0xFD6C.5` = bit 5 of word 0xFD6C).
Names are from `re/e2/names/merged.tsv`; addresses are authoritative.

**Scope.** Engine security access (seed/key, levels 1 and 2) is documented in §13.3 and implemented in
`../../projects/security_verifier/`. The immobilizer is documented in §12 and `subsys/immo_full.md` (purpose, inputs,
outputs, learn and relearn); no bypass is given.

### Document map

| Document | Contents |
| --- | --- |
| this file | everything below; the single entry point |
| [subsys/os.md](subsys/os.md), [questions/q_os_rest.md](questions/q_os_rest.md) | startup, scheduler, tasks/jobs, traps, watchdog, power-down, library routines |
| [subsys/crank_isr.md](subsys/crank_isr.md) | 60-2 decoding, sync state machine, every CAPCOM/timer ISR, angle→time scheme |
| [subsys/ignition.md](subsys/ignition.md) | advance chain, dwell, knock chip and knock control, final-advance code (patch analysis: `../projects/nitrous/`) |
| [subsys/fuel.md](subsys/fuel.md) | load/MAP, fuel equation, enrichments, wall film, cuts, lambda, purge |
| [subsys/sensors_idle_ac.md](subsys/sensors_idle_ac.md) | ADC chain and descriptors, idle stepper control, A/C and pin 18, fans, relays |
| [subsys/diag_comm_boot.md](subsys/diag_comm_boot.md) | boot loader, K-line driver, boot KWP, CRCs, DTC engine |
| [questions/q_kwp_app.md](questions/q_kwp_app.md) | application KWP2000 + OBD-II service map (logger basis) |
| [questions/q_io.md](questions/q_io.md), [questions/q_units.md](questions/q_units.md) | port pins / O2 / output driver / CAN; physical units |
| [subsys/nvm.md](subsys/nvm.md) | EEPROM emulation (immobilizer part: [subsys/nvm_immo.md](subsys/nvm_immo.md), §12) |
| [subsys/immo_full.md](subsys/immo_full.md) | immobilizer: frame decode, compare/learn/virgin, authorisation, blank-EEPROM relearn trace |
| [gaps/](gaps/) + [ledger/](ledger/) | decode of every byte the first pass left unexplained; byte ledger |
| [fn_docs/](fn_docs/) | all 1,589 functions: purpose, trigger, inputs, outputs, units |
| [NAMES.md](NAMES.md), [names/merged.tsv](names/merged.tsv) | symbols (1,581 functions, 1,132 calibration, 1,352 RAM) |
| [tables/TABLES.md](tables/TABLES.md) | all 266 lookup tables with axes and data (CSV per table in `tables/csv/`) |
| [CONTEXT.md](CONTEXT.md) | brief given to each analysis pass (some early guesses there are superseded, §17) |

---

## 1. Hardware

| Item | Value | Conf |
| --- | --- | --- |
| CPU | Infineon C167 family, **fCPU = 16 MHz** (ASC0 S0BG = 0x2F → 10417 Bd; RPM constant only closes with a 4 µs tick) | high |
| Flash | AM29F200, 256 KB, mapped 0x100000-0x13FFFF; segment 0 mirrors file 0x0000-0xBFFF | high |
| Time bases | T1 and T8 = fCPU/64 = **4 µs/count** (T01CON/T78CON high byte 0x43); T5 = 0.5 µs; CC26 1 ms OS interrupt | high |
| Crank | VR sensor, 60-2 wheel, **P2.15 = CC15 = T7IN** (also drives T0IN/CAPIN); counted as 120 positions per 720°, 1 position = 6° | high |
| Cam / phase | P8.1 = CC17 input present but not used (phase from stored stop position, cal 0x25F = 1) | med |
| Ignition | wasted spark, two coils: **coil A CC1/P2.1 (cyl 1+4)**, **coil B CC2/P2.2 (cyl 2+3)**; CC8/CC9 maximum-dwell guards; pin high = dwell, falling edge = spark | high |
| Injectors | sequential, **CC13/CC14/CC11/CC12 → P2.13/P2.14/P2.11/P2.12**, active low | high |
| Knock | one sensor into a TPIC8101/HIP9011-type chip on SSC (CS P6.3), window strobe P2.0/CC0, integrator read on ADC ch2 | med |
| Idle actuator | stepper motor (0..204 steps), phase byte sent over SSC, step ISR CC19 | high |
| Output driver | SPI smart low-side driver, 16-bit image 0xFDB4 (§9.2) | high |
| Immobilizer line | P2.10, sampled by CC27 every 4.1 ms (§12) | high |
| Vehicle speed | wired VSS on P2.6/CC6 (CAN speed path present but disabled) | med |
| Diagnostics | single K-line on ASC0 (P3.10 TxD0 / P3.11 RxD0) | high |
| CAN | on-chip CAN (0xEF00) initialised, 10 message objects configured, ≈250 kbit/s, periodic frames transmitted (§9.4); **not wired on the X90**: no CAN pin on the connector, every CAN option off in the car's calibration | high |
| Main relay | P6.6 hold output, released by `os_power_off` 0x13DD62 | med |

### 1.1 ADC channel map

PEC0 auto-scan every 1 ms, **channel n lands at RAM 0xF998 − 2n** (high). 10-bit results (`& 0x3FF`).

| Ch | Scan RAM | Signal | Processing → variable | DTC id | Conf |
| --- | --- | --- | --- | --- | --- |
| 0 | 0xF998 (snap 0xF90A) | O2-heater feedback 1 | 0x1315AC, desc 0x5E88 vs battery → heater resistance 0xE420 | 0x29 (fault-report id) | med |
| 1 | 0xF996 (snap 0xF90C) | O2-heater feedback 2 (option 0x33E.1) | 0x1315AC | 0x2B | med |
| 2 | 0xF994 / injected → 0xF906 | knock integrator output | injected at window end by CC0; 0x12E90C | 4 | med |
| 3 | 0xF992 | ignition coil primary feedback | trap-0x7F ISR 0x115B18 → 0xF954/56/58 | — | med |
| 4 | 0xF990 | **throttle position** | desc 0x607C → 0xE26D (raw/4), 0xE270, closed-throttle learn 0xE6C1, relative 0xE26E | 1 | high |
| 5 | 0xF98E | **downstream O2 (cat monitor)** | desc 0x5E5C → 0xE408 → **0xE15D** | 11 | high |
| 6 | 0xF98C | **coolant temperature** | desc 0x6048 (curve 0x2E68, inverted raw) → 0xE226 → ramp → **0xE225** | 2 | high |
| 7 | 0xF98A | **upstream O2 (closed-loop control)** | desc 0x5E4A → 0xE40E → **0xE15E** (diag 0xE15F) | 10 | high |
| 8 | 0xF988 | battery / ECU supply | 4-sample avg 0xF99A; desc 0x60B2 → 0xE56C = V·2048 → 0xE564/0xE280 | — | high |
| 9 | 0xF986 / injected → 0xF910 | **MAP** | desc 0x6094 → 0xE560 = raw·64 → 0xE26C (filtered byte), **0xE26F** (byte) | 0 | high |
| 10 | 0xF984 | **A/C refrigerant pressure (pin 18)** | 0x120CCA, desc 0x53CE → 0xE2CC (only after A/C was on once, §9.3) | 0x13 (report id) | high (func) / med (pin) |
| 11 | 0xF982 | **intake air temperature** | desc 0x6036 (curve 0x5FF4; cal 0x340.1 = 1 in E2 and the car; 0x5FE2/0x5FA0 otherwise) → 0xE227 → **0xE224** | 3 | high |
| 12 | 0xF980 | thresholded (2.25 V, hysteresis) pulse-coded input, option cal 0x338.2 = 1: **information from an LPG ECU** (DDT2000 name of FD6C.0; bi-fuel variants), selects the alternate spark map 0x0504 via FD26.6. LPG link not connected on the car (FD7A.0 = 0) | 0x12B43E | — | high (behaviour) / high (signal name) |
| 13 | 0xF97E | ignition-key line | debounced in CC26 ISR → FD62.4 = key off (< raw 0x8E ≈ 4.0 V); avg 0xF99C → 0xE568 | — | high |
| 14, 15 | 0xF97C, 0xF97A | unused | never read | — | high |

The **upstream sensor is ch7** (its byte 0xE15E is compared with cal 0x34E = 46 to set the rich/lean bits that drive
the PI controller); ch5 is read only in the catalyst/second-sensor test branch. This resolves the first-pass
"unresolved" note and corrects `sensors_idle_ac.md` §1.3 (q_io.md §1).

---

## 2. Memory map

### 2.1 Flash (file offsets)

| File range | CPU address | Contents | Details |
| --- | --- | --- | --- |
| 0x00000-0x03FFF | 0x000000 / 0x100000 | **Boot block**: reset 0x19F4, boot/app decision, K-line driver (ASC0), boot KWP2000 + flash loader, CRC routines, page-0 service table 0x200 (all CRC-covered: 0x0000-0x36BD, stamp 0x2716); key constant 0x3D72, programming records 0x3D74 (§14.6), boot CRC record 0x3EF4, ID strings to 0x3FFF | §3, §13 |
| 0x04000-0x07FFF | 0x104000 | **EEPROM emulation**: 2 banks × 8 sub-pages of 1 KB, each a full snapshot | §11 |
| 0x08000-0x0805D | 0x108000 | calibration ID strings (`RE1F…`, `S120146075E0F0`), `FF FF` | g_cal §1 |
| 0x0805E-0x0FFCF | 0x10805E | **calibration data** (range covered by the flash-tool stamp) | §15 |
| 0x0FFCC-0x0FFEB | 0x10FFCC | flash-tool stamps (`9B CA DB 00`; record at 0xFFE0 `{F5FF, 0001, 0x10805E, 0x10FFCF}`) — not checked by firmware | §13.4 |
| 0x0FFF2 | 0x10FFF2 | **cal 0x7FF2 = 0xF0 → "programmed"** (the only boot→app gate) | §3 |
| 0x10000-0x1002F | 0x110000 | application header `RE1F0000…`, word 0x2FBA, segment table {0x110210-0x11FFFF, 0x120000-0x12FFFF, 0x130000-0x13FFFF} | g_prog10 §1 |
| 0x10110-0x10123 | 0x110110 | 17-char VIN + trailer `88 42 5C`: `88 42` = ~CRC-16/X.25 of the VIN (low byte first), 0x5C = VIN-present marker | §14.6 |
| 0x10210-0x103FF | 0x110210 | interrupt redirect table (4-byte `JMPS` per vector; unused vectors jump to themselves → WDT reset) | §4.6 |
| 0x10400-0x10415 | 0x110400 | trap stubs; RAM-test preserve limits [0x110410] = 0xE77E, [0x110414] = 0xFDF8 | |
| 0x10416-0x104BB | 0x110416, 0x110472 | boot→application call-back tables (12 + 18 far pointers) | §3.2 |
| 0x104F0-0x105FF | 0x1104F0 | crank pre-sync table and two synced 720° tooth schedules | §5.2 |
| 0x10600-0x1076D | 0x110600 | ADC-injection descriptors, angle/injection dispatch 0x110608, CC22 step table 0x11064E, OS task/alarm/job/mask tables 0x1106A6-0x11076D | §4 |
| 0x1076E-0x108A1 | 0x11076E | CAN message-object configuration and dispatch tables | §9.4 |
| 0x11100-0x1122F | 0x111100 | DTC/fault attribute tables, diagnostic jump-table pool | §14.5 |
| 0x113E0-0x11A1B | 0x1113E0 | KWP RDLI source-address pool, session codes, service/LID/routine/IO tables | §14 |
| 0x11A1C-0x11AFD | 0x111A1C | LID range table, memory-window tables (9 RAM + 4 flash windows, ERRATA), OBD service table, scaling curves | §14 |
| 0x11B42-0x11E3F | 0x111B42 | output-stage / fault-reaction descriptor table (22 × 34 B) walked by task 0 | §4.5 |
| 0x11E48-0x11FF3 | 0x111E48 | sensor linearisation descriptors, IO-control descriptor pool, NVM block descriptors 0x111F4E/0x111F72 | §8.1, §11 |
| 0x12036-0x1227B | 0x112036 | interpolation-map descriptors (wall film), immobilizer lookup tables (16+16 B), fault-clear tables, aging-counter block tables | §7.4, §12 |
| 0x12280-0x3FFFF | 0x112280 | **application code** (82 % of the program region), library 0x13D000-0x13FFFF; both 128 KB banks end with the tool stamp `9B CA DB 00` | §4-§14 |

### 2.2 RAM

| Range | Use |
| --- | --- |
| 0xC000-0xDFFF | external RAM, largely unused by the application (0xC000 = override-list status byte, g_cal §2) |
| 0xE000-0xE5FF | engine variables (`0xE0xx`-`0xE5xx`); boot uses 0xE000-0xE013 as the checksum-routine parameter block while in boot mode |
| 0xE600-0xE77F | **NV-backed adaptation block 0xE61E (352 B)**, DTC freeze frame, counters (saved to the EEPROM emulation) |
| 0xE780-0xE7FF | **checksummed preserved RAM**: 0xE780 = 0x539C − Σbytes(0xE7C0..0xE7FF); shared block 0xE780 (32 B; idle-stepper learn + immobilizer bytes 0xE795-0xE79D, §12), sensor/fuel adaptives 0xE7C0 (64 B) incl. lambda trims 0xE7E0/0xE7E1, knock adaptives 0xE7F4-7, baro 0xE7F8 |
| 0xF600-0xF9FF | internal RAM: OS (queues 0xF709.., alarm counters 0xF6FD..), ISR data, ADC buffer 0xF97A-0xF998, crank 0xF9C4-0xF9FC |
| 0xFA00-0xFBFF | register banks of the ISRs (0xFA14 crank, 0xFA3E injection, 0xFA8C CC26, 0xFAE0 CC22, …) |
| 0xFC00-0xFCFF | boot/K-line shared cells: request/response 0xFC1D.., K-line state 0xFC5C-0xFC6A, ms counter 0xFC96, reset status 0xFCA8, flash-unlock magic 0xFCD0-3 |
| 0xFD00-0xFDFF | bit-flag words (task masks 0xFD00/02/04, status 0xFD6C-0xFD7B, DTC status 0xFD90-0xFDA2/0xFDDA-0xFDF2, output image 0xFDB4, sync 0xFDCA); NV block 0xFDD0 (42 B) and 0xFDFA |
| 0xFE00-0xFFFF, 0xF000-0xF1FF | SFRs / ESFRs |

---

## 3. Boot, startup and the boot ↔ application interface

1. **Reset 0x19F4**: SYSCON check, watchdog, register and RAM pattern tests (skipping the preserved areas above
   0xE77E / 0xFDF8); result in `boot_reset_status` 0xFCA8 (bit0 WDT reset, bit1 internal RAM, bit2 external RAM,
   bit4 byte test). (high)
2. **`boot_decide` 0x19C2** → `boot_check_programmed` 0x2C54 reads **cal 0x7FF2**: 0xF0..0xFE → far-jump to
   `[0x110416]` = **0x118576** (application init); < 0xF0 or 0xFF → `boot_main_loop` 0x323E (KWP2000 reprogramming
   loop over K-line, P6.6 main relay held). **No checksum is verified at startup.** (high) In this image
   cal 0x7FF2 = 0xF0.
3. **`init_main` 0x118576** (order): CAPCOM timers T1/T8 at 4 µs (0x118058) → CC26 1 ms tick (0x13DCEA) → ADC + PEC
   scan (0x11795E) → SSC (0x11803A, 0x118CD4) → **interrupts on** → ports, output image 0xFDB4 = 0x0800 (main relay)
   (0x117FE6) → wait ≤ 150 ms for battery ≥ 6 V (0x117FC0) → injector outputs off (0x117EB0) → CAN state clear →
   CC27 immobilizer sampler (0x13DD02) → P2 input debounce (0x117F58) → crank-input probe (0x118C04) → K-line init
   (boot service 0x21A) → **software init 0x128AE4** (NV restore 0x137CE8, module init lists 0x12C90C/0x12C9D6,
   power state machine 0x128BAA, alarms 0x118250) → reset-reason bookkeeping 0x13DFFE → coil outputs off → CC0 →
   **crank front end 0x117A1E** → CC6/CC7 captures → PWM0 (P7.0) → CC28 cluster output (P7.4) → SPI-driver diagnostics
   + CC22 sequencer (trap 0x60) → battery params → OS prescalers → **scheduler loop 0x11845E**. Full table:
   os.md §2. (high/med)

### 3.1 Page-0 boot service table 0x200 (application → boot)

Far pointers the application calls with `extp #0` + `os_far_call` 0x13E12E. (high)

| Slot | Target | Role | App caller |
| --- | --- | --- | --- |
| 0x202 | 0x323E | `boot_main_loop` | — |
| 0x206 | 0x2810 | `tp_state_machine` — boot download/transport engine; the idle loop polls it when nothing else is pending; inert unless a K-line download session is active | 0x118564 |
| 0x20A | 0x269C | protected flash **erase** (magic-gated) | 0x13DE18 `flash_erase_page` |
| 0x20E | 0x24CC | protected flash **program** (magic-gated) | 0x13DDE4 `flash_program_copy` |
| 0x212 | 0x1E0C | `kline_init_sm` — K-line init/receive state machine (body of task 11) | 0x11BC96 |
| 0x216 | 0x1DF2 | 4 ms K-line housekeeping | 0x11BCA8 |
| 0x21A / 0x21E | 0x1D78 / 0x1DA6 | ASC0/K-line init / re-init | init, 0x13DC1E |
| 0x222 | 0x3230 | 8 ms comm timer (decrements 0xFCA6) | 0x13DC7C |
| 0x226-0x23D | 0x33D0 / 0x33D2 / 0x3F28 | `rets` stub, byte-clear stub, spare | unreferenced |
| 0x22E | 0x2BD2 | `crc16_a001` (CRC of the NV image) | NV code |

The protected flash services only run when **0xFCD0..0xFCD3** hold the unlock magic (`'S'`/`'e'`, 0xAC/0x96, 0xF0,
0x5A); the application sets them around every NV write and clears them afterwards. (high)

### 3.2 Boot → application call-back tables

- **0x110416** (12 slots): [0] = 0x118576 app init; [1..7] = 0x1228C8, 0x1228D2, 0x124342, 0x124320, 0x124404,
  0x12A5C2, 0x124476 (diagnostic call-backs used by the boot K-line loop while the app is resident); [8] = 0x13DE38
  `rets`; [9..11] = 0x110010, 0x110070, 0x003FE6 (data pointers for the loader). (high)
- **0x110472** (18 slots): [0] 0x122812 comm-start / response slot init, **[1] 0x122868 `kwp_service_dispatch`**,
  [2] 0x1228B0 session teardown, [3] stub, [4] 0x12298A fixed 24-byte ID reader, **[5] 0x118624 drive all outputs
  to a safe state before reprogramming**, [6] 0x1228F2 dynamic-LID response builder, [7-9] stubs, [10] 0x1241FE /
  [11] 0x124208 immobilizer-authorisation gates (function level only), [12-15] OBD condition predicates
  (0x124220, 0x124250, 0x124268, 0x12423C), [16-17] stubs. Called from boot 0x0400-0x0466 when FD06.4 is clear.
  (high)

---

## 4. Operating system and scheduler

### 4.1 Time base
- **CC26 compare ISR 0x11614C** (bank 0xFA8C, ILVL 6) adds 250 ticks → **1 ms**. Each call: re-arm crank
  channels if FD5A.14; K-line byte timing; every 4th call sets **FD5A.8 = 4 ms OS tick**; every 4 ms raises XP1
  (injection prime dispatcher); samples ch13 (key) and ch8 (battery) into 4 ms averages and the undervoltage
  counters (raw 0xD5 = 6.0 V, 0x163 = 10.0 V); runs trap 0x7F (coil diagnosis, 0x115B18); every 10 ms activates
  task 8; restarts the ADC scan. (high)
- Watchdog: WDTCON = 0xF101 (**30.7 ms**) serviced only in the 4 ms tick (0x11807E). Boot uses 152/420/301 ms.

### 4.2 Task model (OSEK-like basic tasks)
`FD00` = pending, `FD02` = enable, `FD04` = overrun. Activation idiom: `bor FD04.n, FD00.n; bmov FD00.n, FD02.n`.
The idle loop 0x11845E runs: tick (if FD5A.8) → highest pending bit (`prior`), clear via mask table 0x11074E,
far-call `[0x1106A6 + 4i]` → otherwise one job from queues A > B > C → otherwise boot service 0x2810. Tasks run to
completion; long tasks are split into phases (phase bytes 0xE500..0xE508) that re-activate themselves. (high)

| Bit | Function | Trigger | Main content |
| --- | --- | --- | --- |
| 15 | 0x13866A (2 phases) | every 180° crank (teeth 15/45/75/105) | RPM 0x132042, fuel cut 0x129A02.., VE/ignition maps, **final advance 0x12B8B4**, injection start 0x13992A, lambda |
| 14 | 0x138706 | CC0 knock-window end | knock evaluation 0x12E90C |
| 13 | 0x13870C | every 180° (teeth 20/50/80/110) | segment-time / roughness, torque model 0x135C52 |
| 12 | 0x139B56 | teeth 26/86 and 56/116 | per-cylinder processing (0x1395EC, 0x12E894) |
| 11 | 0x11BC96 | ASC0 RX/TX ISR | K-line: boot service 0x1E0C |
| 10 | 0x138732 | CC27 ISR, every 32.8 ms | immobilizer frame decoder 0x121BA4 |
| 9 | 0x138780 (3 phases) | 4 ms tick | P2 debounce, SPI output refresh, power state machine 0x128BAA, A/C, … |
| 8 | 0x1388C2 | 10 ms | 0x11B7D4, engine state machine 0x13D0E4 |
| 7 | 0x138802 (4 phases) | 8 ms | lambda sensors 0x13105C, fuel cut 0x129A26, lambda controller 0x1302E4, DTC monitors, injection 0x1397E4 |
| 6 | 0x1388CC (3 phases) | 16 ms | **base advance 0x126F76**, wall film 0x13A2B8, idle control 0x12DE7A, dwell 0x12BDF4 |
| 5 / 4 | 0x138956 / 0x13895C | 32 ms | counter aging 0x138E5E / vehicle speed, misc |
| 3 | 0x1389B0 | 64 ms | purge 0x1263AA, … |
| 2 | 0x11A12A | XP0 / CAN event | CAN message state machine 0x11A832 |
| 1 | 0x1389D4 | 100 ms | 0x12AB72 0x12AD5C 0x12B004 0x1363C0 |
| 0 | 0x138738 (3 phases) | end of the CC22 frame | output-stage diagnostic scan 0x1287A8 (§4.5) |

Jobs (table 0x11070E): job0 32 ms, job1 64 ms, job2 128 ms, job3 256 ms (queue B); job5 256 ms, job6 512 ms,
job7 1 s, job8 4 s (queue C). **Queue A and job 4 (`lam_adapt_learn` 0x121610) are unreachable** in this image
(high, q_os_rest §5). Alarm reloads are code constants (os.md §3.3).

### 4.3 Software interrupts and register-bank traps
- **XP1 0x114CEA**: continuation dispatcher (`jmpi [r12]`, bank 0xFA3E, default state list 0x110612) = pre-sync
  simultaneous injector priming. **XP2 0x114A0C**: applies new pulse widths to injections already scheduled/open.
  **trap 0x7D 0x114E3E**: injector compare re-arm. All three share bank 0xFA3E (med).
- trap 0x5F (crank sync reset, bank 0xFA14), 0x60 (CC22 sequencer start), 0x48 (CC19 bank), 0x62 (SPI-driver
  status debounce), 0x63 (knock window init), 0x7E (coil re-phase), 0x7F (1 ms coil diagnosis).
- Vector 0x29 = **ADC injected-conversion complete** 0x1140D2 (not a software trap): queue 0xF99E, descriptors
  0x110600 {ch9 → 0xF910 crank-synchronous MAP, ch2 → 0xF906 knock}. (high)

### 4.4 Fatal traps, reset reasons, power-down
- trap 0x64/0x65/0x66 (0x11BCCA/CE4/CFE): store a counter address in 0xE7AC (with complement 0xE7AE) and `srst`.
  `os_reset_reason_update` 0x13DFFE counts them in 0xE631/0xE62E/0xE62F and unexpected/WDT resets in **0xE630**
  (readable via LID 0x91). (high)
- **Ignition off** = ch13 key line < raw 0x8E for 8 ms → FD62.4 → `pwr_state_machine` 0x128BAA (0xE34E: init → run →
  afterrun → shutdown) → NV save (§11) → **`os_power_off` 0x13DD62**: interrupts off, clear run marker, **release
  P6.6 (main relay)**, wait (WDT serviced) until the supply collapses, else `srst`. (high/med)

### 4.5 CC22 sequencer + task 0 (output-stage refresh)
CC22 ISR 0x116E82 walks 40 step routines (table 0x11064E) that bit-bang a serially clocked output frame, one edge
per CC22 compare (0xFE6C). At the end it activates task 0, which runs `out_stage_diag_scan` 0x1287A8 over the **22 × 34-byte
descriptor table at program 0x111B42** (channel mask, condition/status pointers, DTC id): it reconciles each output
stage's commanded state and latches its diagnostic result; `out_stage_fault_publish` 0x12875C applies the masks. (med; the
serial device and CC22 pin are not identified statically — note the table is in **program** flash; decompiler output
that shows it as "cal 0x1B42" is the DPP mis-rendering of 0x5B42.)

### 4.6 Interrupt vector map (application)
CAPCOM: CC0 0x1164EC knock window · CC1 0x114E86 / CC2 0x115432 coils · CC4/CC20/CC30 0x116C6A/0x116CDE/0x116CA4
frequency capture (variant input) · CC6 0x11686A VSS · CC7 0x11778C P2.7 duty capture · CC8/CC9 0x115A70/0x115AC4
max-dwell guards · CC11-CC14 0x11433A/0x11443C/0x114136/0x114238 injectors · CC15 0x114058 tooth (< 500 rpm only) ·
CC17 0x113EC6 phase input · CC19 0x11698C idle stepper + triple-copy RAM check · CC22 0x116E82 sequencer ·
CC24 0x113000 tooth scheduler · CC25 0x11453E injection-start scheduler · CC26 0x11614C 1 ms tick ·
CC27 0x116D18 immobilizer line · CC28 0x1163BC cluster output P7.4. Timers: T1 0x1163B0, T8 0x1163B6 overflow
extensions (0xF8D4/0xF8D6); T5 0x113FE6 stall watchdog; T6 0x113F5E missing-tooth insertion. PWM 0x1178D0.
SSC 0x115FA4/0x115FE2/0x115FFE. XP0 0x1177FC CAN. Boot ASC0: RX 0x3406, TX 0x35AA. Vector 0 → `reti`; unused → self-jump.

### 4.7 Library (0x13D000-0x13FFFF)
`os_far_call` **0x13E12E** (`push r5; push r4; rets` → jumps to r5:r4), far u32 read 0x13E134, memcpy, 32-bit
mul/div, LCG random 0x13E0C2, axis search (0x13E372/0x13E3C2/0x13E416/0x13E576), 1-D/2-D interpolation
(0x13E464/0x13E480/0x13E49A/0x13E4E8, equidistant 0x13DA38/0x13DA78), ~40 saturating arithmetic helpers,
checksummed NV writes 0x13DE40/0x13DE58, redundant-copy store/check helpers. Full list: os.md §6.

---

## 5. Crank, synchronisation and timing outputs

### 5.1 Tooth time-stamping
CC15 captures T1 on every rising edge. **Above 500 rpm the CPU does nothing per tooth**: PEC6/PEC7/PEC1 store the
tooth time (0xF9F8) and the previous one (0xF9EC); tooth period = CC15 − 0xF9EC (4 µs). Below 500 rpm (180° time
> 60 ms) the CPU ISR 0x114058 runs on each tooth. (high)

### 5.2 Synchronisation (CC24 tooth scheduler 0x113000)
- Pre-sync table 0x1104F4: first tooth (period 0x1E..0x208D ticks) → 8 consecutive teeth with ratio 0.5-2.0 of the
  prediction `T(n−1)²/T(n−2)` → gap search: a gap is accepted at **2.5-3.5 × prediction**, T ≤ 100 ms.
- Synced: T7 = T0 = 1 at the first tooth after the gap; table **0x110504** (teeth 1..60) and 0x110582 (61..120)
  run per-tooth handlers: 1/61 gap verify; 5/25/35… crank-synchronous MAP sample; **15/45/75/105
  `crank_segment_180` 0x1136E8** (180° period, RPM, cylinder counter, task 15); 20/50/80/110 (task 13);
  26/86 and 56/116 (task 12); 56-60 arm/enter/exit the gap (T6 inserts the two missing teeth); 120 cycle wrap
  (T0 must equal T7).
- **Loss of sync / stop**: tooth > 33 ms, 180° > 1 s, T5 watchdog (~65 ms synced, ~200 ms unsynced), gap or
  T0≠T7 error → FDCA.7 stopped. FDCA.9 = synced.
- Phase without a cam: stored stop phase 0xE791 + teeth counted before sync (cal 0x25F = 1). (high/med)

### 5.3 RPM
`crank_calc_rpm` 0x132042: **0xE43E = RPM·8 = 0x3938000 / T180**, **0xE438 = RPM**, 0xE169 = RPM/32,
0xE16A = clamp(2·RPM/32 − 50) ("RPM zoom" axis). **0xE444 = filtered RPM (1 rpm/bit)** written every 32 ms by
0x13215E (= 0xE438 above cal 0x173C, lerp below; 0 while the engine is not running) — this is the RPM word in the
diagnostic live blocks (§14.2). (high)

### 5.4 Angle → time scheme (all outputs)
Every angle event is two-stage: CCx compare on **T0 (tooth count)** fires the ISR at the reference tooth; the ISR
then programs CCx as **T1 compare toggle** at `tooth time + fraction × period/256`. (high)

### 5.5 Ignition outputs
Coil A (cyl 1+4) CC1/P2.1, coil B (cyl 2+3) CC2/P2.2, pointer-driven state machines (lists 0x11061A / 0x110628).
Spark tooth = reference tooth (19/49/79/109) − (adv+1)/16 teeth; dwell start = spark − F934 with
**F934 = min(F912, 30-tooth time)**; CC8/CC9 force the spark at 1.25 × dwell if the edge is missed. Per-cylinder
values 0xF756..0xF759 = 255 − 0xE0FB..0xE0FE, firing-order index k (cyl 1-3-4-2). (high)

### 5.6 Injection outputs
CC25 scheduler 0x11453E sets per-cylinder reference teeth F764+k = F760 + {15,45,75,105} (F760 = injection phase
angle from the fuel model); the CCx ISR opens the injector at the start tooth (pin low) and closes it at
**T1 + pulse (0xF972+2k, 4 µs units) + 0xF762**. `inj_load_isr_vars` 0x12E776 publishes new pulses and raises XP2
for in-flight correction. Pre-sync priming: XP1 opens all four for 0xF960. (high)

---

## 6. Ignition

Detail: ignition.md.

### 6.1 Unit
**deg BTDC = 0.375 · raw − 23** for every advance byte (0xE0BF, 0xE380, 0xE0FB..0xE0FE, 0xE100, retards).
Step 0.375° is high (OBD PID 0x0E formula and ISR geometry agree); the −23 offset is the OEM's own OBD declaration
(ISR geometry gives −24): TDC ≈ raw 61-63. Confirm with a timing light (§18).

### 6.2 Chain
- **Base** 0x126F76 (16 ms) → **0xE0BF**: map **0x039C** (RPM axis 0x2550 × load) + after-start / warm-up blend
  (maps 0x0680/0x06D1/0x0722 by weight 0xE1E5), clamp at 0x1270D4. Dormant alternatives: 0x07BB (FD50.0, needs
  cal 0x33A.7), 0x0450/0x05B8 (FD50.8, cal 0x33E.0 = 0), 0x0504 (FD26.6, the ch12 input).
- **Mode/sum** 0x12BAA0 → **0xE380**; mode 0xE382: 0 crank (0xE16B from tables 0x173F/0x1748), 1 run
  (base + anti-jerk 0xE10A + IAT 0xE223 + … − retard terms), 2 idle (0xE127 idle spark PID).
- **Final** 0x12B8B4 per cylinder: r9 = E380 − knock retard 0xE12C[k] → clamp 0..255 → **0xE0FB..0xE0FE**; 0xE100 =
  next cylinder's value (OBD PID 0x0E). Output stage 0x12BDA8 → 0xF756..0xF759.
- **Dwell** 0x12BDF4: **F912 = 16 · CURVE_0E9C(battery)** T1 ticks (curve = 157,115,93,77,58,36,24,9; 1 bit =
  64 µs; e.g. 58 → 3.71 ms). (high)

### 6.3 Knock control
- Chip (TPIC8101-type) programmed per window over SSC: prescaler 0x46, channel 0xE1, band-pass code (from
  0x1497/0x14A0/0x14A9 by RPM, + per-cylinder offset), gain (map 0x14BC), integrator TC (0x1520). Window via CC0/P2.0,
  integrator read on ch2 → 0xF906.
- Detection 0x12E90C: ratio 0xE3BA = (signal − offset)·gain / background vs threshold cal 0x27D4[cyl] (= 1.0 here),
  enabled above coolant 160 raw (60 °C), not closed throttle.
- Retard 0x12F292: step 3-18 raw (1.1-6.75°) from maps 0x135A/0x13AB, max **30 raw = 11.25°** (cal 0x141A);
  recovery 2 raw (0.75°) per 11-69 knock-free events. Adaptive per-cylinder retard 0xE7F4..0xE7F7 (cap 4.5°/7.1°)
  in the high-load zone.
- **Lock-out**: knock while retard ≥ 27 raw (10.1°) at high load sets the cylinder in 0xE148 → fixed **14 raw = 5.25°**
  (cal 0x34F) retard until reset; same fixed retard on knock-sensor fault (DTC P0325). (high)

---

## 7. Fuel

Detail: fuel.md.

### 7.1 Equation (speed density, everything in 4 µs T1 counts)
```
MAP term   m0 = min((E55E>>7)*4 + E426(transient lead), baro cap)  (+ altitude offset)
density    × (256+E263)/256      E263 = curve 0x222E(charge temp E2C6)
VE         E54C = … × (256 + 2*E0BE)/256     E0BE = VE map 0x086F (RPM × MAP)   [0x0923 if FD50.9]
lambda     × (256 + E3D6/64 + 3*E0B2)/256  E3D6 lambda factor (0x8000 = 1.0), E0B2 purge
wall film  + E54E                           X-tau transient fuel
enrich     × (256 + 8*E262)/256          E262 warm-up/after-start/full-load (32 = neutral)
adaptive   × (256 + E07F)/256, + (E07E − 128)  lambda trims
           E520 = max(…, cranking fuel E51E) × vacuum corr → E518
dead time  E51A = cal 0x2EB4 (133) + 2*curve 0x2297(battery)
pulse      E524[k] = E518 × split[k] + E51A  → F972[k] (ISR)      min pulse 133 counts = 0.53 ms
```
(high for the chain, med for some scale factors.)

### 7.2 Cuts and limits
- **Rev limiter: fuel only, 6000 rpm (cal 0x2744 = 0x1770), release 9 rpm below (cal 0x274A)**; 5500 rpm (cal 0x2742)
  when FD50.0. No spark cut. (high)
- Overrun cut FD20.0 (0x129A26): closed throttle, warm, RPM > idle target + 960 rpm; resumes ≈ idle + 864 rpm,
  cylinder by cylinder. Flood clear FD20.8 (full throttle while cranking).
- Fuel = 0 when FD20.7 (rev limit), FD20.8, FD20.0, ignition off (FD6C.7 = 0), or immobilizer not authorised.

### 7.3 Lambda
Upstream O2 0xE15E vs cal 0x34E (46 ≈ 0.45 V) → FD30.14/15; PI controller 0x1302E4 → **0xE3D6**; closed loop below
5120 rpm (cal 0x1559), coolant > cal 0x155E; open-loop full-load target curve 0x15AE (to +33 % at 6000 rpm).
Adaptives **0xE7E0 (additive) / 0xE7E1 (multiplicative)** (128 = neutral), per-band cells 0xE7E7..0xE7F0.
Heaters 0x1315AC (heater 1 always, heater 2 via cal 0x33E.1). Canister purge: map 0x2582, vapour learn 0xE320 →
factor 0xE0B2. (high/med)

### 7.4 Wall film
Film mass / time constant from coolant-banded 5×5 maps (cal 0x1EC7-0x1FA8, step 0x19) chosen through the pointer
table at program 0x11205C; interpolation descriptors at 0x112036-0x1120D1 (g_prog12 §3). (high for the table, med
for units.)

---

## 8. Sensors and physical units

### 8.1 Conversion routine
`adc_convert_desc` 0x12B13A with 16-byte descriptors in program flash (0x111E4A.., 0x1113CE, 0x5Fxx/0x60xx):
offset, gain, optional curve, min/max limits → status 1/2 for the DTC logic. (high)

### 8.2 Raw → engineering (logger reference)

| Signal | RAM | Formula | Conf |
| --- | --- | --- | --- |
| Timer tick | — | 1 count = 4 µs | high |
| Injector pulse | 0xE524/0xF972, 0xE532/0xE533 | open time = count × 4 µs | high |
| Dwell | 0xF912 | count × 4 µs | high |
| Engine speed | 0xE438 / 0xE444 (word) | rpm = raw | high |
| Engine speed | 0xE43E | rpm = raw / 8 | high |
| Engine speed | 0xE169 | rpm = raw × 32 | high |
| Spark advance | 0xE0FB..E0FE, 0xE100, 0xE380 | °BTDC = 0.375·raw − 23 | high step / med offset |
| Coolant, IAT | 0xE225/0xE226, 0xE224/0xE227 | °C = 0.625·raw − 40 | med-high (OBD PIDs 0x05/0x0F use exactly this) |
| **MAP** | 0xE26F / 0xE26C (byte, raw ADC/4) | **kPa = round(raw·92/256) + 10 ≈ 0.359·raw + 10** (≈ 18.4 kPa/V + 10 at the pin) — the ECU's own OBD PID 0x0B conversion (0x124FA8) | high that this is what the ECU reports; physical accuracy to confirm |
| Throttle | 0xE270 (raw/4) | % = raw·100/255 (OBD PID 0x11) | high |
| O2 voltage | 0xE15E up / 0xE15D down | V = raw × 0.00977 (OBD: raw·125/64 → A·0.005 V) | high |
| Battery | 0xE56C | V = raw / 2048; ADC ch8 1 count = 28.2 mV | high |
| Battery (LID byte) | 0xE280 | V = 8 + raw/32: high byte of q12(max(E56C − 0x4000, 0) · 0x4000) (`adc_battery_filter` 0x13B730); car: 12.0 V engine off, 14.2-14.6 V charging | high |
| Vehicle speed | 0xE281 | km/h = raw; from km/h = 169984 / F8B2 (F8B2 = pulse period, 4 µs) ≈ 5295 pulses/km | med |
| A/C pressure | 0xE2CC | V_pin = 0.180 + 0.01314·raw; bar scale not in code (~0.1 bar/count suggested) | med / low |
| Lambda factor | 0xE3D6 | λ-correction = raw / 0x8000 | high |
| Lambda trims | 0xE7E0 / 0xE7E1, 0xE07E/0xE07F | 128 = neutral | med |
| Idle target | 0xE124 / 0xE3AC | rpm = raw·16 / rpm = raw | high |
| Load (OBD PID 0x04) | 0xE09E | % = raw·100/255 | high |
| Battery (bytes) | 0xE564 / 0xE50E high byte; 0xE27D | V = 8 + raw/32 (q12 step in 0x13B730); E27D: V = 5 + raw/32 (constant prog 0x1120D2 = 0x2800) | high / med |
| Coolant at start, rescaled | 0xE2BF | °C = 0.3125·raw − 20 (clamp(2·E1E3 − 64)) | high |
| Catalyst temperature model | 0xE490 | °C = 4·raw − 40 (E490 = IAT·… with the engine stopped); enable window cal 0x18F5/0x18F6 → FD3C.7 for the catalyst monitor | med |
| MAP relative to baro | 0xE2A3, 0xE2CA | 256·E26C/(255 − E7F8): 256 = ambient | high |
| Baro index | 2·E7F8 | kPa = 101.64 − 0.1797·raw | med |
| Idle air | E38C / E3A4 high byte | 0.75 stepper step per count (0x119034: steps = F874·cal 0x2F86 (192)/65536) | med |

**Timer rates** (counter-aging task 0x138E5E, slot tables prog 0x112230/0x112256; high): E064..E069 every 8 ms,
E042..E04A 32 ms, E030..E03D 64 ms, E000..E01C 128 ms, E03E..E041 256 ms, E06B..E075 512 ms, E01D..E02F 1.024 s,
E04B..E054 4.096 s. E3F0, E3F8, E410 count TDC events (180° crank), E27B counts seconds.

**Table values.** The scaling of every calibration table's values and of its computed axis inputs, traced from the
reading code, is in `tables/units.json` and shown in `tables/TABLES.md` ("Values" column and per-table lines):
259 of 266 tables have one; confidence over all 266: 89 high, 164 med, 13 low. The 7 without are the all-zero CAN
torque tables 0x0C2E/0x0CE2/0x0CF6, the switched-off film option curves 0x2021/0x202A and the misfire thresholds
0x29E6/0x2BA0 (crank-acceleration units nothing scales).

The first-pass and q_units.md statement "MAP kPa is not in the firmware" is superseded: the control code works in raw
units, but the OBD reporting path encodes the transfer above (0 V → 10 kPa, 5 V → ≈ 101.6 kPa). (high for the
formula; whether it matches the fitted sensor is §18 item 1.)

---

## 9. I/O, actuators and pin tables

### 9.1 Port-pin table (code evidence)

| Pin | CC | Dir | Function | Conf |
| --- | --- | --- | --- | --- |
| P2.0 | CC0 | out | knock-chip integration window | high |
| P2.1 | CC1 | out | ignition coil A (cyl 1+4) | high |
| P2.2 | CC2 | out | ignition coil B (cyl 2+3) | high |
| P2.3 | — | in | **A/C request switch** → FDB6.3 → FD12.9 | high |
| P2.4 | CC4 | in? | frequency-capture ISR present (variant input); no consumer in this cal | low |
| P2.5 | — | in | **reverse-gear switch** → FD6C.1 (DDT2000; gate of the dormant FD50.0 low-gear mode). **Not wired on the car's harness**: in the Logan service manual (X90, 2004) the reverse-lamp switch 155 feeds only the reverse lamp (plate 3-42) and no wire from it reaches the ECU (plate 3-49). Read into FD6C.1 only when cal 0x033A bit 7 = 1 (`vss_pulse_monitor`, 0x13BA12-0x13BA1C), so with the car's calibration (0x00) FD6C.1 stays 0 whatever the pin does. **Open level on the car: 0** (2026-12-10, engine idling: LID 0x93 in session 0x80 and the FDB6 word read through DDLI both 0x0000) | high (code) / high (wiring, factory diagram) / high (level) |
| P2.6 | CC6 | in | **vehicle-speed sensor** | med |
| P2.7 | CC7 | in | debounced (inverted) + duty capture; no consumer → spare | med |
| P2.8 | — | in | **power-steering pressure switch** (inverted) → FD6C.3: idle load input (air step, floor, spark offset, no idle learning). DDT2000 + car logs, §18 item 17 | high |
| P2.9 | — | in | **heated-windscreen selection** → FD6C.2, and inverted → FD6C.8 (DDT: brake switch, normally closed); neither connected on the car | high (names) |
| P2.10 | CC27 | in | **immobilizer line** | high |
| P2.11-P2.14 | CC11-CC14 | out | injectors (k2, k3, k0, k1) | high |
| P2.15 | CC15 | in | **crank 60-2** (also T7IN) | high |
| P3.8/P3.9/P3.13 | SSC | io | SPI to knock chip, output driver, stepper driver | high |
| P3.10/P3.11 | ASC0 | io | **K-line** TxD0/RxD0 | high |
| P3.7 | — | in | sampled by boot for 5-baud init | low |
| P5.0-P5.15 | — | an | AN0-AN15 = ADC channels (§1.1) | high (port) / med (per pin) |
| P6.2 / P6.3 / P6.5 | — | out | SSC chip selects: output driver / knock chip / stepper driver | med/high/med |
| P6.6 | — | out | **main-relay hold** | med |
| P7.0 | PWM0 | out | PWM channel 0 (initialised; load unconfirmed — purge candidate) | low |
| P7.3 | — | out | output-request framework; load unknown | low |
| P7.4 | CC28 | out | **instrument-cluster output**: fuel-consumption pulse train (FD6A.11) or PWM (temperature gauge mode) | med |
| P8.0, P8.5 | — | out | output-request framework; loads unknown | low |
| P8.1 | CC17 | in | cam/phase input, unused | med |
| P8.7 | — | out | toggled in the crank path (sync strobe) | low |

**Status bits named by the ECU's DDT2000 definition** ("SIRIUS32 - EMS3132 - Soft RE1", LID A2 bytes 0-4, DDT bit
offset from the MSB). Car-log checks: FD6C.5/.6/.15 as before, FD6C.7 = 1 with the engine off, FD7A = 0x98. (high
unless marked)

| Word | Bits |
| --- | --- |
| FD6C | .0 information from the LPG ECU (the ch12 coded input, §1.1); .1 reverse switch (P2.5); .2 heated-windscreen selection (P2.9); .3 power-steering pressure switch (P2.8); .5 throttle closed; .6 full throttle; **.7 ignition on (+APC)**, not "engine running"; .8 brake switch, normally closed; .9 MIL request by the automatic gearbox; .10 timed torque reduction (the CAN gearbox request, §9.4); .11 park / neutral; .13 fast-idle request; .15 A/C compressor request accepted |
| FD6E | .0 cylinder-1 recognition done; .1 cam phase predicted; .5 double lambda loop (downstream trim) active; .6 idle regulation active; .7 lambda regulation active; .10 / .11 immobilizer status (§18 item 16); .15 tooth signal present (set in `engine_run_gate`) |
| FD7A | inputs seen connected: .0 LPG link, .1 reverse switch (in the code a latch "low-gear limit was used": set at 0x13BA34, restored from NV FDD6.1 at 0x13B8A2; not a wiring indicator), .2 brake switch, .3 power-steering switch, .4 A/C link, .5 auto-gearbox link, .6 heated windscreen, .7 vehicle-speed sensor. Car: 0x98 = VSS, A/C link, PS switch |

### 9.2 SPI output-driver image 0xFDB4
Sent as four tagged nibbles (`0x2n 0x3n 0x4n 0x5n` + 0xBF) over SSC. Only bits 8-14 are ever written. (high)

| Bit | Request | Load | Conf |
| --- | --- | --- | --- |
| 8 | FD70.9 | **coolant over-temperature lamp** (car: IO-control `30 9E` blinked it, 2026-12-20) | high |
| 9 | FD70.10 | lamp driver with steady / blink / bulb-check states (0x12FE4A), the **MIL** (check-engine lamp; car: IO-control `30 94` blinked it, 2026-12-20; ERRATA). Gated by cal 0x33E bit 6: **off in the E2 image (0x84), on in the car's calibration (0xC6)** | high (MIL, car) / high (car enables it) |
| 10 | FD72.10 | **A/C compressor clutch relay** | high |
| 11 | FD70.15 | **main relay / power latch** (on at init) | med |
| 12 | FD70.14 | **fuel pump relay** | high |
| 13 | FD70.13 | cooling fan low | high |
| 14 | FD70.12 | cooling fan high | high |

### 9.3 A/C and pin 18
- Request P2.3 → delay cal 0x295 → FD6C.15 A/C on → clutch state machine 0x120926 → FD72.10 → FDB4.10.
- **Pressure (ch10, pin 18) is read only if cal 0x342.1 = 1 (yes) and FDD2.0 = 1** (A/C switched on at least once
  since init). Before that, pin 18 is ignored completely (DTC actively cleared).
- After that: < 0.15 V or > 4.75 V → DTC; 0.44 V low-pressure cut; 1.63/2.94/3.20 V fan stages; 1.76 V idle-up;
  3.86 V high-pressure cut. Compressor cut also at 7008 rpm (cal 0x26D), < 608 rpm, coolant > ~114 °C.
- Reusing pin 18 for another input needs a code patch at 0x120CCA (read 0xF984 directly), because of the gating
  above. (high)

### 9.4 CAN
`can_init` 0x11A422: BTR 0x2B01 (≈250 kbit/s at 16 MHz), 10 message objects (1,2,3,4,5,8,9,10,14,15) with IDs
from cal 0x2F96.. = **0x1AE, 0x201, 0x0FA, 0x77A, 0x633, 0x386, 0x49A, 0x022, 0x102, 0x60E**; object 4 (0x77A) =
vehicle speed RX, inactive here (cal 0x341.6 = 0). Configuration/dispatch tables 0x11076E-0x1108A1. Reached from
task 2, so live in software; the 10 ms task `can_tx_build_10ms` 0x11B7D4 builds and sends periodic engine frames
whatever the configuration. (high configured / med IDs)

**CAN on the car: none** (high). The service manual's X90 pin allocation of the 90-pin connector (§9.6) has no CAN pin,
the ABS pin list has none, and the X90 DDT2000 addressing reaches every module over K-line. The car's calibration
switches every CAN function off, matching the ECU's DDT2000 configuration readout (`21 AE`, MSB-first bit names):

| Cal | Car | DDT2000 item (LID AE byte) | Car value |
| --- | --- | --- | --- |
| 0x033E bit 3 | 0xC6 | "Config bva" (CFGENV1, byte 3): automatic-gearbox CAN link and its torque-reduction request | 0 = none |
| 0x033F bit 6 | 0x00 | "Configuration liaison MUX abs" (CFGENV2, byte 7); same bit runs the network-presence check 0x12ACB4 | 0 = none |
| 0x0341 bit 6 | 0x10 | "Type vitesse véhicule" (TYPENV2, byte 8): wired / MUX | 0 = wired (pin 53) |
| 0x0340 bit 5 | 0x02 | "Type de liaison clim-inj" via E0A3 (TYPENV1, byte 4) | 0 = wired |

The node-lost latches E63B/E63C (`21 BD` bytes 13-14, DDT "état connexion avec UCEMUX…": ABS, cluster, UCH, A/C,
gearbox, LPG) are 0 in all 8 NVM snapshots of the car's read; with cal 0x033F.6 = 0 nothing supervises them. With no
transceiver load on a bus, the transmitted frames go unacknowledged and nothing is logged.

**Gearbox torque-reduction request** (CAN, receive object 0; dormant on the car). (high code / med "gearbox")

| Step | Code | Detail |
| --- | --- | --- |
| receive | `can_rx_frame0` 0x11B43E | 3 bytes → F697..F699 (defaults 0F 0C F0 when the frame is short) |
| gate | `can_gbx_frame_decode` 0x12A844 | runs only if **cal 0x033E bit 3** = 1: 0 in E2 (0x84) and in the car (0xC6), so nothing below runs on the car; with it on, a missing frame sets comm faults 0x0E / 0x30 |
| decode | same | F697 bits 1:0 = 2/3 in gear, else park/neutral (FD6C.11, FD24.2 = in gear); bit 4 = MIL request (FD6C.9); **bits 3:2 = 4 or 8 = torque-reduction request**: FD24.3 latched, FD24.5 = type (1 for 4), FD6C.10 set for timer E00E = 24 ("timed torque reduction" is this status flag) |
| active | `gbx_torqred_active_eval` 0x12B0FE | FD24.4 = FD24.3 and not closed throttle (FD6C.5) and (vss_speed ≥ cal 0x0C2C = 8 or FD90.7), after delay cal 0x0C2D = 2 |
| effect | `ign_mode_advance_sum` 0x12BAA0 (run mode) | while FD24.4: the summed advance (base + corrections − retards) is **replaced** by map **0x0D2F** (type 8) or **0x0DE3** (type 4), RPM × MAP 20×9 on the base map's axes; knock retard still applies. After type 4 it blends back to the normal sum over E108 (0xFF − cal 0x0D2E = 1 per call). No fuel cut. |
| calibration | car = E2 | 0x0D2F and 0x0DE3 are identical, and 170 of 180 cells are *more* advanced than base map 0x039C (up to raw 240 = 67° BTDC): placeholder values, not a retard |

So the ECU has a complete spark-based torque-intervention path driven by one CAN byte. Using it (e.g. for an external
slip controller) needs CAN lines that the X90 harness and connector allocation do not have (whether the board's
CAN pins reach unused connector pins is untested), the bit set and real retard values in the two maps.

### 9.5 Idle, fans, other auxiliaries
- Idle target 0xE124 (curve 0x127B: 1248 rpm at −40 °C → 752 rpm from 70 °C), A/C floor 848 rpm, power-steering
  floor 864 rpm. PI control 0x12DE7A + feed-forward 0xE392 → stepper position 0xE786 (0..204); adaptive 0xE7CE.
- Fans 0x125EE2: low on at 96 °C (cal 0x355 = 218), high at ~100 °C, after-run at ≥ 102 °C; A/C pressure stages.
- Fuel pump: prime cal 0x09E5 at key-on, then runs while turning.
- Cluster P7.4: fuel-consumption pulses (accumulator / cal 0x276A) or 1 s-period PWM.

### 9.6 Connector pins (90-pin ECU connector)

Source: the owner's service manual (Dacia, "Manual Service Logan", 17B "EMS 31-32 Injecţie benzină", Vdiag 15,
"Alocare pini calculator", black 90-pin connector, p. 17B-24/25). Every pin not listed is "neutilizat" (unused):
2, 5-7, 14, 17, 21-23, 25, 27, 31, 35-37, 40, 47, 48, 50-52, 55, 57, 61, 62, 64, 67, 69, 71, 81, 84, 86-88.
**No CAN pins.** Firmware-side column: MCU resource where known (pin ↔ MCU continuity still unmeasured, §18 item 6).

| Pin | Function (manual) | Firmware side | Conf |
| --- | --- | --- | --- |
| 1 / 32 | ignition coil cyl 2-3 / 1-4 | P2.2 / P2.1 | high |
| 3, 28, 33 | ground | — | high |
| 4 | canister purge valve | purge output | med |
| 8 / 38 / 82 | fan relay / fan-unit relay / fan low-speed resistor | FDB4.13/.14 | med |
| 9 | coolant-temperature warning lamp | FDB4.8 | med |
| 10 | A/C cut-off | FDB4.10 | med |
| 11 | **fuel-flow signal** (to the cluster / trip computer) | P7.4 CC28 pulse train | med |
| 12, 41, 42, 72 | idle stepper windings 1-4 | stepper driver (SSC) | high |
| 13 / 73 | coolant sensor signal / − | ADC | high |
| 15 / 16 / 78 | MAP sensor ground / signal / + | ADC | high |
| 18 / 83 | A/C refrigerant pressure signal / + | ch10 P5.10 (§9.3) | high |
| 19 / 20 / 79 | knock sensor shield / + / − | knock chip (SSC) | high |
| 24 / 54 | TDC (crank) sensor / "engine speed signal" | P2.15 crank input | med |
| 26 | diagnostic L line | none in firmware | high |
| 29 / 30 | + after ignition / + battery | ch13 / ch8 | med |
| 34 | emissions (MIL) lamp | FDB4.9 | med |
| 39 / 68 | main-relay coil / fuel-pump relay coil | P6.6 or FDB4.11 / FDB4.12 | med |
| 43 / 74 / 75 | throttle potentiometer signal / + / − | ch4 TPS | high |
| 44 / 76 | downstream O2 signal / ground | AN5 | high |
| 45 / 80 | upstream O2 signal / ground | AN7 | high |
| 46 | A/C cycle (request) | P2.3 | med |
| 49 / 77 | air-temperature sensor / − | ADC | high |
| 53 | **vehicle-speed signal** (wired VSS) | P2.6/CC6. The gearbox speed sensor (pin B1) also feeds the cluster (black connector pin 22) and the UCH (EH1 pin 6) directly (manual 83A-24, ALP7) | high |
| 56 | K line | ASC0 P3.10/P3.11 | high |
| 58 | immobilizer signal (from the UCH) | P2.10 CC27 (§12) | high |
| 59, 60, 89, 90 | injectors 1, 3, 4, 2 | P2.11-P2.14 | high |
| 63 / 65 | upstream / downstream O2 heater | heater 1 / P8.5 | med |
| 66 | + injectors | — | high |
| 70 | **tachometer signal** to the cluster black connector pin 21 (manual 83A-14, 83A-19 ALP1) | **P8.7**: high at each TDC (tooth 15/45/75/105), low 66° later, 2 pulses per revolution (`subsys/crank_isr.md` §8); confirmed on the car 2026-12-21 (a RAM routine toggling P8.7 at rpm / 30 Hz moved the needle 1000-5000) | high |
| 85 | power-steering pressure switch | P2.8 | high |

Cluster side (manual 83A, L90): black connector (P1, 23 wires) pin 21 tachometer ← ECU pin 70, pin 22 vehicle speed ←
gearbox sensor, pin 12 coolant bargraph ← its own 3-pin sensor (not the ECU), pin 8 / 24 fuel level; the speedometer is
not driven by the ECU. Not on the connector per this table: reverse switch (P2.5), heated windscreen (P2.9), brake switch, LPG link (ch12),
CAN. Earlier forum pinouts (mhhauto, auto-profi, elektroda) agree on 18, 26, 56, 63.

---

## 10. Decoded calibration structures (byte-gap results)

Every byte of the image is now attributed (§19). The structures that were found in the formerly unexplained runs:

| Where | Structure | Reader | Conf |
| --- | --- | --- | --- |
| cal 0x0000-0x005D | ID strings (`RE1F…`, `S120146075E0F0`), `FF FF` | boot 0x2810 (word 0x805A) | high |
| cal 0x005E-0x0249 | six blank 82-byte override pointer-lists `{count, ptr[]}` (all zero here) | 0x13C6E8 / 0x13C762 | med |
| cal 0x02AB-0x2FEB | bodies of maps/curves/arrays whose first element the code reads (lambda bands, VE alt cells, knock arrays 0x12DA/0x12EE/0x1406/0x141C/0x142A/0x1483/0x14B4/0x1520, dwell alt map, A/C words 0x2524.., crank-sync parameters 0x2F66/0x2FCE) | see g_cal §3 | high/med |
| cal 0x1787-0x19C3 | cranking/ignition parameter records and 3-byte step descriptors | 0x134382 | med |
| **cal 0x2912-0x2969** | **DTC P-code table**: 37 little-endian words, `FFFF` = no code (§14.5); 0x2956/58/64/66/68 = misfire codes P0301/P0302/P0303/P0304/P0300 | `dtc_get_code` 0x1350CE | high |
| cal 0x7FCC / 0x7FE0 | flash-tool stamps | none in firmware | high |
| prog 0x1104F2-0x1105FF | crank schedule tables | CC24 ISR | high |
| prog 0x111100-0x11122F | fault attribute tables (chained fault 0x111100, freeze-frame code 0x11113C, status-word index 0x111178, Renault display code 0x11119D, monitor type 0x1111C2, scan list 0x1111E7), jump-table pool 0x111224 | DTC engine | high |
| prog 0x1113E0-0x1117F3 | RDLI source-address pool (0x53DE = constant-0 pad) | 0x122BD4 | high |
| prog 0x111A28 / 0x111A70 | memory windows, read through DPP1 (`mov r9,#0x5A28` / `#0x5A70`): 9 RAM windows {E000+5D0, E62E+150, E780+14, E7AC+14, E7C0+40, EF00+100, F686+4F4, FD10+E8, FDFA+4} and 4 flash windows {108000+0E, 10805E+2DA2, 110000+0E, 1104F0+2FB10}; an allow-list (`diag_mem_range_check` returns 0 inside a window) | 0x124272, 0x124138 | high |
| prog 0x111B42 | output-stage / fault-reaction table (22 × 34 B) | 0x1287A8 | high/med |
| prog 0x1120F6-0x11227B | fault → adaptive-clear tables; aging-counter block start/end tables (19 pairs) | 0x129FC8, 0x138E5E/0x138ED4 | high |
| prog 0x1120D6-0x1120F5 | two 16-byte immobilizer lookup tables (function level only, §12) | 0x13C7E4 | med |
| boot 0x27A-0x3D7 | boot KWP command table, SID→sub-table map, K-line init jump table, ASC0 rx/tx state tables | boot | high |
| boot 0x3D72-0x3FFF | ECU-ID records and strings (`S110140011A0`, `S120151001B0`, `FOIX`, `866050087`…) | boot 0x9B0 | high |

---

## 11. Non-volatile storage (EEPROM emulation)

- File 0x4000-0x7FFF = 2 banks × 8 sub-pages of 1 KB. Each written sub-page is a complete snapshot:
  `[u32 counter][blocks][u16 CRC][discrete records…][…FF…][u32 footer = 0x5CB4A746 − counter]`.
  Newest = highest counter (here sub-page 0x4000, counter 0x1A91). (high)
- Blocks (descriptor 0x111F4E): **0xE61E (352 B, adaptations)**, 0xFDD0 (42 B, DTC/counters), **0xE780 (32 B,
  shared block)**, 0xFDFA (2 B status), **0xE7C0 (64 B, sensor/fuel adaptives)**. Fast power-down subset
  0x111F72 = first two blocks.
- **0xE780 is a shared 32-byte NVM block, not immobilizer-only** (correction to an earlier NVM note):
  0xE780/0xE781 = the block's own checksum word; 0xE786-0xE791 = learned idle-stepper step positions (CC19);
  **0xE795-0xE79D = the immobilizer bytes** (code count, aux, disabled-mode mirror, stored code + one's-complement);
  0xE79E/0xE79F belong to another adaptation subsystem. The immobilizer also keeps two optional key-counter records
  (word + mirror at +4) in the discrete-record area; both are 0xFF (unwritten) in this image. Detail: §12 ().
- Routines (export names are swapped, ERRATA rows "FIRMWARE §11 routines" and "names 0x1192B0 …"): 0x1192B0
  (`nvm_restore_all`) **writes** a snapshot, 0x1197E0 (`nvm_save_all`) **reads** one, 0x137CE8 (`nvm_powerdown_save`)
  is the **start-up load**; page scan 0x119CAC, discrete records `eep_write_word` 0x119BAC / `eep_record_present`
  0x12260A (word + mirror at +4).
- Health bits in 0xFD58: 0x1000 CRC OK, **0x2000 virgin = both banks blank**, **0x4000 no valid snapshot** (blank or
  footer mismatch). (high, traced 2026-12-08)
- **Blank EEPROM (after any boot-loader erase `31 81`, which always erases 0x4000-0x7FFF), traced 2026-12-08
  (high):** `init_main` → `init_engine_sw` runs the start-up load 0x137CE8 before `init_modules_list1`. The reader
  0x1197E0 finds both banks blank and sets 0xFD58 bits 13 + 14 (0x119830); the start-up load then clears the
  adaptation block 0xE61E (`nv_clear_e61e`) and bank B. Modules that test these bits start from defaults on that
  first key-on. The immobilizer treats it as virgin and learns the code the UCH sends (no special payload, no
  warning lamp on this path; detail in §12 and `subsys/immo_full.md`). The writer 0x1192B0 handles two blank banks by writing the
  first snapshot at 0x4000. **The engine does not run on that first key-on**: the learn path never reaches the
  immobilizer's authorise routine. The learned code is persisted at shutdown: power state 3 of `pwr_state_machine`
  0x128BAA runs the writer for the full group once the RAM checksum (0xE780 + sum 0xE7C0..0xE7FF = 0x539C) holds,
  and the virgin start-up re-initialises that checksum. **Procedure after a boot-loader flash: key on for a few
  seconds, key off until the main relay drops, then key on and start.** (high; detail in §12 and `subsys/immo_full.md`)

---

## 12. Immobilizer

Full decode: [subsys/immo_full.md](subsys/immo_full.md) (names in `names/immo_full.json`). Summary, purpose and I/O
only; no key value, no handshake algorithm and no bypass is given here or there.

**Line and frame.** A fixed code arrives from the Renault/Dacia UCH body computer on one wire, ECU port **P2.10**,
timed-sampled by **CC27** (`immo_line_sample_isr` 0x116D18, interval CC27 += 0x401 ≈ 4.1 ms) into the shift register
0xF89C — software sampling, not a UART. Task 10 (0x138732) runs `immo_frame_decode` 0x121BA4: it waits for a sync
pattern of nine 1-bits, then assembles the payload into `immo_rx_code` 0xE5D4; `immo_get_bit` 0x122570 turns three
line samples into one bit by majority vote (noise-robust). (high)

**Compare / learn.** `immo_state_machine` 0x1219C0 (task 0x1389E6) and `immo_key_on_manager` 0x122066 run the
per-key-on handshake and compare; `immo_learn_compare` 0x122292 learns a code only when two consecutive receptions
are identical and the code is not a reject sentinel (cal 0x3000 = 0x7000, 0x3002 = 0x7FFF, 0x7FF0, 0). Virgin
(`0xFD58` bit 0x2000) or error (bit 0x4000) state triggers relearn — the dealer "virginize → marry" path. The stored
code and its one's-complement live in the shared NVM block 0xE780 (bytes 0xE795-0xE79D, see §11); the value itself is
not transcribed. (high)

**Authorisation (three redundant forms + anti-tamper).** The decision is held three ways so a single flipped RAM bit
cannot force it: `engine_authorize_flags` 0xFDFC bit0, `immo_flags` 0xFD0E bit 0x10 (= copy in `immo_status_word`
0xFD6E bit 0x400), and a coded mirror pair 0xE7A0/0xE7A1 ({1,2} locked, {2,3} authorised). `immo_set_authorized`
0x12247C / `immo_set_locked` 0x122492 set them together; `immo_authorize_integrity_check` 0x121DDC (run from
start-up load 0x137CE8 (export name `nvm_powerdown_save`, ERRATA) and 0x138210) faults if the coded mirror and the plain flag disagree. Master option:
cal 0x341 bit5 — **0 = immobilizer active**, as in this image. (high)

**What is inhibited (positive-enable design).** The live engine gate is `immo_flags` bit 0x10, read through
`FUN_121B9C` by the crank/run state machine `FUN_1296FC` (task 9). While not authorised, that state machine never
sets `immo_status_word` bit 0x8000 — the fuel-pump-enable latch (`pump_relay_logic` 0x128EE8 energises the pump only
with FD6C.0x80 **and** that bit) — and the crank state 0xE35C never advances to the run value 0x20. So nothing is
actively "cut"; the pump-enable and the crank-to-run transition are only reached on authorisation, which is harder to
defeat than a single injector-kill branch. The anti-tamper flag `0xFDFC`/`immo_status_word` bit 0x400 and the getter
`immo_is_authorized` 0x124306 feed **diagnostics only**. (high)

**Lamp.** `FUN_128658` (task 9) blinks telltale-request bit 0xFD70.0x100 while unauthorised and RPM is in a window;
the chain 0xFD70.0x100 → FD62.2 → FDB0.2 reaches an output-staging word (physical pin not isolated). A separate fault
telltale FD70.0x10 is raised on EEPROM-error relearn. (med)

**Donor-ECU repair** (owner's own unit, factual): a replacement ECU runs this car only if its stored code matches
what this car's UCH sends (copying the code alone does not bypass the per-start handshake), or if it is virgin and
relearns on a stable double-read, or if cal 0x341 bit5 is set to disable the immobilizer (which also changes the
calibration checksum). The key-counter records and the coded mirrors are not independent obstacles. (immo_full.md §9)

---

---

## 13. Boot loader, K-line driver, security access, checksums

### 13.1 K-line physical and link layer (shared by boot and application)
- ASC0, **10417 Bd**, half-duplex on one K-line. RX/TX state machines 0x3406/0x35AA (tables 0x3BA/0x3C8).
- **5-baud init** (`kline_init_sm` 0x1E0C, sampling P3.7): accepted address bytes **0x7A** (sets `kline_proto_flags`
  0xFDFE.0), **0xFA** (.1) and **0x33** (.2, ISO/OBD, only when FD06.4 is clear). The ECU answers **0x55**, then key
  bytes **KB1 = 0xD0** (0xE9 for address 0x33) and **KB2 = 0x8F**, then expects the inverted KB2 and replies with the
  inverted address. Only 5-baud init is accepted; `kline_init_sm` is the whole link-layer state machine. (high; the
  handshake works on the car with `projects/logger/` and the dumper tools)
- **Header** (`asc0_rx_hdr` 0x3474): format byte with the length in its low 6 bits (1..63; no separate length byte),
  source address **0xF1** required; physical mode needs `fmt & 0xC0 = 0x80`; functional/OBD mode (flags.2) needs
  `fmt & 0xC0 = 0xC0` and target **0x33**. Then data and a trailing checksum. Request bytes are stored in the shared
  cells from 0xFC1D. Timing: P2/P3 constants 30 ms / 200 ms / 2000 ms (inter-byte and idle timeouts). (high)
- In the running application the K-line is serviced by task 11 (→ 0x1E0C) and the request is handed to
  `kwp_service_dispatch` through call-back 0x110472[1]. (high)

### 13.2 Boot-mode KWP2000
Dispatcher `kwp_boot_service_dispatch` 0x4B8: service table 0x36A (8 × {SID, count, far pointer}) → 6-byte entries
{sub-function, flags, length, pad, handler}; flags bit 0 boot-only, bit 1 wildcard, bit 2 hand to the application,
bit 3 no length check. Grants: level 1 = FD0A.1, level 2 = FD0A.8 (§13.3). (high; every row except `34`/`31 81`/`31 82`
used on the car 2026-12-07/08)

| Request | Handler | Function | Needs |
| --- | --- | --- | --- |
| `21 80` | 0x0816 | LID 0x80 identification | — |
| `21 F0`–`FF` | 0x089C | programming history (48-byte records at 0x3D74, §14.6) | — |
| `21 9A`–`9C` | 0x09B0 | boot ID strings (0x3F00–0x3FE5) | level 2 |
| `27 81` / `27 FD` | 0x0B02 | request seed, level 1 / 2 | — |
| `27 82` / `27 FE` | 0x0BF8 | send key, level 1 / 2 | the seed request |
| `31 81 81` / `31 81 82` | 0x0CD4 | erase calibration (+ EEPROM area, always) / + program; job 0x1368 | level 1 |
| `31 82 00` / `01` | 0x0D6A | start / poll the flash CRC check (0x2810) | — |
| `31 FA 00` | 0x0E06 | check the RAM image ('MT' + CRC-16/A001) and run it at 0xE014 | level 2 |
| `34 81` / `34 82` | 0x0EDA | write ≤ 48 bytes to calibration / + program (erased area only) | level 1 |
| `34 83` | 0x0FCA | programming record + cal 0x7FF2 = 0xF0 (after a passed CRC check) | level 1 |
| `34 88` | 0x10CA | security parameter word | level 1 |
| `35 80` | 0x115C | read ≤ 48 bytes of calibration / program | level 1 |
| `3D 00` | 0x1258 | write ≤ 48 bytes to RAM 0xE000–0xE1FF | level 2 |
| `82` / `3E` | 0x133C / 0x134E | stop communication / tester present | — |

**Erase groups** (`boot_flash_erase_group` 0x07E0, high): 0 = calibration 0x8000-0xFFFF (clears cal 0x7FF2 first),
1 = EEPROM area 0x4000-0x7FFF, 2 = program 0x10000-0x3FFFF. A group that is already blank is skipped.
`boot_flash_region_erase` 0x2D1A erases a group sector by sector: unlock bytes FCD0/FCD1 = 0x65/0xAC, then
`boot_flash_erase_args` 0x27FC with r12:r13 = sector address (group 1: 0x4000, 0x6000; group 2: 0x10000, 0x20000,
0x30000, each separately), result in FD06.1 after each sector (high, disassembly). The erase job
`boot_job_erase_flash` 0x1368 always runs groups 0 and 1, and adds group 2 for `31 81 82`. The handler 0x0CD4
accepts only options 0x81 / 0x82 (0x01 = status poll; others NRC 0x12). **No boot request erases only the EEPROM area,
and none erases calibration without it.** An EEPROM-only erase would need own code run through the level-2 RAM loader
(`3D` + `31 FA 00`).

**Write-path wire formats** (handlers traced 2026-12-08 and run in the boot-code emulator with a flash model, high):

| Request | Format and answers |
| --- | --- |
| erase | `31 81 81 F0 5A` / `31 81 82 F0 5A`: the two last bytes become the flash write key FCD2/FCD3 (job 0x1368); every later flash write checks F0/5A after programming and software-resets otherwise (0x2E70). Status `31 81 01` → `71 81 s`, FCB0: 1 running, 2 done, 4 calibration/EEPROM failed, 8 program failed |
| write | `34 81 AH AM AL N <N data> C_lo C_hi`, 1 ≤ N ≤ 48, AH:AM:AL = file offset, C = ~CRC-16/X.25 over the frame before it (the boot checks the residue 0xF0B8). Address classes (`boot_addr_range_valid` 0x2DBA): calibration 0x8000-0xFFEF, record area 0xFFF0-0xFFF7, program 0x10000-0x3FFFF (`34 82` only). Calibration needs FD0A.2 (calibration erased). **`34 82` writes when FD0A.3 (program erased) or FD0A.2 is set**: with FD0A.3 clear the handler falls through to the FD0A.2 test (0x0F54-0x0F66), so once the calibration is erased the boot also programs into a non-erased program sector (AND-only, then compares: `74 04` on mismatch). Answers `74 02` written, `74 04` flash write failed, `74 0A` frame CRC bad. No blank or read-back check per write: flash only clears bits |
| check | `31 82 00` → `71 82 01`, then the boot loop's background checker 0x2810 (one byte per pass) verifies boot, program and calibration stamps (§13.4); `31 82 01` → `71 82 s`, FCB1: 1 running, 2 pass, 4 calibration bad, 8 program bad. Starting it clears FD0A.2/.3 (no more writes); a pass sets FD0A.5 |
| record | `34 83 00 00 00 30 <48-byte record> C_lo C_hi` (same frame CRC), needs FD0A.5: writes the next free slot of 7 at boot 0x3DA4 in two 24-byte halves, then the 0x5C marker at byte 45, then cal 0x7FF2 = 0xF0 → `74 02`. All 7 slots used: no record, cal 0x7FF2 = 0xF0 anyway → `74 08`. A failed half: marker 0x00 → `74 04`. The 0xF0 is written by `boot_mark_programmed` 0x07BC: `boot_flash_write_byte` 0x0732 (0x10FFF2, 0xF0), FD0A.5 cleared, write key FCD2/FCD3 zeroed, then the `74` answer; nothing in it depends on the record (high, disassembly) |

The flash primitives 0x269C (sector erase) and 0x24CC (program) copy their RAM routines to **0xE000-0xE137** and zero
that range afterwards (high): RAM code loaded with `3D` that calls them must live above 0xE138. The calibration CRC
starts at cal 0x005E, so cal 0x0000-0x005D (the header and ident) is covered only by a read-back.

### 13.3 Security access
Request seed `kwp_security_request_seed` 0x0B02, send key `kwp_security_send_key` 0x0BF8 (positive SID 0x67).

| Level | Seed / key | Expected key computed by | Grant | Unlocks |
| --- | --- | --- | --- | --- |
| 1 | `27 81` / `27 82` | `kwp_key_calc_lvl1` 0x1476 (uses the key constant at boot 0x3D72) | FD0A.1 | read, erase, write, programming record |
| 2 | `27 FD` / `27 FE` | `kwp_key_algo` 0x1714 (`crc16_a001`, xforms 0x18B4/0x1900/0x194C) | FD0A.8 | RAM download + run, boot ID strings |

- The seed comes from `kwp_get_seed` 0x13F2: the 1 ms counter and the per-unit seed constant at boot 0x3DA2 (the
  CRC word of programming record 0, readable with `21 F1`, §14.6). The expected key is computed at seed time.
- Both algorithms are implemented in `../../projects/security_verifier/` and accepted by the car (§18 items 13–14).
- A wrong key writes 0x00 to cal 0x7FF0 and starts a retry delay (~1.25 s, up to ~10 s). After an accepted seed
  request FD0A.0 blocks further seed requests until power-off.
- In the application, SID 0x27 is passed to these boot handlers through permission gates: `27 81` via 0x124220
  (only before the immobilizer authorises), `27 FD` via `kwp_lvl2_seed_gate` 0x12423C (no immobilizer condition).
  An accepted seed request moves the ECU into the boot loop. (high)

**How the boot loader is reached from a running ECU** (high, traced 2026-12-08). There is no K-line listener of the
boot's own while the application runs, and no listening window at power-on: `boot_decide` 0x19C2 jumps to the
application as soon as cal 0x7FF2 ∈ F0..FE (§3). The K-line code is boot code, but only the application runs it:

| Step | Who | Where |
| --- | --- | --- |
| ASC0 set up | application init calls the boot routine | `init_main` → slot 0x21A → 0x1D78 |
| RX/TX interrupts | boot ISRs | traps 0x2A/0x2B → `asc0_rx_isr` / `asc0_tx_isr` |
| link layer polled | application scheduler, **task 11** | 0x11BC96 → slot 0x212 → `kline_init_sm` 0x1E0C |
| request dispatch | boot dispatcher | `kwp_dispatch_request` 0x416: application services → 0x110472[1] `kwp_service_dispatch`; SID 0x27 stays in boot code |
| seed permission | application gate | 0x110472 call-backs: 0x124220 (`27 81`), 0x12423C (`27 FD`) |
| handover | boot | `kwp_security_request_seed` 0xB02: seed sent, outputs to safe state (0x110472[5] 0x118624), then `boot_main_loop()`, which never returns |

So the boot loader is reachable only while the application gets as far as the scheduler with task 11 running and
the permission gate answering. Fatal traps only count (0xE62E-0xE631) and `srst`; there is no "failed starts → stay
in boot" fallback. An application that is marked valid but crashes or hangs before that point can only be recovered
on the bench (C167 bootstrap loader, BSL strap, or a programmer).

### 13.4 Checksums
- `crc16_a001` 0x2BD2 (CRC-16/ARC poly 0xA001 reflected), `crc16_a001_byte` 0x2C22, `crc16_ccitt` 0x6CC (poly
  0x8408, init 0xFFFF, download blocks). Both re-implemented and verified bit-exact (diag_comm_boot.md §4). (high)
- **Checksum RoutineControl** 0xE06: tester supplies range + expected CRC (signature `'MT'` at 0xE012) → A001 CRC →
  positive 0x71 or NRC 0x22/0x40.
- ~~Nothing is checked at run time~~ (wrong, ERRATA rows "FIRMWARE §2.1, §13.4" and "FIRMWARE §13.4"): the
  background checker `cks_bg_verify_step` 0x2810 (1 byte per call; boot loop and, started by the application, at
  run time; also `31 82`) checks three CRC-16/A001 stamps. A mismatch posts self-test faults 0x38/0x37/0x36 and fails
  `31 82`; it does not block start-up (only cal 0x7FF2 ∈ 0xF0..0xFE does). The bank-end words `9B CA DB 00` are
  tool marks, not checked. E2 values, each recomputed (high):

  | Area | Range | Stamp | Init (CRC start) | Defined by |
  | --- | --- | --- | --- | --- |
  | boot | 0x0000-0x36BD | boot 0x3EF4 = **0x2716** (E3 0x3229) | 0x3041 = ASCII `A0` at boot 0x3FE6 (far ptr prog 0x110442) | boot record 0x3EF4 {stamp, start 0x3EF8, end 0x3EFC}; start 0xFFFFFFFF = no boot check (E4 image) |
  | program | 0x110210-0x11FFFF, 0x120000-0x12FFFF, 0x130000-0x13FFFF | 0x110010 = **0x2FBA** | word at 0x110070 | segment table 0x110012 (ptr 0x11043A) |
  | calibration | 0x10805E-0x10FFCF | cal 0x7FE0 = 0xF5FF (car **0x0816**) | cal word 0x005A | descriptor cal 0x7FE0 (ptr 0x11045E) |

  The boot range stops at 0x36BD, so the per-unit data above it (key constant 0x3D72, programming records 0x3D74+,
  ID strings) can differ between units with the same stamp: the donor ORI has 0x2716 too (2026-12-08). The car's
  boot block has not been read.

---

## 14. Application diagnostics — KWP2000 / OBD-II service and identifier map (logger basis)

Verified against the image bytes for this write-up (LID table 0x111840 dumped directly). Detail and every field:
q_kwp_app.md.

### 14.1 Dispatchers and services
- **KWP2000 enhanced** `kwp_service_dispatch` 0x122868, table **0x1117F8** (12 × 6 B `{SID, access, far handler}`),
  physical addressing, tester 0xF1. Positive SID = request + 0x40; negative = `7F <SID> <NRC>`
  (NRC 0x11 not supported, 0x12 sub-function/out of range, 0x21 busy, 0x22 conditions not correct, 0x78 pending).
- **OBD-II** `obd_service_dispatch` 0x124342, table **0x111A90** (functional address 0x33).

| SID | Service | Resp | Handler | Access byte | Notes |
| --- | --- | --- | --- | --- | --- |
| 0x10 | StartDiagnosticSession | 0x50 | 0x122C1E | 0x0F | sessions **0x80, 0xA0, 0xB0, 0xC0** (0x80 only after fast-init/KWP) |
| 0x11 | ECUReset | 0x51 | 0x123634 | 0x0F | sub-table 0x111910 |
| 0x14 | ClearDiagnosticInformation | 0x54 | 0x1235A8 | 0x8F | `14 FF 00` all / `14 00 00` group |
| 0x21 | ReadDataByLocalIdentifier | 0x61 | 0x122C96 | 0x0F | §14.2 |
| 0x2C | DynamicallyDefineLocalId | 0x6C | 0x122FA8 | 0x0F | 0xE0: one LID; 0xE1: ≤ 12 address items (window-checked → locked here) |
| 0x30 | InputOutputControlByLocalId | 0x70 | 0x1238D0 | 0x4F (immo-gated) | LIDs 0x80-0xA8, 0xB5; ctrl 00 force / 01 return / 11 default |
| 0x31 / 0x32 | Start / StopRoutineByLocalId | 0x71 / 0x72 | 0x123706 / 0x123816 | 0x0F | RIDs 0xA0-0xA6 (actuator tests, 0xA3 adaptation reset); per-RID access §14.4 |
| 0x3B | WriteDataByLocalId | 0x7B | 0x123406 | 0x0F | LID 0x81 = ECU-ID staging record (written to flash at power-down) |
| 0x3D | WriteMemoryByAddress | 0x7D | 0x123324 | 0x4C | len 1-6; range check `kwp_check_mem_access` 0x124138 with r15 = 1: inside a RAM or a flash window of prog 0x111A28 / 0x111A70 (§10); access 0x4C: **only while the immobilizer has not authorised the engine** (bit 6, the key-on window of §18 item 15). Not tried on the car (med) |
| 0x3E | TesterPresent | 0x7E | 0x1229DC | 0x8F | no parameter |
| 0x82 | StopCommunication | 0xC2 | 0x1229B8 | 0x8F | |

No SecurityAccess, no ReadMemoryByAddress (0x23), no ReadDTC (0x17/0x18) in the application. **Access byte** (same
format in the LID, RID and IO tables):

| Bits | Meaning | Checked by |
| --- | --- | --- |
| 0-3 | session mask | `kwp_session_permitted` 0x122A74 (NRC 0x11 or 0x12 by service) |
| 5 (0x20) | **refused while the ignition is on (FD6C.7) and `immo_is_authorized` = 1** | `kwp_immo_access_check` 0x1241C0 |
| 6 (0x40) | **allowed only while the immobilizer has not authorised the engine** (`immo_is_authorized` 0x124306 = 0) | `kwp_immo_access_check` 0x1241C0 |
| 7 | allowed in the boot session | dispatcher |

The gate returns "allowed" when `immo_is_authorized` is 0 (asm 0x1241CC-0x1241D8). **Whether that getter's flag
FDFC.0 means "authorised" or "protected" is open (§18 item 16)**; the readings below assume "authorised". A refused request gets NRC 0x22. The getter reads FDFC.0 (E798.0 when cal 0x341 bit5 disables the
immobilizer) and writes nothing. So bit-6 requests work before the immobilizer accepts the UCH code after
ignition-on and whenever FDFC.0 is clear (wrong or no code, virgin ECU). How long FDFC.0 stays set is not visible in any
LID: FD6E.10, which the code sets and clears together with FDFC.0, reads 0 in every car log, also while the engine
runs (§18 item 16). Bit 6 is set on `3D` (0x4C), `30` (0x4F), the 0xE0 record (0x4C) and RIDs 0xA0, 0xA2, 0xA3, 0xA4,
0xA6 (§14.4). The `27 81` gate 0x124220 uses the same test, and the car answered `27 81` only at ignition-on (§18 item
13). Purpose: services that change the ECU's state run only while the engine cannot start. (high for the logic; med
for the purpose) **All live-data LIDs use access 0x0F: readable after `10 xx` with only TesterPresent keep-alive, no
security access.** (high)

### 14.2 ReadDataByLocalIdentifier map
Request `21 <LID>` → `61 <LID> <data>`. Each record `{LID, access, len, ptr}` points at `len` 16-bit source addresses;
the ECU returns **one byte from each**. A word variable therefore appears as **high byte first, then low byte**
(e.g. `E445 E444` = RPM word, big-endian on the wire). Valid LID ranges: 0x80, 0x81, 0x82, 0x90-0x9F, 0xA0-0xCF,
0xE0-0xE1.

| LID | Len | Bytes in response order (after `61 <LID>`) |
| --- | --- | --- |
| 0x80 | 24 | cal 0x235C-0x2371 (ASCII ID field), 2 × 0 |
| 0x81 | 19 | application ID 0x110110 (VIN + 3 bytes) — only if 0x110123 = 0x5C |
| 0xF0–0xFF | 24 | boot programming history (boot handler `kwp_rdlid_prog_history` 0x089C, served in application mode too, no SecurityAccess): F0/F1 = bytes 0–23 / 24–47 of record 0 (factory, boot 0x3D74), F2–FF = halves of the newest-n records (NRC 12 past the last one). §18 item 13 |
| 0x82 | 19 | cal 0x2543, cal 0x2542, status block 0xE089-0xE099 |
| **0xA0** | 7 | FD91 FDDB FD90 FDDA FD93 FDDD FD70 |
| 0xA1 | 20 | FD7C FD7D FD7E FD92 FDDC FD81 FD82 FD83 FD95 FDDF FD86 FD87 FD88 FD94 FDDE FD8B FD8C FD8D FD97 FDE1 |
| **0xA2** | 18 | FD6C FD6D FD6E FD6F FD7A FD91 FDDB **E445 E444** (rpm) **E26F** (MAP) **E270** (TPS) **E15E** (O2 up) **E15D** (O2 down) **E226** (coolant) **E227** (IAT) **E280** (battery) E3AF **E0EC** |
| **0xA3** | 14 | FD6C FD6D FD6E FD6F FD7A FD90 FDDA FD93 FDDD **E445 E444** **E281** (speed km/h) **E078** (A/C torque est.) **E2CE** (A/C pressure/2) |
| **0xA4** | 16 | FD71 FD72 FD73 FD6E FD6F FD7C FD7D FD7E FD92 FDDC **E445 E444** E3D9 **E533 E532** (injector pulse, 4 µs) **E0FB** (advance cyl k0) |
| 0xA5 | 13 | FD71 FD72 FD73 FD6E FD6F FD81 FD82 FD83 FD95 FDDF E445 E444 E3D9 |
| **0xA6** | 17 | FD71 FD72 FD73 FD6E FD6F FD86 FD87 FD88 FD94 FDDE E445 E444 E3D9 E0C5 E31D **E15E E15D** |
| 0xA7 | 17 | FD71 FD72 FD73 FD6E FD6F FD8B FD8C FD8D FD97 FDE1 E445 E444 E3D9 E38D E3AD **E3AC** (idle target rpm) E22D |
| 0xA8 | 8 | FD6E FD6F FD6C FD6D FD71 FD72 FD73 FD78 |
| **0xA9** | 24 | **E445 E444 E280 E26F E270 E226 E227 E15E E15D E281** **E6C1** (TPS closed learn) **E7F8** (255−baro) E3AF **E12B** E7C5 E7C4 E7C7 E7C6 E7C9 E7C8 E7CB E7CA E7CD E7CC |
| **0xAA** | 12 | E445 E444 E3D9 **E7E0 E7E1** (lambda trims) **E533 E532** **E0FB** E0C5 E31D E36F E36E |
| 0xAB | 10 | E445 E444 E3AD E3AC E391 **E7CF** (idle adaptive) E38D E685 E683 E684 |
| 0xAC | 4 | FD7F FD84 FD89 FD8E |
| 0xAD | 22 | FD74 FD75 FD76 FD77 FD79 FDA3 FDF1 FDF3 E4BD E4BC E1DB E1C5 E1C2 E1C3 E1C4 E479 E17F E1C7 E421 E423 **E70D E70C** (distance with MIL, km) |
| 0xAE | 12 | cal 0x33E, E0A3, E0A4, cal 0x343, cal 0x33F, cal 0x341, E6BB E6BC E70B E709 E707 E68B |
| 0xAF | 21 | DTC status words: FD9D FDE5 FDE7 FD9C FDE4 FDE6 FD9F FDE9 FDEB FD9E FDE8 FDEA FDA1 FDED FDEF FDA0 FDEC FDEE FDA2 FDF0 FDF2 |
| 0xBD | 24 | 8 × 0, E09D, 0, E63B E63C E63D E681 E680, 9 × 0 |
| 0xC6 | 10 | E6F1 E6F0 E6F5 E6F4 E6F3 E6F2 E6F7 E6F6 E6F9 E6F8 |
| 0xC7 | 18 | E721 E720 E723 E722 E6E5 E6E4 E6E9 E6E8 E6ED E6EC E311 E310 E6E7 E6E6 E6EB E6EA E6EF E6EE |
| 0x90 | 24 | (session-restricted, access 0x08) E643-E649 E6CF E6CE E6CD E6CC FD7B, 12 × 0 |
| 0x91 | 24 | (0x08) E6C7 E6C6 E6C5 E6C4 E6CB E6CA E6C9 E6C8 E705 E704 E703 E702 E7C3 E7C2 **E631** E682 **E630** **E62E E62F** (reset counters) E686 E64E E642 E64C 0 |
| 0x92 | 24 | (0x08) FDDB FDDA FDDD FDDC FDDF FDDE FDE1 FD91 FD90 FD93 FD92 FD95 FD94 FD97 FDE2 FD98 FDE0 FD96, 6 × 0 |
| 0x93 | 24 | (0x08) FDB7 FDB6 (debounced P2 inputs), 22 × 0 |
| **0x94** | 24 | (0x08) **F8B3 F8B2** (VSS period) F8AF F8AE F899 F898 **F9D9 F9D8 F9D7 F9D6** (180° period, u32) **FDCB FDCA** (sync status) F9E3 F9E2, 10 × 0 |
| **0x95** | 24 | (0x08) **raw ADC words ch15 → ch4**, each hi,lo: F97B F97A … F991 F990 |
| **0x96** | 24 | (0x08) raw ADC ch3 → ch0 (F993 F992 … F999 F998), E597 E596, 14 × 0 |
| 0x97 | 24 | (0x08) F8DB F8DA F8DD F8DC F8DF F8DE F8DB F8DA F8DD F8DC F86F F86E F927 F926 F925 F924, 8 × 0 |
| 0xE0 / 0xE1 | var | dynamically defined (SID 0x2C); 0xE0 record is immobilizer-gated (access 0x4C) |

Access-0x08 records (LIDs 0x90-0x97) need **session 0x80**. The session table 0x1117F4 is `{C0, B0, A0, 80}` and
`kwp_svc_session_control` 0x122C1E sets `kwp_session_mask` = `1 << index`, so 0xC0 → 0x01, 0xB0 → 0x02, 0xA0 → 0x04,
0x80 → 0x08. Access 0x0F records are therefore readable in all four sessions, and 0x08 records only in 0x80. The
handler refuses `10 80` (NRC 0x11) unless `kline_proto_flags` bit0 is set; the 5-baud init with address 0x7A sets
that bit. Setting the mask is the handler's only effect, so changing session has no side effect. (high for the
mapping from the code; confirm on the car: `10 80`, then `21 95`. A refused LID returns `7F 21 22`.) Logger use:
`../projects/logger/LOGGER_DESIGN.md` §2.

Unit-confirmed cells: rpm word E445:E444 (rpm), E26F MAP (§8.2 kPa formula), E270 TPS (/2.55 %), E15E/E15D
(× 9.77 mV), E226/E227 (0.625·x − 40 °C), E280 battery (V = 8 + x/32, §8.2), E281 km/h,
E532:E533 pulse (word, 4 µs — note order E533 then E532 = big-endian), E0FB advance (0.375·x − 23), E7E0/E7E1 trims
(128 neutral), E6C1 TPS raw/4. Cells left without units (E3AF, E0EC, E3D9, E0C5, E31D, E36E/F, E391, E685/3/4, E22D,
E597/6): log them against known conditions to scale (§18 item 7).

### 14.3 OBD-II modes (table 0x111A90)
| Mode | Resp | Handler | Content |
| --- | --- | --- | --- |
| 01 | 41 | 0x12451C | PIDs 00 (mask cal 0x2D6 = 0x9E3EB810), 01, 04, 05, 06, 07, 0B, 0C, 0D, 0E, 0F, 11, 13, 14, 15, 1C (=0x06 EOBD), 20 (mask 0x80000000), 21 |
| 02 | 42 | 0x1247DE | freeze frame 0 (mask cal 0x2E2 = 0x7E380000): 02 (DTC), 03-07, 0B-0D from 0xE68C-0xE691/0xE70E/0xE710 |
| 03 | 43 | 0x124900 | stored DTCs, 3 per frame (multi-frame) |
| 04 | 44 | 0x124946 | clear DTCs + freeze frame (refused with NRC 0x22 while immobilizer status bits say so) |
| 06 | 46 | 0x124972 | OBDMID mask cal 0x2E6 = 0xC0000000 |
| 09 | 49 | 0x124A82 | InfoType 02 VIN (from 0x110110), 04 CALID / 06 CVN (cal 0x2372-0x238B) |
| 3E / 82 | 7E / C2 | | tester present / stop |

PID formulas used by the ECU: 0x0C = E438·4 (2 bytes); 0x0E = round(0.75·E100) + 82; 0x05/0x0F = 0.625·raw (the
−40 offset is the OBD definition); 0x0B = round(E26F·92/256) + 10 kPa; 0x14/0x15 = raw·125/64 (×0.005 V);
0x04 = 0xE09E; 0x0D = E281; 0x11 = E270; 0x21 = E70D:E70C.

**Open:** the auxiliary OBD transmit queue (`0x11A9D2`, descriptors 0xF7C0/0xF7D8) is gated by cal **0x033C bit 0 =
0** in this calibration. The mode handlers still fill the shared response buffer, but whether a generic scan tool
gets OBD answers on this build must be tested (§18 item 8). The KWP path does not depend on it.

### 14.4 Routines and IO control
RIDs (table 0x111930): 0xA0 4-channel actuator self-test (FDC6.0-3; stoppable), 0xA1 (FD1E.5), 0xA2 (FD16.3 →
ack FD74.3), 0xA3 (FD16.7 + adaptation reset), 0xA4 (needs engine sync, FD16.14), 0xA6 (FD16.4). Request `31 <RID> [arg]` →
`71 <RID> <result>` (1 running/ok, 2 not complete, 0x21 busy).

**Routine tables** (high). Start: `kwp_svc_start_routine` 0x123706, table 0x111930, 6 entries of 10 bytes. Stop:
`kwp_svc_stop_routine` 0x123816, table 0x11196C, one 8-byte entry (RID 0xA0, access 0x4F, mask 0x03, handler 0x123B4E).

| Byte | Field | Checked by |
| --- | --- | --- |
| +0 | RID | dispatcher |
| +1 | bits 0-6 = request length; bit 7 = option byte 0x01 also accepted (else only 0x00) | dispatcher (NRC 0x12) |
| +2 | access byte (§14.1) | session bits: dispatcher (NRC 0x11); bits 5/6: the handler (NRC 0x22) |
| +3 | start mask, option 0x00 | handler: `diag_immo_status_bits` 0x124186 AND mask must be 0 (NRC 0x22) |
| +4 | mask for option 0x01 | same |
| +6 | far handler | `os_far_call` |

| RID | +1 | Access | +3 | +4 | Handler |
| --- | --- | --- | --- | --- | --- |
| 0xA0 | 0x83 | 0x4F | 0x03 | 0x00 | 0x123A9C |
| 0xA1 | 0x03 | 0x2F | 0x04 | 0x04 | 0x123BC6 |
| 0xA3 | 0x83 | 0x4C | 0x03 | 0x00 | 0x123C66 |
| 0xA4 | 0x83 | 0x4F | 0x08 | 0x00 | 0x123D04 |
| 0xA2 | 0x85 | 0x4E | 0x02 | 0x00 | 0x123DC2 |
| 0xA6 | 0x83 | 0x4E | 0x03 | 0x00 | 0x123E70 |

`diag_immo_status_bits` 0x124186 holds no immobilizer state despite its name. It packs the key state and the run
latch (high, asm): bit0 = FD6E.15 (run / fuel-pump latch set), bit1 = `pwr_key_state` 0xE34C ≥ 2 (after-run or
shutdown), bit2 = 0xE34C < 2 (key on), bit3 = FD6E.15 clear. Mask 0x03 = key on and engine not running; 0x04 = after
key-off; 0x08 = engine running.

**`31 A3 00` = adaptation reset** (`kwp_routine_a3` 0x123C66, high). Conditions: session per access 0x4C, immobilizer
**not** authorised (bit 6), key on and run latch clear (mask 0x03). It sets FD16.7 and calls
`nvm_clear_group_a_full(0)` 0x138100. That function returns the adaptation, DTC and sensor/lambda blocks in RAM to
their defaults and marks them for saving. It erases no flash: the next NVM snapshot stores the cleared values (§11).
Answer `71 A3 02`; refused `7F 31 22`. Immobilizer data are not reset: the helpers in that path that write immobilizer
bytes (`immo_secret_shadow_init` 0x13CFA2, `immo_auth_count_reset` 0x13CE02) act only when FD58.0x2000 (virgin EEPROM)
is set, and `immo_clear_penalty` 0x121FCC with argument 3 clears only the immobilizer fault flags and penalty byte.
No function in the call tree (depth 4) writes the stored code 0xE79A/0xE79C. The routine cannot virginize an ECU.

IO control: 42 channels, table 0x111974, primitives
0x1327E6/0x132834/0x1328A6/0x1328C4; the physical output per channel is med. **These drive actuators — not for a
logger.** Each table entry points (DPP1) to a descriptor `{class|flags, channel, cal pointer}`; `diag_act_runner`
0x1325BE (task 7, 8 ms) toggles the output with on / off times and a cycle limit from the cal descriptor
`{flags, on ticks, off ticks, max cycles}`, and stops when the engine turns. Class 1 = SPI image / port outputs
(`diag_act_force_on` 0x1328DA): channel 0 FDB4.12, 1 FDB4.13, 2 FDB0.3, 3 FDB0.1 (coil flag), 4 **FDB4.8**, 5 FDB4.14,
6 FDB4.10, 7 **FDB4.9**, 8 P8.0, 9 P8.5, 10 FD60.15 path. Lamp channels: `30 94 00 <n>` = class 1 channel 7 (FDB4.9),
`30 9E 00 <n>` = channel 4 (FDB4.8), both with descriptor `00 7D 7D 0A` (1 s on, 1 s off, ≤ 10 cycles); stop
`30 <LID> 11 00` (high for the mapping, 2026-12-20; the lamp behind each bit: §18 item 18).

### 14.5 DTC list
Fault status: four live words **0xFD9C/9E/A0/A2** (index table 0x111178, bit-mask table 0x1121E6), stored (confirmed,
Mode 03) copies 0xFDE4/E8/EC/F0, **MIL page** 0xFDE6/EA/EE/F2 (masked with cal 0x295C, cleared after 3 fault-free
evaluations; E2 has no pending page, ERRATA). LID 0xAF carries words 0-2 and the low byte of word 3 in all three
copies; LID 0xAD bytes 5-7 carry the high byte of word 3. Monitor type 0x1111C2: 0x80 latched, 0x40 memory/debounced, 0x21 sample-now.
Codes from cal **0x2912** (`dtc_get_code` 0x1350CE), sent high byte first. (high, re-read from the image)

| id | Code | Status bit | Type | Meaning |
| --- | --- | --- | --- | --- |
| 0 | P0105 | FD9C.13 | 0x80 | MAP sensor (ch9) |
| 1 | P0120 | FD9C.12 | 0x80 | throttle position (ch4) |
| 2 | P0115 | FD9C.11 | 0x80 | coolant temperature (ch6) |
| 3 | P0110 | FD9C.10 | 0x80 | intake air temperature (ch11) |
| 4 | P0325 | FD9C.9 | 0x80 | knock sensor |
| 5 | P0500 | FD9C.7 | 0x80 | vehicle speed (P2.6) |
| 6 | P0335 | FD9C.6 | 0x80 | crank sensor |
| 7 | P0335 | FD9C.5 | 0x80 | crank sensor (second condition) |
| 8 | — | FD9C.4 | 0x80 | no code |
| 9 | P0600 | FD9C.1 | 0x80 | serial communication (immobilizer link) |
| 10 | P0130 | FD9E.15 | 0x80 | upstream O2 circuit (ch7) |
| 11 | P0136 | FD9E.14 | 0x80 | downstream O2 circuit (ch5) |
| 12 | — | FD9E.13 | 0x80 | no code |
| 13-16 | P0201-P0204 | FD9E.7-.4 | 0x80 | injector 1-4 circuit |
| 17 / 18 | P0351 / P0352 | FD9E.3 / .2 | 0x80 | coil A / coil B primary |
| 19 | P0230 | FDA0.14 | 0x80 | fuel-pump relay circuit |
| 20-22 | — | FDA0.13/.7/.6 | 0x80 | no code |
| 23 | P0443 | FDA0.5 | 0x80 | canister-purge valve circuit |
| 24 | P0135 | FDA0.4 | 0x80 | upstream O2 heater |
| 25 | — | FDA0.3 | 0x80 | no code |
| 26 | P0141 | FDA0.2 | 0x80 | downstream O2 heater |
| 27, 28 | — | FDA0.1/.0 | 0x80 | no code |
| 29 | P0505 | FDA2.7 | 0x80 | idle air control (stepper) |
| 30 | P0130 | FDA2.15 | 0x40 | upstream O2 rationality / ageing |
| 31 | — | FDA2.14 | 0x40 | no code |
| 32 | P0420 | FDA2.13 | 0x40 | catalyst efficiency |
| 33 | — | FDA2.12 | 0x40 | no code |
| 34 | P0301 (P0300-P0304) | FDA2.10 | 0x21 | misfire; exact code chosen by FDD4 cylinder bits |
| 35 | P0302 (P0300-P0304) | FDA2.9 | 0x21 | misfire |
| 36 | — | FDA2.8 | 0x21 | misfire-group companion, no code |

A second id space (60 "fault-report ids", tables 0x111100/0x11113C, engine 0x12A1A4 → 0xE651/0xFDDA words) handles
reporting, freeze-frame capture and adaptive clearing; the 37-entry table above is what the tester sees. The
per-fault monitor function is known for most ids (q_kwp_app §6.4); the "no code" slots and thresholds are best
confirmed by provoking faults (§18 item 9).

**Freeze frame of the second id space** (`dtc_freeze_frame_capture` 0x1227C0, high): at the first reported event it
stores the code from table 0x11113C (indexed by report id) in 0xE643, then E169 (RPM/32), E26C (MAP), E225 (coolant),
E564 high byte (battery), E281 (km/h), E224 (IAT) in 0xE644-0xE649 and the run-time minutes in 0xE6CC/0xE6CE. FDD2.2
latches it: later events do not overwrite it until `diag_counters_reset` 0x122736 (which also zeroes the run-time and
key-cycle counters). It is NVM-saved and served in LID 0x90.

**Catalyst monitor** (`diag_catmon_task` 0x1333D2, state 0xE482; high for the decision, med for the level): with the
car's option byte cal 0x033B = 0x00 the passive method runs. Over the test window the integrator 0xE478 adds
|E15D − E486 high byte| (downstream O2 against its own fast filter) each step, so a cat that stores oxygen keeps the
downstream signal flat and the sum small. At the end the limit 0xE17F = curve cal 0x1801 indexed by the level 0xE184
(filtered modeled load 0xE484 × cal 0x17E9, offset cal 0x17E8). **P0420 (fault 0x20, FD78.13) when E478 >> 8 > E17F**
(0x1339CC). On completion (FD3A.12) the result is stored in NVM: 0xE706 = E478, 0xE68B = E17F, 0xE708 = E184, and
served as OBD **Mode 06 TID 0x02** (value E706 high byte, limit E68B; 0x124A4C). `dtc_catmon_clear_result` 0x1333A6
clears them on a fault clear.

Test entry (states 0x10 → 0x20 → 0x21 → 0x30 → 0x40 → 0x50, `diag_steadystate_window_a/b` 0x133AE6/0x133BC0,
`diag_monitor_master_gate` 0x133CD6). Two window sets: normal driving, and the tester test mode FD74.3 (set from FD16.3
by RID 0xA2 `31 A2`, cleared at init). Values are the car's calibration (= E2).

| Gate | Normal (FD74.3 = 0) | Conf |
| --- | --- | --- |
| once per key cycle | blocked after a completed test (FD3A.12) | high |
| coolant E225 | > cal 0x17DF = 184 (75 °C) | high |
| road speed E281 | cal 0x17CE..0x17CF = 63..130 km/h | high |
| engine speed E169 | > cal 0x17D3, < cal 0x17D4 = 58..119 × 32 ≈ 1 860..3 810 rpm | high |
| modeled load E18D | > cal 0x17D8 = 24, < cal 0x17D9 = 113 (units open), and steady: abs(E18D − E484 high byte) < cal 0x17DD = 8 | high (gate) / low (units) |
| other | FD74.5 / FD38.14 monitor enables, closed loop (FD2E.15) and not FD2E.14, rear-loop delay E3F8 = 0, E45C = 0, no FD3C.9, exhaust-model window FD3C.7, FD30.1 clear, attempt count E18C ≤ cal 0x17EF (255) | high (code) / med (meanings) |
| hold time | countdown E03B = cal 0x17E3 = 160 (test mode cal 0x17E4 = 31), restarted when a gate drops; tick period not measured | high / open |
| start | front rich/lean state in step with the slow-filtered downstream O2 E488 crossing cal 0x17E1 = 64; then about cal 0x17E7 = 12 cycles are measured | med |

Test mode uses cal 0x17D0/0x17D1 (speed), 0x17D5/0x17D6 (rpm), 0x17DA/0x17DB (load), 0x17E0 (coolant), 0x17DE (load
step); not decoded further. Car check (§18): cruise warm at 70-110 km/h in 4th/5th for a few minutes and read Mode 06
TID 0x02 before and after.

### 14.6 Identification
- LID 0x81 / Mode 09 InfoType 02: VIN at 0x110110 (17 ASCII), stored in the image. The next word (0x110121, low byte
  first) is `~crc16_ccitt` of the 17 characters (poly 0x8408 reflected, init 0xFFFF, inverted = CRC-16/X.25; the boot
  `crc16_ccitt` 0x6CC). It checks on E2, the car (read 2026-12-07) and the donor ORI. It is followed by 0x5C at
  0x110123. (high)
- LID 0x80: cal 0x235C-0x2371; Mode 09 CALID/CVN: cal 0x2372-0x238B.
- LIDs 0xF0-0xFF: programming history in the boot block (48-byte records at boot 0x3D74 + 0x30·i; byte 45 = 0x5C
  valid, bytes 46-47 = ~CRC-16/X.25 over bytes 0-45, low byte first). Record 0 is the factory record (plant `FFOIX`,
  date); later ones are written by `34 83` (7 slots from 0x3DA4). Record 0's CRC word is the per-unit seed constant
  α (boot 0x3DA2), §18 item 13. (high)

  Record layout, decoded from 9 records (car ×2 read live 2026-12-08, E2 ×2, E3 ×2, donor ORI ×3). The boot only uses
  the marker (`boot_progrec_last_index`), serves the records (`21 F0–FF`) and reads α from record 0; it interprets no
  other field (the tool writes all 48 bytes with `34 83`, the boot then writes the marker). Field meanings are from
  the data (high for part numbers, cal id, site, sequence, date, marker, CRC; low where marked).

  | Bytes | Content | Car record 0 (factory) | Car record 1 |
  | --- | --- | --- | --- |
  | 0–4 | Renault part number of the programmed software/calibration, BCD | 8200483732 | 8200483739 |
  | 5 | type byte: 0x0C in every factory record, 0x15 in every later one (low) | 0C | 15 |
  | 6–8 | ASCII `001` | `001` | `001` |
  | 9–13 | hardware part number, BCD (zero in some later records) | 8200326380 | 0 |
  | 14–17 | `00 e1f0 00` (E3 `00 e043 00`): program family id (low) | | |
  | 18–19 | calibration header id: the ASCII hex at cal 0x0004–0x0007 (`8f07`) as 2 bytes | 0000 | 8F07 |
  | 20–23 | `ff ff ff ff` factory, `e0 ff 00 00` later (E3 `22 ff 00 00`) (low) | | |
  | 24–28 | second reference, BCD: `7700000000` in factory records; later a tool/download reference (low) | 7700000000 | 8200328784 |
  | 29–38 | ASCII site / station | `FFOIX` | `U-DAC(NXR)` |
  | 39 | sequence 00, 01, 02 … | 00 | 01 |
  | 40–44 | date/time, BCD YY MM DD hh mm | 2005-06-16 19:56 | 2005-07-12 14:40 |
  | 45 | 0x5C = valid (written by the boot) | 5C | 5C |
  | 46–47 | ~CRC-16/X.25 over bytes 0–45, low byte first; record 0's = α | `9d d8` | `b4 12` |

  - Bytes 0–21 of a later record are the LID 0x80 ident field (cal 0x235C–0x2371) of the image that was flashed: the
    car's record 1 equals its live LID 0x80. Sites seen: `FFOIX` (factory, Siemens Foix), `U-DAC(NXR)` / `U-MOS(NXR)`
    (vehicle-plant flashing station; the E2 reference image's record 1 names 8200488276, its file name), `FLINSECOS_`
    (E3), `     (NXR)` with time 00:00 (donor, 2007: after-sales).
  - Histories: car = factory 2005-06-16 (base 8200483732) → plant flash of cal 8200483739 / `8F07` 2005-07-12, no later
    boot-loader programming (6 of 7 slots free). Donor = factory 2005-05-15 → 8200483736 / `7F07` 2005-06-09 → 8200483739
    / `8F07` 2007-07-05. A bench/BDM write leaves no record.
  - A new `34 83` record does not change α: the key reads record 0's word at the fixed address 0x3DA2.
- Boot ID strings (boot LIDs 0x9A-0x9C): software `S110140011A0`, `S120151001B0`, `S120161004Z9`, `S120150001A0`,
  `FOIX`, `866050087`; application header `S120147031A0111`; cal header `S120146075E0F0`.

---

## 15. Calibration overview and option bytes

266 lookup tables are listed with axes and data in `tables/TABLES.md` (CSV per table). Key items:

| Cal | Value (E2) | Meaning |
| --- | --- | --- |
| 0x039C | map | base spark advance (RPM × load) |
| 0x086F / 0x0923 | maps | VE (fuel) map / alternate |
| 0x0E9C | curve | dwell vs battery |
| 0x127B | curve | idle target vs coolant |
| 0x15AE | curve | full-load lambda target |
| 0x2744 / 0x2742 / 0x274A | 6000 / 5500 / 9 rpm | rev limit / alternate / release hysteresis |
| 0x034E | 46 | O2 switching threshold |
| 0x034F | 14 | knock lock-out fixed retard (5.25°) |
| 0x0D1F-0x0D22 | unused here | spare bytes, unused by this software |
| 0x0338 | 0xC5 | ignition/knock options (bit2 ch12 LPG-information input on, bit0 knock adapt +3, bit6 per-cyl trim off, bit7 vacuum fuel corr) |
| 0x033A | 0x00 | bit7 = FD50.0 gear map (off) |
| 0x033C | 0x00 | bit0 = OBD ISO transmit queue (off) |
| 0x0339 | 0xB8 | crank phase-test / overrun options (bit0 immobilizer init, not analysed) |
| 0x033D | 0x02 | bits0/1 select the diagnostic-monitor scheduler variant and capture list |
| 0x033E | 0x84 | bit0 alternate maps (off), bit1 O2 heater 2, bit3 CAN gearbox link and its torque-reduction request (§9.4; off), bit6 FDB4.9 lamp output (MIL, §9.2; off), bit7 fan after-run. **Car: 0xC6** (bit1 O2 heater 2 and bit6 lamp output on) |
| 0x033F | 0x00 | bit4 comm mode, bit5 P8.5 = O2 heater-2 output, bit6 network presence, bit7 thermal model (all off) |
| 0x0340 | 0x02 | bit0 ch5 as O2 reference (off), bit1 IAT curve select, bit2 dwell path, bit5 network A/C (off), bit7 battery prime corr |
| 0x0341 | 0x10 | bit5 = 1 would disable the immobilizer (0 here), bit6 = CAN vehicle speed (0 → wired VSS) |
| 0x0342 | 0x12 | bit1 = A/C pressure sensor used |
| 0x0350 / 0x0353 | 0 / 0 | final-advance per-cylinder offset / fixed-advance override (both dead → patch area 0x12B954) |
| 0x7FF2 | 0xF0 | "programmed" marker (boot → app) |

---

## 16. Modification projects

Work that uses this reference but is not part of it lives under `../../projects/`:

| Project | What |
| --- | --- |
| `logger/` | K-line live-data logger and dashboard (works on the car) |
| `dumper_flasher/` | K-line readers (DDLI, level-1 `35 80`, level-2 RAM loader: the car's full 256 KB backup); flasher design |
| `security_verifier/` | level-1 and level-2 keygens (proven on the car), the keyless seed-constant read, `emu_boot.py` (runs the boot code offline) |
| `nitrous/` | timing-retard patch and image builder |
| `two_step/` | two-step launch limiter and image builder |

---

## 17. Corrections to earlier notes

Errors in this E2 document set found later, during the E3 port, are listed in [ERRATA.md](ERRATA.md).

| Earlier claim | Now | Source |
| --- | --- | --- |
| 0x1270D4 clamp is the final-advance stage | only base advance in run mode; final per-cylinder advance is 0x12B8B4 | ignition.md |
| 0xE0BE / maps 0x086F, 0x0923 are ignition | VE (fuel) factor | fuel.md |
| FD50.8/.9 = knock | staged alternate-map switch from timer 0xE290, disabled | ignition.md |
| 0xE282 = A/C pressure; FD50.0 = A/C | 0xE282 = RPM/speed ratio; FD50.0 = gear map; pin 18 = ch10/0xF984 | sensors |
| ADC ch n at 0xF980 + 2n | 0xF998 − 2n | os.md |
| upstream O2 = ch5 (sensors doc) / unresolved | **upstream = ch7 (0xE15E), downstream = ch5 (0xE15D)** | q_io §1 |
| FDB4.9 maybe O2 heater | optional aux output, disabled | q_io §3 |
| CC22 / task 0 = immobilizer? | output-stage refresh + fault-reaction table 0x111B42 | q_os_rest §4 |
| 0xF7F0 = checksum | flash-tool stamp, not checked | diag_comm_boot |
| vector 0x29 = software trap | ADC injected-conversion interrupt | os.md |
| ignition dwell at 20 MHz / 3.2 µs | 16 MHz, 4 µs (dwell ms ×1.25 vs ignition.md §2.4) | q_units |
| "MAP kPa is not in the firmware" | the OBD path encodes kPa = 0.359·raw + 10 (0x124FA8) | this file §8.2 |
| application KWP services not located | fully mapped (§14) | q_kwp_app |
| cal 0x2912 = idle/load state-sequence table (g_cal §4) | **DTC P-code table** (`dtc_get_code` 0x1350CE) | this file §14.5 |
| "cal 0x1B42" output-stage descriptor table | program 0x111B42 (DPP mis-rendering) | g_prog11b §5 |
| ids 34/35 = O2 sensors | misfire P0301/P0302 (P0300-P0304 by cylinder) | q_kwp_app §6.4 |
| ledger: program region 97.8 % data_table | a typo in `explained_g_prog11a.tsv` (end 0x1111C1) covered the whole program region; fixed → 82 % code, still 0 unexplained | §19 |

---

## 18. What genuinely needs a measurement on the car

Everything else is settled from the code. These items need the car, a bench, or a capture:

1. **MAP transfer function.** The ECU reports kPa = 0.359·raw + 10 (0 V → 10 kPa, 5 V → ≈ 102 kPa). Check: key on,
   engine off, log LID 0xA2 byte E26F (or PID 0x0B) and compare with a barometer (≈ 100 kPa ↔ raw ≈ 250); then a
   hand vacuum pump on the sensor at 2-3 known depressions. Also note the part number on the sensor.
2. **Spark TDC offset (±1°).** Hold a stable idle, read PID 0x0E / E0FB with the logger and compare with a timing
   light on the pulley mark. Resolves −23 vs −24 (raw 61 vs 63 = TDC).
3. **Crank gap → TDC angle.** Cyl 1 at TDC on the mark; check the missing-tooth gap sits ≈ 90° before (tooth-15
   hypothesis) and which cylinder pair "tooth 15" is.
4. **VSS pulses/km.** Drive a measured distance or hold a GPS speed; compare with E281 (LID 0xA3). Expected ≈ 5295
   pulses/km.
5. **A/C pressure V→bar.** Manifold gauge on the service port; log E2CC (LID 0xA3 gives E2CE = E2CC/2) or pin-18
   voltage at 2-3 pressures. Only needed if pin 18 is reused or for A/C diagnosis.
6. **Connector-pin continuity.** Multimeter, ECU unplugged: pin 18 ↔ AN10 (P5.10), K-line pin ↔ P3.10/11, crank ↔
   P2.15, O2 signals ↔ AN7 (front) and AN5 (rear), coils ↔ P2.1/P2.2, injectors ↔ P2.11-14, and the connector pins of
   **P2.4, P2.5 (reverse switch, not wired per the service manual), P2.7 and ch12 (LPG link, unwired)** (candidate spare inputs). This also tells which
   physical O2 sensor is front/rear (code proves control vs monitor).
7. **Units of the unnamed live cells** (E3AF, E0EC, E3D9, E0C5, E31D, E36E/F, E391, E685/3/4, E22D, E597/6): log
   LIDs 0xA2-0xAB through warm-up, idle, cruise and a full-load pull and correlate.
8. **Does a generic OBD-II tool get answers?** (cal 0x033C.0 = 0). Try Mode 01 PID 00 with an ELM327-type tool on
   ISO 14230-4 / ISO 9141-2. The KWP path (§14.1) answers regardless.
9. **"No code" DTC slots and monitor thresholds.** Unplug one sensor at a time, read LID 0xAF and Mode 03.
10. **Ignition-off threshold.** raw 0x8E on ch13 ≈ 4.0 V if ch13 shares ch8's divider; confirm with a variable supply
    on the bench if it matters.
11. **CAN wiring.** Resolved: none on the X90 (§9.4, service-manual pin allocation §9.6). Left open: whether the
    board's CAN pins reach any unused connector pin (bench, ECU out of the car).
12. **CC22 serial device / pin.** Scope the candidate outputs during key-on (only matters for full output-stage
    documentation).
13. **SecurityAccess level-1 keygen on the car — VERIFIED ON CAR 2026-12-07 (PASS). [proven]** The ECU answered
    `67 82` (KEY ACCEPTED) to `27 82` on the first attempt: seed `fd 00 03 01` → key `6e b8 40 9b`, computed with
    `SEED_CONST=0x9DD8`, `KEY_CONST=0x3F3F`. One key sent, accepted, **no `0x7FF0` marker written**. The whole
    level-1 chain (`kwp_get_seed` 0x13F2 + `kwp_key_calc_lvl1` 0x1476) and both boot constants are now proven
    end-to-end on the car, not merely high-confidence. Caught and fixed first: the keygen had shipped with the E2
    default `SEED_CONST=0x13F6`; a no-key `--probe` immediately before confirmed the seed still resolved to `0x9DD8`,
    and the test was fired by a local watcher script (the pattern now in `projects/dumper_flasher/l1_read.py`) that polls the K-line and sends exactly
    one key the instant a seed is granted — right after ignition-on, where the `27 81` gate is open. The analysis
    below records how the constants were pinned before the key was ever sent. **Second proof, same day:** seed
    `06 60 2f 08` → key `93 09 a4 7c` → `67 82`, followed by the level-1 `35 80` read of the calibration tail and the
    program header (`projects/dumper_flasher/l1_read.py`; cal 0x7FF0 still 0xFF afterwards).

    The seed/key algorithm (boot `0x1476`/`0x13F2`, `projects/
    security_verifier/`) is confirmed byte-for-byte against the E2 image, but the car's boot block is not
    K-line-readable, so the one image-specific input — the seed constant at boot `0x3DA2` (E2 `0x13F6`) — is
    unverified on the car. Measure **without risk** first: `verify_keygen.py --port … --probe --seeds 3` requests
    seeds only (no key, no persistent marker) and resolves them offline; a GO needs the seeds to resolve under
    `0x13F6` **and** their ms values to track wall-clock (which rules out the CRC-sibling `0x1C0E`). Only then the
    key test (`--port` with no `--probe`), which sends a key — a wrong one writes `0x00 → cal 0x7FF0` persistently.
    The `27 81` request is gated in application mode (`0x124220`: engine/key-on/immo) and usually answers `7F 27
    22`; ask at ignition-on before the immo authorizes, or with the immo link inactive.

    **Result (probe run on the car, 2026-12-07): NOT E2 `0x13F6` — key NOT sent. [high]** Two runs, four seeds,
    no key ever sent. Run 1 captured one seed at ignition-on (`a6 24 ab 04`); a 2nd request in the same session
    was refused `7F 27 22`. Run 2 captured three more (`5c1bc6bb`, `dc4738e4`, `e4db35d2`) by doing one fresh
    init→`27 81`→`82` per session, ~10 s apart in one power cycle. **All four seeds resolve to the same constant
    pair `{0x9220, 0x9DD8}` (`0x9220 ^ 0x0FF8`)** and to **none** of E2 `0x13F6` / sibling `0x1C0E`. A single seed
    already rules out `0x13F6` (the seed→const map is deterministic over all 65536 ms); four agree. So the car's
    boot block differs from the E2 image at the seed constant even though its program region is 100 % E2
    (`CAR_VS_E2.md`); the `projects/security_verifier/` keygen as-is would be **rejected**. Verdict `[-]`, exit 1.
    Identity (`21 80`) read back software `8200483739` as expected.
    - **The `0x9220`/`0x9DD8` tie is still open and the current tool cannot break it.** The null-space siblings
      give identical seeds but different keys (`k_lo` uses the constant), so only ms-vs-wall-clock timing separates
      them — but each `27 81` **reboots the ECU into the boot loader** (audible relay/actuator click; confirmed by
      the owner), so the seed ms counter **resets every session** and cross-session seeds carry no wall-clock
      timing. `analyse_seeds` also only times the hard-coded E2 constant, not an arbitrary recovered one. Breaking
      the tie needs ms that tracks known time, via `verify_keygen.py --probe --vary` (one seed per session,
      varied gaps, no key).
    - **Tie resolved 2026-12-07: seed constant (boot `0x3DA2`) = `0x9DD8`. [high]** `--probe --vary` captured 6
      seeds with gaps 3.6/12/25/39/51 s. Under `0x9DD8` the residual (recovered ms − measured gap) is
      `-14/-903/-12/-11/-9 ms` — 4 of 5 agree to ±15 ms (median −12, MAD 2 ms); under `0x9220` it is
      `-3014/-2751/+3132/-307/+271 ms` (MAD 2444 ms). Ratio 1222:1 → decisive. So the car's `0x3DA2 = 0x9DD8`,
      not the E2 `0x13F6`. (Raw: `scratchpad/vary_run.log`.)
    - **Key constant `0x3D72` = `0x3F3F` — a family-wide constant, not per-unit. [high]** `kwp_key_calc_lvl1`
      (0x1476) builds `k_lo` from BOTH `0x3DA2` (seed const) AND `0x3D72` (key const); seeds are independent of
      `0x3D72`, so the probe can't see it. Resolved instead by corpus. Re-verified 2026-12-07 (md5-dedup, boot block
      confirmed intact): **12 independent full EMS3132 dumps show `0x3D72` = `0x3F3F` in all 12, across 12 distinct
      `0x3DA2` values** (`0x13F6, 0x583A, 0xE932, 0xE82E, 0x0188, 0x871E, 0xEDF8, 0x83D0, 0xCEB2, 0x3B1F, 0xEFCB, 0x9841`)
      — Logan/Sandero/Symbol/Clio, 1.4/1.6, Euro2/3/4, RU- and W-Europe-market, software S110140011A/023A/025A/002A and
      Clio S110130346A/S110138000B/C. (The last α `0x9841` is the ecuhard donor, read directly — see the next bullet.
      Excluded as non-independent: the reconstructed stand-in image, whose boot was back-filled from the E2 image. Cal-only
      and boot-blank dumps have no `0x3D72` to read.) So `0x3D72` holds constant where `0x3DA2` varies most →
      `0x3DA2` is a **per-unit** personalised seed (program S110140011A alone spans ≥5 values incl. the car's
      `0x9DD8`), while `0x3D72` is a shared family constant `0x3F3F`. The car's non-standard `0x3DA2` therefore
      does **not** imply a non-standard `0x3D72`. High-confidence car key constant = `0x3F3F`.
    - **Both constants now in hand: `SEED_CONST=0x9DD8` (probe), `KEY_CONST=0x3F3F` (corpus).** The one-shot key
      test is accordingly low-risk; residual risk is only that this one ECU is an oddball with a personalised
      `0x3D72` (unobserved in all 12 dumps). A bench read of boot `0x3DA2`+`0x3D72` (`projects/dumper_flasher/`) still
      gives certainty + the full backup. (Done without the bench on 2026-12-08: the level-2 RAM loader read
      `0x3D72 = 3F 3F` and `0x3DA2 = 9D D8` directly, item 14.) No key sent this session. Corpus method/data: scratchpad dump survey
      2026-12-07 (per-unit `0x3DA2` is why no online dump matches the car; only `0x3D72` was recoverable this way).
    - **Direct boot read of β on an identical-cal unit, 2026-12-07. [high]** A purchased genuine full 256 KB ORI
      dump (ecuhard, labelled cal 8200483739) is **E2 program byte-identical to the car** — stamp `0x2FBA`, program
      code `0x104F0–0x3FFFF` 0/97 672 diffs vs the car's own K-line dump — and the same engine application (cal
      label `8200483739`, identical VE axes + universal tables), but it is a **tune, not stock**: the 243 cal diffs
      are concentrated in `fuel_ve_map`/`ign_base_map` cells and `fuel_revlim` (6300 vs stock 6000 rpm), same
      displacement (1.6/K7M). Its boot block is intact, so `0x3D72`/`0x3DA2` read straight from flash:
      **`0x3D72 = 0x3F3F`** (first non-corpus β confirmation — same program *and* same cal as the car) and
      **`0x3DA2 = 0x9841`** (a 13th distinct per-unit α; ≠ car `0x9DD8`, ≠ E2 `0x13F6`). So within one identical
      program+cal, β is still the family constant and α is still per-unit. The file is a **donor** unit, not the
      car: it cannot supply the car's α and must not be flashed to the car (donor boot/α, donor adaptives, per-car
      EEPROM-emulation). It is **not** a captured seed/key pair, so it does not advance level-2 Stage 0(b). Kept
      git-ignored in `projects/dumper_flasher/dumps/donor_8200483739_ecuhard_ORI.bin`.
    - **Verified the key really uses the per-unit `0x3DA2`, not a code immediate.** `kwp_key_calc_lvl1` (0x1476)
      takes α and β as args (r13, r12); caller `kwp_security_access` (0x0B02) loads r13 from boot `0x3DA2/0x3DA3`
      and r12 from boot `0x3D72`, then calls both `kwp_get_seed` (0x13F2) and 0x1476 with them. E2 alone could not
      tell a runtime load of `0x3DA2` from a hard-coded `#0x13F6` (both are `0x13F6` in E2); the 0x0B02 disasm
      settles it — the key's `k_lo` leading word is the per-unit `0x3DA2` value, so the car's key needs `0x9DD8`.
      Corollary: the seed is `CRC(α,counter)`, invertible to the `0x0FF8` sibling pair, so α is not a strong
      per-unit secret (a tool with the algorithm recovers it from the seed); the directly-read α corpus shows no
      fixed bit/parity rule separating the siblings, so the sibling is resolved behaviourally or by a read ID.
    - Tooling: `verify_keygen.py --probe --vary` (capture) and `--tiebreak seed:elapsed_ms,…` (offline) added
      2026-12-07; the decision uses median/MAD so one noisy session can't veto it. All four E2-check seeds plus
      the six varied-gap seeds were captured **with no key ever sent**.
    - **α is readable without a key, and is a CRC (2026-12-08, on the car). [high]** α (boot `0x3DA2`) is the last
      word of the factory programming record (boot `0x3D74–0x3DA3`, §14.6): `~CRC-16/X.25` over the record's bytes
      0–45 (incl. the `0x5C` valid marker), stored low byte first; the keygen's `SEED_CONST` is those two flash bytes
      in address order. This holds for every record in every image with a boot block (E2 `0x13F6`, E3 `0x0188`, donor
      `0x9841`, and their later records: 7/7). It explains why α is per unit (the record holds the factory programming
      date/time). The record is served by the programming-history LIDs `21 F0`/`21 F1` (boot `0x089C`) with **no
      SecurityAccess, in application mode, engine running**: on the car `21 F1` ends `5c 9d d8` → α = `0x9DD8`, the
      probe-resolved value. So the level-1 key of any unit follows from one `21 F1` read; seed sampling is no longer
      needed. The car has 2 records (factory 2005-06-16 `FFOIX`; a second one by tool `U-DAC(NXR)` dated 2005-07-12 that
      carries cal header `8f07`), 6 of 7 slots free. β (`0x3D72`) is not in any record and stays family-constant
      `0x3F3F`. Tooling: `verify_keygen.py --read-alpha`; the key test and `l1_read.py` re-read α first and send no
      key on a mismatch.

14. **Full-firmware read over K-line via the level-2 RAM loader (corrects "boot is unreadable").** The boot block
    `0x0000–0x3FFF` (incl. the key constant `0x3D72`) is outside every K-line memory-read service — except the
    programming-history records `0x3D74`+ (incl. α `0x3DA2`), which LIDs `21 F0–FF` return without a key (item 13):
    `kwp_read_memory` (0x115C, `35 80`) only serves cal `0x8000–0xFFF7` + program `0x10000–0x3FFFF`, gated by the
    **level-1** grant `FD0A.1`. BUT the boot loader also exposes **`3D` RAM-download to `0xE000–0xE1FF` (E2) + `31 FA`
    run-it** (payload guarded by an `'MT'` header + CRC-16/A001), gated by the **level-2** grant `FD0A.8`
    (`27 FE` sendKey). A ≤512-byte C167 routine loaded there can read any address — boot included — and stream it
    out ASC0, so level-2 + a RAM loader yields a **complete 256 KB dump over K-line without opening the ECU**
    (α, β, EEPROM-emulation, everything). Prerequisite: the level-2 key algorithm `kwp_key_algo` 0x1714 (seed is
    the shared `get_seed` 0x13F2, so α=`0x9DD8` already applies; only the key transform differs — see
    `projects/security_verifier/ems3132_keygen_lvl2.py` WIP and `projects/dumper_flasher/LEVEL2_VALIDATION.md`).
    A wrong level-2 key writes the same `0x7FF0` marker. The keyless equivalent is the bench BSL loader (C167
    bootstrap over ASC0), which is the same technique with no SecurityAccess at all — see
    `projects/dumper_flasher/` TOOLING_FEASIBILITY §2.

    **Built, verified offline and run on the car, 2026-12-08 [proven]:**
    - Level-2 seed is `27 FD` (not `27 81`), key `27 FE`; both go through the shared `get_seed` 0x13F2.
    - Application gate for `27 FD`: far pointer 0x1104AE → 0x12423C, decoded by hand and identical in
      `export_named/disasm/124000.s`. It returns 1 when (FD20.10 key-on/stopped or FD20.11 running) and FD6C.7. It
      is the `27 81` gate 0x124220 **without** the "immobilizer not authorised" test, so it does not depend on the
      ignition-on window. After any accepted seed request FD0A.0 blocks further seed requests until power-off, so
      level 1 and level 2 need separate key cycles.
    - `projects/security_verifier/emu_boot.py` runs the boot code itself (a C167 interpreter over the Ghidra
      listing). It reproduces the car's real level-1 seed and grants the car-accepted level-1 key, which validates the
      emulator. It then grants level 2 for every key from `ems3132_keygen_lvl2` (300/300). This found a **key
      word-order bug**: send-key 0x0BF8 builds r13 from key bytes 0–1 and r12 from 2–3, and `kwp_key_check_lvl2`
      0x18A0 compares r13 with FCCC and r12 with FCCA, so FCCC goes first on the wire. Fixed.
    - Boot dispatcher 0x4B8 (service table 0x36A): `27 FD` length 2, `27 FE` 6, `31 FA` 3 (boot only), `3D` no
      length check (the handler checks). `3D 00 00 AM AL N <N ≤ 48>` writes RAM 0xE000–0xE1FF → `7D`. `31 FA 00`
      (0x0E06) checks 'MT' at 0xE012 and CRC-16/A001(init 0x544D, far ptr 0xE004/0xE006 .. word 0xE008) = word
      0xE000 → `71 FA 01`, then post-response job 2 jumps to 0xE014 (0x13E8 `jmps`).
    - Payload `projects/dumper_flasher/l2_payload.py` (188 bytes, hand-assembled from encodings used in the boot,
      checked by Ghidra decoding the bytes back) and the car tool `l2_dump.py`. The whole chain (unlock, 3D, 31 FA,
      payload serving reads over a simulated K-line) passes in the emulator.
    - **Run on the car 2026-12-08: PASS in three stages (`l2_dump.py --stage probe | sanity | full`).**
      Probe, no key: `27 FD` was answered at key-on with the engine off; its seed resolves under 0x9DD8, and the
      emulator reproduces that exact seed. Without the grant `21 9A` → 7F 21 22, `3D` → 7F 3D 11, `31 FA 00` →
      7F 31 11. Sanity: one `27 FE` → **`67 FE` (level-2 keygen proven)**; boot ID strings `21 9A-9C` equal E2's
      except the per-unit date, serial and application/calibration IDs. The RAM loader ran: seed constant `9d d8`
      at both 0x003DA2 and 0x103DA2, **key constant 0x3D72 = `3f 3f` read directly**, record 0x3D74 = the `21 F1`
      answer. Full: 256 KB at 991 B/s in 4 min 25 s, no re-reads. Boot stamp 0x2716, program 0x2FBA and
      calibration 0x0816 all recompute, and calibration + program equal the level-1 dump. **Boot code
      0x0000–0x36BD = E2 byte for byte**; the boot block differs from E2 only in the programming records
      (0x3D9C–0x3DD3) and the date/serial strings (0x3F8C–0x3FA5). The backup is git-ignored
      (`projects/dumper_flasher/dumps/`, with a read-only dated copy): it holds the car's immobilizer data and VIN.
15. **How long after ignition-on bit-6 services are accepted** (access byte §14.1: allowed only while FDFC.0 is
    clear). No LID carries FDFC.0 (item 16), so this needs a request: measure the time from ignition-on to the first
    `7F xx 22` with a bit-6 request that changes nothing permanent, repeated every ~50 ms. Do not use `27 81` (an
    accepted seed request puts the ECU in the boot loader) or `31 A3` (resets the adaptations). The logger cannot do
    it (its whitelist is 10/21/3E/82). Decides whether an adaptation reset or IO control is practical on the car with
    the key, or only with the immobilizer not answering. **Lower bound 2026-12-20:** the IO control `30 94 00 06`
    (bit 6, access 0x4F) was accepted 8.7 s after ignition-on (5-baud connect ~2.5 s + 6.2 s of TesterPresent), twice
    (`projects/features/lamp_test.py --delay 6`); the window is at least that long.
16. **Immobilizer status flags: code naming vs DDT2000 (open).** The ECU's DDT2000 definition ("SIRIUS32 - EMS3132 -
    Soft RE1", LID A2 byte 3) names FD6E.11 "code appris" (code learned) and **FD6E.10 "antivol état protégé"
    (anti-theft protected state)**. In all five logger runs FD6E.11 = 1 and FD6E.10 = 0, engine off and running, which
    fits those names. Our code-derived names say the opposite for FD6E.10: every path that sets the flag we call
    "authorised" (FDFC.0, `immo_set_authorized` 0x12247C, 0x121A3A, 0x122062) also sets FD6E.10, and `immo_set_locked`
    0x122492 clears both (copy at 0x12207E; `immo_authorize_set_both` 0x122012 sets FDFC.0 only). If DDT is right,
    FDFC.0 means "protected", the names in §12 are inverted, and so is the bit-6 / bit-5 reading of the access byte in
    §14.1 (ERRATA row of 2026-12-08). Status semantics only (no code or key values). To settle: log LID A2 with raw on
    from ignition-on through the start and a few minutes of idle, and note FD6E.10/.11 and when the engine runs; then
    re-derive the FDFC.0 meaning from the code path that runs on the car (start-up load 0x137CE8 vs key-on manager
    0x122066).
17. **P2.8 = power-steering pressure switch (resolved 2026-12-08, high).** DDT2000 names FD6C.3 "niveau électrique du
    pressostat de direction assistée", and FD7A ("connected" inputs, LID A2 byte 4) shows the power-steering switch as
    connected on the car (constant 0x98: VSS, A/C link, PS switch). This matches the drive log (FD6C.3 set only when
    pulling away or turning at low speed, `projects/logger/logs/run5_drive_warmup.csv`) and overrules the cabin-blower
    reading (E3 `subsys/sensors_idle_ac.md` §4.3.1; a blower on/off check left FD6C.3 at 0). P2.9 / FD6C.2 is the
    heated-windscreen selection (not connected on this car). Bit names: §9.1.
18. **Dash lamps driven by the engine ECU.** FDB4.9 (request FD70.10, `aux_output_fdb4_9` 0x12FE4A, enabled by cal
    0x033E bit 6 in the car) is most likely the MIL, FDB4.8 (FD70.9) the coolant over-temperature lamp (§9.2, med).
    Measure: read FD70 and FDB4 through the logger's DDLI block (window FD10-FDF7) while watching the dash at key-on,
    after the bulb check and at engine start; note which lamp follows which bit. Needed for a lamp answer to a
    feature switch (`projects/features/README.md`).
    **First try 2026-12-20** (`projects/logger/logs/run10_lamps.csv`, lamp block EC, 22 rows/s): both lamps lit at
    key-on and went out after a few seconds (the coolant lamp a moment earlier), before the 5-baud init (~2.5 s)
    let the logger read: FDB4.8/.9 and FD70.9/.10 were already 0 in the first row and stayed 0 through engine start
    and idle. Still open: whether the ECU or the cluster runs that bulb check. Seen in the same log: FD70.14 → FDB4.12
    (fuel-pump relay) from cranking; FD70.13 → FDB4.13 set for ~6.6 s after the start (output not identified).
    Mapped offline (§14.4): LID 0x94 drives FDB4.9, LID 0x9E FDB4.8. **Resolved at the car 2026-12-20 (high)** with
    `projects/features/lamp_test.py` (the lamp block showed each bit toggling 1 s on / 1 s off):
    `30 9E 00 0A` blinked the **coolant warning lamp** 10 times (FDB4.8); `30 94 00 06` started 8.7 s after key-on blinked
    the **check-engine lamp (MIL)** 6 times (FDB4.9). Started ~2.9 s after key-on, while the cluster's own key-on lamp
    check runs, the same MIL test gave only one brief irregular blink during that check and nothing visible afterwards
    although the bit kept toggling (twice, 3 and 10 cycles); cause open (cluster behaviour, med). Use the MIL only
    after the key-on lamp check.
19. **Tachometer output = P8.7: confirmed 2026-12-21** (`projects/features/tach_test.py` with the engine stopped:
    the needle stepped 1000-2000-3000-4000-5000-1000 rpm as driven, high). Original plan:
    frequency meter on ECU pin 70 (or cluster black pin 21) at idle: ~25 Hz at 750 rpm, duty ~37 %; or
    `projects/features/tach_test.py` (level-2 RAM routine, no flash write) toggles P8.7 at 1000-5000 rpm with the
    engine stopped: watch the tach. Decides whether a feature switch can show a setting on the tach.

---

## 19. Byte ledger

`python3 -I re/tools/ledger.py --ver e2` → **0 unexplained bytes in 0 runs** over the whole 256 KB (re-run for this write-up,
after the names merge and after fixing the `explained_g_prog11a.tsv` range typo). Per-region breakdown
(`ledger/summary.md`): boot 82 % code; NVM 56 % snapshot records, 44 % erased; calibration 26 % tables, 5 % scalars,
63 % erased, the rest descriptors/data bodies/IDs/stamps; program 82 % code, 15 % erased, the rest
pointer/descriptor/data tables, headers and stamps.

---

## 20. Tooling and how to continue

- **Ghidra 12.2** project `logan_ems3132` (C166 module; machine-specific install, see `firmware/README.md`), one program per
  image (E2, E3). Scripts in `re/tools/ghidra/`; runners `run.sh <program> <script> [args]` (Linux) and
  `run.ps1` (Windows), read-only unless `--rw`.
- **Exports are already done**: nothing below needs Ghidra unless names change. `re/e2/export_named/` holds C per 16 KB
  block, disassembly, functions.tsv, callgraph.tsv, memrefs.tsv.
- **Query**: `python3 -I re/tools/q.py --ver e2 fn|xref|callers|callees|grep|cal|flash|tree …`; offline boot-code runs:
  `projects/security_verifier/emu_boot.py`.
- **Renaming**: edit `re/e2/names/<area>.json` (adjudicated overrides in `names/zz_resolved.json`, conf `final`;
  reasoning in `names/conflicts_resolution.md`) → `python3 -I re/tools/merge_names.py --ver e2` and
  `gen_names_md.py --ver e2` → `run.sh --rw <E2 program> ApplyNames.java re/e2/names/merged.tsv` → `run.sh <E2 program>
  ExportAll.java re/e2/export_named` → tables (`re/tools/tables/`). The full procedure is in `../e3/FIRMWARE.md` §20.
