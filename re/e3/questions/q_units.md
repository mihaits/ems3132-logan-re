# q_units — Physical units and raw→engineering conversions (EMS3132 E3, K7M)

**Image:** `firmware/extracted/logan16_S110140023A_E3_full.bin` (Siemens EMS3132, Infineon C167, 16 MHz,
Dacia Logan 1.6 8V K7M, S110140023A, Euro 3). Static analysis only, read-only on the image.

Addresses: functions/flash = mapped CPU address `0x1xxxxx` (file = addr − 0x100000); RAM = `0xCxxx`–`0xFDFF`;
calibration `0xNNNN` = cal offset (file = 0x8000 + off, run-time via DPP0 = 0x42); "prog 0xNNNN" (0x4000-0x7FFF) =
program flash 0x110000 + (NNNN − 0x4000); SFRs `0xFExx`/`0xFFxx`. Flag bits decimal.
Confidence: **high** = the code shows it directly; **med** = consistent evidence from more than one place;
**low** = reasoned guess.

**Port result:** every conversion in this file is **unchanged from E2** (same code, same descriptor contents, same
calibration constants); only the RAM, descriptor and calibration addresses moved. One E2 conclusion is overturned for
both images: the firmware *does* encode a MAP → kPa conversion (OBD PID 0x0B, §2). The E2 document is
`re/e2/questions/q_units.md`; differences in §10, errors found in the E2 text in §11.

---

## 0. Answer status

| # | Quantity | Result (E3 RAM) | Conf |
| --- | --- | --- | --- |
| 6 | **Timer tick T1/T8** | 4 µs/count (fCPU 16 MHz, prescaler /64) | **high** |
| 6 | **Injector pulse width** | raw count × 4 µs (F986/F98E, from E554/E556) | **high** |
| 6 | **Dwell** | F92E × 4 µs; dwell curve 1 bit = 64 µs | **high** |
| 1 | **Spark step** | 0.375° crank / bit | **high** |
| 1 | **Spark zero point (TDC)** | deg BTDC = 0.375·raw − 23 (OEM OBD) / −24 (ISR geometry); TDC ≈ raw 61–63 | **med-high** |
| 1 | **TDC vs crank gap** | TDC#1 ≈ tooth 15 = 90° after the first tooth past the missing-tooth gap | **med** |
| 5 | **Battery voltage** | V = raw·0.0282 (1 ADC count ≈ 28.2 mV); E59E = V·2048; E598 (dwell axis) = V·2048 | **high** |
| 3 | **Coolant / IAT temp** | T(°C) = 0.625·byte − 40 (E253/E252); internal byte = (curve−4800)/200 | **high** (OBD PID 05/0F) |
| 7 | **Vehicle speed** | E2AF in km/h (OBD PID 0D); km/h = 169984 / F8CE ⇒ ≈ 5295 pulses/km | **high** (unit) / **med** (pulses/km) |
| 4 | **A/C pressure** | E2FC = max(0, raw·64 − 2359)/172; V_pin = 0.180 + 0.01314·E2FC; engineering bar **not** in code | **med (ratio) / low (bar)** |
| 2 | **MAP (absolute kPa)** | **kPa = round(E29D·92/256) + 10** (OBD PID 0B) ≈ 10 + 18.0·V_pin; 10..101.6 kPa | **med** |
| 8 | **O2 sensor voltage** | V = E189 (or E188) · 0.009766 (OBD PID 14/15) | **high** |
| 8 | **Engine speed** | E468 = rpm, E46E = rpm·8, E194 = rpm/32 (OBD PID 0C sends E468·4) | **high** |

**Needs a measurement on the car** (details in §9): the A/C-pressure sensor V→bar transfer (item 4), the exact spark TDC
offset to ±1° (item 1), confirmation of the crank-gap-to-TDC angle (item 1), the VSS pulses/km against GPS (item 7),
and a check of the OBD MAP formula against a barometer / vacuum gauge (item 2).

---

## 6. Time base, injector pulse and dwell (everything else leans on the 4 µs tick)

