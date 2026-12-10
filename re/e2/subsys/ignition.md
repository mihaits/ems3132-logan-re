# Ignition advance, dwell, knock control (EMS3132 E2, K7M)

Static analysis only. Addresses: functions/flash = CPU address (0x1xxxxx); RAM = 0xCxxx-0xFDFF; calibration = cal offset
(flash 0x108000 + offset). Confidence: **H** high, **M** medium, **L** low.

## 1. Spark-advance unit (H for the step, M for the zero point)

Raw advance byte (E0BF, E380, E0FB..E0FE, E100, all retards and corrections) = **0.375 deg crank per bit**,
**deg BTDC = 0.375 * raw - 23** (raw 61.3 = TDC; the 0x3F = 63 "safe" value is 0.6 deg BTDC).

Evidence:
- OBD mode-01 PID 0x0E (timing advance) handler `caseD_e` 0x124702 calls 0x12500E:
  `A = round(E100 * 3/4) + 0x52`. OBD defines deg = A/2 - 64, so deg = 0.375*raw + 41 - 64 = **0.375*raw - 23**.
  (The neighbouring cases 0x05/0x0F call the temperature converter 0x124F5E, 0x0C RPM, so this is the PID switch.)
- Output stage 0x12BDA8 stores `255 - raw` per cylinder (F756..F759); the CC1/CC2 ISRs use `(255-raw) << 4` as a
  1/256-tooth count (F92C), i.e. 1 raw = 1/16 tooth of the 60-2 wheel = 6/16 = 0.375 deg. Two independent confirmations.
- Consistency: cranking tables give 74-106 raw = 4.75-16.75 deg; warm cranking 84-90 = 8.5-10.75 deg; warm idle
  spark curve 0x129D ends at 74 (4.75 deg); base map 0x039C spans 58-170 = -1.25..40.75 deg; knock max retard 30 =
  11.25 deg. The constant 63 (0x3F) is used as the init value (0x126F6C), fixed-timing value cal 0x0D23, filler of maps
  0x0450/0x05B8 and the E0FF default - an "about TDC" value. The 0.6 deg gap between 61.3 and 63 cannot be resolved
  statically (the OBD constant 82 may be a rounded value); verify with a timing light.

## 2. Data flow

```
task 0x1388CC: 0x126F76 ign_base_advance_calc  -> E0BF (base + coolant/after-start), E0BE (fuel factor map)
task 0x13866A: 0x12B8B4 ign_final_advance       -> 0x12BAA0 mode select/sum -> E380
                                                -> per cylinder: E380 - E12C[cyl] (knock) -> clamp 0..255 -> E0FB..E0FE
                                                -> 0x12BDA8: F756..F759 = 255 - adv  (consumed by CC1/CC2 coil ISRs)
                 E100 = adv of next cylinder ((E0CD+1)%4)  (OBD PID 0x0E, torque model)
task 0x138706: 0x12E90C knk_eval_cylinder -> 0x12F292 knk_retard_control -> E12C[4]
```

### 2.1 Base advance 0x126F76 (H) -> E0BF
Inputs RPM x8 E43E (axis cal 0x2550, 20 pts, via 0x13DB24), load E26C (axis prog 0x5ADB).
```
E0BE = FD50.9 ? MAP_0923 : MAP_086F           (NOT ignition: fuel multiplier, see 2.6)
E2A2 = sat(2*E16A)   E2A3 = E26C / (255-E7F8)  (RPM-zoom and normalised load for the 9x9 maps)
base = FD50.0 ? MAP_07BB : FD50.8 ? (FD26.6 ? MAP_05B8 : MAP_0450) : (FD26.6 ? MAP_0504 : MAP_039C)
base += CURVE_066C(RPM)  if FD6C.6 && FD2E.B && !FD50.0           (0..3 raw, 1400-2450 rpm)
a = EQ2D(E1E3 > cal 0x345 ? 0x0680 : 0x06D1)(E2A2,E2A3) - 128      (after-start correction)
b = FD50.0 ? 0 : EQ2D_0722(coolant E225, load E26C) - 128           (warm-up: +13 raw = +4.9 deg cold)
E0BF = clamp(base + (E1E5*a + (255-E1E5)*b)/255, 0, 255)            (clamp at 0x1270D4..0x1270EA)
```
E1E5 = after-start weight (0x136CE0): 255 after start, decremented by cal 0x1C60 (50) every 4 calls unless
FD46 bits 1/3/4/6 are set (then reset to 255 / raised by cal 0x1C61). In this calibration 0x06D1 is neutral and
0x0680 gives up to -40 raw (-15 deg) in the mid RPM-zoom/low-load zone right after start.

