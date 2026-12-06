# Subproject: OBD2 / K-line live-data logger

**Goal.** Log live engine data from the car through the OBD2 socket with a cheap ELM327 (Bluetooth or USB), in real
units, to CSV. Read-only on the car.

**Target.** The owner's car: **E2 program code (S110140011A) with its own calibration 8200483739** (proven by the
K-line dump, `../dumper_flasher/CAR_VS_E2.md`) — the default decode table (`--ver e2`). `--ver e3` selects the table
for the Russian E3 image (S110140023A): identical except LID 0xAA (13 instead of 12 bytes).

**Status.** Working on the car (KW901 Bluetooth ELM and the raw KKL cable, live dashboard); results of the car runs
below. `--mock` still runs without hardware.

| File | Contents |
| --- | --- |
| [LOGGER_DESIGN.md](LOGGER_DESIGN.md) | feasibility, exact frames + ELM327 AT script, decode tables per identifier (E3 RAM sources, E2 column), polling-rate ceiling, risks, first-run checklist |
| [gui_logger.py](gui_logger.py) + [gui/index.html](gui/index.html) | live dashboard: `python3 -I projects/logger/gui_logger.py` → http://127.0.0.1:8770. Connect / preset (fast A2, engine A2+A4, drive A2+A3+A4+AA, idle A2+A7+AB) / record to `logs/gui_*.csv` from the page; stat tiles, one chart per measure with a shared crosshair (30 s–5 min), status flags, live A2/A3 flag-bit grid with change highlighting (for finding switch inputs like P2.8). Stdlib only, works offline, `--mock` for no hardware |
| [logger.py](logger.py) | the logger (pyserial, or `--port bt:<MAC>` for a Bluetooth adapter over RFCOMM on Linux). `--probe`, `--lids A2,A4`, `--session`, `--ver e3/e2`, `--raw`, `--mock` |

**How it works, in one paragraph.** 5-baud init to address 0x7A (the only init the ECU accepts), `10 C0`
(StartDiagnosticSession), identification with `21 80` / `21 81`, then round-robin `21 <LID>`
(ReadDataByLocalIdentifier) on the ECU's own data blocks (0xA2 main sensors, 0xA4 fuel/ignition, 0xAA trims, …),
decoded with the unit formulas of `../../re/e3/questions/q_units.md`. The script refuses any service except
10 / 21 / 3E / 82. No security access is involved.

**Relies on.** `../../re/e3/questions/q_kwp_app.md` §1 (K-line link), §3 (services, sessions), §4 (the full LID map
with E3 RAM sources and units), §9 (OBD modes); `../../re/e3/questions/q_units.md` §0, §8 (conversions);
`../../re/e3/subsys/diag_comm_boot.md` §2 (link-layer state machine), §5 (OBD). E2 originals:
`../../re/e2/questions/q_kwp_app.md`.

**Needs the car.** ELM327 clone support for `ATIIA` / `ATAL`; LID 0x80 identity and LID 0xAA length (13 = E3);
whether a generic OBD app answers on address 0x33 (expected yes on E3); MAP kPa vs barometer; battery `8 + x/32` vs
a meter; spark zero ±1°; session 0x80 for the raw-ADC identifiers 0x94–0x96; scaling of the raw-logged cells.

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

**A/C flag (2026-12-05, dashboard bit grid):** A2 byte 1 bit 7 follows the A/C = FD6C.15 (E2; E3 FD68.15), the ECU's accepted A/C state (`ac_request` E2 0x120290: P2.3 + delay cal 0x295). Logged as `ac_on`.

**Raw KKL cable (2026-12-06):** `--port kkl:/dev/ttyUSB0` (VAG KKL 409.1, FTDI FT232R clone) uses `KLineKwp`: own 5-baud
init (ECU: `55 D0 8F`, `85`), KWP framing and checksum, echo removed. ~10 requests/s (`21 A2` round trip 96 ms incl. the
60 ms P3 gap) vs 3.7 on the KW901. The dashboard defaults to it. If the init fails, an old session or the periodic
`21 E1` stream may still be running: `KLineKwp` waits for a quiet line and retries after the 5.12 s time-out.

**Next steps.**
1. First run on the car with `--probe` (checklist in `LOGGER_DESIGN.md` §6); fix the script against real adapter output.
2. Decode the flag bytes of LIDs 0xA0/0xA1/0xA8 once their bits are named, and add LIDs 0x90/0x91 (session 0x80).
3. Optional: a simple plot script for the CSV.

Quick test without hardware (from the project root):
```
python -I projects/logger/logger.py --mock --probe
python -I projects/logger/logger.py --mock --probe --session 80 --lids 94,95,96
python -I projects/logger/logger.py --mock --probe --ver e2 --lids AA
```
