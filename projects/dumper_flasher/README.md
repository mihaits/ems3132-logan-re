# Subproject: ECU backup read (dumper) and flashing

**Goal.** Take a complete backup of the car's own ECU, and later write a modified image safely.

**Target.** The car's ECU: **E2 program code S110140011A with calibration 8200483739** (dumped and compared 2026-12-06,
[CAR_VS_E2.md](CAR_VS_E2.md)). The sections below were written for the E3 image; E2 differences are noted in
[TOOLING_FEASIBILITY.md](TOOLING_FEASIBILITY.md).

**Status.** Three readers built and run on the car (read-only): `ddli_dump.py` (2026-12-06, no security access, 79 % of
the image), `l1_read.py` (2026-12-07, level-1 boot read: the calibration tail and the program header) and **`l2_dump.py`
(2026-12-08, level 2 + RAM loader: the complete 256 KB, boot block and EEPROM area included)**. A full,
CRC-consistent backup of the car's ECU exists (git-ignored).
**Flasher:** `flash_write.py` (keeps the EEPROM area) passes its self-test in the boot-code emulator and has flashed
the car's own stock calibration once (2026-12-10, results below, old session with a record). **Default session since
2026-12-10 ("minimal"):** no programming record (cal 0x7FF2 is set by the `l2_flash_ops` RAM routine after the boot's
CRC check passes, the same steps `34 83` runs), and only the program sectors whose content changes are erased and
written (the chip's patch sites are read first). Patched images keep the program CRC stamp (a CRC fill word in the
patched sector), so the two-step WOT image erases the calibration and sector 0x30000 only: 1503 blocks, ~7 min with
read-back, instead of 3756 blocks / ~16 min. Emulator-tested, not yet run on the car. `--record` runs the old session.
Every completed write is appended to `dumps/flash_history.jsonl` (what is on the car now). The app
`../tuner/` drives all of this from one page.

