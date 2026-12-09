# Subproject: ABS read-only probe

**Goal.** Read the car's ABS unit over the OBD K-line: identify it, read its status, stored faults and freeze
frames, and watch the four wheel speeds while driving. The specific question: the ABS sometimes seems to cycle over
bumps without hard braking. A wheel-speed sensor or tone ring that drops out for a moment produces exactly this, and
it shows up as one wheel briefly reading apart from the other three.

**Status.** First car run 2026-12-09 (engine idling, stationary): identification, configuration, status and faults
read; the `--watch` drive is still to do.

| Item | Car result |
| --- | --- |
| Link | fast init to 0x01 answers; `10 C0` gets NRC 11 (not supported), every `21` / `17` read works in the default session |
| Ident (`21 80`) | Renault 7701059138, supplier 037 (Bosch), diag version 18, after-sales soft 6FAA / 1209, supplier soft 9140 / 0101, built week 25 of 2005 (`21 B0`: 2005-05-18). Soft 6FAA is not one of the DDT2000 variants (EF9E, FCB0, 972A, ED6B), but every layout below decodes plausibly (med) |
| Config | vehicle selection L90/B90, 44 pole pairs; tyre circumference 1894 mm (min 1650, max 1905); tyre index 244 = not in the DDT list; hydraulic fill OK |
| Status | supply 14.00 V (engine ECU at the same time: 14.06 V, so the 0.08 V scaling holds, high); brake released, ABS OK, REF OK |
| Wheel speeds | stationary: all four 0.39 km/h (raw 0x27), vehicle 0.00: a floor value at rest, not motion (med) |
| Faults | none stored (`57 00`), so no freeze frames |

| File | Contents |
| --- | --- |
| [abs_probe.py](abs_probe.py) | fast init to 0x01, identification, configuration, status, wheel speeds, faults + freeze frames, `--watch` wheel-speed event detector with CSV. Reuses the logger's raw-K-line transport (`../logger/logger.py`, `KLineKwp`) |

**Scope.** Read-only. Allowed: `10 C0`, `21` with LIDs 80 B0 C0 C2 D1 02 E0, `17 FF 00`, `12 00 04 <dtc>`, `3E`,
`82`; anything else is refused before it is sent. Never sent: the VIN (`21 81`), configuration / tyre-index / VIN /
date writes (`3B`), valve, pump and wheel-speed-output control (`30`), routines (`31`/`32`: hydraulic test, bleeding,
evacuate-and-fill, tone-ring tooth count), fault clearing (`14`). Bleeding and the other workshop routines belong in
DDT2000 itself, with the car on stands.

## What the unit offers (DDT2000 definition ABS8_X90_V1.6)

Source: the owner's local DDT2000 database, `ecus/ABS8_X90_V1.6_20090519T103323.xml` (Bosch, supplier 037, diag
version 28, soft EF9E or FCB0); older variants `ABS8_X90_V1_0` (soft 972A) and `V1_2` (soft ED6B) have the same reads.
X90 addressing file: function "ABS-VDC", address 1, "KWP2000 FastInit MonoPoint". (med until the car answers)

| Request | Contents | Decoding |
| --- | --- | --- |
| `21 80` | Renault part (bytes 3-7), diag version (8), supplier ASCII (9-11), week (12), year (13), plant/line/team/serial (14-16), after-sales soft + version (17-20), supplier soft + version (23-26) | byte numbers count from 1 over the answer (`61` = byte 1) |
| `21 B0` | manufacture date yy mm dd (3-5), after-sales date (6-8) | |
| `21 C0` | wheel speeds FL (3-4), FR (5-6), RL (7-8), RR (9-10), vehicle (11-12) | 16 bit big-endian, 0.01 km/h |
| `21 C2` | supply voltage (3); byte 4: brake-light switch, ABS function OK, REF (rear brake-force limiter) function OK | 0.08 V; bits from the MSB |
| `21 D1` | vehicle selection: brake size and tone-ring pole pairs (44 or 48) | list in the script |
| `21 02` | tyre circumference, min, max (mm), tyre index (185/70 R14 = 79, 185/65 R15 = 94, ...) | |
| `21 E0` | hydraulic fill status: OK / fault during filling / new unit | |
| `17 FF 00` | count, then 3 bytes per fault: code, status (bit 7 specific type, bit 6 history, bit 5 current, bits 4-0 fault type) | 8 codes: 4 wheel sensors, generic wheel sensor, module, brake-pedal switch, supply |
| `12 00 04 <dtc>` | freeze frame: counter (3), wheel speeds FL FR RL RR (4-7, km/h), supply (8), byte 9: brake switch, **ABS regulating**, REF regulating | |

The live status has no "ABS regulating now" flag (byte 4 of `21 C2` is "function OK / failed"); only the freeze frame
records whether the ABS was regulating. The live evidence is the wheel speeds themselves.

DDT bit order (BitOffset from the MSB) is the same convention as the UCH probe (med): if a bit looks inverted on the
car, the order is the first suspect.

## Run (raw KKL cable, nothing else on the line)

Ignition on, engine off: identification, status, faults.
```
python3 -I projects/abs_probe/abs_probe.py --port kkl:/dev/ttyUSB0
```

Driving (a passenger runs the laptop): watch for 10 minutes over the roads where it happens, log every poll.
```
python3 -I projects/abs_probe/abs_probe.py --port kkl:/dev/ttyUSB0 --watch 600 --csv <file>
```

Watch events: one wheel more than max(3 km/h, 8 %) from the median of the other three, above 8 km/h, printed when it
ends with its largest gap and duration. Expected poll rate ~10-20/s (one wheel-speed frame per poll; the brake switch
every 10th poll). A wheel that repeatedly dips alone over bumps points at its sensor gap, tone ring (cracked or rusty
ring, worn wheel bearing) or connector; all four dipping together is the car, not a sensor. Faults stored during the
drive are read again at the end.

The logger reads the ABS too (keys `01C0`, `01C2`, dashboard presets "abs", "ecu+abs", "all"; `../logger/README.md`).

**Next steps.** A `--watch` drive over the bumps that trigger it (a passenger runs the laptop). No stored fault so far
means the unit has not logged a sensor fault; a dropout short enough to trigger regulation without a fault only shows
in the watch.
