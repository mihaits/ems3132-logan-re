# Gap g_boot — bytes the first pass left unexplained in the boot block (file 0x0000-0x3FFF), E3

Byte-coverage closure for the E3 boot block (`S110140023A`). Every run that the ledger (`python3 -I re/tools/ledger.py
--ver e3`) could not attribute to Ghidra code or a direct memory reference is explained in
`re/e3/ledger/explained_e3_a1.tsv` (E3 analysis) and `re/e3/ledger/explained_e3_port.tsv` (E2 explanations
ported by byte pattern). This document describes those runs with E3 facts. File offset = run-time address (segment
0). The E3 ledger reports **0 unexplained bytes** in this region.

The E3 boot block is byte-identical to E2 except 0x12C6-0x12C9, 0x1A06-0x1D75, 0x23BE-0x23F9 (code) and data at
0x3D76-0x3FFE (973 bytes in total), so the tables below are the E2 tables at the same addresses; only their
application-side targets and the data area changed. (high)

| Kind | Runs (E3) | Bytes | Category |
| --- | --- | --- | --- |
| boot export table slots | 0x21A-0x21D, 0x226-0x22D, 0x232-0x23D | 24 | pointer_table |
| isolated far pointers | 0x24E-0x251, 0x262-0x265 | 8 | unused_constant |
| KWP sub-function tables | 0x27A-0x2AE, 0x2B1-0x2FE, 0x301-0x369 | 236 | data_table |
| service map + state tables | 0x36C-0x3C5, 0x3C8-0x3D5 | 104 | pointer_table |
| code the E3 Ghidra export did not decode | 0x1368-0x13A9, 0x13EE-0x13F1, 0x3384-0x33C7, 0x33DC-0x33EF, 0x3406-0x341D, 0x3670-0x368B, 0x368E/0x3692/0x3696 (2 B each), 0x369A-0x36B1 | 248 | code |
| code undecoded in both images | 0x13F2-0x1405, 0x1408-0x142F, 0x2E18-0x2E2B, 0x33F0-0x3405 | 102 | other (code) |
| RETI stubs between trap entries | 0x368C, 0x3690, 0x3694, 0x3698 (2 B each) | 8 | other (code) |
| programming-history records | 0x3D76-0x3D87, 0x3D8E-0x3DA1, 0x3DA5-0x3DD3 | 85 | descriptor |
| boot CRC stamp field | 0x3EF6-0x3EF7 | 2 | descriptor |
| identification strings | 0x3F20-0x3F27, 0x3F50-0x3F5B, 0x3F74-0x3F91, 0x3F95-0x3FA1, 0x3FA5-0x3FB1, 0x3FDA-0x3FE5, 0x3FE9-0x3FFF | 111 | string_id |

Total 920 bytes in 39 ledger entries.

---

## 1. Boot export table 0x200 (high)

Fifteen 4-byte far pointers {offset, segment 0} at 0x202 + 4k (bytes identical to E2). The application reads them
with `extp #0,#2; mov r4,0x2xx`. The runs above are the slots the memref scanner did not credit:

| Slot | Target | E3 reader |
| --- | --- | --- |
| **0x21A** | 0x1D78 `kline_io_setup` | `init_main` at 0x1185EC (E3 run only: the E3 export missed this read) |
| **0x226 / 0x22A** | 0x33D0 (`rets`) | none |
| **0x232 / 0x236** | 0x33D2 (write 0 to the far byte r12:r13, return 0) | none |
| **0x23A** | 0x3F28 (erased flash) | none (spare slot) |

The full slot list with readers is in `subsys/diag_comm_boot.md` §1.3. Category pointer_table.

## 2. Two isolated far pointers 0x24E, 0x262 (high for the values, low for the purpose)

In the mostly erased area 0x23E-0x279:
- 0x24E = `4C 00 11 00` → 0x11004C, inside the application header ID strings (E3 "…111RE0004300…");
- 0x262 = `1E 80 10 00` → 0x10801E, inside the calibration header ID string.

No instruction references them. They probably let an external tool find the ID strings (low). Category
unused_constant.

## 3. KWP2000 boot sub-function tables 0x27A-0x369 (high)

6-byte entries **{u8 match byte, u8 flags, u8 required length, u8 0, u16 near handler}**, walked by
`kwp_boot_service_dispatch` 0x4B8 (flags: b0 boot-loop only, b1 any first byte, b2 pass to the application when it
runs, b3 no length check). Sub-tables per service (start address from the service map §4):