### Clock and prescaler (high)
- **fCPU = 16 MHz.** Independent proofs (both unchanged in E3): ASC0 baud `S0BG = 0x2F` → 16e6/(32·48) = 10417 Bd
  (KWP2000 10400 Bd, `../subsys/os.md` §1); and RPM×8 `crank_rpm_x8` **0xE46E = 0x3938000 / T180** (`crank_calc_rpm`
  0x132420, T180 in 0xF9F2/0xF9F4) only closes to ≈60e6 with a 4 µs tick.
- **CAPCOM timer T1 (0xFE52) prescaler.** `hw_init_capcom_timers` **0x11801E** executes
  `bfldh 0xff50,#0x4f,#0x43` on **T01CON (0xFF50)** (at 0x11803A) → high byte = 0x43 → **T1I = 3, T1M = 0 (timer mode),
  T1R = 1**. T1I = 3 selects fCPU/2^(T1I+3) = fCPU/64 = **250 kHz → 4 µs/count** (high).
  **T8 (0xFE8C)** is identical: `bfldh 0xff20,#0x4f,#0x43` on **T78CON (0xFF20)** (0x11803E) → **4 µs/count**.
  > The injector/spark compare base is **T01CON (T0/T1)**, the coil/knock/CC16-31 base is **T78CON (T7/T8)**; both 4 µs.
  > T1 is reset to 0 at 0x118026 and runs continuously; its overflow is counted in **0xF8F0** `crank_t1_ovf`
  > (`isr_t1_overflow` 0x116376), T8 overflow in **0xF8F2** (`isr_t8_overflow` 0x11637C).
- T5 (GPT2) runs at fCPU/8 = **0.5 µs** (T5CON = 0x9000); it time-stamps the 30° segment times (`../subsys/crank_isr.md` §3).
- The CC26 compare adds **250 ticks** (0xFA) per interrupt (`isr_cc26_tick_1ms` 0x116112) → **1 ms OS tick**; every 4th is
  the **4 ms** scheduler tick (FD54.13, divider 0xF720). The CC26 tick is initialised by `hw_init_os_tick_cc26` 0x12FFDE
  (E2 0x13DCEA). WDTCON = 0xF101 → ≈30.7 ms watchdog, serviced each 4 ms tick.

### Injector pulse width (high mechanism)
- The CCx injector ISRs (CC13/14/11/12, 0x114120/0x114226/0x11432C/0x114432) end the pulse in **T1 toggle mode**: at
  the start tooth the pin is cleared and `CCx = T1 + PW + F762` (e.g. 0x114196..0x1141B2: `addb RL6,0xF762`,
  `add r6,T1`). So **open time = PW_counts × 4 µs**. PW is taken from `inj_pw_a` F986+2k or `inj_pw_b` F98E+2k
  depending on the tooth distance to the start tooth (≤ 60 → F986).
- `inj_load_isr_vars` **0x12E390** copies the fuel-model words **E554+4k → F986+2k** and **E556+4k → F98E+2k** straight
  into the ISR cells (no rescale). The fuel equation therefore produces pulse width already in **4 µs units**. F762
  (`inj_dead_time`, byte, no writer found) is added in the same tick units (low).
- Example: a word PW of 2500 counts = 10.0 ms open. KWP LID 0xA4/0xAA bytes E565:E564 give `inj_pw_common` (same units).
- E3 change in the ISRs: on a cut/skipped cylinder the compare channel is now disabled (mode 0, CCxIR cleared); timing
  units unchanged (`../port/findings_b.md` §2 item 3).

### Dwell (high mechanism, high units)
- Used path (cal 0x013D bit 2 = 0), `dwell_calc` **0x12B9FE**:
  `F92E = 16 · ( CURVE_0C99(Ubatt E598) · CURVE_0C95(RPM E468)/128 + signed byte prog 0x11212A )` in **T1 ticks**.
  CURVE_0C95 = {128,128,128,128} (no RPM effect); prog 0x11212A = 0. So **F92E = 16 · CURVE_0C99(Ubatt)** ticks.
- **Dwell time = F92E × 4 µs**, i.e. **1 bit of the dwell curve = 16 × 4 µs = 64 µs**. CURVE_0C99 =
  {157,115,93,77,58,36,24,9} over breakpoints cal 0x2C98 = 0x2F00…0xFFC0 of `adc_ubatt` E598 in V·2048 (§5) =
  **5.9, 7.8, 8.8, 9.8, 11.7, 16.6, 23.4, 32.0 V**. Worked values: 58 · 64 µs = **3.71 ms at 11.7 V**, ≈ 3.05 ms at 14 V.
