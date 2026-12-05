# Sensors / ADC, idle speed control, A/C, auxiliary outputs

Firmware: EMS3132 S110140023A (E3). Static analysis only. Confidence: **high** = read directly from code and
cross-checked; **med** = consistent reading of the code, meaning inferred; **low** = guess.
Cal offsets are calibration offsets (flash 0x108000 + off, file 0x8000 + off). "prog 0xNNNN" = program flash
0x110000 + (NNNN − 0x4000). Flag bits are decimal (FD68.15 = bit 15). E2 counterpart: `re/e2/subsys/sensors_idle_ac.md`;
differences in §6, errors found in the E2 text in §7.

**Summary of the port:** every ADC conversion descriptor (limits, offset, gain, multipliers, flags, k, curve and axis)
is byte-identical to E2 (`../port/findings_h.md` §2), so all sensor scalings are unchanged; RAM moved (ADC block +0x1C,
sensor bytes +0x2E), the A/C flags became RAM bytes, and the calibration changes are the cold idle target, the A/C
fan-stage pressure thresholds and A/C cut-off RPMs. New in E3: the lamp output FDB6.9 (most likely the MIL) is enabled
(cal 0x013B bit 6), and the downstream O2 heater is driven (cal 0x013B bit 1).

---------------------------------------------------------------------------------------------------------------

## 1. ADC hardware usage

### 1.1 Scan conversion (high)
* Init `hw_init_adc_pec` **0x117924** (from `init_main` 0x11858E): PEC channel 0 source `SRCP0 = 0xFEA0` (ADDAT),
  destination `DSTP0 = 0xF996`, `PECC0 = 0x02FF` (word transfer, increment destination, count 0xFF = continuous, no
  interrupt), `ADCIC = 0x78` (ILVL 14, GLVL 0 → PEC channel 0), `ADEIC = 0x67`, `ADCON = 0x02AF`
  (ADCH = 15, ADM = 2 auto-scan single, ADST, ADWR).
* The scan runs channel 15 down to 0. Each result is moved by PEC to `0xF996, 0xF998, …` (post-increment).
* Every 1 ms the CC26 handler **`isr_cc26_tick_1ms` 0x116112** (CC26 compare + 250 T8 ticks; the same ISR raises the
  4 ms OS tick FD54.13) resets the PEC destination to `0xF996` and restarts the scan (`ADCON = 0x02AF`), stores T1 in
  0xF9BC. E3 change: it requests the injection-prime interrupt on XP3 instead of XP1 (not ADC-related).

**Result: ADC channel n is at RAM `0xF9B4 − 2·n`** (E2 0xF998 − 2·n; whole block +0x1C). Proof as in E2: MAP
(ch9) scan slot 0xF9A2 is read by `adc_read_map` 0x11794A; channel 2 is injected into 0xF922 and its scan slot
0xF9B0 is never read; the slots of ch14/15 (0xF998/0xF996) are never read. Results are 10-bit (`& 0x3FF`; bits 12-15
hold the channel number). The KWP LIDs 0x95/0x96 return the whole scan buffer 0xF996..0xF9B5
(`../port/findings_d.md` §3.8).

### 1.2 Injected (crank-synchronous) conversions (high)
`ADEINT` handler **`adc_isr_inject_done` 0x1140BC** (vector 0x29) does channel injection. Request mask
`adc_inject_req` 0xF9BA (bit 15 down); `prior` selects the request, table **0x110600** (prog 0x4600,
`[ADDAT2 channel word, destination pointer]`, same address and words as E2):

| req bit | channel | destination | set by |
| --- | --- | --- | --- |
| 15 | 9 (MAP) | 0xF92C `adc_map_crank_sample` | crank/cam ISRs `crank_segment_180` 0x1136DC, `crank_adc_trigger_seg` 0x113B60, `crank_adc_trigger_seg_d0` 0x113C02, `crank_adc_trigger_gap` 0x113D76 |
| 14 | 2 (knock integrator) | 0xF922 `knk_integrator_adc` | `isr_cc0_knock_window` 0x1164B2 (at 0x116728) |

### 1.3 Channel map

