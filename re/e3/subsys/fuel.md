# Fuelling subsystem (EMS3132 K7M, S110140023A E3)

Static analysis only (Ghidra export + `re/tools/q.py`, `fdiff.py`). Confidence per item: **high** = read directly
from the code path into the injector ISR, **med** = role clear from data flow, **low** = inferred from shape/values.
All addresses are E3 unless marked E2. Cal = calibration offset (flash 0x108000 + off; file 0x8000 + off). Flag bits
are decimal (FD1A.10 = bit 10). E3 flag words are shifted against E2 (`re/e3/port/bit_map.tsv`).
Helper math routines used everywhere (E3 entries): `0x13F290` sat-add16, `0x13F394` sat-sub16 floor 0, `0x13F26C`
add u16+s16 sat, `0x13F4EE` a·b/256 sat16, `0x13F48E` (a·b)>>16, `0x13F4C6` (a·b)>>15 sat, `0x13F4B2` (a·b)>>12 sat,
`0x13F25E` sat-add8, `0x13F36C` sat-sub8 floor 0, `0x13F452` a·b>>8 (bytes), `0x13F23E` byte + signed byte sat,
`0x13F2E4` signed sat sub8, `0x13F54E` signed a·b/16384, `0x13F5E6` clamp(x,lo,hi), `0x13F616` first-order filter
(x += (target−x)·k), `0x13EA72`/`0x13EA8A` write byte/word to the checksummed NVM mirror (0xE7xx).
The port map pairs some of these wrongly (0x13F496 is a new E3 routine, not the Q12 multiply).

Euro 3 summary for this subsystem: the injection, load and enrichment code is the E2 code relocated; what changes is
(1) the **downstream O2 trim** (rear PI loop) and the **downstream O2 heater**, both present but disabled in E2 and
switched on by calibration in E3, (2) the downstream O2 sensor diagnosis thresholds (enabled), (3) many fuel
calibration values (open-loop/full-load targets, VE map, warm-up, injection timing), and (4) two small code
additions in the start path (per-cylinder start trims split by idle closed loop; extra start-classifier gates).
The OBD monitors that use this subsystem are in [obd_monitors.md](obd_monitors.md).

## 1. Overview: the fuel equation

Speed-density, everything in one 16-bit "fuel quantity" unit that ends up as **T1 timer counts** (4 µs per count,
fCPU = 16 MHz; the pulse-width-to-angle conversion `PW·RPM32·17/65536` in 3° CA units only matches a 4 µs tick; med).

```
--- fuel_calc_base 0x13B0C8 ---
MAPw   = E590                      (load_map_w, filtered MAP, ADC*64; E29A = sens_map = high byte = ADC/4)
m0     = min( (MAPw>>7)*4 + E456 ,  (cal 0x3428[=256] - E7F8)*8 )     E456 = transient (throttle-model) MAP lead,
                                                                      cap = barometric pressure
m1     = m0 + 8*(E298 + cal 0x146[=8])           E298 = cal 0x21C0[=15] * (255-baro)/256  (altitude offset)
m2     = m1 * (256 + E291)/256                    E291 = charge-density corr, curve 0x2174(charge temp E2F6)
m3     = m2/2 * (256 + E382/128)/256              E382 = ramped corr (map 0x0837, all zero; default cal 0x145)
E57E   = m3/2 * (256 + 2*E0D7)/256                E0D7 = VE map 0x066C(RPM x MAP)  [0x0720 if FD4C.5]
--- fuel_apply_corrections 0x13A162 ---
a      = E57E * (256 + sat(E406/64 + 3*E0CA))/256 E406 = lambda controller factor (0x8000 = 1.0)
                                                  E0CA = canister-purge vapour factor (255 = no vapour)
b      = a/8 + E580                               E580 = wall-film (X-tau) transient fuel, signed
c      = b * (256 + 8*E290)/256                   E290 = warm-up / after-start / full-load enrichment (32 = neutral)
d      = c/2 * (256 + E095)/256                   E095 = lambda adaptive, multiplicative (128 = neutral)
E552   = 2 * ( 0.75*d + (E094 - 128) )            E094 = lambda adaptive, additive (128 = neutral)
--- fuel_calc_pulse 0x139EDA ---
E552   = max(E552, E550)                          E550 = cranking fuel, decaying after start
E54A   = E552 * (256 - E191)/256                  E191 = manifold-vacuum fuel reduction (cal 0x135 bit 7 = 1)
E54C   = cal 0x341E[=133] + 2*E2AC                dead time, E2AC = curve 0x21DD(battery)
--- inj_calc_cyl_pulses 0x13A692 ---
E556[i]= E54A * split[i] + E54C                   per cylinder, 4 x word at E556/E55A/E55E/E562
--- inj_load_isr_vars 0x12E390 -> F98E[i], ISRs CC13/CC14/CC11/CC12 ---
compare = T1 + F98E[i] + F762                     injector open time; F986[i] (copy of E554[i]) is the 2nd/early pulse
```
Min pulse: if E54A < cal 0x3422 (= 133 counts, 0.53 ms) it is raised to cal 0x3422 (or fuel is cut if `fuel_options`
cal 0x132 bit 2; clear in E3). Max: E54E = min(E552 + cal 0x3420 (= 80), 4·E470) (E470 = 180° period) (med).
Fuel = 0 (E564/E556 = 0) when: FD1A.10 rev limit, FD1A.11 flood-clear, FD68.7 = 0 (engine not running/synced),
FD1A.3 overrun cut (after the cylinder-by-cylinder shut-off sequence, FD46.15), FD20.9, or `fuel_calc_base` returns
a cut flag (high, 0x13A692).

