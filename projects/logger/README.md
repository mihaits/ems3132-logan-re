# Subproject: OBD2 / K-line live-data logger

**Goal.** Log live engine data from the car through the OBD2 socket (raw KKL cable or a cheap ELM327), in real
units, to CSV, with a live dashboard. Read-only on the car.

**Target.** The owner's car: **E2 program code (S110140011A) with its own calibration 8200483739** (proven by the
K-line dump, `../dumper_flasher/CAR_VS_E2.md`) — the default decode table (`--ver e2`). `--ver e3` selects the table
for the Russian E3 image (S110140023A): identical except LID 0xAA (13 instead of 12 bytes).

**Status.** Working on the car (KW901 Bluetooth ELM and the raw KKL cable, live dashboard); results of the car runs
below. Since 2026-12-08 the decode table is E2-first (E2 RAM sources and names in the comments), A2 also gives the
rear-O2-trim flag and the run / fuel-pump latch, and the fault words of LIDs AF and AD are decoded to P-codes (live,
stored, MIL page; dashboard preset "faults"). Flag names follow the ECU's DDT2000 definition (FIRMWARE §9.1): the old
`running` column (FD6C.7) is **`key_on`** (ignition on; it is 1 with the engine off), new columns `ps_switch`,
`reverse_sw`, `idle_reg`, `connected` (FD7A: car = vss ac ps; bit 1 is the low-gear-limit "used" latch, not a wiring flag). Re-decoding the raw frames of run 5 with the new table gives the logged
values exactly (23 520 values). `--mock` still runs without hardware.

**Body computer (UCH), 2026-12-08.** The logger also reads the UCH (address 0x26, fast init, raw KKL cable only).
Its blocks have keys `26xx`: `26DC` inputs (rear-screen defrost button, doors, indicators, lights, wipers, belt,
engine running), `26DD` outputs (defrost relay, indicators, locking, wipers, buzzer), `26DE` speed / indicator-lamp
current / battery, `2694` faults and counters, `26D0` option bits, `26D1` timers (defrost duration ...). Layouts come
from the UCH's DDT2000 definition (`../uch_probe/README.md`). The UCH's immobilizer identifiers (21 DB, A2, D8) are
never read and immobilizer-related fields are left out of the blocks that are read. Mixing nodes in one poll
(`--lids A2,26DC,26DD`, dashboard preset "ecu+uch") alternates requests between them on the one K-line: tested on a
car 2026-12-09 (engine idling, raw cable, `logs/run6_idle_ecu_uch.csv`): the ECU keeps its session while the UCH is
addressed, but the UCH drops its session as soon as a request to the ECU (or its 5-baud init) goes on the line, and
then ignores `21` until a new fast init. The logger therefore fast-inits the UCH at every switch back to it (~0.4 s;
its default session answers `21`): A2+A4+26DC+26DD+26DE ran at ~1.1 rows/s with no failures (high). Engine and UCH
battery readings agree (14.06 / 14.12 V).

**ABS, 2026-12-10.** Keys `01C0` (wheel speeds FL FR RL RR + vehicle, and `abs_dev` = the largest gap of one wheel
from the median of the other three) and `01C2` (supply, brake pedal, ABS OK, REF OK); layouts and the car's answers
in `../abs_probe/README.md`. The ABS refuses `10 C0`, so its link is a fast init only. Treated like the UCH at every
switch (whether it keeps its session while others are addressed is not measured). Run through the logger on the
car 2026-12-10: alone and between engine rows, no failures (`logs/run7_abs.csv`, `run7_e1_all.csv`).

**Update rate (2026-12-10).** Where the time went on the car (raw cable, measured 2026-12-09):

| Step | Time | Note |
| --- | --- | --- |
| ECU request + answer (A2) | ~35 ms | ~6 + ~22 bytes at 10.4 kBd (~1 ms each) + ~8 ms ECU reaction |
| P3 gap before each request | 60 ms | ISO default; the ECU needs none (measured 2026-12-06 with `ddli_dump.py`, which runs at 2 ms) |
| UCH visit: bus idle before its fast init | 300 ms | ISO W5 |
| UCH fast init + StartCommunication answer | ~90 ms | |
| UCH request + answer | ~46 ms each | ~30 ms reaction |

