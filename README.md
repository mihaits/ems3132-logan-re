# EMS3132 firmware reverse-engineering — Dacia Logan 1.6 8V (K7M)

Static reverse-engineering of a Siemens/Continental **EMS3132** engine ECU (Infineon C167, 16 MHz) for two software
versions. Every byte of each 256 KB image is accounted for (byte ledger at 0 unexplained), every function is
decompiled, named and documented. The car's ECU has been reflashed twice: its own stock calibration
(2026-12-10) and the two-step launch limiter (2026-12-20).

**Purpose.** A hobby project by the owner of one 2005 Dacia Logan 1.6, about that car: understanding its engine
software, live-data logging, a verified backup of its ECU, donor-ECU repair, and documented, bench-tested tuning
changes (launch limiter, nitrous timing retard). It works through the car's own diagnostic port, is not meant for other
people's vehicles, and does not defeat the anti-theft system.

| Version | Software / calibration | Emissions | Status |
| --- | --- | --- | --- |
| **E2** — the owner's car's code | S110140011A (image cal 8200488276) | Euro 2 image; the car's own cal is Euro 3 | **the car runs this program byte for byte** with its own calibration **8200483739** ([`projects/dumper_flasher/CAR_VS_E2.md`](projects/dumper_flasher/CAR_VS_E2.md)); analysis in `re/e2/`, corrections in `re/e2/ERRATA.md` |
| E3 | S110140023A, cal 8201010375 | Euro 3 (EOBD) | complete analysis in `re/e3/`, verified function by function against E2, plus what E3 adds (Mode 07, CCP over CAN2, knock adaptation). **Not the car**; the richest reference for shared algorithms |

**Start here:** for the car, [`re/e2/FIRMWARE.md`](re/e2/FIRMWARE.md) (its code) plus
[`projects/dumper_flasher/CAR_VS_E2.md`](projects/dumper_flasher/CAR_VS_E2.md) (its calibration);
[`re/e3/FIRMWARE.md`](re/e3/FIRMWARE.md) is the more complete write-up of the shared algorithms (E3 addresses).
Agents: read [`CLAUDE.md`](CLAUDE.md) first.