Relative gains (constant factors are absorbed in the VE map): lambda factor +x (E406 = 0x8000·(1+x)) → fuel +0.334·x;
enrichment E290 → fuel·(32+E290)/64; VE byte v → fuel·(128+v)/256 (v = 128 → 1.0) (med).

## 2. Load calculation (MAP, baro, temperature)

* **MAP input** (high): A/D channel 9, result 0xF9A2 (10-bit). `adc_read_map_init` 0x117992 / `adc_read_map`
  0x11794A read it (3·adc, 3-deep history 0xF9C2..0xF9C6, raw/4 snapshot 0xF76B..0xF76F); conversion descriptor
  prog 0x11237E (DPP 0x637E; contents identical to E2 0x112094) via `adc_convert_desc` 0x12AD44 gives
  **E590/E592 = adc·64** (word) and **E29A = adc/4** (byte, 0..255 = 0..5 V). `load_map_init` 0x13B8C4 (key-on) and
  `load_map_update` 0x13BAD2 (background queue) do this. Sensor transfer (kPa/V) is not in the code; E29A is used raw.
* **Baro** (med): **E7F8 = 255 − baro (E29A units)**, NVM-backed. Learned at standstill in `load_map_update`
  (window cal 0x2190..0x2193, max |ref − MAP| cal 0x21AC) and at idle in `load_baro_learn` 0x13B9A8 (RPM/32 <
  cal 0x21AB = 172, baro = MAP + curve 0x21AD(RPM) offset, arming delay cal 0x21B6 = 23). E299 = E29A + E7F8 (MAP
  relative to baro, 255 = ambient). On MAP-sensor fault (FD8C.13/FDDA.13) E590 := baro and E7F8 := cal 0x21AA (= 8).
  MAP-rate diagnosis cal 0x217D/0x217F/0x218C (fault slot 2), MAP plausibility cal 0x21C3 (fault slot 0x15).
* **Throttle-model / transient load** (`load_transient_model` 0x131F94, 8 ms, med): E466 = curve 0x2E1E(E29C
  throttle) + curve 0x2E40(E3BC idle valve)/16 (effective area); E464 = E470·E466 · curve 0x15EC (0x15F5 if FD6E.13)
  (predicted air per cycle, capped cal 0x2E14); E18E = E464 / cal 0x15E9 (air charge byte); E460 = min(E192·E464,
  curve 0x15FE(RPM)) (`load_pred_map` 0x132368); E45E from `load_pred_filt` 0x13227C (curve 0x1625, filters cal
  0x1622/0x2E1A). When they differ by more than cal 0x2E18/0x2E16 the difference times gain (0x1619 accel / 0x1610
  decel vs RPM, 0x1607 vs load, scaled by baro) is **E456** (signed MAP lead added to the base fuel) and **E18F** =
  predicted load (used by fuel cut, lambda, wall film, adaptation). E191 = (baro − E18F)·cal 0x166F (= 30)/256 (fuel
  reduction proportional to manifold vacuum; cal 0x135 = 0xC5, bit 7 set) (low). E3 lowers the lead gains (curves
  0x1610, 0x1619) and the predicted-MAP filter coefficient cal 0x166E (0x1E → 0x08) (high, values).
* **Charge temperature / density** (`fuel_calc_enrich` 0x13B542 tail, med): if IAT < coolant, E2F6 = IAT + (CLT−IAT)·
  k/256 with k = curve 0x2159(RPM) + cal 0x2173 − (curve 0x216A(MAP)−128)·MAP/128, else E2F6 = IAT.
  **E291 = curve 0x2174(E2F6)** multiplies the base fuel (density correction).
* IAT = E252 (A/D 0xF99E), CLT = E253 (A/D 0xF9A8, curve 0x33D2). Descriptors identical to E2; the thresholds fit
  T(°C) = raw·0.625 − 40 (med; findings_h §2).

## 3. Base fuel, VE, dead time, injector outputs

* **VE map** (high for role, units med): **0x066C** (20 RPM × 9 MAP, RPM axis 600..6000 rpm via E46E, MAP axis E29A)
  read in `ign_base_advance_calc` 0x126B92 into **E0D7**; FD4C.5 selects **0x0720**. Used only by the fuel path
  (`fuel_calc_base`): factor (256 + 2·E0D7)/256. E3 changes 51 of 180 cells (mostly mid-RPM part load, e.g. row 0
  cells 6..8 110/127/129 → 117/120/126) (high, values).
* **Dead time** (high): battery A/D 0xF9B6 → descriptor prog 0x11239C → E59E → filtered E596 (`adc_battery_filter`
  0x13C272, called by `inj_calc_deadtime` 0x13C18C, 4 ms); **E2AC = curve 0x21DD(E596>>8)**; **E54C = cal 0x341E +
  2·E2AC** = 133..533 counts (0.53..2.1 ms). E2AB = scaled battery for the cranking/priming battery corrections.
* **Per-cylinder split** (`inj_calc_cyl_pulses` 0x13A692, med): normally every cylinder gets E54A. With FD14.3 the
  cylinders are fuelled in two pairs with factors from curves 0x1DE6/0x1DEF or 0x1DD4/0x1DDD (coolant), maps
  0x1D80/0x1D2F (MAP-vs-baro × RPM), or 0x1E01/0x1DF8 (cold E290 path), each scaled by the purge factor E0CB·cal
  0x1DD3. FD40.12 (start class 0x40 armed, `fuel_start_classify`) applies fixed per-cylinder trims: **E3 has two sets**,
  cal 0x1D27/0x1D29/0x1D2B/0x1D2D when idle closed loop FD26.7 is clear and 0x1D28/0x1D2A/0x1D2C/0x1D2E when set (all
  0x80 = ×1.0, so no effect with this calibration) (high). Purpose of the FD14.3 pair split: low.
