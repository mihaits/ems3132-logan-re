# Siemens EMS3132 — Dacia Logan 1.6 8V (K7M), software S110140023A ("E3", Euro 3), cal 8201010375 family

Complete reverse-engineering reference for the 256 KB flash image
`firmware/extracted/logan16_S110140023A_E3_full.bin`. **Not the owner's car**: the car runs E2
([../e2/FIRMWARE.md](../e2/FIRMWARE.md)); this file is the fuller write-up of the algorithms both versions share, and
its addresses apply to S110140023A only. Static analysis; nothing has been flashed. It consolidates the verified
per-function docs (`fn_docs/b00..b40.md`), the subsystem docs (`subsys/*.md`, including the new
`subsys/obd_monitors.md`), the deep-dives (`questions/q_*.md`), the byte-gap decodes (`gaps/g_*.md`), the table
extraction (`tables/TABLES.md`) and the port findings (`port/findings_*.md`, `port/fixlist.md`). The E2 reference it
was ported from is [../e2/FIRMWARE.md](../e2/FIRMWARE.md); errors found in the E2 documents during this work are listed
in [../e2/ERRATA.md](../e2/ERRATA.md).

**Which calibration.** The calibration in this image is the stock Renault calibration **8201010375**
(`firmware/reference/s110140023a_8201010375.bin`) except for **27 bytes**: calibration ID, part number, CRC word,
the "programmed" marker, a 2-byte field in the LID 0x80 block, and **8 data bytes** in the after-start idle-air curve
cal 0x1A9C and the after-start idle-spark curve cal 0x1BA7 (`port/findings_j.md` §3, high, byte compare). Whether the 8
data bytes are a Renault revision (part 8200915312) or a tune is unknown (low).

**Confidence tags:** **high** = the code shows it directly; **med** = consistent evidence from more than one place;
**low** = a reasoned guess. Where the E3 work overturned an earlier statement, this file gives the corrected value and
§17 lists the correction.

**Address conventions.** Functions and program data are CPU addresses `0x11xxxx..0x13xxxx` (file = addr − 0x100000);
boot code is `0x00xxxx` (file = addr). "cal 0xNNNN" = calibration offset (file 0x8000 + off, CPU 0x108000 + off,
16-bit operand 0x0000-0x3FFF via DPP0). "prog 0xNNNN" (0x4000-0x7FFF) = program flash 0x110000 + (NNNN − 0x4000).
RAM/SFRs are 16-bit (`0xE29A`, `0xFD68.5` = bit 5 of word 0xFD68). **Flag bits are decimal** (FD4A.12 = bit 12).
Names are from `names/merged.tsv`; addresses are authoritative. E2 addresses are marked "E2".

**Boundary.** Immobilizer and diagnostic security-access (seed/key) code, in the boot loader and in the CCP slave, is
documented at function level only (purpose, inputs, outputs). No key algorithm, stored code value or bypass is given
here or anywhere in this doc set.

### Document map

| Document | Contents |
| --- | --- |
| this file | everything below; the single entry point |
| [subsys/os.md](subsys/os.md), [questions/q_os_rest.md](questions/q_os_rest.md) | startup, variant probe, scheduler (two task groups), traps, watchdog, power-down, library routines |
| [subsys/crank_isr.md](subsys/crank_isr.md) | 60-2 decoding, sync state machine, every CAPCOM/timer ISR, angle→time scheme |
| [subsys/ignition.md](subsys/ignition.md) | advance chain, dwell, knock chip and knock control, dormant knock (octane) adaptation, patch point |
| [subsys/fuel.md](subsys/fuel.md) | load/MAP, fuel equation, enrichments, wall film, cuts, lambda, downstream O2 trim, purge |
| [subsys/sensors_idle_ac.md](subsys/sensors_idle_ac.md) | ADC chain and descriptors, idle stepper control, A/C and pin 18, fans, relays, MIL lamp output |
| [subsys/obd_monitors.md](subsys/obd_monitors.md) | **Euro 3 on-board diagnosis**: monitors, fault confirmation, MIL, readiness, Modes 02/06/07, counters |
| [subsys/diag_comm_boot.md](subsys/diag_comm_boot.md) | boot loader, K-line driver, boot KWP, CRC checker, DTC engine, CCP 2.1 slave, board variant B |
| [questions/q_kwp_app.md](questions/q_kwp_app.md) | application KWP2000 + OBD-II service map, every LID byte (logger basis) |
| [questions/q_io.md](questions/q_io.md), [questions/q_units.md](questions/q_units.md) | port pins / O2 / output driver / CAN1 + CAN2; physical units |
| [subsys/nvm.md](subsys/nvm.md) | EEPROM emulation (immobilizer part: §12) |
| [gaps/](gaps/) + [ledger/](ledger/) | decode of every byte the Ghidra export does not cover; byte ledger |
| [fn_docs/](fn_docs/) | every E3 function: purpose, trigger, inputs, outputs; `- E3 vs E2:` line on changed functions |
| [names/merged.tsv](names/merged.tsv) | symbols (1,743 functions, 1,140 calibration, 1,442 RAM) |
| [tables/TABLES.md](tables/TABLES.md) | all 278 lookup tables with axes and data (CSV per table in `tables/csv/`), stock-vs-image differences |
| [port/](port/) | E2→E3 maps (`func_map.tsv`, `addr_map.tsv`, `bit_map.tsv`, `fn_status.tsv`), findings a1-k, fixlist, agent briefs |

---

## 0. E3 vs E2 at a glance

Same hardware family, same boot loader (3 code changes), same engine-control algorithms; the application was
recompiled, so almost every address moved. Detail per subject in the "E3 vs E2" section of each document.

| Area | E3 (S110140023A) | E2 (S110140011A) | Conf |
| --- | --- | --- | --- |
| Functions | 1,765 in the export: 1,004 identical, 610 changed (mostly relocation), 151 "new" (many are E2 functions the port map did not pair, found by hand); the E2-only functions are the removed RAM-capture feature and a few stubs | 1,589 | high |
| Addresses | program code mostly shifted; RAM +0x18..+0x30 (crank/ADC +0x1C); flag bits packed 5-6 positions lower (`port/bit_map.tsv`, e.g. E2 FD50.8 = E3 FD4C.4); calibration mostly −0x200/−0x203, other shifts from cal 0x1340/0x2A00 on | — | high |
| **Euro 3 OBD** | **switched on by calibration**: monitor mask cal 0x0140 = 0xA2 (O2 sensor, catalyst, misfire), fault confirmation bytes non-zero, MIL mask widened, MIL lamp driver on, downstream O2 heater + checks + rear trim on; new code: pending DTCs (Mode 07), PIDs 0x30/0x31, Mode 06 TIDs 0x81-0x84, readiness by counter (§14A) | same monitor code present but calibrated off; no fault is ever confirmed; MIL driver disabled | high |
| CAN | second CAN controller (CAN2, 0xEE00, XP1) with an **ASAP CCP 2.1** calibration/measurement slave, started only on **board variant B** (§14B) | CAN1 only | high (code) |
| Board variant | boot and application read the RP0H strap; variant B (FD56.2) maps calibration RAM over the calibration flash | flash-word flag FD5A.13, never read | high (code), med (meaning) |
| OS | second 16-bit task group FDAA/FDAC/FDAE (CAN2 task, CCP task); injection-prime software interrupt moved XP1 → XP3 | 16 tasks | high |
| Knock | new per-cylinder knock (octane) adaptation, 15 functions, **calibrated off** (cal 0x0137 = 0) | — | med (code), high (off) |
| Calibration | 278 tables (12 new, all for the dormant knock adaptation); 37 E2 tables with new values: more spark at high load, no full-load enrichment below ~2450 rpm, lower cold idle, smaller knock steps, A/C limits retuned | 266 | high |
| Checksums | calibration CRC descriptor at cal 0x77F0 (range 0x10805E-0x10F7DF), program CRC 0xBDFB, boot CRC 0x3229 | cal 0x7FE0, 0x2FBA, 0x2716 | high (recomputed) |
| Diagnostics | same KWP SIDs, sessions, LIDs and byte order (only RAM sources moved); LID 0xAA has 13 bytes; OBD Mode 07 added | — | high |
| NVM | same format; descriptor tables and RAM state moved | — | high |
| Crank / injection / ignition outputs | same design; small fixes: knock-window tooth wrap, injector cut disables the channel, one dwell guard per coil, ignition re-sync on every sync gain | — | high |

---

## 1. Hardware

| Item | Value | Conf |
| --- | --- | --- |
| CPU | Infineon C167 family, **fCPU = 16 MHz** (ASC0 S0BG = 0x2F → 10417 Bd; RPM constant only closes with a 4 µs tick) | high |
| Flash | 256 KB, mapped 0x100000-0x13FFFF; segment 0 mirrors file 0x0000-0xBFFF | high |
| Board variant | strap RP0H (ESFR 0xF108) bits 1-2: ≠ 0 = **variant A** (production expected), = 0 = **variant B** (calibration RAM on CS2, extra RAM 0xC000-0xD7FE, CAN2/CCP with calibration writes). Which one the car has is unknown (§18 item 1) | high (code), med (meaning) |
| Time bases | T1 and T8 = fCPU/64 = **4 µs/count** (T01CON/T78CON high byte 0x43, `hw_init_capcom_timers` 0x11801E); T5 = 0.5 µs; CC26 1 ms OS interrupt | high |
| Crank | VR sensor, 60-2 wheel, **P2.15 = CC15 = T7IN** (also drives T0IN/CAPIN); 120 positions per 720°, 1 position = 6° | high |
| Cam / phase | P8.1 = CC17 input captured but not used (phase from stored stop position, cal 0x005F = 1) | med |
| Ignition | wasted spark, two coils: **coil A CC1/P2.1 (cyl 1+4)**, **coil B CC2/P2.2 (cyl 2+3)**; CC8/CC9 maximum-dwell guards (one per coil in E3); pin high = dwell, falling edge = spark | high |
| Injectors | sequential, **CC13/CC14/CC11/CC12 → P2.13/P2.14/P2.11/P2.12**, active low | high |
| Knock | one sensor into a TPIC8101/HIP9011-type chip on SSC (CS P6.3), window strobe P2.0/CC0, integrator read on ADC ch2 by injected conversion | med |
| Idle actuator | stepper motor (0..204 steps), phase byte over SSC (CS P6.5), step ISR CC19 | high |
| Output driver | SPI smart low-side driver, 16-bit image 0xFDB6 (§9.2); chip select P6.2, or **P3.15 on variant B** | high |
| O2 heaters | directly driven pins **P8.0 (upstream)**, **P8.5 (downstream, driven in E3)** | high |
| Immobilizer line | P2.10, sampled by CC27 every 4.1 ms (§12) | high |
| Vehicle speed | wired VSS on P2.6/CC6 (CAN speed path present, disabled by cal 0x013E bit 6 = 0) | med |
| Diagnostics | single K-line on ASC0 (P3.10 TxD0 / P3.11 RxD0, P3.7 second RX input for the 5-baud address) | high |
| CAN1 | on-chip CAN 0xEF00, XP0, BTR 0x2B01 ≈ 250 kbit/s, 10 message objects (§9.4); wiring on the car unknown | high (configured) |
| **CAN2** | **second on-chip CAN 0xEE00, XP1, BTR 0x4900 ≈ 500 kbit/s, 5 message objects, CCP 2.1** (§14B); opened only on variant B; pins/transceiver on the car unknown | high (code), med (bit rate) |
| Main relay | P6.6 hold output, released by `os_power_off` 0x13E99C | med |

### 1.1 ADC channel map

PEC0 auto-scan every 1 ms, **channel n lands at RAM 0xF9B4 − 2n** (E2 0xF998 − 2n; whole block +0x1C) (high).
10-bit results (`& 0x3FF`; bits 12-15 = channel number). Descriptor contents are identical to E2: **no scaling change**
(`port/findings_h.md` §2). "Slot" = fault slot of the second fault engine (§14.5).

| Ch | Scan RAM | Signal | Processing → variable | Slot | Conf |
| --- | --- | --- | --- | --- | --- |
| 0 | 0xF9B4 (snap 0xF926) | O2-heater feedback 1 (upstream) | `lam_heater_control` 0x13198A, desc prog 0x6172 vs battery → heater resistance 0xE450 | 0x29 | med |
| 1 | 0xF9B2 (snap 0xF928) | O2-heater feedback 2 (downstream) | 0x13198A (desc 0x6188); **evaluated in E3** (cal 0x013B bit 1 = 1) | 0x2B | med |
| 2 | 0xF9B0 / injected → 0xF922 | knock integrator output | injected at window end (CC0); `knk_eval_cylinder` 0x12E526 | 0x06 | med |
| 3 | 0xF9AE | ignition coil primary feedback | trap-0x7F routine `isr_ign_coil_adc_diag` 0x115ABE | — | med |
| 4 | 0xF9AC | **throttle position** | desc 0x6366 → `sens_tps` 0xE29B, raw/4 0xE29E, closed-throttle learn 0xE76B, relative 0xE29C | 0x03 | high |
| 5 | 0xF9AA | **downstream O2 (catalyst monitor, rear trim)** | desc 0x6146 → `lam_o2_down` **0xE188** | 0x11 | high |
| 6 | 0xF9A8 | **coolant temperature** | desc 0x6332 (curve cal 0x33D2) → 0xE254 → ramp → **`sens_coolant` 0xE253** | 0x04 | high |
| 7 | 0xF9A6 | **upstream O2 (closed-loop control)** | desc 0x6134 → `lam_o2_up` **0xE189** | 0x10 | high |
| 8 | 0xF9A4 | battery / ECU supply | 4-sample avg 0xF9B6; desc 0x639C → `sens_batt_volt` 0xE59E = V·2048 → `adc_ubatt` 0xE598, 0xE596, `batt_volt_norm` 0xE2AE | — | high |
| 9 | 0xF9A2 / injected → 0xF92C | **MAP** | desc 0x637E → `load_map_w` 0xE590 = raw·64 → `sens_map` 0xE29A (filtered byte), **`sens_map_raw` 0xE29D** | 0x02 | high |
| 10 | 0xF9A0 | **A/C refrigerant pressure (pin 18)** | `ac_pressure_read` 0x11EE2C, desc 0x56B0 → 0xE302 → `ac_pressure` 0xE2FC (only after A/C was on once, §9.3) | 0x13 | high (func) / med (pin) |
| 11 | 0xF99E | **intake air temperature** | desc 0x6320 (curve prog 0x62DE, cal 0x013D bit 1 = 1) → 0xE255 → **`sens_iat` 0xE252** | 0x05 | high |
| 12 | 0xF99C | on/off input, plain 2.25 V comparison (both thresholds 0x1CD), option cal 0x0135 bit 2 = 1: selects alternate spark map 0x0301 via FD20.9 | `adc_ch12_threshold_input` 0x12B048 | — | high (behaviour) / low (signal) |
| 13 | 0xF99A | ignition-key line | debounced in the CC26 ISR → FD5C.9 = key off (< raw 0x8E ≈ 4.0 V); avg 0xF9B8 → `sens_key_volt` 0xE59A | — | high |
| 14, 15 | 0xF998, 0xF996 | unused | never read | — | high |

---

## 2. Memory map

### 2.1 Flash (file offsets)

