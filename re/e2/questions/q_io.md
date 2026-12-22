# q_io — Resolving the remaining I/O identity questions

Firmware: Siemens/Continental **EMS3132**, Dacia Logan 1.6 8V (K7M), S110140011A ("E2").
Infineon C167, 16 MHz. Static analysis only; nothing checked on the car.
Confidence: **high** = read directly from code; **med** = consistent multi-point reading; **low** = reasoned guess.
Cal offset = flash address − 0x108000. "prog 0xNNNN" = program flash 0x110000 + (NNNN − 0x4000). RAM addresses as 0xXXXX.

All claims below are **code evidence** unless the explicit "External sources" section (§8) says otherwise.

---

## 1. Upstream vs downstream O2 sensor — RESOLVED

**Result (high): the upstream / pre-cat / closed-loop control O2 sensor is ADC channel 7 = RAM 0xF98A
(descriptor 0x5E4A). The downstream / post-cat / catalyst-monitor sensor is ADC channel 5 = RAM 0xF98E
(descriptor 0x5E5C).**

This **confirms the fuel analysis and refutes the sensors_idle_ac.md labelling** (which had ch5=upstream,
ch7=downstream). The merged names for 0xF98A ("second O2") and 0xF98E ("upstream O2") are therefore wrong and
are corrected in `q_io.json`.

### Evidence (all in `lam_read_sensors` 0x13105C, callees `lam_controller` 0x1302E4)
1. **Data flow** (0x13105C):
   - `0xF98A` (ch7) → `adc_convert_desc(0x5E4A,…)` → **0xE40E** → copied to 0xE404 → high byte → **0xE15E = lam_o2_up**
     (write at 0x1312C4). Also 0xE40E high byte → **0xE15F** (range/diag).
   - `0xF98E` (ch5) → `adc_convert_desc(0x5E5C,…)` → 0xE408 → high byte → **0xE15D = lam_o2_down** (write at 0x1310EA).
     (When option cal 0x340.0 = 1, ch5 uses alt descriptor 0x5E6E and is a ground/offset reference; here 0x340 = 0x02 so bit0 = 0.)
2. **Closed-loop switching uses lam_o2_up (ch7)**: at the tail of 0x13105C, `lam_o2_up` is compared against
   **lam_o2_threshold = cal 0x34E (46)** to set the rich/lean bits FD30.14/.15 (and FD32.13 for the dwell_opts path).
   The switching threshold driving the integrator is the definition of the regulating (upstream) sensor.
3. **The integrator (lam_controller 0x1302E4) regulates on that flag**: `lam_integrate`/`lam_on_switch` are driven
   by the FD30 switch bits derived from lam_o2_up (ch7). lam_o2_down (ch5) is read in 0x1302E4 **only inside the
   FD30.12 "forced excursion / catalyst test" branch**, compared against cal **0x15FE/0x15FF** and **0x1600/0x1601**
   (reads at 0x1303A4..0x1303F4) — i.e. ch5 is the cat-monitor / 2nd-sensor-test input, not the regulating input.
4. **Diagnostics**: ch7 path raises **DTC 0x10** (`FUN_12a1a4(…,0x10,…)` at end of 0x13105C), ch5 path raises
   **DTC 0x11** and (alt desc) **DTC 0x14**. Both are "O2 sensor" codes, one per sensor.

### Heater outputs (`lam_heater_control` 0x1315AC) — supporting, med
Two heater channels exist. Heater resistance is computed from the ADC heater-feedback channels ratioed against
battery voltage (see §3): heater 1 from ch0 (0xF90A) vs battery (0xF908) → 0xE414/0xE416; heater 2 from ch1 (0xF90C).
Heater 1 is the unconditional channel; heater 2 is gated by option cal 0x33E.1. Consistent with ch7 being the
primary (upstream) sensor served by heater 1 and ch5 the optional second (downstream) sensor served by heater 2,
but the heater code does not itself name upstream/downstream, so this is corroboration only (med).