| ch | RAM | Signal | Processing / consumers | Conf |
| --- | --- | --- | --- | --- |
| 0 | 0xF9B4 (snap 0xF926) | O2-heater feedback 1 (upstream heater) | snapshot in CC26 ISR; `lam_heater_control` 0x13198A, desc prog 0x6172 ratioed with battery (desc 0x619E) → heater resistance 0xE450, fault id 0x29 | med |
| 1 | 0xF9B2 (snap 0xF928) | O2-heater feedback 2 (downstream heater) | 0x13198A (desc 0x6188), fault id 0x2B; **evaluated in E3** because cal 0x013B bit 1 = 1 | med |
| 2 | 0xF9B0 / inj 0xF922 | knock integrator output (per cylinder) | injected at window end (CC0 ISR); `knk_eval_cylinder` 0x12E526 / `knk_sensor_diag` 0x12F470, mean 0xE400, per-cyl gain 0xE6FB | med |
| 3 | 0xF9AE | ignition coil feedback (primary/flyback sense) | `isr_ign_coil_adc_diag` 0x115ABE, sampled around P2.1/P2.2 coil edges → 0xF970/0xF972/0xF974 | med |
| 4 | 0xF9AC | **Throttle position sensor** | `load_map_init` 0x13B8C4, `sens_tps_read` 0x13BFFA, `sens_tps_process` 0x13BCA6; desc prog 0x6366 → `sens_tps` 0xE29B; raw/4 → 0xE29E; DTC 3 | high |
| 5 | 0xF9AA | **Downstream (post-cat) O2 sensor** | `lam_read_sensors` 0x13143A, desc 0x6146 → `lam_o2_down` 0xE188 (high byte); fault id 0x11 (thresholds enabled in E3). Alt desc 0x6158 if cal 0x013D bit 0 = 1 (it is 0) | high |
| 6 | 0xF9A8 | **Coolant temperature** | `sens_coolant_process` 0x1397D2, desc prog 0x6332 (curve cal 0x33D2, axis cal 0x338E) → 0xE254 → ramp → `sens_coolant` 0xE253; DTC 4 | high |
| 7 | 0xF9A6 | **Upstream (control) O2 sensor** | 0x13143A, desc 0x6134 → 0xE43E → `lam_o2_up` 0xE189 / 0xE18A; fault id 0x10 | high |
| 8 | 0xF9A4 | **Battery / ECU supply voltage** | CC26 ISR: 4-sample average → `adc_batt_avg` 0xF9B6, undervoltage history 0xF91A..0xF920 (thresholds raw 0xD5 = 6.0 V, 0x163 = 10.0 V); `init_wait_supply` 0x117F86 waits at power-up until ≥ 6 V; `adc_battery_filter` 0x13C272 desc 0x639C → `sens_batt_volt` 0xE59E (V·2048) → `adc_ubatt` 0xE598, `adc_batt_filt` 0xE596, 0xE2AE | high |
| 9 | 0xF9A2 / inj 0xF92C | **MAP (load)** | `adc_read_map` 0x11794A / `adc_read_map_init` 0x117992 (3-deep history), desc 0x637E → 0xE592/`load_map_w` 0xE590 → `sens_map` 0xE29A / `sens_map_raw` 0xE29D; DTC 2 | high |
| 10 | 0xF9A0 | **A/C refrigerant pressure sensor (pin 18)** | `ac_pressure_read` 0x11EE2C, desc 0x56B0 → 0xE302 → `ac_pressure` 0xE2FC; DTC 0x13 | high (function) / med (pin) |
| 11 | 0xF99E | **Intake air temperature** | `sens_iat_process` 0x1396F0, desc prog 0x62CC (curve prog 0x628A) or **0x6320** (curve 0x62DE, used: cal 0x013D bit 1 = 1) → 0xE255 → `sens_iat` 0xE252; DTC 5 | high |
| 12 | 0xF99C | thresholded analog input (2.25 V; both thresholds 0x1CD, no hysteresis), high/low time counters 0xE110..0xE113 | `adc_ch12_threshold_input` 0x12B048 (gated by cal 0x0135 bit 2 = 1) → FD5C.8, FD20.9 (alt spark map), FD20.12.. | low (unknown signal) |
| 13 | 0xF99A | **Ignition-switch (key) voltage** | CC26 ISR: FD5C.9 = key on (≥ raw 0x8E = 4.0 V, debounce 8/6 ticks); 4-sample avg 0xF9B8 (named `adc_ch14_avg4`, but it is ch13) → 0x13C272 desc 0x63AC → `sens_key_volt` 0xE59A | med |
| 14 | 0xF998 | unused | — | high |
| 15 | 0xF996 | unused | — | high |

There is no knock ADC channel apart from ch2: the knock chip is configured over SSC.

### 1.4 Sensor descriptor / conversion routine `adc_convert_desc` 0x12AD44 (high)
`adc_convert(desc, raw, out)` with a 16-byte descriptor in program flash (unchanged layout):
```
+0 ptr min-limit (word)   +2 ptr max-limit (word)   +4 ptr offset (s8)   +6 ptr gain (u8)
+8 offset mult (u8)       +9 gain mult (u8)          +10 flags           +11 k (u8)
+12 ptr curve data (word, 0 = none)                  +14 ptr curve axis
x = flags.0 ? k·1023 − raw : raw
v = ((x − off·m8·k) · gain·m9 >> 4) / k   (0xFFFF on overflow); if curve: v = curve(v)
out[0] = raw, out[1] = v, out[2] = status: 1 = below min, 2 = above max (compares raw, or v if flags.1)
```

| Desc E3 (E2) | Sensor | v | limits (status) |
| --- | --- | --- | --- |
| 0x56B0 (0x53CE) | A/C pressure ch10 | raw·64 | v < 1966 (raw ≤ 30, < 0.15 V) → 1; v > 62258 (raw ≥ 973, > 4.75 V) → 2 (limit words cal 0x2A42/0x2A44) |
| 0x6366 (0x607C) | TPS ch4 | raw·64 | < 1280 (raw < 20, 0.1 V); > 64256 (raw > 1004, 4.9 V); gain/offset words cal 0x3484/0x3486 |
| 0x637E (0x6094) | MAP ch9 | raw·64 | none (MAP is checked by plausibility in `load_map_update` 0x13BAD2) |
| 0x6332 (0x6048) | coolant ch6 | curve cal 0x33D2 (axis cal 0x338E) of (1023 − raw) | curve output < 1598 or > 62339 |
| 0x62CC / 0x6320 (0x5FE2 / 0x6036) | IAT ch11 | curve prog 0x628A / 0x62DE of inverted raw | same limits (cal 0x3386/0x3388) |
| 0x6134 / 0x6146 (0x5E4A / 0x5E5C) | O2 ch7 / ch5 | raw·128 | none |
| 0x639C / 0x63AC (0x60B2 / 0x60C2) | battery ch8 / key ch13 (4-sample avg) | raw·57.75 = volts·2048 | none |

