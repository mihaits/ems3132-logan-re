# Gap g_boot — unexplained bytes in the boot block (file 0x0000–0x3FFF)

Byte-coverage closure for the boot block. Every unexplained run from `re/e2/ledger/unexplained.tsv`
in region `boot` is accounted for below. File offsets; run-time boot address = file offset (the
block is mapped at both 0x000000 and 0x100000). Confidence tags: high = code shows it directly.

Summary of what the "unexplained" runs turned out to be:

| Kind | Runs | What |
| --- | --- | --- |
| far-pointer table slots | 0x226–0x23D | spare/stub entries of the boot far-ptr table at 0x200 |
| isolated far pointers | 0x24E, 0x262 | two unused far-pointer constants in the erased 0x240–0x270 gap |
| KWP command table | 0x27A–0x369 | 6-byte service-parameter entries |
| dispatch / state tables | 0x36A–0x3D7 | service→subtable map, K-line init jump table, ASC0 rx/tx state tables |
| undecoded code | 0x13F2–0x142F, 0x2E18–0x2E2B, 0x33F0–0x3405 | real C167 code Ghidra failed to disassemble |
| RETI stubs | 0x368C/90/94/98 | interrupt-return stubs in a trampoline block |
| ECU-id / descriptor records + ASCII strings | 0x3D76–0x3FFF | readEcuIdentification data and download-region descriptor |

---

## 1. Boot far-pointer table @ 0x200 (high)

A table of 4-byte far pointers `{offset word, segment word}` that lets the **application** (segment
0x11…) far-call helper routines that physically live in the **boot block** (segment 0x00). The
application functions load `off`/`seg` as a word pair and `calls`/`jmpi` through them.

Layout (entry n at 0x200 + ... , little-endian, segment word = 0x0000 for all):

| file | offset→target | caller (ref) |
| --- | --- | --- |
| 0x202 | 0x323E boot_main_loop | — |
| 0x206 | 0x2810 tp_state_machine | 0x11846E |
| 0x20A | 0x269C | 0x13DE18 |
| 0x20E | 0x24CC | 0x13DDE4 |
| 0x212 | 0x1E0C kline_init_sm | 0x11BC96 |
| 0x216 | 0x1DF2 | 0x11BCA8 |
| 0x21A | 0x1D78 kline_io_setup | 0x118576 |
| 0x21E | 0x1DA6 kline_io_setup2 | 0x13DC1E |
| 0x222 | 0x3230 | 0x13DC7C |
| **0x226** | **0x33D0 (rets stub)** | — (unreferenced) |
| **0x22A** | **0x33D0 (rets stub)** | — |
| 0x22E | 0x2BD2 crc16_a001 | 0x1192B0, 0x1197E0 |
| **0x232** | **0x33D2 (byte-clear stub)** | — |
| **0x236** | **0x33D2** | — |
| **0x23A** | **0x3F28** | — |

Most entries are caught by the memref scanner (they are read at fixed offsets); the **bold** ones
are not statically referenced and show up as the unexplained runs **0x226–0x22D** and
**0x232–0x23D**. `0x33D0` = a lone `rets` (do-nothing stub); `0x33D2` = a 3-instruction routine that
writes 0 through a far pointer; `0x3F28` lies in erased flash (the slot is a spare).
Category: **pointer_table**.

### Two isolated far pointers (0x24E, 0x262) — unused_constant

After the table, the region 0x23E–0x279 is mostly erased (0xFF). Two 4-byte far pointers sit in it:

- **0x24E**: `4C 00 11 00` = `{off 0x004C, seg 0x0011}` → 0x11004C, which is **IRQ vector slot** file
  0x4C (a `JMPS 0x11,0x025C`).
- **0x262**: `1E 80 10 00` = `{off 0x801E, seg 0x0010}` → 0x10801E, inside the calibration copy of the
  `"…111RE1001…"` ID string.

Neither is referenced by any instruction or memref (xref empty). They are spare/unused far-pointer
slots. Category: **unused_constant**.

