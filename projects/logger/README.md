# Subproject: OBD2 / K-line live-data logger

**Goal.** Log live engine data from the car through the OBD2 socket with a cheap ELM327 (Bluetooth or USB), in real
units, to CSV. Read-only on the car.

**Status.** Design complete; `logger.py` runs against its built-in mock adapter. **Never run on the car or a real
ELM327.** Values are only trustworthy after the first-run checklist (`LOGGER_DESIGN.md` §6).

| File | Contents |
| --- | --- |
| [LOGGER_DESIGN.md](LOGGER_DESIGN.md) | feasibility, exact frames + ELM327 AT script, decode tables per identifier, polling-rate ceiling, risks, first-run checklist, dumper/flasher path (§7) |
| [logger.py](logger.py) | the logger (pyserial only). `--probe`, `--lids A2,A4`, `--session`, `--init slow/fast`, `--raw`, `--mock` |

**How it works, in one paragraph.** 5-baud init to address 0x7A, `10 C0` (StartDiagnosticSession), then round-robin
`21 <LID>` (ReadDataByLocalIdentifier) on the ECU's own data blocks (0xA2 main sensors, 0xA4 fuel/ignition, 0xAA
trims, …), decoded with the unit formulas in `../../re/FIRMWARE.md` §8.2. The script refuses any service except
10 / 21 / 3E / 82. No security access is involved.

**Relies on.** `../../re/FIRMWARE.md` §8.2 (units), §13.1 (K-line link), §14 (service + identifier map, session 0x80
rule); `../../re/questions/q_kwp_app.md` (full byte layouts).

**Needs the car.** ELM327 clone support for `ATIIA` / `ATAL`; ECU ID check (`21 81`); MAP kPa vs barometer; spark
zero ±1°; session 0x80 for the raw-ADC identifiers 0x90–0x97; scaling of the raw-logged unnamed cells.

**Next steps.**
1. First run on the car with `--probe` (checklist in `LOGGER_DESIGN.md` §6); fix the script against real adapter output.
2. Add decode entries for 0x94 (raw VSS period, crank sync) and 0xAF (DTC status words) once session 0x80 is confirmed.
3. Optional: a simple plot script for the CSV.

Quick test without hardware (from the project root):
```powershell
python -I projects/logger/logger.py --mock --probe
```