### 1.5 Scalings and limp values
* **Coolant 0xE253 / IAT 0xE252**: `E254 = (curve − 4800)/200`, `E259 = (curve − 4800)/320` (coolant), IAT
  `E255 = (curve − 4800)/200`. T(°C) = **0.625·raw − 40** (high: the OBD temperature PIDs 0x05/0x0F send
  round(raw·5/8) from E254/E255, and OBD defines A − 40 °C; `diag_pid_temp_conv` 0x124686). Coolant moves 1 count per
  call towards 0xE254 after the hold counter 0xE258 (filter); on fault (DTC 4) it uses IAT (if IAT is OK) or
  cal 0x1C57 = 96 (20 °C), then a warm-up model ramps towards cal 0x1C56 = 208 (90 °C) with step cal 0x1C58 (0x7A)
  and the step counter 0xE257 (`ign_iat_corr_select` 0x139674). IAT fault (DTC 5): uses coolant limited to
  cal 0x1C54 = 144 (50 °C), or cal 0x1C55 = 96 (20 °C). Values identical to E2 (cal 0x1D10..0x1D15).
* **TPS**: `sens_tps` 0xE29B = raw/4 via the descriptor (0x80 on fault), 0xE29E = raw/4 unconverted. Learned
  closed-throttle position **0xE76B** (min-tracking in `sens_tps_process` 0x13BCA6, limited to cal 0x2194 = 63, back-off
  step cal 0x2195). **0xE29C** `sens_tps_rel` = E29B − E76B (relative opening); on TPS fault with MAP fault it is replaced
  by curve 0x21B7(RPM). Flags: **FD68.5 = idle/closed-throttle switch** (E29B ≤ E76B + cal 0x2199 = 2, off at
  + cal 0x2196 = 2 more), **FD68.6 = wide throttle** (E29C > cal 0x21A0 = 158, hyst. cal 0x219F = 6),
  **FD4A.8 = full load** (E29C > curve 0x21A1(RPM)).
* **MAP**: E29A = raw/4 (0–255 ↔ 0–5 V). OBD PID 0x0B reports **kPa = round(E29D·92/256) + 10** (`diag_pid_load_conv`
  0x1246D0), i.e. 10..101.6 kPa over 0..5 V (`../questions/q_units.md` §2). Fault (DTC 2, plausibility vs cal
  0x217D/0x217F): E29A = 255 − E7F8.
* **Battery**: 0xE59E = V·2048 (1 count of ch8 = 28.2 mV, full scale 28.9 V); thresholds 6 V/10 V/4 V in the ISR.
* DTC present / confirmed bits (tables prog 0x641C/0x6458, E2 0x6132/0x616E; `dtc2_set_clear_fault` 0x129DAA):
  code 2 MAP FD8C.13/FDDA.13, 3 TPS FD8C.12, 4 coolant FD8C.11, 5 IAT FD8C.10, 8 vehicle speed FD8C.7, 0x11 O2
  FD8E.14, **0x13 A/C pressure FD8E.12 / FDDC.12**, 0x14 FD8E.11, 0x29 FD90.3.

---------------------------------------------------------------------------------------------------------------

## 2. A/C (pin 18) — main result

### 2.1 0xE2B0 is NOT the A/C pressure (refuted, high)
`vss_nv_ratio` 0xE2B0 (E2 0xE282) is written by `vss_nv_ratio` 0x13C5AA / `vss_speed_calc` 0x13C884 /
`vss_plausibility` 0x13C744 / `vss_network_init` 0x13C3DC and is the **engine-speed / vehicle-speed ratio (gear
indicator)**: `E2BB = RPM·cal 0x2235 / speed` filtered → `E2B0` (0xFF = stopped / invalid), or in the wired-VSS path
`E2B0 = f(VSS period 0xF8CE)`. It is used by the A/C cut-off logic, overrun fuel cut (`fuel_cut_logic` 0x12962C) and
ignition (E12A window, `ignition.md` §2.2). FD4A.12 (dormant spark map 0x05B8) = option cal 0x0137 bit 7 && FD68.1
(= digital input P2.5) && (E2B0 > cal 0x2233 || VSS fault) — a gear-ratio dependent map, not A/C. cal 0x0137 = 0 in E3.

### 2.2 Input chain (high)
In E3 the A/C flag bits of E2 (FD10.11..FD12.15, FD14.0..2) are **RAM bytes 0xE077..0xE092** (`ac_*` functions,
`../port/findings_c.md`); the flags shown below give the E3 location.
1. **A/C request** = digital input **P2.3** (debounced into `io_p2_debounced` FDB8.3 by `io_debounce_p2_inputs` 0x117F1E,
   mask 0x3A8, P2.7/P2.8 inverted) → byte 0xE087 → 0xE088 = request permitted (engine running FD68.7, no overheat, no
   inhibit) (`ac_request` 0x11E2AA).
2. After delay cal 0x095 (timer 0xE032) **FD68.15 = A/C on** (mirror of byte 0xE089; FD10.5 pulse on the rising edge).
3. **Pressure, ch10 (0xF9A0)** read by **`ac_pressure_read` 0x11EE2C** only if **cal 0x013F bit 1 = 1** (0x013F = 0x72,
   it is) **and FDD2.0 = 1**. FDD2.0 is set in 0x11E2AA when the A/C is first switched on and is cleared only by the
   reset/init routine `nvm_clear_block_outputs` 0x138DA6 → `ac_reset_flags` 0x11E0B4.
   So **pin 18 is ignored (E2FC = 0, DTC 0x13 cleared) until the A/C has been switched on once.**
4. `E302 = raw·64`; if valid: `E2FC = max(0, E302 − 2359) / 172`, `E2FE = E2FC/2`.
   → **E2FC ≈ (V_pin − 0.18 V) · 76.1** (probably 0.1 bar units, not verified). DTC 0x13 on < 0.15 V or > 4.75 V;
   during a fault E2FC keeps its last value until the fault is confirmed (FDDC.12), then E2FC = E2FE = 0.

Thresholds in volts (V = 0.180 + 0.01314·E2FC):

