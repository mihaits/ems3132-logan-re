# Quarantine: immobilizer

**Not part of the default context.** Agents: do not open, search, summarise or quote anything in this folder unless the
user explicitly asks for immobilizer work on their own unit. General firmware work never needs it.

**Why it is separate.** The immobilizer was documented completely for the owner's own ECU (understanding, and the
donor-ECU repair question). That material is sensitive and kept out of everyday context so it is not loaded, quoted
or carried into unrelated work by accident. The main reference keeps only a stub (`re/FIRMWARE.md` §12).

**Boundary for any work here.** Purpose / inputs / outputs and the owner's own unit only. No generic tool for other
vehicles, no bypass procedure, no key or seed/key algorithm.

| Path | Contents |
| --- | --- |
| `IMMO_BRIEF.md` | the brief the immobilizer pass was run under (scope limits) |
| `SESSION_HANDOVER.md` | that session's hand-over note |
| `FIRMWARE_section12.md` | the full summary behind the stub in `re/FIRMWARE.md` §12 |
| `subsys/immo_full.md`, `subsys/nvm_immo.md` | full subsystem docs (nvm_immo §1–2 also exist, without immobilizer detail, as `re/subsys/nvm.md`) |
| `names/` | immobilizer name files (non-immobilizer entries were copied to `re/names/nvm.json`) |
| `ledger/explained_immo.tsv` | byte explanations for the immobilizer bytes (the default ledger is 0 unexplained without it) |
| `fn_docs/`, `gaps/` | immobilizer sections cut from `re/fn_docs/*.md` and `re/gaps/*.md` (stubs left there) |
| `export_named/` | immobilizer function bodies cut from `re/export_named/decomp` and `disasm` (stubs left there) |

**Tools.** `python -I re/tools/ledger.py --with-quarantine` and `python -I re/tools/merge_names.py --with-quarantine`
include this folder; without the flag they leave it out. `re/tools/quarantine_split.py` moves immobilizer sections
here again after a re-export.