Map selection flags in this calibration:
- **FD50.0** (map 0x07BB): needs option cal 0x33A.7 = 0 -> never set (dormant).
- **FD50.8 / FD50.9** (0x13C03E, alternative spark map 0x0450/0x05B8 = flat 63 and alternative E0BE map 0x0923):
  whole function gated by cal 0x33E.0 = 0 (0x33E = 0x84) -> FD50.8/9/A/B are cleared every pass: **dormant**.
  See section 5.
- **FD26.6** (map 0x0504): digital state of A/D channel 0 (0xF980, threshold 0x1CD with hysteresis via 0x117FA0) in
  0x12B43E, enabled by cal 0x338.2 = 1 plus FD6C.7 and E564 > cal 0x276E with a delay. It is the information from an LPG ECU
  (DDT2000 name of FD6C.0; bi-fuel variants), so 0x0504 is the LPG spark map (high name, med map role). Map 0x0504 is more advanced at part load than 0x039C.

### 2.2 Mode and correction sum 0x12BAA0 (H structure, M/L meaning of individual terms)
E382 = ignition mode, state machine (cal 0x0D24..0x0D2E; lim = min(E126/2, cal 0x0D24 = 34)):
- **0 crank**: leaves when RPM/32 E169 > lim - 5 (0x0D25). Advance = **E16B** (cranking, 0x1321A6).
- **1 run**: normal. Goes back to 0 if E169 < lim - 19 (0x0D26).
- **2 closed-throttle / idle-speed spark control**: entered from 1 when E169 < 128 (0x0D27) and idle condition
  (FD6C.5 or FD90.C&&FDDA.C) and E169 <= E125 + 16 (0x0D28; +2 when FD4E.F); back to 1 above E125 + 0x38/0x29 or when
  the idle condition drops. E125 = idle target /32 (M).

