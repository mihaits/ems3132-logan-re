# Fuelling subsystem (EMS3132 K7M, S110140011A E2)

Static analysis only (Ghidra export + `re/tools/q.py`). Confidence is given per item: **high** = read directly
from the code path into the injector ISR, **med** = role clear from data flow, **low** = inferred from shape/values.
Cal = calibration offset (flash 0x8000 + off). Helper math routines used everywhere:
`13e634` sat-add16, `13e738` sat-sub16, `13e610` add signed16 with saturation, `13e876` a*b/256 sat,
`13e832` (a*b)>>16, `13e84e` (a*b)>>15 sat, `13e602` sat-add8, `13e710` sat-sub8, `13e7f6` a*b>>8 (bytes),
`13e5e2` byte + signed byte sat, `13e688` signed sat sub8, `13e8d6` signed a*b/16384, `13e96e` clamp(x,lo,hi),
`13e99e` first-order filter (x += (target-x)*k), `13de40`/`13de58` write byte/word to the EEPROM-backed RAM mirror
(0xE7xx).

## 1. Overview: the fuel equation

Speed-density, everything in one 16-bit "fuel quantity" unit that ends up as **T1 timer counts**
(T1 prescaler fCPU/64; the pulse-width-to-angle conversion `PW*RPM32*17/65536` in 3 deg CA units only matches a
**4 us** tick, i.e. fCPU = 16 MHz; med).

```
MAPw   = E55E                      (filtered MAP, ADC*64; E26C = high byte = ADC/4)
m0     = min( (MAPw>>7)*4 + E426 ,  (cal 0x2EBE[=256] - E7F8)*8 )     E426 = transient (throttle-model) MAP lead,
                                                                      cap = barometric pressure
m1     = m0 + 8*(E26A + cal 0x349[=8])           E26A = cal 0x227A * (255-baro)/256  (altitude offset)
m2     = m1 * (256 + E263)/256                    E263 = charge-density corr, curve 0x222E(charge temp E2C6)
m3     = m2/2 * (256 + E352/128)/256              E352 = ramped corr (map 0x0A3A, all zero here; idle value cal 0x348)
E54C   = m3/2 * (256 + 2*E0BE)/256                E0BE = VE map 0x086F(RPM x MAP)  [0x0923 if FD50.9]
--- FUN_139670 ---
a      = E54C * (256 + sat(E3D6/64 + 3*E0B2))/256 E3D6 = lambda controller factor (0x8000 = 1.0)
                                                  E0B2 = canister-purge vapour factor (255 = no vapour)
b      = a/8 + E54E                               E54E = wall-film (X-tau) transient fuel, signed
c      = b * (256 + 8*E262)/256                   E262 = warm-up / after-start / full-load enrichment (32 = neutral)
d      = c/2 * (256 + E07F)/256                   E07F = lambda adaptive, multiplicative (128 = neutral)
E520   = 2 * ( 0.75*d + (E07E - 128) )            E07E = lambda adaptive, additive (128 = neutral)
--- FUN_1393e8 ---
E520   = max(E520, E51E)                          E51E = cranking fuel, decaying after start
E518   = E520 * (256 - E166)/256                  E166 = manifold-vacuum fuel reduction (option 0x338.7)
E51A   = cal 0x2EB4[=133] + 2*E27E                dead time, E27E = curve 0x2297(battery)
E524[i]= E518 * split[i] + E51A                   (FUN_139ba0, per cylinder, 4 x word at E524/E528/E52C/E530)
--- FUN_12e776 -> F972[i], ISR CC11..CC14 ---
compare = T1 + F972[i] + F762                     injector open time; F96A[i] (copy of E522[i]) is the 2nd/early pulse
```
Min pulse: if E518 < cal 0x2EB8 (=133 counts, 0.53 ms) it is raised to 0x2EB8 (or fuel is cut if option
0x335.2; not set). Max: E51C = min(E520 + cal 0x2EB6, 4*E440) (E440 = engine period) (med).
Fuel = 0 (E532/E524 = 0) when: FD20.7 rev limit, FD20.8 flood-clear, FD6C.7 = 0 (ignition off),
FD20.0 overrun cut (after the cylinder-by-cylinder shut-off sequence, FD4C.3), FD26.6, or 13a586 returns a cut flag.

