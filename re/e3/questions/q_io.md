# q_io — I/O identity: pins, actuators, ADC channels, CAN (EMS3132 S110140023A, E3)

Firmware: Siemens/Continental **EMS3132**, Dacia Logan 1.6 8V (K7M), E3 software `S110140023A`. Infineon C167-family
CPU at 16 MHz; E3 drives a **second on-chip CAN module at 0xEE00**, which only the C167CS class has (the E3 boot also
byte-lane tests 0xEE00..0xEEFF on board variant B). Static analysis only; nothing checked on the car.
Confidence: **high** = read directly from E3 code; **med** = consistent multi-point reading; **low** = reasoned guess.
Cal offset = flash address − 0x108000 (DPP0 = 0x42). "prog 0xNNNN" = program flash 0x110000 + (NNNN − 0x4000)
(DPP1 = 0x44). All addresses E3 unless marked E2.

All claims are **code evidence** unless §8 (external sources) says otherwise.

---

## 1. Upstream vs downstream O2 sensor — RESOLVED, and the downstream sensor is live in E3

**Result (high): the upstream / closed-loop control O2 sensor is ADC channel 7 = RAM 0xF9A6 (descriptor DPP1
operand 0x6134 = program 0x112134). The downstream / catalyst-monitor sensor is ADC channel 5 = RAM 0xF9AA (descriptor
0x6146 = program 0x112146).**
Same assignment as E2 (E2 RAM 0xF98A/0xF98E, descriptors 0x5E4A/0x5E5C).

### Evidence (`lam_read_sensors` 0x13143A, task 7; `lam_controller` 0x1302E4)
1. **Data flow** (0x13143A):
   - 0xF9A6 (ch7) → `adc_convert_desc(0x6134, …)` (0x131444) → 0xE43E → 0xE434 → high byte → **0xE189 `lam_o2_up`**
     (write at 0x1316A2); 0xE43E high byte → 0xE18A (range/diag, 0x1316AC).
   - 0xF9AA (ch5) → `adc_convert_desc(0x6146, …)` (0x1314CE) → 0xE438 → **0xE188 `lam_o2_down`** (0x1314FC). When
     `sens_opt_byte_13d` cal 0x13D bit 0 = 1, ch5 uses the alternative descriptor 0x6158 (0x131470) as a ground/offset
     reference; E3 cal 0x13D = 0x02, bit 0 = 0.
2. **Closed-loop switching uses `lam_o2_up` (ch7)**: compared with `lam_o2_threshold` cal 0x14B (= 46) to set the
   rich/lean bits FD2C.4/.5 (FD2E.3 for the cal 0x13D path).
3. **`lam_controller` 0x1302E4 regulates on that flag**; `lam_o2_down` is read there only in the FD2C.2 "forced
   excursion / catalyst test" branch (0x1303A4..0x1303F8, against cal 0x153C/0x153D and 0x153E/0x153F = 00 FF 00 FF).
4. **Diagnosis** (`dtc2_set_clear_fault` 0x129DAA): ch7 path → fault id **0x10**, ch5 path → **0x11**, A/D reference
   (alternative descriptor) → **0x14**.

### E3 changes around the downstream sensor (from `findings_g.md`, re-checked here)
| item | E3 | E2 | conf |
|---|---|---|---|
| Downstream O2 heater | **driven**: cal 0x13B bit 1 = 1 (0xC6), branch 0x131B8E in `lam_heater_control` | never driven (cal 0x33E = 0x84, bit 1 = 0) | high |
| Downstream O2 diagnosis (fault 0x11: high, low, no lean response in overrun) | enabled (cal 0x15B0 = 0xF6, 0x15B2 = 0x02, 0x15B3/4 = 0x25, 0x15B6 = 1) | thresholds disabled | high |
| Downstream O2 trim (rear PI loop shifting the upstream switch point) | on (`fuel_options` cal 0x132 = 0x88, bit 3) | off (cal 0x335 = 0x80) | high |
| OBD monitor enable mask | cal 0x140 = 0xA2 → O2-sensor, catalyst, misfire monitors on | cal 0x343 = 0x00 | high |

