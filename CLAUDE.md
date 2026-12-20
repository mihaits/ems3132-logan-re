# Instructions for agents working in this tree

This repository is a finished static reverse-engineering of the EMS3132 engine ECU of the owner's Dacia Logan 1.6
(K7M), in two software versions, plus tools that work with the car.

**What this project is for.** A hobby project by the owner of a 2005 Dacia Logan 1.6 (K7M) about that one car:
understand its engine software, log live data, keep a verified backup of its ECU, repair it with a donor ECU if needed,
and make documented, bench-tested tuning changes to it (a launch limiter, a timing retard for nitrous). Everything here
works through the car's own diagnostic port and the owner's own hardware. It is not for other people's vehicles, and
it does not defeat the anti-theft system (see Scope below).

- **The car runs the E2 code** byte for byte (`firmware/extracted/logan16_S110140011A_E2_full.bin`, analysis in `re/e2/`)
  **with its own calibration 8200483739** (`projects/dumper_flasher/CAR_VS_E2.md`). Work for the car uses E2 addresses
  and the car's calibration values.
- **E3** (`re/e3/`, S110140023A) is a later, recompiled version: every address differs, but it is the fuller write-up
  of the algorithms both versions share. None of its addresses apply to the car.
- **The car's complete 256 KB flash** is in `projects/dumper_flasher/dumps/car_8200483739_full.bin` (git-ignored,
  local only: it holds the car's immobilizer data and VIN). Never commit it. From its EEPROM area (file 0x4000-0x7FFF)
  decode and print only non-immobilizer fields (faults, counters, adaptations, freeze frames); never print the
  immobilizer bytes (0xE795-0xE79D of the 0xE780 block, 0xE620-0xE62B of the 0xE61E block, the discrete key-counter
  records), raw EEPROM bytes or the VIN (`re/e2/subsys/nvm.md`, FIRMWARE §11).

Do not re-derive the analysis: read, query, extend.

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
   keys (levels 1 and 2); `projects/dumper_flasher/` reads (`l2_dump.py` = full 256 KB). Every key-sending tool
   reads the seed constant from `21 F1` first and sends a key at most once; the ECU accepts one seed request per
   power-on, and any accepted seed request leaves it in the boot loader (ignition off ~30 s afterwards). Check boot
   behaviour offline first with `projects/security_verifier/emu_boot.py`, which runs the boot loader's own code.
   `projects/tuner/` is the owner's app over these tools (live, logs, calibration editor, patches, flash, backup);
   `--sim` runs it without the car.

## Rules
- **Flashing.** Agents never write to an ECU on their own initiative: every write is the owner's decision, run by the
  owner or at the owner's explicit request. Images go to the car's ECU directly, no spare-ECU bench test (owner
  decisions 2026-12-08 for the stock image, 2026-12-10 for patched images), when all of these hold: built from the
  car's full level-2 read; `projects/dumper_flasher/flash_write.py --selftest` passes for the current flasher code;
  `--dry-run` and `--emulate` (the whole session for that exact image in the boot-code emulator) pass; the stock image
  stays ready as the way back. The reviewed patch-site list `projects/dumper_flasher/program_sites.py` is data, not
  flasher code: adding a site needs `--dry-run` and `--emulate` for the image, not a new self-test (owner decision
  2026-12-20). A full backup of the car exists (read-only dated copy locally, a second copy on the owner's Google Drive).
- **Scope.** This is the owner's own car and spare/donor units. Engine security access (seed/key), full-flash read and
  reflash are in scope: derive, implement and verify them (`projects/security_verifier/`, `projects/dumper_flasher/`).
  For the immobilizer the one operation in scope is returning a spare or used ECU to the virgin, ready-to-learn state so
  it can be paired to a car (standard donor-ECU repair); virginizing resets that data, it does not reveal or circumvent
  it. Do not build or document an immobilizer bypass, emulator or delete, and do not read out or derive the stored code
  or the pairing key. The immobilizer documentation is `re/e2/subsys/immo_full.md`,
  `re/e2/subsys/nvm_immo.md`, `re/e2/FIRMWARE.md` §12 and `re/e3/subsys/immo_full.md`.
- **Evidence and confidence.** Every claim carries high / med / low. Code is authoritative over earlier notes; record
  overturned claims in `re/e3/FIRMWARE.md` §17 (E2: `re/e2/ERRATA.md`). Anything that needs the car goes in §18 of
  the FIRMWARE file with how to measure it.
- **Keep the core separate from the projects.** `re/` describes the firmware as it is. Modification work (logger,
  dumper/flasher, nitrous, anything new) lives in `projects/<name>/` and links into `re/`, not the other way round.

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
- Writing: plain technical English, tables over prose, no padding. Docs state the current state; history belongs in
  `re/<ver>/ERRATA.md`, §17 and the project notes, not in this file or the README.

## Starting a new subproject
Create `projects/<name>/README.md` with: goal, status, files, what it relies on in `re/e2/` (the car's code; section
links), what needs the car, and next steps. Build images from the car's full read (as `projects/two_step/` and
`projects/nitrous/` do) and recompute the CRC stamps (`re/e2/FIRMWARE.md` §13.4). Keep scripts dependency-light and
runnable with `python3 -I`.