* **Injection phasing** (high/med): end-of-injection angle **E264 = blend(curve 0x1CED(RPM), curve 0x1CD9(RPM), E265)**
  (`inj_calc_eoi_angle` 0x13A08C, 32 ms; units 3° CA, 0xF0 = 720°; cal 0x14D bit 7 → fixed cal 0x1D04; bit clear in
  E3). E265 ramps up by cal 0x1D01 (= 4) when FD68.6 (full throttle) and CLT > cal 0x1D03 (= 176), else down by cal
  0x1D02 (= 2) (`fuel_crank_decay` 0x13A018). Start angle E267[i] = E264 − E556[i]·RPM32·17/65536 clamped 4..0xF0;
  early pulse E266[i] likewise from E554[i]. `inj_load_isr_vars` 0x12E390 copies E554/E556 to **F986[i]/F98E[i]**
  (pulse, T1 counts) and E266/E267 >> 1 to F97E[i]/F982[i] (angles) for the crank-tooth scheduler. **E3 retimes the
  injection**: both EOI curves start at 150 (450°) below 1200 rpm and rise more slowly (curve 0x1CD9 at 6000 rpm 233
  vs E2 240; curve 0x1CED at 1000 rpm 150 vs 167) (high, values; effect on mixture preparation not assessed).
* **Injector ISRs** (high): `isr_cc13_inj0` 0x114120, `isr_cc14_inj1` 0x114226, `isr_cc11_inj2` 0x11432C,
  `isr_cc12_inj3` 0x114432 (one per injector, outputs P2.13/.14/.11/.12, compare = T1 + F98E[i] (or F986[i] within 60
  teeth of the reference tooth 0xF764 when FD60.10) + F762). F762 = per-event extension byte, written only by indirect
  code (low). **E3:** a cut cylinder (0xFDCA.n / 0xFDBC.n) now disables the compare channel and clears its interrupt
  request instead of leaving the compare armed; the E2 deferred-phase test (FD66.11) is gone (high, b07).
* **Start sequencing** (`inj_start_sequence` 0x13A41C, `inj_state_machine` 0x13A2D6, state E566): 0x20 → 0x30
  counts start events (curve 0x1D1A(CLT)), 0x40..0x47 enables cylinders one by one (delay cal 0x1D23 = 0), 0x10 =
  priming, 0x50 = run, 0x60 = overrun cut with re-enable cylinder by cylinder (delay curve 0x1D10(RPM/32),
  FD46.7..14). E3 curve 0x1D10 = [25×6, 10, 0, 0] (E2 [19,19,19,25,25,25,10,0,0]): slower resume at low RPM.
* **Priming pulse** (`inj_calc_prime` 0x139DEA, med): E262 = curve 0x1C90(CLT) · restart factor E227 · baro corr
  (cal 0x1C8D = 70), or cal 0x1C8C on MAP fault; · curve 0x1C9B(battery) if cal 0x13D bit 7 (clear in E3) and cold;
  published to F97C by `inj_prime_publish` 0x12E360. E3 removed the E2 coolant-window inhibit flag (E2 FD6A.7, cal
  0x1D1A/0x1D1B; window was empty, so no change).
* **Asynchronous tip-in pulse** (`inj_calc_extra_pulse` 0x13A0DE via `os_task12_cyl` 0x13A648, med): per cylinder,
  when E18F exceeds the cylinder's captured load (E270..E273, `inj_capture_cyl_load` 0x13AD82) by cal 0x1D05 (= 28),
  an extra pulse E5CC = curve 0x1D07(CLT)·Δload + dead time is fired through `inj_fire_async_pulse` 0x12E4AE.

## 4. Enrichments

* **Cranking** (`fuel_calc_pulse` 0x139EDA while FD1A.1 = cranking, high): E550 = curve 0x1CA4(CLT) · curve
  0x1CB5((RPM−64)/4) · (1 − cal 0x1C8D·E7F8/32768) · 2·E227/256 [· curve 0x1CCF(battery)·2/256 if FD46.1]. After start
  E550 decays by 16·curve 0x1CBE(CLT) per 180° (`fuel_crank_decay` 0x13A018) and fuel = max(running fuel, E550). Crank
  exit: RPM/32 > cal 0x937 (19 = 608 rpm) (`fuel_cut_logic` 0x12962C). E227 (`fuel_restart_factor` 0x13847A) = 255
  normally, else lerp toward curve 0x1C0A(E769) when the coolant is within cal 0x1C14/0x1C15 (10/10) of the stored
  shutdown coolant E768 (hot-restart / soak factor; low).
* **Start classification** (`fuel_start_classify` 0x137982, OS job 2, med): picks start class
  E216 ∈ {0x10..0x60} from five coolant-indexed duration curves (0x3358, 0x32D0, 0x32F2, 0x3314, 0x3336). **E3 adds:**
  an exit to class 0x60 when cal 0x1BED ≠ 0 and FD6E.10 (cal 0x1BED = 0: inactive), and extra gates on the class-0x40
  arm FD40.12 (cal 0x13B bit 3 / FD68.11, RAM 0xE0C6.4 / immobilizer status bit 0, and an idle-closed-loop time limit
  curve 0x3314 − cal word 0x337A) (med; b31).