| File range | CPU address | Contents | Details |
| --- | --- | --- | --- |
| 0x00000-0x03FFF | 0x000000 / 0x100000 | **Boot block** (E2 code except reset self-test 0x1A06-0x1D75, RAM-download limit 0x12C6, K-line state 15 at 0x23BE): reset 0x19F4, boot/app decision, K-line driver, boot KWP2000 + flash loader, CRC routines, export table 0x200, programming records 0x3D76-0x3DD3, ID strings 0x3F00-0x3FFF, boot CRC stamp 0x3EF4 | §3, §13 |
| 0x04000-0x07FFF | 0x104000 | **EEPROM emulation**: 2 banks × 8 sub-pages of 1 KB, each a full snapshot (bank A erased, live page 0x7800) | §11 |
| 0x08000-0x0805D | 0x108000 | calibration ID block (`RE043000…10126208AA  43`), CRC init word cal 0x005A = 0x3334, `FF FF` | §10 |
| 0x0805E-0x0F7DF | 0x10805E | **calibration data**, = range of the calibration CRC; tables end at cal 0x3555, 0x3556-0x77DB mostly erased | §15 |
| 0x0F7DC-0x0F7DF | 0x10F7DC | `9B CA DB 00` block-end marker (last bytes inside the CRC range) | §13.4 |
| 0x0F7F0-0x0F7FB | 0x10F7F0 | **calibration CRC descriptor** `{0x7E7B, 0x0001, 0x10805E, 0x10F7DF}` (far pointer prog 0x11045E) | §13.4 |
| 0x0FFF2 | 0x10FFF2 | **cal 0x7FF2 = 0xF0 → "programmed"** (the only boot→app gate; outside the CRC range) | §3 |
| 0x10000-0x10073 | 0x110000 | application header `RE043000…`, "10086355AA", "111RE0004300" ×3, program CRC 0xBDFB at 0x110010, init word 0x110070 = 0x3334, segment table {0x110210-0x11FFFF, 0x120000-0x12FFFB, 0x130000-0x13FFFF} | g_prog10 |
| 0x10110-0x10123 | 0x110110 | 17-char VIN `X7LLSRABH8H137285` + trailer `CB 1C 5C` (0x5C = VIN present) | §14.6 |
| 0x10210-0x1040F | 0x110210 | interrupt redirect table (4-byte `JMPS` per vector; unused vectors jump to themselves → WDT reset) | §4.6 |
| 0x10410-0x10415 | 0x110410 | RAM-test limit words (no longer read in E3) | |
| 0x10416-0x104BB | 0x110416, 0x110472 | boot→application call-back tables (12 + 18 far pointers) | §3.2 |
| 0x104F0-0x105FF | 0x1104F0 | crank pre-sync list and the synced 720° tooth schedule (42 entries) | §5.2 |
| 0x10600-0x106A5 | 0x110600 | ADC-injection descriptors, angle/injection dispatch 0x110608, coil lists, CC22 step table 0x11064E | §4 |
| 0x106A6-0x107AD | 0x1106A6 | **OS task table (32 entries)**, alarm tables 0x110726-0x11074D, job table 0x11074E, clear masks 0x11078E | §4.2 |
| 0x107AE-0x108E1 | 0x1107AE | CAN1 message-object configuration / descriptors / dispatch tables (E2 −0x40) | §9.4 |
| 0x108E2-0x1099F | 0x1108E2 | **CAN2** masks, object configuration 0x110902, object records 0x110934, DAQ buffer pools 0x11097C | §14B |
| 0x11100-0x11223 | 0x111100 | DTC / fault attribute tables (same addresses as E2) | §14.5 |
| 0x11224-0x11501 | 0x111224 | **CCP tables**: ID copy list 0x111228, memory-range tables 0x11124C (write) / 0x11126A (read), CRC-16/CCITT table 0x1112B0, DAQ blocks 0x1114B0, RESUME list 0x1114D4, DAQ ids 0x1114FC | §14B |
| 0x11502-0x11AD7 | 0x111502 | jump-table pool (CCP dispatcher 0x111502, OBD pager 0x111562, …), A/C descriptor 0x1116B0, RDLI source pool 0x1116C2 | §14 |
| 0x11AD8-0x11DA9 | 0x111AD8 | KWP session codes, service / LID / routine / IO tables, LID ranges 0x111D00, memory windows 0x111D0C / 0x111D54, **OBD service table 0x111D74 (9 entries)** | §14 |
| 0x11DAA-0x12561 | 0x111DAA | scaling curves, output-stage / fault-reaction table 0x111E2C (22 × 34 B), sensor descriptors 0x112134.., IO-control pool 0x1121B0, DTC/MIL routine array 0x112228, NVM descriptors 0x112238 / 0x11225C, interpolation descriptors 0x112320.., immobilizer lookup tables (byte pattern 0x1123C0, function level only), fault tables 0x11241C / 0x112458, DTC mask table 0x1124D0 | §7.4, §11 |
| 0x12562-0x3FFFF | 0x112562 | **application code** (91 % of the program region), library 0x13E65A-0x13F660; end-of-code guards `9B CA DB 00` at 0x11DFFC and 0x13FFFC; lone `reti` 0x11FFFE (vector 0) | §4-§14 |

### 2.2 RAM

| Range | Use |
| --- | --- |
| 0xB808-0xBF23 (DPP2 window) | CCP work area in the CS2 calibration RAM 0x10F800-0x10FFEF (variant B only) |
| 0xC000-0xC22F | external RAM: **CAN2 / CCP state**, CRO 0xC09E, DTO 0xC0A8, DAQ pools 0xC0D2.. (`fn_docs/b14.md`); E2 used only 0xC000 |
| 0xE000-0xE5FF | engine variables (`0xE0xx`-`0xE5xx`); boot uses 0xE000-0xE013 as checksum-routine parameters while in boot mode |
| 0xE61E-0xE77D | **NV-backed adaptation block 0xE61E (352 B)**: freeze frames, DTC counters, OBD counters (0xE68E PID 0x21, 0xE694 PID 0x31, 0xE717 PID 0x30), pending list 0xE69A, Mode 06 records, reset counters 0xE62E-0xE632 |
| 0xE780-0xE7FF | **checksummed preserved RAM**: 0xE780 = 0x539C − Σbytes(0xE7C0..0xE7FF); shared block 0xE780 (32 B; idle-stepper learn 0xE786.., immobilizer bytes, §12), fatal-reason pair 0xE7AC/0xE7AE, run marker 0xE7B0/0xE7B2, sensor/fuel adaptives 0xE7C0 (64 B) incl. lambda trims 0xE7E0/0xE7E1, knock adaptives 0xE7F4-0xE7F7, baro 0xE7F8 |
| 0xF600-0xF9FF | internal RAM: OS (alarm counters 0xF6FD.., queues 0xF709..), ISR data, injector cells 0xF97E-0xF994, ADC buffer 0xF996-0xF9B5, crank 0xF9CE-0xF9FE |
| 0xFA00-0xFBFF | crank RAM 0xFA06-0xFA20 and the ISR register banks (crank 0xFA30, injection 0xFA5A, coils 0xFA76, CC26 0xFAA8, CC0 0xFAB6, CC19 0xFAD2, CC22 0xFAFC, **CAN2 0xFB2E**) |
| 0xFC00-0xFCFF | boot/K-line shared cells (unchanged): request/response 0xFC1D.., K-line state 0xFC5C-0xFC6A, CRC checker 0xFC78-0xFC7E, ms counter 0xFC96, security delay 0xFCA6, reset status 0xFCA8, flash-unlock magic 0xFCD0-3 |
| 0xFD00-0xFDFF | bit-flag words: task group 1 0xFD00/02/04, **task group 2 0xFDAA/AC/AE**, OS flags 0xFD54/0xFD56, status 0xFD68-0xFD77, second fault engine 0xFD8C.. / 0xFDDA.., OBD live status 0xFD98-0xFD9E, stored / MIL pages 0xFDE4.. / 0xFDE6.., output image 0xFDB6, P2 inputs 0xFDB8, sync 0xFDCC, NV block 0xFDD0 (42 B), 0xFDFA |
| 0xFE00-0xFFFF, 0xF000-0xF1FF | SFRs / ESFRs (RP0H 0xF108, ADDRSEL2 0xFE1A) |
| 0x108000-0x10FFFF (variant B) | CS2 RAM over the calibration flash: every calibration read hits an editable copy |

---

## 3. Boot, startup and the boot ↔ application interface

1. **Reset 0x19F4** (`boot_reset_entry`, rewritten in E3): reads RP0H bits 1-2 and sets up variant A
   (BUSCON0-4 = 0x44AF/0x84AF/0x048F/0x84BF/0x84BF) or variant B (0x45AF/0x85AF/0x052F/0x85BF/0x85BF, XPERCON 0x0C03,
   PSW.USR0 as flag); SYSCON check, register and RAM pattern tests with **immediate limits** (0xF626-0xFDF8, 0xE000-0xE77E,
   variant B also 0xC000-0xD7FE; byte lanes 0xEF00-0xEFFF, variant B also 0xEE00-0xEEFF). Result in
   `boot_reset_selftest_status` 0xFCA8 (bit0 WDT reset, bit1 internal RAM, bit2 external RAM, bit4 byte lanes, bit10
   variant-B lanes). The header words 0x110410/0x110414 are no longer read; 0xFCAA is no longer written. (high)
2. **`boot_decide` 0x19C2** → `boot_check_programmed` 0x2C54 reads **cal 0x7FF2**: 0xF0..0xFE → far-jump to
   `[0x110416]` = **0x11858E `init_main`**; < 0xF0 or 0xFF → `boot_main_loop` 0x323E (KWP2000 reprogramming loop over
   K-line, P6.6 held). **No checksum is verified at startup.** In this image cal 0x7FF2 = 0xF0. (high)
3. **`init_main` 0x11858E** (order, `subsys/os.md` §2): FD56.1 (init) → **`init_hw_variant_probe` 0x118756** (variant B:
   FD56.2, ADDRSEL2 = 0x1083, write test 0x10FFF0/0x10FFFE) → *variant B only:* calibration flash copied to CS2 RAM
   (0x11CD30, 0x11CD7A), CCP area cleared (0x11CD0A), `ccp_stack_init` 0x11BDA6 → CAPCOM timers T1/T8 at 4 µs (0x11801E)
   → CC26 1 ms tick (0x12FFDE) → ADC + PEC scan (0x117924) → SSC (0x118000, 0x118D8C) → **interrupts on** → ports,
   output image 0xFDB6 = 0x0800 (0x117FAC; P3.15 low unless FD56.2) → wait ≤ 150 ms for battery ≥ 6 V (0x117F86) →
   injector outputs off, **XP3IC = 0x0A** (0x117E76) → CAN1 state clear (0x11A1EC) → CC27 immobilizer sampler
   (0x13E93C) → P2 input debounce (0x117F1E) → crank-input probe (0x118CBC) → K-line init (boot export 0x21A) →
   **software init 0x128700** (NV load 0x1387C6, module init lists 0x12C516/0x12C5E8, power state machine 0x1287DE,
   alarms 0x118216) → reset-reason bookkeeping 0x13EC30 → coil outputs off → CC0 → **crank front end 0x1179E4** → CC6/CC7
   captures → PWM0 (P7.0) → CC28 cluster output (P7.4) → SPI-driver diagnostics + CC22 sequencer (trap 0x60) → battery
   params → *variant B only:* `ccp_net_cmd(0)` 0x11C6AA (CAN2 start) → OS prescalers → **scheduler loop 0x118428**.
   (high/med)

### 3.1 Page-0 boot service table 0x200 (application → boot)

Far pointers the application calls with `extp #0` + `os_far_call` 0x13ED60. Boot addresses are the same as E2. (high)

| Slot | Target | Role | App caller |
| --- | --- | --- | --- |
| 0x202 | 0x323E | `boot_main_loop` | — |
| 0x206 | 0x2810 | **`cks_bg_verify_step`** — background flash CRC checker (boot, program, calibration), one byte per call from the scheduler idle path; started by the application (§13.4) | 0x118578 |
| 0x20A | 0x269C | `boot_flash_erase_sector` (magic-gated) | `flash_erase_page`, **0x11CDCC** (CCP store, variant B) |
| 0x20E | 0x24CC | `boot_flash_program` (magic-gated) | `flash_program_copy` 0x13EA1E, **0x11CF88, 0x11D0D4** (CCP store/resume) |
| 0x212 | 0x1E0C | `kline_init_sm` — K-line link-layer state machine (body of task 11) | 0x11BD72 |
| 0x216 | 0x1DF2 | 4 ms K-line housekeeping | 0x13E8B8 |
| 0x21A / 0x21E | 0x1D78 / 0x1DA6 | ASC0/K-line init / re-init | init_main, power-on hook |
| 0x222 | 0x3230 | `kwp_sa_delay_tick` — 8 ms decrement of the security-access delay 0xFCA6 (1250 × 8 ms = 10 s) | 0x13E8CE |
| 0x226 / 0x22A | 0x33D0 | `rets` stub | unreferenced |
| 0x22E | 0x2BD2 | `crc16_a001` (CRC of the NV snapshot) | NVM writer/reader |

The protected flash services run only when **0xFCD0..0xFCD3** hold the unlock magic (`'S'`/`'e'`, 0xAC/0x96, 0xF0,
0x5A); the application sets them around every NV or CCP flash write and clears them afterwards. (high)

### 3.2 Boot → application call-back tables

- **0x110416** (12 slots): [0] = **0x11858E `init_main`**; [1] 0x121FCE `diag_lamp_on_req`, [2] 0x121FD8
  `diag_lamp_off_req`, [3] 0x123860 `obd_service_dispatch`, [4] 0x12383E `obd_svc_session_abort`, [5] 0x123922
  `obd_resp_continue`, **[6] 0x12A1C8 `cks_report_callback`** (CRC-check report, faults 0x36-0x38), [7] 0x1239AC
  `obd_svc_stopcomm_clear`; [8] 0x12FFF6 `rets`; [9..11] 0x110010, 0x110070, 0x003FE6 (CRC data pointers). (high
  pointers, med roles)
- **0x110472** (18 slots, called from boot 0x0400-0x0466 when FD06.4 is clear): [0] 0x121F18 session start
  (0xE6BE = 1), **[1] 0x121F6E `kwp_service_dispatch`**, [2] 0x121FB6 session teardown, [3] 0x12208E `rets`,
  [4] 0x122090 LID 0x80 ident fill, **[5] 0x118650 `hw_outputs_safe_state`** (outputs safe before reprogramming),
  [6] 0x121FF8 "application has more to send" K-line hook, [7-9] 0x12FFF6 `rets`, [10-15] 0x11FDCC, 0x11FDD6, 0x11FDEE,
  0x11FE1E, 0x11FE36, 0x11FE0A boot permission gates (LIDs 0xF0-0xFF, upload, seed request, routine 0x82; function
  level only), [16-17] 0x12FFF8 `movb RL4,#0; rets`. (high pointers, med roles)

---

## 4. Operating system and scheduler

Detail: `subsys/os.md`. OS flag word: E2 0xFD5A.8..15 = **E3 FD54.13 (4 ms tick), FD54.14/.15/FD56.0 (queue A/B/C
overflow), FD56.1 (init), FD56.2 (board variant B), FD56.3 (crank hardware armed), FD56.4 (ignition re-init request)**.

### 4.1 Time base
- **CC26 compare ISR `isr_cc26_tick_1ms` 0x116112** (bank 0xFAA8, ILVL 6) adds 250 ticks → **1 ms**. Each call: re-arm
  crank channels if FD56.3; K-line byte timing; every 4th call sets **FD54.13 = 4 ms OS tick**; every 4 ms requests
  **XP3** (injection prime dispatcher; E2 XP1); samples ch13 (key) and ch8 (battery) into 4 ms averages and the
  undervoltage histories (raw 0xD5 = 6.0 V, 0x163 = 10.0 V); trap 0x7F (coil diagnosis 0x115ABE); every 10 ms task
  bit 8; restarts the ADC scan. (high)
- Watchdog: WDTCON = 0xF101 (**30.7 ms**) serviced only in the 4 ms tick (0x118044). Boot uses 152/420/301 ms.

