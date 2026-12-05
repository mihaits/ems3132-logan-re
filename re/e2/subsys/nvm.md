# Non-volatile storage (EEPROM emulation) — EMS3132 (Logan K7M, S110140011A "E2")

Read-only static analysis. Addresses are flash *file* offsets unless prefixed `0x1xxxxx` (mapped
program/cal address) or named as a RAM/SFR `0xExxx/0xFxxx` location. Confidence is tagged per claim.

---

## 1. Flash-emulated EEPROM (file 0x4000–0x7FFF)

### 1.1 Physical layout — two banks of eight 1 KB snapshots  *(confidence: high)*

The 16 KB region is two banks, each eight 1 KB (0x400) sub-pages:

- **Bank A** = 0x4000–0x5FFF, sub-pages 0x4000, 0x4400 … 0x5C00
- **Bank B** = 0x6000–0x7FFF, sub-pages 0x6000, 0x6400 … 0x7C00

Each written sub-page is **one complete snapshot** of all NVM variables, with this frame:

```
+0x000  u32  write counter          (little-endian, monotonically increasing)
+0x004  ...  data blocks (per the descriptor table, see 1.3)
+0x3FC  u32  footer = 0x5CB4A746 - counter   (validity complement)
```

Verified against the image: the footer always equals `0x5CB4A746 − counter` exactly
(e.g. sub-page 0x4000 counter `0x00001A91`, footer `0x5CB48CB5`). The constant's low word
`0xA746` is the symbol `DAT_10a746`; the manager computes the footer as
`0xA746 − counter_lo` / `0x5CB4 − counter_hi` (see `FUN_1192b0`).

**Wear-levelling / ping-pong** *(high)*: the active snapshot is the sub-page with the highest
counter across all 16. New saves are appended to the next blank sub-page of the current bank;
when a bank is full the other bank is erased (`FUN_13de18`) and reused. In this image bank B is
full (counters 0x1A89…0x1A90 across its 8 sub-pages) and bank A has just been started
(sub-page 0 only, counter 0x1A91 = newest overall). Per-sub-page "blank" status is cached in RAM
arrays `DAT_00f6e4[8]` (bank A) and `DAT_00f6ec[8]` (bank B): 0xFF = blank/erased, 0x00 = written.

### 1.2 Core routines  *(confidence: high unless noted)*

| Addr | Role |
|------|------|
| `0x119c62` | `eep_page_is_blank(base,len)` — returns 1 if every byte of the region is 0xFF |
| `0x119cac` | `eep_scan_pages` — fills `f6e4[]`/`f6ec[]` blank-status, finds the newest valid sub-page |
| `0x119c28` | `eep_find_newest(status_ptr,8)` — index of newest written sub-page in a bank |
| `0x1192b0` | `nvm_restore_all(desc_ptr)` — read newest snapshot, verify CRC, copy blocks back to RAM |
| `0x1197e0` | `nvm_save_all(desc_ptr)` — build a new snapshot and program it to the next sub-page |
| `0x13dde4` | `flash_program_copy(dst,dst_hi,src,len)` — program `len` bytes into flash |
| `0x13de18` | `flash_erase_page(base,hi)` — erase a sub-page/bank |
| `0x13e12e` | `flash_crc_accumulate(acc,addr,hi,len)` — running checksum over a block |
| `0x13e134` | far flash-read helper (register-passed args, lost by decompiler) |
| `0x119bac` | `eep_write_word(index)` — write one 16-bit record into the active snapshot (used by immo) |
| `0x12260a` | `eep_record_present(index)` — record valid if word == its mirror copy at +4 |

**Flash write unlock** *(high)*: before any programming the code stores the magic
`65 AC F0 5A` into `DAT_00fcd0..fcd3` (0xFCD0) and clears it afterward (`FUN_119bac`,
`FUN_122066`). This is the software gate that enables the flash-program primitive.

### 1.3 What is stored — the descriptor table  *(confidence: high)*

`nvm_restore_all`/`nvm_save_all` are driven by a descriptor table of 6-byte entries
`{u16 ram_addr, u16 reserved(0), u16 length}` terminated by a zero word. Two groups exist
(selected by the pointer passed in r12):

