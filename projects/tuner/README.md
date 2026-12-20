# Subproject: tuner app

**Goal.** One local page for everything the project does with the car: live data and recording, the recorded logs,
a calibration editor for every table and scalar the code reads, the patch builders, flashing with the required checks,
and full backups / restore. It drives the project's existing, self-tested tools; it adds no ECU protocol of its own.

**Target.** The owner's car: E2 code S110140011A with calibration 8200483739. All addresses are E2.

**Status.** Built 2026-12-10 and tested on the simulator (`--sim`): live data over `kkl:sim`, log viewer, table and
scalar editing and saving, the two-step build, the dry-run and emulated-session checks, the simulated write and the
simulated backup. Not yet used at the car.

```bash
python3 -I projects/tuner/tuner.py
```
Then open http://127.0.0.1:8780. `--sim` runs without the car (simulated K-line for live data; the write runs in the
boot-code emulator; the backup reads the simulated ECU). `--port` sets the default cable (`kkl:/dev/ttyUSB0`).
Standard library only; the page has no external assets.

| Tab | What it does | Tool underneath |
| --- | --- | --- |
| Live | the live dashboard (presets, recording to `projects/logger/logs/`) | `../logger/gui_logger.py` engine, same page |
| Logs | recorded CSVs as stacked charts on one time axis, hover to read every channel | — |
| Calibration | every table (266) and scalar (1388) of the E2 catalog, read from any image: heat-map grid with RPM always across (tables stored with RPM as rows are shown turned), every table named, values and axes in physical units from `re/e2/tables/units.json` (259 of 266 tables; spark in deg, dwell and dead time in ms, factors as 1.0 = neutral, MAP kPa, °C, V, timers in s or TDC events) with the confidence and the code evidence per table, a live operating-point marker (cell under the current rpm/MAP/coolant while Live is connected), curves and row charts; set / add / scale / interpolate / copy / paste on a selection, undo, compare with another image; saves a new image under dumps/tuner/ with the calibration CRC stamp recomputed and a change list next to it | `calmodel.py` over `re/e2/tables/` and `re/e2/names/merged.tsv` |
| Patches | two-step launch limiter (rpm, WOT or P2.5 trigger, retard) built from any flashable image; list of patched images | `../two_step/build_two_step.py` |
| Flash | pick an image (shows calibration bytes and program sectors that change), run the three checks, tick the preconditions, type the confirmation, write; post-write check; flash history | `../dumper_flasher/flash_write.py` (minimal session) |
| Backup | full 256 KB read saved read-only under dumps/backups/, list of reads with stamps, EEPROM fields of a read (non-immobilizer only), restore through the Flash tab | `../dumper_flasher/l2_dump.py --compare none`, `nvm_decode.py` |

**Safety rules the app enforces** (CLAUDE.md "Flashing"):
- The write button is enabled only when `flash_write.py --selftest` has passed for the current tool files (hash of
  the flasher, payloads, fixtures and emulator; not of the patch-site list `program_sites.py`, which is data) and `--dry-run` and `--emulate` have passed for that exact image
  (sha256); results are cached under dumps/tuner/. The owner then ticks the preconditions and types
  `FLASH <first 8 hex digits of the image's sha256>`; the server checks the cached results and the confirmation again.
- A running write cannot be stopped from the page (the tool stops by itself on any error; the ECU then starts in the
  boot loader and can be written again).
- Images and backups stay in `../dumper_flasher/dumps/` (git-ignored: immobilizer data and VIN). The editor never
  shows the EEPROM area; the EEPROM view runs `nvm_decode.py`, which prints only non-immobilizer fields. Lines with
  "VIN" are masked in the job output.
- Only calibration bytes cal 0x0000-0x7FDF can be edited; breakpoint axes are shown read-only (several tables share
  one axis); bytes in program flash are read-only.
- The server owns the cable: live logging is disconnected before a flash, check or backup job.

| File | Contents |
| --- | --- |
| [tuner.py](tuner.py) | HTTP server (stdlib), image registry, calibration save, check cache, job runner (one subprocess at a time, output streamed to the page) |
| [calmodel.py](calmodel.py) | catalog of tables and scalars (names, notes, confidence, axes, scaling), value read-out, edit checks, image diff by catalog item |
| [web/index.html](web/index.html) | the page (tabs above), same palette as the logger dashboard, light and dark |

**Relies on** (`re/e2/`): tables and axes `re/e2/tables/TABLES.md` (+ `tables.json`, `scalars.json`,
`doc_notes.json`); spark scaling `re/e2/FIRMWARE.md` §6; flashing and CRC stamps §13.2-§13.4; rev limits §7.

**Needs the car.** First use of the Flash and Backup tabs at the car (same tools as the command line). The units the
app shows come from the code; the car only confirms their physical accuracy, and those checks are already
`re/e2/FIRMWARE.md` §18 items 1 (MAP sensor against a barometer / vacuum pump), 2 (spark offset with a timing light)
and 4 (VSS pulses/km). No other unit needs the car.

**Next steps.**
1. At the car: a backup from the Backup tab, then the next write from the Flash tab.
2. ~~Live operating point~~ and ~~table units~~ (2026-12-10). Still open, no car needed: units of the scalars
   (1388; only the favourites are scaled) by the same code trace; the 7 tables without a unit (FIRMWARE §8.2).
3. Live marker on more axes: it covers the rpm forms (E43E, E438, E169, E16A, E232), MAP (E26C) and coolant/IAT;
   axes computed in the reading function (RLx, e.g. E2A2 = 2·E16A) and inputs the dashboard does not stream (air
   charge E163, after-start timers, E282) have no marker yet.
4. Spark cut and the nitrous retard in the Patches tab once they are reviewed (`../two_step/`, `../nitrous/`).
5. Axis editing for axes that belong to one table only.