### 4.2 Task model (OSEK-like basic tasks, two priority groups)
Group 1: `FD00` pending, `FD02` enable, `FD04` overrun. **Group 2 (new): `FDAA` pending, `FDAC` enable (0xFFFF at init),
`FDAE` overrun.** Activation idiom `bor FD04.n, FD00.n; bmov FD00.n, FD02.n`. `os_scheduler_loop` 0x118428: tick (if
FD54.13) → highest pending FD00 bit (`prior`), clear via mask table 0x11078E, far-call `[0x1106A6 + 4i]` → when FD00 = 0,
the same for FDAA (`[0x1106E6 + 4i]`) → otherwise one job from queues A > B > C (`[0x11074E + 4·id]`) → otherwise
`os_idle_hook` and boot service 0x2810. Run to completion; long tasks split into phases (0xE532-0xE53A). (high)

| Bit | Function | Trigger | Main content |
| --- | --- | --- | --- |
| FD00.15 | 0x139148 `os_task15_tdc` (2 phases) | every 180° crank (teeth 15/45/75/105) | RPM 0x132420, crank acceleration, **final advance 0x12B4BE**, injection start 0x13A41C, wall film, lambda mean; CCP DAQ trigger 0x120F8E (variant B) |
| FD00.14 | 0x1391EE `os_task14_cc0` | CC0 knock-window end | knock evaluation 0x12E526, `knk_oct_adapt_publish` 0x12F7A4 (new) |
| FD00.13 | 0x1391F8 `os_task13_tdc` | every 180° (teeth 20/50/80/110) | crank acceleration / roughness, **misfire monitor 0x13656A** |
| FD00.12 | 0x13A648 `os_task12_cyl` | teeth 26/86 and 56/116 | per-cylinder extra injection pulse |
| FD00.11 | 0x11BD72 `os_task11_kline` | ASC0 RX/TX ISR | K-line: boot service 0x1E0C |
| FD00.10 | 0x139228 `os_task10_33ms` | CC27 ISR, every 32.8 ms | immobilizer frame decoder (stub) |
| FD00.9 | 0x139276 `os_task9_4ms` (3 phases) | 4 ms tick | P2 debounce, SPI output refresh, power state machine 0x1287DE, heaters 0x13198A, fault debounce; CCP DAQ (variant B) |
| FD00.8 | 0x1393EA `os_task8_10ms` | 10 ms | CAN1 TX build 0x11B8B0 |
| FD00.7 | 0x13932A `os_task7_8ms` (4 phases) | 8 ms | TPS, fuel cut 0x12962C, O2 sensors 0x13143A, lambda controller 0x1302E4, **catalyst monitor 0x1337B4**, monitor scheduler 0x1330E6, monitors C/E, actuator tests |
| FD00.6 | 0x1393F4 `os_task6_16ms` (3 phases) | 16 ms | **base advance 0x126B92**, dwell 0x12B9FE, idle control 0x12DA94, A/C fan 0x11E0BA, wall-film parameters |
| FD00.5 / .4 | 0x13947E / 0x139484 | 32 ms | counter aging 0x13995A / lambda state machine, enrichment, EOI angle, monitor A |
| FD00.3 | 0x1394D8 | 64 ms | purge 0x125DBE, **rear O2 trim 0x131052**, VSS gear |
| FD00.2 | 0x11A1FA `os_task2_can` | XP0 / CAN1 event | CAN1 driver 0x11A90E |
| FD00.1 | 0x1394FC | 100 ms | external module, readiness copy 0x136D68; CCP DAQ list 5 (variant B) |
| FD00.0 | 0x13922E (3 phases) | end of the CC22 frame | `fault_react` 0x1283C4 over table 0x111E2C (§4.5) |
| **FDAA.15** | **0x11BDB4 `can2_task`** | CAN2 ISR 0x11D262 / driver | `can2_drv_dispatch` 0x11C470 |
| **FDAA.14** | **0x120ED2 `ccp_task`** | CAN2 TX-done call-back 0x11CAA4 | CRO processing 0x12007A, pending DAQ 0x12100C |
| FDAA.13..0 | 0x1395E0 `rets` | never | — |

Jobs (table 0x11074E): job0 32 ms, job1 64 ms, job2 128 ms, job3 256 ms (queue B); job5 256 ms, job6 512 ms, job7
1 s, job8 4 s (queue C). **Queue A and job 4 (`lam_adapt_learn` 0x11F858) are unreachable** (as E2). Alarm tables
0x110726/0x11072C/0x11073E/0x110748 (+0x40 against E2). (high)

### 4.3 Software interrupts and register-bank traps
- **XP3 0x114CD4 `isr_xp3_inj_prime`** (vector 0x43, XP3IC = 0x0A): continuation dispatcher (`jmpi [r12]`, bank 0xFA5A,
  default state list 0x110612) = pre-sync simultaneous injector priming (E2 used XP1). **XP2 0x114A06** applies new pulse
  widths to scheduled/open injections. **trap 0x7D 0x114E28** re-arms the injector compares. Shared bank 0xFA5A. (med)
- **XP1 0x11D262 `isr_xp1_can2`** (vector 0x41, bank 0xFB2E): CAN2 interrupt, activates FDAA.15. (high)
- trap 0x5F (crank sync reset, bank 0xFA30), 0x60 (CC22 sequencer start), 0x48 (CC19 bank), 0x62 (SPI-driver status
  debounce), 0x63 (knock window init), 0x7E (coil re-phase), 0x7F (1 ms coil diagnosis).
- Vector 0x29 = **ADC injected-conversion complete** 0x1140BC: descriptors 0x110600 {0x9000 → 0xF92C MAP,
  0x2000 → 0xF922 knock}. (high)

### 4.4 Fatal traps, reset reasons, power-down
- trap 0x64/0x65/0x66 → 0x11D214/0x11D22E/0x11D248 (E2 bytes): 0xE7AC = address of a counter (0xE631/0xE62E/0xE62F),
  0xE7AE = address − 0x6393, `srst`. trap 0x64: CC19 triple-copy check, NVM integrity; trap 0x66: impossible tooth
  value; trap 0x65 only from the end-of-code guard words. `os_reset_reason_update` 0x13EC30 counts them and
  unexpected/WDT resets in **0xE630** (LID 0x91). (high)
- **Ignition off** = ch13 key line < raw 0x8E for 8 ms → FD5C.9 → `pwr_state_machine` 0x1287DE (state 0xE37E: start →
  run → afterrun → shutdown) → `dtc_monitor` (end of drive cycle) → NV save (§11) → *variant B:* CCP RESUME flags
  0x11EFA0 and STORE 0x11CDCC → **`os_power_off` 0x13E99C**: interrupts off, clear run marker, **release P6.6**, wait
  (WDT serviced) until the supply collapses, else `srst`. (high/med)

### 4.5 CC22 sequencer + task 0 (output-stage diagnosis)
CC22 ISR 0x116E48 walks the step routines of table 0x11064E: per-output diagnostic check/arm/SPI-send triples for the
smart driver bits 8-14, plus test edges on P8.5/P8.0/P7.3. At the end it activates task 0, which runs `fault_react`
0x1283C4 over the **22 × 34-byte descriptor table at program 0x111E2C** (E2 0x111B42) and latches each output stage's
diagnostic result (open load / short) into the fault slots. (high mechanism, med per-output meaning)

### 4.6 Interrupt vector map (application)
CAPCOM: CC0 0x1164B2 knock window · CC1 0x114E70 / CC2 0x11541E coils · CC4/CC20/CC30 0x116C30/0x116CA4/0x116C6A
frequency capture (variant inputs) · CC6 0x116830 VSS · CC7 0x117752 P2.7 duty capture · CC8/CC9 0x115A5E/0x115A8E
max-dwell guards · CC11-CC14 0x11432C/0x114432/0x114120/0x114226 injectors · CC15 0x114042 tooth (< 500 rpm only) ·
CC17 0x113EB0 phase input · CC19 0x116952 idle stepper · CC22 0x116E48 sequencer · CC24 0x113000 tooth scheduler ·
CC25 0x114538 injection-start scheduler · CC26 0x116112 1 ms tick · CC27 0x116CDE immobilizer line · CC28 0x116382
cluster output P7.4. Timers: T1 0x116376, T8 0x11637C overflow extensions (0xF8F0/0xF8F2); T5 0x113FD0 stall
watchdog; T6 0x113F48 missing-tooth insertion. PWM 0x117896. SSC 0x115F4A/0x115F88/0x115FA4. **XP0 0x1177C2 CAN1,
XP1 0x11D262 CAN2, XP2 0x114A06, XP3 0x114CD4.** Boot ASC0: RX 0x3406, TX 0x35AA. Vector 0 slot → 0x11FFFE `reti`;
unused → self-jump. Full list: `subsys/os.md` §3.7. (high)

### 4.7 Library (0x13E65A-0x13E764, 0x13ECD0-0x13F660)
`os_far_call` **0x13ED60** (`push r5; push r4; rets`), far u32 read 0x13ED66, memcpy, 32-bit mul/div, LCG random
0x13ECF4, axis search (0x13EFA4/0x13EFF4/0x13F048/0x13F1A8, **new 0x13F1CE**), 1-D/2-D interpolation
(0x13F096/0x13F0B2/0x13F0CC/0x13F11A, equidistant 0x13E65A/0x13E69A), ~40 saturating helpers (**new
`lib_mul_u16_q8_sat_b` 0x13F496**; q12/q15 multiplies at 0x13F4B2/0x13F4C6), checksummed NV writes 0x13EA72/0x13EA8A,
redundant-copy store/check helpers. Byte-identical to E2 except the two insertions. Full list: `subsys/os.md` §6.

---

## 5. Crank, synchronisation and timing outputs

Detail: `subsys/crank_isr.md`. Code at 0x113000-0x1136DB keeps its E2 addresses; from `crank_segment_180` on it is
0x0C lower; crank RAM +0x1C.

### 5.1 Tooth time-stamping
CC15 captures T1 on every rising edge. **Above 500 rpm the CPU does nothing per tooth**: PEC6/PEC7/PEC1 store the
tooth time (0xFA14) and the previous one (0xFA08); tooth period = CC15 − 0xFA08 (4 µs). Below 500 rpm (180° time
> 60 ms) the CPU ISR 0x114042 runs on each tooth. (high)

### 5.2 Synchronisation (CC24 tooth scheduler 0x113000)
- Pre-sync list 0x1104F4: first tooth (period 0x1E..0x208D ticks) → 8 consecutive teeth with ratio 0.5-2.0 of the
  prediction `T(n−1)²/T(n−2)` → gap search: a gap is accepted at **2.5-3.5 × prediction**, T ≤ 100 ms; extra
  low-speed ratio checks against cal 0x34CE (0x0200) / 0x34D0 (0x0126).
- Synced: T7 = T0 = 1 at the first tooth after the gap; table **0x110504** (42 entries, second revolution from
  0x110582): 1/61 gap verify + cycle start; 5/25/35… crank-synchronous MAP sample; **15/45/75/105 `crank_segment_180`
  0x1136DC** (180° period, RPM, cylinder counter, task 15); 20/50/80/110 (task 13); 26/86 and 56/116 (task 12); 56-60
  arm/enter/exit the gap (T6 inserts the two missing teeth); 120 cycle wrap (T0 must equal T7).
- **Loss of sync / stop**: tooth > 33 ms, 180° > 1 s, T5 watchdog (~65 ms synced, ~200 ms unsynced), gap or T0≠T7
  error → FDCC.7 stopped. FDCC.9 = synced.
- Phase without a cam: stored stop phase 0xE791 + teeth counted before sync (cal 0x005F = 1). **E3:** `sync_gained`
  0x1135A6 always raises trap 0x7E (ignition re-sync); a failed gap-ratio test in `sync_gap_verify` 0x11334E no longer
  sets FDCC.12. (high/med)

### 5.3 RPM
`crank_calc_rpm` 0x132420: **0xE46E = RPM·8 = 0x3938000 / T180**, **0xE468 = RPM**, 0xE194 = RPM/32, 0xE195 =
clamp(2·RPM/32 − 50) ("RPM zoom" axis). **0xE474 = filtered RPM (1 rpm/bit)** written every 32 ms by
`crank_rpm_filt` 0x13253C — the RPM word in the diagnostic live blocks (§14.2). (high)

### 5.4 Angle → time scheme (all outputs)
Every angle event is two-stage: CCx compare on **T0 (tooth count)** fires the ISR at the reference tooth; the ISR then
programs CCx as **T1 compare toggle** at `tooth time + fraction × period/256`. (high)

### 5.5 Ignition outputs
Coil A (cyl 1+4) CC1/P2.1, coil B (cyl 2+3) CC2/P2.2, pointer-driven state machines (lists 0x11061A / 0x110628).
Spark tooth = reference tooth (19/49/79/109) − (adv+1)/16 teeth; dwell start = spark − F950 with
**F950 = min(F92E, 30-tooth time)**; the guard (CC8 coil A, CC9 coil B) forces the spark at 1.25 × dwell. Per-cylinder
values 0xF756..0xF759 = 255 − 0xE114..0xE117, firing-order index k (cyl 1-3-4-2). (high)

### 5.6 Injection outputs
CC25 scheduler 0x114538 sets per-cylinder reference teeth F764+k = F760 + {15,45,75,105}; the CCx ISR opens the
injector at the start tooth (pin low) and closes it at **T1 + pulse (0xF98E+2k, 4 µs units) + 0xF762**.
`inj_load_isr_vars` 0x12E390 publishes new pulses and raises XP2. Pre-sync priming: XP3 opens all four. **E3:** a cut
or skipped cylinder sets its CC channel to mode 0 and clears the interrupt request. (high)

---

## 6. Ignition

Detail: `subsys/ignition.md`.

### 6.1 Unit
**deg BTDC = 0.375 · raw − 23** for every advance byte (0xE0D8, 0xE3B0, 0xE114..0xE117, 0xE119, retards). Step 0.375°
is high (OBD PID 0x0E `ign_obd_pid0e_convert` 0x124736 and ISR geometry agree); the −23 offset is the OEM OBD
declaration (ISR geometry gives −24): TDC ≈ raw 61-63. Confirm with a timing light (§18 item 6). Unchanged from E2.

### 6.2 Chain
- **Base** `ign_base_advance_calc` 0x126B92 (16 ms) → **0xE0D8**: map **0x0199** (RPM axis cal 0x2A6E × load) +
  after-start / warm-up blend (maps 0x047D/0x04CE/0x051F by weight 0xE213), clamp. Dormant alternatives: 0x05B8
  (FD4A.12, needs cal 0x0137 bit 7), 0x024D/0x03B5 (FD4C.4, cal 0x013B bit 0 = 0), 0x0301 (FD20.9, ch12 input, live
  path but signal unknown). **E3 map 0x0199: +6..+26 raw (+2.3..+9.8°) at high load, light load unchanged.**
- **Mode/sum** `ign_mode_advance_sum` 0x12B6AA → **0xE3B0**; mode 0xE3B2: 0 crank (0xE196), 1 run (base + anti-jerk
  0xE123 + IAT + … − retard terms), 2 idle (idle-speed spark 0xE124, idle advance 0xE140).
- **Final** `ign_final_advance` 0x12B4BE per cylinder: r9 = E3B0 − knock retard 0xE145[k] → clamp 0..255 →
  **0xE114..0xE117**; 0xE119 = next cylinder's value (OBD PID 0x0E). Output stage 0x12B9B2 → 0xF756..0xF759. Patch
  point for a retard override: **0x12B55E-0x12B573** (dead fixed-advance code, cal 0x0150 = 0), spare cal
  **0x0B1C-0x0B1F** (`subsys/ignition.md` §4).
- **Dwell** `dwell_calc` 0x12B9FE: **F92E = 16 · (curve 0x0C99(battery 0xE598) · curve 0x0C95(RPM) / 128 + byte prog
  0x11212A (= 0))** T1 ticks (cal 0x013D bit 2 = 0 selects this path; maps 0x0CA1/0x0CF2 unused). Battery curve
  157,115,93,77,58,36,24,9 (1 bit = 64 µs). (high)

