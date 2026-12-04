# Instructions for agents working in this tree

You are picking up a finished static reverse-engineering of an EMS3132 engine ECU (Dacia Logan K7M, image
`firmware/extracted/logan16_S110140011A_E2_full.bin`). Do not re-derive it: read, query, extend.

## Cold start, in order
1. `README.md` (layout, status) — 2 minutes.
2. `re/FIRMWARE.md` — the reference. Read the document map and the section you need, not the whole file at once.
3. For a subproject, its own `README.md` under `projects/<name>/`.
4. Look things up with the query tool instead of opening the large C/asm files:
   `python -I re/tools/q.py fn <addr> [asm] | xref <addr…> | callers <addr> | callees <addr> | grep <regex> | cal <off> [n] | flash <off> [n] | tree <addr> [depth]`.
   Run every script from the project root with `python -I`.

## Rules
- **Read-only on the car and on ECUs.** Nothing is flashed from this work. Patches are design/analysis until the owner
  decides otherwise, and then only after a full backup read and a bench test on a spare ECU (`projects/dumper_flasher/`).
- **Quarantine.** `quarantine/immobilizer/` is excluded from the default context. Do not open, grep, summarise or quote
  it unless the user explicitly asks for immobilizer work on their own unit, and then read its README first. Default
  tool runs leave it out; `ledger.py` and `merge_names.py` take `--with-quarantine` to include it. Immobilizer
  function bodies in `re/export_named/` and immobilizer sections in `re/fn_docs/`, `re/gaps/` are stubs pointing there.
  If you regenerate the export from Ghidra, re-run `python -I re/tools/quarantine_split.py` afterwards.
- **Security access / immobilizer boundary.** Document at purpose/inputs/outputs level only. Never derive a seed/key
  algorithm, a stored code, or a bypass.
- **Evidence and confidence.** Every claim carries high / med / low. Code is authoritative over earlier notes; record
  overturned claims in `re/FIRMWARE.md` §17. Anything that needs the car goes in §18 with how to measure it.
- **Keep the core separate from the projects.** `re/` describes the firmware as it is. Modification work (logger,
  dumper/flasher, nitrous, anything new) lives in `projects/<name>/` and links into `re/`, not the other way round
  (`re/FIRMWARE.md` §16 is just a pointer list).

## Conventions
- Addresses: functions/program `0x11xxxx–0x13xxxx` (file = addr − 0x100000); boot `0x00xxxx`; "cal 0xNNNN" =
  calibration offset (file 0x8000 + off); RAM/SFR 16-bit (`0xE26C`, `0xFD6C.5` = bit 5).
- New names: add `re/names/<area>.json` (`{"functions"|"ram"|"cal": {"0xaddr": {"name","desc","conf"}}}`, snake_case
  with a subsystem prefix), then `python -I re/tools/merge_names.py` and `python -I re/tools/gen_names_md.py` (rebuilds `re/NAMES.md`). Applying them to Ghidra and re-exporting is in
  `re/FIRMWARE.md` §20 (Ghidra install paths are machine-specific: `re/tools/ghidra/run.ps1`).
- New byte explanations: `re/ledger/explained_<area>.tsv` (start, end, category, note; file offsets), then
  `python -I re/tools/ledger.py` must still report 0 unexplained.
- No stale references: after moving or renaming anything, `python -I re/tools/check_refs.py` must print nothing.
- Writing: plain technical English, tables over prose, no padding.

## Starting a new subproject
Create `projects/<name>/README.md` with: goal, status, files, what it relies on in `re/` (section links), what needs
the car, and next steps. Keep scripts dependency-light and runnable with `python -I`.