| SID | Sub-table | Entries (match → handler) |
| --- | --- | --- |
| 0x21 | 0x27A | 0x80 → 0x816; 0xF0..0xFF → 0x89C; 0x9A/0x9B/0x9C (b0) → 0x9B0; * → 0x135E |
| 0x27 | 0x2F8 | 0x81 → 0xB02; 0x82 (len 6) → 0xBF8; 0xFD → 0xB02; 0xFE (len 6) → 0xBF8; * → 0x135E |
| 0x31 | 0x316 | 0x81 (b3) → 0xCD4; 0x82 (len 3) → 0xD6A; 0xFA (b0, len 3) → 0xE06; * → 0x135E |
| 0x34 | 0x32E | 0x82, 0x81 (b3) → 0xEDA; 0x83 (len 0x38) → 0xFCA; 0x88 (len 0x0A) → 0x10CA; * → 0x135E |
| 0x35 | 0x34C | 0x80 (len 6) → 0x115C; * → 0x135E |
| 0x3D | 0x358 | * (flags 0x0E) → 0x1258 |
| 0x82 | 0x35E | * (flags 0x06, len 1) → 0x133C |
| 0x3E | 0x364 | * (flags 0x06, len 1) → 0x134E |

Handler roles (b00/b01): 0x816 LID 0x80 ident, 0x89C programming history, 0x9B0 ID strings, 0xB02 requestSeed,
0xBF8 sendKey, 0xCD4 flash erase routine, 0xD6A flash CRC routine, 0xE06 RAM-routine check, 0xEDA flash write,
0xFCA programming record, 0x10CA security parameter word, 0x115C memory read, 0x1258 RAM write, 0x133C
stopCommunication, 0x134E testerPresent, 0x135E NRC 0x12. The two 2-byte holes 0x2AF and 0x2FF were credited by the
memref scanner. Category data_table.

## 4. Service map 0x36A, K-line state table 0x39A, ASC0 tables 0x3BA / 0x3C8 (high)

- **Service map 0x36A**: 8 × {u8 SID, u8 entry count, far pointer to the sub-table}: 0x21 (21 entries) → 0x27A,
  0x27 (5) → 0x2F8, 0x31 (4) → 0x316, 0x34 (5) → 0x32E, 0x35 (2) → 0x34C, 0x3D (1) → 0x358, 0x82 (1) → 0x35E,
  0x3E (1) → 0x364. Reader `kwp_boot_service_dispatch` 0x4B8.
- **`kline_init_sm` state table 0x39A**: 16 words indexed by 0xFC5D (0x1E24 `add r4,#0x39A`): 0x1E30, 0x1E7C,
  0x1E94, 0x1F14, 0x20E6, 0x20FA, 0x211A, 0x213A, 0x2168, 0x21C6, 0x21F2, 0x2214, 0x2252, 0x229C, 0x23A0, 0x23B6.
- **rx table 0x3BA** (7 words, `asc0_rx_isr` 0x3406, state 0xFC66): 0x3428, 0x343E, 0x3452, 0x345E, 0x3474
  (`asc0_rx_hdr`), 0x3504 (`asc0_rx_data`), 0x35A8.
- **tx table 0x3C8** (8 words, `asc0_tx_isr` 0x35AA, state 0xFC67): 0x35CC, 0x35D4, 0x35EC, 0x3600, 0x3626, 0x363A,
  0x3646, 0x3670.

Runs 0x36C-0x3C5 and 0x3C8-0x3D5 (the first/last words were memref-credited). Category pointer_table.

## 5. Code missing from the E3 Ghidra export (high)

These ranges are code in both images; the E2 export decoded them, the E3 export did not. Bytes identical to E2.

| Run | Function | Content |
| --- | --- | --- |
| 0x1368-0x13A9 | `boot_job_erase_flash` 0x1368 | post-response job 1 (flash erase), first 66 bytes |
| 0x13EE-0x13F1 | `boot_job_handover_done` 0x13EE | `bclr FD06.8; ret` |
| 0x3384-0x33C7 | `boot_t1_init` 0x3384, `boot_adc_key_sample` 0x3396 | T1 at 4 µs; AN13 (key voltage) averaging |
| 0x33DC-0x33EF | `far_call_trampoline` 0x33DC, `load_far_ptr` 0x33E2 | `push r5; push r4; rets`; dword read at far r4:r5 |
| 0x3406-0x341D | `asc0_rx_isr` 0x3406 head | bank switch CP = 0xFCD6, state clamp, indexed call through 0x3BA |
| 0x3670-0x368B | tx state 7 `kwp_tx_st7_idle` 0x3670, `isr_trap61_kwp_rx_hdr_reset` 0x3672, NMI entry 0x368A | trap 0x61 clears the rx header registers and FD06.14 |
| 0x368E, 0x3692, 0x3696 | STKOF / STKUF / class-B boot trap entries | `jmpr cc_UC,0x369A` |
| 0x369A-0x36B1 | `boot_hwtrap_record_reset` 0x369A | stores TFR at 0xE7FE, watchdog, countdown, `srst` |