### Heater outputs (`lam_heater_control` 0x13198A, task 9) — high
Heater resistance from the heater-feedback channels ratioed against battery: heater 1 from ch0 (snapshot 0xF926) vs
battery (0xF924), descriptors 0x6172/0x619E → `lam_heater_res` 0xE450; heater 2 from ch1 (0xF928, descriptor 0x6188) →
0xE452. Fault ids 0x29 (upstream heater) and 0x2B (downstream heater). The heater requests FD6E.3 / FD6E.4 go to the
pin drivers:
- **`lam_heater1_drive` 0x11FF96 → P8.0** (upstream heater; inhibit FD32.10, shadow FD58.6, override FD58.5);
- **`lam_heater2_drive` 0x11FFB2 → P8.5** (downstream heater; inhibit FD32.11, option cal 0x13C bit 5 must be clear
  (0x00 here), shadow FD58.8, override FD58.7).
Request set → pin low (the heater is switched on by pulling the pin low, M). Both drivers are E2 code moved from
E2 0x12FD9A/0x12FDB6 (the port map named 0x11FF96 `pump_handler_powerdown2`, wrong).

---

## 2. ADC channels (scan result: ch n at 0xF9B4 − 2n) — full map

`hw_init_adc_pec` 0x117924: auto-scan ch15→0 by PEC0 into 0xF996..0xF9B4 (E2 0xF97A..0xF998); the CC26 1 ms ISR
restarts the scan. Injected conversions (ADEINT 0x1140BC): the descriptor word is written to ADDAT2, whose bits 12-15
select the channel: {0x9000 → 0xF92C} = **ch9 (MAP), crank-synchronous**, {0x2000 → 0xF922} = **ch2 (knock
integrator)**.

| Ch | RAM | Function | Reader(s) | Conf |
| --- | --- | --- | --- | --- |
| 0 | 0xF9B4 | **O2-heater 1 feedback** (snapshot 0xF926 in the CC26 ISR at 0x116324) | `lam_heater_control` 0x13198A | med |
| 1 | 0xF9B2 | **O2-heater 2 feedback** (snapshot 0xF928, 0x116330) | 0x13198A | med |
| 2 | 0xF9B0 (scan, unread) | **knock integrator output**, read as injected conversion → `knk_integrator_adc` 0xF922 | `knk_eval_cylinder` 0x12E526, `knk_sensor_diag` 0x12F470 | high |
| 3 | 0xF9AE | **ignition coil primary feedback**, sampled around the P2.1/P2.2 edges | `isr_ign_coil_adc_diag` 0x115ABE (0x115AD2) | med |
| 4 | 0xF9AC | TPS | `sens_tps_read` 0x13BFFA, `load_map_init` 0x13B8C4, `can_tx_build_10ms` 0x11B8B0 | high |
| 5 | 0xF9AA | **downstream O2** | `lam_read_sensors` 0x13143A | high |
| 6 | 0xF9A8 | coolant temperature | `sens_coolant_process` 0x1397D2 | high |
| 7 | 0xF9A6 | **upstream O2** | 0x13143A | high |
| 8 | 0xF9A4 | battery / supply (`adc_ch8_battery`; 4 ms average 0xF9B6, snapshot 0xF924) | CC26 ISR, `init_wait_supply` 0x117F86 | high |
| 9 | 0xF9A2 | MAP (scan copy; crank-synchronous injected sample → 0xF92C) | `adc_read_map` 0x11794A, 0x117992 | high |
| 10 | 0xF9A0 | A/C refrigerant pressure | `ac_pressure_read` 0x11EE2C | high |
| 11 | 0xF99E | intake-air temperature | `sens_iat_process` 0x1396F0, 0x13D792 | high |
| 12 | 0xF99C | **option-gated threshold input**: compared with 0x1CD (≈ 2.25 V of 5 V; same value for both directions) by `lib_hysteresis_u16` 0x117F66 → FD5C.8; edge counts/durations 0xE110..0xE113 against cal 0x0B11..0x0B16; drives FD68.0 → FD20.9 (alternate spark maps cal 0x0301/0x03B5 in `ign_base_advance_calc`), DTC id 0x16. Extra branch when `ign_knk_opts` cal 0x135 bit 2 = 1 (0xC5 → set). Physical signal unknown (octane / fuel-grade switch candidate) | `adc_ch12_threshold_input` 0x12B048 (0x12B080, 0x12B218) | low (signal) / high (behaviour) |
| 13 | 0xF99A | **ignition key line** (`adc_ign_key_volt`; snapshot 0xF92A; < 0x8E for 8 ms → FD5C.9 = key off; 4 ms average 0xF9B8) | CC26 ISR 0x1161C0 | high |
| 14 | 0xF998 | no reader | — | high (unused) |
| 15 | 0xF996 | no reader | — | high (unused) |

