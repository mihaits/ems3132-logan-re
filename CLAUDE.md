# Instructions for agents working in this tree

You are picking up a finished static reverse-engineering of an EMS3132 engine ECU (Dacia Logan K7M) in two software
versions. **The owner's car runs the E2 program code byte for byte** (`firmware/extracted/logan16_S110140011A_E2_full.bin`,
analysis in `re/e2/`) **with its own calibration 8200483739** (K-line dump of the car, 2026-12-06:
`projects/dumper_flasher/CAR_VS_E2.md`; the dump files are git-ignored in `projects/dumper_flasher/dumps/`). A complete
256 KB read of the car exists since 2026-12-08 (`projects/dumper_flasher/dumps/car_8200483739_full.bin`, local only: it holds the car's
immobilizer data and VIN; never commit it or print its EEPROM area): its boot code is E2 as well. It was first
assumed to be E3 (`logan16_S110140023A_E3_full.bin`, `re/e3/`): E3 is a recompiled later version with every address
moved; it is the more complete write-up of the shared algorithms but none of its addresses apply to the car. Work for
the car uses E2 addresses and the car's calibration values. Do not re-derive the analysis: read, query, extend.

## Cold start, in order
1. `README.md` (layout, status) — 2 minutes.
2. `re/e2/FIRMWARE.md` for the car's code and `projects/dumper_flasher/CAR_VS_E2.md` for its calibration;
   `re/e3/FIRMWARE.md` for the fuller write-up of shared algorithms (E3 addresses). Read the document map and the section
   you need, not the whole file at once.
3. For a subproject, its own `README.md` under `projects/<name>/`.
4. Look things up with the query tool instead of opening the large C/asm files:
   `python3 -I re/tools/q.py [--ver e2] fn <addr> [asm] | xref <addr…> | callers <addr> | callees <addr> | grep <regex> | cal <off> [n] | flash <off> [n] | tree <addr> [depth]`
   (default version e3: **pass `--ver e2` for anything about the car**). `python3 -I re/tools/fdiff.py <e3_addr>` shows
   what changed against E2.
   Run every script from the project root with `python3 -I` (`python -I` on Windows).
5. On the car (raw KKL cable, `--port kkl:/dev/ttyUSB0`): `projects/logger/` live data; `projects/security_verifier/`
   keys (levels 1 and 2 proven); `projects/dumper_flasher/` reads (`l2_dump.py` = full 256 KB). Every key-sending tool
   reads the seed constant from `21 F1` first and sends a key at most once; the ECU accepts one seed request per
   power-on, and any accepted seed request leaves it in the boot loader (ignition off ~30 s afterwards). Check boot
   behaviour offline first with `projects/security_verifier/emu_boot.py`, which runs the boot loader's own code.

## Rules
- **Read-only on the car and on ECUs.** Nothing is flashed from this work. Patches are design/analysis until the owner
  decides otherwise, and then only after a bench test on a spare ECU (`projects/dumper_flasher/`). The full backup
  read exists (2026-12-08; a read-only dated copy locally and one on the owner's Google Drive).
- **Immobilizer documentation** lives with the rest of the analysis: `re/e2/subsys/immo_full.md` (full decode,
  including the blank-EEPROM relearn after a boot-loader erase), `re/e2/subsys/nvm_immo.md`, `re/e2/FIRMWARE.md` §12,
  and the E3 write-up `re/e3/subsys/immo_full.md`. (It was kept in a separate quarantine folder until 2026-12-08; the
  owner dissolved it once the scope rule below was settled.) The scope rule applies to it unchanged. Never print or
  commit the car's own stored immobilizer data from its dump.
- **Security-access and immobilizer scope.** This is the owner's own car and spare/donor units. Engine security
  access (the seed/key algorithm), full-flash dump and reflash are **in scope** — derive, implement and verify them
  (`projects/security_verifier/`, `projects/dumper_flasher/`). The immobilizer is limited to **one** operation:
  resetting a spare/used ECU to the virgin, ready-to-learn state so it can be re-paired to a car (standard
  donor-reuse / repair, offered by many tools). Do **not** build or document an immobilizer bypass, emulator or
  delete, and do not read out or derive the stored secret/PIN or the UCH↔ECU pairing key to defeat the anti-theft
  check — virginize resets that data, it does not reveal or circumvent it. (The earlier blanket "never derive a
  seed/key algorithm" rule came from a session that misread the owner's intent; it is replaced by this.)
- **Evidence and confidence.** Every claim carries high / med / low. Code is authoritative over earlier notes; record
  overturned claims in `re/e3/FIRMWARE.md` §17 (E2 errors: `re/e2/ERRATA.md`). Anything that needs the car goes in §18
  with how to measure it.
- **Keep the core separate from the projects.** `re/` describes the firmware as it is. Modification work (logger,
  dumper/flasher, nitrous, anything new) lives in `projects/<name>/` and links into `re/`, not the other way round
  (`re/e3/FIRMWARE.md` §16 is just a pointer list).

## Conventions
- Addresses: functions/program `0x11xxxx–0x13xxxx` (file = addr − 0x100000); boot `0x00xxxx`; "cal 0xNNNN" =
  calibration offset (file 0x8000 + off); RAM/SFR 16-bit (`0xE26C`, `0xFD6C.5` = bit 5). Say which version an address
  belongs to whenever both appear.
- New names: add `re/<ver>/names/<area>.json` (`{"functions"|"ram"|"cal": {"0xaddr": {"name","desc","conf"}}}`,
  snake_case with a subsystem prefix), then `python3 -I re/tools/merge_names.py --ver <ver>` and
  `python3 -I re/tools/gen_names_md.py --ver <ver>` (rebuilds `re/<ver>/NAMES.md`). Verified names (no `port` field)
  beat names ported from E2; conf `final` (`zz_resolved.json`) beats everything. Applying them to Ghidra and
  re-exporting is in `re/e3/FIRMWARE.md` §20 (runners: `re/tools/ghidra/run.sh` on Linux, `run.ps1` on Windows;
  install paths are machine-specific).
- New byte explanations: `re/<ver>/ledger/explained_<area>.tsv` (start, end, category, note; file offsets), then
  `python3 -I re/tools/ledger.py --ver <ver>` must still report 0 unexplained.
- No stale references: after moving or renaming anything, `python3 -I re/tools/check_refs.py` must print nothing.
- Writing: plain technical English, tables over prose, no padding.

## Starting a new subproject
Create `projects/<name>/README.md` with: goal, status, files, what it relies on in `re/e2/` (the car's code; section
links), what needs the car, and next steps. Build images from the car's full read (as `projects/two_step/` and
`projects/nitrous/` do) and recompute the CRC stamps (`re/e2/FIRMWARE.md` §13.4). Keep scripts dependency-light and runnable with `python3 -I`.
