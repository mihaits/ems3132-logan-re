# Subproject: ECU backup read (dumper) and flashing

**Goal.** Take a complete backup of the car's own ECU, and later write a modified image safely.

**Target.** The car's ECU: **E3 software S110140023A** (cal 8201010375). E2 (S110140011A) differences are noted in
[TOOLING_FEASIBILITY.md](TOOLING_FEASIBILITY.md).

**Status.** Design notes only. Nothing built, nothing read from or written to any ECU.

| File | Contents |
| --- | --- |
| [TOOLING_FEASIBILITY.md](TOOLING_FEASIBILITY.md) | generic OBD-II, reader paths (DDLI windows, boot loader, CCP, bench), flasher paths, E3 checksums, board variant B |
| `../logger/LOGGER_DESIGN.md` §7 | pointer back here from the logger |

**Key facts from the E3 RE** (`../../re/e3/questions/q_kwp_app.md` §3, §5; `../../re/e3/subsys/diag_comm_boot.md`
§1, §3, §4, §6, §7):
- **Partial read over K-line without security access is possible:** no ReadMemoryByAddress, but the DDLI memory
  windows are real (E2 notes said "locked": wrong) — RAM windows, calibration 0x10805E–0x10BF7F and program
  0x1104F0–0x13FFFF through `2C E1` + `21 E1`. Good for proving the software identity; not a full backup (no boot
  block, no EEPROM emulation, no calibration tail, no program header).
- WriteMemoryByAddress (0x3D) exists in the application but only for RAM windows and behind the immobilizer gate.
- The boot loader has erase/write/read/RAM-download services, reached only after its SecurityAccess (purpose level
  only, and it stays that way). Its erase always includes the EEPROM-emulation sectors.
- **Checksums in E3:** start gate cal 0x7FF2 ∈ 0xF0..0xFE only; a background CRC-16/A001 check of boot, program
  (stamp 0x110010 = 0xBDFB) and calibration (descriptor cal 0x77F0, CRC 0x7E7B over 0x10805E–0x10F7DF) runs every
  key-on and sets self-test faults 0x38/0x37/0x36 on a mismatch — no MIL, no OBD code. Recompute the stamps for any
  modified image.
- CCP 2.1 on CAN2 (new in E3): DAQ only on a production board (variant A); CAL (calibration RAM) on variant B.
- Bench path: C167 bootstrap loader over ASC0 (BSL strap) or a programmer — the only complete 256 KB backup,
  including the EEPROM-emulation area. Works even if the application is broken; the boot block is never touched.

**Rules.** Wired connection only for any write (never Bluetooth). Full backup read first, verified twice, kept in
several places. Never write the boot block (0x0000–0x3FFF) or the EEPROM-emulation area (0x4000–0x7FFF) except to
restore the car's own backup. Bench-test every modified image on a spare ECU before the car.

**Needs the car.** Generic OBD (address 0x33) answers; LID 0x80 / DDLI identity against the E3 image; board variant
(RP0H strap) and whether CAN2 is wired.

**Next steps.**
1. Confirm the software non-invasively: logger `--probe` (LID 0x80, LID 0xAA length), then optionally a reviewed
   DDLI identity-dump script compared with `firmware/extracted/logan16_S110140023A_E3_full.bin`.
2. Choose the full-read method (bench bootstrap vs. a supporting commercial tool); get a spare EMS3132 for the bench.
3. Read the car's ECU; if it is not S110140023A, re-find the offsets on that image (`../../firmware/README.md`).