### 6.3 Knock control
- Chip (TPIC8101-type) programmed per window over SSC: prescaler 0x46, channel 0xE1, band-pass code (curves
  0x1294/0x129D/0x12A6 by RPM, + per-cylinder offset), gain (map 0x12B9), integrator TC (cal 0x131D). Window via
  CC0/P2.0 (E3 fix: a computed tooth 120 wraps to 0), integrator on ch2 → 0xF922.
- Detection `knk_eval_cylinder` 0x12E526: ratio 0xE3EA = (signal − offset cal 0x10D7)·gain cal 0x10EB / background vs
  threshold cal 0x2CF2[cyl] (= 1.0), enabled above coolant 160 raw (60 °C), not closed throttle.
- Retard `knk_retard_control` 0x12EED2: step from maps 0x1157/0x11A8 (**3..10 / 3..13 raw**, E2 up to 13/18), max
  **30 raw = 11.25°** (cal 0x1217); recovery 2 raw per 11-69 knock-free events. Adaptive per-cylinder retard
  0xE7F4..0xE7F7 (cap 4.5°/7.1°) in the high-load zone (cal 0x1203; E3 lower at the top RPM rows).
- **Lock-out**: knock while retard ≥ 27 raw (10.1°) at high load sets the cylinder in 0xE165 → fixed **14 raw = 5.25°**
  (cal 0x014C) until reset; same on knock-sensor fault (P0325).
- **New, dormant**: knock (octane) adaptation `knk_oct_*` 0x12F6F4-0x12FE62 (per-cylinder factor 0xE170, cells 0xE6FF,
  global weight 0xE686), enabled by cal 0x0137 bit 5 = 0 → applied retard equals E2. `knk_oct_adapt_publish`
  0x12F7A4 still writes 0xF78E (LID 0xAA byte 13; 0x00 here). (med code, high off)

---

## 7. Fuel

Detail: `subsys/fuel.md`.

### 7.1 Equation (speed density, everything in 4 µs T1 counts)
```
MAP term   m0 = min((E590>>7)*4 + E456(transient lead), baro cap (cal 0x3428 - E7F8)*8)  (+ altitude offset E298)
density    × (256+E291)/256         E291 = curve 0x2174(charge temp E2F6)
VE         E57E = … × (256 + 2*E0D7)/256     E0D7 = VE map 0x066C (RPM × MAP)   [0x0720 if FD4C.5]
lambda     × (256 + E406/64 + 3*E0CA)/256    E406 lambda factor (0x8000 = 1.0), E0CA purge
wall film  + E580                            X-tau transient fuel
enrich     × (256 + 8*E290)/256              E290 warm-up / after-start / full-load (32 = neutral)
adaptive   × (256 + E095)/256, + (E094 − 128)  lambda trims
           E552 = max(…, cranking fuel E550) → E54A = × (256 − E191)/256 (vacuum corr)
dead time  E54C = cal 0x341E (133) + 2*curve 0x21DD(battery)
pulse      E556[k] = E54A × split[k] + E54C → F98E[k] (ISR)        min pulse cal 0x3422 = 133 counts = 0.53 ms
```
(high for the chain, med for some scale factors.) The fuel code is the E2 code relocated; E3 adds two start-path
details (per-cylinder start trims split by idle closed loop FD26.7, all neutral; extra start-classifier gates).

### 7.2 Cuts and limits
- **Rev limiter: fuel only, 6000 rpm (cal 0x2C62 = 0x1770), release 9 rpm below (cal 0x2C68)**; 5500 rpm (cal 0x2C60)
  when FD4A.12 (dormant: needs cal 0x0137 bit 7; then input P2.5 and E2B0 > cal 0x2233 = stopped or low gear, set in
  `vss_pulse_monitor` 0x13C49E; it also selects spark map 0x05B8, curves 0x1500/0x098B and pauses the misfire
  monitor). No spark cut. (high, values unchanged from E2)
- Overrun cut FD1A.3 (`fuel_cut_logic` 0x12962C): closed throttle, warm (cal 0x0944 = 109, **E2 123**), RPM above idle
  target + offset; resumes cylinder by cylinder; **E3 hold offsets cal 0x0952/0x0953 = 10/5 (×32 rpm, E2 16/16)**.
  Flood clear FD1A.11 (full throttle while cranking).
- Fuel = 0 when FD1A.10 (rev limit), FD1A.11, FD1A.3, engine not running/synced (FD68.7), FD20.9 cut, or immobilizer
  not authorised.

### 7.3 Lambda
Upstream O2 0xE189 vs cal 0x014B (46 ≈ 0.45 V) → FD2C.4/.5; PI controller `lam_controller` 0x1302E4 → **0xE406**;
closed loop below 5120 rpm (cal 0x1497), coolant > cal 0x149C; open-loop full-load target curve **0x14EC** (E3: λ-factor
128 = no enrichment up to 2450 rpm, 220-255 above; E2 150 everywhere below 3200 rpm). Bias curves 0x14A2/0x14AB raised
in E3 (richer switch point). Adaptives **0xE7E0 (additive) / 0xE7E1 (multiplicative)** (128 = neutral), per-band cells
0xE7E7..0xE7F0. Heaters: heater 1 (P8.0) always; **heater 2 (P8.5) driven in E3** (cal 0x013B bit 1). Canister purge:
map 0x2AA0, vapour learn 0xE350 → factor 0xE0CA; valve PWM P7.0. (high/med)

**Downstream O2 trim (new in use)**: `lam_rear_control` 0x131052 (64 ms) + `lam_rear_learn` 0x131272, enabled by
`fuel_options` cal 0x0132 bit 3 (E3 0x88, E2 0x80): a PI loop on the post-catalyst sensor 0xE188 against target map
cal 0x154C; its output **0xE424** (limits −3000/+2000) is added at each upstream switch, shifting the mixture. Code and
calibration identical to E2, where the bit was clear. (high code, med direction/size; `subsys/fuel.md` §5a)

### 7.4 Wall film
Film mass / time constant from coolant-banded 5×5 maps (cal 0x1E0D-0x1EEE) chosen through the pointer table at prog
0x6344/0x6346/0x6352/0x6354 (= program 0x112344..); interpolation descriptors at program 0x112320.. . E3 changed the
crank-window deadband (cal 0x3436 = 6000/3000) and the tip-in thresholds (cal 0x346C). (high for the table, med units)

---

## 8. Sensors and physical units

Detail: `questions/q_units.md` (every conversion unchanged from E2; only addresses moved).

### 8.1 Conversion routine
`adc_convert_desc` 0x12AD44 with 16-byte descriptors in program flash (0x112134.., 0x1116B0, prog 0x61xx-0x63xx):
offset, gain, optional curve, min/max limits → status 1/2 for the fault logic. (high)

### 8.2 Raw → engineering (logger reference)

| Signal | RAM | Formula | Conf |
| --- | --- | --- | --- |
| Timer tick | — | 1 count = 4 µs | high |
| Injector pulse | 0xE556/0xF98E, 0xE564/0xE565 | open time = count × 4 µs | high |
| Dwell | 0xF92E | count × 4 µs | high |
| Engine speed | 0xE468 / 0xE474 (word) | rpm = raw | high |
| Engine speed | 0xE46E | rpm = raw / 8 | high |
| Engine speed | 0xE194 | rpm = raw × 32 | high |
| Spark advance | 0xE114..E117, 0xE119, 0xE3B0 | °BTDC = 0.375·raw − 23 | high step / med offset |
| Coolant, IAT | 0xE253/0xE254, 0xE252/0xE255 | °C = 0.625·raw − 40 | high (OBD PIDs 0x05/0x0F) |
| **MAP** | 0xE29D / 0xE29A (byte, raw ADC/4) | **kPa = round(raw·92/256) + 10 ≈ 0.359·raw + 10** (OBD PID 0x0B, `diag_pid_load_conv` 0x1246D0) | high that the ECU reports this; physical accuracy §18 item 4 |
| Throttle | 0xE29E (raw/4) | % = raw·100/255 (PID 0x11) | high |
| O2 voltage | 0xE189 up / 0xE188 down | V = raw × 0.00977 (PID 0x14/0x15) | high |
| Battery | 0xE59E | V = raw / 2048; ch8 1 count = 28.2 mV | high |
| Battery (LID cell) | 0xE2AE `batt_volt_norm` | V = 8 + raw/32 (saturates at 16 V) | med-high (§18 item 5) |
| Vehicle speed | 0xE2AF | km/h = raw; km/h = 169984 / F8CE (F8CE = pulse period, 4 µs) ≈ 5295 pulses/km | high unit / med pulses |
| A/C pressure | 0xE2FC | V_pin = 0.180 + 0.01314·raw; bar scale not in code | med / low |
| Lambda factor | 0xE406 | λ-correction = raw / 0x8000 | high |
| Lambda trims | 0xE7E0 / 0xE7E1, 0xE094/0xE095 | 128 = neutral | med |
| Idle target | 0xE13D / 0xE3DC | rpm = raw·16 / rpm = raw | high |
| Load (PID 0x04) | 0xE0B4 | % = raw·100/255 | high |

---

## 9. I/O, actuators and pin tables

Detail: `questions/q_io.md`.

### 9.1 Port-pin table (code evidence)

| Pin | CC | Dir | Function | Conf |
| --- | --- | --- | --- | --- |
| P2.0 | CC0 | out | knock-chip integration window | high |
| P2.1 / P2.2 | CC1 / CC2 | out | ignition coil A (cyl 1+4) / coil B (cyl 2+3) | high |
| P2.3 | — | in | **A/C request switch** → FDB8.3 | high |
| P2.4 | CC4 | in? | frequency capture (variant input) | low |
| P2.5 | — | in | switch → FD68.1 (gear / alternate-map gate, part of dormant FD4A.12) | med |
| P2.6 | CC6 | in | **vehicle-speed sensor** | med |
| P2.7 | CC7 | in | alternative A/C PWM request input (used only with cal 0x013D bit 5 = 1; not here) | med |
| P2.8 | — | in | load input (active low) → FD68.3: idle air step, idle floor, idle spark offset, idle learning off; **probably the cabin blower signal, climate panel pin A4** (`subsys/sensors_idle_ac.md` §4.3.1) | high (code) / med (identity) |
| P2.9 | — | in | **power-steering pressure switch** → FD68.2 | med |
| P2.10 | CC27 | in | **immobilizer line** | high |
| P2.11-P2.14 | CC11-CC14 | out | injectors (k2, k3, k0, k1) | high |
| P2.15 | CC15 | in | **crank 60-2** (also T7IN) | high |
| P3.8/P3.9/P3.13 | SSC | io | SPI to knock chip, output driver, stepper driver | high |
| P3.10/P3.11, P3.7 | ASC0 | io | **K-line** TxD0/RxD0; P3.7 second RX input for 5-baud detection | high / med |
| **P3.15** | — | out | **E3: chip select of the output driver on board variant B** (low on variant A) | high |
| P4.6 | — | out | set high at init; probably CAN1 TxD idle level | low |
| P5.0-P5.15 | — | an | AN0-AN15 = ADC channels (§1.1) | high (port) / med (per pin) |
| P6.2 / P6.3 / P6.5 | — | out | SSC chip selects: output driver (variant A) / knock chip / stepper driver | med/high/med |
| P6.6 | — | out | **main-relay hold** | med |
| P7.0 | PWM0 | out | **canister-purge valve PWM** | med |
| P7.3 | — | out | alternative-mode output `out_altmode_p73` 0x13CB3C (dormant); load unknown | low |
| P7.4 | CC28 | out | **instrument-cluster output**: fuel-consumption pulse train or PWM gauge | med |
| P8.0 / P8.5 | — | out | **upstream / downstream O2-sensor heater** (`lam_heater1_drive` 0x11FF96 / `lam_heater2_drive` 0x11FFB2) | high |
| P8.1 | CC17 | in | cam/phase input, unused | med |
| P8.7 | — | out | crank-synchronous strobe | low |

### 9.2 SPI output-driver image 0xFDB6
Sent as four tagged nibbles (`0x2n 0x3n 0x4n 0x5n` + 0xBF) over SSC. Only bits 8-14 are ever written. Requests are E2
FD70/FD72 → E3 FD6C/FD6E with the same bit numbers. (high)

| Bit | Request | Load | Conf |
| --- | --- | --- | --- |
| 8 | FD6C.9 | coolant over-temperature lamp (on > 117.5 °C) | med |
| 9 | FD6C.10 | **lamp, most likely the MIL** — `mil_lamp_output` 0x12FEFC, enabled by cal 0x013B bit 6 (**set in E3**, clear in E2); steady / blinking / bulb check; cleared by OBD Mode 04 (0x1247CE) | high (gate), med (MIL) |
| 10 | FD6E.10 | **A/C compressor clutch relay** | high |
| 11 | FD6C.15 | **main relay / power latch** (on at init) | med |
| 12 | FD6C.14 | **fuel pump relay** | high |
| 13 | FD6C.13 | cooling fan low | high |
| 14 | FD6C.12 | cooling fan high | high |

### 9.3 A/C and pin 18
- Request P2.3 → delay cal 0x095 → FD68.15 A/C on → clutch state machine `ac_clutch_state` 0x11EA56 → FD6E.10 → FDB6.10.
  E3 keeps the A/C flags in RAM bytes 0xE077-0xE092 (E2 bit flags).
- The compressor logic reads no blower input: the climate panel feeds the A/C button from + accessories (panel pin B1,
  L90 service manual 62C), and the blower signal (panel A4, probably P2.8) only acts on idle control (§9.1). (high code /
  med wiring)
- **Pressure (ch10, pin 18) is read only if cal 0x013F bit 1 = 1 (yes) and FDD2.0 = 1** (A/C switched on at least once
  since init). Before that, pin 18 is ignored completely (DTC actively cleared).
- After that: < 0.15 V or > 4.75 V → fault slot 0x13; 0.44 V low-pressure cut; fan stages **1.63/2.55/3.33 V,
  hysteresis 0.53 V** (E3 cal 0x2A30-0x2A36 = 110/180/240/40; E2 1.63/2.94/3.20 V); 1.76 V idle-up; 3.86 V
  high-pressure cut. Compressor cut also above **6592 rpm** (cal 0x006D, E2 7008), below **640 rpm** (E2 608), no
  engagement above 5952 rpm, coolant overheat ≈ 115 °C.
- Reusing pin 18 for another input needs a code patch at `ac_pressure_read` 0x11EE2C (read 0xF9A0 directly), because of
  the gating above. (high)

### 9.4 CAN
- **CAN1** `can_init_2` 0x11A4F2: BTR 0x2B01 (≈250 kbit/s at 16 MHz), 10 message objects (1,2,3,4,5,8,9,10,14,15) with
  IDs from cal 0x3500.. = **0x1AE, 0x201, 0x0FA, 0x77A, 0x633, 0x386, 0x49A, 0x022, 0x102, 0x60E** (same as E2);
  object 4 (0x77A) = vehicle speed RX, inactive (cal 0x013E bit 6 = 0). Tables 0x1107AE-0x1108E1. Reached from task 2,
  so live in software; **E3:** PCIR 0xEF02 = 0 on variant B. Physical wiring on the car unknown. (high configured / med IDs)
- **CAN2** (new): module 0xEE00, BTR 0x4900 (≈500 kbit/s), objects 1-5 = RX 0x7E8 / TX 0x7EA-0x7ED, CCP 2.1. Opened only
  on variant B (§14B).