Advance per mode (returned in r4, stored E380):
```
mode 0: E16B
mode 1: E0BF + E10A + E223 + (E350>>8) + E1E4 - E110 - E10F - E10E - E10D - E165 - E1FC - E111
        (replaced by map 0x0D2F / 0x0DE3 while FD24.4, the CAN gearbox torque-reduction request, blended out via E108; FIRMWARE §9.4)
mode 2: E127 + E10B + E1E4 - E10E   (or ramp from E380 by +5 (0x0D2C) every 1 (0x0D2D) calls up to E127 when FD22.0)
```
| term | writer | meaning | conf |
|---|---|---|---|
| E16B | 0x1321A6 | cranking advance: 1D cal 0x173F (coolant > cal 0x173E=64) or 0x1748 (cold) over (RPM-64)/4; 0x175B=74 if FD22.0 | H |
| E127 | 0x12E5DC | idle advance: K*(E124-E126) (cal 0x12C5/0x12C6) + curve 0x129D(coolant) [+0x12A8 if FD24.2] [+0x12B3/0x12BC(E078) if FD72.A] - E1F2 - f(0x1372E0) | M |
| E10A | 0x12BF68(2) | anti-jerk (surge damping) correction from RPM oscillation E38A-E388, gear-dependent (E283, cal 0x0FD6.., 0x0FDF..) | M |
| E10B | 0x12BF68(1) | idle-speed spark PID: (E386 target - E43E)/8 through tables 0x0F71..0x0FC2 selected by FD46/FD24 load bits | M |
| E223 | 0x138B78 | IAT correction = E228 = EQ1D 0x1CFE(IAT E224)-128 (+16..-15 raw = +6.0..-5.6°; curve 144..113), only when load > cal 0x1D0F and not idle | M |
| E350 | 0x12949A | filtered advance offset from map 0x09E6 (RPM-zoom x E163) when FD72.7; map all 0 here | L |
| E1E4 | 0x136CE0 | per-cylinder trim cal 0x1B44..0x1B47 by E0CD; disabled (cal 0x338.6 = 1) | M |
| E10F | 0x12C4EC | one-shot retard from 0x10AC(load) on FD1E.F, low RPM/load, decays by 0x10B8 | L |
| E110 | 0x12C4EC | closed-throttle ramp retard (FD6C.5): ramp E114 (+0x10CE/-0x10CF) x curve 0x10B9 x 0x10D1(load) | L |
| E10D | 0x12C4EC | event retard on FD20.6 (tables 0x10DA/0x10E3 by 2*E169) x 0x10D1(load), decays 0x10EE / 0x10EF | L |
| E10E | 0x12C4EC | event retard on FD20.4: set to 0x10F4 (=80 raw = 30 deg), decays 3 per 2 calls; also used in mode 2 | L |
| E165 | 0x131BB6 | tip-in (load transient) retard: (predicted load E164 - E26C) x cal 0x16F2[rpm idx] above thresholds | M |
| E1FC | 0x137CAE | retard 0x1CF4(load) when FD70.B; table all 0 here | L |
| E111 | 0x12C4EC | retard min(0x110D, 0x10F9 x 0x1121(E2AA)) when E282 in (0x10F6, 0x10F7) and coolant > 0x10F8 | L |

### 2.3 Final per-cylinder value 0x12B8B4 (H)
cal 0x350 = 0 (all bits) -> always `E380 = 0x12BAA0()`, mode flag RL7 = 1. Loop for cyl = 0..3 (firing-order index):
```
12b92a mov r9,0xe380
12b93e..12b952  if mode==1: r9 -= E12C[cyl]            (knock retard, sub r9,r4 at 0x12B952)
12b954..12b968  if cal 0x353.0 && 0x353.1: r9 = E26F   (fixed-advance override, dead: 0x353 = 0)
12b96a..12b97e  clamp r9 to 0..255
12b982 movb [r5+#0xe0fb],RL4
```
E100 = E0FB[(E0CD+1)%4]; E101..E106 = history of (E0BF + E350>>8 - E100) (torque/efficiency model, read by 0x135C52).
0x12BDA8: F756..F759 = 255 - E0FB..E0FE, F755 = cal 0x0E97, clears multi-spark F914/F916.
Cylinders 0/2 (cyl 1/4) are fired by CC1 0x114E86 on P2.1, 1/3 (cyl 3/2) by CC2 0x115432 on P2.2 (wasted spark;
reference teeth 0x5A/0x1E of the 120-count T0 tooth counter, F930). Spark time = ref + 0x21 teeth + (255-adv)/16 teeth.

### 2.4 Dwell (H location, M units) — 0x12BDF4 (tasks 0x1388CC and 0x12B842)
cal 0x340.2 = 0 -> used path:
```
F912 = 16 * ( CURVE_0E9C(Ubatt E566, axis cal 0x277A, 8 pts) * CURVE_0E98(RPM E438, axis 0x2770, 4 pts) / 128
              + (signed byte prog 0x111E40 = 0) )            [T1 ticks]
```
CURVE_0E98 = 128,128,128,128 (no RPM effect). CURVE_0E9C = 157,115,93,77,58,36,24,9 over battery breakpoints
0x2F00,0x3E80,0x4640,0x4E40,0x5DC0,0x84C0,0xBB80,0xFFC0 (round decimal 12000..48000: E566 is battery voltage from
A/D 0xF99A/0xF99C via 0x13B730, scale unconfirmed, likely 0.5 mV/bit -> 6..24 V). T1 runs at fCPU/64 (T01CON 0x43xx);
at 20 MHz 1 tick = 3.2 us, so 58*16 ticks = 3.0 ms at the 5th breakpoint. In 0x114FFA the dwell is limited to 30 teeth
(F934 = min(F912, 0x1E00*toothperiod/256)). Alternative (disabled) path: 2D maps 0x0EA4 / 0x0EF5 (battery x RPM/32),
switch by FD28.9 (load-step boost, cal 0x0F46..0x0F48) or FD28.5 (crank mode, set in mode 0 by 0x12BAA0). Dwell map values: raw × 16 T1 ticks = 0.064 ms per count; rows E2A8 = (E566 − 0x3000) >> 7 = V·16 − 96 (units.json).