The E2 doc's ch0/ch1/ch3/ch12 identifications hold for E3 (same code, relocated). Sensor scaling is unchanged in E3
(`findings_h.md` §2).

---

## 3. Output-driver image 0xFDB6, all bits, and the SSC transfer — RESOLVED

**Mechanism (high).** `out_driver_image` 0xFDB6 (E2 0xFDB4) is the 16-bit shadow of a serial smart low-side driver.
`hw_spi_out_build` 0x117C5E (full frame, at init) and `hw_spi_out_refresh` 0x117AF8 (4 ms refresh with a rotating
diagnostic command) split it into four tagged nibbles:
```
0xF740 = (image     & 0x0F) | 0x20     ; bits 0-3,  tag 0x2
0xF741 = (image>>4  & 0x0F) | 0x30     ; bits 4-7,  tag 0x3
0xF742 = (image>>8  & 0x0F) | 0x40     ; bits 8-11, tag 0x4
0xF743 = (image>>12 & 0x0F) | 0x50     ; bits 12-15, tag 0x5
0xF744 = 0xBF (command/trailer)        ; 0xF74D = 5 (length)
```
The frame goes out over the SSC as the **"P6.2 device"** (`hw_ssc_xfer_start_p62` 0x115FD4, request bit 0xFDB0.12,
busy FD58.3; ISRs 0x115F4A/0x115F88/0x115FA4). **E3:** on board variant B (FD56.2) the chip select of this device is
**P3.15** instead of P6.2. `hw_init_ports` 0x117FAC sets the image to 0x0800 (main relay on).

**Bit map (only bits 8-14 are written; bits 0-7 and 15 are always 0; writers enumerated with `q.py xref fdb6`).**

| Bit | mask | Logical request | Writer | Meaning | Conf |
| --- | --- | --- | --- | --- | --- |
| 8 | 0x100 | FD6C.9 | `lamp_coolant_output` 0x11FF30 | coolant over-temperature warning lamp | med |
| **9** | **0x200** | FD6C.10 | **`mil_lamp_output` 0x12FEFC** (via `mil_lamp_output_gate` 0x12FEA0, job 2); cleared by **`obd_mode04_mil_off` 0x1247CE** (new in E3, called by `diag_mode04_clear_dtc` 0x123F4E) | **most likely the MIL (malfunction indicator lamp).** Gated by `cfg_opt_013b` cal 0x13B bit 6: **E3 0xC6 → bit 6 = 1, output active** (E2 0x84: forced off). The driver works with the engine running (FD68.7) from the lamp request counters 0xE015/0xE016 (`mil_lamp_timer_arm` 0x12FE8E, cal 0x1670 = 24) while RPM 0xE468 < cal 0x2E52, steady or 3-cycle toggled (flashing; FD30.8/.9, counter 0xE193); `mil_lamp_state_calc` 0x12FEB2 (same bit 6) gives state 0 off / 1 steady / 2 flashing. The OBD mode-04 path clearing exactly this bit, and the Euro 3 enabling, support the MIL reading | high (gate), med (MIL) |
| 10 | 0x400 | FD6E.10 | `ac_clutch_output` 0x11EFB2 | A/C compressor clutch relay | high |
| 11 | 0x800 | FD6C.15 | `main_relay_output` 0x11FF68 (also cleared by `hw_outputs_off_powerdown` 0x1186CA, `pwr_main_relay_selftest` 0x11A0DA) | main relay request | med |
| 12 | 0x1000 | FD6C.14 | `pump_relay_output` 0x11FF4C | fuel pump relay | high |
| 13 | 0x2000 | FD6C.13 | `fan_output` 0x11FEEE | cooling fan low speed | high |
| 14 | 0x4000 | FD6C.12 | `fan_output` 0x11FEEE | cooling fan high speed | high |
| 0-7, 15 | — | — | — | unused (sent as 0) | high |

Freeze/override: each writer keeps a request mirror and a freeze bit in FD5A/FD58 (e.g. fan FD5A.3-.6, lamp FD5A.11/.12,
A/C FD58.11/.12); actuator tests (FD32 bits) overwrite the image through the case bodies 0x132CCE..0x132E22
(`diag_act_force_on_ch0` .. `diag_act_save_ch0` family). The CC22 diagnostic sequencer (`q_os_rest.md` §4) tests bits
8-14 one by one (check steps 0x116F86 bit 8, 0x116E8E bit 9, 0x11707A bit 10, 0x117362 bit 11, 0x11745A bit 12,
0x11726A bit 13, 0x117172 bit 14). E3 flag words are E2 FD70/FD72 → FD6C/FD6E with the same bit numbers.