| Cal | Value | Volts | Use |
| --- | --- | --- | --- |
| 0x2A04 / +0x2A06 | 20 / 10 | 0.44 V (on) / 0.57 V (off) | low-pressure compressor cut (byte 0xE080) |
| 0x2A08 / −0x2A0A | 280 / 60 | 3.86 V (on, after delay cal 0x069) / 3.07 V (off) | high-pressure compressor cut (byte 0xE081) |
| 0x2A30 / 0x2A32 / 0x2A34, hyst 0x2A36 | **110 / 180 / 240, 40** (E2 110/210/230, 20) | 1.63 / **2.55 / 3.33 V, 0.53 V** | fan stage 1 / 2 / 3 |
| 0x2A38 / 0x2A3A | 120 / 90 | 1.76 / 1.36 V | FD68.13 "A/C high load" (idle-up) |
| 0x2A42 / 0x2A44 | 1966 / 62258 (×1/64 raw) | 0.15 / 4.75 V | DTC 0x13 limits |

### 2.3 Fan request from pressure (`ac_fan_task` 0x11E0BA, med)
Task 6 (16 ms). With A/C on (FD68.15 or FD68.13): stage 3 → FD10.3 + FD10.4 (fan low + high, bytes 0xE08B/0xE08C) for
timer cal 0x09A; stage 2 → both fans below cal 0x098 = 60 km/h, low fan 60–70 km/h (cal 0x099); stage 1 → low fan below
45 km/h (cal 0x097); stage 0 → low fan below 30 km/h (cal 0x096) unless the pressure fault is confirmed. A/C off → no
request. (Path for cal 0x013D bit 5 = 1, A/C by network values 0xF8B6/0xF8B4, is inactive: 0x013D = 0x02.)

### 2.4 Compressor cut-off (`ac_cutoff_conditions` 0x11E694) and clutch state machine (`ac_clutch_state` 0x11EA56) (med)
Cut (byte 0xE07B, E2 FD10.15) = any of: 0xE078 RPM > cal 0x06D (**6592 rpm**, E2 7008), 0xE07E RPM > cal 0x075
(**5952 rpm**, E2 6208) after delay, 0xE079 high compressor torque E076 > cal 0x062 at low RPM/speed/N-V,
0xE07F acceleration (E2B0 > cal 0x079, speed < cal 0x078, RPM < cal 0x07A, E29C > cal 0x07C, E076 > cal 0x07D),
0xE084 RPM < cal 0x088 (**640 rpm**, E2 608), **0xE080 low pressure**, **0xE081 high pressure**, FD1E.15. Separate
block 0xE07C = 0xE077 (coolant/RPM/load or coolant overheat FD14.13, `fan_control` threshold 248 ≈ 115 °C) | 0xE07A |
0xE083 | 0xE082; 0xE07D = no engagement above cal 0x074 (**5952 rpm**, E2 5472) below 80 km/h. Other cal changes:
0x063 0x35→0x4E, 0x065 0x14→0x1E, 0x072 7→3, 0x081 0x3F→0x75.
State 0xE086: 0 off → 1 pre-engage (idle-up request **FD10.10**, delay 0xE085 = cal 0x08D) → 2 on
(**FD6E.10 = compressor clutch command**) → 3 release delay. FD6E.10 → `ac_clutch_output` 0x11EFB2 → **FDB6.10**
(SPI output driver channel, A/C clutch relay; gated by FD32.8, hold FD58.12). 0xE2CC = state·0x10 (diagnostic).

### 2.5 Compressor torque estimate 0xE076 (`ac_torque_estimate` 0x11ECC2, med)
`E076 = f(E2FC·cal 0x2A40, RPM·cal 0x09B, curve cal 0x2A3C/0x2A3E)`, clamped to [cal 0x09C = 15, cal 0x09D = 255]
(values unchanged). Consumers: idle air feed-forward `idle_air_feedforward` 0x12D18E (curves 0x0F6C, 0x0F75/0x0F7E or
0x0F87/0x0F90 by FD1E.5, 0x0F99), idle advance `ign_idle_advance_calc` 0x12E1F6 (curve 0x10B0/0x10B9 when FD6E.10),
overrun fuel-cut recovery `fuel_cut_logic` 0x12962C (cal 0x94A vs 0x946 when E076 ≥ cal 0x954), `extmod_duty_calc`
0x12A65A (output 0xE105, −E076·cal 0xB08/RPM), cut-off decisions 0x11E694.
Other consumers of "A/C on": FD6E.10 in `ign_retard_terms_calc` 0x12C0F6 (curve 0x0EA9 minus cal 0x0EB4),
0x12E1F6; FD68.13 in `idle_target_rpm` 0x12DF74 (A/C idle-up target); FD10.10/FD10.7 in the idle state machine
`idle_control` 0x12DA94 / 0x12D18E / `idle_air_ac_ramp` 0x12D726; FDD2.0 changes the fan idle-up values (cal 0x164 instead
of 0x166, §3.3).

### 2.6 What happens when pin 18 is driven (this calibration)
* **A/C never switched on since power-up/reset (FDD2.0 = 0): nothing.** 0x11EE2C does not read ch10, E2FC = 0,
  DTC 0x13 is actively cleared. Any voltage (0 V, 5 V, ground) has no effect.
* **After the A/C has been on once (FDD2.0 = 1, stays set until the next init):**
  * **0 V / switched to ground** (< 0.15 V): DTC 0x13 "low"; E2FC frozen at last value, then 0 when the fault is
    confirmed → low-pressure cut → compressor off; fan stage 0; no idle-up from pressure.
  * **5 V** (> 4.75 V): DTC 0x13 "high"; same freeze-then-zero behaviour (no high-pressure action, since the value
    is not used once in fault).
  * **0.2–4.7 V**: read as pressure: ≥ 1.63 V fan stage 1, ≥ 1.76 V A/C idle-up target (FD68.13), ≥ 2.55/3.33 V
    fan high, ≥ 3.86 V compressor cut after delay; < 0.44 V compressor cut. Effects mostly only while A/C is on.
