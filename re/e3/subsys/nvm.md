# Non-volatile storage (EEPROM emulation) — EMS3132 (Logan K7M, S110140023A "E3")

Read-only static analysis of `logan16_S110140023A_E3_full.bin`. Addresses are flash file offsets unless prefixed
`0x1xxxxx` (mapped program/cal address) or named as a RAM/SFR `0xExxx/0xFxxx` location. Confidence per claim.
Byte map: `re/e3/gaps/g_nvm.md`. E3-vs-E2 differences: `re/e3/port/findings_k.md`.

---

## 1. Flash-emulated EEPROM (file 0x4000–0x7FFF)

### 1.1 Physical layout — two banks of eight 1 KB snapshots  *(high)*

- **Bank A** = 0x4000–0x5FFF, sub-pages 0x4000, 0x4400 … 0x5C00
- **Bank B** = 0x6000–0x7FFF, sub-pages 0x6000, 0x6400 … 0x7C00

Each written sub-page is one complete snapshot of all NVM blocks:

```
+0x000  u32  write counter (LE, incremented per snapshot)
+0x004  492 B descriptor blocks (group A, §1.3)
+0x1F0  u16  CRC-16 (poly 0xA001 reflected, init 0) over +0x000..+0x1EF
+0x1F2  ...  discrete word+mirror record area (immobilizer, §1.4); rest 0xFF
+0x3FC  u32  footer = 0x5CB4A746 - counter
```

E3 image state: bank A erased; bank B sub-pages 0–6 written (counters 0x2AC9..0x2ACF), 0x7C00 erased. Live
snapshot 0x7800 (counter 0x2ACF). All seven footers and CRCs verify. (E2 image: A0 + B0..B7, live 0x4000,
counter 0x1A91.)

Sub-page status is cached in `eep_bankA_subpage_status` 0xF6E4[8] and `eep_bankB_subpage_status` 0xF6EC[8]
(0xFF = blank, 0x00 = written).

### 1.2 Core routines  *(high unless noted)*

| Addr | Name (E3) | E2 addr / E2 name | Role |
|------|-----------|-------------------|------|
| 0x119D32 | `eep_page_is_blank(base,len)` | 0x119C62 | 1 if every byte is 0xFF |
| 0x119D7C | `eep_scan_pages` | 0x119CAC | fill 0xF6E4/0xF6EC status, return highest counter with a valid footer (selection details med) |
| 0x119CF8 | `eep_find_first_blank(status,8)` | 0x119C28 `eep_find_newest` | index of the first blank (0xFF) sub-page in a bank, or 0xFFFF |
| 0x119368 | `nvm_write_snapshot(desc)` | 0x1192B0 `nvm_restore_all` | program counter, footer, blocks and CRC into the next blank sub-page; erase the other bank when due |
| 0x119898 | `nvm_read_snapshot(desc)` | 0x1197E0 `nvm_save_all` | find newest valid sub-page, check footer and CRC, copy blocks flash → RAM (the copy at 0x119BC8 runs also when the CRC fails; only a footer failure or blank banks return early) |
| 0x119C7C | `eep_write_word(index)` | 0x119BAC | program one 16-bit record at `eep_active_data_ptr + 2·index` |
| 0x121E0E | `eep_record_present(index)` | 0x12260A | record valid if word == mirror at +4 |
| 0x13EA1E | `flash_program_copy(dst,dst_hi,src,len)` | 0x13DDE4 | stage args in 0xFC8C..0xFC92, call boot program routine ([0x20E] = 0x24CC); unless boot mode (0xFD06.0) set 0xFD52.15 |
| 0x13EA52 | `flash_erase_page(base,hi)` | 0x13DE18 | stage args, call boot erase routine ([0x20A] = 0x269C); erases a whole 8 KB bank (med: sector size from usage) |
| 0x002BD2 | `crc16_a001(init,ptr,ptr_hi,len)` | 0x002BD2 | boot routine, reached via [0x22E] and the trampoline `os_far_call` 0x13ED60 |
| 0x13ED66 | `lib_read_far_u32` | 0x13E134 | far u32 read helper (register args) |

The E2 names `nvm_restore_all` / `nvm_save_all` / `eep_find_newest` describe the opposite of what the code does
(the same code exists in E2, so E2 is affected too): 0x119368 only calls `flash_program_copy` and `flash_erase_page`
and never writes RAM blocks; 0x119898 has the byte copy loop flash → RAM (0x119BCC..) and never programs flash.
Corrected names are in `re/e3/names/e3_k.json`.

**Flash write unlock** *(high)*: callers store the key bytes in 0xFCD0..0xFCD3 before a write (for example
`pwr_state_machine` 0x128926..0x128936 writes 0xFCD2/0xFCD3 just before `nvm_write_snapshot`); every NVM routine
clears 0xFCD0..0xFCD3 on exit.

### 1.3 What is stored — descriptor tables  *(high)*

6-byte entries `{u16 ram_addr, u16 0, u16 len}`, zero-terminated, passed in r12 (DPP page 0x44 → 0x11xxxx):

