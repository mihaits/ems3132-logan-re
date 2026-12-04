# Subproject: ECU backup read (dumper) and flashing

**Goal.** Take a complete backup of the car's own ECU, and later write a modified image safely.

**Status.** Design notes only. Nothing built, nothing read from or written to any ECU.

| File | Contents |
| --- | --- |
| [FIRMWARE_s21_tooling.md](FIRMWARE_s21_tooling.md) | tooling feasibility moved from `re/FIRMWARE.md` §21: logger link (superseded by `../logger/`), generic OBD-II, reader and flasher paths |
| `../logger/LOGGER_DESIGN.md` §7 | the dumper/reflasher path at high level |

**Key facts from the RE** (`../../re/FIRMWARE.md` §2, §13):
- The application cannot be dumped over K-line: there is no ReadMemoryByAddress, and the dynamic-identifier address
  windows are all 0xFF (locked) in this calibration.
- The boot loader has upload/download/erase services, reached only after its SecurityAccess. That is documented at
  purpose/IO level only and stays that way: use a legitimate tool that supports the EMS3132, or the bench path.
- Bench path: C167 bootstrap loader over ASC0 (BSL pin) or a programmer — gives the full 256 KB including the
  EEPROM-emulation area. Works even if the application is broken; the boot block is never touched.
- No run-time checksum: only cal 0x7FF2 must stay in 0xF0..0xFE for the ECU to start the application. A flashing tool
  may check its own stamp (§13.4).

**Rules.** Wired connection only for any write (never Bluetooth). Full backup read first, verified twice, kept in
several places. Never write the boot block (0x0000–0x3FFF) or the EEPROM-emulation area (0x4000–0x7FFF) except to
restore the car's own backup. Bench-test every modified image on a spare ECU before the car.

**Next steps.**
1. Choose the read method (bench bootstrap vs. a supporting commercial tool); get a spare EMS3132 for the bench.
2. Read the car's ECU; compare its software ID with S110140011A. If it differs, the offsets in `re/` must be re-found
   on that image (`../../firmware/README.md`).