* Reusing pin 18 as another input: the A/C path cannot be reused without a patch. The clean hook is **0x11EE2C**
  (read `0xF9A0 & 0x3FF` directly, independent of FDD2.0/cal 0x013F bit 1) or a new task reading 0xF9A0; the stock code
  will log DTC 0x13 for < 0.15 V / > 4.75 V if FDD2.0 ever becomes set, so a switched signal should sit in 0.5–4.5 V
  (e.g. two resistor levels) or the A/C pressure option must be disabled (cal 0x013F bit 1 = 0; then the fan / cut logic
  falls back to the non-sensor branch).
* Verify physically that pin 18 is AN10 (P5.10) before relying on it (med).

---------------------------------------------------------------------------------------------------------------

## 3. Idle speed control

### 3.1 Actuator: stepper motor (high)
* Step ISR **CC19 `idle_stepper_isr_cc19` 0x116952**: current position **0xE786** `idle_stepper_pos` (redundancy copies
  0xE787 = +1, 0xE788 = +2, checked, trap 0x190 on mismatch), target **0xF6D8** `idle_stepper_target`, max position
  0xCC (204 steps). Phase index 0..3; the phase byte 0xF6F5 is sent over SSC (request FDB0.13, CS P6.5) to the
  output-driver/stepper chip. Step period via CC19 compare increment (0x1388 = 5000 ticks).
* Positioning state machine **`idle_stepper_position` 0x1190EC** (16 ms hook; state 0xF894: 0 run, 1/2 park/hold,
  3 re-reference; cal 0x34F0/0x34F1/0x34F2/0x34F6; flags FD50.11/.12, FD52.2..5): target `F6D8 = f(F890)`,
  F890 = `idle_actuator_cmd`.

### 3.2 Control (med)
* Top: **`idle_control` 0x12DA94** (task 6, 0x1393F4). State **0xE3D8** `idle_state`: 0 = not running / start,
  1 = idle closed loop (closed throttle FD68.5 and RPM near target, bands cal 0x104A..0x104F), 2 = off-idle / dashpot.
  Sub-state 0xE3DA in `idle_closed_loop_state` 0x12DD92 (cal 0x1050/0x1051). Dashpot/hold timers 0xE047 (cal
  0x1045/0x1046/0x1047), 0xE024 (cal 0x1048), 0xE048 (cal 0x1049). FD26.7 = idle closed loop (also selects the E3
  after-start trim sets, §6); FD26.10 = air command below cal 0x2CD4.
* **Target idle speed 0xE13D `idle_target` (RPM/16)**, 0xE13E = /32, 0xE3DC = RPM, computed in **`idle_target_rpm`
  0x12DF74** (job 2, 128 ms, 0x13951C):
  `E13F = curve 0x1078(coolant)` (or 0x1089 if FD1E.5), minus the after-start term 0xE142 (`fuel_afterstart_idle_term`
  0x137DEA), max with: A/C idle-up ramp 0xE141 → cal 0x1072 = 53 (848 rpm) when FD68.13 (ramp step cal 0x1075 = 1 every
  cal 0x1074 = 8 ticks), minimum floor cal 0x106E = 47 (752 rpm) (cal 0x106F = 54 / 864 rpm when power-steering FD68.2
  and coolant ≤ cal 0x1077 = 160 = 60 °C), battery term cal 0x10C4 − 0xE6F9, 0xE21F, 0xE2AD, 0xE143 (decel ramp, cal
  0x10C6..0x10C8), 0xE25C, and cal 0x1076 = 56 (**896 rpm**) when the MAP fault is confirmed (FD8C.13 && FDDA.13).
  **Curve 0x1078 (rpm vs coolant −40…+120 °C, E3): 1200 1200 1152 1104 1056 1008 976 928 880 848 800 752 752 752 752
  784 816** (E2 starts 1248 1248 1200 1152 1072; from point 5 on identical).
* **Air feed-forward 0xE3C2 `idle_air_ff`** (`idle_air_feedforward` 0x12D18E): coolant curves 0x0F42/0x0F4D + IAT curve
  0x0F63 + `fuel_afterstart_idle_air` 0x137B70 + A/C (0x0F6C / 0x0F75 / 0x0F7E / 0x0F99, pre-engage ramp counters
  0xE137/0xE138/0xE139) + 0xE5BA + 0xE51C + 0xE516 + **fan load 0xE344** + 0xE53E + **adaptive offset 0xE7CE** − 0xE346,
  × (1 + curve 0x0F58·E7F8/8192).
* **Command 0xE3D4 `idle_air_cmd`** (`idle_air_command` 0x12DEDA) = E3C2 + E3C8 + E3C6 + E3D6, `E3D6 = E3C0 (integral)
  + P(error 0xE47A, + 0xE3C4)`; fallback (FD1E.15): curve 0x2CD6(RPM index 0xE13C, all 0 here). → 0xE3BC / **0xF890**
  (`idle_step_state_machine` 0x12C798 (jump table prog 0x55EC) / `idle_actuator_cmd` 0x12CAF2, also stepper diagnosis
  0xE6F6-0xE6F8, test modes cal 0x014F).
* Adaptation **`idle_adaptation` 0x12D880** (job 8, 4 s): learns 0xE7CE when idling warm (coolant > cal 0x1015 = 184 =
  75 °C) and stable, not with A/C/power steering/fault flags; gains cal 0x1016/0x1017, limits cal words 0x2CCE/0x2CD0
  (0xF200 / 0x0C00), stored via `nv_write_u16_cs` 0x13EA8A.