### 2.5 Knock control (H for structure)
**Hardware.** One sensor into a TPIC8101/HIP9011-type knock chip:
- SPI (SSC) frame of 5 bytes F727..F72B sent by SSC handler 0x1160AE (SSCBR 0xF0B4 = 0x0F, SSCCON 8-bit MSB-first
  master; chip select P6.3 = 0xFFCC.3 low), queued by the CC0 ISR 0x1164EC at each cylinder segment:
  - F727 = 0x46: prescaler/SDO command (01 PPPP S), prescaler code 3.
  - F728 = 0xE0 | cal 0x1534 (=1) -> 0xE1: channel-select command.
  - F729 = F724 & 0x3F: band-pass centre-frequency code (00 FFFFFF).
  - F72A = 0x80 | F725: gain code (10 GGGGGG).
  - F72B = 0xC0 | F726: integrator time-constant code (110 TTTTT).
- Integration window: P2.0 driven by CC0 (0x1164EC). Start/end angles F8B6/F8B8 = deg*16/6 (1/16 tooth) from
  0x118BD4(E2B3, E2B4). E2B3 = per-cylinder table cal 0x142A/0x143E/0x1452/0x1466 [RPM index F79A] (10..15)
  + EQ1D 0x147A(load E26B) (0..5); length E2B4 = cal 0x1483[F79A] (14..28). Units = deg crank from the segment reference.
- Integrator output read by A/D **channel 2** through channel injection (CC0 sets F99E.14; ADC injection ISR 0x1140D2,
  table prog 0x110600: entry1 = ch2 -> **F906**).

**Chip parameters** 0x12EF34: frequency code = EQ1D(RPM/32) from 0x1497 (load < cal 0x14B2), 0x14A0 (< 0x14B3) or 0x14A9,
+ per-cyl offset 0x14B4 + E149, max 63 (codes 32..44 here). A frequency self-search state machine (E3C4, cal
0x1535..0x1542) exists but is disabled (RPM window cal 0x1537/0x1538 = 0/0). Gain = 2D 0x14BC (RPM x load axis 0x5AF7)
+ per-cyl 0x14B8, max 63 -> E14D[cyl], F725. Integrator TC = cal 0x1520[F79A] (0..10).

**Detection** 0x12E90C (per segment, E130 = cylinder that just closed its window):
- E3B0 = scaled F906 (prog 0x111E41/42); E133[cyl] = E3B0 / cal 0x12CE (64) (or / per-cyl gain E687[cyl] if FD6E.0).
- FD2C.F = load E26B > cal 0x1406[F79A] (255 below RPM index 6, else 161): "high-load knock zone" (adaptation).
- FD2C.C = detection enabled: coolant > 0x1302 (160), E169 < 0x1303, !FD6C.5 (not closed throttle), !FD2E.1, !FD2C.E.
- Background E3B2[cyl] (word): follows E133 up/down with rates 0x1305/0x1306; ratio E3BA[cyl] =
  (E133 - offset 0x12DA[rpm idx]) * 0x12EE[rpm idx] / (background + 0x12D9), Q14.
- **Knock** (FD2C.D) when E3BA > threshold word cal 0x27D4[cyl] (0x27CC[cyl] if FD6C.6); all = 0x4000 here (ratio 1.0).
- Per-cyl gain adaptation E687 (FD6E.0, cal 0x12CF..0x12D7, 0x27CA).