Nominal scaling for a warm engine at lambda 1 and no purge: E520 ~= E54C*1533/256/8 *2 *1.5*0.75*2 ...
i.e. the constant factors are absorbed into the VE map; the *relative* gains are:
lambda factor +x (E3D6 = 0x8000*(1+x)) -> fuel +0.334*x; enrichment E262 -> fuel*(32+E262)/64;
VE byte v -> fuel*(128+v)/256 (v=128 -> 1.0).

## 2. Load calculation (MAP, baro, temperature)

* **MAP input** (high): A/D channel 0xF986 (10-bit). `1179cc`/`117984` read it (3*adc), filter descriptor prog 0x6094
  (`12b13a`: gain 0x80*8/16/3, offset 0) gives **E55E/E560 = adc*64** (word), **E26C = adc/4** (byte, 0..255 = 0..5 V),
  F76D = unfiltered adc/4. `13ad82` (init / key-on) and `13af90` (cyclic) do this. Sensor transfer (kPa/V) is not in
  the code; E26C is used raw everywhere.
* **Baro** (med): **E7F8 = 255 - baro(E26C units)**, EEPROM-backed. Learned in `13af90` (engine stopped/key-on:
  E7F8 = ~E26C) and `13ae66` (at wide-open throttle, FD4E.4 needs the WOT flag FD4E.12 from 0x13B560: baro = MAP + curve 0x2267(RPM), the WOT manifold drop; units.json, med). E26B = E26C + E7F8
  (MAP relative to baro, 255 = ambient). On MAP-sensor fault (FD90.13/FDDA.13) E55E := baro and E7F8 := cal 0x2264.
  Curve 0x227D(E27B) is a MAP plausibility limit (diag 0x15).
* **Throttle-model / transient load** (`131bb6`, med): E436 = curve 0x28B6(E26E throttle) + curve 0x28D8(E38C idle
  valve)/16 (effective open area); E434 = E440*E436 * curve 0x16AE/0x16B7(RPM) (predicted air per cycle, capped cal
  0x28AC); E163 = E434/cal 0x16AB (air charge byte); E430 = min(E167*E434, curve 0x16C0(RPM)) (predicted MAP);
  E42E (from `131e9e`, curve 0x16E7) = second estimate. When they differ by more than cal 0x28B0/0x28AE the difference
  times gain (0x16D2 when E430 >= E42E, sign +1 / 0x16DB when falling, sign −1, vs RPM; corrected 2026-12-10, `0x131D22`/`0x131CE6`, 0x16C9 vs load, scaled by baro) is **E426** (signed MAP lead added
  to the base fuel) and **E164** = predicted load (used by fuel-cut, lambda, wall-film maps).
  E166 = (baro - E164)*cal 0x1731/256 (fuel reduction proportional to manifold vacuum, option 0x338.7 = 1) (low).
* **Charge temperature / density** (`13aa00` tail, med): if IAT < coolant, E2C6 = IAT + (CLT-IAT)*k/256 with
  k = curve 0x2213(RPM) + cal 0x222D - (curve 0x2224(MAP)-128)*MAP/128, else E2C6 = IAT. **E263 = curve 0x222E(E2C6)**
  (153 cold .. 78 hot) multiplies the base fuel (density correction).
* IAT = E224 (A/D 0xF982), CLT = E225 (A/D 0xF98C, curve 0x2E68); raw byte scaling not proven - the thresholds fit
  T(degC) = raw*0.625 - 40 (low).

## 3. Base fuel, VE, dead time, injector outputs

* **VE map** (high for role, units med): **0x086F** (20 RPM x 9 MAP, bytes 74..140) read in the ignition function
  `126f76` into **E0BE**; FD50.9 (set by the probable knock/option logic) selects **0x0923**. Used only by the fuel
  path (`13a586`): factor (256+2*E0BE)/256. These two maps were listed as "ignition" in TABLES.md - they are fuel.
* **Dead time** (high): battery A/D 0xF99A -> descriptor 0x60B2 -> E56C -> filtered E564 (`13b730`);
  **E27E = curve 0x2297(E564>>8)** (200..0); **E51A = cal 0x2EB4 + 2*E27E** = 133..533 counts (0.53..2.1 ms at 4 us).
  E27D = scaled battery used by the cranking/priming battery corrections.
