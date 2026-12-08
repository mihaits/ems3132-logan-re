# Byte-coverage gap `g_nvm` — EEPROM-emulation area (file 0x4000–0x7FFF)

Static, read-only analysis. File offsets unless prefixed `0x1xxxxx` (mapped program/cal) or named
as RAM/SFR (`0xExxx/0xFxxx`). Confidence tagged per claim. This closes every unexplained run in the
NVM region; after re-running `re/tools/ledger.py` the `nvm` region has **0 UNEXPLAINED bytes**.

Primary evidence: `nvm_restore_all` (`0x1192b0`), `nvm_save_all` (`0x1197e0`),
`eep_write_word` (`0x119bac`), `eep_record_present` (`0x12260a`), descriptor tables at
`0x111f4e`/`0x111f72`, and the raw image. Background in `re/e2/subsys/nvm.md`.

---

## 1. Region map  *(confidence: high)*

16 KB = two banks of eight 1 KB (0x400) sub-pages. Each *written* sub-page is one complete
snapshot of all NVM variables; unwritten sub-pages are erased flash (all 0xFF, counted `erased`).

| Bank | File range | Written sub-pages (this image) |
|------|-----------|--------------------------------|
| A | 0x4000–0x5FFF | only 0x4000 (counter 0x1A91 = newest overall); 0x4400–0x5C00 erased |
| B | 0x6000–0x7FFF | all 8: 0x6000..0x7C00, counters 0x1A89..0x1A90 |

Newest snapshot = highest counter → **0x4000** is the live snapshot. Save appends to the next
blank sub-page of the current bank; when a bank fills, the other is erased and reused
(`eep_scan_pages 0x119cac`, `eep_find_newest 0x119c28`, `flash_erase_page 0x13de18`).

## 2. Snapshot sub-page frame  *(confidence: high)*

Layout proven from `nvm_restore_all` (`0x1192b0`): it programs the counter at `base+0`, walks the
descriptor table programming each block starting at `base+4` while summing block lengths, writes a
2-byte payload CRC at `base+(4+Σlen)`, sets `eep_active_data_ptr = base+2+(4+Σlen)`, and writes the
complement footer at `base+0x3FC`. Σlen = 0x160+0x2A+0x20+0x02+0x40 = 0x1EC (492); 4+Σlen = 0x1F0.

| Off (rel base) | Len | Field | Category | Meaning |
|---|---|---|---|---|
| 0x000 | 4 | `write_counter` | header | u32 LE monotonic counter; RAM src `eep_write_counter 0xf88a`. Highest = active snapshot. |
| 0x004 | 0x160 (352) | `blk_e61e` | nvm_record | copy of RAM `nvm_adapt_block 0xE61E` (main learned adaptation). |
| 0x164 | 0x02A (42) | `blk_fdd0` | nvm_record | copy of RAM `nvm_block_dtc 0xFDD0` (DTC/fault & key-cycle counters, init `0x11a00a`). |
| 0x18E | 0x020 (32) | `blk_e780` | nvm_record | **shared NVM block** = copy of RAM `nvm_shared_block 0xE780`: checksum, idle-stepper learn, immobilizer bytes e795-e79d (§4) |
| 0x1AE | 0x002 (2) | `blk_fdfa` | nvm_record | copy of RAM `nvm_status_word 0xFDFA` (EEPROM status word). |
| 0x1B0 | 0x040 (64) | `blk_e7c0` | nvm_record | copy of RAM `nvm_sensor_adapt_block 0xE7C0` (sensor/fuel adaptation). |
| 0x1F0 | 2 | `payload_crc16` | checksum_stamp | CRC-16 over counter+blocks (496 B from base). |
| 0x1F2 | up to .. | `immo_record_area` | nvm_record | discrete word+mirror records (§5); `eep_active_data_ptr=base+0x1F2`. |
| 0x1F2..0x3FB remainder | — | — | (erased) | 0xFF fill, counted `erased`. |
| 0x3FC | 4 | `validity_footer` | checksum_stamp | u32 = `0x5CB4A746 − counter` (see §3). |

