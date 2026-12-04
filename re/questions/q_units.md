# q_units — Physical units and raw→engineering conversions (EMS3132 E2, K7M)

**Image:** `firmware/extracted/logan16_S110140011A_E2_full.bin` (Siemens EMS3132, Infineon C167, 16 MHz,
Dacia Logan 1.6 8V K7M, S110140011A / cal 8200488276). Static analysis only, read-only on the image.

Addresses: functions/flash = mapped CPU address `0x1xxxxx` (file = addr − 0x100000); RAM = `0xCxxx`–`0xFDFF`;
calibration `0xNNNN` = cal offset (file = 0x8000 + off, run-time via DPP0 = 0x42); SFRs `0xFExx`/`0xFFxx`.
Confidence: **high** = the code shows it directly; **med** = consistent evidence from more than one place;
**low** = reasoned guess.

---

## 0. Answer status

| # | Quantity | Result | Conf |
| --- | --- | --- | --- |
| 6 | **Timer tick T1/T8** | 4 µs/count (fCPU 16 MHz, prescaler /64) | **high** |
| 6 | **Injector pulse width** | raw count × 4 µs | **high** |
| 6 | **Dwell** | F912 × 4 µs; dwell curve 1 bit = 64 µs | **high** |
| 1 | **Spark step** | 0.375° crank / bit | **high** |
| 1 | **Spark zero point (TDC)** | deg BTDC = 0.375·raw − 23 (OEM OBD) / −24 (ISR geometry); TDC ≈ raw 61–63 | **med-high** |
| 1 | **TDC vs crank gap** | TDC#1 ≈ tooth 15 = 90° after the first tooth past the missing-tooth gap | **med** |
| 5 | **Battery voltage** | V = raw·0.0282 (1 ADC count ≈ 28.2 mV); E56C = V·2048 | **high** |
| 3 | **Coolant / IAT temp** | T(°C) = 0.625·byte − 40 (E225/E224); internal byte = (curve−4800)/200 | **med** |
| 7 | **Vehicle speed** | km/h = 169984 / F8B2 (F8B2 = per-pulse period in 4 µs ticks) ⇒ ≈ 5295 pulses/km | **med** |
| 4 | **A/C pressure** | E2CC = max(0, raw·64 − 2359)/172; V_pin = 0.180 + 0.01314·E2CC; engineering bar **not** in code | **med (ratio) / low (bar)** |
| 2 | **MAP (absolute kPa)** | **Not computed in firmware.** ECU uses raw/4 (0–5 V) and a learned "baro" reference only | **n/a in code** |

**Needs a measurement on the car** (details in §9): the MAP sensor V→kPa transfer (item 2), the A/C-pressure
sensor V→bar transfer (item 4), the exact spark TDC offset to ±1° (item 1), confirmation of the crank-gap-to-TDC
angle against a reference mark (item 1), the VSS pulses/km against GPS (item 7), and a bench R–T check of the
coolant/IAT sensors if better than ±2 °C is wanted (item 3).

---

## 6. Time base, injector pulse and dwell (do this first — everything else leans on the 4 µs tick)

### Clock and prescaler (high)
- **fCPU = 16 MHz.** Independent proofs: ASC0 baud `S0BG = 0x2F` → 16e6/(32·48) = 10417 Bd (KWP2000 10400 Bd,
  `subsys/os.md` §1); and RPM×8 `0xE43E = 0x3938000 / T180` only closes to ≈60e6 with a 4 µs tick
  (`subsys/crank_isr.md` §0, 0x132042).
- **CAPCOM timer T1 (0xFE52) prescaler.** `hw_init_capcom_timers` 0x118058 executes
  `bfldh 0xff50,#0x4f,#0x43` on **T01CON (0xFF50)** → high byte = 0x43 → **T1I = 3, T1M = 0 (timer mode), T1R = 1**.
  T1I = 3 selects fCPU/2^(T1I+3) = fCPU/64 = **250 kHz → 4 µs/count** (high).
  **T8 (0xFE8C)** is identical: `bfldh 0xff20,#0x4f,#0x43` on **T78CON (0xFF20)** → T8I = 3 → **4 µs/count**.
  > Note: this chip has no `T12CON`. The task's "T12CON/GPT1" is the C167 CAPCOM timer block; the injector/spark
  > compare base is **T01CON (T0/T1)**, the coil/knock/CC16-31 base is **T78CON (T7/T8)**. Both at 4 µs.
  > The free-running µs base T1 is reset to 0 at 0x118060 and runs continuously; its overflow is counted in 0xF8D4
  > (ISR 0x1163B0), T8 overflow in 0xF8D6 (0x1163B6).
  - **Correction to `subsys/ignition.md` §2.4:** that note computed dwell with "20 MHz, 1 tick = 3.2 µs". That is
    wrong — the prescaler field is the same 0x43 and fCPU is 16 MHz, so **1 tick = 4 µs** (not 3.2 µs). Dwell
    figures below use 4 µs.