| File | Contents |
| --- | --- |
| [TOOLING_FEASIBILITY.md](TOOLING_FEASIBILITY.md) | generic OBD-II, reader paths (DDLI windows, boot loader, CCP, bench), flasher paths, E3 checksums, board variant B |
| `../logger/LOGGER_DESIGN.md` §7 | pointer back here from the logger |
| [ddli_dump.py](ddli_dump.py) + [gui/index.html](gui/index.html) | DDLI/RDLI-0xE1 partial reader over the raw KKL cable: resumable, checksum + echo checked, LID 0x80 cross-check, random re-read, NV-adaptives snapshot, live stats page (`--http 8771`). Read-only |
| [l2_dump.py](l2_dump.py) | **full 256 KB backup** (boot block and EEPROM area included): seed-constant check via `21 F1`, level-2 key `27 FD`/`27 FE` sent **once**, RAM loader (`3D` ×4 + `31 FA 00`), then raw block reads with per-block sums and re-reads; checks all three CRC stamps and cal + program against the level-1 dump. `--selftest` = emulated boot handlers. Read-only |
| [l2_payload.py](l2_payload.py) + [l2_payload_ghidra.s](l2_payload_ghidra.s) | the 188-byte RAM payload (interactive flash reader at 0xE014) and its 'MT'/CRC header; `--selftest` runs unlock + download + payload in `../security_verifier/emu_boot.py`; the `.s` file is Ghidra's decode of the bytes (`--ghidra-fixture` regenerates it) |
| [nvm_decode.py](nvm_decode.py) | offline: decodes the non-immobilizer NVM fields of a full read (run time, resets, freeze frame, catalyst-monitor result, knock/lambda adaptives, crank-phase counters); never reads the immobilizer cells or prints raw EEPROM bytes. Car results: `CAR_VS_E2.md` |
| [flash_write.py](flash_write.py) | **flasher that keeps the EEPROM area** (history, adaptations, immobilizer pairing). Default (minimal) session: seed-constant check, level-2 key once, `l2_flash_ops` op 00 (level-1 grant), `35 80` of the `PROGRAM_SITES` on the chip (the chip's program = the reference read with those bytes, accepted only when its CRC equals the chip's stamp; otherwise every program sector is rewritten), op 01/03/05/09.. (erase calibration + the changed program sectors), `34 81`/`34 82` writes of every non-blank block of the erased sectors, `31 82` boot CRC check, `35 80` read-back, op 10 (cal 0x7FF2 = F0, no record), history line. Image rules: boot block = the reference read outside the record slots, EEPROM area may differ (a later backup; never written), stamps recompute, program = the reference read outside `PROGRAM_SITES` (program stamp, CRC fill words 0x1FFFA/0x3FFFA, two-step trigger, two-step spark-cut blocks). `--record`: the old session below. `--program`: the `l2_prog_erase` payload (calibration, then program 0x10000-0x3FFFF), `34 82` writes and read-back of the program too; program bytes may differ only inside `PROGRAM_SITES` (program stamp, two-step trigger, two-step spark-cut blocks); ~16 min on the car. `--dry-run` = image checks only; `--emulate` = the whole session for `--image` in the boot-code emulator; `--stage check` = reachability after the write; `--selftest [--fast]` = the whole session through the boot's own dispatcher, erase job pieces, CRC checker and record handler in `../security_verifier/emu_boot.py` with an AM29F200 model |
| [l2_flash_ops.py](l2_flash_ops.py) + [l2_flash_ops_ghidra.s](l2_flash_ops_ghidra.s) | the 503-byte RAM routine of the minimal session, code at 0xE138, one op byte (covered by the 'MT' CRC): 00 grant FD0A.1; bit 0 erase calibration (`boot_flash_erase_group(0)`, cal 0x7FF2 invalid first); bits 1-3 then erase program sector 0x10000/0x20000/0x30000 each as `boot_flash_region_erase` 0x2D1A does (unlock 65 AC, `calls 0x27FC`, FD06.1), FD0A.3; bit 4 mark: only with FD0A.5 (31 82 passed), cal 0x7FF2 := F0 through `boot_flash_write_byte` 0x0732, FD0A.5 and the write key cleared (the steps of `boot_mark_programmed` 0x07BC, without the record). Status in FCB0 (31 81 01): 2 done, 4 calibration failed or mark refused, 8 program failed |
| [program_sites.py](program_sites.py) | the reviewed program patch sites (`PROGRAM_SITES`), data kept out of the flasher code: adding a site needs `--dry-run` and `--emulate` for the image, not a new self-test (owner decision 2026-12-20, CLAUDE.md) |
| [image_tools.py](image_tools.py) | shared image helpers: sectors, changed program sectors, calibration stamp, `keep_program_stamp` (solves the 2-byte CRC fill word of a patched sector so the program stamp keeps its value) |
| [l2_cal_erase.py](l2_cal_erase.py) + [l2_cal_erase_ghidra.s](l2_cal_erase_ghidra.s) | the 384-byte RAM payload: the boot erase job's own steps for the calibration sector only, code at 0xE140 (the flash primitives wipe 0xE000-0xE137), returns to the boot loop; the `.s` file is Ghidra's decode the self-test runs |
| [l2_prog_erase_ghidra.s](l2_prog_erase_ghidra.s) | `l2_cal_erase.py --program`: the 418-byte program variant, the boot erase job without its EEPROM step (group 0, then group 2 = program 0x10000-0x3FFFF, FD0A.3, status 8 on a program failure); Ghidra's decode the self-test runs |
| [l1_read.py](l1_read.py) | level-1 boot-loader reader: watches for the ignition-on seed window, sends the car-proven level-1 key **once**, checks a block already in the DDLI dump, then reads with `35 80` (≤ 48 B, ~CRC-16/X.25 per frame). `--missing` = only what the DDLI dump lacks; `--selftest` = simulated ECU. Read-only |