| Group | r12 | Table | Blocks | Used by |
|---|---|---|---|---|
| A | 0x6238 | 0x112238 | E61E/0x160, FDD0/0x2A, E780/0x20, FDFA/0x02, E7C0/0x40 (492 B) | `nvm_write_snapshot` from `pwr_state_machine` 0x128940 and `diag_ecu_reset_service` 0x12AAD4; `nvm_read_snapshot` from 0x13882E |
| B | 0x625C | 0x11225C | E61E/0x160, FDD0/0x2A | `nvm_read_snapshot` from 0x1387E6 |

| RAM block | Len | Contents | Direct code refs in E3 (functions reading / writing) |
|---|---|---|---|
| 0xE61E `nvm_adapt_block` | 352 | main learned-adaptation block, fields from many subsystems (partly identified) | 73 / 83 |
| 0xFDD0 `nvm_block_dtc` | 42 | DTC/fault and key-cycle counters | 80 / 64 |
| 0xE780 `nvm_shared_block` | 32 | checksum word, idle-stepper learned positions, other adaptation, and bytes that belong to the immobilizer | 34 / 31 |
| 0xFDFA `nvm_status_word` | 2 | NVM status word | 5 / 4 |
| 0xE7C0 `nvm_sensor_adapt_block` | 64 | sensor/fuel adaptation | 59 / 0 direct writers (written only by the restore copy or through pointers; med) |

### 1.4 Discrete records  *(med)*

After a good read or write, `eep_active_data_ptr` 0xF8AE = `base+0x1F2`. Records are 16-bit words with a mirror
4 bytes later, programmed into the live page by `eep_write_word` (range check 0x4000..0x7FFF; error → 0xFD54.0).
Callers: 0x13DB0E, 0x13D8AE, 0x129302, 0x12186A, 0x121E5A, `pwr_state_machine`, `diag_ecu_reset_service`,
0x1387C6. The records belong to the immobilizer; their contents and meaning are not documented here.

---

## 2. When data moves  *(med)*

| Event | Code | Action |
|---|---|---|
| start-up load | 0x1387C6 (E2 name `nvm_powerdown_save`; no direct caller, reached from a task/init table) | runs `nv_checksum_check` 0x13EB4E and `nv_check_eep_wrap`, then `nvm_read_snapshot` with group B (if 0xFD44.0 and 0xFD44.1 are clear) or group A; on failure it clears the E61E block and calls `nvm_clear_bank_b` |
| power-down | `pwr_state_machine` 0x1287DE (0x128940) | unlock key, `nvm_write_snapshot(group A)` |
| ECU reset (diagnostic) | `diag_ecu_reset_service` 0x12AA6C (0x12AAD4) | unlock key, `nvm_write_snapshot(group A)` |
| record update | `eep_write_word` callers (§1.4) | program single record words into the live page |

The blocks are the live RAM working copies; adaptation code reads and writes them directly while running.

### 2.1 Status bits  *(high for set/clear sites, med for meaning)*

The E2 flag word 0xFD58 moved: E2 bit n = E3 bit (n+5) counted from 0xFD52.0 (see `re/e3/port/bit_map.tsv`).

| E3 bit | E2 bit | Set / cleared by | Meaning |
|---|---|---|---|
| 0xFD52.12 | 0xFD58.7 | set by reader on CRC OK; cleared at reader start | snapshot loaded |
| 0xFD52.13 | 0xFD58.8 | cleared by reader | (cleared before the copy) |
| 0xFD52.15 | 0xFD58.10 | set by `flash_program_copy`, cleared at writer start | flash program done |
| 0xFD54.0 | 0xFD58.11 | set by `eep_write_word` on range error | record write error |
| 0xFD54.1 | 0xFD58.12 | set by reader and writer on CRC OK | snapshot CRC OK / record pointer valid |
| 0xFD54.2 | 0xFD58.13 | set by reader when both banks are blank | virgin NVM |
| 0xFD54.3 | 0xFD58.14 | set by reader on blank banks or footer mismatch | no valid snapshot |

The decompiler labels the word at 0xFD52 `eep_status_flags` and prints E2-style masks (for example `& 0xefff`);
read the bit addresses from the asm instead.

---

## 3. Differences from E2  *(high)*

| Item | E2 | E3 |
|---|---|---|
| frame, descriptor contents, footer constant, CRC | — | identical |
| descriptor tables | 0x111F4E / 0x111F72 | 0x112238 / 0x11225C |
| writer / reader / scan | 0x1192B0 / 0x1197E0 / 0x119CAC | 0x119368 / 0x119898 / 0x119D7C |
| reader payload length | constant 0x1EC | sum of constants 0x40+0x20+0x160+0x2A+0x02 = 0x1EC (code change, same value) |
| flag bits | 0xFD58.x | 0xFD52.(x+5) / 0xFD54.(x−11) |
| RAM state | counter 0xF88A, footer 0xF88E, record ptr 0xF892 | 0xF8A6, 0xF8AA, 0xF8AE |
| image contents | live 0x4000, counter 0x1A91, 9 pages | live 0x7800, counter 0x2ACF, 7 pages |

---

> **Quarantine note.** Immobilizer details (record meaning, the immobilizer bytes in the 0xE780 block) are not in
> this document. They are excluded from the default context; see `quarantine/immobilizer/README.md`.
