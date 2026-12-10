# Sensors / ADC, idle speed control, A/C, auxiliary outputs

Firmware: EMS3132 S110140011A (E2). Static analysis only. Confidence: **high** = read directly from code and
cross-checked; **med** = consistent reading of the code, meaning inferred; **low** = guess.
Cal offsets are calibration offsets (flash 0x108000 + off). "prog 0xNNNN" = program flash 0x110000 + (NNNN − 0x4000).

---------------------------------------------------------------------------------------------------------------

## 1. ADC hardware usage

### 1.1 Scan conversion (high)
* Init `0x11795E` (from app init 0x118576): PEC channel 0 source `SRCP0 = 0xFEA0` (ADDAT), destination
  `DSTP0 = 0xF97A`, `PECC0 = 0x02FF` (word transfer, increment destination, count 0xFF = continuous, no interrupt),
  `ADCIC = 0x78` (ILVL 14, GLVL 0 → PEC channel 0), `ADEIC = 0x67`, `ADCON = 0x02AF`
  (ADCH = 15, ADM = 2 auto-scan single, ADST, ADWR).
* The scan runs channel 15 down to 0. Each result is moved by PEC to `0xF97A, 0xF97C, …` (post-increment).
* Every system tick the CC26 handler **`0x11614C`** (CC26 compare + 250 timer ticks; same ISR sets the OS tick
  flag FD5A.8) resets `DSTP0 = 0xF97A` and restarts the scan (`ADCON = 0x02AF`), stores T1 in 0xF9A0.

**Result: ADC channel n is at RAM `0xF998 − 2·n`** (not 0xF980 + 2n as CONTEXT.md guessed). Proof: the
injected-conversion table (below) converts channel 9 synchronously with the crank for MAP, and the MAP scan slot
read everywhere is 0xF986 = 0xF998 − 18; channel 2 is injected into 0xF906 and its scan slot 0xF994 is never read;
slots of ch14/15 (0xF97C/0xF97A) are never read. Results are 10-bit (`& 0x3FF`; bits 12-15 hold the channel number).

### 1.2 Injected (crank-synchronous) conversions (high)
`ADEINT` handler **`0x1140D2`** (vector 0x29) does channel injection. Request mask `0xF99E` (bit 15 down);
`prior` selects the request, table **prog 0x4600** (`[ADDAT2 channel word, destination pointer]`):

| req bit | channel | destination | set by |
| --- | --- | --- | --- |
| 15 | 9 (MAP) | 0xF910 | crank/cam CAPCOM ISRs 0x1136E8, 0x113B6C, 0x113C0E, 0x113D8C |
| 14 | 2 (knock integrator?) | 0xF906 | CC0 ISR 0x1164EC (at 0x116762) |

### 1.3 Channel map

