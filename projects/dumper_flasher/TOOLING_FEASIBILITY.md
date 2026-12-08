# Tooling feasibility — E3 (design only)

> **The car is E2 code + calibration 8200483739, not E3** (`CAR_VS_E2.md`). The K-line read path was built and run on
> the car (`ddli_dump.py`, README "Car results"). For E2 the CRC layout is program stamp 0x110010 = 0x2FBA (range to
> 0x12FFFF, init 0x110070) and calibration descriptor cal 0x7FE0 (`re/e2/subsys/diag_comm_boot.md` §4); CCP/CAN2 does not
> exist in E2. The rest of this document is the original E3 study.

Target: the car's ECU, **E3 software S110140023A** (cal 8201010375). E2 differences are noted where they matter.
Sources: `../../re/e3/questions/q_kwp_app.md` (application services, memory windows, OBD),
`../../re/e3/subsys/diag_comm_boot.md` (boot loader, checksums, CCP, board variant B),
`../../re/e3/questions/q_os_rest.md` §1 (background CRC checker). The live-data logger is in `../logger/`
(LOGGER_DESIGN.md). Security access is described at purpose level only, by project rule.

### 1. Generic OBD-II — expected to work on E3

E3 answers Modes **01, 02, 03, 04, 06, 07, 09** on 5-baud address 0x33 (table 0x111D74; Mode 07 pending codes,
Mode 06 TIDs 0x81–0x84 and PIDs 0x30/0x31 are new against E2). The option bit cal 0x0139.0 = 0 (E2 cal 0x033C) only
stops the copy to the CAN queue; the K-line answer does not depend on it. Any ELM327 app on "ISO 14230-4 KWP
(5-baud)" should therefore read rpm/MAP/ECT/IAT/TPS/O2/advance/trims/load, stored and pending codes, VIN, CALID
"8200846794" and the CVN (= calibration CRC, 0x7E7B for the stock E3 image) — **[CAR] to confirm**
(`q_kwp_app.md` §11 item 1). Fast init is not accepted. Mode 04 clears codes and switches the MIL off — not for
casual use.

### 2. Reader (backup)

| Path | What it reads (E3) | Gate | Verdict |
| --- | --- | --- | --- |
| **Application, K-line, DDLI** (`2C E1 …` then `21 E1`) | memory windows of `diag_mem_range_check` 0x11FE40 — RAM: 0xE000–0xE5CF, 0xE62E–0xE77D, 0xE780–0xE793, 0xE7AC–0xE7BF, 0xE7C0–0xE7FF, 0xEF00–0xEFFF, 0xF686–0xFB79, 0xFD10–0xFDF7, 0xFDFA–0xFDFD; flash: 0x108000–0x10800D, **0x10805E–0x10BF7F** (cal 0x005E–0x3F7F; E2 only to 0x10ADFF), 0x110000–0x11000D, **0x1104F0–0x13FFFF** (program) | none: SID 0x2C and LID 0xE1 have access 0x0F (any session), no immobilizer gate | **works, partial.** Enough to prove the software and most of the calibration is S110140023A by comparing with the E3 image, without opening the ECU. Up to 12 {address, length} items per definition; LID 0xE1 may answer multi-frame. Not covered: boot block, EEPROM emulation 0x4000–0x7FFF, cal 0x3F80–0x7FFF (incl. the CRC descriptor cal 0x77F0 and cal 0x7FF2), program header 0x11000E–0x1104EF (incl. the program CRC stamp 0x110010) |
| Application, K-line, ReadMemoryByAddress (0x23) | — | not in the service table | not available |
| Application, K-line, WriteMemoryByAddress (0x3D) | writes 1–6 bytes into the **RAM** windows only | access 0x4C: session + immobilizer gate | not a flash path; never needed for a backup |
| **Boot loader, K-line** (SID 0x35, after boot SecurityAccess) | ≤ 48 B per request from cal 0x8000–0xFFEF, 0xFFF0–0xFFF7, program 0x10000–0x3FFFF; **boot block not readable**, EEPROM emulation 0x4000–0x7FFF not in the read range (use the RAM-loader row below for those) | boot SecurityAccess **level 1** (`27 81/82`, grant FD0A.1; key algorithm proven on the car) | **works:** `l1_read.py`, run on the car 2026-12-07 (~350 B/s; request/answer format in README "level-1 boot read") |
| **Boot loader, K-line, RAM loader** (`3D` download to RAM 0xE000–0xE1FF + `31 FA` run, `'MT'`+CRC-16/A001 guard) | **everything** — a ≤512-byte C167 routine reads any address incl. the boot block 0x0000–0x3FFF and EEPROM-emulation 0x4000–0x7FFF, streams it out ASC0; defeats the SID 0x35 range wall | **level-2** SecurityAccess (`27 FD` seed, `27 FE` key, grant FD0A.8); key algo `kwp_key_algo` 0x1714 in `../security_verifier/ems3132_keygen_lvl2.py`, proven on the car | **works: the full K-line dump path (no ECU opening).** `l2_dump.py` read all 256 KB of the car on 2026-12-08 (~1 KB/s, 188-byte payload `l2_payload.py`). Staged procedure and results: `LEVEL2_VALIDATION.md` |
| **CCP over CAN2** (E3 only; `diag_comm_boot.md` §6) | UPLOAD/SHORT_UP from the read table 0x11126A (RAM, calibration, program) | the table's privilege bytes: only 0x10FF24–0x10FF47 is free; RAM, calibration and program need an unlocked CCP resource (GET_SEED/UNLOCK, purpose level only). Variant A offers DAQ only; variant B CAL + DAQ | only if the CAN2 pins are wired and the board is variant B; not a backup path for a production unit |
| **Bench** (C167 bootstrap loader over ASC0 with the BSL strap, or a flash programmer) | complete 256 KB including the boot block and the EEPROM-emulation area (immobilizer data, adaptives, NV counters) | physical access | **the only full backup.** Do this first, verify twice, keep copies |

