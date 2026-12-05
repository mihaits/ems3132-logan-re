# Byte-coverage gap `g_prog11b` — program flash 0x11800-0x11FFF, E3

Static, read-only analysis of the E3 image `S110140023A`. File offsets unless written as run-time `0x11xxxx`
(= file + 0x100000) or RAM. This closes every ledger run in file window **0x11800-0x11FFF** (run-time
0x111800-0x111FFF). Explanations: `re/e3/ledger/explained_e3_a2.tsv`, `re/e3/ledger/explained_e3_port.tsv`,
`re/e3/ledger/explained_e3_port.tsv`: **23 entries, 1492 bytes** (the last one, the fault reaction table, runs on to file
0x12129). The E3 ledger reports **0 unexplained bytes**.

The window is data only: the tail of the RDLI source pool, the **application KWP2000 tables** (sessions, service
table, RDLI records, per-service sub-tables, I/O-control map, LID ranges, memory windows), the **OBD service
table**, shared bit-mask / axis tables and the output-stage **fault reaction table**.

E3 layout change: the KWP block starts 0x2E4 higher than in E2 (E2 0x1117F4 → E3 0x111AD8) because of the new CCP
tables in g_prog11a; the OBD table has one more entry, so the following tables moved +0x2EA. The E2 sensor
descriptors, I/O descriptor pool and NVM descriptor tables of this window are now above 0x112000 (g_prog12).
(high)

16-bit pointers use DPP1 = 0x44: 0x4000-0x7FFF → file 0x10000 + (v − 0x4000), e.g. 0x5B24 → 0x111B24.

---

## 1. RDLI source pool tail 0x111AAC-0x111AD7 (pointer_table, med)

End of the pool 0x1116C2-0x111AD7 (g_prog11a §5): 0x56C0 pad entries, the LID 0x82 sources 0x2A61/0x2A60 and
0xE09F..0xE0AF. 0x111AAA is also read by the CCP helper 0x120B86 (med).

## 2. KWP2000 application tables 0x111AD8-0x111D53 (high)

| Run | Table | Layout | Content (E3) | User |
| --- | --- | --- | --- | --- |
| 0x11AD8-0x11ADB | session codes 0x111AD8 | 4 × u8 | C0 B0 A0 80 | `kwp_find_session_subfn` 0x122194 |
| 0x11ADE-0x11AE1, 0x11AE4-0x11B23 | service table 0x111ADC | 12 × 6 B {SID, access, far handler} | 10→0x122324, 11→0x122D3A, 14→0x122CAE, 21→0x12239C, 2C→0x1226AE, 30→0x122FD6, 31→0x122E0C, 32→0x122F1C, 3B→0x122B0C, 3D→0x122A2A, 3E→0x1220E2, 82→0x1220BE; access bytes as E2 | `kwp_find_service` 0x12214A, `kwp_service_dispatch` 0x121F6E |
| 0x11B26-0x11B29, 0x11B2D-0x11BE3 | RDLI record table 0x111B24 | 32 × 6 B {LID, access, len u16, pool pointer u16} | LIDs 81, E0, E1, 80, A0-AF, BD, C6, C7, 90-97, 82; LID 0xAA len 13 | `kwp_rdbli_find` 0x1221C2, `kwp_rdli_case0_read` 0x122424 |
| 0x11BE6-0x11BEB | WDLI sub-table 0x111BE4 | 2 × 8 B {id, type, mask, 0, far handler} | 0x81 → 0x12319E, 0xD1 → 0x12E2CC | `kwp_svc_write_data_by_lid` 0x122B0C, `kwp_wdli_check_mode` 0x122270 |
| 0x11BF6-0x11BFB, 0x11C04-0x11C13 | ECUReset sub-table 0x111BF4 | 4 × 8 B | 0xFF → 0x138C28, 0x80 → 0x138C64, 0x82 → 0x138C52, 0x83 → 0x138C8E | `kwp_svc_ecu_reset` 0x122D3A |
| 0x11C16-0x11C1D, 0x11C22-0x11C23, 0x11C28-0x11C4F | StartRoutine sub-table 0x111C14 | 6 × 10 B {RID, b1, flags, mask, 0, 0, far handler} | A0 → 0x1231A2, A1 → 0x1232CC, A3 → 0x12336C, A4 → 0x12340A, A2 → 0x1234C8, A6 → 0x123576 | `kwp_svc_start_routine` 0x122E0C |
| 0x11C52-0x11C57 | StopRoutine sub-table 0x111C50 | 1 × 8 B | A0 → 0x123254 | `kwp_svc_stop_routine` 0x122F1C |
| 0x11C5B, 0x11C60-0x11CFF | I/O-control map 0x111C58 | 42 × 4 B {LID, 0, descriptor pointer} | LIDs 0x80-0xA8, 0xB5 → actuator descriptor pool 0x1121B0-0x11222B (g_prog12) | `kwp_svc_io_control` 0x122FD6 |
| 0x11D03-0x11D53 | LID ranges 0x111D00 + RAM windows 0x111D0C | 6 × {min, max}; 9 × {base u32, len u32} | {80,80} {82,82} {90,9F} {A0,CF} {E0,E1} {81,81}; 0xE000+0x5D0, 0xE62E+0x150, 0xE780+0x14, 0xE7AC+0x14, 0xE7C0+0x40, 0xEF00+0x100, 0xF686+0x4F4, 0xFD10+0xE8, 0xFDFA+4 | `kwp_rdbli_find`; `diag_mem_range_check` 0x11FE40 (r15 = 0) |