Changes: P3 to the ECU 5 ms (`P3_ECU_S`); the UCH / ABS first try P3 10 ms and 60 ms idle before a fast init, and
fall back to the ISO 60 / 300 ms for the rest of the run after a failure; with engine LIDs in the poll the other
nodes are read once per `--node-period` (default 1 s), all of a node's LIDs in one visit, so the engine rows keep
their rate (rows in between have blank node columns; the dashboard holds the last value). The simulated line
(`kline_sim.py`) reproduces the car's old figures (10.4 req/s for A2+A4, 1.15 rows/s for A2+A4+UCH ×3).

Car, 2026-12-10 (engine idling, raw cable, logs `logs/run7_*.csv`; high): the ECU takes the 5 ms gap, and the UCH
and the ABS take 10 ms / 60 ms (no fallback in any run).

| Poll | Before (car) | Now (car) |
| --- | --- | --- |
| A2 | ~10 rows/s | 25.0 rows/s |
| A2 A4 | 5.2 | 12.5 |
| A2 A4 + 26DC 26DD 26DE | 1.1 | 8.5 (UCH once a second) |
| 01C0 01C2 (ABS alone) | – | 9.3 |
| **E1** (custom block, below) | – | **22.2** |
| E1 + 26DC 26DD 26DE | – | 13.0 |
| EB (launch block, below) | – | 21 (simulator; same stream as E1) |
| E1 + UCH ×3 + 01C0 01C2 | – | 7.7 |

**Custom block E1 (2026-12-10).** `--lids E1` (dashboard presets "block", "block+uch", "block+all") reads the A2 + A4
values the dashboard uses, plus vehicle speed, in one 24-byte answer instead of two. After the ECU connect the logger
sends `2C E1 04` (clear) and three `2C E1` requests of four items `03 <pos> 02 <addr24>`: twelve aligned RAM words
(`DDLI_ADDRS` in logger.py: FD6C FD6E E444 E26E E270 E15E E226 E280 E532 E3D8 E0FA E15C), inside the ECU's DDLI RAM
windows, no immobilizer or EEPROM cells. This fills only the ECU's diagnostic list for E1 in RAM (read only by the
`21 E1` answer, gone at power-down); nothing else in the ECU changes. The whitelist allows `2C` only as exactly these
requests (`ddli_request_ok()`; block E0, other addresses or positions are refused) and only on the raw cable. Same
sequence as `../dumper_flasher/ddli_dump.py` (car, 2026-12-06).

**Feature block ED (2026-12-22, simulator only so far).** `--lids ED` (preset "launch+mode", E2 only): the launch cells
plus the pedal-gesture patch state: `feat_mode` (0 fuel cut, 1 spark cut, 2 off), `launch_rpm` (RAM E5B6),
`rpm_set_state` (0 no, 1 selecting, 2 saved value shown), and `skip_a` / `skip_b` (FD62.13 / .14: the coil interrupt sets
its bit when it skips a cycle, clears it when it fires). It leaves out injection time, lambda factor and FD7A.
`limiter_cut` with no `skip_*` = fuel cut; `skip_*` = spark cut. At ~22 rows/s it samples the skips, it does not count
them.

**Launch block EB (2026-12-20).** `--lids EB` (dashboard preset "launch", E2 only) is the same `21 E1` stream with a
second fixed list of twelve words, for a launch at ~22 rows/s: FD6C (trigger FD6C.1, WOT FD6C.6), FD50 (FD50.0 = second
rev limit active, FD50.7 = speed pulses present), E444 (rpm), E280 (battery + speed E281), E282 (rpm/speed ratio, 255 =
no speed = "stopped"), E26E (MAP E26F), E270 (TPS), E0FA (advance E0FB), E532 (injection), FD20 (FD20.0 overrun cut,
FD20.7 rev-limit cut), FD7A (FD7A.1 two-step used, latched), E3D8 (lambda factor). `ddli_request_ok()` accepts a
request only when all four items come from one of the fixed lists at their positions. One block per poll (E1 or
EB). Cells: `../two_step/README.md` §2 and §6. **Lamp block EC** (`--lids EC`, E2 only): FD70 (lamp/relay requests, FD70.10 MIL request, FD70.9
coolant lamp), FDB4 (SPI output image), FD72, FD60, FD6C, FD6E, rpm, coolant, FD36 (.9 actuator test running), FD62,
and the pedal-gesture switch state E5B0-E5B3 (`../features/feature_patch.py`: magic A5, two-step off bit, press count,
timer), for FIRMWARE §18 item 18 and the switch (car run 2026-12-20 with FD20/FD90 instead of E5B0/E5B2:
`logs/run10_lamps.csv`). Tested on the simulator; not yet on the car.