- The coil ISR caps dwell at a 30-tooth time: `F950 = min(F92E, 0x1E00·toothperiod/256)` (`out_ign_a_dwell_start`
  0x114FE4), and CC8/CC9 (`isr_cc8_dwell_limit` 0x115A5E coil A, `isr_cc9_dwell_limit` 0x115A8E coil B) are the hardware
  maximum-dwell guards.

---

## 1. Ignition advance: raw → degrees BTDC

### 1a. Step size = 0.375° crank/bit (high — two independent proofs)
1. **OBD timing-advance PID 0x0E** (`../subsys/ignition.md` §1): `ign_obd_pid0e_convert` **0x124736** (byte-identical
   to E2) returns `A = round(E119·3/4) + 0x52`. SAE J1979 defines deg = A/2 − 64, so deg = (0.75·raw + 82)/2 − 64 =
   **0.375·raw − 23**. The `·3/4` is the 0.375°/bit scale, declared by the OEM.
2. **ISR angle geometry** (`../subsys/crank_isr.md` §4–5): the advance byte reaches the coil ISR as
   `F948 = F756<<4 = (255 − E114)<<4`, a **1/256-tooth** count. 1 raw = 1/16 tooth; 1 tooth = 6° (120 teeth / 720°),
   so **1 raw = 6/16 = 0.375°** (0x114FE4: `addb …,#0x21`, add of F948).