* Idle advance 0xE140 (`ign_idle_advance_calc` 0x12E1F6): min(cal 0x10C2, (E13D − E13F)·cal 0x10C3>>8) + curve
  0x109A(coolant) [+0x10A5] + A/C curve 0x10B0/0x10B9(E076) − 0xE220 − 0x137D40 (`ignition.md` §2.2).

### 3.3 Idle-up sources
A/C: FD10.10 pre-engage, E076 curves, target 0xE141/cal 0x1072, `idle_air_ac_ramp` 0x12D726 (job 6, 512 ms). Fans:
0xE344 `fan_idle_load` = (high fan: cal 0x164 = 40 with FDD2.0, else cal 0x166 = 5; low fan: cal 0x163 = 10 / cal 0x165 = 5;
+ cal 0x167 = 9 for 63 × 16 ms after switch-on, timer 0xE05A) << 6, only while the fan runs (FD14.14). Power steering
switch (P2.9 → FD68.2): floor cal 0x106F, adaptation inhibited. Cabin blower (P2.8, probable, §4.3.1): air step
0xE516, floor 0xE21F, idle spark offset 0xE220, adaptation inhibited. Battery: cal 0x10C4 − E6F9.

---------------------------------------------------------------------------------------------------------------

## 4. Auxiliary outputs and inputs

### 4.1 Output driver (SPI) (high for mechanism)
Output image **0xFDB6** `out_driver_image` (E2 0xFDB4) is sent nibble-wise (`0x2n,0x3n,0x4n,0x5n`, trailer 0xBF, frames
0xF740..0xF744, length 0xF74D) over SSC (chip selects P6.2, P6.3, P6.5; builders `out_diag_ch_bit9_spi_send` 0x116F0E …
`hw_spi_out_build` 0x117C5E). Logical requests **FD6C.x** (E2 FD70.x) are copied to FDB6 bits by small routines that
also honour actuator-test owner bits (FD32) and request/freeze shadow bits (FD5A). Only bits 8-14 are written.

| FDB6 bit | Request | Function | Routine | Conf |
| --- | --- | --- | --- | --- |
| 8 | FD6C.9 | coolant over-temperature warning lamp: bulb check E008 = cal 0x151 (23 × 128 ms ≈ 2.9 s) at key-on (cal 0x013B bit 7 = 1); on > cal 0x152 + cal 0x161 = 252 (117.5 °C), off ≤ cal 0x152 + cal 0x162 = 249 (115.6 °C) | `lamp_coolant_keyon` 0x125918 / `lamp_coolant_logic` 0x125C82 → `lamp_coolant_output` 0x11FF30 | med |
| 9 | FD6C.10 | **lamp output, most likely the MIL (check-engine lamp) — active in E3** (cal 0x013B bit 6 = 1; E2 0x033E bit 6 = 0 kept it off). Steady when FD38.15, flashing (3-call toggle) when FD3A.0, forced on while the counter 0xE015 runs (loaded with cal 0x1670 = 24 at key-on by `ign_altmode_arm` 0x12FE8E; 0xE015 lies in the 128 ms timer group 0xE000..0xE01C, so ≈ 3 s, med) and RPM < cal 0x2E52 (0xFFFF); off when FD68.7 is clear. Same state 0/1/2 published in F68E (CAN). Mode-04 clear (0x1247CE) clears FD6C.10 and FDB6.9; OBD PID 01 MIL bit reads FD6C.10 | `aux_output_fdb4_9_gate` 0x12FEA0 (skipped if cal 0x0150 bit 0) → `aux_output_fdb4_9` 0x12FEFC (job 2); `ign_altmode_state_calc` 0x12FEB2 | med (MIL) / high (code) |
| 10 | FD6E.10 | **A/C compressor clutch relay** | `ac_clutch_output` 0x11EFB2 | high |
| 11 | FD6C.15 | **main relay (power latch)** — on at key-on `pump_keyon_prime` 0x128A88, off at shutdown (0x128B62 via `main_relay_off_wrap` 0x128AEA) | `main_relay_output` 0x11FF68 | med |
| 12 | FD6C.14 | **fuel pump relay** — prime 0xE00A = cal 0x7E2 at key-on, then 8 while turning; RPM flag cal 0x7E1 (512 rpm) | `pump_relay_output` 0x11FF4C / `pump_relay_logic` 0x128AF0 | high |
| 13 | FD6C.13 | **cooling fan low speed** | `fan_output` 0x11FEEE | high |
| 14 | FD6C.12 | **cooling fan high speed** | 0x11FEEE | high |

### 4.2 Cooling fans (`fan_control` 0x125954, state 0xE0C8) (high)
Job 3 (256 ms). Option cal 0x013B bit 7 = 1. Thresholds (coolant byte, °C = 0.625·b − 40), values identical to E2:
* Running: 0x30 off → 0x60 (delay cal 0x15C = 2 × 64 ms) → 0x50 **low fan when coolant ≥ cal 0x152 = 220 (97.5 °C)** or A/C
  fan request FD10.3 or coolant fault FD8C.11; off below 220 − cal 0x155 = 215 (94.4 °C) after cal 0x15B = 3 × 64 ms;
  **high fan when coolant > 220 + cal 0x15D = 226 (101.3 °C)** or FD10.4, off ≤ 220 + cal 0x15E = 223 (99.4 °C);
  overheat FD14.13 (A/C cut) on > 220 + cal 0x15F = 248 (115 °C), off ≤ 220 + cal 0x160 = 240 (110 °C).
* After-run (engine just stopped): fan on if coolant ≥ cal 0x153 − cal 0x156 = 221 (98.1 °C) or FD8C.11; else monitor
  window E055 = cal 0x157 (12 × 16.4 s); in it coolant ≥ cal 0x153 = 227 (101.9 °C) starts the fan for at most
  E056 = cal 0x159 (38 × 16.4 s ≈ 10.4 min); stop below cal 0x154 = 218 (96.3 °C).

