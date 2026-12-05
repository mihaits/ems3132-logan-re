# Findings — scope k (NVM / EEPROM emulation, file 0x4000–0x7FFF)

Written from the scope-k agent's report. Details: `../subsys/nvm.md`, `../gaps/g_nvm.md`, `../ledger/explained_e3_k.tsv`.

## E3 layout (high)
- Bank A (0x4000–0x5FFF) is fully erased. Bank B has sub-pages 0–6 written (0x6000..0x7800, counters 0x2AC9..0x2ACF);
  0x7C00 is erased. The live snapshot is at 0x7800; the next write goes to 0x7C00.
  E2 for comparison: pages A0 + B0..B7, live page 0x4000, counter 0x1A91.
- Frame, same as E2: u32 counter at +0, descriptor blocks from +4, CRC-16 at +0x1F0 (polynomial 0xA001 reflected,
  init 0, over +0..+0x1EF; computed by boot `crc16_a001` 0x2BD2 through boot export [0x22E]), immobilizer word+mirror
  record area at +0x1F2, footer at +0x3FC = 0x5CB4A746 − counter. Footer and CRC verified on all 7 pages.
- Descriptor tables: group A at 0x112238 (E61E/0x160, FDD0/0x2A, E780/0x20, FDFA/2, E7C0/0x40), group B at 0x11225C
  (E61E, FDD0). Contents are the same as in E2.

## 1. Functional E3-vs-E2 differences

| What | Where (E3) | Effect | Conf |
| --- | --- | --- | --- |
| None in the NVM format | frame, footer constant, CRC, descriptor contents | E2 and E3 snapshots use the same format | high |
| Reader computes payload length as a sum of constants | `nvm_read_snapshot` 0x119B40..0x119B5A | same value 0x1EC; no functional change | high |
| Descriptor tables moved | 0x112238 / 0x11225C (E2 0x111F4E / 0x111F72) | address only | high |
| RAM state moved | counter 0xF8A6, footer 0xF8AA, record pointer 0xF8AE, descriptor cursor 0xF8B2 (E2 0xF88A / 0xF88E / 0xF892 / …) | address only | high |
| Status flags moved | E2 0xFD58.n → E3 bit n+5 counted from 0xFD52.0 | address only; the decompiler's masks on `eep_status_flags` are misleading | high |
| `flash_program_copy` not matched by the port | E3 0x13EA1E = E2 0x13DDE4; the port maps wrongly point to 0x13827A | same function; flag E2 0xFD58.10 → E3 0xFD52.15 | high |

The other NVM functions marked "changed" differ only by relocated targets and immediates. Some `fdiff.py` output for
them is noise from wrong port-map entries (`0x6000→0x62ea`, `0x13DDE4→0x13827A`).

## 2. Image contents (state of the donor ECU, not software)
E2: 9 written pages (0x1A89..0x1A91), live page 0x4000, 44 % erased. E3: 7 written pages (0x2AC9..0x2ACF), live page
0x7800, 78 % erased.

## 3. Name corrections (the same code exists in E2, so the E2 names are wrong too — FIRMWARE.md §17)

| Addr E3 (E2) | Ported name | Correct name | Evidence | Conf |
| --- | --- | --- | --- | --- |
| 0x119368 (0x1192B0) | nvm_restore_all | nvm_write_snapshot | only programs and erases flash (5 calls to `flash_program_copy`); callers `pwr_state_machine` 0x128940, `diag_ecu_reset_service` 0x12AAD4 | high |
| 0x119898 (0x1197E0) | nvm_save_all | nvm_read_snapshot | flash→RAM copy loop at 0x119BC8; never programs flash | high |
| 0x119CF8 (0x119C28) | eep_find_newest | eep_find_first_blank | returns the first sub-page with status 0xFF; the writer uses it as its target | high |
| 0x1387C6 (0x137CE8) | nvm_powerdown_save | nvm_startup_load | calls only the reader (group B if 0xFD44.0 and 0xFD44.1 are clear, otherwise group A); no direct caller | med |
| 0x13ED60 (0x13E12E) | (E2 docs: flash_crc_accumulate) | os_far_call | push/rets trampoline only; the CRC is boot 0x2BD2 | high |
| 0x13EA1E | FUN_13ea1e (marked "new") | flash_program_copy | same as E2 0x13DDE4 | high |

Also in `e3_k.json`: description fix for `eep_scan_pages` 0x119D7C (med); RAM names 0xF8AE and high words 0xF8A8, 0xF8AC.

## Mechanism details (high, now in the docs)
- The writer computes the CRC over both the programmed flash and the RAM sources; if they differ it stores the CRC
  complemented, so the page reads as invalid.
- After writing into a bank whose sub-page 3 was already in use, the writer erases the other bank. If no sub-page is
  blank, it erases bank B if the footer at 0x5C00 is valid, otherwise bank A.
- The reader copies the blocks to RAM even when the CRC fails; only a footer failure or both banks blank make it
  return early.
- E3 status bits: 0xFD52.12 snapshot loaded; 0xFD54.1 CRC OK; 0xFD54.2 both banks blank; 0xFD54.3 no valid snapshot;
  0xFD54.0 record write range error; 0xFD52.15 flash program done.

## 4. New / Euro 3 items
None in this region: no new block, record type or size change. Euro 3 learned values, if any, must live inside the
existing blocks (not checked field by field).

## 5. Unresolved
- Field maps of 0xE61E (352 B; 73 functions read it, 83 write it) and 0xE7C0 (64 B; no direct writer, possibly through
  pointers).
- Meaning of 0xFD44.0/.1 in the group-B start-up path.
- Erase granularity assumed one 8 KB bank (med); boot flash routines not analysed here.
- Exact newest-page rules of `eep_scan_pages` across banks (med; the decompiler loses the far-read register arguments).

## Immobilizer boundary
The record area at +0x1F2 and the immobilizer bytes inside block 0xE780 are described by category only.