- **Group A** (ptr `0x5f4e` → program flash `0x111f4e`, file 0x11f4e) — full set, used by
  `nvm_restore_all` at init and the full save:
  | RAM block | length | contents (see §2) |
  |-----------|--------|-------------------|
  | `0xE61E` | 0x160 (352) | main adaptation block |
  | `0xFDD0` | 0x2A (42)   | internal-RAM block (DTC / counters) |
  | `0xE780` | 0x20 (32)   | shared block: checksum word, idle-stepper learn (e786-e791), immobilizer bytes e795-e79d, other adaptation |
  | `0xFDFA` | 0x02        | 1 status word |
  | `0xE7C0` | 0x40 (64)   | sensor/fuel adaptation block |
  Total payload 492 bytes (fits one 1 KB sub-page with header + footer).
- **Group B** (ptr `0x5f72` → `0x111f72`) — subset `{0xE61E/0x160, 0xFDD0/0x2A}`, the
  frequently-changing part, saved first by the power-down path.

The descriptor pointers come from the caller asm (`mov r12,#0x5f4e` in `FUN_12ae62`,
`FUN_128baa`; `mov r12,#0x5f72` / `#0x5f4e` in `FUN_137ce8`). A second, record-style region is
also addressed relative to the active-snapshot pointer `DAT_00f892` via
`eep_write_word`/`eep_record_present` (word + mirror at +4) — discrete records (used by the immobilizer;
see the quarantine note below).

### 1.4 Decoded snapshot (newest sub-page @ file 0x4004)  *(confidence: med–high)*

`0xE780` block: shared 32-byte block (checksum word e780/e781, idle-stepper learned positions e786-e791,
immobilizer-owned bytes e795-e79d, a 0x13c7xx-subsystem value e79e/e79f). The immobilizer bytes are decoded only in
`quarantine/immobilizer/e2/` (not loaded by default).
`0xE7C0` block holds sensor adaptations (e.g. `e7c0: a4 01 … 8e 08`, plus a byte run at
`e7e0`). The `0xE61E` 352-byte block holds many learned values written by adaptation modules
across the firmware; individual fields are only partially identified (open question).

---

## 2. RAM copies, update timing & power-down writeback  *(confidence: med)*

The descriptor blocks ARE the live RAM working copies — adaptation code reads/writes the RAM
addresses directly during running, and the NVM layer snapshots them to flash. Examples of
writers into the `0xE61E` block: `FUN_129fc8`/`FUN_12a3e4` (→ e67f), `FUN_12ee8c` (→ e688),
`FUN_134fc0`/`FUN_135090` (→ e6ba), `FUN_1333a6` (→ e706). The `0xE7C0`/`0xE7E0` block is read
by the injection/fuel calc (`FUN_120ed6`, `FUN_1212c4`, `FUN_121610`).

**Save orchestration**: `FUN_137ce8` is the background/shutdown task that calls `nvm_save_all`
twice — first with group B (`0x5f72`, fast subset) then group A (`0x5f4e`, full) — and also runs
the immobilizer authorize-integrity check `FUN_121ddc`. `nvm_restore_all` runs once at init
(`FUN_12ae62`, `FUN_128baa`). Precise ignition-off / main-relay-hold detection that triggers
`FUN_137ce8` was not traced to the pin level (open question), but the design is the usual
"hold main relay after key-off, flush RAM→flash, drop relay".

Status word `DAT_00fd58` carries EEPROM health bits (e.g. 0x1000 "snapshot CRC OK",
0x2000/0x4000 error/virgin, 0x0800 write-range error); the immobilizer consults 0x2000/0x4000
to decide whether to wipe the learned code and relearn.


---

> **Quarantine note.** The immobilizer part of the original document (input line, frame decode, compare/learn,
> authorisation, inhibit, lamp) and the decoded immobilizer record values live in
> `quarantine/immobilizer/e2/subsys/nvm_immo.md` and `immo_full.md`. They are excluded from the default context on
> purpose; see `quarantine/immobilizer/README.md`.