* **Per-cylinder split** (`139ba0`, med): normally E53C..E548 = E518. With FD16.10 the cylinders are fuelled in two
  pairs with factors from curves 0x1EA0/0x1EA9 or 0x1E8E/0x1E97 (coolant), maps 0x1E3A/0x1DE9 (MAP-vs-baro x RPM), or
  0x1EBB/0x1EB2 (cold E262 path), each scaled by the purge factor E0B3*cal 0x1E8D; FD46.0 uses fixed per-cylinder
  trims cal 0x1DE5..0x1DE8 (all 128). Purpose (purge-vapour imbalance between cylinder pairs?) is low confidence.
* **Injection phasing** (high/med): end-of-injection angle **E236 = blend(curve 0x1DAB(RPM), curve 0x1D97(RPM), E237)**
  (`13959a`, units 3 deg CA, 0xF0 = 720 deg; option 0x350.7 -> fixed cal 0x1DC2). E237 ramps up by cal 0x1DBF when
  FD6C.6 (full throttle) and CLT > cal 0x1DC1, else down by cal 0x1DC0. Start angle E239[i] = E236 -
  E524[i]*RPM32*17/65536 clamped 4..0xF0; early pulse E238[i] likewise from E522[i]. `12e776` copies E522/E524 to
  **F96A[i]/F972[i]** (pulse, T1 counts) and E238/E239 >>1 to F962[i]/F966[i] (angles) for the crank-tooth scheduler.
* **Injector ISRs** (high): CAPCOM CC13 `114136`, CC14 `114238`, CC11 `11433a`, CC12 `11443c` (one per injector,
  outputs P2.13/.14/.11/.12, compare = T1 + F972[i] (or F96A[i] in the first 61 teeth window) + F762).
  F762 is written only by indirect code (unknown, small per-event extension) (low).
* **Start sequencing** (`13992a`, `1397e4`, state E534): 0x20 -> 0x30 counts start events (curve 0x1DD8(CLT)),
  0x40..0x47 enables cylinders one by one (cal 0x1DE1), 0x10 = priming, 0x50 = run, 0x60 = overrun cut: the
  injectors are **cut** one at a time, curve 0x1DCE(RPM/32) × 8 ms apart (0 = all four at once, `0x1398B6`-`0x1398DE`
  sets FD4A.11..14 together), FD4A.11..14 → skip mask FDBC (0x12E776); leaving the cut (state 0x50) restores all four
  at once (units.json, med).
* **Priming pulse** (`1392ee`, med): E234 = curve 0x1D4E(CLT) * restart factor E1F9 * baro corr (cal 0x1D4B), or cal
  0x1D4A on sensor fault; * curve 0x1D59(battery) if option 0x340.7 and cold; -> F960 by `12e746`.

## 4. Enrichments

* **Cranking** (`1393e8` while FD1E.14 = cranking, high): E51E = curve 0x1D62(CLT) * curve 0x1D73((RPM-64)/4)
  * (1 - cal 0x1D4B*E7F8/32768) * 2*E1F9/256 [* curve 0x1D8D(battery)*2/256 if FD4A.5]. After start E51E decays by
  16*curve 0x1D7C(CLT) per call (`139526`) and fuel = max(running fuel, E51E). Crank exit: RPM/32 > cal 0xB3A (19 =
  608 rpm) (`129a26`).
  E1F9 (`13799c`) = 255 normally, else curve 0x1CC6(E6BF) when the stored shutdown coolant E6BE is within cal
  0x1CD0/0x1CD1 of the current one (hot-restart / soak factor; low).
* **After-start** (`13aa00`, `13ad2a`, med): E55C initial = curve 0x2037(CLT) * E1F9 factor (or curve 0x2048(IAT) for a
  hot restart above cal 0x2059..0x205C); every E264 ticks (curve 0x205D(CLT) or cal 0x2068) E55C *= cal 0x2069/256
  (252/256).
* **Warm-up** (`13aa00`, med): E265 = curve 0x2076(CLT) (80 cold -> 32 warm; 0x206D alt when FD70.11 timer),
  E266 = row of map 0x2089 (RPM x E26B, 128..176), E267 = curve 0x213D(CLT) (weight, 0 when warm).
  **E268 = (E55C/256 + 2*E265 + (E266-128)*E267/128)/2**.