* **After-start** (`fuel_calc_enrich` 0x13B542, `fuel_afterstart_decay` 0x13B86C, med): E58E initial = curve
  0x1F7D(CLT) · E227 factor (gain cal 0x1FB0 = 200), or curve 0x1F8E(IAT) for a hot restart (thresholds cal
  0x1F9F..0x1FA2); every E292 ticks (curve 0x1FA3(CLT) or cal 0x1FAE) E58E ·= cal 0x1FAF/256 (252/256).
* **Warm-up** (`fuel_calc_enrich`, med): E293 = curve 0x1FBC(CLT) (80 cold → 32 warm; curve 0x1FB3 when the FD6C.11
  alternate timer runs, counters E074/E075 from cal 0x1FCD/0x1FCE), E294 = row of map 0x1FCF (RPM × E299),
  E295 = curve 0x2083(CLT) (weight, 0 when warm). **E296 = (E58E/256 + 2·E293 + (E294−128)·E295/128)/2**.
  E3 leans the mid warm-up: curve 0x1FBC points 3..7 = 44,40,38,36,35 (E2 50,46,42,39,36).
* **Full-load (power) enrichment** (med): E297 = map 0x2094(RPM × E299) (flat 32) + curve 0x2148(CLT) − 128.
  E290 = blend(E296, E297, E214); E214 ramps by cal 0x1BA6 (= 8) in `ign_afterstart_weight_update` 0x1376A2.
  E290 = 0x20 (neutral) while FD40.3 (monitor E test; never active in E3). Full-load detection FD1A.12
  (`fuel_fullload_detect` 0x129A8A): E18F > E0E7 + hysteresis cal 0x99F (= 4), E0E7 = curve 0x0977(RPM) (0x098B if
  FD4A.12) + IAT/knock term curve 0x0963(RPM). **E3 threshold curve 0x0977** = 255 up to 2450 rpm, then 202/174/149/
  101/69 at 2900..4200 rpm and 0 from 4450 rpm (E2: 224 up to 3200 rpm, 218..32 above): in E3 full load is never
  detected below ~2450 rpm and always above 4450 rpm (high bytes, med effect).
* **Full-load lambda / component protection** (`lam_calc_ol_target` 0x13062A, med): E181 = cal 0x1493 (**0xA8**,
  E2 0x99) below E0E7; above it interpolated toward **curve 0x14EC(RPM)** (curve 0x1500 if FD4A.12, all 0) by
  (MAP−E0E7)/(255−E0E7); minimum cal 0x1496 (0xBA) at full throttle; + cal 0x1514 (= 90)·E144 above RPM/32 cal 0x1515
  (= 94); + IAT term cal 0x1516 (= 82)·E251. In open-loop state 2 the lambda factor E406 ramps (cal 0x2D6E per step)
  to E181<<8 (E406 = 0x8000 = lambda factor 1.0). **E3 curve 0x14EC** = 128 (neutral) up to 2450 rpm, then
  220/215/227/227 and 255 from 4200 rpm (E2: 150 up to 3200 rpm, rising to 255 at 6000 rpm). Open-loop request
  FD2A.6 after delay curve 0x151C(RPM) (`lam_fullload_delay` 0x130812; E3 [0,0,0,64,64,64,33,3,0]).
* **Acceleration / deceleration — wall film** (`fuel_wallfilm_params` 0x13ADFA, `fuel_calc_base` 0x13B0C8,
  `fuel_wallfilm_update` 0x13B36E, med): target film E584 = E57E·E286·16/256, film E582/E586 tracked with rate E287;
  transient fuel **E580 = (E584 − E582 ∓ deadband E588)·E288·E287** (signed). E286 (film mass) and E287 (time constant)
  come from coolant-banded 5×5 maps (RPM × E18F) through pointer tables prog 0x112344/0x112346/0x112352/0x112354,
  interpolated over CLT 64..192. When the film shrinks (E584 < E582): E288 = curve 0x1F18(CLT), E287 = curve
  0x1F29(CLT). Deadband E588 = curve 0x345A / 0x3448 (CLT, by direction) or 0x3436 during the crank window E02C =
  curve 0x1F3A(CLT). Big tip-in flag FD48.11 from curve 0x346C(CLT); E28F = curve 0x1F43(CLT). Option cal 0x3482
  (= 0) would replace the model with curves 0x1F67/0x1F70 over E28E. E3 changes: crank-window deadband 0x3436 =
  6000/3000 (E2 216..21: practically no transient fuel in the start window), tip-in threshold curve 0x346C =
  100..300 (E2 300..600) (high, values). The MAP-lead term E456 (§2) is the second
  acceleration path.
* **Overrun fuel cut** (`fuel_cut_logic` 0x12962C, 8 ms, high for structure, med for meaning): FD1A.2 = overrun
  active, **FD1A.3 = cut**, state byte E2D6 = 0x10/0x20/0x30. Entry (`fuel_cut_closed_throttle` 0x1299C6,
  `fuel_cut_entry_check` 0x129A32): closed throttle FD68.5 (or MAP < baro·cal 0x943/256 if FD8C.12); after-start
  inhibit curve 0x0938(CLT) expired; then either
  - no valid gear (`vss_nv_ratio` E2B0 outside [cal 0x942, cal 0x941], `fuel_cut_gear_invalid` 0x1299A4):
    coolant > cal 0x944 (**109**, E2 123) and RPM/32 > idle target E13E + cal 0x94B (30 → +960 rpm)
    [re-arm FD1C.4: cal 0x946 = 26; with A/C on (FD68.15, `ac_torque` ≥ cal 0x954 = 0): cal 0x94A = 30], or
  - valid gear: coolant > cal 0x945 (123) and RPM/32 > E13E + cal 0x948/0x947 (98 → +3136 rpm);

  MAP < cal 0x94C (255); delay E045 = cal 0x956 (0), or cal 0x955 (64) when FD8C.12/FD8C.7. Cut kept while RPM/32 >
  E13E + cal 0x952 (**10 → +320 rpm**, E2 16 → +512) [A/C: cal 0x953 = **5**, E2 16; gear path FD1C.5: cal 0x949 =
  23]; leaves when RPM/32 ≤ E13E + cal 0x94F (27 → +864 rpm; A/C cal 0x950 = 29) and E197 > cal 0x951 (42), or the
  throttle opens (`fuel_cut_exit` 0x129A6A). Resume is cylinder by cylinder (start state 0x60, curve 0x1D10).