| ch | RAM | Signal | Processing / consumers | Conf |
| --- | --- | --- | --- | --- |
| 0 | 0xF998 (snap 0xF90A) | probably O2-heater / output-stage feedback 1 | snapshot in CC26 ISR; 0x1315AC ratio vs battery (desc 0x5E88, inverted) → 0xE420, DTC 0x29 | low |
| 1 | 0xF996 (snap 0xF90C) | probably O2-heater feedback 2 | 0x1315AC | low |
| 2 | 0xF994 / inj 0xF906 | knock integrator output (per cylinder) | injected at window end (CC0 ISR); 0x12E90C/0x12F738 per-cylinder noise filter 0xE3D0, learned per-cyl 0xE687 | med |
| 3 | 0xF992 | ignition coil feedback (primary/flyback sense) | trap ISR 0x115B18, sampled around P2.1/P2.2 coil edges → 0xF954/0xF956/0xF958 | med |
| 4 | 0xF990 | **Throttle position sensor** | 0x13AD82 (init), 0x13B4B8, 0x13B164; desc prog 0x607C → 0xE26D; raw/4 → 0xE270; DTC 3 | high |
| 5 | 0xF98E | **Upstream O2 sensor** (switching) | 0x13105C, desc 0x5E5C → 0xE15D (= raw/2, ~9.8 mV/bit); DTC 0x11. (desc 0x5E6E alternative if cal 0x340.0=1) | med |
| 6 | 0xF98C | **Coolant temperature** | 0x138CD6, desc prog 0x6048 (curve 0x2E68) → 0xE226 → ramp → 0xE225; DTC 4 | high |
| 7 | 0xF98A | second O2 sensor (downstream?) | 0x13105C, desc 0x5E4A → 0xE40E → 0xE15E/0xE15F | low |
| 8 | 0xF988 | **Battery / ECU supply voltage** | CC26 ISR: 4-sample average → 0xF99A, undervoltage history 0xF8FE..0xF904 (thresholds raw 0xD5 = 6.0 V, 0x163 = 10.0 V); 0x117FC0 waits at power-up until ≥ 6 V; 0x13B730 desc 0x60B2 → 0xE56C (V·2048) → 0xE564/0xE280 | high |
| 9 | 0xF986 / inj 0xF910 | **MAP (load)** | 0x117984/0x1179CC (3-sample sum), desc 0x6094 → 0xE560 → 0xE26C / 0xE26F; DTC 2 | high |
| 10 | 0xF984 | **A/C refrigerant pressure sensor (pin 18)** | 0x120CCA, desc 0x53CE → 0xE2CC; DTC 0x13 | high (function) / med (pin) |
| 11 | 0xF982 | **Intake air temperature** | 0x138BF4, desc 0x5FE2 (curve 0x5FA0) or 0x6036 (curve 0x5FF4, cal 0x340.1: **set in E2 and the car**, so 0x5FF4 is the one used) → 0xE227 → 0xE224; °C = 0.003125·curve − 55; DTC 5 | high |
| 12 | 0xF980 | thresholded analog input (2.25 V, hysteretic), high/low time counters 0xE0F7..0xE0FA: information from an LPG ECU (DDT2000) | 0x12B43E (gated by cal 0x338.2 = 1) → FD62.3, FD26.9/.B/.D/.E/.F | high (name) |
| 13 | 0xF97E | **Ignition-switch (key) voltage** | CC26 ISR: FD62.4 = key on (≥ raw 0x8E = 4.0 V, debounce 8/6 ticks); 4-sample avg 0xF99C → 0x13B730 → 0xE568 | med |
| 14 | 0xF97C | unused | — | high |
| 15 | 0xF97A | unused | — | high |

There is no knock ADC channel apart from ch2: the knock chip is configured over SSC.

### 1.4 Sensor descriptor / conversion routine `0x12B13A` (high)
`adc_convert(desc, raw, out)` with a 16-byte descriptor in program flash:
```
+0 ptr min-limit (word)   +2 ptr max-limit (word)   +4 ptr offset (s8)   +6 ptr gain (u8)
+8 offset mult (u8)       +9 gain mult (u8)          +10 flags           +11 k (u8)
+12 ptr curve data (word, 0 = none)                  +14 ptr curve axis
x = flags.0 ? k·1023 − raw : raw
v = ((x − off·m8·k) · gain·m9 >> 4) / k   (0xFFFF on overflow); if curve: v = curve(v)
out[0] = raw, out[1] = v, out[2] = status: 1 = below min, 2 = above max (compares raw, or v if flags.1)
```

| Desc | Sensor | v | limits (status) |
| --- | --- | --- | --- |
| 0x53CE | A/C pressure ch10 | raw·64 | v < 1966 (raw ≤ 30, < 0.15 V) → 1; v > 62258 (raw ≥ 973, > 4.75 V) → 2 |
| 0x607C | TPS ch4 | raw·64 | < 1280 (raw < 20, 0.1 V); > 64256 (raw > 1004, 4.9 V) |
| 0x6094 | MAP ch9 (3-sample sum) | raw·64 | none (MAP is checked by plausibility in 0x13AF90) |
| 0x6048 | coolant ch6 | curve 0x2E68 (axis 0x2E24) of (1023 − raw) | curve output < 1598 or > 62339 |
| 0x5FE2 / 0x6036 | IAT ch11 | curve 0x5FA0 / 0x5FF4 of inverted raw | same limits (cal 0x2E1C/0x2E1E) |
| 0x5E4A / 0x5E5C | O2 ch7 / ch5 | raw·128 | none |
| 0x60B2 / 0x60C2 | battery ch8 / key ch13 (4-sample avg) | raw·57.75 = volts·2048 | none |

