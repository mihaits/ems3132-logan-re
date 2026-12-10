# Subproject: wet nitrous build and ignition-retard patch

**Goal.** Owner's wet-nitrous build on the K7M, with an ECU change that pulls a fixed amount of spark advance while
the nitrous is armed.

**Target.** The car's ECU: **E2 program code S110140011A byte for byte, with its own calibration 8200483739**
(K-line dump 2026-12-06, `../dumper_flasher/CAR_VS_E2.md`). All addresses here are E2 (`../../re/e2/`). Calibration
values are the car's, read from `../dumper_flasher/dumps/car_8200483739.bin` (read window cal 0x005E-0x2DFF,
program 0x1104F0-0x13FFFF); values outside that window are marked "not read". The earlier E3 (S110140023A) design
does not apply to the car; its addresses are kept only in the mapping table of [PATCH_RETARD.md](PATCH_RETARD.md) §7.

**Status.** Patch design and a build script. The script builds and checks an image file. Since 2026-12-07 its default
input is the car's level-1 boot read (`../dumper_flasher/dumps/car_8200483739_l1full.bin`: calibration and program
complete, both stamps verify). Its outputs are stamp-consistent, for the calibration and program regions only: the boot
block and EEPROM emulation are blank in that read, so never write the whole file (the script prints a `write:` line and
sets `write_regions` in the JSON). Nothing is assembled into the car's ECU, nothing is flashed, nothing is bench-tested.
Run on the level-1 read with the defaults (pin 18, 4.10 V, 6.0°): 4 runs, 27 bytes, stamps 0xF67C / 0x8F93.

| File | Contents |
| --- | --- |
| [BUILD_PLAN.md](BUILD_PLAN.md) | the owner's build plan (hardware, shot sizing, BOM, phases, risks), updated for the car's E2 code + calibration |
| [PATCH_RETARD.md](PATCH_RETARD.md) | the retard patch: patch point 0x12B954-0x12B969, two variants (digital arm bit / pin-18 voltage), arming options, checksums, knock, retard sizing from the car's spark map, E3→E2 mapping |
| [FIRMWARE_NOTES.md](FIRMWARE_NOTES.md) | what the car's firmware means for the plan, short form |
| [build_nitrous.py](build_nitrous.py) | applies the patch to a 256 KB image of the car, checks every changed byte against the car dump, recomputes both CRC stamps, writes a JSON patch list |

```bash
# from the car's level-1 read (default --in; both stamps verify): pin-18 arm at 4.10 V, 6.0 deg
python3 -I projects/nitrous/build_nitrous.py --out <image> --arm pin18 --retard 6.0
# old stand-in (output gets _NOT_FLASHABLE)
python3 -I projects/nitrous/build_nitrous.py --in ../dumper_flasher/dumps/car_8200483739_reconstructed.bin --reconstructed --out <dir>/nitrous.bin
```

**Relies on.** `../../re/e2/subsys/ignition.md` §1 (spark unit), §2.1 (base map, FD26.6), §2.3 (final per-cylinder
advance 0x12B8B4), §2.5 (knock control); `../../re/e2/subsys/sensors_idle_ac.md` §1.1, §1.3 (ADC slots: ch n at
0xF998 − 2n), §2.2-§2.6 (pin 18), §4.3 (P2 debounce); `../../re/e2/questions/q_io.md` §4 (P2 pins);
`../../re/e2/ERRATA.md` (CRC checker, faults 0x36-0x38, P2.7, MIL driver); `../../re/e3/subsys/diag_comm_boot.md`
§4.2 (CRC checker, with the E2 column); `../../re/e2/questions/q_kwp_app.md` (LID 0xA0, 0x92);
`../dumper_flasher/CAR_VS_E2.md` (car calibration vs E2); `../logger/LOGGER_DESIGN.md` (E2 LID columns).

**Open decisions / needs the car.**
- A complete read of the car's ECU (boot, cal 0x2E00-0x7FFF incl. the CRC descriptor cal 0x7FE0, program header
  0x11000E-0x1104EF). The build script refuses to make a flashable image without it.
- Arming input: pin 18 (A/C pressure, read by the patch itself) or P2.7 / spare ADC ch14/ch15 (connector pin
  unknown: continuity check). In the car's E2 code P2.4 has no reader either, but its pin mode is unknown (low).
- Retard N × 0.375° in cal 0x0D1F; starting values re-derived from the car's own map in PATCH_RETARD.md §5
  (the car's WOT map is 0..7.1° more advanced than E2's in the 3000-5500 rpm window).
- What drives FD26.6 (ADC ch12, enabled in the car by cal 0x0338 bit 2 = 1): while it is set the base map is
  cal 0x0504, not 0x039C (PATCH_RETARD.md §5). Check on the car with the logger before sizing N.
- Spark zero point ±1° (timing light) before relying on logged advance.

**Next steps.**
1. Full read of the car's ECU (`../dumper_flasher/`), kept in several places.
2. Pick the arming input; build with `build_nitrous.py` from that read; disassemble the result
   (`python3 -I re/tools/q.py --ver e2 fn 12b8b4 asm` against an export of the patched image, or a C166
   disassembler) and compare with the listing the script prints.
3. Needs a program-sector flasher (the patch changes program code; `../dumper_flasher/flash_write.py` writes the
   calibration only). Then flash (no bench test, owner decision 2026-12-10); verify the retard with the logger (`adv` = E0FB,
   LID 0xA4 byte 15, `--ver e2`, `../logger/`) and that no self-test fault appears (LID 0xA0 byte 6 = FD70,
   LID 0x92 bytes 14/15 = FDE2/FD98).