---

## 4. Complete port-pin usage table

Directions from `hw_init_ports` 0x117FAC (identical to E2 except P3.15 data), the CAPCOM init routines and the drivers.

### P2 (CAPCOM pins and debounced inputs)
`io_debounce_p2_inputs` 0x117F1E (init and every 4 ms): samples P2 twice 10 T1 ticks apart, mask **0x3A8** (bits
3, 5, 7, 8, 9), **bits 7 and 8 inverted** (XOR 0x180), result in **`io_p2_debounced` 0xFDB8** (E2 0xFDB6).

| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P2.0 | CC0 | out | knock measurement-window strobe to the knock IC | CC0 ISR 0x1164B2, `hw_init_cc0_output` 0x118C6C | high |
| P2.1 | CC1 | out | ignition coil A (cyl 1+4) | 0x114E70 | high |
| P2.2 | CC2 | out | ignition coil B (cyl 2+3) | 0x11541E | high |
| P2.3 | — | in | **A/C request switch** → FDB8.3 | `ac_request` 0x11E2AA reads FDB8.3 at 0x11E536 when cal 0x13D bit 5 = 0 (E3: 0x02) | high |
| P2.4 | CC4 | in? | frequency/period capture (same code as CC20/CC30), consumer `vss_aux_plausibility` 0x13D20A | ISR 0x116C30 | low |
| P2.5 | — | in | **digital switch → FDB8.5 → FD68.1** (map-switch gate) | `vss_pulse_monitor` 0x13C49E at 0x13C55E | med |
| P2.6 | CC6 | in | **vehicle-speed (VSS) pulse input** (wired VSS used: cal 0x13E bit 6 = 0) | ISR 0x116830, `vss_speed_calc` 0x13C884 | med |
| P2.7 | CC7 | in | **alternative A/C request PWM input**: CC7 captures high/low times 0xF8B4/0xF8B6 (`isr_cc7_pwm_capture` 0x117752, init `hw_init_cc7_capture` 0x13E97A from `init_main` and `ac_request`); `ac_request` classifies them with windows cal 0x2A0E..0x2A22 into A/C states 0xE089/0xE08A/0xE08E/0xE090 — only when cal 0x13D bit 5 = 1 (not in this calibration). The debounced bit FDB8.7 has no reader | 0x11E2AA (0x11E2FE..0x11E46E) | med |
| P2.8 | — | in | digital switch (inverted, active low) → FDB8.8 → FD68.3: idle load input, **probably the cabin blower signal from climate panel pin A4** (`../subsys/sensors_idle_ac.md` §4.3.1) | `cool_output_ramp_sm` 0x137EFE (`bmov FD68.3,FDB8.8`) | high (path), med (signal) |
| P2.9 | — | in | **power-steering pressure switch** → FDB8.9 → FD68.2 (`idle_aux_load_input` 0x13D36E) and, inverted, FD68.8 (`in_debounce_p29` 0x13E60E, only when cal 0x13C bit 4 = 1, not here) | 0x13D36E | med |
| P2.10 | CC27 | in | **immobilizer line** (sampled by the CC27 ISR; `subsys/immo_full.md`) | `hw_init_cc27_sampler` 0x13E93C | high |
| P2.11 / .12 / .13 / .14 | CC11 / 12 / 13 / 14 | out | injectors k2 / k3 / k0 / k1 (active low) | ISRs 0x11432C / 0x114432 / 0x114120 / 0x114226 | high |
| P2.15 | CC15 | in | **crank 60-2 sensor** (also clocks T0/T7) | `crank_init` 0x1179E4 | high |

DP2 bits of the coil and injector pins are set by `os_hook_power_on` 0x13E870 and cleared by `os_hook_power_down`
0x13E8A2 (outputs float as inputs while powered down) (med).

### P3 (serial control)
| Pin | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- |
| P3.8 (MRST), P3.9 (MTSR), P3.13 (SCLK) | SSC | **SPI to the knock IC, the smart output driver and the idle-stepper driver** | `hw_init_ssc` 0x118000; SSC ISRs 0x115F4A.. | high |
| P3.10 (TxD0), P3.11 (RxD0) | ASC0 | **K-line (KWP2000 diagnostics / boot loader)** | boot `kline_init_sm` 0x1E0C reads P3.11 and P3.7 | high |
| P3.7 | in | second K-line receive input (5-baud address detection must agree on P3.7 and P3.11) | boot 0x1E0C | med |
| P3.12 | out | set as output, held low; no other writer | `hw_init_ports` (DP3 \|= 0x1000) | low |
| **P3.15** | out | **E3: alternative chip select of the SSC "P6.2 device" (output driver) on board variant B (FD56.2)**; starts high, driven low by `init_main` / `hw_outputs_safe_state` unless FD56.2 | 0x117FAC, 0x115FD4, 0x116010, 0x11605C | high |