---

## 2. ADC channels 0, 1, 3, 12 — RESOLVED (addressing: ch n at 0xF998 − 2n)

| Ch | RAM (scan) | Snapshot | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| **0** | 0xF998 | 0xF90A | **O2-heater feedback 1** (heater current/voltage sense). Converted with desc 0x5E88 → 0xE414, ratioed with battery (0xF908, desc 0x5EB4 → 0xE416) → **heater resistance 0xE420/lam_heater_res**; DTC 0x29 | read in CC26 ISR 0x11614C @0x11635E → snap 0xF90A; consumed by `lam_heater_control` 0x1315AC @0x1315C0 | med |
| **1** | 0xF996 | 0xF90C | **O2-heater feedback 2** (second heater); same ratio path; DTC 0x2B | CC26 @0x11636A → snap 0xF90C; `lam_heater_control` @0x13186A | med |
| **3** | 0xF992 | — | **Ignition coil primary/flyback feedback**, sampled around the P2.1/P2.2 coil edges → 0xF954/0xF956/0xF958 | only reader is `isr_trap7f_ign_coil_diag` 0x115B18 @0x115B2C | med |
| **12** | 0xF980 | — | **Option-gated thresholded analog input = information from an LPG ECU (DDT2000 name of FD6C.0; not connected on the car)** (2.25 V hysteresis via `FUN_117FA0`, threshold 0x1CD). Measures an on/off state plus on/off durations (0xE0F7..0xE0FA, FD26.9, FD62.3); when active it selects an alternate spark map (sets FD26.6 → map 0x0504/0x05B8). Active because ign_knk_opts (cal 0x338) bit2 = 1 here (0x338 = 0xC5). Physical signal unknown (candidate: octane/fuel-grade or gearbox/clutch switch) | `ign_altmap_input_eval` 0x12B43E @0x12B476/0x12B60E | low (signal) / high (behaviour) |

Note: the decompiler comment in 0x12B43E still says "ch0"; that is stale (pre-dates the 0xF998 − 2n addressing
fix). The variable it reads is 0xF980 = ch12.

---

## 3. Output-driver image 0xFDB4, all bits, and the SSC transfer — RESOLVED

**Mechanism (high).** 0xFDB4 (`out_driver_image`) is a 16-bit shadow of a serial smart-driver chip. `hw_spi_out_build`
0x116F48 splits it into four tagged nibbles and queues a 5-byte SSC frame:
```
0xF740 = (image     & 0x0F) | 0x20     ; bits 0-3,  register tag 0x2
0xF741 = (image>>4  & 0x0F) | 0x30     ; bits 4-7,  tag 0x3
0xF742 = (image>>8  & 0x0F) | 0x40     ; bits 8-11, tag 0x4
0xF743 = (image>>12 & 0x0F) | 0x50     ; bits 12-15,tag 0x5
0xF744 = 0xBF (command/trailer)        ; 0xF74D = 5 (length)
```
It is clocked out over SSC (FDAE SSC-enable, SSCTIC transmit interrupt, ISRs 0x115FA4/0x115FE2/0x115FFE). Chip
selects are P6.2/P6.3/P6.5 (§6). Init `hw_init_ports` 0x117FE6 sets `out_driver_image = 0x800` (main relay on).

**Bit map (only bits 8-14 are ever written; bits 0-7 and 15 are always 0 — confirmed by enumerating every writer
of `out_driver_image`).**