* **Full-load (power) enrichment** (`13aa00`, med): E269 = map 0x214E(RPM x E26B) (flat 32) + curve 0x2202(CLT
  zoom) - 128. E262 = blend(E268, E269, E1E6); E1E6 ramps by cal 0x1C63 every 4 calls up when FD46.4 / down otherwise
  (`136ce0`). E262 = 0x20 (neutral) if FD44.7. Full-load detection FD20.9 (`129e84`): E164 > E0CE + hysteresis cal 0xBA2,
  E0CE = curve 0x0B7A(RPM) (0x0B8E if FD50.0) + IAT/knock term curve 0x0B66(RPM).
* **Full-load lambda / component protection** (`13062a`, med): E156 = cal 0x1555 (0x99) below E0CE; above it
  interpolated toward **curve 0x15AE(RPM)** (150 ... 255 at 6000 rpm; 0x15C2 if FD50.0) by (MAP-E0CE)/(255-E0CE);
  min cal 0x1558 at full throttle; + term cal 0x15D6*E12B above RPM/32 cal 0x15D7. In open-loop state 2 the lambda
  factor E3D6 ramps (cal 0x2806 per step) to E156<<8 (E3D6 = 0x8000 = lambda 1).
  Open-loop entry delay curve 0x15DE(RPM) after FD20.9 (`130812`).
* **Acceleration / deceleration - wall film** (`13a2b8`, `13a586`, `13a82c`, med): target film E552 = E54C*E258*16/256,
  film E550/E554 tracked with rate E259; transient fuel **E54E = (E552 - E550 -/+ deadband E556)*E25A*E259** (signed).
  E258 (film mass) and E259 (approach **rate**: fraction of the film gap closed per TDC, raw/1024; larger = faster; units.json) come from coolant-banded 5x5 maps (RPM x E164) chosen through pointer
  tables prog 0x605A/0x6068: film mass 0x1EC7/0x1EE0/0x1EF9/0x1F12/0x1F2B, rate 0x1F44/0x1F5D/0x1F76/
  0x1F8F/0x1FA8, interpolated over CLT 64..193. When the film shrinks (E552 < E550): E25A = curve 0x1FD2(CLT),
  E259 = curve 0x1FE3(CLT). Deadband E556 = curve 0x2EF0 / 0x2EDE (CLT; by direction) or 0x2ECC during the crank
  window E02C = curve 0x1FF4(CLT) with closed throttle. Big tip-in flag FD4C.15 from curve 0x2F02(CLT); E261 =
  curve 0x1FFD(CLT). Option cal 0x2F18 bits 0/3 replace the model with curves 0x2021/0x202A over E260 (zero here).
  The MAP-lead term E426 (section 2) is the second acceleration path.
* **Overrun fuel cut** (`129a26`, high for structure, med for meaning): FD1E.15 = overrun active, **FD20.0 = cut**.
  Conditions: closed throttle FD6C.5 (or MAP < baro*cal 0xB46/256 if FD90.12), coolant > cal 0xB47/0xB48 (123),
  after-start inhibit E021 = curve 0x0B3B(CLT) expired, RPM/32 > idle target E125 + cal 0xB4E (30 -> +960 rpm)
  [cal 0xB49/0xB4D 26/30 for re-arm, or 0xB4A/0xB4B (98 = +3136 rpm) when input E282 is valid], MAP < cal 0xB4F,
  delay E045 = cal 0xB59/0xB58 (0). Cut kept while RPM/32 > E125 + cal 0xB55 (16 -> +512 rpm) (0xB56 alt, 0xB4C
  when FD22.2); leaves when RPM/32 <= E125 + cal 0xB52 (27 -> +864 rpm) and E16C > cal 0xB54, or throttle opens.
  E2A6 = state 0x10/0x20/0x30. Resume is cylinder-by-cylinder (start state 0x60, curve 0x1DCE).