Reading, car 2026-12-10 (high): the ECU refuses a plain `21 E1` (NRC 12) and `21 E1 01` / `02` / `03` (NRC 11);
only `21 E1 04` works, which repeats the block every ~45 ms until `21 E1 05`. So the logger starts the repeat once
and reads the frames as they come (no request per row: 22.2 rows/s); before any other request, and at the end, it
stops the repeat with `21 E1 05` sent in a gap it sees on the line (>4 ms of silence; repeats already buffered say
nothing about where the line is). The line was quiet after every run. `--probe --lids A2,A3,A4,E1` on the car gave
the same values in E1 as in A2 / A3 / A4 (rpm, MAP, TPS, temperatures, flags, injection identical; O2, battery,
advance within live jitter). No security access is involved: `2C` and `21 E1` are application services (access
0x0F), the ECU stays in the application and the engine keeps running.
For hunting ABS sensor dropouts poll the ABS alone (preset "abs" or `../abs_probe/abs_probe.py --watch`): at one
visit a second the mixed presets miss a 0.3 s dropout.

| File | Contents |
| --- | --- |
| [LOGGER_DESIGN.md](LOGGER_DESIGN.md) | feasibility, exact frames + ELM327 AT script, decode tables per identifier (E3 RAM sources, E2 column), polling-rate ceiling, risks, first-run checklist |
| [gui_logger.py](gui_logger.py) + [gui/index.html](gui/index.html) | live dashboard: `python3 -I projects/logger/gui_logger.py` → http://127.0.0.1:8770. Connect / preset (fast A2, engine A2+A4, drive A2+A3+A4+AA, idle A2+A7+AB, faults A2+AF+AD, uch, abs, ecu+uch, ecu+abs, all) / record to `logs/gui_*.csv` from the page; stat tiles, one chart per measure with a shared crosshair (30 s–5 min), status flags, live A2/A3 flag-bit grid with change highlighting (for finding switch inputs like P2.8), fault panel (live / stored / MIL page with meanings). Stdlib only, works offline, `--mock` for no hardware |
| [logger.py](logger.py) | the logger (pyserial, `--port kkl:/dev/ttyUSB0` for the raw cable, or `--port bt:<MAC>` for a Bluetooth ELM over RFCOMM on Linux). `--probe` (also prints the decoded faults), `--lids A2,A4` (UCH blocks: `26DC,26DD,...`), `--session`, `--ver e2/e3`, `--raw`, `--node-period`, `--lids E1` (custom block), `--lids EB` (launch block), `--lids EC` (lamp block), `--session 80 --lids 93` (debounced P2 inputs, E2), `--mock` (ELM + engine ECU only), `--port kkl:sim` (simulated line, all three nodes) |
| [kline_sim.py](kline_sim.py) | simulated K-line for the raw-cable code: engine ECU (5-baud), UCH and ABS (fast init) with byte timing, cable echo and the session behaviour measured on the car; plausible data only, no firmware |

**How it works, in one paragraph.** 5-baud init to address 0x7A (the only init the ECU accepts), `10 C0`
(StartDiagnosticSession), identification with `21 80` / `21 81`, then round-robin `21 <LID>`
(ReadDataByLocalIdentifier) on the ECU's own data blocks (0xA2 main sensors, 0xA4 fuel/ignition, 0xAA trims, 0xAF
faults, …), decoded with the unit formulas of `../../re/e2/FIRMWARE.md` §8.2. The script refuses any service except
10 / 21 / 3E / 82. No security access is involved.

**Relies on** (the car's code, E2): `../../re/e2/FIRMWARE.md` §8.2 (units), §13.1 (K-line link), §14.1 (services,
access bytes), §14.2 (LID map), §14.5 (fault table: ids, status bits, P-codes); `../../re/e2/NAMES.md` (cell names);
`../../re/e2/questions/q_kwp_app.md` (detail). The E3 write-up (`../../re/e3/questions/q_kwp_app.md`,
`q_units.md`) has the same algorithms with E3 addresses.

**Needs the car.** MAP kPa vs a barometer; battery `8 + x/32` vs a meter (the code gives it, §8.2; runs agree);
spark zero ±1° (timing light); session 0x80 for the raw-ADC identifiers 0x94–0x96; scaling of the raw-logged cells;
whether FD6E.10 (A2 byte 3 bit 2) is ever 1, logged from ignition-on through the start (`FIRMWARE.md` §18 item 16);
a real fault, to check the AF/AD decoding against Mode 03 or a scan tool.