### 1.5 Scalings and limp values
* **Coolant 0xE225 / IAT 0xE224**: `E226 = (curve − 4800)/200`, `E22B = (curve − 4800)/320`.
  T(°C) ≈ **0.625·raw − 40** (med: the idle-speed curve 0x127B becomes flat at 752 rpm from raw 176 = 70 °C, and the fan
  thresholds land on 96/100 °C). Coolant moves 1 count per call towards 0xE226 (filter); on fault (DTC 4) it uses IAT
  (if IAT is OK) or cal 0x1D13 = 96 (20 °C), then a warm-up model ramps towards cal 0x1D12 = 208 (90 °C) with
  step cal 0x1D14. IAT fault (DTC 5): uses coolant limited to cal 0x1D10 = 144 (50 °C), or cal 0x1D11 = 96 (20 °C).
* **TPS**: 0xE26D = raw/4 (0x80 on fault). Learned closed-throttle position **0xE6C1** (min-tracking in 0x13B164,
  limited to cal 0x224E = 63, back-off step cal 0x224F). **0xE26E** = E26D − E6C1 (relative opening); on TPS fault
  with MAP fault it is replaced by curve 0x2271(RPM). Flags: **FD6C.5 = idle/closed-throttle switch**
  (E26D ≤ E6C1 + cal 0x2253 = 2, off at + cal 0x2250 = 2 more), **FD6C.6 = wide throttle** (E26E > cal 0x225A = 158,
  hyst. cal 0x2259 = 6), **FD4E.12 = full load** (E26E > curve 0x225B(RPM)).
* **MAP**: E26C = raw/4 (0–255 ↔ 0–5 V). Fault (DTC 2, plausibility vs. cal 0x2237/0x2239): E26C = 255 − E7F8.
* **Battery**: 0xE56C = V·2048 (1 count of ch8 = 28.2 mV, full scale 28.9 V); thresholds 6 V/10 V/4 V in the ISR.
* DTC present / confirmed bits (from 0x12A1A4 tables prog 0x6132/0x616E): code 2 MAP FD90.13/FDDA.13, 3 TPS
  FD90.12, 4 coolant FD90.11, 5 IAT FD90.10, 8 vehicle speed FD90.7, 0x11 O2 FD92.14, **0x13 A/C pressure
  FD92.12 / FDDC.12**, 0x14 FD92.11, 0x29 FD94.3.

---------------------------------------------------------------------------------------------------------------

## 2. A/C (pin 18) — main result

### 2.1 0xE282 is NOT the A/C pressure (refuted, high)
0xE282 is written by 0x13BA68 / 0x13BD42 / 0x13BC02 / 0x13B89A and is the **engine-speed / vehicle-speed ratio
(gear indicator)**: `E28D = RPM·cal 0x22EF / speed` filtered → `E282` (0xFF = stopped / invalid), or in the
wired-VSS path `E282 = f(VSS period 0xF8B4)`. It is used by the A/C cut-off logic, overrun fuel cut (0x129A26)
and ignition. FD50.0 (dormant spark map 0x07BB) = option cal 0x33A.7 && FD6C.1 (= digital input P2.5) &&
(E282 > cal 0x22ED || VSS fault) — a gear-ratio dependent map, not A/C.

### 2.2 Input chain (high)
1. **A/C request** = digital input **P2.3** (debounced into FDB6.3 by 0x117F58, mask 0x3A8, P2.7/P2.8 inverted)
   → FD12.9 → FD12.10 = request permitted (ignition on FD6C.7, not FD2C.6, not FD20.10/.11/.12) (0x120290).