* **Rev limiter** (high): fuel only (FD20.7 zeroes all pulses in `139ba0`; no spark-cut use of FD20.7 found).
  RPM (E438) > **cal 0x2744 = 6000 rpm** -> cut; release below limit - **cal 0x274A = 9 rpm** (hard limiter).
  With FD22.6 (coolant > cal 0xB5B after a cold-start timer, curve 0x0B5C(coolant-at-start)) limit = cal 0x2746 /
  0x2748 (both 6000) by E282 < cal 0xB5A; FD50.0 -> **cal 0x2742 = 5500 rpm**. FD22.9 = within cal 0x274C (100 rpm)
  of the limit.
* **Flood clear** (med): FD20.8 (fuel off while cranking with full throttle FD6C.6 and CLT < cal 0xB65).

## 5. Closed-loop lambda

* **Sensors** (`13105c`, high): upstream O2 = A/D **0xF98A** (descriptor 0x5E4A) -> E40E -> **E15E** (byte);
  second sensor A/D **0xF98E** (descriptor 0x5E5C) -> E408 -> **E15D** (option 0x340.0 = 0 here; with the bit set
  F98E is a ground/offset reference subtracted from F98A). Rich/lean: E15E >= **cal 0x34E (46)** -> FD30.14 = rich
  (FD30.15 = previous). Range diagnostics with cal 0x166A..0x1686 (fault codes 0x10/0x11).
  E15D is compared with cal 0x15FE/0x15FF (downstream / cat-monitor use) - a downstream sensor is supported.
* **Heaters** (`1315ac`, med): two heater channels. Heater 1 on while MAP < curve 0x1687(RPM) (minus cal 0x1690
  hysteresis) and E281 (vehicle speed, km/h) < cal 0x1691 (`1319a2`); heater 2 (option 0x33E.1) after delay
  E410 = curve 0x288C(CLT), with curve 0x1693(RPM) / cal 0x169C..0x169E (`131af0`). Heater resistance E420 from
  F908/F90A/F90C, fault 0x29/0x2B. E160 = heater-on time -> sensor-ready FD32.7 (> cal 0x1679/0x167A).
* **Enable** (`130026` -> FD30.4, high): RPM/32 < cal 0x1559 (160 = 5120 rpm), FD2E.13 sensor ready, no fuel cut,
  (not idle or CLT > cal 0x155A), E518 > cal 0x2808, MAP > threshold (cal 0x155B/0x155C - baro*cal 0x155D),
  CLT > cal 0x155E (94), FD46.14, no full-load request FD30.0, several diag flags clear. State E3E0:
  0 off -> 1 wait (E3E4 = word curve at cal 0x27F4(CLT)) -> 3 delay E154 (cal 0x1556/0x1557) -> 4 closed loop;
  2 = open loop full-load enrichment (ramp to E156).
* **PI controller** (`1302e4` dispatcher, high): factor **E3D6** (0x8000 = 1.0), limits in `131002` (cal
  0x1607/0x1608 when FD92.15). On each sensor switch (`13094c`) a proportional jump **E158** = curve **0x158F**(RPM
  zoom) (0x159A/0x15A3 during load transients, cal 0x158D at very low load) plus the asymmetry/bias E3EC = curve
  **0x1564**(E26B) (0x156D when vehicle speed E281 >= cal 0x1563 = 55 km/h) -128, *16; between switches the integrator `130b0e` adds/subtracts
  E2B9 per call: **curve 0x157B(RPM zoom) * curve 0x1584(load) /256** (default cal 0x157A; boosted by cal
  0x15AC/0x15AD inside a time window given by word curves 0x2812/0x2834 over coolant-at-start; purge-learning value
  E0B4 when FD1A.13). Long time without switch -> E3DA accumulates (cal 0x280E cap), FD2E.10 fault-ramp with
  RPM*cal 0x1579/16. E3DE = mean of the last rich/lean peaks (used by adaptation and diagnostics).
  `130bc4`/`130d80` = forced rich/lean excursion (catalyst/2nd-sensor test, maps 0x15EA/0x15F3, all 0) (low).