## 6. Code undecoded in both images (high that it is code)

| Run | Function | Note |
| --- | --- | --- |
| 0x13F2-0x1405, 0x1408-0x142F | `kwp_get_seed` 0x13F2 | security-access seed routine; purpose/inputs/outputs only (b01): inputs the boot constant 0x3DA2/0x3DA3, output the 4-byte seed in 0xFC1F-0xFC22. Not analysed further (boundary). |
| 0x2E18-0x2E2B | `boot_addr_range_valid` 0x2DBA | the class-2 (program 0x10000-0x3FFFF) end check `addr + len − 1 ≤ 0x3FFFF`, skipped by Ghidra after the `jmpr` at 0x2E08; ends in `ret` |
| 0x33F0-0x3405 | `lib_near_to_far` 0x33F0 | converts a DPP-relative near address to a linear far address (r4 → r4/r5); called by the key helper 0x1714. Not a key-buffer builder. |

Category other (code).

## 7. RETI stubs between the boot trap entries 0x368A-0x3699 (high)

```
00368a: jmpr cc_UC,0x369a   ; NMI entry
00368c: reti                ; fb 88  <- run
00368e: jmpr cc_UC,0x369a   ; STKOF entry
003690: reti                ; run
003692: jmpr cc_UC,0x369a   ; STKUF entry
003694: reti                ; run
003696: jmpr cc_UC,0x369a   ; class-B entry
003698: reti                ; run
00369a: boot_hwtrap_record_reset
```

The four boot vectors 0x08/0x10/0x18/0x28 point at the `jmpr` words; the interleaved `reti` words are never
executed. Category other (code).

## 8. Boot data area 0x3D72-0x3FFF (high for structure and readers, low for field meanings)

### 8a. Programming-history records 0x3D74-0x3EF3 (descriptor)

Word 0x3D72-0x3D73 = security parameter word (written once by SID 0x34/0x88 `kwp_write_sec_param` 0x10CA; read by
the security-access code; value not reproduced). Then a table of 8 × 0x30-byte records (record 0 at 0x3D74, records
1-7 at 0x3DA4 + 0x30·i), status marker 0x5C at +0x2D:

| Record | E3 content | Readers / writer |
| --- | --- | --- |
| 0 (0x3D74, factory) | number/date bytes (+2..+0x13, differ from E2), ASCII "FFOIX     " at +0x1A, date-like bytes 07 11 18 06 17, marker 0x5C at 0x3DA1; bytes +0x2E/+0x2F (0x3DA2/0x3DA3) = seed constant (differs from E2) | `kwp_rdlid80_ecu_ident` 0x816 (+9..+0xD), `kwp_rdlid_prog_history` 0x89C, `boot_progrec_last_index` 0x78E, requestSeed 0xB02 |
| 1 (0x3DA4) | ASCII "FLINSECOS_" (E2 "pU-MOS(NXR)"), marker 0x5C at 0x3DD1 | written by `kwp_write_prog_record` 0xFCA; read by 0x89C, 0x78E |
| 2-7 (0x3DD4-0x3EF3) | erased | free slots |

Runs 0x3D76-0x3D87, 0x3D8E-0x3DA1, 0x3DA5-0x3DD3 (the remaining words were memref-credited).

### 8b. Boot CRC stamp 0x3EF4 (descriptor)

Record {u16 CRC **0x3229** (E2 0x2716), u16 range count **0x0001**, u32 start 0x00000000, u32 end 0x000036BD}, read by
`cks_bg_verify_step` 0x2810; CRC-16/A001 with init = word 0x3FE6 ("A0" = 0x3041), recomputed: match. Only the count
word 0x3EF6-0x3EF7 was unexplained. It is the boot-block integrity stamp, not a download-region descriptor.

### 8c. Identification strings 0x3F00-0x3FFF (string_id)

`kwp_rdlid_sw_ident` 0x9B0 (boot LIDs 0x9A-0x9C, level 0xFE) copies fixed fields (memcpy 0x714):

