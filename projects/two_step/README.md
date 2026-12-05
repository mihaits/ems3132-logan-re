# Subproject: two-step launch limiter (E3)

**Goal.** A second, lower rev limit that is active only while the car is stopped and a trigger is held, so the
engine sits at a fixed launch RPM; the normal 6000 rpm limit applies as soon as the car moves.

**Target.** E3 software **S110140023A** (cal 8201010375). All addresses are E3.

**Status.** Design and a build script. The script builds and checks an image file. Nothing is assembled into the
car's ECU and nothing is flashed. Untested on a bench or car.

| File | Contents |
| --- | --- |
| `README.md` | this design |
| [`build_two_step.py`](build_two_step.py) | applies the changes below (fuel or spark cut) to a 256 KB E3 image and recomputes the CRC stamps |

## 1. Key finding: the stock code already has a two-step (high)

The fuel rev limiter in `fuel_cut_logic` 0x12962C (8 ms task) has two limits:

| Flag FD4A.12 | Limit | Release |
| --- | --- | --- |
| 0 | cal 0x2C62 = 6000 rpm (0x2C64/0x2C66 when warm, also 6000) | limit − cal 0x2C68 (9 rpm) |
| 1 | **cal 0x2C60 = 5500 rpm** | cal 0x2C60 − 9 rpm |

`vss_pulse_monitor` 0x13C49E (4 ms task) sets FD4A.12 (code at 0x13C550-0x13C594):

```
if cal 0x0137 bit 7 == 0:  FD4A.12 = 0                         <- stock: 0x0137 = 0x00, feature off
FD68.1 = FDB8.5                                                <- debounced input P2.5
if FD68.1 and (E2B0 > cal 0x2233 or VSS fault FD8C.7):  FD4A.12 = 1, FD76.1 = FDD6.1 = 1 (latched "used")
elif not FD68.1 or E2B0 <= cal 0x2234:                  FD4A.12 = 0
```

E2B0 (`vss_nv_ratio`) is the engine-speed / road-speed ratio. It is **0xFF when the speed sensor sees no pulses**
(timeout in `vss_speed_calc` 0x13C884), so "E2B0 = 0xFF" means stopped or crawling. In the stock calibration
(set 128 / keep 112) FD4A.12 also stays on in low gears, so the factory use is probably a switch-selected low-gear
limit. Calibration-only changes turn it into a launch limiter.

The limiter cuts **fuel only** (FD1A.10 zeroes all injector pulses). It never cuts spark, so no unburnt fuel reaches
the exhaust, and it is safe for the catalyst. It sounds like a soft stutter, not a spark-cut "bang".

## 2. Other things FD4A.12 switches, and what the patch does with them (high)

| Consumer | Stock effect while FD4A.12 = 1 | Patch |
| --- | --- | --- |
| `ign_base_advance_calc` 0x126B92 | base spark map **0x05B8**: 1..42 raw = **7-22° ATDC** (heavy retard, hot exhaust) | copy 0x0199 → 0x05B8, optional retard `--retard` |
| same | warm-up advance term and curve 0x0469 (0..1.1°) are off | none (only a cold engine loses a few degrees) |
| `lam_calc_ol_target` 0x13062A | full-load lambda curve 0x1500 (all 0 → no enrichment beyond cal 0x1493 / WOT minimum 0x1496) | copy 0x14EC → 0x1500 |
| `fuel_fullload_detect` 0x129A8A | full-load threshold curve 0x098B (all 0 → full load always detected) | copy 0x0977 → 0x098B |
| `diag_mon_d_enable_cond` 0x136D7E | **misfire monitor paused** | none. This is wanted: the fuel cut does not raise P0300-P0304 |
| `ign_altmode_switch` 0x13CB80 | blocks entry to an alternate mode | none (that function is dormant: cal 0x013B bit 0 = 0) |
| FD76.1 / FDD6.1 | latched "alternate limit was used" | none. FD76 is in LID 0xA3, so a logger can see it |

After the copies, the engine runs exactly as stock while the launch limit is active, apart from the limit itself.

## 3. Changes made by `build_two_step.py`