2. After delay cal 0x295 (0xE032 = 32 ticks) **FD6C.15 = A/C on** (FD10.5 pulse on the rising edge).
3. **Pressure, ch10 (0xF984)** read by **`0x120CCA`** only if **cal 0x342.1 = 1** (it is) **and FDD2.0 = 1**.
   FDD2.0 is set in 0x120290 when FD6C.15 is set and is cleared only by the reset/init routine 0x1382C8 → 0x1200A2.
   So **pin 18 is ignored (E2CC = 0, DTC 0x13 cleared) until the A/C has been switched on once.**
4. `E2D2 = raw·64`; if valid: `E2CC = max(0, E2D2 − 2359) / 172`, `E2CE = E2CC/2`.
   → **E2CC ≈ (V_pin − 0.18 V) · 76.1** (probably 0.1 bar units, not verified). DTC 0x13 on < 0.15 V or > 4.75 V;
   during a fault E2CC keeps its last value until the fault is confirmed (FDDC.12), then E2CC = E2CE = 0.

Thresholds in volts (V = 0.180 + 0.01314·E2CC):

| Cal | Value | Volts | Use |
| --- | --- | --- | --- |
| 0x24E6 / +0x24E8 | 20 / 10 | 0.44 V (on) / 0.57 V (off) | low-pressure compressor cut FD12.4 |
| 0x24EA / −0x24EC | 280 / 60 | 3.86 V (on, after delay cal 0x269) / 3.07 V (off) | high-pressure compressor cut FD12.5 |
| 0x2512 / 0x2514 / 0x2516, hyst 0x2518 | 110 / 210 / 230, 20 | 1.63 / 2.94 / 3.20 V, 0.26 V | fan stage E07D = 1 / 2 / 3 |
| 0x251A / 0x251C | 120 / 90 | 1.76 / 1.36 V | FD6C.13 "A/C high load" (idle-up) |
| 0x2524 / 0x2526 | 1966 / 62258 (×1/64 raw) | 0.15 / 4.75 V | DTC 0x13 limits |

### 2.3 Fan request from pressure (0x1200A8, med)
With A/C on (FD6C.15 or FD6C.13): stage 3 → FD10.3 + FD10.4 (fan low + high) for timer cal 0x29A; stage 2 → both
fans below cal 0x298 = 60 km/h, low fan 60–70 km/h (cal 0x299); stage 1 → low fan below 45 km/h (cal 0x297);
stage 0 → low fan below 30 km/h (cal 0x296) unless the pressure fault is confirmed. A/C off → no request.
(Path for cal 0x340.5 = 1, A/C by network values 0xF89A/0xF898, is inactive here.)

### 2.4 Compressor cut-off (0x1205DE) and clutch state machine (0x120926) (med)
FD10.15 (cut) = any of: FD10.12 RPM > cal 0x26D (7008 rpm), FD12.2 RPM > cal 0x275 after delay, FD10.13 high
compressor torque E078 > cal 0x262 at low RPM/speed/N-V, FD12.3 acceleration (E282 > cal 0x279, speed < cal 0x278,
RPM < cal 0x27A, E26E > cal 0x27C, E078 > cal 0x27D), FD12.8 RPM < cal 0x288 (608 rpm), **FD12.4 low pressure**,
**FD12.5 high pressure**, FD24.12. Separate block FD12.0 = FD10.11 (coolant/RPM/load or coolant overheat FD1A.3,
cal 0x362 ≈ 113.8 °C) | FD10.14 | FD12.7 | FD12.6; FD12.1 = no engagement above cal 0x274 (5472 rpm) below 80 km/h.
State 0xE07A: 0 off → 1 pre-engage (idle-up request **FD10.10**, delay 0xE079 = cal 0x28D) → 2 on
(**FD72.10 = compressor clutch command**) → 3 release delay. FD72.10 → `0x120D6A` → **FDB4.10** (SPI output driver
channel, relay on pin of the A/C clutch). 0xE29C = state·0x10 (diagnostic).