* **Rev limiter** (high): fuel only (FD1A.10 zeroes all pulses in `inj_calc_cyl_pulses`). RPM (E468) > **cal 0x2C62 =
  6000 rpm** → cut; release below limit − **cal 0x2C68 = 9 rpm**. With FD1C.9 (coolant > cal 0x958 = 160 after the
  cold-start timer E050 from curve 0x0959(coolant at start), all 0) the limit is cal 0x2C64 (E2B0 < cal 0x957 = 63) or
  cal 0x2C66 (both 6000); FD4A.12 → **cal 0x2C60 = 5500 rpm**. FD1C.12 = within cal 0x2C6A (100 rpm) of the limit.
* **Flood clear** (med): FD1A.11 (fuel off while cranking FD1A.1 with full throttle FD68.6 and CLT < cal 0x962 = 64,
  not with a TPS fault FD8C.12).

## 5. Closed-loop lambda

* **Sensors** (`lam_read_sensors` 0x13143A, 8 ms, high): upstream O2 = A/D **0xF9A6** (ch7, descriptor prog 0x116134)
  → E43E → **E189** (`lam_o2_up`); downstream O2 = A/D **0xF9AA** (ch5, descriptor 0x116146) → E438 → **E188**
  (`lam_o2_down`) (cal 0x13D bit 0 = 0; with the bit set F9AA is a reference subtracted from F9A6). Rich/lean:
  E189 ≥ **cal 0x14B (46)** → FD2C.4 = rich (FD2C.5 = previous). Diagnosis: fault slot 0x10 upstream (high > cal
  0x15A8, low < cal 0x15AB in closed loop, no switch cal 0x15AC/0x15AD), slot 0x11 downstream (high > cal 0x15B0,
  low < cal 0x15B2 while the rear trim runs, no lean response in overrun > cal 0x15B3), slot 0x14 A/D reference.
  **E3 enables the downstream checks** (cal 0x15B0 0xFF → 0xF6, 0x15B2 0x00 → 0x02, 0x15B3/0x15B4 0xFF → 0x25,
  0x15B6 0 → 1) and the upstream symptom bytes (cal 0x15BF..0x15C1). OBD codes: slot 0x10 → P0130, slot 0x11 → P0136
  ([obd_monitors.md](obd_monitors.md) §6). FD2C.13 (downstream sensor heated) when the heater time E18B > cal 0x15B7.
* **Heaters** (`lam_heater_control` 0x13198A, 4 ms, med): heater 1 (upstream, `lam_heater1` 0x131D80, request FD6E.3,
  pin driver `lam_heater1_drive` 0x11FF96) on while MAP < curve 0x15C5(RPM) (minus cal 0x15CE hysteresis) and
  vehicle speed E2AF < cal 0x15CF; soft start cal 0x15DD..0x15E4. Heater 2 (downstream, `lam_heater2` 0x131ECE,
  FD6E.4, `lam_heater2_drive` 0x11FFB2) after delay E440 = curve 0x2DF4(CLT), MAP curve 0x15D1(RPM), hysteresis cal
  0x15DA..0x15DC. **Heater 2 runs only if cal 0x13B bit 1 is set: E3 0xC6 (set), E2 0x84 (clear) — the downstream
  heater is driven only in E3.** Heater resistance E450/E452 from ADC 0xF924/0xF926/0xF928 (limits cal
  0x2E0C..0x2E12), faults slot 0x29 (upstream) / 0x2B (downstream), which have no OBD P-code; the heater circuit codes
  P0135/P0141 come from the output-stage diagnosis (slots 0x28/0x2A).
* **Enable** (`lam_state_machine` 0x130026, 32 ms, high): RPM/32 < cal 0x1497 (160 = 5120 rpm), sensor ready, no fuel
  cut, (not idle or CLT > cal 0x1498), E54A > cal 0x2D70 (= 69), MAP > threshold (cal 0x1499/0x149A − baro·cal
  0x149B), CLT > cal 0x149C (94), FD42.10, no full-load request FD2A.6, several diag flags clear → FD2A.10. State
  E410: 0 off → 1 wait (E414 = word curve cal 0x2D54 over the **E3-only 13-point coolant axis cal 0x1485**; E2 used
  9 points) → 3 delay E17F (cal 0x1494/0x1495) → 4 closed loop (`lam_cl_start` 0x130718 sets FD6A.7); 2 = open-loop
  full-load enrichment (ramp to E181).
