# Byte-coverage gap `g_nvm` — EEPROM-emulation area (E3, file 0x4000–0x7FFF)

Image `logan16_S110140023A_E3_full.bin`. Static, read-only analysis. File offsets unless prefixed `0x1xxxxx`
(mapped program/cal) or named as RAM/SFR (`0xExxx/0xFxxx`). Confidence tagged per claim. Explanations:
`re/e3/ledger/explained_e3_k.tsv`. After `python3 -I re/tools/ledger.py --ver e3` the `nvm` region has
**0 UNEXPLAINED bytes**.

Primary evidence (E3 addresses): `nvm_write_snapshot` 0x119368 (E2 name `nvm_restore_all`), `nvm_read_snapshot`
0x119898 (E2 name `nvm_save_all`), `eep_scan_pages` 0x119D7C, `eep_find_first_blank` 0x119CF8 (E2 name
`eep_find_newest`), `eep_write_word` 0x119C7C, `eep_record_present` 0x121E0E, `flash_program_copy` 0x13EA1E,
`flash_erase_page` 0x13EA52, boot `crc16_a001` 0x2BD2, descriptor tables 0x112238 / 0x11225C, and the raw image.
Background in `re/e3/subsys/nvm.md`. The function-name corrections are explained in `re/e3/port/findings_k.md`.

---

## 1. Region map  *(confidence: high)*

16 KB = two banks of eight 1 KB (0x400) sub-pages. Each written sub-page is one complete snapshot of all NVM
blocks; unwritten sub-pages are erased flash (all 0xFF).

| Bank | File range | State in the E3 image |
|------|-----------|------------------------|
| A | 0x4000–0x5FFF | all 8 sub-pages erased |
| B | 0x6000–0x7FFF | sub-pages 0–6 (0x6000..0x7800) written, counters 0x2AC9..0x2ACF; sub-page 7 (0x7C00) erased |

Live snapshot = highest valid counter = **0x7800** (counter 0x00002ACF). The next write goes to 0x7C00 (first blank
sub-page of the active bank). Bank A is blank because the writer erases the other bank after it writes a snapshot
into a bank whose sub-page 3 is already in use (§5).

| | E2 image | E3 image |
|---|---|---|
| written sub-pages | 9 (A0, B0..B7) | 7 (B0..B6) |
| counters | 0x1A89..0x1A91 | 0x2AC9..0x2ACF |
| live snapshot | 0x4000 | 0x7800 |
| erased bytes (ledger) | 7160 (44 %) | 12800 (78 %) |

The counter difference (0x2ACF vs 0x1A91, ≈ 4150 more snapshot writes) is a property of the two donor ECUs, not
of the software.

## 2. Snapshot sub-page frame  *(confidence: high)*

The frame is identical to E2. Proven from `nvm_write_snapshot` 0x119368: it programs the u32 counter at `base+0`
(0x1194D2), the footer at `base+0x3FC` (0x1194FE), each descriptor block from `base+4` (loop 0x11951E), then the
2-byte CRC at `base+4+Σlen` (0x11963E). Σlen = 0x160+0x2A+0x20+0x02+0x40 = 0x1EC; 4+Σlen = 0x1F0.

| Off (rel. base) | Len | Field | Ledger category | Meaning |
|---|---|---|---|---|
| 0x000 | 4 | write_counter | header | u32 LE; RAM source `eep_write_counter` 0xF8A6 |
| 0x004 | 0x160 | blk_e61e | nvm_record | RAM `nvm_adapt_block` 0xE61E (main learned adaptation) |
| 0x164 | 0x02A | blk_fdd0 | nvm_record | RAM `nvm_block_dtc` 0xFDD0 (DTC/fault and key-cycle counters) |
| 0x18E | 0x020 | blk_e780 | nvm_record | RAM `nvm_shared_block` 0xE780: checksum word, idle-stepper learn, other adaptation, and bytes that belong to the immobilizer (not documented here) |
| 0x1AE | 0x002 | blk_fdfa | nvm_record | RAM `nvm_status_word` 0xFDFA |
| 0x1B0 | 0x040 | blk_e7c0 | nvm_record | RAM `nvm_sensor_adapt_block` 0xE7C0 (sensor/fuel adaptation) |
| 0x1F0 | 2 | payload_crc16 | checksum_stamp | CRC-16 over base+0..0x1EF (§3) |
| 0x1F2 | 10 used | record area | nvm_record | discrete word + mirror(+4) records; belong to the immobilizer (§4) |
| 0x1FC–0x3FB | 0x200 | — | erased | unused remainder of the record area (0xFF) |
| 0x3FC | 4 | validity_footer | checksum_stamp | u32 = 0x5CB4A746 − counter |

0xFF bytes inside the five blocks are block data (the ledger file covers each block as a whole).

Descriptor tables (6-byte entries `{u16 ram_addr, u16 0, u16 len}`, zero-terminated), same contents as E2:

| Table | Address (file) | E2 address | Entries | Used by |
|---|---|---|---|---|
| Group A | 0x112238 (0x12238), r12 = 0x6238 | 0x111F4E | E61E/0x160, FDD0/0x2A, E780/0x20, FDFA/0x02, E7C0/0x40 | writer (0x1287DE, 0x12AA6C), reader full path (0x13882E) |
| Group B | 0x11225C (0x1225C), r12 = 0x625C | 0x111F72 | E61E/0x160, FDD0/0x2A | reader short path (0x1387E6) |