| Bit | mask | Logical req | Function | Meaning | Conf |
| --- | --- | --- | --- | --- | --- |
| 8 | 0x100 | FD70.9 | 0x126372 | coolant over-temperature warning lamp | med |
| **9** | **0x200** | **FD70.10** | **`aux_output_fdb4_9` 0x12FE4A** | **optional on/off aux output; gated by cal 0x33E bit6. Here 0x33E = 0x84, so bit6 = 0 → the output is forced OFF/unused in this calibration.** When enabled it is active engine-running (FD6C.7) and RPM < cal 0x28EA, with a steady or 3-cycle-toggled mode (FD3E.8/.9, counter 0xE168). **Not the O2 heater** (heaters are driven on the FD72 path, §1). Purpose uncertain — candidate secondary lamp/relay. **Car calibration: cal 0x33E = 0xC6, bit6 = 1, so the output is driven on the car**; ERRATA identifies it as most likely the MIL | low (purpose) / high (car enables it) |
| 10 | 0x400 | FD72.10 | 0x120D6A | A/C compressor clutch relay | high |
| 11 | 0x800 | FD70.15 | 0x128E2E | main relay / power latch (on at init, off at shutdown) | med |
| 12 | 0x1000 | FD70.14 | 0x128E12 | fuel pump relay | high |
| 13 | 0x2000 | FD70.13 | 0x126330 | cooling fan low speed | high |
| 14 | 0x4000 | FD70.12 | 0x126330 | cooling fan high speed | high |
| 0-7,15 | — | — | — | unused (transmitted as 0) | high |

Actuator-test overrides (FD36/FD38) and diagnostic shadows (FD5E/FD60) also write bits 8-14 via 0x1328DA /
0x132968 / 0x1329F6 / 0x132A78 and the diag path 0x116EC8/0x118B0C. No new output bits.

**So FDB4.9 is a real but disabled output in this calibration; the earlier "maybe O2 heater" guess is withdrawn.**

---

## 4. Complete port-pin usage table

Directions come from the init (`hw_init_ports` 0x117FE6: DP3/DP4/DP6/DP7/DP8; boot 0x19F4 for DPP/CAN; CAPCOM
mode registers for P2). "in"/"out" = data direction; CC = CAPCOM channel on that pin.

### P2 (CAPCOM1/2 pins + debounced GPIO inputs)
Debounce reader `io_debounce_p2_inputs` 0x117F58: samples P2 twice 10 T1-ticks apart, keeps mask **0x3A8**
(bits 3,5,7,8,9), **bits 7 and 8 inverted** (XOR 0x180), result in **0xFDB6**.

| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P2.0 | CC0 | out | knock measurement-window strobe to knock chip | CC0 ISR 0x1164EC | high |
| P2.1 | CC1 | out | ignition coil A (cyl 1+4) | FIRMWARE §1 / CC1 | high |
| P2.2 | CC2 | out | ignition coil B (cyl 2+3) | CC2 | high |
| P2.3 | — | in | **A/C request switch** → FDB6.3 → FD12.9 | 0x117F58; `ac_request` 0x120290 @0x12049A | high |
| P2.4 | CC4 | ? | unresolved (CC4 ISR 0x116C6A present) | — | low |
| P2.5 | — | in | **reverse-gear switch → FDB6.5 → FD6C.1** (DDT2000), only reader: the FD50.0 "torque-limited low-speed mode" (§11). **Not wired on the car** (§11) | 0x117F58; `vss_pulse_monitor` 0x13B95C @0x13BA1C | high (path), med (not wired) |
| P2.6 | CC6 | in | **vehicle-speed (VSS) pulse input** | ISR 0x11686A | med |
| P2.7 | — | in | debounced (inverted) → FDB6.7, **no consumer found** → spare/reserved | 0x117F58; no reader of FDB6.7 in image | med |
| P2.8 | — | in | **power-steering pressure switch** (inverted) → FDB6.8 → FD6C.3 (idle load input, inhibits warm idle adaptation). Named by the ECU's DDT2000 definition; connected on the car (FD7A.3); FIRMWARE §18 item 17 | 0x117F58; 0x13749E @0x13749E `bmov FD6C.3,FDB6.8` | high |
| P2.9 | — | in | **heated-windscreen selection** → FDB6.9 → FD6C.2, and inverted → FD6C.8 (DDT: brake switch, normally closed). The idle code adds a load floor for it. Not connected on the car (FD7A.6/.2 = 0) | 0x13C668 @0x13C668 `bmov FD6C.2,FDB6.9`; 0x13D9EC `bmovn FD6C.8,FDB6.9` | high (names) |
| P2.10 | CC27 | in | **immobilizer line** (frame sampled by CC27 ISR) | FIRMWARE §1 | high |
| P2.11 | CC11 | out | injector | FIRMWARE §1 | high |
| P2.12 | CC12 | out | injector | FIRMWARE §1 | high |
| P2.13 | CC13 | out | injector | FIRMWARE §1 | high |
| P2.14 | CC14 | out | injector | FIRMWARE §1 | high |
| P2.15 | CC15 | in | **crank 60-2 sensor** (also clocks T0/T7 tooth counters) | FIRMWARE §1 | high |

