# Tooling feasibility (moved from re/FIRMWARE.md §21; design only)

Section references point into `../../re/FIRMWARE.md`. The logger part is superseded by `../logger/LOGGER_DESIGN.md`.


### 21.1 K-line / KWP2000 live-data logger over OBD2 — feasible
**What the ECU offers.** Everything a logger needs is in the application KWP table (§14): open the link, start a
session, poll `21 A2` / `21 A3` / `21 A4` / `21 A9` / `21 AA` (and the raw ADC LIDs 0x95/0x96 in the restricted
session), keep alive with `3E`. No security access is involved; no service that writes or actuates is needed.

**Link sequence (to verify with the first capture):**
```
5-baud init with address 0x7A (Renault enhanced; 0x33 = OBD functional)
  ECU → 55, D0, 8F        tester → 70 (~8F)        ECU → 85 (~7A)
then at 10400 Bd, every message:
  [0x80|len] [target] [F1] [service bytes…] [checksum = sum of all previous bytes mod 256]
  tester → 82 7A F1 10 C0 CS          (StartDiagnosticSession 0xC0; try 0xA0/0xB0/0x80 if refused)
  ECU    → 82 F1 7A 50 C0 CS
  tester → 82 7A F1 21 A2 CS          ECU → 94 F1 7A 61 A2 <18 bytes> CS
  tester → 81 7A F1 3E CS             (TesterPresent, within the 2 s idle timeout)
```
The target byte in the tester's header is not checked by the physical-mode parser (only the source 0xF1 and the
format/length), so 0x7A or the conventional 0x10 both work in principle; use 0x7A. Respect P3 (≥ ~55 ms between the
ECU's reply and the next request is safe; the ECU drops the link after 2 s idle). Expected rate: one 18-24-byte block
every ~60-80 ms at 10400 Bd, i.e. ~12-15 frames/s for one LID, or round-robin A2/A4/AA at ~4-5 Hz each — fine for
fuel/ignition/knock logging, not for per-cycle data.

**Hardware options.**
| Option | Fit | Notes |
| --- | --- | --- |
| **USB "VAG-KKL"/FTDI K-line cable** (FT232R + L9637/MC33290) driven by your own Python (pyserial at 10400 Bd, 5-baud init by bit-banging TxD via break/`ftdi` bit-bang) | **best** | full control of init, timing and raw bytes; same cable is the right base for any later flash work |
| ELM327 (genuine or good clone, USB or Bluetooth) | good for reading | `ATSP4` (ISO 14230 5-baud) or `ATSP5` (fast), `ATSH 82 7A F1` (header), `ATIIA 7A` (init address), `ATWM 82 7A F1 3E` (wake/keep-alive message), then send `10 C0`, `21 A2`. Cheap clones often mis-handle 5-baud init and custom init addresses — test before trusting |
| Arduino/ESP32 + L9637D/MC33660 K-line transceiver | DIY | full control, logs to SD; needs careful timing for the 5-baud init and inter-byte gaps |

Software sketch (Python): init → session → loop {request LID, read until checksum, validate, decode with §8.2 / §14.2
tables, timestamp, write CSV}; handle `7F 21 xx` by re-sending; re-init on timeout. Decode table (first version):
rpm = E445·256+E444; MAP kPa = round(E26F·92/256)+10; TPS % = E270/2.55; coolant/IAT °C = 0.625·x − 40; O2 V =
x·0.00977; speed km/h = E281; injector ms = (E533·256+E532)·0.004; advance °BTDC = 0.375·E0FB − 23; trims 128 = 0.

**Risk:** reading LIDs is side-effect free. Do not send 0x30/0x31/0x3B/0x3D/0x14/0x11 from a logger. If the ECU
does not answer `10 xx` on the car, capture what a Renault tool (CLIP/DDT) sends and copy its init (§18 item 8).

### 21.2 Generic OBD-II (Mode 01) — possible, to test
The handlers and PIDs are present (§14.3). If the ECU answers Mode 01 on ISO 14230-4 with any ELM327, a standard
app gives rpm/MAP/coolant/IAT/TPS/O2/advance/trims without custom code — but at lower resolution and only 1 PID per
request. Gate: cal 0x033C.0 = 0 (§14.3) — test first.

### 21.3 Reader (full flash backup)
- **Over K-line in the application: not possible.** There is no ReadMemoryByAddress, and the DDLI address windows
  are all 0xFF (locked).
- **Over K-line in the boot loader**: the boot table has RequestUpload (0x35) and parameter/memory handlers, but it
  is reached only after boot SecurityAccess, which is out of scope here. Use a commercial tool that supports EMS3132
  K-line read if a non-invasive read is wanted.
- **On the bench (recommended for the backup):** read the AM29F200 / MCU with a BDM/boot-strap-mode programmer
  (C167 bootstrap loader via ASC0 with the BSL pin pulled, as tools such as VVDI-Prog/KTAG/Galletto-class do for
  EMS3132). This gives a complete 256 KB image including the EEPROM-emulation area (immobilizer data). Keep that
  backup before anything else.

### 21.4 Flasher (writing) — design notes only
- Writing calibration only needs cal 0x7FF2 kept in 0xF0..0xFE; the firmware enforces no checksum. A program-area
  patch (0x12B954) likewise has no run-time check.
- Paths: (a) bench bootstrap programming of the whole image (simplest, recoverable, works even if the application
  is broken because the boot block is untouched); (b) K-line boot loader (needs boot SecurityAccess — out of scope —
  and the correct CRC-16/A001 in the checksum routine, §13.4).
- **Never** rewrite the boot block (0x0000-0x3FFF) or the EEPROM-emulation area (0x4000-0x7FFF, immobilizer data)
  unless restoring the car's own backup. Bench-test every patched image on a spare ECU (with crank/cam simulator or
  at least key-on checks: K-line answers, LID 0xA2 sane, no new DTCs) before it goes near the car. Wired USB cable
  only for writes; never Bluetooth.