## First run on the car (2026-12-05, KONNWEI KW901 over Bluetooth, ignition on, engine off)

| Check | Result |
| --- | --- |
| Adapter | ELM327 v1.5 clone; accepts `ATSP4`, `ATIIA 7A`, `ATAL`; 5-baud init to 0x7A **works** |
| Link | `--port bt:<adapter MAC>` (RFCOMM ch 1, paired); every LID 0x80-0xAF answered with valid checksums |
| `10 C0` | ECU answers a bare **`50`** (no session echo, RE expected `50 C0`); logger accepts both |
| Re-init | a 5-baud init within ~5 s of the previous link gives `BUS INIT: ...ERROR`; logger now waits 6 s after `ATZ` |
| VIN (`21 81`) | `UU1LSDABH34xxxxxx` (masked) = the car's own VIN (ECU original / correctly tagged) |
| Ident (`21 80`) | `82 00 48 37 39 15 30 30 31 82 00 32 63 80 00 E1 F0 00 8F 07 E0 FF 00 00`: software part **8200483739**; record bytes `82 00 32 63 80 00 E1 F0 00` = the **E2** image's programming record (0x3D7D), not E3 |
| LID 0xAA | **12 bytes = E2 layout**. Use `--ver e2`. The car is E2-family (not S110140023A); exact software not in `firmware/` |
| Values (cold, engine off) | ECT -2.5 °C, IAT -3.8 °C, battery 12.0 V, MAP 97 kPa = baro 97: plausible. TPS 17.6 % with closed-throttle flag set: scaling suspect |
| Rate | one LID (0xA2) round-robin: **~3.7 Hz** (55 rows / 15 s), below the 6-8 Hz estimate |

### Second run: engine running, cold idle (2026-12-05, `--ver e2 --lids A2,A4,AA`, 60 s, log `logs/run1_idle_cold.csv`)

| Signal | Seen | Verdict |
| --- | --- | --- |
| rpm (all three LIDs agree) | 1036-1081, mean 1064 (target 1072 from LID A7) | good |
| MAP | 38-39 kPa | plausible for idle |
| battery | 14.3-14.6 V | charging, good |
| coolant / intake air | -2.5 → 6.2 °C in 60 s / -3.8 → -3.1 °C | good |
| injection time | 5.7 → 4.6 ms as it warms | plausible |
| spark advance | 8.5-17.5° BTDC, idle spark control moving it | plausible |
| O2 upstream / closed loop | 0.79-0.89 V, open loop (cold) | plausible (rich warm-up) |
| O2 downstream | flat 0.41 V | no sensor or not used on this software (E2 family) |
| TPS | flat byte 45 with closed-throttle flag | resolved in run 3: byte = ADC/4, 45 = 0.88 V closed |
| `lam_adapt_mul` 15.6 %, `lam_adapt_add` -54 | constant | scaling unconfirmed |
| Rate | 0.8 s per A2+A4+AA cycle = ~3.8 requests/s; rpm comes in every LID so rpm is ~3.8 Hz | as in run 1 |

### Third run: throttle blips (2026-12-05, `--ver e2 --lids A2 --raw`, 30 s, log `logs/run2_tps_blips.csv`)