* **PI controller** (`lam_controller` 0x1302E4 dispatcher, 8 ms, high): factor **E406** (0x8000 = 1.0), authority
  limits in `lam_clamp` 0x131002 (cal 0x1545/0x1546 = 0xFF/0xFF, only when FD8E.15). On each sensor switch
  (`lam_on_switch` 0x13094C) a proportional jump **E183** = curve **0x14CD**(RPM) (`lam_calc_pjump` 0x13075C;
  transient curves 0x14D8/0x14E1 = 0; cal 0x14CB at very low load) plus the asymmetry/bias E41C = curve
  **0x14A2**(load) (curve **0x14AB** when vehicle speed E2AF ≥ cal 0x14A1 = 55) −128, ·16, **plus the downstream trim
  E424** (§5a). Between switches `lam_integrate` 0x130B0E adds/subtracts E2E9 per call = curve 0x14B9(RPM) · curve
  0x14C2(load)/256 (`lam_calc_int_step` 0x130E64; fixed cal 0x14B8 = 8 on the alternate branch; boost cal
  0x14EA/0x14EB = 0, i.e. inactive; purge-learning step E0CC when FD16.7). FD2A.0 = integrator slow latch (factor close
  to the last switch value): slope RPM·cal 0x14B7. E40A = accumulated jump (cap cal 0x2D76). E40E = mean of the last
  rich/lean peaks; `lam_mean_update` 0x1304AE keeps `lam_factor_mean` E408. `lam_forced_excursion` 0x130BC4 /
  `_end` 0x130D80 = forced rich/lean step (enable `lam_test_enable` 0x130F7E; step curves cal 0x1528/0x1531 all 0 in
  E3 and E2) (low). **E3 bias curves are richer-biased**: 0x14A2 = [115,115,115,115,110,100,100,100,100] (E2
  [100,100,90,80,76,72,68,68,68]), 0x14AB = [120,120,115,110,90×5] (E2 [100,100,90,80,72,64,60,60,60]) (high, values).
* **Adaptives** (`lam_adapt` 0x11F50C 8 ms, `lam_adapt_learn` 0x11F858 job 4, `lam_adapt_init` 0x11FB8C,
  `lam_adapt_nv_restore` 0x11F11E, med): stored in the NVM mirror: **E7E0 = additive trim, E7E1 = multiplicative
  trim** (128 = neutral), per-band learn cells **E7E7..E7EB / E7EC..E7F0** (upper/lower bound of the mean lambda E408
  in 5 load bands of E458: start cal 0x0A6 (42) + 0x0A7, width cal 0x0A8 (32)), learned counters E7E2..E7E6, cycle
  counter E7C0. A 5-band weighted least-squares fit with coefficient tables cal 0x2A4A/0x2A54 turns the band values
  into offset (E096) and gain (E097) (fast copies) and E7E0/E7E1 (stored; limits cal 0x0BE/0x0BF, 0x0C0/0x0C1 =
  0x40/0xC0; fast limits cal 0x147..0x14A; commit thresholds cal 0x0BC/0x0BD = 5). Active values E094/E095 = E096/E097
  (or the stored ones at full load FD1A.12). Learning needs warm engine (cal 0x0A2 = 0xB8 / 0x0C9 = 0xD0), closed loop
  FD6A.7, RPM/32 < cal 0x0A3 (133), stable load (|load − E18F| < cal 0x0A4 = 16) and E40A = 0. All learning cal is
  unchanged from E2. The adaptives are checked by the OBD fuel-system monitor `lam_adapt_run` 0x135D16.
* **Canister purge** (`lam_purge_control` 0x125DBE 64 ms + `lam_purge_duty_schedule` 0x1266F8, `lam_purge_factor`
  0x12690E, `lam_purge_learn` 0x126534, `lam_purge_adapt_fast` 0x1264B6 / `_slow` 0x1264EC, med): purge flow from word
  map **0x2AA0** (RPM × MAP) → E348 → E34C, valve duty E34A (PWM 8/20 Hz by running state, cal 0x194/0x195). Modes:
  part-load (closed loop, load ≤ cal 0x17B), no-learning, idle (cal 0x174/0x175 = 255: never). Enable: CLT > cal
  0x171 (160 = 60 °C), IAT > cal 0x172 (80 = 10 °C), open delay cal 0x16F (63 × 64 ms). While learning (state 0x20,
  FD16.4) the lambda deviation is learned as vapour concentration **E350** (0xFFFF = clean), giving the purge fuel
  factor **E0D1 → E0CA** (255 = clean air, ramped at rate curve **0x017C**(RPM)) and E0CB = 65536/(E0CA+256)
  (`lam_purge_pair_split_calc` 0x1268F2) for the pair split. The purge idle-air compensation E346 = E34C·cal 0x198/256
  goes to the idle controller. E3: flags moved to the byte E0D0 (E2 FD1A.14..FD1C.4); calibration unchanged. No purge
  flow (EVAP) monitor exists in either image; only the valve circuit is diagnosed (P0443, output-stage slot 0x27).

### 5a. Downstream O2 trim (rear loop) — active in E3

Code identical to E2 (E2 0x12F9BC-0x12FD99, moved to E3 0x131036-0x1313D3); E2 never ran it because the enable bit
was clear. All rear-trim calibration (cal 0x1547-0x15A7, 0x2DC0-0x2DE1) is byte-identical to E2.