### 9.5 Idle, fans, other auxiliaries
- Idle target 0xE13D (curve cal 0x1078: **1200 rpm at −40 °C** (E2 1248) → 752 rpm from 70 °C), A/C floor 848 rpm,
  power-steering floor 864 rpm, MAP-fault floor 896 rpm. PI control `idle_control` 0x12DA94 + feed-forward 0xE3C2 →
  stepper position 0xE786 (0..204); adaptive 0xE7CE (job 8).
- Fans `fan_control` 0x125954: low on at **coolant 220 raw = 97.5 °C** (cal 0x0152), off below 94.4 °C; high above
  101.3 °C; overheat 115 °C; after-run from 98.1/101.9 °C for at most ≈ 10.4 min; A/C pressure stages (§9.3).
- Fuel pump: prime cal 0x07E2 at key-on, then runs while turning.
- Cluster P7.4: fuel-consumption pulses (accumulator / cal 0x2C88) or PWM gauge mode.

### 9.6 Connector pins (90-pin ECU connector)

The firmware defines **MCU** pins only. The "external" column is from forum pinouts for EMS3132 (Logan/Clio/Megane),
not from Siemens/Renault documentation, and must be confirmed with a continuity test (§18 item 10).

| Connector pin (external, unverified) | Function (external source) | Firmware side | Agreement |
| --- | --- | --- | --- |
| 18 | A/C refrigerant pressure sensor signal | ADC ch10 / P5.10, 0x11EE2C | consistent (the A/C code treats it as pin 18) |
| 56 | K-line (diagnostics) | ASC0 P3.10/P3.11 | consistent |
| 26 | "L-line" | none — no L-line handling (5-baud init is received on the K-line RxD) | n/a |
| 30 | +12 V supply | ch8 battery / ch13 key are inputs, not identified to pins | — |
| 3 | ground | — | — |
| 63 | upstream O2 heater, low side | P8.0 (`lam_heater1_drive` 0x11FF96) | plausible |

Sources and the search status are in `../e2/FIRMWARE.md` §9.6 and `questions/q_io.md` §8. No complete, reliable public
pin table was found; the rest of the connector (including the MIL lamp line, the downstream heater and any CAN pins)
must be traced on the car/harness.

---

## 10. Decoded calibration structures (byte-gap results)

Every byte of the image is attributed (§19). Structures found in the formerly unexplained runs (`port/findings_j.md`
§7, `gaps/g_cal.md`):

| Where | Structure | Reader | Conf |
| --- | --- | --- | --- |
| cal 0x0000-0x005D | ID block (`RE043000…10126208AA  43`), CRC init word cal 0x005A, `FF FF` | boot 0x2810 | high |
| — | E2 override pointer-lists cal 0x005E-0x025D: **absent in E3** (E2 reader removed) | — | med |
| cal 0x00AA-0x3555 | bodies of maps/curves/arrays whose first element the code reads | see `gaps/g_cal.md` §3 | high/med |
| cal 0x09A9-0x0A04 | dtc2 fault-counter step table, 46 × {step, ageing mask} | `dtc2_set_clear_fault` 0x129DAA | high/med |
| cal 0x16C5-0x1701 | SID 0x30 actuator parameter records | pool prog 0x1121B0 → `kwp_io_control` 0x122FD6 | med |
| cal 0x1843-0x18B1 | `dtc_debounce_cfg`, 37 × {confirm count, MIL-off count, report step} — **byte 0 non-zero in E3** (§14A) | `dtc_confirm` 0x13533C, `dtc_report_fault` 0x134AFC | high |
| **cal 0x2E7A-0x2EC3** | **DTC P-code table**: 37 little-endian words, `FFFF` = no code | `dtc_get_code` 0x1356AA | high |
| cal 0x2EC4-0x2ECB | `dtc_mil_mask`, 4 words EFFF DFFF … (widened in E3) | `dtc_update_mil` 0x134D40, `dtc_confirm` | high |
| cal 0x2EBE/0x2EC0/0x2ECC/0x2ECE/0x2ED0 | misfire codes P0301/P0302/P0303/P0304/P0300 for ids 0x22/0x23 | `dtc_get_code` | high |
| cal 0x3500-0x3527 | 10 CAN1 message-object configuration words | `can_init_2` 0x11A4F2 | high |
| cal 0x1351-0x13C0, 0x1465-0x1484, 0x2D12-0x2D53 | new knock-adaptation tables / scalars (placeholders, feature off) | `knk_oct_*` | high |
| cal 0x77DC / 0x77F0 | block-end marker / **calibration CRC descriptor (real CRC, checked)** | boot 0x2810 | high |
| prog 0x1104F0-0x1105FF | crank schedule tables | CC24 ISR | high |
| prog 0x111100-0x111223 | fault attribute tables (chained fault 0x111100, freeze-frame code 0x11113C, status index 0x111178, Renault display code 0x11119D, monitor type 0x1111C2, scan list 0x1111E7) | DTC engine | high |
| prog 0x111224-0x111501 | CCP tables (§14B) | CCP slave | high/med |
| prog 0x1116C2-0x111AD7 | RDLI source-address pool (0x56C0 = constant-0 pad) | 0x1222DA | high |
| prog 0x111D0C / 0x111D54 | memory read/write windows (9 RAM / 4 flash) — **real values, not locked** | `diag_mem_range_check` 0x11FE40 | high |
| prog 0x111E2C | output-stage / fault-reaction table (22 × 34 B) | `fault_react` 0x1283C4 | high/med |
| prog 0x112228 | DTC/MIL routine array {`dtc_scan_and_latch` ×2, `lamp_fault_priority_a/b`} | 0x137494 | med |
| prog 0x11241C / 0x112458 | fault → adaptive-clear and ageing-counter tables | 0x129BCE, 0x13995A | high/med |
| prog 0x1123C0 (byte pattern) | two 16-byte immobilizer lookup tables (function level only, §12) | not analysed | low |
| boot 0x27A-0x3D7 | boot KWP command table, SID→sub-table map, K-line jump table, ASC0 state tables | boot | high |
| boot 0x3D76-0x3FFF | programming records, seed constant (purpose level), ECU-ID strings (`S110140023A0`, `S120161004A5`, `877141290`…), boot CRC stamp 0x3EF4 | boot 0x9B0, 0x2810 | high |

---

## 11. Non-volatile storage (EEPROM emulation)

Detail: `subsys/nvm.md`, `port/findings_k.md`. Format identical to E2.

- File 0x4000-0x7FFF = 2 banks × 8 sub-pages of 1 KB. Each written sub-page is a complete snapshot:
  `[u32 counter][blocks][u16 CRC-16/A001 at +0x1F0][discrete records from +0x1F2…][…FF…][u32 footer = 0x5CB4A746 −
  counter at +0x3FC]`. This image: bank A erased, bank B pages 0-6 (counters 0x2AC9..0x2ACF), **live page 0x7800**. (high)
- Descriptor group A 0x112238: **0xE61E (352 B, adaptations / OBD)**, 0xFDD0 (42 B, DTC/counters), **0xE780 (32 B,
  shared block)**, 0xFDFA (2 B), **0xE7C0 (64 B, sensor/fuel adaptives)**; group B 0x11225C = first two blocks, used by
  the start-up load when FD44.0/.1 are clear. No block was added for Euro 3: the new OBD counters and lists live inside
  0xE61E.
- 0xE780 is a shared block: checksum word, learned idle-stepper positions 0xE786.., the immobilizer bytes (§12), other
  adaptation bytes. The discrete-record area holds immobilizer records (not documented here).
- Routines: **`nvm_write_snapshot` 0x119368** (programs and erases flash; from `pwr_state_machine` 0x128940 and the KWP
  ECU reset 0x12AAD4), **`nvm_read_snapshot` 0x119898** (flash → RAM), `eep_find_first_blank` 0x119CF8, page scan
  0x119D7C, start-up load `nvm_startup_load` 0x1387C6, records `eep_write_word` 0x119C7C, `flash_program_copy`
  0x13EA1E. (The E2 names `nvm_restore_all` / `nvm_save_all` had the roles reversed, §17.)
- Status bits: 0xFD52.12 snapshot loaded, 0xFD52.15 flash program done, 0xFD54.0 record write error, 0xFD54.1 CRC OK,
  0xFD54.2 both banks blank, 0xFD54.3 no valid snapshot. (high/med)

---

## 12. Immobilizer