TPS byte (A2 byte 10) = ADC/4, 0-255 ↔ 0-5 V (`re/e2/subsys/sensors_idle_ac.md` §1, `0xE26D = raw/4`): closed **45 = 0.88 V**
(= the ECU's learned closed position, LID A9 byte 10), blips 148 / 221 / 231 = 2.90 / 4.33 / 4.53 V; the full-throttle
flag set at 221 and 231, not at 148. RPM peaked 4251, MAP 97 kPa (= baro) during the full blips, 20-22 kPa on the overrun.
The old `raw/255` "%" was the sensor voltage fraction, not the opening. The logger now logs `tps_v` (V) and `tps` (%
opening above the learned zero, `(raw - closed) / (255 - closed)`; zero read from LID A9 at start). 100 % = the wide-open value from run 4.
At ~3.7 Hz only 3 samples landed inside the blips: short events need A2 alone, or a faster adapter.

### Fourth run: TPS sweep, engine off (2026-12-05, `--ver e2 --lids A2 --raw`, 40 s, log `logs/run4_tps_sweep_engine_off.csv`)

Ignition on, engine off, slow pedal press / hold / release ×3 (cable throttle). Run 3 (`run3_…`) missed the press
because the logger takes ~10 s to start (6 s reset wait + 5-baud init + LID A9); keep sweeps going for the whole window.

| Point | TPS byte | V | Notes |
| --- | --- | --- | --- |
| closed | 45 | 0.88 | = learned closed position (LID A9); closed-throttle flag set at ≤ 48, clear at 50 |
| wide open (pedal on floor) | 228-232, plateau 230 | 4.47-4.55 | 4 counts of pedal/cable variation between presses |
| full-throttle flag | on at ≥ 209 (208 no, 209 yes) | 4.10 | off again between 204 and 180 on release: hysteresis |

Track smooth and monotonic in both directions, no flat spots or jumps: sensor healthy. Logger: `tps` % =
`(raw - closed) / (230 - closed)`, capped at 100.

### Fifth run: warm-up drive (2026-12-05, KW901, `--ver e2 --lids A2,A3,A4,AA --raw`, 13 min, log `logs/run5_drive_warmup.csv`)

735 rows, ~1.06 s per 4-LID cycle. Re-read on 2026-12-08 with the new flag bits from the raw columns.

| Signal | Seen | Verdict |
| --- | --- | --- |
| coolant | 68 → 91 °C | warm-up complete |
| rpm / speed / MAP | 695-2553 rpm, 0-47 km/h, 20-93 kPa | town driving, then idle |
| closed loop (FD6E.7) | 96 % of rows; open on some transients | good |
| O2 upstream | switching 0.0-0.92 V | healthy control sensor |
| O2 downstream | slow drift 0.26-0.47 V while driving, back to 0.40 V at idle, never switches | rear trim (FD6E.5) never active; sensor state open |
| `lam_factor` | 0.87-1.31 | closed-loop correction working |
| `lam_adapt_add` / `lam_adapt_mul` | -54 / 15.6 % constant | no adaptation update in 13 min |
| spark advance | -5 to 40° BTDC | plausible (overrun / light load) |
| battery | 13.2-14.4 V | charging |
| run latch (FD6E.15) | 1 in every row | engine running |
| FD6E.10 | 0 in every row (also in runs 1-4) | not a live authorisation indicator on this car (`FIRMWARE.md` §18 item 16) |
| purge flow, transient advance, A/C torque | 0, 0, constant 15 | inactive in this run |

**A/C flag (2026-12-05, dashboard bit grid):** A2 byte 1 bit 7 follows the A/C = FD6C.15 (E2; E3 FD68.15), the ECU's accepted A/C state (`ac_request` E2 0x120290: P2.3 + delay cal 0x295). Logged as `ac_on`.

**Raw KKL cable (2026-12-06):** `--port kkl:/dev/ttyUSB0` (VAG KKL 409.1, FTDI FT232R clone) uses `KLineKwp`: own 5-baud
init (ECU: `55 D0 8F`, `85`), KWP framing and checksum, echo removed. ~10 requests/s (`21 A2` round trip 96 ms incl. the
60 ms P3 gap) vs 3.7 on the KW901. The dashboard defaults to it. If the init fails, an old session or the periodic
`21 E1` stream may still be running: `KLineKwp` waits for a quiet line and retries after the 5.12 s time-out.

**Next steps.**
1. One run with the "faults" preset (or `--probe`), compared with a scan tool's Mode 03 if one is at hand.
1a. UCH on the car: `--probe --lids 26DC,26DD,26DE,2694,26D0,26D1`, then a mixed poll `--lids A2,26DC,26DD` for a minute
   (does each node keep its session?); press the rear-screen button to confirm the DDT bit order.
2. Log A2 with `--raw` from ignition-on through the start, for `FIRMWARE.md` §18 item 16.
3. Decode the flag bytes of LIDs 0xA0/0xA1/0xA8 (second fault engine, `FIRMWARE.md` §14.5) once their bits are
   named, and add LIDs 0x90/0x91 (session 0x80; 0x91 has the reset counters E62E-E631).
4. Optional: `--replay <csv>` as a mock fed from a recorded run.

Quick test without hardware (from the project root):
```
python3 -I projects/logger/logger.py --mock --probe
python3 -I projects/logger/logger.py --mock --probe --session 80 --lids 94,95,96
python3 -I projects/logger/logger.py --mock --probe --ver e3 --lids AA
```