- T5 (GPT2) runs at fCPU/8 = **0.5 µs** (T5CON = 0x9000); it time-stamps the 30° segment times (`crank_isr.md` §3).
- The CC26 compare adds **250 ticks** per interrupt → **1 ms OS tick**; every 4th is the **4 ms** scheduler tick
  (`os.md` §3, 0x13DCEA, 0x11614C). WDTCON = 0xF101 → ≈30.7 ms watchdog, serviced each 4 ms tick.

### Injector pulse width (high mechanism)
- The CCx injector ISRs (CC13/14/11/12, `crank_isr.md` §7) end the pulse in **T1 toggle mode**: when the start
  tooth arrives the pin is cleared and `CCx = T1 + PW + F762`. So **open time = PW_counts × 4 µs**.
- `inj_load_isr_vars` 0x12E776 copies the fuel-model result words **E522+4k → F972+2k** and **E524+4k → F96A+2k**
  straight into the ISR PW cells (no rescale). The fuel equation therefore produces pulse width already in **4 µs
  units**. 0xF762 (≈ battery dead-time adder, no writer found) is added in the same tick units (low).
- Example: a word PW of 2500 counts = 10.0 ms open (a plausible cranking/high-load value).

### Dwell (high mechanism, high units)
- Used path (cal 0x340.2 = 0), `ign_calc_dwell` 0x12BDF4:
  `F912 = 16 · ( CURVE_0E9C(Ubatt) · CURVE_0E98(RPM)/128 + signed byte prog 0x111E40 )` in **T1 ticks**.
  CURVE_0E98 = {128,128,128,128} (no RPM effect); prog 0x111E40 = 0. So **F912 = 16 · CURVE_0E9C(Ubatt)** ticks.
- **Dwell time = F912 × 4 µs**, i.e. **1 bit of the dwell curve = 16 × 4 µs = 64 µs** (agrees with `crank_isr.md`
  §5). CURVE_0E9C = {157,115,93,77,58,36,24,9} over battery breakpoints 0x2F00…0xFFC0 (≈12.0–48.0 V as E566,
  §5 note). Worked value at the mid breakpoint: 58 · 16 · 4 µs = **3.71 ms** (typical for a 12 V coil).
- The coil ISR caps dwell at a 30-tooth time: `F934 = min(F912, 0x1E00·toothperiod/256)` (0x114FFA/0x114FFA state 1),
  and CC8/CC9 are the hardware maximum-dwell guards.

---

## 1. Ignition advance: raw → degrees BTDC

### 1a. Step size = 0.375° crank/bit (high — two independent proofs)
1. **OBD timing-advance PID 0x0E** (`ignition.md` §1): handler path 0x124702 → 0x12500E returns
   `A = round(E100·3/4) + 0x52`. SAE J1979 defines the reported value deg = A/2 − 64, so
   deg = (0.375·raw + 82)/2 − 64 ... = **0.375·raw − 23**. The `·3/4` is the 0.375°/bit scale, declared by the OEM.
2. **ISR angle geometry** (`crank_isr.md` §4–5): the advance byte reaches the coil ISR as
   `F92C = F756<<4 = (255 − E0FB)<<4`, a **1/256-tooth** count. 1 raw = 1/16 tooth; 1 tooth = 6° (120 teeth / 720°),
   so **1 raw = 6/16 = 0.375°** (confirmed in 0x114FFA: `addb RH0,#0x21`, `add …,0xf92c`).

