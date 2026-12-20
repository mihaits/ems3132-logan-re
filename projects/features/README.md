# Subproject: runtime feature switch and burble (plan)

**Goal.** Turn the tuning features on and off without reflashing: the two-step now, a mild overrun burble and later
features too. First a switch that needs no tools (a throttle-pedal gesture with a dash-lamp answer), then a switch from
the laptop or the phone over the existing K-line adapters. Plus a gentle burble mode built mostly from calibration.

**Target.** The owner's car: E2 code S110140011A with calibration 8200483739. All addresses are E2.

**Status.** Plan only (2026-12-20), nothing built or flashed. Owner's order: switch C (pedal gesture) first, then A
(narrow `3D` write); the burble after the switch exists, so it can be off by default.

## 1. Feature byte

One byte in free RAM holds the state of every feature: per feature 2 bits, 0 = calibration default, 1 = force on,
2 = force off. It is cleared at power-up, so a setting lasts until the ignition goes off and a bad setting cannot stick.
The features read it: the two-step through its FD50.0 decision in `vss_pulse_monitor` 0x13B95C
(`../two_step/README.md` §2), the burble through the overrun fuel-cut entry delay (§4). Open (no car needed): pick an
address the code never uses inside the RAM windows of prog 0x111A28 (so option A can reach it), check its power-up
clearing, and check it is no immobilizer or EEPROM-mirror cell (FIRMWARE §11, §12).

## 2. Switch C: throttle-pedal gesture (first)

Ignition on, engine not turning: fully press the pedal three times within 5 s toggles the two-step; four times toggles
the burble (counts to be chosen). A small task-level patch counts transitions of the full-throttle flag FD6C.6 (or
relative TPS E26E, `sens_tps_relative` 0x13B560) while rpm E444 = 0 and writes the feature byte. No tool, no wiring.
Engine running: gestures are ignored.

**Confirmation on the dash.** The engine ECU drives two lamps through its output image FDB4 (FIRMWARE §9.2):

| Output | Request | Lamp | Conf |
| --- | --- | --- | --- |
| FDB4.9 | FD70.10 (`aux_output_fdb4_9` 0x12FE4A; enabled by cal 0x033E bit 6, set in the car) | **MIL** (check-engine lamp): confirmed at the car 2026-12-20 | high |
| FDB4.8 | FD70.9 | **coolant over-temperature lamp** (red): confirmed at the car 2026-12-20 | high |

The confirmation would drive one of them for about 2 s after a gesture: for example the MIL off for 0.5 s, then one blink
= feature off, two blinks = on. The engine is not running then, so a blinking MIL cannot be mistaken for the
misfire warning. The MIL is the better choice (orange, expected at key-on); the red coolant lamp would alarm.
The patch must hand the lamp back to `aux_output_fdb4_9` afterwards. Instrument cluster other than these two lamps:
the tachometer output is not identified (FIRMWARE §9.6, pin 70) and the gauge output P7.4 carries fuel-flow pulses.

**Car result (2026-12-20, `lamp_test.py`):** both lamps answer the ECU's own blink test. The MIL is visible only after
the cluster's key-on lamp check (a test started ~2.9 s after key-on gave one irregular blink and then nothing visible,
a test started 8.7 s after key-on gave 6 clean blinks); a gesture answer comes later than that anyway. The key-on
window for bit-6 services (IO control, `3D`) lasts at least 8.7 s (FIRMWARE §18 item 15).

## 3. Switch A: laptop / phone write (second)

The application already has WriteMemoryByAddress `3D` (0x123324). Its range check `kwp_check_mem_access` 0x124138
accepts addresses inside the RAM and flash windows of prog 0x111A28 / 0x111A70 (FIRMWARE §10, §14.1: the windows are
real, not all 0xFF), but its access byte 0x4C allows it only while the immobilizer has not authorised the engine (bit 6):
the short key-on window of §18 item 15, not while driving.

Planned patch: `3D` accepts exactly one address and length (the feature byte) and no longer carries the immobilizer
bit; every other `3D` request keeps today's behaviour. Then:

- **Laptop:** a "Features" panel in the tuner app; the logger's allow-list gets exactly one new request (`3D` to the
  feature byte).