Both analysed images are third-party images. The car's own ECU is **read completely over the OBD K-line** without
opening it (SecurityAccess level 2 + a RAM loader, `projects/dumper_flasher/`): all 256 KB including the boot block and
the EEPROM area, all three CRC stamps verified; its boot and program code are E2 byte for byte. The dump is git-ignored
(it holds the car's immobilizer data and VIN).

## Layout

| Path | What it is |
| --- | --- |
| [`firmware/`](firmware/README.md) | input images: 3 full 256 KB images (E2, E3, and E4, a third version kept for reference, not analysed), their archives, 3 stock calibration files; provenance |
| `re/e3/` | **the E3 reverse-engineering** (same layout as `re/e2/`) |
| `re/e3/FIRMWARE.md` | consolidated reference: hardware, memory map, OS, crank/sync, ignition, fuel, sensors and units, I/O pins, NVM, boot/K-line, diagnostics (KWP2000/OBD map, DTC list), Euro 3 OBD monitors, CCP/CAN2, calibration options, corrections, open car-side measurements |
| `re/e3/subsys/`, `re/e3/questions/` | subsystem docs (incl. `obd_monitors.md`) and deep-dives (KWP/diagnostics, I/O, units, OS remainder) |
| `re/e3/fn_docs/` | per-function documentation, batches b00–b40, each changed function with an "E3 vs E2" line |
| `re/e3/gaps/`, `re/e3/ledger/` | decode of every byte the first pass left unexplained; the byte ledger |
| `re/e3/names/` | symbol name sources (`*.json`: ported from E2, `e3_*.json` verified, `zz_resolved.json` adjudicated) and the merged list `merged.tsv`; `NAMES.md` is the readable index |
| `re/e3/export_named/` | Ghidra export with names applied: C and disassembly per 16 KB block, functions/callgraph/memrefs TSVs |
| `re/e3/tables/` | all lookup tables (`TABLES.md`, one CSV each), calibration scalars |
| `re/e3/port/` | how E3 was derived from E2: match maps (functions, instructions, addresses, flag bits), per-function status, per-scope findings, agent briefs |
| `re/e2/` | the E2 analysis (the car's code), same layout; `ERRATA.md` lists corrections to the E2 documents |
| `re/tools/` | `q.py` (query the export), `ledger.py`, `merge_names.py`, `gen_names_md.py`, `check_refs.py` — all take `--ver e2\|e3` (default e3); E2→E3 porting: `port_match.py`, `port_names.py`, `port_doc.py`, `port_addr.py`, `port_ledger.py`, `fdiff.py`; `tables/` table extraction; `ghidra/` scripts and runners (`run.sh` Linux, `run.ps1` Windows) |
| `projects/logger/` | **subproject**: OBD2 / K-line live-data logger + live dashboard for the car (E2 table; E3 with `--ver e3`), run on the car |
| `projects/dumper_flasher/` | **subproject**: ECU backup over K-line (DDLI, level-1 `35 80`, **level-2 RAM loader: full 256 KB**), car-vs-E2 comparison; calibration flasher (stock image flashed on the car 2026-12-10) |
| `projects/security_verifier/` | **subproject**: SecurityAccess keygens (level 1 and 2, both proven on the car), the keyless seed-constant read (`21 F1`) and `emu_boot.py`, which runs the boot loader's own code offline |
| `projects/nitrous/` | **subproject**: wet-nitrous build plan and the timing-retard patch with its image builder (not flashed) |
| `projects/two_step/` | **subproject**: two-step launch limiter on the stock second rev limit, fuel or spark cut, with its image builder (not flashed) |
| `projects/tuner/` | **subproject**: the app (local web page) over all of the above: live data and recording, log viewer, calibration editor for every table and scalar, two-step builder, flashing with the required checks, full backups and restore; `--sim` runs without the car |
| `projects/features/` | **subproject (plan)**: runtime feature switch (throttle-pedal gesture with a dash-lamp answer, then a narrow `3D` write from laptop or phone) and a mild overrun burble mode |
| `projects/abs_probe/` | **subproject**: read-only ABS probe (Bosch ABS 8 at 0x01): identification, status, faults and freeze frames, wheel-speed watch for sensor dropouts (mock-tested, not run on the car) |
| `docs_car/` | local only (git-ignored): workshop-manual pages for the car |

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

- **Reverse-engineering: complete** for E2 and E3. What still needs a measurement on the car or a bench is listed in
  `re/e2/FIRMWARE.md` §18 (for E3: `re/e3/FIRMWARE.md` §18): MAP and battery formulas, spark zero ±1°, VSS pulses/km,
  A/C pressure scale, MIL pin, connector-pin continuity.
- **Immobilizer:** fully decoded for E2 (`re/e2/subsys/immo_full.md`, `re/e2/FIRMWARE.md` §12, including the
  blank-EEPROM relearn after a boot-loader erase); E3 has a purpose-level write-up (`re/e3/subsys/immo_full.md`).
- **Logger:** working on the car (E2 decode table by default; KW901 Bluetooth ELM or raw KKL cable; live dashboard).
- **Security access:** level 1 (`27 81/82`) and level 2 (`27 FD/FE`) keygens proven on the car; the per-unit seed
  constant is readable without a key (`21 F1`). `projects/security_verifier/`.
- **Dumper:** complete 256 KB backup of the car's ECU over K-line (`l2_dump.py`, ~1 KB/s), verified (boot, program
  and calibration stamps; cross-check with the level-1 read).
- **Flasher:** keeps the EEPROM area (`flash_write.py`: level 2, a RAM routine that erases only what changes, then
  the boot loader's own `34 81`/`34 82` write, `31 82` check and `35 80` read-back). First car run 2026-12-10 with
  the stock calibration (old session with a `34 83` record): 1 min 31 s, read-back equal, engine runs with no faults
  and its adaptations kept. The default session now writes no programming record (the same RAM routine sets cal
  0x7FF2 after the CRC check passes) and erases only the program sectors that change (WOT two-step: calibration +
  sector 0x30000): first car run 2026-12-20 with the two-step, 7 min 1 s, CRC check and read-back passed, engine runs
  with no faults.
- **Tuner app:** `projects/tuner/` (live, logs, calibration editor, patches, flash, backup); tested on the simulator.
- **Nitrous retard patch:** ported to the car (E2 code + its calibration, retard re-derived from its spark map); build
  script `projects/nitrous/build_nitrous.py` builds a stamp-consistent image from the car's own read. Nothing flashed.
- **Two-step launch limiter:** ported to the car (uses the dormant factory second limiter, E2 FD50.0 / cal 0x2742);
  `projects/two_step/build_two_step.py` builds from the car's own read. The car's P2.5 input reads 0 unwired, so the
  usable build is the wide-open-throttle trigger (2 program bytes + a 2-byte CRC fill word, program stamp unchanged):
  **on the car since 2026-12-20** (3500 rpm, fuel cut); the stopped test is next.