### P3 (bus / serial control)
| Pin | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- |
| P3.8 (MRST), P3.9 (MTSR), P3.13 (SCLK) | SSC | **SPI to knock chip, output driver and idle-stepper driver** | DP3 init; SSC ISRs 0x115FA4.. | high |
| P3.10 (TxD0), P3.11 (RxD0) | ASC0 | **K-line serial (KWP2000 diagnostics / boot loader)** | boot 0x1E0C samples P3.7/RxD, app ASC0 | high |
| P3.12 (BHE/WRH) | out | set by init (external-bus control) | DP3 |= 0x1000 | low |
| P3.15 (CLKOUT/FOUT) | out | set by init | DP3 |= 0x8000 | low |
| P3.7 | in | sampled by boot loader for K-line key-byte detection | boot 0x1E0C | low |

### P5 (analog input port)
Pure analog input port: **P5.0..P5.15 = AN0..AN15**, feeding ADC channels 0..15 (no digital reads of P5 anywhere
in the image). Channel→signal map is the ADC table (§1, §2, and sensors_idle_ac.md §1.3). High that P5 is the ADC
port; individual pin↔channel is med (depends on the physical AN assignment, see §8). A/C-pressure code names AN10
as pin 18 (med).

### P6 (SSC chip-selects + main relay)
Init `DP6 |= 0x6C` → P6.2, P6.3, P6.5, P6.6 outputs.
| Pin | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- |
| P6.2 | out | SSC chip-select (output-driver chip) | 0x11602E/0x116062 toggle P6.2 around SSC frames | med |
| P6.3 | out | SSC chip-select (knock chip) | 0x1160AE ("CS P6.3, knock chip") | high |
| P6.5 | out | SSC chip-select (idle-stepper driver) | SSC driver chain; DP6 bit5 | med |
| P6.6 | out | **main-relay hold / power latch** (held in boot loop 0x323E; released by power-off 0x13DD62) | 0x323E sets P6.6 | med |

### P7
Init `DP7 |= 0x08` → P7.3 output (plus CAPCOM pins P7.4..).
| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P7.0-P7.2 | — | out? | PWM-module outputs (PWMCON0 used 0x11030C/0x1178D0); possible canister-purge PWM | PWM ISR 0x1178D0 | low |
| P7.3 | — | out | digital output driven via the output-request framework (same override pattern as FDB4 bits); specific load unconfirmed | writers in prog 0x114xxx (114000.c), DP7 bit3 | low |
| **P7.4** | **CC28** | **out** | **instrument-cluster signal** — see §5 | ISR 0x1163BC | med |

### P8
Init `DP8 = …|0xA1` → P8.0, P8.5, P8.7 outputs; `P8 = …|0x21`.
| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P8.0 | — | out | digital output via output-request framework; load unconfirmed | 0x117650 | low |
| P8.1 | CC17 | in | **camshaft / phase input** (present, largely unused; phase taken from stored stop position) | 0x113EC6, 0x1136E8 | med |
| P8.5 | — | out | digital output via output-request framework; load unconfirmed | 0x1175A6, 0x117620 | low |
| P8.7 | 70 (tach, high: car 2026-12-21) | out | tachometer: set at each TDC (tooth 15/45/75/105), cleared 66° later (`subsys/crank_isr.md` §8) | 0x113872, 0x113AD0, 0x113E64 | high |