### P4
| Pin | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- |
| P4.6 | out, high | output at init; no other writer. On the C167CR/CS this is the default CAN1 TxD pin, so most likely the CAN1 transmit line idle level | `hw_init_ports` (P4/DP4 bit 6) | low |

### P5 (analog input port)
Pure analog port: **P5.0..P5.15 = AN0..AN15**, ADC channels 0..15 (no digital reads of P5). Channel → signal map in §2.

### P6 (SSC chip selects + main relay)
`hw_init_ports`: P6 = DP6 bits 0x6C → P6.2, P6.3, P6.5, P6.6 outputs, high.
| Pin | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- |
| P6.2 | out | SSC chip select of the smart **output driver** (0xF740 frame) on board variant A | 0x115FD4/0x116010/0x11605C | med |
| P6.3 | out | SSC chip select of the **knock IC** | `knk_ssc_send_frame` 0x116074 | high |
| P6.5 | out | SSC chip select of the **idle-stepper driver** (single-byte device 0xF6F5/0xF6F4, fed by `idle_stepper_isr_cc19`) | `hw_init_ssc_cs` 0x118D8C, 0x1160D8 | med |
| P6.6 | out | **main-relay hold / power latch**: high at init, driven by `out_main_relay_hold_drive` 0x11FFD8, released by `os_power_off` 0x13E99C | — | med |

### P7
`hw_init_ports`: DP7 bit 3 (P7.3 output); P7.0 by `hw_init_pwm0`, P7.4 by `hw_init_cc28_output`.
| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P7.0 | PWM0 | out | **canister-purge valve PWM** (`out_pwm0_set_freq_duty` 0x1269F0, callers `lam_purge_control` 0x125DBE / `lam_purge_reset` 0x12664E only; PWM ISR step 0x1178DA) | 0x118C04 | med |
| P7.3 | — | out | **alternative-mode / low-load output** `out_altmode_p73` 0x13CB3C (request FD6E.11, inhibit FD32.13, latch FD5A.9/.10; alternative path via cal 0x13E bit 7 = 0 not taken); also tested by the CC22 sequencer steps 0x1176A4..0x117744. Load unidentified | 0x13CB3C | med (path), low (load) |
| **P7.4** | **CC28** | out | **instrument-cluster signal** (§5) | ISR 0x116382 | med |
| P7.6 | CC30 | in? | frequency capture (variant pin, same code as CC4) | ISR 0x116C6A | low |

### P8
`hw_init_ports`: DP8 bits 0xA1 (P8.0, P8.5, P8.7 outputs), P8 = 0x21 (P8.0, P8.5 high = heaters off).
| Pin | CC | Dir | Function | Evidence | Conf |
| --- | --- | --- | --- | --- | --- |
| P8.0 | — | out | **upstream O2-sensor heater** (`lam_heater1_drive` 0x11FF96; CC22 test steps 0x1175FC..0x117698) | §1 | high |
| P8.1 | CC17 | in | **camshaft / phase input** (captured, but phase is taken from the stored stop position: cal 0x05F = 1) | 0x113EB0, 0x1136DC | med |
| P8.4 | CC20 | in? | frequency capture (variant pin) | ISR 0x116CA4 | low |
| P8.5 | — | out | **downstream O2-sensor heater** (`lam_heater2_drive` 0x11FFB2; CC22 test steps 0x117552..0x1175EE; driven in E3 because cal 0x13B bit 1 = 1) | §1 | high |
| P8.7 | — | out | set in `crank_segment_180` 0x1136DC, cleared at teeth 26/86 (0x113A62) and 56/116 (0x113DEC): a crank-synchronous strobe (diagnostic / timing marker?) | — | low |

---

## 5. Output P7.4 / CC28 — instrument-cluster output (med)

`isr_cc28_dash_output` 0x116382 (bank 0xFAAE) drives P7.4 from T8/CC28 in one of two modes:
- **FD64.14 set → pulse train**: P7.4 toggles once per queued pulse; the count 0xF6FC comes from
  `out_fuel_consumption_pulse_32ms` 0x12AE54 = accumulator 0xE39A/0xE39C ÷ `out_fuel_pulse_div` cal 0x2C88 (= 0x0DD9):
  a **fuel-consumption pulse output**. CC28 reload = T8 + 0xFA (1 ms base).
