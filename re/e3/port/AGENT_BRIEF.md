# E3 port — brief for each analysis agent

The owner's car runs the **E3** (Euro 3) software `S110140023A`, image
`firmware/extracted/logan16_S110140023A_E3_full.bin`. The complete static RE in `re/e2/` was done on the **E2** image
(`S110140011A`). Goal: an E3 analysis as complete as the E2 one — every function documented, every byte explained,
every address correct for E3 — reusing E2 wherever the code is the same.

Project root: `/home/mihai/Projects/logan-hacking/ems3132-logan-re`. Read `CLAUDE.md` there first (rules: read-only,
confidence on every claim, plain technical English, tables over prose). Run every script from the project root with
`python3 -I`.

## What is already done (do not redo)
- Ghidra analysis of E3 with E2 names ported: `re/e3/export_named/` (functions.tsv, callgraph.tsv, memrefs.tsv,
  decomp/*.c, disasm/*.s). Do **not** run Ghidra (shared project, locking); everything you need is exported.
- E2→E3 maps in `re/e3/port/`: `func_map.tsv` (E2 entry → E3 entry, match method), `insn_map.tsv`, `addr_map.tsv`
  (RAM / cal / program-data operands), `bit_map.tsv` (flag bits: they moved, e.g. E2 `FD50.8` = E3 `FD4C.4`),
  `fn_status.tsv` (every E3 function: identical / changed / new, with change size), `unmatched_a.tsv` (E2-only functions).
- Draft E3 docs: every E2 doc translated with `re/tools/port_doc.py` into `re/e3/` (same file names). Addresses that
  could not be translated carry the mark **⟨E2⟩** and still show the E2 value. Translated addresses can also be wrong
  (range ends, addresses inside changed code, data found by byte pattern): treat every address as unverified.
- Name files `re/e3/names/*.json` = E2 names moved to E3 addresses (fields `e2`, `port`).
- Tables re-extracted for E3: `re/e3/tables/tables.json` (275 tables vs 266 in E2), `scalars.json`, `calls.tsv`.
- Ledger: `python3 -I re/tools/ledger.py --ver e3` → `re/e3/ledger/unexplained.tsv` (runs still unexplained);
  E2 explanations ported by pattern in `re/e3/ledger/explained_port_*.tsv`; those that could not be placed:
  `re/e3/port/ledger_not_ported.tsv`.

## Tools
- `python3 -I re/tools/q.py [--ver e2] fn <addr> [asm] | xref <addr…> | callers | callees | grep <re> | cal <off> [n] | flash <off> [n] | tree <addr>`
  (default version is e3; add `--ver e2` to look at E2).
- `python3 -I re/tools/fdiff.py <e3_addr>`: diff of the E3 function against its E2 counterpart with E2 operands
  translated to E3 — only real changes remain (`--all` for the whole body).
- `python3 -I re/tools/port_addr.py code|ram|cal|d16|file <e2addr…>`: E2 → E3 address.
- E2 documentation for reference: `re/e2/fn_docs/`, `re/e2/subsys/`, `re/e2/FIRMWARE.md`, `re/e2/NAMES.md`.

## Your job, for the scope given in your prompt
1. **Every E3 function in scope gets a correct section** in its fn_docs batch file (format as in E2:
   `### 0xADDRESS name`, then Purpose / Trigger / Inputs / Outputs / Notes with confidence high/med/low).
   - `identical` functions: check the section's addresses against the E3 code (`q.py fn`, `xref`), fix every
     ⟨E2⟩ mark and every wrong address; content stays. Calibration *values* quoted from E2 may differ in E3: check
     each one quoted with `q.py cal` and correct it.
   - `changed` functions: run `fdiff.py`, update the section to describe the E3 behaviour, and add a line
     `- E3 vs E2: …` stating exactly what changed (or "address/flag relocation only" if that is all).
   - `new` functions (no E2 counterpart): analyse from scratch (decompiled C + asm, callers/callees, xrefs) and write
     a full section. Insert it in address order in the batch file of your scope whose range it falls in (or the
     nearest one in your scope). Give it a name (snake_case, subsystem prefix like the E2 names).
   - E2-only functions (header still ⟨E2⟩ after checking `unmatched_a.tsv`): keep the section but retitle it
     `### (E2 only, 0xE2ADDR) name` with one line saying it has no E3 counterpart and, if you can tell, why.
   - Fix the batch file's title line and intro (address range, function count, module description) for E3.
   - No ⟨E2⟩ mark may remain in your files when you finish.
2. **Names**: write `re/e3/names/e3_<scope>.json` (`{"functions"|"ram"|"cal": {"0xaddr": {"name","desc","conf"}}}`)
   for every new function and every new or renamed RAM variable / calibration item you identify, and for corrections
   to ported names that are wrong in E3. Do not edit the ported `re/e3/names/*.json` files.
3. **Bytes**: every run in `re/e3/ledger/unexplained.tsv` inside your scope's address range must be explained in
   `re/e3/ledger/explained_e3_<scope>.tsv` (`start<TAB>end<TAB>category<TAB>note`, file offsets in hex, categories as
   in E2: code, data_table, pointer_table, descriptor, string_id, padding, erased, checksum_stamp, …). Check the E2
   explanation of the same structure (`re/e2/ledger/`, `re/e3/port/ledger_not_ported.tsv`) and re-verify it in E3.
4. **Findings**: write `re/e3/port/findings_<scope>.md`: a short table of every functional E3-vs-E2 difference in your
   scope (what, where, effect, confidence), new features (Euro 3 items such as downstream O2 / catalyst monitoring,
   misfire, OBD monitors, new DTCs), calibration-structure changes, and anything you could not resolve. The subsystem
   documents are rewritten later from these files, so be precise and give E3 addresses.

## Rules
- Only edit the files your prompt assigns to you plus the new files named above. Other agents work in parallel on
  other files.
- (Historical, rule since dropped 2026-12-08) the quarantine folder was off limits: do not open, grep or summarise it. Immobilizer functions show a stub body
  ("body quarantined"); keep their sections as stubs (name + one line), do not analyse them. Never derive a security
  access seed/key algorithm, a stored code or a bypass; document security access at purpose/inputs/outputs level only.
- Evidence first: every statement must come from the E3 code or data. Mark confidence. If something cannot be
  resolved statically, say so in your findings file.
- Your final message: what you covered (counts: identical checked / changed updated / new documented / E2-only),
  remaining doubts, and the ledger runs you explained (bytes).
