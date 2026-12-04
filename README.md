# EMS3132 firmware reverse-engineering — Dacia Logan 1.6 8V (K7M)

Static reverse-engineering of a Siemens/Continental **EMS3132** engine ECU (Infineon C167, 16 MHz), software
**S110140011A ("E2")**, calibration **8200488276**. Every byte of the 256 KB image is accounted for (byte ledger at 0
unexplained), all 1,595 functions are decompiled, named and documented. Read-only: nothing has been flashed to any car.

**Start here:** [`re/FIRMWARE.md`](re/FIRMWARE.md) — the single consolidated reference (21 sections, document map at
the top). Agents: read [`CLAUDE.md`](CLAUDE.md) first.

## Layout

| Path | What it is |
| --- | --- |
| [`firmware/`](firmware/README.md) | input images: 3 full 256 KB images (E2 analysed), their archives, 3 stock calibration files; provenance |
| `re/` | **the reverse-engineering itself** |
| `re/FIRMWARE.md` | consolidated reference: hardware, memory map, OS, crank/sync, ignition, fuel, sensors and units, I/O pins, NVM, boot/K-line, diagnostics (KWP2000/OBD map, DTC list), calibration options, corrections, open car-side measurements |
| `re/subsys/`, `re/questions/` | subsystem docs and deep-dives (KWP/diagnostics, I/O, units, OS remainder) |
| `re/fn_docs/` | per-function documentation, batches b00–b40 |
| `re/gaps/`, `re/ledger/` | decode of every byte the first pass left unexplained; the byte ledger |
| `re/names/` | symbol name sources (`*.json`) and the merged list `merged.tsv`; `NAMES.md` is the readable index |
| `re/export_named/` | Ghidra export with names applied: C and disassembly per 16 KB block, functions/callgraph/memrefs TSVs |
| `re/tables/` | all 266 lookup tables (`TABLES.md`, one CSV each), calibration scalars |
| `re/tools/` | `q.py` (query the export), `ledger.py`, `merge_names.py`, `quarantine_split.py`, `ghidra/` scripts |
| `projects/logger/` | **subproject**: OBD2 / K-line live-data logger (design + runnable script, untested on the car) |
| `projects/dumper_flasher/` | **subproject**: ECU backup read and flashing (design notes only) |
| `projects/nitrous/` | **subproject**: wet-nitrous build plan and the timing-retard patch design (analysis only) |
| `quarantine/immobilizer/` | immobilizer documentation, kept out of the default context — see its README before opening |

## Quick checks (run from this folder)

```powershell
python -I re/tools/ledger.py
```
Expected: `Unexplained bytes: 0 in 0 runs`.

```powershell
python -I re/tools/q.py fn 12b8b4
```
Prints the decompiled final-advance function with callers/callees.

```powershell
python -I projects/logger/logger.py --mock --probe
```
Runs the logger against its built-in fake adapter (needs `pip install pyserial` only for real hardware).

## Status

- **Reverse-engineering: complete** for this image. What still needs the car or a bench is listed in
  `re/FIRMWARE.md` §18 (MAP transfer, spark zero ±1°, VSS pulses/km, A/C pressure scale, connector-pin continuity,
  units of a few unnamed live cells, whether generic OBD-II answers).
- **Logger:** design done, script runs against the mock; never run on the car.
- **Dumper/flasher:** design notes only.
- **Nitrous retard patch:** design only; nothing assembled or flashed.

The original working folder (one level up, `../re/`, `../tables/`, …) is left untouched as an archive of the raw
process (first-pass exports, orchestration notes, briefs). This tree is the clean, current copy.
