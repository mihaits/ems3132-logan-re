# Subproject: OBD2 / K-line live-data logger

**Goal.** Log live engine data from the car through the OBD2 socket with a cheap ELM327 (Bluetooth or USB), in real
units, to CSV. Read-only on the car.

**Target.** The owner's ECU: **E3** (Euro 3) software S110140023A, cal 8201010375 — the default decode table.
`--ver e2` selects the E2 (S110140011A) table: identical except LID 0xAA (12 instead of 13 bytes).

**Status.** Design complete; `logger.py` runs against its built-in mock adapter (E3 or E2 data). **Never run on the
car or a real ELM327 yet.** Values are only trustworthy after the first-run checklist (`LOGGER_DESIGN.md` §6).

| File | Contents |
| --- | --- |
| [LOGGER_DESIGN.md](LOGGER_DESIGN.md) | feasibility, exact frames + ELM327 AT script, decode tables per identifier (E3 RAM sources, E2 column), polling-rate ceiling, risks, first-run checklist |
| [logger.py](logger.py) | the logger (pyserial only). `--probe`, `--lids A2,A4`, `--session`, `--ver e3/e2`, `--raw`, `--mock` |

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