**Key facts from the E3 RE** (the DDLI windows, service formats and boot loader are the same in E2; addresses, CRC
layout and the E3-only CCP/CAN2 differ — the E2 values are in the car results below and `re/e2/`) (`../../re/e3/questions/q_kwp_app.md` §3, §5; `../../re/e3/subsys/diag_comm_boot.md`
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
restore the car's own backup. Images go straight to the car, no bench test (owner decisions 2026-12-08 for the
stock image, 2026-12-10 for patched images), when built from the full read and `--selftest`, `--dry-run` and
`--emulate` (the whole session for that image in the boot-code emulator) pass; the stock image is the way back.

**Needs the car.** Generic OBD (address 0x33) answers; LID 0x80 / DDLI identity against the E3 image; board variant
(RP0H strap) and whether CAN2 is wired.

## Car results (2026-12-05, KW901 ELM327 v1.5 clone over Bluetooth)

The car is **not E3**: hardware **8200326380**, software **8200483739** (LID 0x80; web listings pair the two numbers
as "Dacia Logan 1.6 8V Siemens EMS3132"). E2-family (LID 0xAA 12 bytes, programming record = E2's). Use the E2 RE.

| Finding | Detail |
| --- | --- |
| DDLI windows | as E2: cal **0x10805E-0x10ADFF**, program **0x1104F0-0x13FFFF**, headers 0x108000+0E / 0x110000+0E (0x10AE00 and 0x10BF7E refused, 0x13FFFE accepted) |
| Define format | `2C E1 03 <pos> <size 1-2> <addr24>`, 1-4 items per request; **a request with fewer than 4 items closes the definition** (E2 0x122FA8 sets FD16.8) |
| Read format | **`21 E1 04`** (3-byte request) reads the list; it also starts periodic repeats (boot_mode_bits.7) that left the bus `BUS BUSY`; `21 E1 05` stops. Handle this before any longer run |
| ELM limit | 8 data bytes per request (and only without the ` 1` count suffix) → one 2-byte item per definition: clear + define + read per word, **≈2.3 B/s** → cal ≈ 85 min, program ≈ 24 h. Not practical |
| First word | 0x108000 = `46 30` ("F0") = E2 image |
| Fix | a raw K-line cable (VAG KKL 409.1, FTDI/CH340): 4-item requests → 24 bytes per read, est. 20× faster; `ddli_dump.py --items4` (untested) |
| Stock file online | automoto-firmware.com "Dacia Logan 1,6L 8V Siemens 8200483739 ORIGINAL" (id 97045, 6.26 KB: probably the calibration only); not downloaded |

## Car results with the raw KKL cable (2026-12-06, VAG KKL 409.1, FTDI FT232R clone)

| Finding | Detail |
| --- | --- |
| 4-item defines | accepted: 12 items → 24 bytes per `21 E1 04` |
| Periodic stream | `21 E1 04` makes the ECU resend the block every ~48 ms (30-byte frame, ~17 ms gap) until `21 E1 05`. The stop is sent in the gap right after the reply (FTDI low-latency mode, 1 ms, no root). `KLineKwp.stop_periodic()` also clears a left-over stream before an init (tested) |
| P3 | the ECU takes requests with **no gap** (0/40 failures at 0 ms); `21 A2` round trip 96 → 36 ms. Dumper default 2 ms |
| Speed | **~97-105 B/s** = wire speed for this pattern (~170 bytes on the line per 24 read). Calibration 11.7 KB ≈ 2 min, program 191 KB ≈ 31 min |
| Test read | headers, program sample (1 word/KB), full calibration: 0 errors; 49 random blocks re-read, 0 mismatches; cal ID field = live LID 0x80 (bytes 0-21 except the 5 boot-overwritten ones); NV snapshot 0xE7E0/E1 = `43 94` = the live `lam_adapt_add`/`mul` |
| vs E2 | program sample 93.6 % identical to E2 (E3: 4 %); calibration 94.4 % (650 of 11 682 bytes differ) |

**Full dump (2026-12-06):** every readable window complete (207 054 bytes = 79 % of the 256 KB), re-read check 258 blocks
/ 0 mismatches, cal ID field = live LID 0x80. Two stream-stop misses early on were caused by the stats thread holding the
GIL (fixed: cached pages, 8 ms per update). **Result: program 100 % identical to E2, calibration 94.4 %** → see
[CAR_VS_E2.md](CAR_VS_E2.md). Dump files in `dumps/` (git-ignored).

## Car results with the level-2 RAM loader (2026-12-08, same KKL cable)

| Finding | Detail |
| --- | --- |
| Unlock | `21 F1` seed constant check, then `27 FD` at key-on (engine off, no ignition-window race needed) and one `27 FE` → `67 FE`, in each of the sanity and full runs |
| Loader | 4 × `3D` (188-byte RAM image) → `7D`; `31 FA 00` → `71 FA 01`; the payload answers "OK" |
| Speed | 991 B/s (256-byte blocks): 256 KB in 4 min 25 s, 0 re-reads |
| Checks | boot stamp 0x2716, program 0x2FBA, calibration 0x0816 recompute; cal + program = level-1 dump; seed constant `9d d8` and key constant `3f 3f` read directly; boot code = E2 |
| Output | `dumps/car_8200483739_full.bin` + a read-only dated copy (git-ignored: immobilizer data, VIN). Keep an off-machine copy |

Staged procedure and details: [LEVEL2_VALIDATION.md](LEVEL2_VALIDATION.md).

## Car results with the level-1 boot read (2026-12-07, same KKL cable)

| Finding | Detail |
| --- | --- |
| Wire format (E2 boot `kwp_read_memory` 0x115C, confirmed on the car) | request `35 80 AH AM AL N` (address = 256 KB image offset, 1 ≤ N ≤ 48); answer `75 80 AH AM AL N <data> C_lo C_hi`, C = ~CRC-16/X.25 over `75..data`; classes cal 0x8000-0xFFEF, 0xFFF0-0xFFF7 (a block may not cross from one to the other), program 0x10000-0x3FFFF; NRC 33 without the level-1 grant FD0A.1, NRC 12 for a bad range/length |
| Unlock | `27 81` at ignition-on (engine off), seed `06 60 2f 08` → key `93 09 a4 7c` → `67 82` (second car proof of the level-1 keygen); no wrong-key marker (cal 0x7FF0 = 0xFF) |
| Check before streaming | program 0x110000: 14 known bytes match, stamp word `ba 2f`; cal 0x0060 block matches |
| Speed | ~350 B/s (48 B per request): the missing 22 344 bytes in 64 s; the whole readable range (229 KB) would take ~11 min |
| Result | `dumps/car_8200483739_l1full.bin` + `.map` (1 = `35 80`, 2 = DDLI): program stamp 0x2FBA and calibration stamp 0x0816 both recompute → findings in [CAR_VS_E2.md](CAR_VS_E2.md) |

After the run the ECU stays in the boot loader: ignition OFF ~30 s before starting the engine.

## First flash on the car (2026-12-10, `flash_write.py`, stock calibration mirror)

Run by the owner's decision with the engine off, ignition on, raw KKL cable; the full emulator self-test passed the
same day. (high)

| Step | Car result |
| --- | --- |
| Seed constant (`21 F1`) | 0x9DD8 confirmed |
| Level 2 | seed `4b a1 65 9b` → key `6b f6 2c 41`, sent once → `67 FE` |
| Erase (`l2_cal_erase` payload) | calibration sector only, `31 81 01 → 02` in ~2 s; EEPROM and program untouched |
| Write (`34 81`) | 253 blocks, 364 B/s, 33 s |
| Boot CRC check (`31 82`) | passed, 9 s (the emulator takes 155 s for the same job) |
| Read-back (`35 80`) | 253 blocks equal the image |
| Record (`34 83`) | `74 02`: third programming record (site DIY-K-LINE), cal 0x7FF2 = F0 |
| Whole session | 14:12:36 → 14:14:07, 1 min 31 s |
| `--stage check` after 30 s off | `21 80` = the car's known ident; `27 FD` answered (no key). The check printed `[-]` for `21 80`: bytes 9-13 of the answer come from programming record 0, not the calibration (zeros there); fixed to skip them |
| Engine start after 30 s off | runs, idles at the 752 rpm target; no live, stored or MIL faults (LIDs AF, AD); adaptations kept (lambda, idle, crank, TPS closed learn: not reset) |

## Two-step flash on the car (2026-12-20, minimal session, the WOT two-step image)

First car run of the default session (no record, changed sectors only), at the owner's request; engine off,
ignition on, charger on, raw KKL cable. Self-test, dry run and emulated session had passed for this image and these
tool files (tuner check cache). (high)

| Step | Car result |
| --- | --- |
| Seed constant, level 2 | 0x9DD8 confirmed; seed `37 e4 e4 ae` → key sent once → `67 FE` |
| op 00 grant + `35 80` of the patch sites | chip program = the car's read (stamp consistent) |
| Plan / erase (op 0B) | calibration + program sector 0x30000 only, 3 s; EEPROM area, boot block, sectors 0x10000/0x20000 untouched |
| Write (`34 81`/`34 82`) | 1503 blocks, 364 B/s, 3 min 18 s |
| Boot CRC check (`31 82`) | passed, 8 s (program 0x2FBA unchanged with the fill word, calibration 0xDAF4) |
| Read-back (`35 80`) | 1503 blocks equal the image |
| Mark (op 10) | cal 0x7FF2 = F0, **no programming record written** |
| Whole session | 21:07:18 → 21:14:19, 7 min 1 s; history line in `dumps/flash_history.jsonl` |
| `--stage check` after 30 s off | `21 80` = the image's ident (bytes 9-13 from record 0); `27 FD` answered (no key) |
| Engine start after 30 s off | runs, idles at 742 rpm (target 752), MAP 33 kPa, 14.0 V; no live, stored or MIL faults, monitor faults none (LIDs AF, AD; `../logger/logs/run8_after_twostep_flash.csv`) |

**Next steps.**
1. ~~Identify the software~~ (E2, 2026-12-06) and ~~read the whole ECU~~ (`l2_dump.py`, 2026-12-08). Keep the dated
   read-only copy and an off-machine copy of the backup.
2. ~~Flasher, calibration only~~ (`flash_write.py`, emulator self-test passes; wire formats in
   `../../re/e2/FIRMWARE.md` §13.2) ~~and its first car run with the stock calibration~~ (2026-12-10, above). Program writes (`34 82`, ~170 KB, ~8-10 min)
   need the standard erase, which clears the EEPROM area, or a program-sector payload: not built.
3. Optional: a spare EMS3132 with E2 code, for tests the car cannot give safely (spark cut on a crank simulator).
4. ~~Program-sector flasher~~ (`--program`, 2026-12-10): self-test (program path: erase order, EEPROM area untouched,
   interrupted session lands in the boot loader, corrupted program block → `31 82` status 8, patched session passes
   the emulated CRC checker) and `--emulate` on the two-step WOT image pass. First car run: the two-step WOT image
   (`../two_step/README.md` §3a). The nitrous patch needs its sites added to `PROGRAM_SITES` after review.
5. Minimal session (no record, changed sectors only; 2026-12-10): self-test cases (grant erases nothing, mark refused
   before `31 82` passed, stock → stock = calibration only, stock ↔ WOT = calibration + 0x30000, an unknown program
   change → all sectors) and `--emulate` pass. ~~First car run~~: the two-step, 2026-12-20 (above).