### 1b. Zero point / where TDC sits in the raw scale (med-high)
- **OBD (OEM's own declaration):** deg BTDC = **0.375·raw − 23**, i.e. TDC (0° advance) at **raw ≈ 61.3**. Because
  the OBD PID must report true crank degrees, this formula is the manufacturer encoding its own TDC reference, so
  the *number it reports* is high-confidence.
- **ISR geometry (independent):** for coil A (cyl 1+4), spark fires at tooth
  `≈ F930 + 0x21 + (255−E0FB)/16  (mod 120) ≈ 19 − E0FB/16` teeth (anchor F930 = 90, ref F932 = 19). With TDC at
  tooth 15, BTDC = (15 − spark_tooth)·6 = **0.375·E0FB − 24**, TDC at **raw ≈ 64**.
- The two agree to within ~1° (≈1.7 raw). The spread lines up with the firmware's own "about-TDC" constant
  **0x3F = 63** (used as the init value 0x126F6C, the fixed-timing value cal 0x0D23, filler of the dormant maps
  0x0450/0x05B8, and the E0FF default). Net: **deg BTDC = 0.375·raw − 23 (±~1°)**, TDC at raw 61–63.
- Sanity with the maps/tables (`ignition.md` §1): live base map 0x039C spans 58–170 raw = **−1.9° … +41°** BTDC;
  warm-idle spark curve ends at 74 = +4.75°; cranking tables 74–106 = +4.75…+16.75°; knock max retard 30 raw =
  11.25°. All physically sane for a K7M.

### 1c. TDC relative to the missing-tooth gap (med)
- The wheel is **60−2**: 58 real teeth + a 2-tooth gap, counted as **120 positions per 720°, 1 tooth = 6°**; the
  two missing teeth are generated in hardware (T6, `crank_isr.md` §2). **Tooth 1 = first real tooth after the gap.**
  Gap handling runs at teeth 56–60/116–120 (arm/enter/exit), so the gap trailing edge is immediately before tooth 1.
- **TDC#1 ≈ tooth 15 = 90° after the first tooth past the gap.** Evidence (all internal, hence med): the 180°
  segment task `crank_segment_180` runs at teeth **15/45/75/105**; injection references are `F760 + {15,45,75,105}`;
  the spark zero-advance reference tooth is 19 = 15 + 4 (= TDC + 4 teeth), and the derived geometry zero (§1b) only
  closes with TDC at tooth 15. So TDC sits **~90° of crank after the gap's trailing edge** (equivalently the gap
  passes the sensor ~90° BTDC of cyl 1/4).
- **Public K7M cross-check (external data, confirm):** the K7M/K4M family uses a 60−2 wheel driven off the crank;
  the common documented position is that the missing-tooth gap passes the VR sensor roughly **90–120° before TDC#1**,
  which is consistent with the tooth-15 = 90° figure here. The exact factory angle and which TDC (1/4 vs 2/3 bank
  of the wasted-spark pair) should be confirmed against a crank-pulley mark; see §9.

---

## 5. Battery / supply voltage (high)
- ADC channel 8 (0xF988), 4-sample average → 0xF99A, converted by descriptor **0x60B2** in `0x13B730`:
  `v = raw · 57.75` and the result is stored as **E56C = V·2048** (`sensors_idle_ac.md` §1.4–1.5).
- Therefore **V = raw · 57.75 / 2048 = raw · 0.02820 V** → **1 ADC count ≈ 28.2 mV**, full scale (raw 1023) ≈ 28.8 V,
  implying a ≈5.76:1 input divider ahead of the 0–5 V ADC.
- Internal cross-check (high): the undervoltage thresholds in the CC26 ISR are raw **0xD5 = 213 → 6.01 V** and
  **0x163 = 355 → 10.01 V**, and `init_wait_supply` 0x117FC0 waits for ≥0xD5 ("≥6 V"). These land exactly on the
  round voltages, confirming the scale. Key-voltage ch13 (0xF97E) uses the same descriptor 0x60C2.
- E566 (the dwell/idle battery term) is a filtered/rescaled copy (0x13B730); its own scale is unconfirmed (med) but
  the breakpoints of CURVE_0E9C (0x2F00…0xFFC0) read as decimal 12000…48000, i.e. ~0.5 mV/LSB → 6…24 V.

---

## 3. Coolant and intake-air temperature (med)
- **Chain:** ADC ch6 coolant (0xF98C) → filter desc **0x6048** → curve **0x2E68** (axis 0x2E24, indexed by the
  **inverted** raw `1023 − raw`) → E226 → 1-count/call ramp → **E225** (byte). IAT ch11 (0xF982) → curves
  **0x5FA0** (or 0x5FF4 if cal 0x340.1) → E227 → **E224** (byte). (`sensors_idle_ac.md` §1.3–1.5.)
- **Linearisation:** `adc_convert` returns the curve output; then **E226 = (curve − 4800)/200** (and a coarser
  E22B = (curve − 4800)/320). So the stored byte is `(curve − 4800)/200`.