- **Phone:** the KW901 adapter is Bluetooth Classic (serial-port profile): Android only (an iPhone needs a BLE
  adapter). No coding: the "Serial Bluetooth Terminal" app's macro buttons send the ELM setup and the single `3D`
  request. A small dedicated Android app is the polished version.

Option B (no write-path patch): use `3D` as it is in the key-on window before cranking. Awkward timing, window length
unmeasured; kept as a fallback.

## 4. Burble mode (mild, catalyst-friendly)

Keep fuel for a short time after lift-off at high rpm and fire late, so the mixture finishes burning in the manifold.
Calibration levers (car values):

| Lever | Car | Burble | Evidence |
| --- | --- | --- | --- |
| Overrun fuel-cut entry delay `fuel_cut_entry_delay` cal 0x0B59 (timer E045, 32 ms steps) | 0 = cut at once | 16-31 = 0.5-1.0 s | `fuel_cut_logic` 0x129A26 (high), timer rate (med) |
| Closed-throttle spark retard curve 0x10B9 × load factor 0x10D1 (E110) | 0 up to the 4th rpm point, then 6.4-12.4° | ~15-20° above 3000 rpm, unchanged at low rpm | `0x12C4EC` (med) |
| Fuel-cut entry rpm cal 0x0B4E | idle + 960 rpm | unchanged (no burble below it) | (med) |

Why it is gentle: at closed throttle the charge is about a fifth of a full-throttle charge (MAP ~20 kPa), for under a
second, and it is burned in the cylinder and manifold, not sent raw to the catalyst (a spark-cut hold sends roughly
100 kW of unburnt fuel energy, `../two_step/SPARK_CUT_METHODS.md` §3). Options in code: gate it by the feature byte and by
the ECU's own catalyst temperature model E490 (°C = 4·raw − 40, FIRMWARE §8.2), skipping the delay when the model is hot.

**Needs the car:** log lambda factor and front O2 during lifts (launch block EB) before and after: if the overrun mixture
goes rich, shorten the delay; read the monitor faults (misfire monitor) after the first runs; keep the retard moderate.
Side effects: a little less engine braking for that second, a little more fuel, more noise (in the EU an audible burble
is an exhaust / emissions change: keep it switchable).

## Lamp test (`lamp_test.py`)

The ECU's own actuator test, no patch: `30 94 00 <n>` blinks FDB4.9 n times (1 s on, 1 s off), `30 9E 00 <n>` FDB4.8;
the ECU restores the output afterwards. Ignition on, engine off, in the key-on window before the immobilizer authorises
(otherwise `7F 30 22`). The tool sends only these two requests (and the matching stop), then reads the lamp block so
the bit changes can be matched with what is seen on the dash. `--delay S` starts the test S seconds after connecting
(TesterPresent meanwhile). Car runs 2026-12-20: positive answer `70 <LID> 01`; the stop request answers `7F 30 12` once
the cycles are over (normal).

```bash
python3 -I projects/features/lamp_test.py --port kkl:/dev/ttyUSB0 --lid 94 --cycles 3
python3 -I projects/features/lamp_test.py --port kkl:/dev/ttyUSB0 --lid 9E --cycles 3
```

## Relies on (E2)
Two-step decision `../two_step/README.md` §2; overrun fuel cut `../../re/e2/subsys/fuel.md` §4 and
`../../re/e2/tables/TABLES.md` (0x10B9, 0x10D1, cal 0x0B4E-0x0B59); output image and lamps FIRMWARE §9.2; KWP services and
access bits FIRMWARE §14.1; memory windows FIRMWARE §10.

## Next steps
1. Identify the MIL / coolant lamp outputs (FIRMWARE §18 item 18): the key-on bulb check is over before the logger can
   read (first try 2026-12-20, lamp block EC). ~~Mapped~~ (IO-control LID 0x94 → FDB4.9 = MIL, LID 0x9E → FDB4.8 =
   coolant lamp, FIRMWARE §14.4) and ~~confirmed at the car~~ (2026-12-20).
2. Switch C: pick the feature byte; write and emulator-test the gesture patch and the lamp confirmation.
3. Burble calibration image, gated by the feature byte; log a few lifts.
4. Switch A: the narrow `3D` patch, tuner panel, phone macros.