- **otherwise (FD66.0 path) → PWM**: period `out_dash_pwm_period` 0xE3AC / high `out_dash_pwm_high` 0xE3AE from
  `out_dash_gauge_pwm_update` 0x12B2BC (coolant 0xE253·8 + 0x80 → temperature-gauge style), selected by FD20.11; only
  when `ign_knk_opts` cal 0x135 bit 2 = 1 and FDD2.13.

P7.4 is a cluster output; not the tachometer. Med for cluster output, low for the exact signal.

---

## 6. CAN — two controllers in E3

### 6.1 CAN1 at 0xEF00 (XP0) — populated and used (high that it is configured)
- **`can_init_2` 0x11A4F2**: CSR 0xEF00 = 0x74B, **E3: PCIR 0xEF02 = 0 when FD56.2**, BTR 0xEF04 = **0x2B01**,
  GMS 0xEF06 = 0xFFFF, UGML 0xEF08 = 0xFFFF, LGML 0xEF0A = 0xFFFF, UMLM 0xEF0C = 0x00E0, LMLM 0xEF0E = 0.
  BTR 0x2B01 → BRP = 1, TSEG1 = 11, TSEG2 = 2 (16 tq per bit), ≈ **250 kbit/s at 16 MHz** (med).
- Interrupt: `can_hw_enable` 0x11A4E4 sets XP0IC = 0x07 then IE; handler `isr_xp0_can` 0x1177C2 → task bit 2
  (`os_task2_can` 0x11A1FA → `can_drv_dispatch` 0x11A90E).
- **10 of 15 message objects** configured (enable mask 0x639F → objects 1, 2, 3, 4, 5, 8, 9, 10, 14, 15); descriptor
  pointer table prog **0x110888**, 6-byte descriptors at prog **0x1107AE** {cal ID pointer, object register base,
  prog config pointer} (E2 0x110848 / 0x11076E).

| Object | Reg base | Cal addr of ID (E3) | ID (hex) | Note |
| --- | --- | --- | --- | --- |
| 1 | 0xEF10 | 0x3500 | 0x1AE | |
| 2 | 0xEF20 | 0x3504 | 0x201 | |
| 3 | 0xEF30 | 0x3508 | 0x0FA | |
| 4 | 0xEF40 | 0x350C | 0x77A | **vehicle-speed RX** (`can_rx_vehicle_speed` 0x11B6F4 → `vss_can_speed_raw` 0xF7BE); used only if cal 0x13E bit 6 = 1 — E3 0x10, so the wired VSS (P2.6) is used (check at 0x12A98C and 0x13C4A0) |
| 5 | 0xEF50 | 0x3510 | 0x633 | |
| 8 | 0xEF80 | 0x3514 | 0x386 | |
| 9 | 0xEF90 | 0x3518 | 0x49A | |
| 10 | 0xEFA0 | 0x351C | 0x022 | |
| 14 | 0xEFE0 | 0x3520 | 0x102 | |
| 15 | 0xEFF0 | 0x3524 | 0x60E | |

Identifier values identical to E2 (E2 cal 0x2F96..0x2FBA, +0x56A). TX/RX per object from the config byte (MSGCFG
0x55A5 vs 0x5599). Whether CAN1 is wired on this Logan is a car-side question (§8).

### 6.2 CAN2 at 0xEE00 (XP1) — new in E3, CCP calibration interface (high for the code)
- `can2_hw_config` 0x11C0E2: CSR 0xEE00 = 0x74B, PCIR 0xEE02 = 0, **BTR 0xEE04 = 0x4900** (BRP = 0, 16 tq → twice the
  CAN1 bit rate, ≈ 500 kbit/s at 16 MHz, med), masks 0xFFFF. `can2_hw_enable` 0x11C0D2: XP1IC = 0x16 + IE. ISR
  `isr_xp1_can2` 0x11D262 → OS task FDAA.15 `can2_task` 0x11BDB4.
- 5 message objects (descriptors prog 0x110902, records 0x110934; `fn_docs/b14.md`):