## 3. Flash windows and OBD service table 0x111D54-0x111DA9 (high)

| Run | Table | Content | User |
| --- | --- | --- | --- |
| 0x11D54-0x11D73 | flash windows 0x111D54, 4 × {base u32, len u32} | 0x108000+0x0E, 0x10805E+**0x3F22** (E2 0x2DA2: readable calibration grows to 0x10BF7F), 0x110000+0x0E, 0x1104F0+0x2FB10 | `diag_mem_range_check` 0x11FE40 (r15 = 1) |
| 0x11D74-0x11DA9 | OBD service table 0x111D74, **9** × 6 B {SID, min length, far handler} | 01→0x123A52, 02→0x123D8E, 03→0x123F08, 04→0x123F4E, 06→0x123F7E, **07→0x124158**, 09→0x12419E, 3E→0x1220E2, 82→0x1220BE | `obd_service_dispatch` 0x123860 |

The windows hold real values in E2 and E3: WriteMemoryByAddress and DDLI 0xE1 are usable inside them.

## 4. Bit-mask table and shared u8 axes 0x111DAA-0x111DE7 (data_table, high data / med roles)

```
111daa: 80 40 20 10 08 04 02                 bit masks (bit 7 .. bit 1)
111db1: 20 20 20 10 10 20 20 40              step bytes, used with pointer 0x5DAD (r13)
111db9: 0b | 00 10 20 30 40 60 80 a0 c0 e0 ff         11-point axis
111dc5: 09 | 00 20 40 60 80 a0 c0 e0 ff               9-point axis
111dcf: 11 | 00 10 20 .. e0 f0 ff                     17-point axis
111de1: 05 | 00 40 80 c0 ff                           5-point axis
```

Pointers 0x5DAC/0x5DAD (r13) and 0x5DC5/0x5DCF/0x5DE1 (r12) are passed to the interpolation library by many
modules: `obd_calc_pid04_load` 0x1239BE (0x1239D6), lambda code 0x13079C-0x1309E0, sensor code 0x139636,
0x13C372-0x13C3C2, fuel 0x13A028, 0x13AE66-0x13B5EA, 0x13CBAA, 0x13D156. The unexplained runs 0x11DAA-0x11DAB,
0x11DAE-0x11DB0, 0x11DB4 and 0x11DE3-0x11DE7 are elements of these tables. E2 equivalent 0x111ABC-0x111AFD.