### 2.5 Compressor torque estimate 0xE078 (0x120B60, med)
`E078 = f(E2CC·cal 0x2522, RPM·cal 0x29B, cal 0x251E/0x2520)`, clamped to [cal 0x29C = 15, cal 0x29D = 255].
Consumers: idle air feed-forward 0x12D574 (curves 0x116F, 0x1178/0x1181 or 0x118A/0x1193), idle target 0x12E5DC
(curve 0x12B3/0x12BC when FD72.10), overrun fuel-cut recovery 0x129A26 (cal 0xB4D vs 0xB49 when E078 ≥ cal 0xB57),
0x12AA50 (spark/fuel term E0EC: −E078·cal 0xD0B/RPM), cut-off decisions 0x1205DE.
Other consumers of "A/C on": FD72.10 in 0x12C4EC (curve 0x10AC minus cal 0x10B7), 0x12E5DC; FD6C.13 in 0x12E35A
(idle target); FD10.10/FD10.7 in the idle state machine 0x12DE7A/0x12D574/0x12DB0C; FDD2.0 changes the fan idle-up
values (cal 0x366/0x367 instead of 0x368/0x369).

### 2.6 What happens when pin 18 is driven (this calibration)
* **A/C never switched on since power-up/reset (FDD2.0 = 0): nothing.** 0x120CCA does not read ch10, E2CC = 0,
  DTC 0x13 is actively cleared. Any voltage (0 V, 5 V, ground) has no effect.
* **After the A/C has been on once (FDD2.0 = 1, stays set until the next init):**
  * **0 V / switched to ground** (< 0.15 V): DTC 0x13 "low"; E2CC frozen at last value, then 0 when the fault is
    confirmed → low-pressure cut FD12.4 → compressor off; fan stage 0; no idle-up from pressure.
  * **5 V** (> 4.75 V): DTC 0x13 "high"; same freeze-then-zero behaviour (no high-pressure action, since the value
    is not used once in fault).
  * **0.2–4.7 V**: read as pressure: ≥ 1.63 V fan stage 1, ≥ 1.76 V A/C idle-up target (FD6C.13), ≥ 2.94/3.20 V
    fan high, ≥ 3.86 V compressor cut after delay; < 0.44 V compressor cut. Effects mostly only while A/C is on.
* Reusing pin 18 as another input: the A/C path cannot be reused without a patch. The clean hook is **0x120CCA**
  (read `0xF984 & 0x3FF` directly, independent of FDD2.0/cal 0x342.1) or a new task reading 0xF984; note that the
  stock code will log DTC 0x13 for < 0.15 V / > 4.75 V if FDD2.0 ever becomes set, so a switched signal should sit in
  0.5–4.5 V (e.g. two resistor levels) or the A/C pressure option must be disabled (cal 0x342.1 = 0; then the fan /
  cut logic falls back to the non-sensor branch).
* Verify physically that pin 18 is AN10 (P5.10) before relying on it (med).

---------------------------------------------------------------------------------------------------------------

## 3. Idle speed control

### 3.1 Actuator: stepper motor (high)
* Step ISR **CC19 `0x11698C`**: current position **0xE786** (with redundancy copies 0xE787 = +1, 0xE788 = +2, checked,
  trap 0x190 on mismatch), target **0xF6D8**, max position 0xCC (204 steps). Phase table prog 0x44F0
  (`70 F0 B0 30` — phase bits | 0x30 enable), phase index 0..3; the phase byte 0xF6F5 is sent over SSC (FDAE.13)
  to the output-driver/stepper chip. Step period via CC19 compare increment (5000/6250 ticks).
* Positioning state machine **0x119034** (state 0xF878: 0 run, 1/2 park/hold, 3 re-reference, uses cal 0xAF87/0xAF88/
  0xAF8C): target `F6D8 = f(F874)`, F874 = idle air command.

### 3.2 Control (med)
* Top: **0x12DE7A** (task 0x1388CC). State **0xE3A8**: 0 = not running / start, 1 = idle closed loop
  (throttle closed FD6C.5 and RPM near target), 2 = off-idle / dashpot. Sub-state 0xE3AA in 0x12E178.
  Dashpot/hold timers 0xE047 (cal 0x1248/0x1249/0x124A), 0xE024, 0xE048.