| Object | ID | Dir | CCP use |
| --- | --- | --- | --- |
| 1 (0xEE10) | 0x7E8 | receive | CRO (command from the tool) |
| 2 (0xEE20) | 0x7EA | transmit | CRM replies / events |
| 3 (0xEE30) | 0x7EB | transmit | DAQ lists 0-4 |
| 4 (0xEE40) | 0x7EC | transmit | DAQ list 5 |
| 5 (0xEE50) | 0x7ED | transmit | DAQ list 6 |

- The stack is started only on board variant B: `ccp_stack_init` 0x11BDA6 and `ccp_net_cmd(0)` 0x11C6AA are called by
  `init_main` only when FD56.2 is set. With FD56.2 clear the CAN2 module is never opened (high for the code path).
- CAN2 pins are not set by the application (the C167CS default assignment is P4.4/P4.7; unverified, low).

---

## 7. Summary of corrections to the subsystem docs
1. `sensors_idle_ac.md`: ch5 (0xF9AA) and ch7 (0xF9A6) O2 labels are swapped there; correct: **ch7 = upstream /
   control, ch5 = downstream / catalyst monitor** (same in E2 and E3).
2. FDB6.9 is not an O2 heater; it is the lamp output 0x12FEFC, most likely the **MIL**, **enabled in E3** (cal 0x13B.6 = 1).
3. The O2 heaters are the directly driven pins **P8.0 (upstream) and P8.5 (downstream)**, not SPI-driver bits.
4. ADC ch2 is the knock integrator (injected conversion → 0xF922), not an unused scan slot.
5. P7.0 = canister-purge PWM, P7.3 = alternative-mode output `out_altmode_p73`, P2.7 = alternative A/C PWM request
   input (CC7).

---

## 8. External sources (separate from code evidence)
Web search (E2 work) did **not** give a reliable pin-by-pin map of the EMS3132 90-pin connector to MCU pins, so no
connector-pin ↔ MCU-signal table is asserted.

From public sources:
- The Siemens/Continental EMS3132 ("Sirius EMS 31.32") uses a **single 90-pin connector**; engine ECU of the
  K7M/K4M Renault-Dacia family.
- Diagnostic link is **K-line** (consistent with the ASC0/P3.10-11 KWP2000 path; CAN diagnosis is not required).
- The EMS3132 immobilizer and its tool-based deactivation are widely documented (consistent with the P2.10/CC27 input;
  not reproduced — boundary rule).

These agree with the code at the functional level but do not pin down connector positions. The "pin 18 = A/C pressure
= AN10" claim comes from the A/C-pressure code only.