---

## 5. Output P7.4 / CC28 — instrument-cluster output (med)

`isr_cc28_dash_output` 0x1163BC drives P7.4 off T8/CC28, in one of two modes selected by FD6A bits:
- **FD6A.11 set → pulse train.** P7.4 toggles once per queued pulse; the pulse count 0xF6FC is produced by
  `FUN_12B24A` 0x12B24A as `accumulator(0xE36A/0xE36C) / out_fuel_pulse_div` — i.e. a **fuel-consumption / econometer
  pulse output** (the classic instrument-cluster "consumption" wire). CC28 reload = T8 + 0xFA (≈1 ms base).
- **else (FD6A.13 path) → PWM**, 1000 ms period, duty from 0xE378/0xE37A (set by `FUN_12B6B2` 0x12B6B2), gated by FD26.8.

So P7.4 is a cluster output; the dominant mode here is a fuel-consumption pulse train. It is **not** the tachometer
(the rev counter is driven from the coil outputs). Med that it is a cluster output; low on the exact cluster signal.

---

## 6. CAN controller at 0xEF00 — POPULATED and USED (high that it is configured)

The on-chip C167 CAN module (register base 0xEF00) is initialised and its interrupt enabled:

- **`can_init` 0x11A422** writes the control/config registers:
  `CR 0xEF00 = 0x74B`, `BTR 0xEF04 = 0x2B01`, `GMS 0xEF06 = 0xFFFF`, `UGML 0xEF08 = 0xFFFF`,
  `LGML 0xEF0A = 0xFFFF`, `UMLM 0xEF0C = 0x00E0`, `LMLM 0xEF0E = 0x0000`.
  BTR 0x2B01 → BRP=1, TSEG1=11, TSEG2=2, SJW=0 (≈16 tq/bit → **~250 kbit/s at 16 MHz**, med).
- Interrupt enabled via **XP0IC 0xF186 = 0x07 + set .6** (CAN shares the XP0 node); handler path XP0 0x1177FC.
- **`can_init` is reached from task bit 2** (the "CAN/XP0 event" task 0x11A12A → `FUN_11A832` → 0x11A414 → `can_init`),
  so CAN is live, not dead code.
- **10 of the 15 message objects are configured** (enable mask 0x639F → objects **1,2,3,4,5,8,9,10,14,15**), at
  register bases 0xEF10, 0xEF20, 0xEF30, 0xEF40, 0xEF50, 0xEF80, 0xEF90, 0xEFA0, 0xEFE0, 0xEFF0.
  Descriptor pointer table at prog **0x110848** (word per object) → 6-byte descriptors at prog **0x11076E**
  `{ptr→ID (cal), msg-object register base, ptr→dir/DLC (prog)}`.

### Configured identifiers (med)
Each descriptor's ID pointer lands in calibration (0x2F96, step 4 bytes). The stored 11-bit identifiers are:

| Object | Reg base | Cal addr of ID | ID (hex) | ID (dec) | Note |
| --- | --- | --- | --- | --- | --- |
| 1 | 0xEF10 | 0x2F96 | 0x1AE | 430 | |
| 2 | 0xEF20 | 0x2F9A | 0x201 | 513 | |
| 3 | 0xEF30 | 0x2F9E | 0x0FA | 250 | |
| 4 | 0xEF40 | 0x2FA2 | 0x77A | 1914 | **vehicle-speed RX** (`vss_network_msg` 0x11B618 → 0xF7A2); active only if cal 0x341.6 = 1 — here 0x341.6 = 0, so wired VSS (P2.6) is used instead |
| 5 | 0xEF50 | 0x2FA6 | 0x633 | 1587 | |
| 8 | 0xEF80 | 0x2FAA | 0x386 | 902 | |
| 9 | 0xEF90 | 0x2FAE | 0x49A | 1178 | |
| 10 | 0xEFA0 | 0x2FB2 | 0x022 | 34 | |
| 14 | 0xEFE0 | 0x2FB6 | 0x102 | 258 | |
| 15 | 0xEFF0 | 0x2FBA | 0x60E | 1550 | |