* **Adaptives** (`1212c4`, `121610`, `121944`, med): stored in the EEPROM-backed mirror: **E7E0 = additive trim,
  E7E1 = multiplicative trim** (defaults cal 0x2C6/0x2C7 = 128), per-band learn cells **E7E7..E7EB / E7EC..E7F0** (upper/
  lower bound of the mean lambda E3D8 in 5 load bands of E428: start cal 0x2A6+0x2A7, width 0x2A8), counters E7E2..E7E6,
  E7C0. A least-squares fit with coefficient tables cal 0x252C/0x2536 turns the band values into offset (E080) and gain
  (E081) (fast copies) and E7E0/E7E1 (stored; limits cal 0x2BE/0x2BF, 0x2C0/0x2C1, fast limits 0x34A..0x34D). Active
  values E07E/E07F = E080/E081 (or the stored ones when FD20.9 full load). Learning needs warm engine (cal 0x2A2/0x2C9),
  closed loop, RPM/32 < cal 0x2A3, stable load (cal 0x2A4).
* **Canister purge** (`1263aa` + `126b1a`/`126cf6`/`126988`/`126916`/`126948`, med): purge flow from the word map
  **0x2582** (RPM x MAP), duty E31A; when purging (FD1A.10) the lambda deviation is learned as vapour concentration
  **E320**, giving purge fuel factor **E0B8 -> E0B2** (255 = clean air, ramped at rate curve **0x037F**(RPM zoom)) and
  E0B3 = 1/(1+E0B2/256) for the pair split. Enable: CLT > cal 0x376, IAT > cal 0x375, closed loop, load limit cal 0x37E.

## 6. Key RAM variables

| RAM | Name | Meaning | Conf |
| --- | --- | --- | --- |
| E55E/E560 | load_map_w | filtered MAP, ADC*64 | high |
| E26C | load_map | MAP byte = ADC/4 | high |
| E7F8 | load_baro_inv | 255 - baro (EEPROM mirror) | med |
| E26B | load_map_rel | MAP + E7F8 | med |
| E164 | load_map_pred | predicted (transient) MAP | med |
| E426 | load_map_lead | signed MAP lead for accel/decel | med |
| E0BE | fuel_ve | VE map output | high |
| E263 | fuel_density_corr | charge density correction | med |
| E54C | fuel_base | base fuel quantity | high |
| E54E | fuel_wallfilm | transient fuel | med |
| E262 | fuel_enrich | warm-up/after-start/full-load enrichment, 32 neutral | med |
| E520 | fuel_eff_pw | effective pulse before vacuum corr | high |
| E518 | inj_eff_pw | effective pulse (T1 counts) | high |
| E51A | inj_deadtime | dead time (T1 counts) | high |
| E51E | fuel_crank | cranking fuel | high |
| E524+4i | inj_pw | final per-cylinder pulse | high |
| E522+4i | inj_pw_early | early/second pulse | med |
| F972+2i | inj_pw_isr | pulse handed to the ISRs | high |
| E236 | inj_eoi_angle | end-of-injection angle (3 deg) | med |
| E3D6 | lam_factor | lambda controller factor, 0x8000 = 1 | high |
| E156 | lam_ol_target | open-loop lambda target | med |
| E15E / E15D | lam_o2_up / lam_o2_down | sensor bytes | high/med |
| E07E / E07F | lam_adapt_add / lam_adapt_mul | adaptives in use | med |
| E0B2 | lam_purge_factor | purge vapour fuel factor | med |
| FD20.0 / .7 / .8 / .9 | fuel_cut / revlimit / flood / fullload flags | | high/high/med/med |

## 7. Open questions

* Exact T1 tick (4 us assumed from the angle conversion) and MAP sensor kPa/V.
* E282 (overrun thresholds and rev-limit selector) - A/C pressure or another analogue input?
* F762 source (written indirectly), meaning of the early pulse E522 (start/prime double injection?).
* ~~FD16.10 pair-split maps~~: 0x1DE9/0x1EA9/0x1E97 (+ fixed 0x1E8C, cold 0x1EBB) feed injector slots 0/1 (E53C/E540), 0x1E3A/0x1EA0/0x1E8E (+ 0x1E8B, 0x1EB2) slots 2/3 (`0x139BA0`, units.json; renamed `inj_pair_split_p01_*` / `p23_*`).
* E166 vacuum correction and E352/map 0x0A3A meaning; E1F9 hot-restart factor inputs (E6BE/E6BF).
* ~~Wall-film scaling~~: E259 = rate raw/1024 per TDC, E25A = gain raw/8, film mass maps raw/16 × E54C (`0x13A82C`, units.json).