Sources:
- [Renault EMS wiring (Scribd)](https://www.scribd.com/document/445845833/Renault-EMS)
- [EMS 31.32 ESUD description, Lada Largus (ladaman.ru)](https://www.ladaman.ru/en/Largus/1/power/ignition/elektronnaya-sistema-upravleniya-dvigatelem-esud)
- [Renault Logan EMS3132 ECM repair notes (OBDII365)](https://blog.obdii365.com/2024/08/14/how-to-repair-renault-logan-ems3132-ecm/)

---

## 9. Is the question fully answered?
**Mostly yes, from code.** High/med: O2 upstream = ch7 / downstream = ch5, both heaters (P8.0/P8.5) and their E3
activation; the full ADC map including ch2 = knock; all 0xFDB6 bits and the SSC transfer; the port-pin table
(P2/P3/P4/P6/P7/P8) including the E3 chip select P3.15; P7.4 cluster output; CAN1 objects/IDs; CAN2 = CCP interface
on board variant B.

Residual (low, code only): physical signal behind ch12, P2.4/CC4, P2.5, P2.8; load on P7.3 (FDB6.9 = MIL is med); P8.7 role;
meaning of CAN1 IDs other than 0x77A; whether the car's board is variant A or B.

## 10. Needs a measurement on the car
- **Connector-pin ↔ MCU-pin continuity** for every signal (crank ↔ P2.15, O2 ↔ AN7/AN5, heaters ↔ P8.0/P8.5, coils ↔
  P2.1/P2.2, injectors ↔ P2.11-14, A/C pressure ↔ AN10).
- **Front vs rear O2 on AN7 vs AN5** (code proves control vs monitor; continuity proves front vs rear).
- **Board variant** (RP0H bits 1-2; FD56.2): decides whether CAN2/CCP and the calibration RAM exist.
- Whether CAN1 (0xEF00) is wired and what each ID means on the vehicle network.
- Physical identity of ch12, P2.4, P2.5, P2.8, the FDB6.9 lamp (MIL check: does the dash MIL follow the bit?) and the P7.3 load.
- Engineering units (MAP kPa/V, A/C pressure bar/V) and the ignition TDC offset (timing light).

## E3 vs E2

| what | E3 | E2 | effect | conf |
|---|---|---|---|---|
| ADC result block | 0xF996..0xF9B4 | 0xF97A..0xF998 | relocation (+0x1C) | high |
| ADC descriptors | program 0x112134.. (+0x2EA), A/C 0x1116B0 (+0x2E2) | 0x111E4A.., 0x1113CE | relocation, contents identical | high |
| Output-driver image / P2 debounce / SSC request | 0xFDB6 / 0xFDB8 / 0xFDB0 | 0xFDB4 / 0xFDB6 / 0xFDAE | relocation | high |
| Output request flags | FD6C / FD6E (same bit numbers) | FD70 / FD72 | relocation | high |
| FDB6.9 lamp output (MIL) | active (cal 0x13B = 0xC6, bit 6); also cleared after OBD mode 04 (`obd_mode04_mil_off` 0x1247CE, new) | forced off (0x84) | Euro 3 MIL driven by the ECU | high (gate), med (MIL) |
| Downstream O2 heater (P8.5) | driven (cal 0x13B bit 1) | never | Euro 3 downstream sensor heated | high |
| Downstream O2 diagnosis / rear trim / OBD monitor mask | enabled | disabled | Euro 3 OBD | high |
| SSC output-driver chip select | P6.2, or **P3.15** on variant B (FD56.2) | P6.2 | board variant support | high |
| P3.15 init | starts high | low | see above | high |
| CAN2 module 0xEE00 | CCP interface, XP1, IDs 0x7E8 / 0x7EA..0x7ED, variant B only | absent | new | high (code) |
| CAN1 PCIR | 0xEF02 = 0 when FD56.2 | not written | CAN1 pin assignment forced on variant B | high (code), med (meaning) |
| CAN1 ID table / descriptors | cal 0x3500.., prog 0x1107AE / 0x110888 | cal 0x2F96.., prog 0x11076E / 0x110848 | relocation, same IDs | high |
| Heater pin drivers | 0x11FF96 / 0x11FFB2 | 0x12FD9A / 0x12FDB6 | moved, identical | high |
| Output routines (fan, lamp, pump, main relay) | 0x11FEEE, 0x11FF30, 0x11FF4C, 0x11FF68 | 0x126330, 0x126372, 0x128E12, 0x128E2E | moved, identical | high |

## Corrections to the E2 document

| E2 statement | correction | conf |
|---|---|---|
| §3: "`hw_spi_out_build` 0x116F48 splits the image" | E2 0x116F48 is a CC22 diagnostic send step; the builders are E2 0x117C98 (`hw_spi_out_build`) and 0x117B32 (refresh) | high |
| §3: FDB6.9 "maybe not used; candidate secondary lamp/relay"; §4 "P8.0 / P8.5 load unconfirmed" | P8.0 and P8.5 are the O2-heater pins (E2 drivers 0x12FD9A / 0x12FDB6, requests FD72.3 / FD72.4); in E2 the P8.5 heater is never driven (cal 0x33E bit 1 = 0) | high |
| §2: ch2 not listed (assumed unused) | ch2 = knock integrator via injected conversion (descriptor 0x2000 → E2 0xF906) | high |
| §4 P2.7: "debounced, no consumer → spare" | P2.7 is the CC7 capture input of the alternative A/C PWM request (E2 `ac_request`, option cal 0x340 bit 5 = 0 → not used in this calibration) | med |
| §4 P7.0-P7.2 "PWM outputs, possible purge" | P7.0 = PWM0 = canister-purge valve (only purge code programs PWM0); no use of P7.1/P7.2 found | med |
| §4 P7.3 "writers in prog 0x114xxx" | P7.3 is driven by `out_altmode_p73` (E3 0x13CB3C; same code in E2) and tested by the CC22 sequencer | med |
| §2 ch12: "2.25 V hysteresis" | the upper and lower thresholds are both 0x1CD: a plain 2.25 V comparison, no hysteresis band | high |
| §4: P4 not listed | P4.6 is an output set high at init (probably CAN1 TxD) | low |
| §6: "`can_init` 0x11A4F2 writes the registers" | the register set-up is `can_init_2` (E2 0x11A422 / E3 0x11A4F2); `can_init` (E2 0x11A11C / E3 0x11A1EC) only clears the driver state | high |
| power-off "0x13DD62 → (port) 0x12394C" | E3 `os_power_off` is 0x13E99C | high |