## 5. Output-stage fault reaction table 0x111E2C-0x112129 (data_table, high structure / med fields)

Run 0x11E2C-0x12129 (766 bytes, same size as E2 0x111B42-0x111E3F + first converter descriptor). 22 records of
0x22 bytes:

| Off | Len | Field |
| --- | --- | --- |
| +0 | 2 | select / enable word |
| +2 | 2 | output mask (channel bit) |
| +4..+0x14 | 2 each | pointers to condition / status words (relocated E3 flags 0xF8xx / 0xFDxx) |
| +0x16 | 2 | fault id reported to the second fault engine (0x129DAA) |
| +0x18.. | 2 each | set / clear targets and bit index |

Walked by `dtc_scan_init` 0x12830E, `dtc_scan_publish` 0x128378 and `fault_react` 0x1283C4
(E2 `out_fault_apply` 0x12875C / `fault_react` 0x1287A8). Field meaning past +0x18 is partly decoded (med).

---

## Users (E3 function index)

`kwp_find_session_subfn` 0x122194 · `kwp_find_service` 0x12214A · `kwp_service_dispatch` 0x121F6E ·
`kwp_rdbli_find` 0x1221C2 · `kwp_rdli_case0_read` 0x122424 · `kwp_svc_write_data_by_lid` 0x122B0C ·
`kwp_svc_ecu_reset` 0x122D3A · `kwp_svc_start_routine` 0x122E0C · `kwp_svc_stop_routine` 0x122F1C ·
`kwp_svc_io_control` 0x122FD6 · `diag_mem_range_check` 0x11FE40 · `obd_service_dispatch` 0x123860 ·
`dtc_scan_init` 0x12830E · `dtc_scan_publish` 0x128378 · `fault_react` 0x1283C4.

## Open questions

- Per-field meaning of the reaction-table records past +0x18 (med).
- Exact role of the step bytes 0x111DB1-0x111DB8 used with pointer 0x5DAD (axis step / shift table, med).

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| KWP tables | 0x111AD8-0x111D53 | 0x1117F4-0x111A6F | +0x2E4, same contents (handlers relocated; RDLI LID 0xAA 13 bytes) | high |
| Flash window 2 | length 0x3F22 | 0x2DA2 | larger readable calibration window | high |
| OBD table | 0x111D74, 9 entries (Mode 07) | 0x111A90, 8 | Mode 07 | high |
| Bit-mask / axes | 0x111DAA-0x111DE7 | 0x111ABC-0x111AFD | +0x2EE.. relocation, same bytes | high |
| Reaction table | 0x111E2C | 0x111B42 | relocation, flag pointers relocated | high |
| Sensor descriptors, I/O descriptor pool, DTC routine array, NVM descriptors | now 0x112132-0x11227F (g_prog12) | 0x111E48-0x111F95 (this window) | relocation | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) |
| --- | --- |
| permitted flash regions `{10805E,2DA2}{110000,0E}{1104F0,2FB10}{…}` | 4 windows starting with {0x108000, 0x0E}: {0x108000,0x0E} {0x10805E,0x2DA2} {0x110000,0x0E} {0x1104F0,0x2FB10} |
| the 4-pointer array 0x111F3E {0x13835A ×2, 0x138464, 0x13856E} holds the NVM group save/restore routines | they are `dtc_scan_and_latch` ×2, `lamp_fault_priority_a`, `lamp_fault_priority_b` (DTC / MIL evaluation), called by 0x137494 in E3 (E3 array 0x112228) |
| the OBD table at 0x111A90 is a "positive-response / session dispatch" (`kwp_resp_dispatch`) | it is the OBD-II service table of `obd_service_dispatch` |
| access byte checked by `kwp_perm_check` 0x1241C0 | the session part is checked by `kwp_session_permitted` (E2 0x122A74); 0x1241C0 is the immobilizer gate (quarantined) |
