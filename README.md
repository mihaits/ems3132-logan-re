# EMS3132 firmware reverse-engineering — Dacia Logan 1.6 8V (K7M)

Static reverse-engineering of a Siemens/Continental **EMS3132** engine ECU (Infineon C167, 16 MHz) for two software
versions. Every byte of each 256 KB image is accounted for (byte ledger at 0 unexplained), every function is
decompiled, named and documented. Read-only: nothing has been flashed to any car.

| Version | Software / calibration | Emissions | Status |
| --- | --- | --- | --- |
| **E2** — the owner's car's code | S110140011A (image cal 8200488276) | Euro 2 image; the car's own cal is Euro 3 | **the car runs this program byte for byte** with its own calibration **8200483739** (K-line dump 2026-12-06, [`projects/dumper_flasher/CAR_VS_E2.md`](projects/dumper_flasher/CAR_VS_E2.md)); analysis in `re/e2/`, errors found later in `re/e2/ERRATA.md` |
| E3 | S110140023A, cal 8201010375 | Euro 3 (EOBD) | complete analysis in `re/e3/`, ported from E2 and verified function by function, plus what E3 adds (Mode 07, CCP over CAN2, knock adaptation). **Not the car** (first assumed so); the richest reference for shared algorithms |

**Start here:** for the car, [`re/e2/FIRMWARE.md`](re/e2/FIRMWARE.md) (its code) plus
[`projects/dumper_flasher/CAR_VS_E2.md`](projects/dumper_flasher/CAR_VS_E2.md) (its calibration);
[`re/e3/FIRMWARE.md`](re/e3/FIRMWARE.md) is the more complete write-up of the shared algorithms (E3 addresses).
Agents: read [`CLAUDE.md`](CLAUDE.md) first.

Both analysed images are third-party images, not reads of the car. The car's own ECU was read over K-line
(`projects/dumper_flasher/`, 79 % of the flash; the dump is git-ignored). A full backup including the EEPROM area
still needs a bench read or a commercial OBD tool before any modification.

## Layout

| Path | What it is |
| --- | --- |
| [`firmware/`](firmware/README.md) | input images: 3 full 256 KB images (E2, E3, E4), their archives, 3 stock calibration files; provenance |
| `re/e3/` | **the E3 reverse-engineering** (same layout as `re/e2/`) |
| `re/e3/FIRMWARE.md` | consolidated reference: hardware, memory map, OS, crank/sync, ignition, fuel, sensors and units, I/O pins, NVM, boot/K-line, diagnostics (KWP2000/OBD map, DTC list), Euro 3 OBD monitors, CCP/CAN2, calibration options, corrections, open car-side measurements |
| `re/e3/subsys/`, `re/e3/questions/` | subsystem docs (incl. `obd_monitors.md`) and deep-dives (KWP/diagnostics, I/O, units, OS remainder) |
| `re/e3/fn_docs/` | per-function documentation, batches b00–b40, each changed function with an "E3 vs E2" line |
| `re/e3/gaps/`, `re/e3/ledger/` | decode of every byte the first pass left unexplained; the byte ledger |
| `re/e3/names/` | symbol name sources (`*.json`: ported from E2, `e3_*.json` verified, `zz_resolved.json` adjudicated) and the merged list `merged.tsv`; `NAMES.md` is the readable index |
| `re/e3/export_named/` | Ghidra export with names applied: C and disassembly per 16 KB block, functions/callgraph/memrefs TSVs |
| `re/e3/tables/` | all lookup tables (`TABLES.md`, one CSV each), calibration scalars |
| `re/e3/port/` | how E3 was derived from E2: match maps (functions, instructions, addresses, flag bits), per-function status, per-scope findings, agent briefs |
| `re/e2/` | the E2 analysis, same layout; `ERRATA.md` lists the corrections found during the E3 work |
| `re/tools/` | `q.py` (query the export), `ledger.py`, `merge_names.py`, `gen_names_md.py`, `quarantine_split.py`, `check_refs.py` — all take `--ver e2\|e3` (default e3); E2→E3 porting: `port_match.py`, `port_names.py`, `port_doc.py`, `port_addr.py`, `port_ledger.py`, `fdiff.py`; `tables/` table extraction; `ghidra/` scripts and runners (`run.sh` Linux, `run.ps1` Windows) |
| `projects/logger/` | **subproject**: OBD2 / K-line live-data logger + live dashboard for the car (E2 table; E3 with `--ver e3`), run on the car |
| `projects/dumper_flasher/` | **subproject**: ECU backup read and flashing (design notes only) |
| `projects/nitrous/` | **subproject**: wet-nitrous build plan and the E3 timing-retard patch design (analysis only) |
| `projects/two_step/` | **subproject**: two-step launch limiter on the stock second rev limit, fuel or spark cut (design + image build script, untested) |
| `quarantine/immobilizer/` | immobilizer documentation, kept out of the default context — see its README before opening |

## Quick checks (run from this folder)

```bash
python3 -I re/tools/ledger.py --ver e3
```
Expected: `Unexplained bytes: 0 in 0 runs` (same for `--ver e2`).

```bash
python3 -I re/tools/q.py fn 12b4be
```
Prints the decompiled E3 final-advance function with callers/callees (`--ver e2 fn 12b8b4` for E2).

```bash
python3 -I re/tools/fdiff.py 12b4be
```
Shows how an E3 function differs from its E2 counterpart (here: identical after address translation).

```bash
python3 -I projects/logger/logger.py --mock --probe
```
Runs the logger against its built-in fake adapter (needs `pip install pyserial` only for real hardware).

## Status

- **Reverse-engineering: complete** for E2 and E3. What still needs the car or a bench is listed in
  `re/e3/FIRMWARE.md` §18 (board variant / CAN2 wiring, MIL pin, MAP and battery formulas, spark zero ±1°, VSS
  pulses/km, A/C pressure scale, connector-pin continuity, whether generic OBD-II answers).
- **Immobilizer (E3):** moved into quarantine mechanically; not analysed (see `quarantine/immobilizer/README.md`).
- **Logger:** working on the car (E2 decode table by default; KW901 Bluetooth ELM or raw KKL cable; live dashboard).
- **Dumper:** K-line DDLI reader working on the raw KKL cable (~100 B/s); the car's ECU read and compared. No flasher.
- **Nitrous retard patch:** ported to the car (E2 code + its calibration, retard re-derived from its spark map); build script
  `projects/nitrous/build_nitrous.py`, tested only on a reconstructed stand-in image (NOT flashable); nothing flashed.
- **Two-step launch limiter:** ported to the car (uses the dormant factory second limiter, E2 FD50.0 / cal 0x2742);
  build script tested only on the reconstructed stand-in; nothing flashed. Both need a full read of the car's ECU first.