| Where | Stock | New |
| --- | --- | --- |
| cal 0x0137 | 0x00 | bit 7 set (0x80); bits 5/6 (knock adaptation) stay off |
| cal 0x2C60 (word, rpm) | 5500 | `--rpm`, default **3500** (fuel cut) |
| cal 0x2233 / 0x2234 | 128 / 112 | **0xFE / 0xFE**: on only while E2B0 = 0xFF (stopped), off at the first valid speed reading |
| cal 0x05B8 (20×9) | retard map | = cal 0x0199 − `--retard` (°, 0.375° steps) |
| cal 0x1500, cal 0x098B (20 each) | zeros | = cal 0x14EC, cal 0x0977 |
| prog 0x114EDA, 0x115488 (`--cut spark` only) | factory spark-cut test blocks (88 B each) | launch spark cut (§5) |
| cal 0x2900 (word) | 0 | `--cut spark`: spark-cut rpm; cal 0x2C60 then = rpm + `--fuel-margin` (default 250) |
| prog 0x13C55E (`--trigger wot` only) | `4A 5C 34 51` bmov FD68.1, FDB8.5 | `4A 34 34 61` bmov FD68.1, FD68.6 |
| calibration CRC stamp, cal 0x77F0 | 0x7E7B | recomputed |
| program CRC stamp, 0x110010 | 0xBDFB | recomputed (changes only with `--trigger wot`) |

The script refuses an image that is not S110140023A, whose CRC stamps do not already verify, or whose code at
0x13C55E or in the two coil blocks is neither stock nor this patch. Running it again on its own output with other
options gives the same result as building from stock (`--cut fuel` restores the coil blocks).

```bash
python3 -I projects/two_step/build_two_step.py --in <car read> --out <output image> --rpm 3500 --trigger p25
python3 -I projects/two_step/build_two_step.py --in <car read> --out <output image> --rpm 3800 --trigger wot --cut spark
```

## 4. Trigger: choose one

| | `p25`: switch on input P2.5 | `wot`: full throttle, no wiring |
| --- | --- | --- |
| Activates when | stopped **and** switch active | stopped **and** throttle ≥ 64 % (E29C ≥ cal 0x21A0 + 0x219F = 164, off ≤ 158) |
| Changes | calibration only | calibration + 4-byte code change |
| Wiring | switch to an ECU pin (clutch pedal switch = classic two-step) | none |
| Free-revving at standstill | normal while the switch is off | **always limited at WOT while stopped** |
| VSS fault (FD8C.7) | limit whenever the switch is active, at any speed | **limit at WOT in every gear**: limp-like, but safe |
| Open points | **connector pin of P2.5 is unknown**; input polarity unknown (FDB8.5 = 1 when the pin reads high; P2.5 is not inverted in the debounce mask 0x3A8) | none in the ECU |

Recommendation: start with **`wot`**, because it needs no wiring and every part of the path is confirmed in the code.
Move to `p25` with a clutch switch once the pin is found (§7), if a free rev at standstill is wanted.

## 5. Cut type: fuel (default) or spark

**Stock E3 has no spark-cut limiter, but both coil ISRs contain a factory spark-cut test** (high). At the anchor-tooth
event of each coil cycle (`isr_cc1_ign_coil_a` 0x114EDA, `isr_cc2_ign_coil_b` 0x115488), if cal 0x2900 ≠ 0, it
skips the cycle by a counter (cal 0x2901/0x2902) or a bit pattern (cal 0x2903 + counter 0xF75B). Skipping jumps to
the end-of-cycle state (0x115348 / 0x1158F6): the coil is never charged, so there is no dwell and no spark, and the
flag FD5E.2 / FD5E.3 is set. cal 0x2900 = 0 in E3, so it never runs. Nothing else reads cal 0x2900-0x2903.

`--cut spark` replaces those two 88-byte test blocks with a launch cut (disassembled in Ghidra after patching, high):

```
if FD4A.12 (launch active) and RPM E468 > cal word 0x2900, at the anchor-tooth event in state 0:
    FD5E.2 (coil B: .3) = 1, skip this coil cycle          <- same skip path as the factory test
else: normal dwell and spark
```

- E468 is recomputed every 180° (`crank_calc_rpm` 0x132420), so the decision is made spark by spark. There is no
  hysteresis: the engine dithers around the limit with individual sparks dropped.
- Wasted spark: one skipped coil cycle removes one cylinder's combustion (1+4 or 2+3; the partner is on its exhaust
  stroke).
- **Fuel keeps flowing**, so the fuel limit becomes a backstop at rpm + `--fuel-margin`.
- The misfire monitor is paused while FD4A.12 is set (§2), so the skipped sparks do not raise P0300-P0304.

