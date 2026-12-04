# Subproject: wet nitrous build and ignition-retard patch

**Goal.** Owner's wet-nitrous build on the K7M, with an ECU change that pulls a fixed amount of spark advance while
the nitrous is armed.

**Status.** Planning and patch design only. No patch assembled, nothing flashed.

| File | Contents |
| --- | --- |
| [BUILD_PLAN.md](BUILD_PLAN.md) | the owner's build plan (hardware, shot sizing, BOM, phases, risks), updated 4 Dec 2026 with the RE results |
| [PATCH_RETARD.md](PATCH_RETARD.md) | the retard patch design (moved from `re/subsys/ignition.md` §4): patch point 0x12B954–0x12B969, the sketch, knock interaction |
| [FIRMWARE_NOTES.md](FIRMWARE_NOTES.md) | what the firmware means for the plan (moved from `re/FIRMWARE.md` §16): patch point, arming input options, fuel levers, knock, checksum |

**Relies on.** `../../re/subsys/ignition.md` §2.3 (final per-cylinder advance 0x12B8B4) and §2.5 (knock control);
`../../re/FIRMWARE.md` §6 (ignition), §7 (fuel), §9.1/§9.3 (spare inputs, pin 18), §15 (cal 0x0D1F spare bytes), §18
item 6 (connector-pin continuity for a spare input).

**Open decisions / needs the car.**
- Which input arms the retard: pin 18 (A/C pressure, needs the 0x120CCA patch) or a spare digital input (P2.7 / P2.4,
  connector pin still unknown — continuity check).
- Retard amount N × 0.375° in cal 0x0D1F.
- Spark zero point ±1° (timing light) before relying on logged advance.

**Next steps.**
1. Car's own ECU backup (`../dumper_flasher/`), confirm its software matches S110140011A.
2. Pick the arming input; assemble and verify the patch bytes against the disassembly (`python -I re/tools/q.py fn 12b8b4 asm`).
3. Bench-test on a spare ECU; verify the retard with the logger (E0FB in identifiers 0xA4/0xAA, `../logger/`).