* **Target idle speed 0xE124 (RPM/16)**, 0xE125 = /32, 0xE3AC = RPM, computed in **0x12E35A** (task 0x1389E6):
  `E126 = curve 0x127B(coolant)` (or 0x128C if FD24.2), minus 0x13738A decay (0xE129),
  max with: A/C idle-up ramp 0xE128 → cal 0x1275 = 53 (848 rpm) when FD6C.13 (ramp step cal 0x1278 every cal 0x1277),
  min floor cal 0x1271 = 47 (752 rpm) (0x1272 = 54/864 rpm when FD6C.2 heated-windscreen selection and cold),
  battery term cal 0x12C7 − 0xE685, 0xE1F1, 0xE27F, 0xE12A (ramp, cal 0x12C9-0x12CB), 0xE22E,
  and cal 0x1279 = 0xA0 when the MAP fault is confirmed (low: would be 2560 rpm).
  Curve 0x127B (rpm vs coolant −40…+120 °C): 1248 1248 1200 1152 1072 1008 976 928 880 848 800 752 752 752 752 784 816.
* **Air feed-forward 0xE392** (0x12D574): coolant curves 0x1145/0x1150 + IAT curve 0x1166 + 0x137110 + A/C
  (0x116F / 0x1178 / 0x1181 / 0x119C, pre-engage handled by 0xE11E/0xE120) + 0xE588 + 0xE4EA + 0xE4E4 +
  **fan load 0xE314** + 0xE50C + **adaptive offset 0xE7CE** − 0xE316, × (1 + curve 0x115B·E7F8/8192).
* **Command 0xE3A4** (0x12E2C0) = E392 + E398 + E396 + E3A6, `E3A6 = E390 (integral) + P(error 0xE44A vs 0xE394)`;
  fallback (FD24.12): curve 0x27B8(RPM). → 0xE38C / **0xF874** (0x12CB7E/0x12CED8, also stepper diagnosis
  0xE682-0xE684, test modes cal 0x352).
* Adaptation **0x12DC66**: learns 0xE7CE when idling warm (coolant > cal 0x9218) and stable, not with A/C/power
  steering/fault flags; limits cal 0xA7B0/0xA7B2, stored via 0x13DE58.
* Idle-target-related correction 0xE127 (0x12E5DC): (E124 − E126)·cal 0x12C6 + curve 0x129D(coolant)
  [+0x12A8] + A/C curve 0x12B3/0x12BC(E078) − 0xE1F2 − 0x1372E0.

### 3.3 Idle-up sources
A/C: FD10.10 pre-engage, E078 curves, target 0xE128/cal 0x1275. Fans: 0xE314 = (cal 0x366/0x368 low fan,
0x367/0x369 high fan, + cal 0x36A while timer 0xE05A) << 6. Heated-windscreen selection (P2.9 → FD6C.2, DDT2000 name): floor cal 0x1272,
adaptation inhibited. The power-steering switch is P2.8 → FD6C.3 (FIRMWARE §9.1). Battery: cal 0x12C7 − E685.

---------------------------------------------------------------------------------------------------------------

## 4. Auxiliary outputs and inputs

### 4.1 Output driver (SPI) (high for mechanism)
Output image **0xFDB4** is sent nibble-wise (`0x2n,0x3n,0x4n,0x5n`, frames 0xF740..) over SSC (chip selects P6.2,
P6.3, P6.5; driver 0x116F48 … 0x117C98). Logical requests **FD70.x** are copied to FDB4 bits by small routines that
also honour actuator-test overrides (FD36/FD38) and shadow bits (FD5E/FD60):

| FDB4 bit | Request | Function | Routine | Conf |
| --- | --- | --- | --- | --- |
| 8 | FD70.9 | coolant over-temperature warning lamp (bulb check timer cal 0x354, on > cal 0x355+0x364 ≈ 116 °C, off < +0x365) | 0x126210/0x125EA6 → 0x126372 | med |
| 9 | FD70.10 | unknown on/off output, engine running only, option cal 0x33E.6, RPM < cal 0x28EA (maybe O2 heater) | 0x12FE4A | low |
| 10 | FD72.10 | **A/C compressor clutch relay** | 0x120D6A | high |
| 11 | FD70.15 | **main relay (power latch)** — on at key-on init 0x128E80, off at shutdown 0x128EE2 | 0x128E2E | med |
| 12 | FD70.14 | **fuel pump relay** — prime 0xE00A = cal 0x9E5 at key-on, then 8 while turning; RPM flag cal 0x9E4 (512 rpm) | 0x128E12 / 0x128EE8 | high |
| 13 | FD70.13 | **cooling fan low speed** | 0x126330 | high |
| 14 | FD70.12 | **cooling fan high speed** | 0x126330 | high |