| | Fuel cut (default) | Spark cut |
| --- | --- | --- |
| Code change | none (`--trigger p25`) | 2 × 88 bytes in the coil ISRs |
| What leaves the cylinder when cut | air only | **unburnt mixture** |
| Sound / feel | soft stutter | sharp crackle, pops in the exhaust |
| Catalyst | safe | **heats up fast, can melt or crack with long holds**: the E3 car has a close-coupled catalyst and catalyst monitoring (P0420) |
| Exhaust | — | backfire risk; O2 sensors see rich, unburnt gas |
| Hold precision | ±9 rpm hysteresis, 8 ms task | spark by spark, every 180° |

Benefit on this naturally aspirated engine: a faster, more consistent hold and the familiar sound. A spark cut does
not build boost here (no turbo). **Recommendation: fuel cut for regular use.** Spark cut only for short holds (a few
seconds), and expect catalyst wear.

Open point (med): `isr_ign_coil_adc_diag` 0x115ABE checks the coil feedback (ADC ch3) against the spark times.
Its fault outputs are low-confidence in the RE, so a skipped cycle might be counted as a coil fault. The factory test
used the same skip path, which suggests it is tolerated. Check on the bench (§7).

## 6. Behaviour to expect

- Stopped, trigger on (fuel cut): engine holds at the launch RPM ±9 rpm (fuel cut on/off every 8 ms pass, hysteresis cal
  0x2C68, shared with the main limiter, so not changed).
- Car starts to roll: the first valid VSS period sets E2B0 below 0xFF, and FD4A.12 clears within a few 4 ms
  passes. At very low speed the computed ratio can also wrap to a small value (byte cast in 0x13C884), which also
  releases the limit early. Early release is the safe direction (med: depends on the VSS timeout and on pulses/km,
  FIRMWARE §18 item 8).
- Trigger released: FD4A.12 clears on the next pass.
- RPM choice: K7M peak torque is about 3000 rpm. 3000-4000 rpm is a sensible range for a front-wheel-drive car on
  street tyres. The script accepts 1000 rpm up to the main limit.

## 7. Needs the car / bench

1. **Base image:** read the car's own ECU first (`../dumper_flasher/`, FIRMWARE §18 item 20), and build from that
   read, not from the repo image (it differs from stock 8201010375 in 27 bytes).
2. **`p25` only:** find the connector pin of P2.5 (continuity, ECU unplugged, FIRMWARE §18 item 10), and its idle level
   with the key on (pull-up or pull-down). Use a switch that drives the pin to the level that sets FDB8.5 = 1 while
   the clutch is pressed.
3. **Bench test on a spare ECU** with the built image: LID 0xA0 / 0x92 show no fault 0x36/0x37 (CRC stamps correct).
   With `--cut spark`, use a crank simulator and two coils (or the coil outputs on a scope): sparks drop out above the
   limit with FD4A.12 set, and no coil fault (FD60 bits, Mode 03, LID 0xAF) appears.
4. **Car test, stopped:** log LID 0xA3 with `../logger/` (FD68.1 trigger, FD76.1 latched, RPM). FD68.1 follows the
   trigger only when cal 0x0137 bit 7 = 1.
5. **Rolling release:** pull away slowly with the trigger held, and check the RPM passes the launch limit at a
   walking pace.

## 8. Relies on

`../../re/e3/subsys/fuel.md` §4 (rev limiter, full-load detection and lambda), `../../re/e3/subsys/ignition.md` §2.1
(base map selection), `../../re/e3/subsys/sensors_idle_ac.md` §2.1 (E2B0), `../../re/e3/subsys/obd_monitors.md` §2.2
(misfire monitor enable), `../../re/e3/subsys/diag_comm_boot.md` §4.2 (CRC checker, stamps),
`../../re/e3/subsys/crank_isr.md` §5 (coil ISRs, factory spark-cut test), `../nitrous/PATCH_RETARD.md` §4 (what stale stamps do), `../../re/e3/tables/TABLES.md` (maps 0x0199, 0x05B8, 0x14EC,
0x1500, 0x0977, 0x098B).

## 9. Next steps

1. Decide the trigger and launch RPM.
2. Read the car's ECU, then build with `--in <read>`.
3. Bench test, then car test as in §7.
4. Optional: combine with the nitrous retard patch (`../nitrous/`). Both change the calibration, so build them in
   sequence and recompute the stamps once at the end. The script already recomputes them on any input that verifies.