Block order and lengths are read directly from descriptor **Group A** `@0x111f4e`
(6-byte entries `{u16 ram_addr,u16 reserved=0,u16 len}`, zero-terminated):
`{E61E,0x160}{FDD0,0x2A}{E780,0x20}{FDFA,0x02}{E7C0,0x40}{0}`. **Group B** `@0x111f72`
`{E61E,0x160}{FDD0,0x2A}{0}` is the fast power-down subset (saved first); because it writes the
same two leading blocks to the same offsets, it does not change the frame map above.

## 3. Validity footer  *(confidence: high)*

`nvm_restore_all` computes `eep_counter_complement = 0xA746 − counter_lo` and
`DAT_00f890 = 0x5CB4 − counter_hi − borrow`, i.e. footer = `0x5CB4A746 − counter`, and programs it
to `base+0x3FC`. Verified on every written sub-page:

| sub-page | counter | footer @+0x3FC | 0x5CB4A746−counter |
|---|---|---|---|
| 0x4000 | 0x00001A91 | 0x5CB48CB5 | 0x5CB48CB5 ✓ |
| 0x6000 | 0x00001A89 | 0x5CB48CBD | ✓ |
| 0x7C00 | 0x00001A90 | 0x5CB48CB6 | ✓ |

The low word `0xA746` is symbol `DAT_10a746`. The footer is the cheap "fully-written" sentinel;
the 2-byte `payload_crc16 @+0x1F0` is the content-integrity check that gates status bit 0x1000.

## 4. Immobilizer data block (`base+0x18E`, 32 B)  *(confidence: high; codes NOT decoded)*

Copy of RAM `0xE780`. Per task boundary the stored codes are **not** decoded. Structure only:
- word[0] (`0xE780`) is a checksum complement for the sensor block: `nv_checksum_check 0x13df1c`
  verifies `0xE780 + Σ bytes(0xE7C0..0xE7FF) == 0x539C`; maintained by `nv_write_u8_cs 0x13de40` /
  `nv_write_u16_cs 0x13de58` / `nv_checksum_update 0x13df32`.
- the learned immobilizer code and its one's-complement integrity copy live inside this block
  (RAM `immo_code_stored 0xE79A` and `0xE79C`). Values deliberately not transcribed here.

## 5. Discrete immobilizer record area (`base+0x1F2`)  *(confidence: med)*

After the CRC, `eep_active_data_ptr` points at a small array of 16-bit records. `eep_write_word(i)`
(`0x119bac`) programs a word at `active_ptr + i*2`; `eep_record_present(i)` (`0x12260a`) treats a
record as valid only when the word equals a mirror copy at `active_ptr + i*2 + 4`. Used by the
immobilizer key-on/learn code (`0x122066`, `0x122656`) to persist the immo code/key-count as
discrete records independent of the block image. In the newest snapshot only the first slot is
touched (`0x41F2`); older bank-B snapshots show leftover partially-erased slots (e.g. `0x61F2`).
Not decoded further (immo boundary); remainder of the sub-page is erased 0xFF.

## 6. Core routines (reference)

| Addr | Role |
|---|---|
| `0x1192b0` | `nvm_restore_all` — read newest snapshot, verify footer+CRC, copy blocks→RAM |
| `0x1197e0` | `nvm_save_all` — build snapshot (counter+blocks+CRC+footer), program next blank sub-page |
| `0x119cac` | `eep_scan_pages` — blank-status scan, find newest |
| `0x119c28` | `eep_find_newest` — newest written sub-page index in a bank |
| `0x119bac` | `eep_write_word` / `0x12260a` `eep_record_present` — discrete record r/w |
| `0x13e12e` | `flash_crc_accumulate` — running checksum (payload CRC) |
| `0x13de18` | `flash_erase_page` / `0x13dde4` `flash_program_copy` |

## 7. Coverage result

`python -I re/tools/ledger.py` after adding `re/e2/ledger/explained_g_nvm.tsv`: **nvm region 0
UNEXPLAINED** (16384 B = header 36, nvm_record 9126, checksum_stamp 54, dataref 8, erased 7160).
The pre-existing `dataref` (8 B) and some leading `00`-byte scalars were already attributed by the
ledger; every remaining non-0xFF byte is now mapped to a snapshot field above.