### 4.2 Cooling fans (0x125EE2, state 0xE0B0) (high)
After-run states 0x10/0x20/0x40 (engine stopped, FD1E.12 = 0, option cal 0x33E.7): fan low on if coolant ≥ cal 0x356
(227 ≈ 102 °C), for max 0xE056 = cal 0x35C. Running: 0x30 off → 0x60 (delay cal 0x35F) → 0x50 low fan when coolant
≥ cal 0x355 (218 ≈ 96 °C) or A/C fan request FD10.3 or coolant fault FD90.11; off below 0x355 − cal 0x358
(≈ 93 °C); high fan when coolant > 0x355 + cal 0x360 (≈ 100 °C) or FD10.4, off ≤ 0x355 + cal 0x361 (≈ 98 °C);
FD1A.3 overheat (> 0x355 + cal 0x362 ≈ 114 °C, off ≤ +0x363) → A/C cut.

### 4.3 Digital inputs (0x117F58, med)
P2 debounced twice 10 T1 ticks apart into **0xFDB6** (mask 0x3A8; P2.7, P2.8 inverted):
P2.3 = **A/C request** (FD12.9), P2.5 → FD6C.1 (**reverse switch**), P2.8 → FD6C.3 (**power-steering pressure
switch**, inhibits idle adaptation when warm), P2.9 → FD6C.2 (**heated-windscreen selection**) / FD6C.8 (inverted;
brake switch). Names from the ECU's DDT2000 definition, FIRMWARE §9.1 (high).

### 4.4 Vehicle speed (med)
Wired VSS on **P2.6 / CC6** (ISR 0x11686A): pulse counter 0xF6F9/0xF6F8, period of 8 pulses 0xF8B2 and engine
reference 0xF8B4. 0x13BD42 (active because cal 0x341.6 = 0) → 0xE284 = speed (km/h), **0xE281 = vehicle speed**
(slew-limited by curve 0x22E4), 0xE282 = N/V ratio, DTC 8 (0x13BC02 plausibility, cal 0x22C4-0x22CB).
Alternative network speed (cal 0x341.6 = 1): message object 4 (table prog 0x47B8, handler 0x11B618) → 0xF7A2
(0.01 km/h?) → 0x12ADC0 → E281 = F7A2/100, E282 via 0x13BA68.

### 4.5 Other
* P7.4 toggled by CC28 ISR 0x1163BC: pulse train (count 0xF6FC) or PWM (0xE378-0xE37E) — rev-counter or purge
  output (low).
* Key-on detection from ch13 (FD62.4), battery undervoltage history from ch8 (0xF8F6-0xF904).

---------------------------------------------------------------------------------------------------------------

## 5. Open questions
1. Physical pin ↔ AN channel mapping (pin 18 = AN10 assumed from the A/C pressure code).
2. E2CC engineering unit (0.1 bar?) and MAP kPa scaling (needs sensor data).
3. ch0/ch1/ch7/ch12 meaning; FDB4.9 output; P2.5/P2.8 inputs; P7.4.
4. Is 0x12ADC0 (network speed) executed in this configuration (indirect call not located)?
5. cal 0x1279 = 0xA0 idle-target floor under MAP fault — units unconfirmed.
6. CC26 tick period: 250 ticks; with T7/T8 at 4 µs (16 MHz CPU, per the OS analysis) this is 1 ms, so the ADC
   scan runs every 1 ms (med — CC26 timer allocation not checked). The channel map above (ch n at 0xF998 − 2n,
   ADEINT 0x1140D2 injection, knock = injected ch2 → 0xF906) agrees with the OS analysis.