- **Engineering unit: T(°C) = 0.625·byte − 40** (equivalently byte = 1.6·(T + 40)); range byte 0–255 ↔ −40…+119 °C.
  Confidence **med**, cross-checked against two physical anchors in the code:
  - idle-speed curve 0x127B goes flat at 752 rpm from coolant byte **176** → 0.625·176 − 40 = **70 °C** (a normal
    "warm" break);
  - fan-on cal 0x355 = **218** → **96 °C**, fan-high ≈ **227** → ~100 °C, overheat 0x362 offset → ~114 °C — all land
    on sensible fan/overheat temperatures.
- The curve 0x2E68 itself is the sensor's R–T characterisation baked into the cal; the absolute °C only has meaning
  through the 0.625/−40 anchoring above. Limp values confirm the same scale: coolant-fault substitute cal 0x1D13 =
  96 (= 20 °C), warm-up target cal 0x1D12 = 208 (= 90 °C); IAT-fault cal 0x1D10 = 144 (= 50 °C).

---

## 7. Vehicle speed (med)
- **Input:** wired VSS on **P2.6 / CC6**, ISR `isr_cc6_speed_capture` 0x11686A. It time-stamps rising edges on the
  4 µs T1 base; after **8 edges** it stores `F8B2 = (CC6_8 − CC6_0) >> 3` = **mean single-pulse period in 4 µs
  ticks** (asm: `cmpb RL1,#0x8`, `shr r5,#0x3`). The summed 180° engine periods go to F8B4 (for the N/V ratio).
- **Conversion** (`vss_speed_calc` 0x13BD42, active because cal 0x341.6 = 0): the raw speed is
  `E284 = ((0x0298 << 16) / F8B2) >> 8 = 0x0298·256 / F8B2 = 169984 / F8B2` km/h (dividend word read from
  cal **0x2F20 = 0x0298 = 664**). E284 is then slew-limited through curve 0x22E4 into **E281 = vehicle speed (km/h)**.
- **Pulses per km:** pulse rate `f = 250000 / F8B2` Hz, so `km/h = f · 169984/250000 = 0.680·f`; and
  `km/h = f·3600 / N` ⇒ **N = 3600/0.680 ≈ 5295 pulses/km** (VSS output count at the ECU pin). Confidence **med** —
  the arithmetic is firm from the code, but 5295 is an unusual round-number so verify against GPS (§9).
  - Worked check: 50 km/h → F8B2 = 169984/50 ≈ 3400 ticks = 13.6 ms/pulse → 73.5 Hz → 73.5·3600/50 = 5292 pulses/km.
- DTC 8 (vehicle-speed) plausibility uses cal 0x22C4–0x22CB; the alternative CAN/network-speed path (cal 0x341.6 = 1,
  0xF7A2 in 0.01 km/h) is inactive here.

---

## 4. A/C refrigerant-pressure sensor, ECU pin 18 (med ratio / low absolute)
- ADC ch10 (0xF984), read in `0x120CCA` only after the A/C has been on once (FDD2.0 = 1) and cal 0x342.1 = 1.
  `E2D2 = raw·64` (descriptor 0x53CE); if valid, **E2CC = max(0, E2D2 − 2359)/172**, E2CE = E2CC/2.
- Inverting the ADC (raw/1023 ↔ 0–5 V) gives the **pin-voltage form** `V_pin = 0.180 + 0.01314·E2CC`, i.e. the
  sensor's usable window is ~0.18–4.75 V (DTC 0x13 outside 0.15/4.75 V). This is the **transfer in volts, high
  mechanism**; the **map to bar is not in the firmware** — E2CC is an internal "pressure index" (the `/172` slope and
  the comfort/fan/cut thresholds in cal 0x24E6…0x2526 are all in E2CC counts, `sensors_idle_ac.md` §2.2).
- The thresholds *suggest* ~0.1 bar/count (e.g. high-pressure cut at E2CC ≈ 280 and low-pressure cut at ≈ 20 fit a
  2–30 bar R134a range), but that is **low** confidence; the absolute bar scale needs the sensor part's own
  V→bar curve and a gauge (§9). Confirm physically that pin 18 = AN10 / P5.10 before relying on the channel (med).

---

## 2. MAP / manifold pressure (no kPa in the firmware)
- The ECU does **not** convert MAP to kPa anywhere. ADC ch9 (0xF986, 3-sample sum, desc 0x6094 → E560) is used as
  **E26C = raw/4** (byte 0–255 ↔ 0–5 V) and as a **relative-to-baro** load: `E7F8 = 255 − baro`,
  `E26B = E26C + E7F8` (255 = ambient). "Baro" is itself just a learned MAP byte captured key-on/engine-stopped
  (`load_map_update` 0x13AF90, `load_baro_inv` 0x13AE66), not an absolute pressure (`subsys/fuel.md` §2, which
  states outright "Sensor transfer (kPa/V) is not in [the code]").
