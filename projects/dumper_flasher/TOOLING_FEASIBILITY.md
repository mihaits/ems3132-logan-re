# Tooling feasibility (design only)

Section references (§x) point into `../../re/FIRMWARE.md`. The live-data logger is in
`../logger/` (LOGGER_DESIGN.md).

### 1. Generic OBD-II (Mode 01) — possible, to test
The handlers and PIDs are present (§14.3). If the ECU answers Mode 01 on ISO 14230-4 with any ELM327, a standard
app gives rpm/MAP/coolant/IAT/TPS/O2/advance/trims without custom code — but at lower resolution and only 1 PID per
request. Gate: cal 0x033C.0 = 0 (§14.3) — test first.

### 2. Reader (full flash backup)
- **Over K-line in the application: not possible.** There is no ReadMemoryByAddress, and the DDLI address windows
  are all 0xFF (locked).
- **Over K-line in the boot loader**: the boot table has RequestUpload (0x35) and parameter/memory handlers, but it
  is reached only after boot SecurityAccess, which is out of scope here. Use a commercial tool that supports EMS3132
  K-line read if a non-invasive read is wanted.
- **On the bench (recommended for the backup):** read the AM29F200 / MCU with a BDM/boot-strap-mode programmer
  (C167 bootstrap loader via ASC0 with the BSL pin pulled, as tools such as VVDI-Prog/KTAG/Galletto-class do for
  EMS3132). This gives a complete 256 KB image including the EEPROM-emulation area (immobilizer data). Keep that
  backup before anything else.

### 3. Flasher (writing) — design notes only
- Writing calibration only needs cal 0x7FF2 kept in 0xF0..0xFE; the firmware enforces no checksum. A program-area
  patch (0x12B954) likewise has no run-time check.
- Paths: (a) bench bootstrap programming of the whole image (simplest, recoverable, works even if the application
  is broken because the boot block is untouched); (b) K-line boot loader (needs boot SecurityAccess — out of scope —
  and the correct CRC-16/A001 in the checksum routine, §13.4).
- **Never** rewrite the boot block (0x0000-0x3FFF) or the EEPROM-emulation area (0x4000-0x7FFF, immobilizer data)
  unless restoring the car's own backup. Bench-test every patched image on a spare ECU (with crank/cam simulator or
  at least key-on checks: K-line answers, LID 0xA2 sane, no new DTCs) before it goes near the car. Wired USB cable
  only for writes; never Bluetooth.