The E2 notes said the DDLI windows were "all 0xFF, locked": wrong for both images (`q_kwp_app.md`, corrections).
A DDLI-based identity dump would be a separate script (the logger's whitelist deliberately excludes SID 0x2C); it
only writes the ECU's own DDLI definition RAM (0xE308.., count 0xE0B1).

### 3. Flasher (writing) — design notes only

- **Start gate:** the boot block starts the application only if **cal 0x7FF2 ∈ 0xF0..0xFE** (E3 = 0xF0); no CRC is
  checked before start. cal 0x7FF2 is cleared before a calibration erase and set to 0xF0 only by the boot loader's
  programming-record write after a verified download (`diag_comm_boot.md` §1.1). (high)
- **Checksums E3 (high, both stamps recomputed from the image and matching):** the boot background checker
  `cks_bg_verify_step` 0x2810 runs every key-on in the application idle loop and in the boot loop, three CRC-16/A001
  checks (reference loop in `diag_comm_boot.md` §4.2):

  | Region | Range | Stamp | Init | Fault id |
  | --- | --- | --- | --- | --- |
  | boot | 0x0000–0x36BD | 0x3EF4 = 0x3229 | 0x3041 | 0x38 |
  | program | 0x110210–0x11FFFF, 0x120000–0x12FFFB, 0x130000–0x13FFFF | 0x110010 = **0xBDFB** | 0x3334 | 0x37 |
  | calibration | 0x10805E–**0x10F7DF** | descriptor **cal 0x77F0** = {0x7E7B, 1, 0x10805E, 0x10F7DF} | 0x3334 | 0x36 |

  (E2: boot stamp 0x3EF4 = 0x2716 over 0x0000–0x36BD, init 0x3041; program stamp 0x2FBA with range 2 to 0x12FFFF;
  calibration descriptor cal 0x7FE0 to 0x10FFCF. `re/e2/FIRMWARE.md` §13.4.) A stale stamp
  does not block start-up and does not light the MIL (faults 0x36/0x37 go to the Renault-side fault words only; no
  OBD code), but sets FD6C.5, fails the boot routine `31 82` ("program/calibration bad") and is what a flashing tool
  or the CVN would reveal. Analysis: `../nitrous/PATCH_RETARD.md` §4. **Recompute both stamps for every modified
  image.** cal 0x77E0–0x7FFF (incl. 0x7FF0/0x7FF2) is outside the E3 calibration CRC.
- **Boot loader services** (boot table 0x36A, unchanged E2 → E3 except the RAM window): `31 81` erase (post-response
  job 0x1368: **always calibration 0x8000–0xFFFF and the EEPROM-emulation sectors 0x4000–0x7FFF**, program
  0x10000–0x3FFFF on request; the boot sector never), `34 81/82` write ≤ 48 B to flash (CRC-16/CCITT-checked frames),
  `34 83` programming record (sets cal 0x7FF2 = 0xF0), `31 82` flash CRC check, `3D` RAM download to
  **0xE000–0xE5CE** (E2 0xE1FF) and `31 FA` run it (header 'MT' + CRC-16/A001). Consequence: a K-line reflash through
  the boot loader **erases the EEPROM-emulation area** (immobilizer data, adaptives). Traced 2026-12-08
  (`re/e2/FIRMWARE.md` §11): on the next key-on the ECU sees both banks blank, sets the virgin flags, clears the
  adaptations and starts from defaults. The immobilizer learns the code the UCH sends, with no special payload and no
  warning lamp. So the flash itself needs no EEPROM restore. That first key-on only learns: the engine does not run. The code is
  saved when the ECU shuts down after key-off. **After a flash: key on a few seconds, key off until the main relay
  drops, key on and start.** A backup is still the safe course: it keeps adaptations, fault history and counters,
  and it is the way back if the relearn does not happen on the car.
- **Security access:** `27 81`/`27 FD` (request seed) in the application hands the ECU over to the boot loop and
  returns a 4-byte seed; `27 82`/`27 FE` sends a key; success unlocks erase/write/read (level 0x82) or ID strings +
  RAM download (level 0xFE). A wrong key programs cal 0x7FF0 = 0x00 (persistent record) and starts a ≈ 10 s delay.
  Both key algorithms are implemented and proven on the car (`../security_verifier/`, 2026-12-07/08); the per-unit
  seed constant is read without a key from `21 F1`, and the key tools refuse to send a key if it does not match.
- **Paths:** (0) our own K-line path: level 1 for erase/write/record, level 2 + RAM loader for reading everything
  (backup done, `l2_dump.py`); calibration writer `flash_write.py` built (level 2 + `l2_cal_erase.py`: erases the calibration sector only, so the EEPROM area survives; emulator self-test passes, not yet run on the car); (a) bench bootstrap programming of the whole image — simplest, recoverable, works even with a broken
  application because the boot block is untouched; (b) a commercial K-line tool with EMS3132 support (it handles
  security access, the EEPROM area and normally the checksums — confirm which stamps it fixes); (c) variant-B boards
  only: calibration changes in the CS2 calibration RAM over CCP (CAL resource), no flash write, calibration-CRC fault
  suppressed (`diag_comm_boot.md` §7) — not expected on a production ECU.
- **Reachability (E2, `re/e2/FIRMWARE.md` §13.3, high):** a running ECU reaches the boot loader only through the
  application: its init sets up ASC0 via the boot routine, scheduler task 11 polls the boot's K-line state machine,
  and an accepted `27` seed request calls `boot_main_loop()`. No listening window at power-on, no fallback after
  failed starts. Hence the flasher's guard rules:
  1. **Never patch** start-up up to the scheduler loop (`init_main` 0x118576 and what it calls), task 11 and the
     K-line call path (0x11BC96, 0x13DC1E, the 0x110472 call-backs), or the seed gates 0x124220 / 0x12423C. The
     builders refuse images whose changed bytes fall in these functions (planned patches: calibration plus 4 bytes
     at 0x13BA1C in `vss_pulse_monitor`, well clear).
  2. **Write order:** erase → write all → `31 82` CRC check → read back with `35 80` and compare → only then `34 83`
     (sets cal 0x7FF2). Any failure before `34 83` leaves the ECU in the boot loop, reflashable over the K-line.
     This is Renault's own order: the DDT2000 reprogramming manual (EcuReprogrammation 1.0, June 2008, in the
     DDT2000 3.0 installer) lists the steps unlocking → erase → download → writing check → log-zone writing. Its
     "log zone" is the programming record: the tool fills in a download site and a 4-digit reserve field (the
     operator enters e.g. year / month / week), consistent with the record layout in `re/e2/FIRMWARE.md` §14.6
     (site bytes 29–38). (high for the order; med for the field mapping)
  3. **Reachability check after every write**, on the next key-on: 5-baud init answers, `21 80` matches, and a
     `27 FD` seed request is answered (no key sent). The job is not done until this passes.
  4. First write: the car's own stock image (byte-identical to the backup), then the patched image.