The IDs are stored as 32-bit fields (high word 0) and re-packed into the arbitration registers by `can_init`
(standard/extended chosen by the 0x8000 flag in the descriptor). TX vs RX per object is set from the prog
dir/DLC byte (MSGCFG 0x55A5 vs 0x5599) — not individually decoded here except object 4 (RX speed). Message
routing uses the transport framework `FUN_11A1EC`/`FUN_11A832`; a full service/ID-semantics map overlaps the
diagnostics-over-CAN area and was not pursued (confidence on numeric IDs: med — they are the stored values; their
bit-justification and the external meaning of each ID are not externally verified).

**Whether CAN is physically wired on this base-Logan variant is a separate question** (K-line is the primary
diagnostic link here; see §8) and needs a car-side check.

---

## 7. Summary of corrections to the subsystem docs
1. **sensors_idle_ac.md §1.3**: ch5 (0xF98E) and ch7 (0xF98A) O2 labels are swapped. Correct: **ch7 = upstream /
   control, ch5 = downstream / cat-monitor**. (fuel.md §5 was right.)
2. **sensors_idle_ac.md §4.1 / FIRMWARE §1**: FDB4.9 is **not** an O2 heater; it is an optional aux output
   (0x12FE4A), **disabled** here (cal 0x33E.6 = 0); enabled in the car's calibration (0xC6).
3. The remaining open-question items in FIRMWARE §10 / sensors §5 for ch0/ch1/ch3/ch12, FDB4.9, P2.5/P2.8, P7.4 and
   CAN are addressed above.

---

## 8. External sources (clearly separated from code evidence)
Web search did **not** yield a reliable pin-by-pin map of the EMS3132 90-pin connector to specific MCU pins, so no
connector-pin↔MCU-signal table is asserted — doing so would be guesswork.

Established from public sources:
- The Siemens/Continental EMS3132 ("Sirius EMS 31.32") uses a **single 90-pin connector**; the engine-side ECU for
  the K7M/K4M Renault-Dacia family. (Multiple listings; Lada Largus EMS 31.32 description.)
- Diagnostic link is **K-line** (consistent with the code's ASC0/P3.10-11 KWP2000 path and the absence of a required
  CAN diagnostic link). One Lada Largus source gives a diagnostic block with K-line, grounds and switched +12 V.
- EMS3132 immobilizer and its tool-based deactivation are widely documented (consistent with the P2.10/CC27 immo
  input here; not reproduced — boundary rule).

These agree with the code at the functional level (K-line diagnostics, 90-pin single connector, immobilizer) but do
**not** pin down the physical connector position of individual MCU signals. The internal "pin 18 = A/C pressure =
AN10" claim comes from the A/C-pressure code only, not an external document.