### 4.3 Digital inputs (`io_debounce_p2_inputs` 0x117F1E, med)
P2 debounced twice 10 T1 ticks apart into **0xFDB8** (mask 0x3A8; P2.7, P2.8 inverted), at init and every 4 ms:
P2.3 = **A/C request** (byte 0xE087), P2.5 → FD68.1 (gear/N-V map gate, unknown switch), P2.8 → FD68.3 (**load input,
most probably the cabin blower "on" signal from the climate panel**, §4.3.1), P2.9 → FD68.2 (**power-steering pressure
switch**) / FD68.8 (inverted). P2.7 has no consumer.

#### 4.3.1 P2.8: idle load input, probably the cabin blower (code high, identity med)
`cool_output_ramp_sm` 0x137EFE (task 6, 16 ms; the name is historical, the function is an idle load handler):
- FD68.3 = FDB8.8 (inverted in the debounce: **active = pin pulled low**). FD42.3 = FD68.3, forced 0 while coolant
  E253 < cal 0x1BFB = 56 raw (≈ −5 °C). Edge code 0xE518 from FD42.3 / previous FD42.4: 0 switched on, 1 on, 2 switched
  off, 3 off.
- **Idle air step** 0xE516 (read by `idle_air_feedforward` 0x12D18E): switch-on cal 0x1BF3 = 50, held on cal 0x1BF4 =
  38 (FD4A.11 set: cal 0x1BF6/0x1BF7 = 60/50), after switch-off cal 0x1BF5/0x1BF8 = 0 for timer cal 0x1BFA; × 64.
- **Idle speed floor** 0xE21F: loaded with cal 0x1BEE = 47 or cal 0x1BEF = 53 (by FD1E.5) at switch-on; `idle_target_rpm`
  0x12DF74 uses max(target, E21F) (47/53 × 16 = 752/848 rpm, the warm idle and the A/C floor); decays by curve cal 0x1BF0
  every cal 0x1BF2 passes.
- **Idle spark offset** 0xE220: ramped toward curve cal 0x1BFC(coolant) (tick cal 0x1C05 = 7), subtracted in
  `ign_idle_advance_calc` 0x12E1F6.
- **Idle learning inhibited**: `idle_adaptation` 0x12D880 (0x12D8F2) and `idle_actuator_cmd` 0x12CAF2 (0x12CC48) skip
  while FD42.3, E21F or E220 is non-zero, next to the same check of the power-steering switch FD68.2.
- Latch FDD4.12 → FD76.3 (LID 0xA3) once the input has been seen.

This is the anticipation of a switched load (air, floor, spark, no learning), the same treatment as A/C and power
steering. The L90 service manual (62C "Tablou de comandă: Branșare", climate panel connector) lists exactly one
panel-to-ECU signal besides the A/C request: **A4 "Informație GMV viteză 0" → injection ECU (not on K9)**, with **A5 =
A/C request** (→ P2.3), A6 ground, A7 position lamp, **B1 + accessories** (the A/C button is not fed through the blower
switch), B2-B5 blower speeds 1-4 → resistor box, B6 + blower motor. P2.8 is the only live digital input left that acts
as a load signal (P2.5 feeds only the dormant FD4A.12, P2.4/P2.7 are capture inputs), so **P2.8 = panel A4 (med)**.
Polarity: the code treats "pin low" as load on. **The A/C compressor logic does not read P2.8**: nothing in the firmware
blocks the compressor when the blower is off. Check on the car: LID 0xA3, warm idle, blower off ↔ speed 1-4, FD68.3
must follow (FIRMWARE §18 item 17).

### 4.4 Vehicle speed (med)
Wired VSS on **P2.6 / CC6** (`isr_cc6_speed_capture` 0x116830): edge counter 0xF6F8/0xF6F9, mean pulse period over
8 edges `crank_cc6_period` 0xF8CE and engine reference `crank_cc6_eng_ref` 0xF8D0. `vss_speed_calc` 0x13C884 (active
because cal 0x013E bit 6 = 0; called by `vss_gear_task` 0x13C596) → `vss_speed_raw` 0xE2B2 = 0x0298·256/F8CE (dividend
cal word 0x348A = 0x0298, minimum period cal 0x3488), **`vss_speed` 0xE2AF = vehicle speed km/h** (slew-limited by curve
0x222A), 0xE2B0 = N/V ratio, DTC 8 (`vss_plausibility` 0x13C744, cal 0x220A-0x2211, curve 0x2212).
Alternative network speed (cal 0x013E bit 6 = 1): message object 4 (handler `can_rx_vehicle_speed` 0x11B6F4) → 0xF7BE
(0.01 km/h) → `vss_network_speed` 0x12A98C → E2AF = F7BE/100, E2B0 via 0x13C5AA. In E3 0x12A98C is called every 32 ms by
`os_job0_32ms` but returns at once because of the option bit (answers the E2 open question 4). Its new head (former
E2 network/immobilizer pre-processing) is documented only at stub level.

### 4.5 Other
* P7.4 driven by `isr_cc28_dash_output` 0x116382: counted pulse burst (counter 0xF8D6, FD64.14) or PWM with high/period
  from 0xE3A8/0xE3AA (gauge values) or 0xE3AE/0xE3AC (calibrated defaults) — a dashboard gauge output (tacho or
  temperature) (med).
* P7.3 driven by 0x13CB3C from the dormant alternate-map switch (`ignition.md` §3) (low).
* Key-on detection from ch13 (FD5C.9), battery undervoltage history from ch8 (0xF912-0xF920).

---------------------------------------------------------------------------------------------------------------

