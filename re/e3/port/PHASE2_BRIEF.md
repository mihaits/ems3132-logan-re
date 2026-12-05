# E3 port, phase 2 — rewriting the subsystem documents

Read `AGENT_BRIEF.md` (same folder) first for the context, tools and rules; they all apply.

Phase 1 is done: every E3 function has a verified section in `re/e3/fn_docs/b00.md`–`b40.md` (with `- E3 vs E2:` lines
on changed functions), every byte is explained (`re/e3/ledger/`), and each scope wrote
`re/e3/port/findings_<scope>.md` (a1 boot, a2 header/vectors/OS tables, b ISRs/crank/OS core, c 0x118840-0x11FBFF,
d CCP/OBD/KWP, e purge/smoothness/power, f ignition/knock, g lambda/fuel/OBD monitors, h sensors/OS tasks,
i library/DTC/NVM writers, j calibration, k NVM). Name files: `re/e3/names/e3_<scope>.json` (verified) override the
ported `re/e3/names/*.json`.

The subsystem documents in `re/e3/subsys/`, `re/e3/questions/`, `re/e3/gaps/` are still the **mechanical
translation** of the E2 documents: addresses may be wrong, ⟨E2⟩ marks remain, flag bits are often wrong (E3 flag
words are shifted), and nothing E3-specific is in them.

## Your job, for each document assigned to you
1. Rewrite it so it describes **E3** (`S110140023A`) correctly and completely, keeping the E2 document's structure,
   depth and style (tables over prose, confidence on every claim).
   - Take addresses, names and behaviour from the verified fn_docs sections and the findings files, not from the
     draft. Check anything you are unsure of in the code (`q.py`, `fdiff.py`).
   - Calibration values: quote the E3 values (`q.py cal`).
   - Add the E3-only material from the findings files that belongs to the subject.
   - End each document with a section **"E3 vs E2"**: a table of every difference relevant to the subject (what,
     E3 address, E2 address, effect, confidence).
   - Statements the findings show to be wrong in E2 too: correct them, and list them in a short
     **"Corrections to the E2 document"** section (the E2 errata list is built from these).
2. No ⟨E2⟩ mark may remain. Function names must match the merged E3 names (`re/e3/names/merged.tsv`; regenerate
   with `python3 -I re/tools/merge_names.py --ver e3` if needed, read-only use).
3. Do not edit fn_docs, names, ledger, findings or files assigned to other agents. If you find an error in a
   fn_docs section, report it in your final message instead.
4. The quarantine rule holds: immobilizer material is referenced as a stub only.
5. Final message: the files you rewrote, the main E3 content you added, the E2 corrections, errors you found in
   other files, and anything unresolved.