| Item | E3 | Detail | Conf |
| --- | --- | --- | --- |
| Enable | `lam_rear_enable` 0x13137C → FD6A.5 | `fuel_options` **cal 0x132 bit 3** (E3 0x88 set, E2 0x80 clear), upstream closed loop FD6A.7, rear delay E428 expired, RPM/32 > cal 0x1549 (33 = 1056 rpm), E18F > cal 0x154A (36), FD2A.4/FD2A.7 clear, no O2/heater faults (FD8E.14, FDDC.14, FD9A.14, FDE8.14, FD90.1/.2, FDDE.1/.2) | high |
| Start delay | `lam_rear_delay_set` 0x1313D4 → E428 | word curve cal 0x2DCA(CLT), clamp cal 0x2DC8 when FD70.3; reloaded at reset (`lam_rear_reset` 0x131036, key-on) | med |
| Sensor filter | `lam_o2_down_slew_filt` 0x131904 (32 ms) → E42E | slew limit cal 0x15B5 | med |
| Controller | `lam_rear_control` 0x131052 (64 ms) | error = E42E − target E187; target = map cal 0x154C (load × RPM, values 65..77 raw) or cal 0x15A7 when cal 0x14E bit 5 (clear); P term E42A (cal 0x1548 = 50), integral E42C (cal 0x1547 = 100), learned offset E426; total **E424** saturated to limits cal 0x2DC0/0x2DC6 (−3000/+2000), 0x2DC2/0x2DC4 (FD40.12 path, 0/0) or 0x2DDC/0x2DDE (−5000/+5000) | med |
| Long-term learn | `lam_rear_learn` 0x131272 (512 ms) → E426 | moves part of E42C into E426 in a stable window (cal 0x159D-0x15A2), rate cal 0x15A5 (3); forced value cal 0x2DE0 when cal 0x14E bit 6 (clear) | med |
| Effect | `lam_on_switch` 0x13094C | E424 is added at each upstream switch, shifting the upstream switch point (the mixture) according to the post-catalyst sensor | high (code), med (direction/size) |
| Diagnosis use | monitor C (`diag_mon_c_run` 0x136006) checks E426 against a window; catalyst monitor uses E188 | see obd_monitors.md | med |

Car check: in warm closed loop above 1056 rpm FD6A.5 should be set and E424 non-zero; with the trim disabled
(E2 behaviour) E424 stays 0.

## 6. Key RAM variables

| RAM | Name | Meaning | Conf |
| --- | --- | --- | --- |
| E590/E592 | load_map_w | filtered MAP, ADC·64 | high |
| E29A | sens_map | MAP byte = ADC/4 | high |
| E7F8 | load_baro_inv | 255 − baro (NVM mirror) | med |
| E299 | load_map_plus_baro | MAP + E7F8 | med |
| E18F | load_map_pred | predicted (transient) MAP | med |
| E456 | load_map_lead | signed MAP lead for accel/decel | med |
| E0D7 | fuel_ve | VE map output | high |
| E291 | fuel_density_corr | charge density correction | med |
| E57E | fuel_base | base fuel quantity | high |
| E580 | fuel_wallfilm | transient fuel | med |
| E290 | fuel_enrich | warm-up/after-start/full-load enrichment, 32 neutral | med |
| E552 | fuel_eff_pw | effective pulse before vacuum corr | high |
| E54A | inj_eff_pw | effective pulse (T1 counts) | high |
| E54C | inj_deadtime | dead time (T1 counts) | high |
| E550 | fuel_crank | cranking fuel | high |
| E556+4i | inj_pw_slot0.. | final per-cylinder pulse | high |
| E554+4i | inj_pw_early_slot0.. | early/second pulse | med |
| F98E+2i / F986+2i | inj_pw_b / inj_pw_a | pulses handed to the ISRs | high |
| E264 / E265 | inj_eoi_angle / inj_eoi_blend | end-of-injection angle (3°) / blend | med |
| E406 / E408 | lam_factor / lam_factor_mean | lambda controller factor (0x8000 = 1) / mean | high |
| E181 | lam_ol_target | open-loop lambda target | med |
| E189 / E188 | lam_o2_up / lam_o2_down | sensor bytes | high/med |
| E42E / E424 / E426 | lam_o2_down_filt / lam_rear_trim / lam_rear_offset | downstream trim chain | med |
| E094 / E095 | lam_adapt_add / lam_adapt_mul | adaptives in use | med |
| E7E0 / E7E1 | lam_adapt_add_nv / lam_adapt_mul_nv | stored adaptives | med |
| E0CA / E350 | lam_purge_factor / lam_purge_conc | purge vapour fuel factor / learned concentration | med |
| E2B0 | vss_nv_ratio | engine/vehicle speed ratio (gear indicator) | high |
| FD1A.3 / .10 / .11 / .12 | cut / rev limit / flood / full load | | high/high/med/med |
| FD6A.7 / FD6A.5 | upstream closed loop / rear trim active | | high |

## 7. Open questions

* Exact T1 tick (4 µs assumed from the angle conversion) and MAP sensor kPa/V; O2 byte to voltage scaling.
* F762 source (written indirectly), meaning of the early pulse E554 (start/prime double injection?).
* FD14.3 pair-split mode and maps 0x1D80/0x1D2F/0x1DD4.. purpose.
* E191 vacuum correction and E382/map 0x0837 meaning; E227 hot-restart factor inputs (E768/E769).
* Wall-film parameter scaling (E287/E288 units) not derived; why E3 sets the crank-window deadband to 6000/3000.
* Direction and size of the downstream trim effect on the car (watch E424, FD6A.5, E188).
* Meaning of FD6E.10, FD68.11 and RAM 0xE0C6.4 in the new start-classifier gates.