Sources:
- [Renault EMS wiring (Scribd)](https://www.scribd.com/document/445845833/Renault-EMS)
- [EMS 31.32 ESUD description, Lada Largus (ladaman.ru)](https://www.ladaman.ru/en/Largus/1/power/ignition/elektronnaya-sistema-upravleniya-dvigatelem-esud)
- [Renault Logan EMS3132 ECM repair notes (OBDII365)](https://blog.obdii365.com/2024/08/14/how-to-repair-renault-logan-ems3132-ecm/)

---

## 9. Is the question fully answered?
**Mostly yes, from code.** Resolved with high/med confidence: O2 upstream=ch7 / downstream=ch5; ADC ch0/ch1 = O2
heater feedback, ch3 = coil feedback, ch12 = option-gated threshold input (alt spark map); all 0xFDB4 bits and the
SSC transfer; the full port-pin table (P2/P3/P5/P6/P7/P8 directions and functions); P7.4 = cluster/consumption
output; CAN populated, configured and used with its register setup, 10 objects and their stored identifiers.

Residual (low-confidence, code-only): the **physical signal** behind ch12, P2.4/CC4, P2.5, P2.7, P2.8; the loads on
P7.3/P8.0/P8.5/P8.7; TX/RX direction and external meaning of CAN objects 1,2,3,5,8,9,10,14,15.

## 10. Needs a measurement on the car
- **Connector-pin ↔ MCU-pin continuity** for every signal (e.g. pin 18 ↔ AN10/P5.10; crank ↔ P2.15; the two O2
  wires ↔ AN7 and AN5; coils ↔ P2.1/P2.2; injectors ↔ P2.11-14). The code gives the MCU-side role; the harness
  identity needs a multimeter.
- **Which physical O2 sensor (front/rear) is on AN7 vs AN5** — code proves control-vs-monitor, continuity proves
  front-vs-rear.
- **Whether the CAN bus (0xEF00) is physically connected** on this Logan variant and what each configured ID means
  on the vehicle network.
- The **physical identity of the ch12 2.25 V input** and of the P2.4/CC4, P2.5, P2.7, P2.8 switch inputs.
- **Engineering units** (MAP kPa/V, A/C pressure bar/V) and the absolute ignition TDC offset (timing light).

## 11. P2.5 and the FD50.0 mode (2026-12-06; the car runs this E2 code)

**Code (high).** P2.5 is debounced (0x117F58) into FDB6.5 and copied to FD6C.1 at 0x13BA1C; that is its only use.
`vss_pulse_monitor` 0x13B95C sets FD50.0 when option cal 0x033A bit 7 = 1 and FD6C.1 = 1 and (N/V ratio E282 > cal
0x22ED = 128, i.e. stopped or a low gear, or VSS fault FD90.7); it clears it when FD6C.1 = 0 or E282 ≤ cal 0x22EE = 112.
Option bit 7 = 0 in E2, E3 and the car, so the mode is dormant. While FD50.0 is set:

| Reader | Effect |
| --- | --- |
| `ign_base_advance_calc` 0x126FE2 / 0x127034 / 0x12707C | base spark from map **0x07BB** (stock raw 1-42 = **−22..−7° BTDC**, i.e. well after TDC); WOT add-on 0x066C and warm-up correction 0x0722 dropped |
| `fuel_cut_logic` 0x129CAC | rev limit **cal 0x2742 = 5500 rpm** (fuel cut) |
| 0x129EF0 | full-load threshold curve 0x0B8E (stock all 0) |
| `lam_calc_ol_target` 0x130632, `lam_fullload_delay` 0x13086E | alternate full-load lambda curve 0x15C2, no open-loop delay |
| `diag_mon_d_enable_cond` 0x136484 | misfire-type monitor suppressed |
| alt-mode switch 0x13C09A / 0x13C0CC | blocked |

So the mode is a switch-requested **strong torque reduction at standstill / in low gears** (heavy retard, lower limit,
no enrichment, misfire monitoring off because of the retard). Purpose (low): an input for an external controller or
equipment of another vehicle variant; not the DP0 automatic gearbox, which talks to this ECU generation over CAN
(infoscenic.com DP0 notes, §8 standard).

**Car (med-high).** The Logan EMS 31-32 pin allocation (service manual 17B-24/25, "Nr. Program E1 / Vdiag 15") uses
pins 1, 3, 4, 8-13, 15, 16, 18-20, 24, 26, 28-30, 32-34, 38, 39, 41-46, 49, 53, 54, 56, 58-60, 63, 65, 66, 68, 70,
72-80, 82, 83, 85, 89, 90; every other pin is "neutilizat" (unused). The only switch inputs are pin 85 (power-steering
pressure switch) and the A/C request; nothing is wired for P2.5. Which unused connector pin (if any) the board routes
P2.5 to needs a continuity check from the C167's P2.5 pin with the ECU open (§10). A Megane/Scénic EMS3132 pin list
found online is identical to the Logan's.