## 5. Open questions
1. Physical pin ↔ AN channel mapping (pin 18 = AN10 assumed from the A/C pressure code).
2. E2FC engineering unit (0.1 bar?). MAP kPa is now given by the OBD PID formula (§1.5); confirm on the car.
3. ch12 signal; P2.5 input; P2.8 = cabin blower (med, §4.3.1, confirm on the car); load on FDB6.9 (MIL assumed) and
   P7.4 gauge.
4. Meaning of FD4A.11 (also used by the idle-spark band and the idle closed-loop sub-state).
5. CC26 tick: 250 T8 ticks at 4 µs = 1 ms (high, `../questions/q_units.md` §6); the ADC scan runs every 1 ms.

## 6. E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
| --- | --- | --- | --- | --- |
| ADC scan buffer | 0xF996..0xF9B5 (ch n at 0xF9B4 − 2n) | 0xF97A..0xF999 | relocation +0x1C | high |
| ADC descriptors | prog 0x56B0, 0x6134..0x63AC | 0x53CE, 0x5E4A..0x60C2 | moved +0x2E2/+0x2EA, contents identical → **no scaling change** | high |
| Sensor RAM | E252/E253 (IAT/coolant), E29A/E29B/E29C/E29D/E29E, E59E, E2FC, E2AF/E2B0 | E224/E225, E26C/E26D/E26E/E26F/E270, E56C, E2CC, E281/E282 | relocation | high |
| A/C flags | bytes 0xE077..0xE092 | FD10.11..FD12.15, FD14.0..2 | storage only | high |
| A/C state / timer | 0xE086 / 0xE085 | 0xE07A / 0xE079 | relocation | high |
| A/C fan-stage thresholds | cal 0x2A30..0x2A36 = 110/180/240, hyst 40 | cal 0x2512..0x2518 = 110/210/230, 20 | stage 2 earlier (2.55 V), stage 3 later (3.33 V), wider hysteresis | high |
| A/C cut-off RPMs | cal 0x06D/0x074/0x075/0x088 = 6592/5952/5952/640 rpm | cal 0x26D/0x274/0x275/0x288 = 7008/5472/6208/608 rpm | retuned; also cal 0x063, 0x065, 0x072, 0x081 | high |
| Cold idle target | cal 0x1078 | cal 0x127B | first 5 points 48..16 rpm lower (1200 vs 1248 at −40 °C) | high |
| FDB6.9 lamp (MIL) output | cal 0x013B bit 6 = 1, 0x12FEA0..0x12FEFC | cal 0x033E bit 6 = 0 | driven in E3 (EOBD MIL), always off in E2 | high (code) / med (MIL) |
| Downstream O2 heater / ch1 feedback | cal 0x013B bit 1 = 1, 0x13198A | cal 0x033E bit 1 = 0 | heater 2 driven and diagnosed (fault 0x2B) in E3 | high |
| Downstream O2 (ch5) diagnosis | cal 0x15B0..0x15B6 | cal 0x1672.. (thresholds 0xFF/0x00) | enabled in E3 (`../port/findings_g.md`) | high |
| Output image / shadows / test bits | FDB6 / FD5A, FD58 / FD32 | FDB4 / FD5E, FD60 / FD36, FD38 | relocation | high |
| Output routines | 0x11FEEE, 0x11FF30, 0x11FF4C, 0x11FF68 | 0x126330, 0x126372, 0x128E12, 0x128E2E | moved into one group, code identical | high |
| Network speed routine | 0x12A98C, called by `os_job0_32ms` | 0x12ADC0, no direct caller | now scheduled, but gated off by cal 0x013E bit 6 | med |
| Idle stepper ISR | 0x116952 | 0x11698C | relocation only | high |

## 7. Corrections to the E2 document
1. §1.3: the O2 channels are swapped: **ch7 (0xF98A) = upstream / control sensor → E15E**, **ch5 (0xF98E) = downstream
   / catalyst-monitor sensor → E15D** (`re/e2/questions/q_io.md` §1; E3 code 0x13143A confirms).
2. §1.3: ch0/ch1 are the two O2-heater feedback channels and ch12 (0xF980) is the option-gated threshold input of the
   alternate spark map (q_io §2), not "unknown".
3. §1.5 / §4.2: fan-on threshold is cal 0x355 = **220 (97.5 °C)**, not 218 (96 °C) (218 is cal 0x357, the after-run
   stop value); high fan > 226 (101.3 °C), overheat > 248 (115 °C), coolant lamp on > 252 (117.5 °C) (cal 0x355 + 0x364 = 32).
4. §1.5: temperature scale 0.625·raw − 40 is **high** confidence, not med: the OBD PIDs 0x05/0x0F send round(raw·5/8)
   (0x124F5E), with A − 40 °C by definition.
5. §1.5: "MAP has no kPa": OBD PID 0x0B (0x124FA8) reports kPa = round(E26F·92/256) + 10 (see `q_units.md` §2).
6. §3.1: the stepper "phase table prog 0x44F0" was a decompiler artefact (no program-table read in the ISR body);
   the positioning state machine uses cal 0x2F86/0x2F87/0x2F88/0x2F8C ("0xAF87/0xAF88/0xAF8C" were file offsets).
7. §3.2: idle adaptation uses coolant > cal 0x1218 and limits cal 0x27B0/0x27B2 ("0x9218/0xA7B0/0xA7B2" were file
   offsets).
8. §3.2: the MAP-fault idle floor is **cal 0x1279 = 0x38 (56 = 896 rpm)**, not 0xA0; 0xA0 is cal 0x127A, the
   coolant threshold (60 °C) of the power-steering floor.
9. §4.1: FDB4.9 is not "maybe O2 heater"; it is a lamp driver (most likely the MIL), disabled in E2 by cal 0x33E bit 6.