## E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
| --- | --- | --- | --- | --- |
| Downstream O2 trim enable | cal 0x132 bit 3 (0x88) | cal 0x335 bit 3 (0x80) | rear PI loop runs and shifts the upstream switch point (§5a) | high |
| Downstream O2 trim code | 0x131036-0x1313D3 | 0x12F9BC-0x12FD99 | moved, identical | high |
| Downstream O2 heater enable | cal 0x13B bit 1 (0xC6) | cal 0x33E bit 1 (0x84) | heater 2 driven only in E3 | high |
| Downstream O2 diagnosis | cal 0x15B0-0x15B6, 0x15BF-0x15C1 | cal 0x1672-0x1678, 0x1681-0x1683 | enabled (E2 thresholds 0xFF/0x00) | high |
| Open-loop default target | cal 0x1493 = 0xA8 | cal 0x1555 = 0x99 | richer base target below the full-load threshold | high (value), med (effect) |
| Open-loop target curve | cal 0x14EC = 128 ×11, 220..255 | cal 0x15AE = 150 ×13, 166..255 | neutral below 2450 rpm, steeper above | high |
| Full-throttle minimum | cal 0x1496 = 0xBA | cal 0x1558 = 0xBB | −1 | high |
| Full-load threshold curve | cal 0x0977 | cal 0x0B7A | full load only above ~2450 rpm, forced above 4450 rpm | high (bytes), med |
| Full-load open-loop delay | cal 0x151C | cal 0x15DE | longer delay at mid RPM (points 5/6: 29/4 → 64/33) | high |
| Closed-loop wait curve | cal 0x2D54 on 13-point axis cal 0x1485 | cal 0x27F4 on 9-point axis prog 0x111ADB | finer cold resolution, same endpoints | high |
| Lambda bias curves | cal 0x14A2 / 0x14AB | cal 0x1564 / 0x156D | higher bias (richer switch point) | high (values), med (direction) |
| MAP lead gains / filter | cal 0x1610, 0x1619, 0x166E | cal 0x16D2, 0x16DB, 0x1730 | less transient lead | high |
| VE map | cal 0x066C | cal 0x086F | 51 of 180 cells changed | high |
| Warm-up / after-start curves | cal 0x1FBC, 0x2083, 0x1F7D, 0x1FA3 | cal 0x2076, 0x213D, 0x2037, 0x205D | slightly leaner mid warm-up, faster after-start decay at mid CLT | high |
| Cranking / priming curves | cal 0x1CA4, 0x1C90 | cal 0x1D62, 0x1D4E | one or two points changed | high |
| EOI angle curves | cal 0x1CD9, 0x1CED | cal 0x1D97, 0x1DAB | earlier end of injection at low/mid RPM | high |
| Overrun-cut resume step | cal 0x1D10 | cal 0x1DCE | 19 → 25 at low RPM | high |
| Overrun cut min coolant (no gear) | cal 0x944 = 109 | cal 0xB47 = 123 | cut allowed from ≈ 28 °C (E2 ≈ 37 °C) | high (value), med (°C) |
| Overrun cut hold offsets | cal 0x952 = 10, 0x953 = 5 | cal 0xB55 = 16, 0xB56 = 16 | cut kept down to idle + 320 rpm (A/C +160) | high |
| Wall-film calibration | cal 0x3436, 0x3448, 0x346C | cal 0x2ECC, 0x2EDE, 0x2F02 | larger crank-window deadband, lower tip-in thresholds | high (values) |
| Start per-cylinder fuel trims | `inj_calc_cyl_pulses` 0x13A692, cal 0x1D27..0x1D2E (2 sets by FD26.7) | 0x139BA0, cal 0x1DE5..0x1DE8 (1 set) | all 0x80: no effect | high |
| Start classifier | `fuel_start_classify` 0x137982, cal 0x1BED, 0x337A | 0x136F84 | new class-0x60 exit (inactive) and new FD40.12 gates | med |
| Prime coolant-window flag | removed | FD6A.7, cal 0x1D1A/0x1D1B | E2 window empty: no change | high |
| Injector ISRs on cut cylinder | 0x114120/0x114226/0x11432C/0x114432 | 0x114136/0x114238/0x11433A/0x11443C | channel disabled instead of compare left armed | high |
| Purge flags | byte E0D0 bits 1-7, FD16.2-.7 | FD1A.14-FD1C.4, FD1A.8-.13 | relocation only | high |
| Option-byte block | cal 0x132-0x14E | cal 0x335-0x351 | −0x203, values unchanged except 0x132, 0x13B (and 0x13F, 0x140 in OBD) | high |
| ADC descriptors | prog 0x11237E (MAP), 0x11239C (battery), 0x116134.. (O2) | 0x112094, 0x1120B2, 0x115E4A.. | contents identical | high |

## Corrections to the E2 document

* **E282 (E3 E2B0)** is `vss_nv_ratio`, the engine-speed/vehicle-speed ratio used as a gear indicator, not an A/C
  pressure or other analogue input (open question in E2 §7; b35/names, high). It selects the gear-valid overrun
  thresholds and the rev-limit set.
* **E281 (E3 E2AF)** is the vehicle speed `vss_speed`, not an "exhaust temperature model": the lambda bias uses the
  second curve above a speed (cal 0x14A1), and heater 1 is switched off above a speed (cal 0x15CF) (b27, high).
* E2 §5 did not describe the **downstream O2 trim** (E2 0x12F9BC-0x12FD99) or the downstream heater path; both exist
  in E2 but are disabled by cal 0x335 bit 3 = 0 and cal 0x33E bit 1 = 0 (high).
* Purge enable thresholds: coolant is cal **0x374** (= 160) and IAT cal 0x375 (= 80) in E2 (E3 0x171/0x172); cal 0x376
  (= 0) is not the coolant limit (b19, high).
* FD30.0 (E2; E3 FD2A.0) is the integrator "slow" latch (factor near the last switch value, slope ∝ RPM), not a
  fault ramp (b27, med).
* The open-loop target also has an IAT term (cal 0x15D8·E223 in E2; E3 cal 0x1516·E251) besides the knock term
  (b26, med).
* Overrun-cut entry has two coolant limits, cal 0xB47 (no valid gear) and 0xB48 (gear valid), and A/C variants of
  every RPM offset selected by FD6C.15 / `ac_torque`; the E2 text merged them (high, 0x12962C asm).