The ECU has a Renault/Dacia UCH-linked immobilizer (input P2.10 sampled by CC27, task FD00.10; master option cal 0x013E
bit 5, 0 = active in this image). The E3 functional write-up (purpose/inputs/outputs; E3 addresses, flags and cal) is
[subsys/immo_full.md](subsys/immo_full.md); the complete E2 decode (the same logic, the car's code) is
`re/e2/subsys/immo_full.md` with the summary in `re/e2/FIRMWARE.md` §12. The E3 per-function entries in `fn_docs/`
point to the E2 ones.
---

## 13. Boot loader, K-line driver, security access, checksums

Detail: `subsys/diag_comm_boot.md`. The boot block is the E2 boot block except three code areas (§2.1).

### 13.1 K-line physical and link layer (shared by boot and application)
- ASC0, **10417 Bd**, half-duplex on one K-line. RX/TX state machines 0x3406/0x35AA (tables 0x3BA/0x3C8).
- **5-baud init only** (`kline_init_sm` 0x1E0C, sampling P3.7 and P3.11): address bytes **0x7A** (sets
  `kline_proto_flags` 0xFDFE.0), **0xFA** (.1) and **0x33** (.2, ISO/OBD, only when FD06.4 is clear). The ECU answers
  **0x55**, **KB1 = 0xD0** (0xE9 for 0x33), **KB2 = 0x8F**, expects the inverted KB2 and replies with the inverted
  address. **E3:** in state 15 the 5.12 s session time-out is reloaded when FD06.7 is set, so OBD multi-frame responses
  also restart it. (high constants; med byte order — verify with a capture.)
- **Header** (`asc0_rx_hdr` 0x3474): format byte with the length in its low 6 bits, source **0xF1**; physical mode
  `fmt & 0xC0 = 0x80`; functional/OBD mode `0xC0` with target **0x33**; data; checksum. Request bytes land at 0xFC1D...
- In the application the K-line is serviced by task 11 and handed to `kwp_service_dispatch` 0x121F6E through call-back
  0x110472[1]. (high)

### 13.2 Boot-mode KWP2000
Command table entries {u8 match, u8 flags, u8 length, u8 0, u16 handler}; service → sub-table map 0x36A: 0x21 (ECU-ID
LIDs 0x9A-0x9C), 0x27 SecurityAccess, 0x31 routine (checksum 0x82), 0x34 RequestDownload, 0x35 RequestUpload, 0x3D
WriteMemoryByAddress, 0x82, 0x3E. Handlers: 0x816/0x89C parameter pages, 0x9B0 ECU-ID strings, 0xB02 / 0xBF8 security
access, 0xD6A checksum routine, 0xEDA flash write, 0xCD4 flash erase, 0x115C memory read, **0x1258 RAM write — E3 window
0xE000-0xE5CE** (E2 0xE1FF), flash driver for the AM29F-type device. (high)

### 13.3 Security access (function level only)
`kwp_security_request_seed` 0x0B02 (SID 0x27, positive 0x67): request-seed sub-functions 0x81/0xFD return a 4-byte seed
from `kwp_get_seed` 0x13F2; send-key sub-functions 0x82/0xFE (handler 0xBF8) compare with a computed value; success
sets `boot_mode_flag` 0xFC19 = 0x20 (programming granted). **Exists only in the boot loader; the application KWP table
has no SID 0x27.** The seed constant in programming record 0 (boot 0x3DA2/0x3DA3) differs from E2; no value or
algorithm is given here. The CCP slave has its own GET_SEED/UNLOCK (§14B), also not analysed.

### 13.4 Checksums
- `crc16_a001` 0x2BD2 (CRC-16/ARC family, reflected poly 0xA001), `crc16_a001_byte` 0x2C22, `crc16_ccitt` 0x6CC
  (reflected 0x8408, init 0xFFFF, download frames); new in the application: CRC-16/CCITT table (poly 0x1021) at
  0x1112B0 for CCP BUILD_CHKSUM. (high)
- **Background flash CRC checker `cks_bg_verify_step` 0x2810** (one byte per idle call), request word 0xFC78:

  | Check | Range | Stamp (E3, recomputed = stored) | Init | Fault |
  | --- | --- | --- | --- | --- |
  | Boot | 0x0000-0x36BD | 0x3EF4 = **0x3229** (E2 0x2716) | word 0x3FE6 "A0" | 0x38 |
  | Program | 0x110210-0x11FFFF, 0x120000-**0x12FFFB**, 0x130000-0x13FFFF | 0x110010 = **0xBDFB** (E2 0x2FBA) | 0x110070 = 0x3334 | 0x37 |
  | Calibration | 0x10805E-**0x10F7DF** | cal 0x77F0 = **0x7E7B** (stock file 0xFEA3; E2 cal 0x7FE0 = 0xF5FF) | cal 0x005A = 0x3334 | 0x36 |

  Started by tester routine `31 82 00` and by the application (`dtc2_cycle_maturation` 0x129C66 writes fc78 = 0x1000 at
  0x129C8E); `cks_report_callback` 0x12A1C8 chains the checks and reports faults 0x38/0x37/0x36. **E3:** the
  calibration result is ignored on variant B. Mode 09 INFOTYPE 06 (CVN) returns the calibration accumulator 0xFC7E.
- **The CRCs do not block start-up** (only cal 0x7FF2 does), but a patched image with stale stamps sets faults
  0x36/0x37 and fails routine 0x82. A changed calibration needs cal 0x77F0 recomputed (init = cal word 0x005A); cal
  0x77E0-0x7FFF is outside the range. `9B CA DB 00` (cal 0x77DC, 0x11DFFC, 0x13FFFC) is a block-end marker (decodes as
  `trap #0x65; rets`), not a checksum. (high)

---

## 14. Application diagnostics — KWP2000 / OBD-II service and identifier map (logger basis)

Detail and every field: `questions/q_kwp_app.md`. **For a logger nothing changes against E2 except LID 0xAA (13 bytes):
same SIDs, sessions, LIDs, lengths and byte order; only the RAM behind each byte moved.**

### 14.1 Dispatchers and services
- **KWP2000 enhanced** `kwp_service_dispatch` 0x121F6E, table **0x111ADC** (12 × 6 B `{SID, access, far handler}`),
  physical addressing, tester 0xF1. Positive SID = request + 0x40; negative = `7F <SID> <NRC>` (0x11, 0x12, 0x21, 0x22,
  0x78).
- **OBD-II** `obd_service_dispatch` 0x123860, table **0x111D74** (9 entries, functional address 0x33).

| SID | Service | Resp | Handler | Access | Notes |
| --- | --- | --- | --- | --- | --- |
| 0x10 | StartDiagnosticSession | 0x50 | 0x122324 | 0x0F | sessions **0x80, 0xA0, 0xB0, 0xC0** (0x80 only after 5-baud address 0x7A) |
| 0x11 | ECUReset | 0x51 | 0x122D3A | 0x0F | sub-table 0x111BF4 |
| 0x14 | ClearDiagnosticInformation | 0x54 | 0x122CAE | 0x8F | `14 FF 00` all / `14 00 00` group |
| 0x21 | ReadDataByLocalIdentifier | 0x61 | 0x12239C | 0x0F | §14.2 |
| 0x2C | DynamicallyDefineLocalId | 0x6C | 0x1226AE | 0x0F | 0xE0: one LID; 0xE1: ≤ 12 memory items inside the windows |
| 0x30 | InputOutputControlByLocalId | 0x70 | 0x122FD6 | 0x4F (immo-gated) | LIDs 0x80-0xA8, 0xB5; ctrl 00 / 01 / 11 |
| 0x31 / 0x32 | Start / StopRoutineByLocalId | 0x71 / 0x72 | 0x122E0C / 0x122F1C | 0x0F | RIDs 0xA0-0xA4, 0xA6 (actuator tests, adaptation clear) |
| 0x3B | WriteDataByLocalId | 0x7B | 0x122B0C | 0x0F | LID 0x81 = VIN record (written to 0x110110 at power-down) |
| 0x3D | WriteMemoryByAddress | 0x7D | 0x122A2A | 0x4C | RAM windows only, 1-6 bytes |
| 0x3E | TesterPresent | 0x7E | 0x1220E2 | 0x8F | |
| 0x82 | StopCommunication | 0xC2 | 0x1220BE | 0x8F | |

No SecurityAccess, no ReadMemoryByAddress (0x23), no ReadDTC (0x17/0x18) in the application. Access byte: low nibble
= session mask, bit7 = allowed in the boot loop; bits 6/5 go to `kwp_immo_access_check` 0x11FD8E: **bit6 = allowed
only while the immobilizer has not authorised the engine** (`immo_is_authorized` 0x11FED4 = 0), **bit5 = refused only
while authorised and running (FD68.7)**; refused → NRC 0x22. Same code as E2; layout, RID table and the `31 A3`
adaptation reset in `../e2/FIRMWARE.md` §14.1 and §14.4. (high)
**Memory windows are real** (RAM 0x111D0C: 0xE000+0x5D0, 0xE62E+0x150, 0xE780+0x14, 0xE7AC+0x14, 0xE7C0+0x40,
0xEF00+0x100, 0xF686+0x4F4, 0xFD10+0xE8, 0xFDFA+4; flash 0x111D54: 0x108000+0x0E, **0x10805E+0x3F22**, 0x110000+0x0E,
0x1104F0+0x2FB10): DDLI 0xE1 + `21 E1` read any RAM or flash inside them. (high)

### 14.2 ReadDataByLocalIdentifier map
Request `21 <LID>` → `61 <LID> <data>`. Each record `{LID, access, len, ptr}` points at `len` 16-bit source addresses;
the ECU returns **one byte from each**, so a word appears **high byte first** (e.g. `E475 E474` = RPM). Session table
0x111AD8 = {C0, B0, A0, 80} → mask 1/2/4/8: access 0x0F records in every session, 0x08 records only in session 0x80
(`10 80` needs the 5-baud address 0x7A). Full list with every E3 source: `questions/q_kwp_app.md` §4.2.

| LID | Len | Bytes in response order (after `61 <LID>`), E3 sources |
| --- | --- | --- |
| 0x80 | 24 | cal 0x22A2-0x22B7 (ID / part-number field), 2 × 0 (request is handled by the boot table 0x816, which overwrites 5 bytes) |
| 0x81 | 19 | VIN record 0x110110 (only if 0x110123 = 0x5C) |
| 0x82 | 19 | cal 0x2A61, cal 0x2A60, status block 0xE09F-0xE0AF |
| **0xA0** | 7 | FD8D FDDB FD8C FDDA FD8F FDDD FD6C |
| 0xA1 | 20 | FD78 FD79 FD7A FD8E FDDC FD7D FD7E FD7F FD91 FDDF FD82 FD83 FD84 FD90 FDDE FD87 FD88 FD89 FD93 FDE1 |
| **0xA2** | 18 | FD68 FD69 FD6A FD6B FD76 FD8D FDDB **E475 E474** (rpm) **E29D** (MAP) **E29E** (TPS) **E189** (O2 up) **E188** (O2 down) **E254** (coolant) **E255** (IAT) **E2AE** (battery) E3DF E105 |
| **0xA3** | 14 | FD68 FD69 FD6A FD6B FD76 FD8C FDDA FD8F FDDD **E475 E474** **E2AF** (km/h) **E076** (A/C torque) **E2FE** (A/C pressure/2) |
| **0xA4** | 16 | FD6D FD6E FD6F FD6A FD6B FD78 FD79 FD7A FD8E FDDC **E475 E474** E409 **E565 E564** (injector pulse, 4 µs) **E114** (advance cyl k0) |
| 0xA5 | 13 | FD6D FD6E FD6F FD6A FD6B FD7D FD7E FD7F FD91 FDDF E475 E474 E409 |
| **0xA6** | 17 | FD6D FD6E FD6F FD6A FD6B FD82 FD83 FD84 FD90 FDDE E475 E474 E409 E0DE E34D **E189 E188** |
| 0xA7 | 17 | FD6D FD6E FD6F FD6A FD6B FD87 FD88 FD89 FD93 FDE1 E475 E474 E409 E3BD **E3DD E3DC** (idle target rpm) E25B |
| 0xA8 | 8 | FD6A FD6B FD68 FD69 FD6D FD6E FD6F FD74 |
| **0xA9** | 24 | **E475 E474 E2AE E29D E29E E254 E255 E189 E188 E2AF** **E76B** (TPS closed learn) **E7F8** (255−baro) E3DF E144 E7C5 E7C4 E7C7 E7C6 E7C9 E7C8 E7CB E7CA E7CD E7CC |
| **0xAA** | **13** | E475 E474 E409 **E7E0 E7E1** (lambda trims) **E565 E564** **E114** E0DE E34D E39F E39E **F78E** (knock-adaptation weight, new) |
| 0xAB | 10 | E475 E474 E3DD E3DC E3C1 **E7CF** (idle adaptive) E3BD E6F9 E6F7 E6F8 |
| 0xAC | 4 | FD7B FD80 FD85 FD8A |
| 0xAD | 22 | FD70 FD71 FD72 FD73 FD75 FD9F FDF1 FDF3 E4EF E4EE E209 E1F3 E1F0 E1F1 E1F2 E4A9 E1AA E1F5 E451 E453 **E68F E68E** (distance with MIL, km) |
| 0xAE | 12 | cal 0x013B, E0B9, E0BA, cal 0x0140, cal 0x013C, cal 0x013E, E762 E763 E68D E68B E689 E70F |
| 0xAF | 21 | OBD status words: FD99 FDE5 FDE7 FD98 FDE4 FDE6 FD9B FDE9 FDEB FD9A FDE8 FDEA FD9D FDED FDEF FD9C FDEC FDEE FD9E FDF0 FDF2 (faults 0x1E-0x24 = high byte FD9F, in LID 0xAD byte 6) |
| 0xBD | 24 | 8 × 0, E0B3, 0, E63B E63C E63D E6F5 E6F4, 9 × 0 |
| 0xC6 / 0xC7 | 10 / 18 | adaptation / counter words 0xE664-0xE679, 0xE778-0xE77B, 0xE340/0xE341 |
| 0x90-0x93 | 24 | (access 0x08) freeze/snapshot cells, reset counters **E631 E630 E62E E62F** (0x91), fault words (0x92), **FDB9 FDB8** debounced P2 inputs (0x93) |
| **0x94** | 24 | (0x08) **F8CF F8CE** (VSS period), F8CB F8CA F8B5 F8B4, **F9F5 F9F4 F9F3 F9F2** (180° period, u32), **FDCD FDCC** (sync status), F9FF F9FE, 10 × 0 |
| **0x95** / 0x96 | 24 | (0x08) **raw ADC words**, hi,lo: 0x95 = ch15 → ch4 (F997 F996 … F9AD F9AC), 0x96 = ch3 → ch0 + E5C9 E5C8 |
| 0x97 | 24 | (0x08) F8F7.. F88B F88A F943.. (SPI driver status, misc), 8 × 0 |
| 0xE0 / 0xE1 | var | dynamically defined (SID 0x2C); 0xE0 record is immobilizer-gated (access 0x4C) |

Unit-confirmed cells: rpm E475:E474, MAP E29D (§8.2), TPS E29E (/2.55 %), O2 E189/E188 (× 9.77 mV), E254/E255
(0.625·x − 40 °C), battery E2AE (V = 8 + x/32), E2AF km/h, E565:E564 pulse (4 µs), E114 advance, E7E0/E7E1 (128
neutral), E76B TPS raw/4, E68F:E68E km. Named but without a unit: E3DF, E105, E34D, E39F:E39E, E144, E4EF:E4EE,
E5C9:E5C8 (§18 item 11).

### 14.3 OBD-II modes (table 0x111D74)
| Mode | Resp | Handler | Content |
| --- | --- | --- | --- |
| 01 | 41 | 0x123A52 | PIDs 00 (mask cal 0x00D6 = 9E 3E B8 10), 01 (MIL, DTC count, readiness §14A), 03, 04, 05, 06, 07, 0B, 0C, 0D, 0E, 0F, 11, 13, 14, 15, 1C (= 06 EOBD), 20 (mask 80 00 00 00), 21, **30, 31 (answered, not advertised)** |
| 02 | 42 | 0x123D8E | freeze frame (mask cal 0x00E2 = 7E 38 00 00): 02-07, 0B-0D; **NRC 0x12 when no frame stored** |
| 03 | 43 | 0x123F08 | stored DTCs, 3 per frame (multi-frame) |
| 04 | 44 | 0x123F4E | clear DTCs, freeze frame, counters, readiness; **MIL off at once** (0x1247CE) |
| 06 | 46 | 0x123F7E | **TIDs 0x81-0x84** (mask cal 0x00E6 = 0xF0) (§14A) |
| **07** | 47 | **0x124158** | **pending DTCs**, 3 per frame (new) |
| 09 | 49 | 0x12419E | mask cal 0x00E7 = FC 00 00 00 (INFOTYPE 01-06); 02 VIN (0x110110), 04 CALID (cal 0x22B8.. "8200846794" / cal 0x22C2.. "8200915312"), 06 CVN = calibration CRC accumulator 0xFC7E (NRC 0x78 and re-issue while the check runs) |
| 3E / 82 | 7E / C2 | 0x1220E2 / 0x1220BE | tester present / stop |

PID formulas: 0x0C = E468·4; 0x0E = round(0.75·E119) + 82; 0x05/0x0F = 0.625·raw; 0x0B = round(E29D·92/256) + 10 kPa;
0x14/0x15 = raw·125/64 (×0.005 V); 0x04 = 0xE0B4; 0x0D = E2AF; 0x11 = E29E; 0x21 = E68F:E68E; 0x30 = E717;
0x31 = E695:E694. The OBD ISO transmit option cal 0x0139 bit 0 = 0 only gates the copy to the CAN application queue; the
K-line answer does not depend on it (generic scan-tool test: §18 item 12).

### 14.4 Routines and IO control
RIDs (table 0x111C14): 0xA0 4-channel actuator self-test (FDC8.0-3, stoppable), 0xA1 (FD18.8), 0xA2 (FD12.12 → ack
FD70.3), 0xA3 (FD14.0 + adaptation clear 0x138BDE; access 0x4C = only while not authorised, key on, engine stopped; no
flash erase, immobilizer code untouched), 0xA4 (needs cal 0x0060 ≠ 0, FD14.7), 0xA6 (FD12.13). `31 <RID>
[arg]` → `71 <RID> <result>` (1 running/ok, 2 not complete, 0x21 busy). IO control: 42 channels, map 0x111C58,
descriptors 0x1121B0, primitives 0x132BC4/0x132C12/0x132C84/0x132CA2. **These drive actuators — not for a logger.**

### 14.5 DTC list
Two fault engines (high): the **second engine** `dtc2_set_clear_fault` 0x129DAA (60 slots, Renault fault memory, words
0xFD8C../0xFDDA.., KWP LIDs) forwards through prog 0x111100 to the **OBD engine** `dtc_report_fault` 0x134AFC (37 ids
0x00-0x24). OBD live status words **0xFD98/9A/9C/9E** (index table 0x111178, mask table 0x1124D0), **stored page
0xFDE4/E8/EC/F0** (Mode 03), **MIL page 0xFDE6/EA/EE/F2**. Codes from cal **0x2E7A** (`dtc_get_code` 0x1356AA), sent
high byte first. Table values identical to E2; in E3 most ids are confirmed and request the MIL.

| id | Code | Status bit | Meaning | Confirm / MIL (E3) |
| --- | --- | --- | --- | --- |
| 0x00 | P0105 | FD98.13 | MAP sensor | 3 / yes |
| 0x01 | P0120 | FD98.12 | throttle position | 3 / yes |
| 0x02 | P0115 | FD98.11 | coolant temperature | 3 / yes |
| 0x03 | P0110 | FD98.10 | intake air temperature | 3 / yes |
| 0x04 | P0325 | FD98.9 | knock sensor | 2 / yes |
| 0x05 | P0500 | FD98.7 | vehicle speed | 2 / yes |
| 0x06 / 0x07 | P0335 | FD98.6 / .5 | crank sensor (two conditions) | 3 / yes |
| 0x08 | — | FD98.4 | not identified | 0 / no |
| 0x09 | P0600 | FD98.1 | serial link (immobilizer / external module) | 3 / yes |
| 0x0A | P0130 | FD9A.15 | upstream O2 circuit | 3 / yes |
| 0x0B | P0136 | FD9A.14 | downstream O2 circuit / response | 3 / yes |
| 0x0C | — | FD9A.13 | not identified | 0 / no |
| 0x0D-0x10 | P0201-P0204 | FD9A.7-.4 | injector 1-4 circuit | 3 / yes |
| 0x11 / 0x12 | P0351 / P0352 | FD9A.3 / .2 | coil A / coil B primary | 3 / yes |
| 0x13 | P0230 | FD9C.14 | fuel-pump relay circuit | 3 / yes |
| 0x14-0x16 | — | FD9C.13/.7/.6 | not identified | 0 / no |
| 0x17 | P0443 | FD9C.5 | canister-purge valve circuit | 3 / yes |
| 0x18 / 0x19 | P0135 / — | FD9C.4 / .3 | upstream O2 heater circuit / resistance | 3, 0 |
| 0x1A / 0x1B | P0141 / — | FD9C.2 / .1 | downstream O2 heater circuit / resistance | 3, 0 |
| 0x1C | — | FD9C.0 | not identified (MIL bit set, never confirmed) | 0 |
| 0x1D | P0505 | FD9E.7 | idle air control (stepper) | 3 / yes |
| 0x1E | P0130 | FD9E.15 | upstream O2 response / ageing (monitor C) | 3 / yes |
| 0x1F | — | FD9E.14 | monitor E (calibrated off) | 0 / no |
| 0x20 | P0420 | FD9E.13 | catalyst efficiency | 3 / yes |
| 0x21 | — | FD9E.12 | monitor A (calibrated off) | 0 / no |
| 0x22 | P0301 slot → P0300-P0304 | FD9E.10 | misfire, long (emission) window | 3 / yes |
| 0x23 | P0302 slot → P0300-P0304 | FD9E.9 | misfire, short (catalyst-damage) window | 1 / blink |
| 0x24 | — | FD9E.8 | fuel system (`lam_adapt_run`, monitor off) | 0 / no |

Full table with sources, types and pending eligibility: `subsys/obd_monitors.md` §4. The "not identified" slots are
best confirmed by provoking faults (§18 item 13).

### 14.6 Identification
- LID 0x81 / Mode 09 INFOTYPE 02: VIN at 0x110110 (`X7LLSRABH8H137285`).
- LID 0x80: cal 0x22A2-0x22B7 (BCD part number 8200915312); Mode 09 CALID cal 0x22B8-0x22D1; CVN = calibration CRC.
- Boot ID strings (boot LIDs 0x9A-0x9C): software `S110140023A0` (0x3F80), `S120151001AD`, `S120161004A5`,
  `S120161004Z9`, `S120150040A0`, `FOIX`, `877141290`, `07110018061734`; application ID 0x110040 `10086355AA`,
  calibration ID cal 0x004E `10126208AA` (stock file `10144315AA`).

---

## 14A. Euro 3 on-board diagnosis (EOBD)

Detail: **[subsys/obd_monitors.md](subsys/obd_monitors.md)**. E3 turns EOBD on almost entirely by calibration; the
monitor code was already in E2 and is the same, plus new code for pending DTCs, counters, Mode 06/07 and readiness.

| Switch | Cal (E3) | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- | --- |
| Monitor enable mask → FD70 (`dtc_sensor_monitor_task` 0x1330E6) | 0x0140 | **0xA2** | 0x0343 = 0x00 | O2-sensor (bit 7), catalyst (bit 5), misfire (bit 1) run; fuel system (0), A (4), E (6) off | high |
| Fault confirmation (`dtc_debounce_cfg` byte 0) | 0x1843 + 3·id | non-zero for 26 ids | 0x1905.. all 0 | faults confirmed, stored, MIL-requested, pending-listed | high |
| MIL mask | 0x2EC4 | FFEF DFFF DF35 ACFF | C10D 1F03 9F01 087F | 25 coded faults request the MIL | high |
| MIL lamp driver | 0x013B bit 6 | set (0xC6) | clear (0x84) | lamp output FDB6.9 and PID 01 MIL bit driven | high (code), med (lamp identity) |
| Misfire blink / forced MIL | 0x013F bits 6 / 5 | set (0x72) | clear (0x12) | id 0x23 blinks the MIL; MIL forced by FD68.9 | high (code), med |
| Downstream O2 checks, heater, rear trim | 0x15B0-0x15B6, 0x013B bit 1, 0x0132 bit 3 | on | off | P0136 checks live, heater 2 on, rear trim on | high |
| Misfire long-window threshold | 0x2F4A | 85 | 125 | more sensitive emission misfire detection | high (value) |

| Monitor | Run function | Fault id → code | Active | Readiness | Mode 06 |
| --- | --- | --- | --- | --- | --- |
| Catalyst efficiency | `diag_catmon_task` 0x1337B4 (8 ms) | 0x20 → P0420 | yes | FDD2.14 (counter 0xE710) | TID 0x82 |
| Misfire | `diag_mon_d_run` 0x13656A (180°) | 0x22 / 0x23 → P0300-P0304 | yes | FDD4.11 | TID 0x83 |
| Upstream O2 response / ageing (monitor C) | `diag_mon_c_run` 0x136006 | 0x1E → P0130 | yes (needs rear trim active) | FDD4.6 | TID 0x81 |
| Fuel system | `lam_adapt_run` 0x135D16 | 0x24 → none | no (mask bit 0 = 0) | FDD4.5 (not supported) | TID 0x84 |
| Monitors A / E | 0x135994 / 0x13719C | 0x21 / 0x1F → none | no | — | — |
| O2 sensors / heaters (circuit) | `lam_read_sensors` 0x13143A, `fault_react`, 0x13198A | P0130, P0136, P0135, P0141 | yes | components FDD4.0 | — |

- **Fault path**: report (`dtc_report_fault` 0x134AFC) → live bit → pending list (`dtc_pending_add` 0x13573E, Mode 07,
  10 codes) → confirm (`dtc_confirm` 0x13533C: stored page, MIL page, freeze frame 0x13559C) → end-of-cycle pass
  `dtc_monitor` 0x134964 (once per drive cycle at key-off: confirm/heal, pending prune, warm-up counter) → heal after
  37 warm-up cycles (cal 0x18B2). MIL off after 3 fault-free evaluations. (high code, med cycle counts)
- **MIL**: request FD38.15 (`dtc_update_mil` 0x134D40) → `mil_lamp_state_calc` 0x12FEB2 / `mil_lamp_output` 0x12FEFC →
  FD6C.10, FDB6.9; bulb check ≈ 3 s (cal 0x1670 = 24 × 128 ms) with the engine running; blink for id 0x23.
- **Readiness** (PID 01): misfire FDD4.11, components FDD4.0, catalyst FDD2.14, O2 sensor FDD4.6 supported (cal 0x00DE =
  0x05, 0x00DF = 0x21); fuel system not supported. New in E3: readiness completes after repeated fails through
  counters; readiness force counter (cal 0x18B6 = 0) is inert.
- **Counters**: PID 0x21 distance with MIL (E68F:E68E), **PID 0x30 warm-ups since clear (E717)**, **PID 0x31 distance
  since clear (E695:E694)**.
- **Mode 06**: TID 0x81 E762/E763 (O2 switch period / limit), 0x82 E688/E70F (catalyst / limit), 0x83 E6B5:E6B4 (misfire
  count), 0x84 E6AF:E6AE with max/min (fuel system).

---

## 14B. CCP 2.1 slave on CAN2, board variant B (FD56.2)

Detail: `subsys/diag_comm_boot.md` §6-§7, `questions/q_io.md` §6.2, `fn_docs/b14.md`, `fn_docs/b15.md`,
`port/findings_c.md`, `port/findings_d.md`. This is a calibration / measurement interface, not an OBD feature.

| Item | E3 | Conf |
| --- | --- | --- |
| Board variant probe | boot `boot_reset_entry` and `init_hw_variant_probe` 0x118756: RP0H (0xF108) & 6 = 0 → **FD56.2**, ADDRSEL2 = 0x1083 (CS2 RAM over 0x108000-0x10FFFF), write test 0x10FFF0/0x10FFFE (hang on failure) | high |
| Calibration RAM | at init the calibration flash is copied into the CS2 RAM (`calram_copy_flash_to_ram` 0x11CD30, `calram_copy_tail` 0x11CD7A); every calibration read then hits the RAM copy; CCP area 0x10F800-0x10FFEE cleared | high |
| Other FD56.2 effects | output-driver chip select P3.15 instead of P6.2; CAN1 PCIR = 0; calibration-CRC fault 0x36 ignored (`cks_report_callback` 0x12A1C8); CCP DAQ triggers in tasks 15/13/9/1; STORE/RESUME at power-down | high |
| CAN2 | module 0xEE00, `can2_hw_config` 0x11C0E2 (BTR 0x4900, ≈ 500 kbit/s at 16 MHz), ISR `isr_xp1_can2` 0x11D262 (XP1), task FDAA.15 `can2_task` 0x11BDB4, driver 0x11C0D2-0x11C616 | high (code), med (bit rate) |
| Message objects | 1 (0xEE10) RX **0x7E8** = CRO; 2 TX **0x7EA** = CRM/events; 3/4/5 TX **0x7EB/0x7EC/0x7ED** = DAQ (config 0x110902, records 0x110934) | med (ID decode) |
| Start | `ccp_stack_init` 0x11BDA6 and `ccp_net_cmd(0)` 0x11C6AA only when FD56.2; with FD56.2 clear the CAN2 module is never opened | high |
| Protocol | ASAP **CCP 2.1**, station address 0x0001; dispatcher `ccp_cro_process` 0x12007A (jump table 0x111502), task FDAA.14 `ccp_task` 0x120ED2; CONNECT, SET_MTA, DNLOAD(_6), UPLOAD, SHORT_UP, BUILD_CHKSUM (CRC-16/CCITT ≤ 128 B), GET_ACTIVE / SELECT_CAL_PAGE, GET/SET_S_STATUS, GET_SEED/UNLOCK, GET_DAQ_SIZE, SET_DAQ_PTR, WRITE_DAQ, START_STOP(_ALL), EXCHANGE_ID, GET_CCP_VERSION, TEST, DISCONNECT. **No flash programming over CCP** (PROGRAM, CLEAR_MEMORY, MOVE → error 0x36) | high |
| Resources | CAL 0x01, DAQ 0x02; availability 0xB804 = 3 on variant B, 2 (DAQ only) otherwise; GET_SEED/UNLOCK at purpose level only | high |
| Memory access | read table 0x11126A (RAM 0xC000-0xDFFF, 0xE000-0xE7FF, 0xF600-0xFDFF, calibration and program flash); write table 0x11124C (0x10FF32-0x10FF35 and the calibration window, redirected by the page offset 0xC014/0xC016) | high |
| DAQ | 6 lists (CCP numbers 1, 2, 3, 4, 0x1E, 0x1F), ODT counts 10/10/10/10/10/60, 7 bytes per ODT; triggers per TDC (tasks 15/13), 4 ms (task 9), 100 ms (task 1) | high |
| STORE / RESUME | SET_S_STATUS STORE (FD66.7) / RESUME (FD66.8): at power-down `calram_store_at_powerdown` 0x11CDCC checks the three ID strings of the RAM page against the program copies 0x11004C/58/64, erases the calibration flash sector and programs the RAM page (`calram_program_flash` 0x11CF88) or the DAQ setup (`ccp_resume_save` 0x11D0D4, flash 0x10F800..), through boot services 0x20A/0x20E; RESUME flags NV 0xE642/0xE643 | high (code) |

Reading: a development / calibration-RAM board option kept in the production software. A production ECU is expected to
be variant A, where the code is present but CAN2 is never opened (med). E2 had an unrelated dormant RAM-capture feature
(E2 0x13C6A0-0x13C792, cal override lists) that E3 removed (high). Car checks: §18 items 1-2.

---

## 15. Calibration overview and option bytes

278 lookup tables (48 maps, 230 curves) and 1460 scalars are listed in `tables/TABLES.md` (CSV per table, RPM axes in
rpm). Value changes against E2: `port/findings_j.md` §5. Key items (E3 offsets):

| Cal | Value (E3) | E2 cal / value | Meaning |
| --- | --- | --- | --- |
| 0x0199 | map | 0x039C | base spark advance (RPM × load), +6..+26 raw at high load |
| 0x066C / 0x0720 | maps | 0x086F / 0x0923 | VE (fuel) factor E0D7 / alternate |
| 0x0C99 / 0x0C95 | curves | 0x0E9C / 0x0E98 | dwell vs battery / vs RPM |
| 0x1078 | curve | 0x127B | idle target vs coolant (cold points 48..16 rpm lower) |
| 0x14EC | curve | 0x15AE | full-load lambda target (no enrichment below 2450 rpm) |
| 0x0977 | curve | 0x0B7A | full-load detection threshold (never below 2450 rpm, always from 4450 rpm) |
| 0x2C62 / 0x2C60 / 0x2C68 | 6000 / 5500 / 9 rpm | 0x2744 / 0x2742 / 0x274A | rev limit / alternate / release hysteresis (unchanged) |
| 0x014B | 46 | 0x034E | O2 switching threshold |
| 0x014C | 14 | 0x034F | knock lock-out fixed retard (5.25°) |
| 0x0B1C-0x0B1F | 0 | 0x0D1F-0x0D22 | spare bytes (read only with cal 0x014D bits set) |
| 0x0132 | **0x88** | 0x0335 = 0x80 | `fuel_options`: **bit3 downstream O2 trim on**, bit7 after-start curve set |
| 0x0135 | 0xC5 | 0x0338 | ignition/knock options (bit2 ch12 alt-map input on, bit0 knock adapt +3, bit6 per-cyl trim off, bit7 vacuum fuel corr) |
| 0x0136 | 0xB8 | 0x0339 | crank phase-test / overrun options |
| 0x0137 | 0x00 | 0x033A | bit7 gear map FD4A.12 (off); **new bit5 knock adaptation / bit6 cell reset (off)** |
| 0x0138 | 0x00 | 0x033B | bit3 = 0: monitor mask from cal 0x0140 |
| 0x0139 | 0x00 | 0x033C | bit0 OBD transmit copy to the CAN queue (off) |
| 0x013A | 0x02 | 0x033D | monitor-scheduler variant / capture list |
| 0x013B | **0xC6** | 0x033E = 0x84 | bit0 alternate maps (off), **bit1 downstream O2 heater (on)**, bit2 set (use not found), **bit6 MIL lamp driver (on)**, bit7 fan after-run / coolant lamp |
| 0x013C | 0x00 | 0x033F | bit4 P2.9 inverted input, **bit5 set = P8.5 heater driver disabled**, others off |
| 0x013D | 0x02 | 0x0340 | bit1 IAT curve select, bit2 dwell path, bit5 network A/C (off) |
| 0x013E | 0x10 | 0x0341 | bit5 = 1 would disable the immobilizer (0 here), bit6 = CAN vehicle speed (0 → wired VSS) |
| 0x013F | **0x72** | 0x0342 = 0x12 | bit1 A/C pressure sensor used; **new bit5** forced MIL on FD68.9, **new bit6** misfire MIL blink |
| 0x0140 | **0xA2** | 0x0343 = 0x00 | **OBD monitor enable mask** (§14A) |
| 0x014D / 0x0150 | 0 / 0 | 0x0350 / 0x0353 | final-advance per-cylinder offset / fixed-advance override (dead → patch area 0x12B55E) |
| 0x7FF2 | 0xF0 | 0x7FF2 | "programmed" marker (boot → app) |

The 8 non-stock data bytes (cal 0x1A9C-0x1A9F, 0x1BA7-0x1BAA) raise the after-start idle air and idle spark for the
first ~64 time units after start (`tables/TABLES.md` header).

---

## 16. Modification projects

Work that uses this reference but is not part of it lives under `../../projects/`: `logger/` (K-line live-data logger;
reads by LID, so it works on E3 unchanged except LID 0xAA's 13th byte), `dumper_flasher/` (backup and flashing design),
`nitrous/` (E3 timing-retard patch design; patch point and spare calibration in `subsys/ignition.md` §4 and
`port/findings_f.md` §1), `two_step/` (launch limiter built on the dormant FD4A.12 second rev limit, §7.2). Any patch must be rebuilt on the car's own read (§18 item 20) and
must update the program or calibration CRC stamps (§13.4).

---

## 17. Corrections to earlier notes (claims overturned during the E3 work)

E3 statements of the first pass (mechanical port, ported names, port maps, early findings) that the verified work
overturned. Errors found in the E2 documents are in [../e2/ERRATA.md](../e2/ERRATA.md).

| Earlier claim (E3 first pass) | Now | Source |
| --- | --- | --- |
| boot addresses translated by `port_doc.py` (0x19F4 → 0x1933, 0x1E24 → 0x1D6A, 0x115C → 0x0F59 …) | boot addresses do not move; boot code differs in 3 places only | findings_a1 |
| ~100 boot functions "changed" (fn_status) | operand-translation artefact; bytes identical | findings_a1 |
| export functions 0x003F22, 0x110000, 0x110410 are code | data (string "FOIX", header id, RAM-test limit words) | findings_a2 |
| redirect-slot names 0x110214-0x11040C (`isr_vec41_xp1`, `isr_vec43_xp3_unused` …) | shifted by one slot; XP1 slot = CAN2 ISR, XP3 slot = injection prime | findings_a2 |
| 0x11D262 = CCP command handler | CAN2 interrupt service routine; CCP commands are processed by 0x12007A in task FDAA.14 | findings_c |
| OS task FDAA.14 has no activation | activated by `ccp_dto_tx_callback` 0x11CAA4; FD66.3 set by `ccp_cro_rx_callback` 0x11CA40 | findings_c, fixlist 11 |
| tables 0x111224-0x111501 serve unknown new code | CCP tables (memory ranges, CRC-16/CCITT, DAQ, RESUME list) | findings_d, fixlist 13 |
| 0x11CDCC / 0x11EFA0 / FD56.2 purpose unresolved; 0x11EFA0 = `obd_m01_pid13_case` | CCP STORE/RESUME at power-down on board variant B; 0x11EFA0 = `ccp_resume_flags_save` | findings_c/e |
| Mode 09 INFOTYPE 06 (CVN) = boot checksum | calibration CRC accumulator 0xFC7E | fixlist 12 |
| 0x12A1C8 `tps_selftest_debounce` | `cks_report_callback` (CRC report, faults 0x36-0x38) | fixlist 16 |
| `dtc_code_o2_*` (cal 0x2EBE..) = O2 fault codes | misfire codes P0301-P0304 / P0300 | findings_j, fixlist 7 |
| faults 0x22/0x23 = O2 monitors | misfire (`diag_mon_d_run`) | fixlist 9 |
| `ign_altmode_state_calc` / `aux_output_fdb4_9` / `ign_altmode_arm` (FDB6.9 alternative-ignition output) | MIL lamp logic `mil_lamp_*` | fixlist 4 |
| `fuel_warmup_map_sel` 0xF7B6 | saved RPM-axis row index `tbl_saved_rpm_row` | fixlist 3 |
| `adc_ch14_avg4` 0xF9B8 | ch13 key-voltage average `adc_ch13_key_avg4` | fixlist 6 |
| b25 `idle_control`: FD68.7 = closed throttle | FD68.7 = engine running; closed throttle FD68.5 | fixlist 2 |
| b23 `ign_antijerk_idle_corr`: E123/E124 roles | mode 2 → E124 (idle), mode 1 → E123 (anti-jerk) | fixlist 1 |
| `nvm_restore_all` / `nvm_save_all` / `eep_find_newest` / `nvm_powerdown_save` (ported) | `nvm_write_snapshot` / `nvm_read_snapshot` / `eep_find_first_blank` / `nvm_startup_load` | findings_k |
| func_map: `hw_init_os_tick_cc26` = 0x13E93C; `hw_init_cc7_capture` = 0x11CA3A; `os_power_off` = 0x12394C | 0x12FFDE; 0x13E97A; 0x13E99C (0x13E93C = `hw_init_cc27_sampler`, 0x12394C = OBD pager case) | findings_b/i |
| func_map: q12/q15 multiplies = 0x13F496/0x13F4AA | 0x13F4B2 / 0x13F4C6; 0x13F496 is a new routine | findings_e/g/i |
| func_map pairs E2 functions with CCP code (0x11BDA6, 0x11CA3A, 0x11EECC, 0x121030, 0x12114E, 0x11EF3E/0x11EF4C) | the E2 functions are at 0x13E95C, 0x13E97A, 0x13EAC2, …; the E3 addresses are new CCP code | findings_c/d/i |
| `flash_program_copy`, `crank_phase_state_reset`, `pwr_relay_mode_*` at the ported addresses | 0x13EA1E, 0x13EA16, 0x1381EC/0x1381F8/0x138206 | findings_h/i/k |
| `pump_handler_powerdown2` 0x11FF96 | `lam_heater1_drive` (0x11FFB2 = `lam_heater2_drive`); pump hooks are 0x128A62/0x128A6E | findings_d/f/g |
| bit_map `fd66.11 → fdca.0`, E2 FD1A.F → FD16.6, FD1C.0 → FD6E.6 | spurious; FD66.11 removed; byte flags 0xE0D0.6/.5 | findings_b/e |
| findings_a2: OBD-relevant tables "275" | 278 tables (12 new) | findings_j |
| CAN2 BTR "unknown rate" | 0x4900 = same 16 tq as CAN1 with half the prescaler ≈ 500 kbit/s at 16 MHz | q_io §6.2 |
| `ledger.py` byte column axes sized 2 bytes; `gen_docs.py` RPM axes raw ×8 | ledger fixed (fixlist 8); TABLES.md regenerated in rpm (gen_docs.py still needs the `0xe46e` fix) | findings_j §9 |
| "no misfire monitor added in E3" (read as "no misfire monitor") | the misfire monitor code is the E2 code, enabled in E3 by cal 0x0140 bit 1 | findings_e/g |
| access byte bit6 = "needs immobilizer authorisation", bit5 = "+ engine-running condition" (§14.1, q_kwp_app) | bit6 = allowed only while **not** authorised; bit5 = refused only while authorised and running | asm 0x11FD8E (= E2 0x1241C0), E2 ERRATA; car: `27 81` accepted only at ignition-on |
| P2.8 = probably the cabin blower (§9.1, `subsys/sensors_idle_ac.md` §4.3.1); P2.9 = power-steering switch; ch12 unknown | in the car's E2 code, named by DDT2000 and checked on the car: P2.8 power-steering pressure switch, P2.9 heated-windscreen selection, P2.5 reverse switch, ch12 LPG-ECU information; E3 shares the input logic (med for E3) | `../e2/FIRMWARE.md` §9.1, §18 item 17 |
| E3 `sensors_idle_ac` / `ignition`: ch12 input "with hysteresis" | `lib_hysteresis_u16` is called with equal thresholds 0x1CD: a plain 2.25 V comparison | q_io, code 0x12B088 |
| freeze-frame byte 0xE6B8 `ff_throttle` (throttle) and 0xE194 "throttle/load byte" (ported from E2) | 0xE6B8 = engine speed RPM/32, copied from 0xE194 (`eng_rpm_div32`) at 0x11FCBE; renamed `ff_rpm32` | E3 0x11FCB4; E2 ERRATA row "names 0xE644 …" (2026-12-08) |

---

## 18. What genuinely needs a measurement on the car

Everything else is settled from the code. These items need the car, a bench, or a capture. LID/byte references are E3.

1. **Board variant (RP0H strap / FD56.2).** Decides whether calibration RAM, CAN2 and the CCP CAL resource exist. Read
   FD56 over K-line: `2C E1` with a memory item 0xFD56 (length 2, inside the RAM window 0xFD10-0xFDF7), then `21 E1`;
   bit 2 set = variant B. Or open the ECU and check the P0H.1-2 strap resistors and whether a CS2 RAM / second CAN
   transceiver is fitted. Expected: variant A.
2. **CAN2 and CAN1 wiring.** Whether the CAN pins reach the connector, and what CAN1 carries. Scope / CAN sniffer on the
   candidate pins: CAN1 ≈ 250 kbit/s, IDs 0x1AE, 0x201, 0x0FA, 0x77A, 0x633, 0x386, 0x49A, 0x022, 0x102, 0x60E; CAN2
   (variant B only) ≈ 500 kbit/s, CCP CRO 0x7E8 / DTO 0x7EA-0x7ED (a CCP CONNECT to station 0x0001 answers on 0x7EA).
3. **MIL pin (FDB6.9).** Confirm the dash MIL is driven by output-driver bit 9: watch the lamp at key-on/start (≈ 3 s
   bulb check with the engine running), clear codes with Mode 04 (lamp must go off at once), or provoke a confirmed
   fault (unplug the IAT sensor for 3 drive cycles) and compare with `21 A0` byte FD6C. Continuity of the lamp line to the
   driver chip output if needed.
4. **MAP formula check.** The ECU reports kPa = 0.359·raw + 10. Key on, engine off: log `21 A2` byte E29D (or PID 0x0B)
   and compare with a barometer (≈ 100 kPa ↔ raw ≈ 250); then a hand vacuum pump at 2-3 known depressions. Note the
   sensor part number.
5. **Battery formula check.** Compare `21 A2` byte E2AE (V = 8 + x/32) and E59E/2048 with a DMM at idle and with the
   engine off; confirm the 28.2 mV/count ch8 scale.
6. **Spark TDC zero (±1°).** Hold a stable idle, read PID 0x0E / LID 0xA4 byte E114 and compare with a timing light on
   the pulley mark; resolves −23 vs −24 (raw 61.3 vs 63 = TDC).
7. **Crank gap → TDC angle.** Cyl 1 at TDC on the mark; check the missing-tooth gap sits ≈ 90° before (tooth-15
   hypothesis) and which cylinder pair "tooth 15" is.
8. **VSS pulses/km.** Drive at a steady GPS speed and compare with E2AF (`21 A3`); expected ≈ 5295 pulses/km (dividend
   cal 0x348A).
9. **A/C pressure V→bar.** Manifold gauge on the service port; log E2FE (`21 A3`) or the pin-18 voltage at 2-3
   pressures. Only needed if pin 18 is reused or for A/C diagnosis.
10. **Connector-pin continuity.** Multimeter, ECU unplugged: pin 18 ↔ AN10 (P5.10), K-line ↔ P3.10/11, crank ↔ P2.15, O2
    signals ↔ AN7 (front) and AN5 (rear), heaters ↔ P8.0 / P8.5, coils ↔ P2.1/P2.2, injectors ↔ P2.11-14, the MIL line,
    any CAN pins, and the pins of **P2.4, P2.5, P2.7, P2.8, P7.3 and ch12** (candidate spare inputs/outputs). Also tells
    which physical O2 sensor is front/rear.
11. **Units of the named live cells without a unit** (E3DF, E105, E34D, E39F:E39E, E144, E4EF:E4EE, E5C9:E5C8, F78E):
    log LIDs 0xA2/0xA6/0xA9/0xAA/0xAD through warm-up, idle, cruise and a full-load pull and correlate.
12. **Does a generic OBD-II tool get answers?** Mode 01 PID 00, Mode 03/07/09 with an ELM327-type tool on ISO 14230-4
    (5-baud 0x33). Expected yes; the KWP path answers regardless.
13. **"No code" DTC slots and monitor thresholds** (ids 0x08, 0x0C, 0x14-0x16, 0x1C): unplug one sensor at a time, read
    LID 0xAF / 0xAD, Mode 07 and Mode 03.
14. **Fault confirmation timing.** Provoke one fault and watch Mode 07 then Mode 03 over drive cycles (1-3 cycles or
    1-3 reports?); check that PID 0x30 (E717) increments once per warm drive (`dtc_monitor` once per cycle).
15. **Euro 3 functions working.** Warm closed loop above 1056 rpm: FD6A.5 set and E424 non-zero (rear trim); heater 2
    request FD6E.4 toggles after the delay; catalyst result E70F / Mode 06 TID 0x82 non-zero after a completed test;
    PID 01 byte D readiness polarity after a clear and after a full drive cycle.
16. **Ignition-off threshold.** raw 0x8E on ch13 ≈ 4.0 V if ch13 shares ch8's divider; confirm with a variable supply
    on the bench.
17. **P2.8 = cabin blower?** Warm idle, logger on LID 0xA3: switch the blower off ↔ speed 1-4; FD68.3 must follow
    (and give the polarity), and idle should bump briefly at switch-on. **Resolved for the car (E2 code):** P2.8 is
    the power-steering pressure switch (DDT2000 name + car logs, `../e2/FIRMWARE.md` §18 item 17); the same input
    logic in E3 makes the blower reading unlikely here too.
    **CC22 serial device / P7.3 load / ch12, P2.4, P2.5 signals.** Scope the candidate outputs and inputs during
    key-on (only matters for full output-stage documentation).
18. **Knock chip part number and frequency per code.** Read the chip marking on the board (bench).
19. **Front/rear O2 heater and sensor identity** (part of item 10) and heater resistance limits cal 0x2E0C-0x2E12.
20. **The car's own image.** Full 256 KB read of the owner's ECU (`projects/dumper_flasher/`): confirm it is
    S110140023A, compare the calibration with this image and with stock 8201010375 (27-byte list in the header of `tables/TABLES.md`), and
    use that read as the base of any modification.

---

## 19. Byte ledger

`python3 -I re/tools/ledger.py --ver e3` → **0 unexplained bytes in 0 runs** over the whole 256 KB (re-run for this
write-up). Per-region breakdown (`ledger/summary.md`): boot 82 % code, 13 % erased, the rest tables, descriptors,
pointers and ID strings; NVM 21 % snapshot records, 78 % erased; calibration 27 % tables, 5 % scalars, 63 % erased, the
rest axes, data bodies, descriptors, IDs and stamps; program 91 % code, 5.5 % erased, the rest pointer/descriptor/data
tables, headers and stamps. Explanations: `ledger/explained_e3_*.tsv` (verified per scope), `explained_port_*.tsv`
(E2 explanations ported by byte pattern), `explained_axis_steps.tsv`.

---

## 20. Tooling and how to continue

- **Ghidra 12.2** project **`~/tools/ghidra-projects/logan_ems3132`** (C166, keyhana module; Linux install
  `~/tools/ghidra_12.2_PUBLIC`, JDK `~/tools/jdk-25.0.5.1+2`), programs **`E2.bin`** and **`E3.bin`**. Scripts in
  `re/tools/ghidra/`:
  - `run.sh <program> <script> [args]` (Linux, read-only headless; `--rw` to save, `--import <image> <program>` for a
    new image: SetupEMS3132 → auto-analysis → SeedFunctions → RecoverCode ×2; paths via `GHIDRA_HOME` /
    `GHIDRA_PROJECTS`); `run.ps1` is the Windows counterpart (edit its three path variables on a new machine).
  - `ApplyNames.java merged.tsv` (needs `--rw`), `ExportAll.java <dir>`, `TableRefs`, `CalRefs`, `Decomp`, `Disasm`,
    `WhoWrites`, `RefDump`, `ShowAround`, `FlashStats`, `ExportCoverage`.
  - **`FixCode.java <tsv>`** (needs `--rw`): repairs the listing from hand-verified facts — `code <start> <end>` (bytes
    Ghidra left undefined: disassemble and re-fit the function bodies) and `nofunc <addr>` (a "function" that is data:
    remove it). Several E3 export gaps (function heads missing at 0x12A65A, 0x12B6AA, 0x1302E4, 0x13E956.., and the
    data "functions" 0x003F22/0x110000/0x110410) are listed in the findings files and are candidates for it.
- **Exports are done**: `re/e3/export_named/` (C and disassembly per 16 KB block, functions.tsv, callgraph.tsv,
  memrefs.tsv); `re/e2/export_named/` for E2. Nothing below needs Ghidra unless names change.
- **Every Python tool takes `--ver e2|e3` (default e3)** through `re/tools/ver.py`; run from the project root with
  `python3 -I`:
  - `q.py fn|xref|callers|callees|grep|cal|flash|tree …` — query helper.
  - `ledger.py` — byte ledger.
  - `merge_names.py` → `names/merged.tsv` (priority: conf `final` in `zz_resolved.json`, then verified `e3_*.json`, then
    ported names); `gen_names_md.py` → `NAMES.md`; `check_refs.py` (no output = clean).
- **Renaming**: edit `re/e3/names/e3_<area>.json` (or `zz_resolved.json`) → `merge_names.py --ver e3` →
  `gen_names_md.py --ver e3` → `run.sh --rw <program> ApplyNames.java re/e3/names/merged.tsv` → `run.sh <program>
  ExportAll.java re/e3/export_named` (program = the E3 image) → regenerate tables (`re/tools/tables/`; `gen_docs.py`
  needs the E3 RPM input `0xe46e` added, `port/findings_j.md` §9).

---

## 21. E2 → E3 port tooling and modification tooling

| Tool | Use |
| --- | --- |
| `re/tools/port_match.py` | matches the functions of two Ghidra exports (hash L0/L1/L2, call sequence, neighbour, gap, similarity) and writes `re/e3/port/func_map.tsv`, `insn_map.tsv`, `addr_map.tsv`, `bit_map.tsv`, `fn_status.tsv`, `unmatched_*.tsv` |
| `re/tools/port_addr.py code|ram|cal|d16|file <e2addr…>` | E2 → E3 address translation through those maps |
| `re/tools/fdiff.py <e3_addr> [--all]` | diff of an E3 function against its E2 counterpart with E2 operands translated, so only real changes remain (immediates such as 0x7FFF / 0x6393 can show as false differences) |
| `re/tools/port_names.py <match_dir> <src_names> <dst_names>` | ports name files to E3 (`re/e3/names/*.json`, fields `e2`, `port`) |
| `re/tools/port_doc.py <e2 doc> <e3 doc>` | mechanical address translation of a document (flags every address it cannot translate); used for the drafts, all since rewritten |
| `re/tools/port_ledger.py` | ports the E2 ledger explanations by byte pattern (`ledger/explained_port_*.tsv`, unplaced ones in `port/ledger_not_ported.tsv`) |

Known map errors are listed in §17 and in the findings files; verified names (`e3_*.json`, `zz_resolved.json`) override
the ported ones. Modification tooling lives in `../../projects/`: the live-data logger (`logger/`, design + script) and
the reader/flasher design (`dumper_flasher/`). Nothing has been flashed from this work.