- **Never** rewrite the boot block (0x0000–0x3FFF) or the EEPROM-emulation area (0x4000–0x7FFF) unless restoring the
  car's own backup. The stock image may be written to the car directly with an emulator-validated tool (owner
  decision 2026-12-08). Bench-test every patched image on a spare ECU (with crank/cam simulator or at least key-on checks:
  K-line answers, LID 0x80 / 0xA2 sane, no new DTCs, LID 0xA0 byte 7 bit 5 and LID 0x92 self-test bits clear a minute
  after key-on) before it goes near the car. Wired USB cable only for writes; never Bluetooth.

### 4. Board variant B and CCP (E3, `diag_comm_boot.md` §6–7)

`boot_reset_entry` reads the RP0H strap (bits 1–2). Variant B: extra RAM 0xC000–0xD7FE, calibration window
0x108000–0x10FFFF mapped to CS2 RAM, FD56.2 set, calibration-CRC fault 0x36 forced "passed", CCP offers CAL + DAQ.
Variant A (expected on a production car): CCP offers DAQ only. CCP 2.1 slave on CAN2 (0xEE00, 500 kbit/s med),
CRO receive ID 0x7E8, DTO transmit 0x7EA–0x7ED (med), station address 0x0001; no flash programming commands.
Whether the CAN2 pins reach the connector is unknown **[CAR]**; check the board strap from the bench backup / PCB.