| Address | E3 ASCII | E2 | Use |
| --- | --- | --- | --- |
| 0x3F00, 0x3F10 | erased (0xFF) | same | LID 0x9A fields 1-2 |
| 0x3F20 | "FOIX    " | same | LID 0x9B field 1 |
| 0x3F50 | "S120151001AD" | "S120151001B0" | LID 0x9B field 2 |
| 0x3F74 | "S120161004A5" | "S120161004A2" | no reader found (low) |
| 0x3F80 | "S110140023A0" (this software) | "S110140011A0" | LID 0x9B field 3 |
| 0x3F8C | "877141290   " | "866050087   " | LID 0x9B field 4 |
| 0x3F98 | "07110018061734" | "06010015045113" | LID 0x9A field 3 |
| 0x3FA6 | "S120161004Z9" | same | LID 0x9C field 1 |
| 0x3FDA | "S120150040A0" | "S120150001A0" | LID 0x9C field 2 |
| 0x3FE6 | "A0" | same | boot CRC init word (pointer 0x110442) |
| 0x3FE8 | "111RE000" × 3 | "111RE100" × 3 | no boot reader (tool tag, low) |

The application routine 0x13D748 also reads 0x3F92/0x3F93 and 0x3FA2/0x3FA3 as 16-bit values (application scope).
Runs 0x3F20-0x3F27, 0x3F50-0x3F5B, 0x3F74-0x3F91, 0x3F95-0x3FA1, 0x3FA5-0x3FB1, 0x3FDA-0x3FE5, 0x3FE9-0x3FFF.

---

## Result

`python3 -I re/tools/ledger.py --ver e3` → 0 unexplained bytes in the boot region. All runs are boot tables read by
named boot code, code that the export did not decode, the programming records, the boot CRC stamp and the ID
strings.

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| Export-table slot 0x21A unexplained | E3 export missed the read at 0x1185EC | credited in E2 | ledger only | high |
| Code runs 0x1368.., 0x3384.., 0x3406.., 0x3670.., 0x369A.. | not decoded by the E3 export | decoded in E2 | ledger only; bytes identical | high |
| Programming records | record 0 fields differ, record 1 "FLINSECOS_", seed constant 0x3DA2/0x3DA3 differs | record 1 "pU-MOS(NXR)" | different programming history | high |
| Boot CRC stamp | 0x3229 | 0x2716 | follows the 973 changed bytes | high |
| ID strings | 0x3F50, 0x3F74, 0x3F80, 0x3F8C, 0x3F98, 0x3FDA, 0x3FE8 changed | | identification | high |
| Far pointers 0x24E / 0x262 | point at E3 header strings "…RE0004300…" | "…RE1001…" | none | high |
| Tables 0x200-0x3D7 | byte-identical | | none | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) |
| --- | --- |
| command-table entry = {match_key word, length/flags word, handler word}; keys like 0x019A, 0x0E00, 0x0881 | entry = {u8 match, u8 flags, u8 length, u8 0, u16 handler}; the "keys" were match byte + flags read as one word |
| 0x115C = flash program/erase, 0x0EDA = transferData, 0xBF8/0xCD4/0xD6A/0xFCA/0x10CA/0x1258 unnamed | 0x115C memory read (SID 0x35), 0xEDA flash write (SID 0x34 0x81/0x82), 0xBF8 sendKey, 0xCD4 flash-erase routine, 0xD6A flash CRC routine, 0xFCA programming record, 0x10CA security parameter word, 0x1258 RAM write (SID 0x3D) |
| 0x33F0 `kwp_key_buf6` builds a 6-byte key buffer | `lib_near_to_far`, a near→far address converter (22 bytes) |
| 0x2E18-0x2E2B is a branch of a "32-bit compare/subtract helper" | it is the program-range end check of `boot_addr_range_valid` 0x2DBA |
| 0x3D72 = "kwp_seed_helper mask constant 0x3F3F", 0x3DA2 = "far ptr 0x13F6 → kwp_get_seed arg" | 0x3D72 = security parameter word (SID 0x34/0x88); 0x3DA2/0x3DA3 = seed constant inside programming record 0 (purpose level only) |
| 0x3EF4 = download-region descriptor, 0x36BD = block-count limit, read by "tp_state_machine" | 0x3EF4 = boot CRC stamp {CRC, count, start, end}; 0x2810 = `cks_bg_verify_step` |
| 0x3FE6.. "RE1001" strings validated by 0x2810 | 0x2810 reads only the init word 0x3FE6 ("A0"); 0x3FE8.. has no boot reader |
| 0x24E points at "IRQ vector slot file 0x4C" | 0x11004C is inside the application header strings (program flash 0x110000 + 0x4C) |