---

## 2. KWP2000 boot command table @ 0x27A (high)

6-byte records, little-endian: `{ match_key (word), length/flags (word), handler_ptr (word) }`.
(The subsys/diag_comm_boot.md §3 draft listed the field order as handler-first; the bytes show
**key, len, handler**.) ~40 records, 0x27A → 0x369. The handler offsets match the known boot KWP
handlers exactly:

| match_key | len | handler | role |
| --- | --- | --- | --- |
| 0x0080 | 2 | 0x0816 | FUN_000816 (param read) |
| 0x00F0–0x00FF | 2 | 0x089C | kwp_rw_param (EEPROM-page param rd/wr) |
| 0x019A–0x019C | 2 | 0x09B0 | kwp_handler_9b0 (readEcuIdentification LIDs) |
| 0x0E00 / 0x0A00 | 0 | 0x135E | default → NRC 0x12 (subFunctionNotSupported) |
| 0x0081 / 0x00FD | 2 | 0x0B02 | kwp_security_access (SID 0x27) |
| 0x0082 / 0x00FE | 6 | 0x0BF8 | kwp_handler_bf8 |
| 0x0881 | — | 0x0CD4 | handler_cd4 |
| 0x0082 | 3 | 0x0D6A | handler_d6a |
| 0x01FA | 3 | 0x0E06 | kwp_checksum_routine (RoutineControl) |
| 0x0882 / 0x0881 | 8 | 0x0EDA | transferData / download |
| 0x0083 | 0x38 | 0x0FCA | handler_fca |
| 0x0088 | 0xA | 0x10CA | handler_10ca |
| 0x0080 | 6 | 0x115C | flash program/erase (AM29F200) |
| 0x0E00 | 0 | 0x1258 | handler_1258 |
| 0x0600 | 0x100 | 0x133C, 0x134E | start/stop sub-handlers |

Covered as unexplained runs **0x27A–0x2AE**, **0x2B1–0x2FE**, **0x301–0x369** (two 2-byte holes at
0x2AF and 0x2FF are memref false-positives). Category: **data_table**.

## 3. Service→sub-table map @ 0x36A (high)

8 records × 6 bytes, `{ service_id (byte), length/flag (byte), subtable_off (word), subtable_seg
(word=0) }`. Walked by **FUN_0004B8** (`r4=0x36A`, stride 6, 8 iterations, compares byte[r4] to the
received SID at RAM 0xFC1D; on a match it `exts`-reads the far pointer and sets DPP0=0x42). Maps a
KWP service id to the first entry of its group inside the 0x27A command table:

| sid | KWP service | → entry in 0x27A table |
| --- | --- | --- |
| 0x21 | readDataByLocalId | 0x027A |
| 0x27 | securityAccess | 0x02F8 (key 0x0081 → 0xB02) |
| 0x31 | routineControl | 0x0316 |
| 0x34 | requestDownload | 0x032E (key 0x0882 → 0xEDA) |
| 0x35 | requestUpload | 0x034C (key 0x0080 → 0x115C) |
| 0x3D | writeMemoryByAddress | 0x0358 (0x0E00 → 0x1258) |
| 0x82 | (ISO stopComms-class) | 0x035E |
| 0x3E | testerPresent | 0x0364 |

