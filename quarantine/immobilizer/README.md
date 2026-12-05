# Quarantine: immobilizer

**Not part of the default context.** Agents: do not open, search, summarise or quote anything in this folder unless the
user explicitly asks for immobilizer work on their own unit. General firmware work never needs it.

**Why it is separate.** The immobilizer was documented completely for the E2 image (understanding, and the
donor-ECU repair question). That material is sensitive and kept out of everyday context so it is not loaded, quoted
or carried into unrelated work by accident. The main references keep only a stub (`re/e2/FIRMWARE.md` §12,
`re/e3/FIRMWARE.md` §12).

**Boundary for any work here.** Purpose / inputs / outputs and the owner's own unit only. No generic tool for other
vehicles, no bypass procedure, no key or seed/key algorithm.

One folder per software version, same layout as `re/<ver>/`:

| Path | Contents |
| --- | --- |
| `IMMO_BRIEF.md` | the brief the immobilizer pass was run under (scope limits) |
| `SESSION_HANDOVER.md` | that session's hand-over note (E2 work) |
| `e2/` | **E2, complete.** `FIRMWARE_section12.md` (full summary behind the §12 stub), `subsys/immo_full.md`, `subsys/nvm_immo.md`, `names/`, `ledger/explained_immo.tsv`, `fn_docs/`, `gaps/` and `export_named/` (sections and bodies cut from `re/e2/`, stubs left there) |
| `e3/` | **E3, mechanical only.** Immobilizer function bodies cut from `re/e3/export_named/` by `quarantine_split.py --ver e3`, name files ported from E2 by address matching (`names/`), E2 ledger ranges ported by byte pattern (`ledger/`), entries that could not be ported (`port/`). **E3 functional write-up: `e3/subsys/immo_full.md`** (purpose/inputs/outputs; the E3 addresses, flags and cal, with the directly re-verified points vs the parts ported from E2). |

Files inside `e2/` were written before the repo was split by version; their `re/...` paths mean `re/e2/...`.

**Tools.** `python -I re/tools/ledger.py --ver e2|e3 --with-quarantine` and
`python -I re/tools/merge_names.py --ver e2|e3 --with-quarantine` include this folder; without the flag they leave it
out. `re/tools/quarantine_split.py --ver e2|e3` moves immobilizer sections here again after a re-export.