Group B is a prefix of group A, so both map onto the same frame offsets.

## 3. Integrity stamps  *(confidence: high)*

**Footer**: the writer computes `0xA746 − counter_lo` / `0x5CB4 − counter_hi − borrow` (0x1194D6..0x1194EA) into
`eep_counter_complement` 0xF8AA/0xF8AC and programs it at `base+0x3FC`.

**Payload CRC**: computed by the boot-ROM routine `crc16_a001` 0x2BD2 (reached through the boot export word at
0x22E/0x230 and the trampoline `os_far_call` 0x13ED60): CRC-16, polynomial 0xA001 reflected, init 0, over the
0x1F0 bytes from `base`. (E2 docs called the trampoline `flash_crc_accumulate`; it only pushes the target and
returns into it.) The writer computes the CRC twice — over the programmed flash and over the RAM sources — and
programs the stored value complemented if they differ, so a bad write leaves an invalid page.

Verified on every written sub-page of the E3 image:

| sub-page | counter | footer @+0x3FC | footer OK | CRC @+0x1F0 | CRC OK |
|---|---|---|---|---|---|
| 0x6000 | 0x2AC9 | 0x5CB47C7D | yes | 0x05B9 | yes |
| 0x6400 | 0x2ACA | 0x5CB47C7C | yes | 0x3FA0 | yes |
| 0x6800 | 0x2ACB | 0x5CB47C7B | yes | 0xA4FA | yes |
| 0x6C00 | 0x2ACC | 0x5CB47C7A | yes | 0x5EE8 | yes |
| 0x7000 | 0x2ACD | 0x5CB47C79 | yes | 0xD795 | yes |
| 0x7400 | 0x2ACE | 0x5CB47C78 | yes | 0xFB7A | yes |
| 0x7800 | 0x2ACF | 0x5CB47C77 | yes | 0x5E7B | yes |

## 4. Record area at base+0x1F2  *(confidence: med)* — belongs to the immobilizer

`eep_active_data_ptr` 0xF8AE/0xF8B0 = `base+0x1F2` after a good read or write. `eep_write_word(index)` 0x119C7C
programs one 16-bit word at `ptr + 2·index` (range-checked to 0x4000..0x7FFF, error sets 0xFD54.0);
`eep_record_present(index)` 0x121E0E returns 1 when the word equals its mirror at `+4`. Records are added to an
already-written page by programming 0xFF words, so they do not change the page CRC range (which ends at +0x1EF).
In this image 4–6 bytes of the first 10 are programmed in each page. The records belong to the immobilizer:
category and purpose only; contents are not documented here.

## 5. Bank management  *(confidence: high unless noted)*

| Step | Code | Behaviour |
|---|---|---|
| scan | `eep_scan_pages` 0x119D7C | for each sub-page of A then B: `eep_page_is_blank` 0x119D32 → status 0xFF (blank) or 0x00 (written) in `eep_bankA_subpage_status` 0xF6E4[8] / `eep_bankB_subpage_status` 0xF6EC[8]; a written page after a blank one marks the whole bank used; tracks the highest counter whose footer is valid (med for the exact selection order) |
| choose target | `nvm_write_snapshot` 0x119368 | if bank A has written pages: first blank page of A (`eep_find_first_blank` 0x119CF8); if none, first blank page of B; if A is blank: first blank page of B, or 0x4000 if B is full; both banks blank: 0x4000 |
| erase other bank | 0x119642..0x11966A | after writing in B, if B[3] (0xF6EF) was already written and any page of A is written → `flash_erase_page(0x4000)`; symmetric for A (A[3] = 0xF6E7) → `flash_erase_page(0x6000)` |
| no blank page | 0x119686..0x1196E2 | if 0x5C00 (A[7]) has a valid footer, erase bank B and write at 0x6000, else erase bank A and write at 0x4000; counter saturates at 0xFFFFFFFE |
| read | `nvm_read_snapshot` 0x119898 | picks the newest valid page of A or B (footer check), verifies CRC → sets 0xFD52.12 and 0xFD54.1, sets the record pointer, copies the descriptor blocks flash → RAM; both banks blank → 0xFD54.2 + 0xFD54.3 and return 0xFF; footer mismatch → 0xFD54.3 |

`flash_erase_page` and `flash_program_copy` call the boot-ROM flash routines through boot export words 0x20A and
0x20E (targets 0x269C, 0x24CC). The write-unlock key bytes 0xFCD0..0xFCD3 are cleared at the end of each routine.

## 6. Code references into this range  *(confidence: med)*

Ghidra lists 16-bit `BOOT` data references into 0x4000–0x7FFF (e.g. 0x7800 from 0x114120..0x114CD4, 0x4000 from
0x119898, 0x4004 from 0x119368, 0x5224 from 0x121062). Only the NVM routines above use these values as flash
addresses; the others are 16-bit immediates or RAM/DPP addresses that the analyser resolved to page 0. The
explicit entries in `explained_e3_k.tsv` override these `dataref` marks.

## 7. Coverage result

`ledger.py --ver e3`: nvm region 16384 B = erased 12800, nvm_record 3514, checksum_stamp 42, header 28;
**0 UNEXPLAINED** (before: 3200 B in 41 runs).
