# Immobilizer completeness pass — EMS3132 E2 (own ECU, functional documentation)

Run this as its own session, isolated from the synthesis session. Goal: the immobilizer subsystem of this specific
ECU image has **no unexplained bytes and no assumed-and-skipped branches**. This is functional documentation of the
owner's own 20-year-old ECU, for understanding and for a possible donor-ECU repair. Static analysis; read-only.

## Context
- Image: `firmware/extracted/logan16_S110140011A_E2_full.bin`. Tools: `re/tools/q.py`. Memory map: `re/CONTEXT.md`.
- Prior partial work: `quarantine/immobilizer/subsys/nvm_immo.md` (record layout, compare/learn functions, enable bit, stored values).
- The main byte-ledger workflow deliberately left the immobilizer bytes in the EEPROM area (file 0x4000-0x7FFF)
  marked only as "immobilizer data block" — finish decoding them here.

## Do
1. Decode every immobilizer-related byte in the EEPROM-emulation records field by field (which bytes are the stored
   code, its complement/check, the key counter, state/flags, any checksum), referencing the actual values in the image.
2. Document the full mechanism with code evidence and confidence: the input line and its ISR, the frame/bit decode,
   how the received code is validated against the stored one, the learn / virgin / relearn procedure, the key counter,
   the authorization flag(s) and *every* function that reads them, and exactly what is inhibited on failure (which
   injection/fuel/start path, which flag, which instruction) and the warning-lamp output.
3. Note, factually, whether the engine-run inhibit can be cleanly identified (which bytes/flag a donor-ECU repair
   would need to satisfy) — this is the repair-feasibility question for the owner's own unit.

## Scope limit (the only one)
Document this ECU. Do **not** build or describe a generic tool that reads an arbitrary locked ECU's secret, a packaged
multi-ECU immobilizer-defeat kit, or anything whose purpose is other people's vehicles. Decoding the owner's own stored
code and documenting the check is in scope; a reusable theft/defeat tool is not.

## Output
`quarantine/immobilizer/subsys/immo_full.md` (supersedes the immobilizer section of `nvm_immo.md`) and `quarantine/immobilizer/names/immo_full.json`
(same format as the other name files). Also write `quarantine/immobilizer/ledger/explained_immo.tsv` (start/end/category/note, file offsets)
so the ledger can account for those bytes. Keep the writing plain and technical.