### 1b. Zero point / where TDC sits in the raw scale (med-high)
- **OBD (OEM's own declaration):** deg BTDC = **0.375·raw − 23**, TDC (0°) at **raw ≈ 61.3**.
- **ISR geometry (independent):** for coil A (cyl 1+4), spark fires at tooth
  `≈ F94E + 0x21 + (255−E114)/16  (mod 120) ≈ 19 − E114/16` teeth (anchor `ign_coil_a_anchor_tooth` F94C = 0x5A = 90,
  reference `ign_coil_a_ref_tooth` F94E = 0x13 = 19). With TDC at tooth 15, BTDC = (15 − spark_tooth)·6 =
  **0.375·E114 − 24**, TDC at **raw ≈ 64**.
- The two agree to within ~1° (≈1.7 raw). The firmware's "about-TDC" constant **0x3F = 63** is used as the init value
  (`ign_base_advance_init` 0x126B88), the fixed-timing value cal 0x0B20, filler of the dormant maps cal 0x024D/0x03B5
  and the E118 default. Net: **deg BTDC = 0.375·raw − 23 (±~1°)**, TDC at raw 61–63.
- Sanity with the maps (`../subsys/ignition.md` §1): E3 live base map cal 0x0199 spans 70–187 raw = **+3.3° … +47°**
  BTDC (E2 58–170); warm-idle spark curve ends at 74 = +4.75°; cranking tables 74–106 = +4.75…+16.75°; knock max
  retard 30 raw = 11.25°.

### 1c. TDC relative to the missing-tooth gap (med)
- The wheel is **60−2**: 58 real teeth + a 2-tooth gap, counted as **120 positions per 720°, 1 tooth = 6°**; the
  two missing teeth are generated in hardware (T6, `isr_t6_gap_tooth` 0x113F48). **Tooth 1 = first real tooth after
  the gap.** Gap handling runs at teeth 56–60/116–120, so the gap trailing edge is immediately before tooth 1.
- **TDC#1 ≈ tooth 15 = 90° after the first tooth past the gap.** Evidence (internal, med, unchanged in E3): the 180°
  segment routine `crank_segment_180` 0x1136DC runs at teeth **15/45/75/105**; injection references are
  `F760 + {15,45,75,105}`; the spark zero-advance reference tooth is 19 = 15 + 4, and the geometry zero (§1b) only
  closes with TDC at tooth 15.
- Public K7M data (external, confirm): the gap passes the sensor roughly 90–120° before TDC#1, consistent with
  tooth 15 = 90°. Confirm against a crank-pulley mark (§9).

---

## 5. Battery / supply voltage (high)
- ADC channel 8 (0xF9A4), 4-sample average → `adc_batt_avg` 0xF9B6, converted by descriptor **prog 0x639C** (contents
  identical to E2 0x60B2) in `adc_battery_filter` **0x13C272**: `v = raw · 57.75` stored as **`sens_batt_volt` E59E = V·2048**.
- Therefore **V = raw · 57.75 / 2048 = raw · 0.02820 V** → **1 ADC count ≈ 28.2 mV**, full scale (raw 1023) ≈ 28.8 V,
  implying a ≈5.76:1 input divider ahead of the 0–5 V ADC.
- Internal cross-check (high): the undervoltage thresholds in the CC26 ISR are raw **0xD5 = 213 → 6.01 V** and
  **0x163 = 355 → 10.01 V** (checked on both ch8 0xF9A4 and ch13 0xF99A, 0x1162A8..0x116306), and `init_wait_supply`
  0x117F86 waits for ≥ 0xD5. Key voltage ch13 (0xF99A, average 0xF9B8) uses the same scale (desc 0x63AC) →
  `sens_key_volt` E59A = V·2048; key-on flag FD5C.9 at raw ≥ 0x8E (4.0 V).
- **`adc_ubatt` E598 = max(E59A − prog word 0x1123BE, E59E)**, also **V·2048** (high, from the code of 0x13C272). It is
  the dwell-axis and idle battery input (E2 E566, whose scale the E2 note left "unconfirmed").
- **`adc_batt_filt` E596** = lerp-filtered sat16(4·(E59E − 0x4000)) = **(V − 8 V)·8192**, saturating at 16 V
  (filter coefficient cal 0x21CD; med). Used by the ch12 input (cal word 0x2C8C) and the alternate-map switch
  (cal word 0x3492). `batt_volt_norm` E2AE = high byte = (V − 8)·32 (low).

---

## 3. Coolant and intake-air temperature (high)
- **Chain:** ADC ch6 coolant (0xF9A8) → descriptor **prog 0x6332** → curve **cal 0x33D2** (axis cal 0x338E, indexed by
  the **inverted** raw `1023 − raw`) → `sens_coolant_raw_conv` **E254 = (curve − 4800)/200** (and the coarser
  E259 = (curve − 4800)/320) → 1-count/call ramp → **`sens_coolant` E253** (`sens_coolant_process` 0x1397D2).
  IAT ch11 (0xF99E) → descriptor prog **0x6320** (curve prog 0x62DE; selected because cal 0x013D bit 1 = 1; the other
  descriptor is 0x62CC / curve 0x628A) → `sens_iat_conv` **E255** → **`sens_iat` E252** (`sens_iat_process` 0x1396F0).
  Descriptors, curves and axes are byte-identical to E2.
- **Engineering unit: T(°C) = 0.625·byte − 40** (byte = 1.6·(T + 40); 0–255 ↔ −40…+119 °C). Confidence **high**:
  `diag_pid_temp_conv` 0x124686 sends OBD PIDs 0x05 (coolant, from E254) and 0x0F (IAT, from E255) as
  **A = round(byte·5/8)**, and SAE J1979 defines T = A − 40 °C. Physical anchors agree: idle-speed curve cal 0x1078
  goes flat at 752 rpm from byte 176 (70 °C); fan on at cal 0x152 = 220 → 97.5 °C, high fan > 226 → 101 °C, overheat
  > 248 → 115 °C, coolant lamp > 252 → 117.5 °C.
- Limp values (cal 0x1C54..0x1C59, same values as E2 0x1D10..0x1D15): coolant-fault substitute cal 0x1C57 = 96 (20 °C),
  warm-up target cal 0x1C56 = 208 (90 °C); IAT-fault cal 0x1C54 = 144 (50 °C), default cal 0x1C55 = 96 (20 °C).
- Logger note: LID 0xA2/0xA9 return E254/E255 (unfiltered conversions), not the filtered E253/E252; both use the same
  scale.

---

## 7. Vehicle speed (high unit / med pulses-per-km)
- **Input:** wired VSS on **P2.6 / CC6**, `isr_cc6_speed_capture` **0x116830**. It time-stamps edges on the 4 µs T1
  base (extended by 0xF8F0); after **8 edges** it stores `crank_cc6_period` **F8CE** = mean single-pulse period in 4 µs
  ticks, and the summed engine periods in F8D0 (for the N/V ratio).
- **Conversion** (`vss_speed_calc` **0x13C884**, wired path because cal 0x013E bit 6 = 0): raw speed
  `vss_speed_raw` **E2B2 = (0x0298·256) / F8CE = 169984 / F8CE** km/h (dividend word cal **0x348A** = 0x0298 = 664, as
  E2 cal 0x2F20; periods below cal 0x3488 = 0x0273 are rejected). E2B2 is slew-limited through curve cal 0x222A into
  **`vss_speed` E2AF = vehicle speed (km/h)**.
- **Unit check (high):** OBD PID 0x0D (`diag_pid_byte_select` 0x1247A6, selector 1) sends E2AF unchanged, and the PID is
  defined in km/h.
- **Pulses per km:** pulse rate `f = 250000 / F8CE` Hz, `km/h = 0.680·f` ⇒ **N = 3600/0.680 ≈ 5295 pulses/km** at the ECU
  pin (med — arithmetic firm, the count needs a GPS check, §9). Worked check: 50 km/h → F8CE ≈ 3400 ticks = 13.6 ms.
- DTC 8 plausibility: `vss_plausibility` 0x13C744, cal 0x220A–0x2211, curve 0x2212. The network path (cal 0x013E bit 6 = 1,
  F7BE in 0.01 km/h, `vss_network_speed` 0x12A98C) is inactive here.

---

## 4. A/C refrigerant-pressure sensor, ECU pin 18 (med ratio / low absolute)
- ADC ch10 (0xF9A0), read in `ac_pressure_read` **0x11EE2C** only after the A/C has been on once (FDD2.0 = 1) and
  cal 0x013F bit 1 = 1. `E302 = raw·64` (descriptor prog 0x56B0); if valid, **`ac_pressure` E2FC = max(0, E302 − 2359)/172**,
  E2FE = E2FC/2.
- Pin-voltage form `V_pin = 0.180 + 0.01314·E2FC`: usable window ~0.18–4.75 V (DTC 0x13 outside 0.15/4.75 V). The **map
  to bar is not in the firmware**; E2FC is an internal pressure index (thresholds cal 0x2A04…0x2A44 in E2FC counts,
  `../subsys/sensors_idle_ac.md` §2.2). E3 changed only the fan-stage thresholds (110/180/240, hyst 40).
- The thresholds *suggest* ~0.1 bar/count (high-pressure cut at 280, low-pressure cut at 20 fit a 2–30 bar R134a
  range), but that is **low** confidence (§9).

---

## 2. MAP / manifold pressure (kPa from the OBD encoding)
- ADC ch9 (0xF9A2, crank-synchronous sample 0xF92C) via descriptor prog 0x637E (raw·64) → `load_map_w` E590 →
  **`sens_map` E29A = raw/4** (byte 0–255 ↔ 0–5 V, filtered, baro-substituted on fault) and **`sens_map_raw` E29D**
  (same scale, unsubstituted). Relative-to-baro load: `load_baro_inv` **E7F8 = 255 − baro**, `load_map_rel`
  **E299 = E29A + E7F8** (255 = ambient). Baro is a learned MAP byte (`load_map_update` 0x13BAD2,
  `load_baro_learn` 0x13B9A8). Fault (DTC 2): plausibility vs cal 0x217D/0x217F; substitute E29A = 255 − E7F8,
  baro substitute cal 0x21AA.
- **kPa:** `diag_pid_load_conv` **0x1246D0** (identical to E2 0x124FA8) answers OBD mode 01 PID **0x0B (intake manifold
  absolute pressure, defined in kPa)** with **A = min(255, round(E29D·0x5C/256) + 10)**, i.e.
  **P(kPa) = 0.359·E29D + 10 ≈ 18.0·V_pin + 10** (E29D = 0 → 10 kPa, 255 → 101.6 kPa; frozen-frame copy 0xE716 for mode 02).
  This is the OEM's declared transfer (like PID 0x0E for spark). It fits an NA absolute sensor with full scale at
  about 1 bar: ambient (≈ 100 kPa) reads E29D ≈ 250, which agrees with the "255 = ambient" design of E299. Confidence
  **med** (the formula is in the code; how exact the OEM made it is not; check on the car, §9).
- Logger: LID 0xA2/0xA9 return E29D; convert with the PID formula.

---

## 8. Quick reference (raw → engineering), E3 RAM

| Signal | RAM (E3) | E2 RAM | Formula | Notes / evidence |
| --- | --- | --- | --- | --- |
| Time tick | — | — | 1 count = 4 µs | T1/T8, fCPU 16 MHz /64 |
| Injector PW | E554/E556 → F986/F98E; E564 common | E522/E524 → F96A/F972; E532 | open = count · 4 µs | +F762 (byte) |
| Dwell | F92E | F912 | dwell = F92E · 4 µs | curve cal 0x0C99 bit = 64 µs |
| Spark advance | E114..E117, E119, E3B0, E0D8 | E0FB..E0FE, E100, E380, E0BF | **°BTDC = 0.375·raw − 23** | OBD PID 0E |
| Knock retard | E145[4], E15D[4], E7F4[4] | E12C, E140, E7F4 | ° = 0.375·raw | subtracted from advance |
| Engine speed | E468 (rpm), E46E (rpm·8), E194 (rpm/32), E474:E475 (LID word) | E438, E43E, E169, E444 | as stated | OBD PID 0C = E468·4 |
| Battery | E59E, E598 | E56C, E566 | V = word/2048; raw·0.0282 | 1 count ≈ 28.2 mV |
| Battery (filtered, offset) | E596 | E564 | V = 8 + word/8192 | sat. at 16 V (med) |
| Coolant | E253 (E254 unfiltered) | E225 (E226) | T°C = 0.625·b − 40 | OBD PID 05 |
| IAT | E252 (E255 unfiltered) | E224 (E227) | T°C = 0.625·b − 40 | OBD PID 0F |
| MAP | E29A (filtered), E29D (raw) | E26C, E26F | **kPa = 0.359·b + 10**; b = V·51 | OBD PID 0B (med) |
| MAP relative / baro | E299, E7F8 | E26B, E7F8 | 255 = ambient | — |
| TPS | E29B (conv), E29E (raw/4), E29C (rel. to closed E76B) | E26D, E270, E26E | b/255·5 V; PID 11 = 100·E29E/255 % | — |
| O2 up / down | E189 / E188 | E15E / E15D | V = b · 0.009766 | OBD PID 14/15: A = round(b·125/64), V = A/200 (high) |
| Vehicle speed | E2AF (km/h) | E281 | km/h = 169984 / F8CE | ≈ 5295 pulses/km; OBD PID 0D |
| N/V ratio | E2B0 | E282 | RPM·cal 0x2235 / speed, 0xFF invalid | gear indicator |
| A/C pressure | E2FC | E2CC | V_pin = 0.180 + 0.01314·E2FC | bar scale not in code |
| A/C torque | E076 | E078 | index 15..255 | no physical unit (low) |
| ADC scan buffer | 0xF996..0xF9B5 (ch n at 0xF9B4 − 2n) | 0xF97A..0xF999 | 10-bit, 5 V / 1023 | LID 0x95/0x96 |

Logger reference: the KWP RDLI LID layouts with these E3 addresses are in `../port/findings_d.md` §3.8 (and
`q_kwp_app.md`); every E2 LID keeps its length and byte order. LID 0xAA has a 13th byte (F78E, knock-adaptation weight,
0x00 with this calibration).

---

## 9. What still needs a measurement on the car

1. **MAP kPa (item 2) — recommended check.** The OBD formula gives kPa = 0.359·E29D + 10. With the engine off (key on)
   compare the logged E29D (or the scan-tool PID 0x0B) with a barometer (~100 kPa) and, with a hand vacuum pump, at 2–3
   known depressions. Also record the sensor part number.
2. **A/C-pressure V→bar transfer (item 4) — required for bar.** With a manifold gauge on the service port, read pin-18
   voltage (or logged E2FC) at 2–3 known pressures; confirm pin 18 = AN10/P5.10 by continuity.
3. **Spark TDC offset to ±1° (item 1b) — recommended.** Force a known fixed-advance state and read crank degrees with a
   timing light; compare to OBD PID 0x0E and 0.375·raw − 23 (raw 61.3-vs-63 ambiguity).
4. **Crank-gap-to-TDC angle (item 1c) — recommended.** Cyl 1 at TDC on the pulley mark: confirm the gap sits ≈90° before
   TDC#1 (tooth-15 hypothesis), and which cylinder of the wasted-spark pair the tooth-15 segment belongs to.
5. **VSS pulses/km (item 7) — recommended.** Compare E2AF (logged) with GPS at a steady speed; confirms ≈5295 pulses/km
   and the dividend cal 0x348A.
6. **Coolant/IAT absolute °C (item 3) — optional.** The scale is now OEM-declared (OBD); a bench R–T check would only
   test the sensor curve cal 0x33D2 / prog 0x62DE.
7. **Battery scale — optional.** A DMM check against logged E59E/2048.

---

## 10. E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
| --- | --- | --- | --- | --- |
| Timer init | 0x11801E (T01CON/T78CON 0x43) | 0x118058 | none (4 µs) | high |
| T1 / T8 overflow counters | 0xF8F0 / 0xF8F2 | 0xF8D4 / 0xF8D6 | relocation (E3 0xF8D4 is now the knock window end) | high |
| CC26 tick | 0x116112, init 0x12FFDE | 0x11614C, init 0x13DCEA | none (1 ms) | high |
| Injector ISR cells | F986/F98E from E554/E556 | F96A/F972 from E522/E524 | relocation | high |
| Dwell | F92E, cal 0x0C99, axis 0x2C98 | F912, cal 0x0E9C, axis 0x277A | relocation, values identical | high |
| Spark | E114..E117, E119; PID 0E 0x124736 | E0FB..E0FE, E100; 0x12500E | relocation; base map values changed (`ignition.md` §6) | high |
| Battery | ch8 0xF9A4, desc 0x639C, E59E / E598 / E596 | 0xF988, 0x60B2, E56C / E566 / E564 | relocation | high |
| Coolant / IAT | ch6 0xF9A8 / ch11 0xF99E, desc 0x6332 / 0x6320, curve cal 0x33D2, E253 / E252 | 0xF98C / 0xF982, 0x6048 / 0x6036, cal 0x2E68, E225 / E224 | relocation, identical contents | high |
| Limp temperatures | cal 0x1C54..0x1C59 | cal 0x1D10..0x1D15 | identical values | high |
| VSS | F8CE, cal 0x348A, E2AF | F8B2, cal 0x2F20, E281 | relocation, identical dividend | high |
| A/C pressure | ch10 0xF9A0, desc 0x56B0, E2FC | 0xF984, 0x53CE, E2CC | relocation; fan-stage thresholds changed | high |
| MAP | ch9 0xF9A2, desc 0x637E, E29A/E29D, PID 0B 0x1246D0 | 0xF986, 0x6094, E26C/E26F, 0x124FA8 | relocation | high |

## 11. Corrections to the E2 document
1. §2 / §0 item 2 / §8 / §9 item 1: "MAP kPa is not computed in the firmware" is wrong for E2 too: OBD PID 0x0B
   (`diag_pid_load_conv` E2 0x124FA8) encodes **kPa = round(E26F·92/256) + 10**. The car measurement becomes a check,
   not the only source.
2. §3: the temperature scale is **high**, not med: OBD PIDs 0x05/0x0F (E2 0x124F5E) send round(byte·5/8) = T + 40.
3. §3: the fan-on anchor is cal 0x355 = **220 (97.5 °C)**, not 218 (96 °C); 218 is cal 0x357 (after-run stop).
4. §6 Injector pulse width: the copies are **E522+4k → F96A+2k** and **E524+4k → F972+2k** (E2 asm 0x12E7EA..0x12E7FA);
   the prose had the two destinations swapped (the quick-reference table was right).
5. §5: E566 is `adc_ubatt` = max(key − offset, battery) in **V·2048**; it is not of unknown scale, and the dwell
   breakpoints are 5.9..32 V (not "≈12.0–48.0 V as E566" / "6…24 V").
6. §6 Dwell: the 30-tooth cap is in the coil-A state-0 routine 0x114FFA; the text repeats the address ("0x114FFA/0x114FFA").
7. §0 item 7 / §7: the km/h unit of E281 is high (OBD PID 0x0D sends it unchanged); only pulses/km is med.