- Plausibility/diagnosis (DTC 2) compares the MAP byte against cal **0x2237/0x2239** and against a baro-relative
  window; on fault E55E := baro and E7F8 := cal 0x2264 — again all in raw/baro units.
- **Therefore raw → kPa cannot be derived from the image.** It is a property of the MAP sensor hardware. For the
  stock K7M EMS3132 the sensor is a Bosch-type absolute MAP; the common Bosch NA transfer is roughly
  **P(kPa) ≈ 50·V_pin + offset** over a ~20–115 kPa range, but the exact slope/offset and the ECU's input divider
  are **not** knowable from code — measure on the car (§9). (A turbo-grade "P = 50·V + 10" would read 260 kPa at
  5 V and is almost certainly the wrong part for this NA engine; do not assume it.)

---

## 8. Quick reference (raw → engineering)

| Signal | RAM | Formula | Notes |
| --- | --- | --- | --- |
| Time tick | — | 1 count = 4 µs | T1/T8, fCPU 16 MHz /64 |
| Injector PW | E522/E524 → F96A/F972 | open = count · 4 µs | +F762 dead-time |
| Dwell | F912 | dwell = F912 · 4 µs | curve 0x0E9C bit = 64 µs |
| Spark advance | E0FB..E0FE, E100, E380 | **°BTDC = 0.375·raw − 23** | TDC ≈ raw 61–63 |
| Battery | E56C | V = E56C/2048 ; raw·0.0282 | 1 count ≈ 28.2 mV |
| Coolant | E225 | T°C = 0.625·E225 − 40 | byte = (curve−4800)/200 |
| IAT | E224 | T°C = 0.625·E224 − 40 | curves 0x5FA0/0x5FF4 |
| Vehicle speed | E281 (km/h) | km/h = 169984 / F8B2 | ≈ 5295 pulses/km |
| A/C pressure | E2CC | V_pin = 0.180 + 0.01314·E2CC | bar scale not in code |
| MAP (load) | E26C | raw/4 (0–5 V); 255 = ambient | **no kPa in firmware** |

---

## 9. What still needs a measurement on the car

1. **MAP V→kPa transfer (item 2) — required.** The firmware has no kPa. On the car: with the engine off (key on)
   read the MAP ADC/voltage at known ambient (barometer, ~100 kPa) and under a hand vacuum pump at 2–3 known
   depressions (e.g. −30, −60 kPa). Two points give slope+offset. Also record the sensor/part number stamped on it
   to match a published Bosch/Siemens curve. Cross-reference with live E26C (raw/4) via a logger (see q_kwp_app LID map).
2. **A/C-pressure V→bar transfer (item 4) — required for bar.** With a manifold gauge on the AC service port, read
   pin-18 voltage (or logged E2CC) at 2–3 known pressures across the compressor operating range to fix the bar/count
   slope; also confirm pin 18 = AN10/P5.10 by continuity.
3. **Spark TDC offset to ±1° (item 1b) — recommended.** Force a known fixed-advance state (idle, or a diagnostic
   fixed-timing routine if available) and read crank degrees with a timing light against the pulley mark; compare to
   the OBD PID 0x0E value and the 0.375·raw − 23 formula. This resolves the raw 61.3-vs-63 (0.6°) ambiguity.
4. **Crank-gap-to-TDC angle (item 1c) — recommended.** Bring cyl 1 to TDC on the pulley mark and observe the crank
   wheel: confirm the missing-tooth gap sits ≈90° before TDC#1 (tooth-15 hypothesis), and which cylinder of the
   wasted-spark pair the "tooth 15" segment belongs to.
5. **VSS pulses/km (item 7) — recommended.** Drive a measured distance / steady GPS speed and compare to E281 (logged)
   or the dash; confirm the ≈5295 pulses/km figure (and hence the dividend cal 0x2F20 interpretation).
6. **Coolant/IAT absolute °C (item 3) — optional.** The 0.625·byte − 40 scale is cross-checked against the fan and
   idle calibration points, so it is reliable to ~±2 °C. A bench R–T measurement of each sensor (ice/boiling water)
   would confirm the curve 0x2E68 / 0x5FA0 endpoints if better accuracy is wanted.
7. **Battery scale — optional.** Already pinned to ±0.5 mV internally by the 6.0/10.0 V DTC thresholds; a DMM check
   against logged E56C/2048 is a one-minute confirmation only.
