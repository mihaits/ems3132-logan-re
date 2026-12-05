# Subproject: wet nitrous build and ignition-retard patch

**Goal.** Owner's wet-nitrous build on the K7M, with an ECU change that pulls a fixed amount of spark advance while
the nitrous is armed.

**Target.** The car's ECU runs **E3 software S110140023A** (cal 8201010375). All addresses here are E3; E2
(S110140011A) values are kept as a reference column in [PATCH_RETARD.md](PATCH_RETARD.md).

**Status.** Planning and patch design only. No patch assembled into an image, nothing flashed.

| File | Contents |
| --- | --- |
| [BUILD_PLAN.md](BUILD_PLAN.md) | the owner's build plan (hardware, shot sizing, BOM, phases, risks), updated with the E3 RE results |
| [PATCH_RETARD.md](PATCH_RETARD.md) | the E3 retard patch: patch point 0x12B55E–0x12B573, two sketches (digital arm bit / pin-18 voltage), arming options, checksum consequences, knock interaction |
| [FIRMWARE_NOTES.md](FIRMWARE_NOTES.md) | what the E3 firmware means for the plan: patch point, arming input options, fuel levers, knock, checksums |

**Relies on.** `../../re/e3/port/findings_f.md` §1 (E3 patch point); `../../re/e3/subsys/ignition.md` §2.3 (final
per-cylinder advance 0x12B4BE), §2.5 (knock control, new knock adaptation), §4 (patch analysis);
`../../re/e3/subsys/diag_comm_boot.md` §1.1, §4 and `../../re/e3/questions/q_os_rest.md` §1 (start gate, background
CRC checker, faults 0x36/0x37/0x38); `../../re/e3/questions/q_io.md` §2, §4 and `../../re/e3/subsys/sensors_idle_ac.md`
§2 (pin 18 / ch10, P2.7, spare ADC channels); `../../re/e3/tables/TABLES.md` (maps 0x0199, 0x066C, 0x14EC). E2
originals: `../../re/e2/subsys/ignition.md`.

**Open decisions / needs the car.**
- Arming input: pin 18 (A/C pressure, read by the patch itself) or P2.7 / spare ADC ch14/ch15 (connector pin unknown —
  continuity check). P2.4 is no longer a candidate in E3.
- Retard amount N × 0.375° in cal 0x0B1C (E3 has more base advance at high load than E2).
- Spark zero point ±1° (timing light) before relying on logged advance.
- Board variant A/B of the car's ECU (B suppresses the calibration-CRC fault and offers CCP calibration over CAN2).
- Whether the quarantined immobilizer code reacts to FD6C.5 (only relevant if the CRC stamps are not recomputed).

**Next steps.**
1. Car's own ECU backup (`../dumper_flasher/`), confirm its software is S110140023A (logger `--probe` first).
2. Pick the arming input; assemble the patch, recompute the program and calibration CRC stamps, verify the bytes
   against the disassembly (`python -I re/tools/q.py fn 12b4be asm`).
3. Bench-test on a spare ECU; verify the retard with the logger (`adv` = E114 in identifiers 0xA4/0xAA, `../logger/`)
   and that no self-test fault appears (LID 0xA0 / 0x92).