**Retard** 0x12F292:
- On knock: step = 2D table (intensity E3BA>>8 on axis 0x13FC: 40..200, x RPM/32) from 0x1309 (load < 0x1307=107,
  all 0), 0x135A (< 0x1308=193: 3..13 raw) or 0x13AB (>=193: 3..18 raw = 1.1..6.75 deg); E140[cyl] += step,
  max cal 0x141A = **30 (11.25 deg)**. E144[cyl] knock count (max 4).
- Recovery: after delay E060[cyl] (cal 0x141C+E144: 11,33,50,62,69 events; 0x1421 = 7 during load transients
  E132 >= 0x141B), E140 -= cal 0x12CC (2 raw = 0.75 deg).
- Adaptive E7F4..E7F7 (backed-up RAM, written through 0x13DE40 which keeps checksum E780): only in FD2C.F zone, not
  during FD50.A; with cal 0x338.0 = 1 each knock adds 3; cap 0x1426 = 12 (4.5 deg), or 0x1424 = 19 (7.1 deg) when
  >= 2 cylinders have adaptive values (FD2E.0, 0x12F70C); others pulled to >= max - 0x1425 (13). Decay 0x12CD (2)
  every 0x1423 (32) knock-free events (E034).
- Applied E12C[cyl] = E140 + (FD2C.F ? adaptive : 0), only when coolant > 0x1427 (160).
- **Knock-limit fallback**: if knock occurs with E140 >= cal 0x1428 (27 = 10.1 deg) in the high-load zone, the cylinder
  bit is set in E148: its dynamic and adaptive retard are zeroed and replaced by **fixed cal 0x34F = 14 raw (5.25 deg)**
  at high load (also used when knock sensor fault FD90.9). E148 is cleared only by 0x12F232 (reset).
- Sensor diagnosis 0x12F738: noise |F906 - avg| vs 0x27E2(RPM), open circuit F906 < 0x27E0 (60) -> DTC id 0x34/0x06.
- **No fuel-octane adaptation** found beyond the per-cylinder adaptive retard.

### 2.6 E0BE (M)
Not an ignition value: maps 0x086F/0x0923 (RPM x load, ~85..250) are multiplied into injection quantities
(0x133E1E: q*E0BE/128 -> E48E; 0x13A586: q*(256+2*E0BE)/256 -> E54C). It is a fuel/VE correction map that is
computed in the ignition function and switched together with the spark map by FD50.9.

## 3. FD50.8 / FD50.9 / E290 (0x13C03E) — "knock" refuted
E290 is a saturating timer incremented by 0x13C15E (task 0x13866A); 0x13C03E/0x13C16E reset it. When cal 0x33E.0 = 1
and FD20.D && coolant > 0x22F0 && !FD50.0 && E564 > cal 0x2F28 && table 0x22FB(RPM, normalised load) > 0x22F7, FD50.B
("alternate mode requested") is set; then after E290 > 0x22F4/0x22F5/0x22F6 it sets FD72.B, FD50.8 (spark maps
0x0450/0x05B8 = 63 raw, about TDC) and FD50.9 (fuel map 0x0923); leaving uses 0x22F1/0x22F2/0x22F3. FD50.A blocks knock
adaptation during the transition. Nothing here reads the knock sensor. Staged spark + fuel map switch with a knock-learn
freeze looks like a fuel-type (LPG) changeover or similar alternative mode (L). In this calibration 0x33E.0 = 0 and
table 0x22FB = 0, so it is **inactive**.

## 4. Patch analysis

The patch design based on this chain is in `../../projects/nitrous/PATCH_RETARD.md` (modification work, not part of the reference).

## 5. Open questions
- Exact zero (raw 61.3 vs 63 = TDC): timing light at a fixed-advance state.
- Meaning of FD1E.F, FD20.4, FD20.6, FD70.B, FD72.7 events (retard terms E10F/E10E/E10D/E1FC/E350), E282, E564.
- What A/D channel 0 (FD26.6, map 0x0504) is wired to.
- T1 clock (fCPU) for absolute dwell time; E566 scale.
- Knock-chip part number and absolute frequency per code.