FUN_0004B8 is called by FUN_000416 ← kline_init_sm 0x1E0C. Part of unexplained run **0x36C–0x3C5**
(record 0's sid+flag at 0x36A–0x36B is memref-covered). Category: **pointer_table**.

## 4. K-line init state jump table @ 0x39A (high)

16 words, indexed by `kline_init_state` (RAM 0xFC5D, clamped ≤0x0F) in **kline_init_sm 0x1E0C**
(`0x1E1E: shl r4,#1; add r4,#0x39A; mov r4,[r4]; jmpi [r4]`). Targets are all inside
kline_init_sm's body: 0x1E30, 0x1E7C, 0x1E94, 0x1F14, 0x20E6, 0x20FA, 0x211A, 0x213A, 0x2168,
0x21C6, 0x21F2, 0x2214, 0x2252, 0x229C, 0x23A0, 0x23B6. Part of run **0x36C–0x3C5**.
Category: **pointer_table**.

## 5. ASC0 rx / tx state tables @ 0x3BA and 0x3C8 (high)

- **rx table @ 0x3BA** — 7 words, indexed by `asc0_rx_state` (RAM 0xFC66, clamped ≤6) in
  **asc0_rx_isr 0x3406** (`mov r3,[r3+#0x3BA]; calli [r3]`): 0x3428, 0x343E, 0x3452, 0x345E, 0x3474,
  0x3504, 0x35A8. (0x3474 = asc0_rx_hdr, 0x3504 = asc0_rx_data.) Run **0x36C–0x3C5** tail
  (last word memref-covered).
- **tx table @ 0x3C8** — 8 words, indexed by `asc0_tx_state` (RAM 0xFC67, clamped ≤7) in
  **asc0_tx_isr 0x35AA** (`mov r3,[r3+#0x3C8]; calli [r3]`): 0x35CC, 0x35D4, 0x35EC, 0x3600, 0x3626,
  0x363A, 0x3646, 0x3670. Run **0x3C8–0x3D5** (first/last words memref-covered).

Category: **pointer_table**.

---

## 6. Undecoded C167 code (high that it is code, not data)

Three ranges are genuine code that Ghidra marked `none` in `coverage_ghidra.tsv` (the decompiler
produced `size 1` stubs). The symbol names come from the existing project database.

- **0x13F2–0x142F — kwp_get_seed** (security-access seed generator). Called by kwp_security_access
  0xB02 as `kwp_get_seed(0x13F6)`; returns the 4-byte seed into 0xFC1F–0xFC22. Starts with the push
  prologue `88 c0 88 90 88 80` (`mov [-r0],…`). Boundary: documented at purpose/in/out level only;
  the seed/key algorithm is **not** derived here.
- **0x33F0–0x3405 — kwp_key_buf6**. Builds the 6-byte buffer that `kwp_key_algo` 0x1714 runs
  `crc16_a001` over twice. Inputs: normalised seed words; output: 6-byte buffer. Boundary: purpose
  only, no algorithm derivation.
- **0x2E18–0x2E2B** — an alternate branch of the boot arithmetic helper **FUN_002DBA** (a
  32-bit compare/subtract-with-borrow routine; the decoded path 0x2E2C onward is attributed to
  FUN_002DBA). The `jmpr cc_C,0x2E2C` at 0x2E08 skips over this block in one path, so Ghidra never
  decoded it; it ends in `cb 00` (`ret`).

Category: **other**.

## 7. RETI stubs in the ISR trampoline block 0x368A–0x3699 (high)

Disassembly of 0x368A–0x369A:

```
00368a: jmpr  cc_UC,0x369a      ; 0d 07
00368c: reti                    ; fb 88   <- unexplained run
00368e: jmpr  cc_UC,0x369a      ; 0d 05
003690: reti                    ; fb 88   <- unexplained run
003692: jmpr  cc_UC,0x369a      ; 0d 03
003694: reti                    ; fb 88   <- unexplained run
003696: jmpr  cc_UC,0x369a      ; 0d 01
003698: reti                    ; fb 88   <- unexplained run
00369a: mov   0xfe06,#0x3 …      ; common handler tail
```

`0xFB 0x88` is the C167 **RETI** opcode (cf. the real `reti` Ghidra decoded at 0x3688). The four
`jmpr` instructions all branch to the common tail at 0x369A, so the interleaved RETI words are
dead/placeholder interrupt-return stubs that the decoder's chosen alignment stepped over. Decomp
labels nearby 2-byte entries `isr_vec_02`@0x368A … `isr_vec_04`@0x368E. Runs **0x368C, 0x3690,
0x3694, 0x3698**. Category: **other**.

---

## 8. ECU identification and download-region data 0x3D72–0x3FFF (high)

### 8a. Descriptor records 0x3D72–0x3DD3 (descriptor)

Structured records read by the boot KWP parameter/identification handlers **FUN_000816**,
**kwp_rw_param 0x89C**, **kwp_security_access 0xB02**, **kwp_handler_bf8 0xBF8**, and app code
(`mov r8,#0x3DA4` at 0x101E, etc.). They mix small LE pointers/dates with ASCII:

- 0x3D72 `3F 3F` (0x3F3F — the `kwp_seed_helper` mask constant), 0x3D74 `82 00`.
- 0x3D76 `"H72"` 0x0C `"001"`, then 0x82 00, ptr 0x6332, 0x80 00, 0xF0E1.
- 0x3D8C word 0x0077, ASCII `"FOIX     "`, date `06 01 15 04`, 0x5C51.
- 0x3DA2 far ptr **0x13F6** (→ kwp_get_seed arg), `"001"`, 0xF0E1, 0x05F0 0xFFE0, 0x0082, 0x9536,
  ASCII `"pU-MOS(NXR)"`, date `06 02 08`, `23 05 5C35 5B`.

Runs **0x3D76–0x3D87**, **0x3D8E–0x3DA1**, **0x3DA5–0x3DD3** (interior pointer words are
memref-covered). Category: **descriptor** (embedded string_id).

### 8b. readEcuIdentification string pool 0x3F00–0x3FB1 (string_id)

**kwp_handler_9b0 0x9B0** copies fixed ASCII fields into the response buffer (memcpy at 0x714) by
local identifier:

| LID | fields (file @, length) | ASCII |
| --- | --- | --- |
| 0x9A | 0x3F00/16, 0x3F10/16, 0x3F98/14 | (0x3F00/10 erased) … `"0601001504 5113"` |
| 0x9B | 0x3F20/8, 0x3F50/12, 0x3F80/12, 0x3F8C/12 | `"FOIX "`, `"S120151001B0"`, `"S110140011A0"`, `"866050087"` |
| 0x9C | 0x3FA6/12, 0x3FDA/12 | `"S120161004Z9"`, `"S120150001A0"` |

(`"S110140011A"` is this image's software id, per FIRMWARE.md.) App code 0x13CB36 also reads
0x3F92/0x3FA2. Runs **0x3F20–0x3F27, 0x3F50–0x3F5B, 0x3F74–0x3F91, 0x3F95–0x3FA1, 0x3FA5–0x3FB1,
0x3FDA–0x3FE5**. Category: **string_id**.

### 8c. Download-region descriptor 0x3EF4 (descriptor)

`{ 0x2716, 0x0001, 0x00000000, 0x36BD, 0x0000 }`, read by **tp_state_machine 0x2810** (refs @0x3EF4,
0x3EF8/FA, 0x3EFC/FE). 0x36BD is the block-count limit checked against `DAT_00FC84` in the download
loop; the 0x0000-0000 is the download target base. Only the `0x0001` word (run **0x3EF6–0x3EF7**) was
unexplained. Category: **descriptor**.

### 8d. Application signature strings 0x3FE6–0x3FFF (string_id)

ASCII `"A0"` then `"RE1001"` repeated (`…111RE1001111RE1001111RE100`). `"RE1…"` is the application
header tag (FIRMWARE.md: app header "RE1F…"); **tp_state_machine 0x2810** reads 0x3FE6/E7 to validate
a downloaded block. Run **0x3FE9–0x3FFF**. Category: **string_id**.

---

## Result

After adding `explained_g_boot.tsv`, **0 bytes remain unexplained in the boot block** (file
0x0000–0x3FFF); see the re-run of `re/tools/ledger.py`. All runs resolved to: pointer/dispatch/state
tables consumed by named boot code, the KWP service tables, three Ghidra-undecoded code bodies
(kwp_get_seed, kwp_key_buf6, a branch of FUN_002DBA), four RETI stubs, and the ECU-id / download
descriptor + ASCII string pool.
