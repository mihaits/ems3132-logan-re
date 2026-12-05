# Gap g_prog11a — program flash 0x11000-0x117FF, E3

Scope: every ledger run not covered by Ghidra code or direct memory references in program-flash file window
**0x11000-0x117FF** (run-time 0x111000-0x1117FF) of the E3 image `S110140023A`. Explanations:
`re/e3/ledger/explained_e3_port.tsv` (E2 entries ported by pattern) and `explained_e3_a2.tsv` (E3 analysis):
**20 entries, 2467 bytes** (the last entry, the RDLI source pool, runs on to 0x11AA9 in the g_prog11b window). The
E3 ledger reports **0 unexplained bytes**. Run-time = file + 0x100000; the 16-bit DPP1 form of file 0x11xxx is
0x5xxx (e.g. file 0x116C2 = pointer 0x56C2). File 0x11000-0x110FF is erased flash.

E3 layout change in this window: **0x111224-0x111501 (0x2DE bytes) is new CCP data**, so everything from the
diagnostic jump-table pool on moved up by +0x2DE..+0x2E4 compared with E2, and the session codes and KWP service
table (E2 0x1117F4/0x1117F8) now lie in the g_prog11b window (0x111AD8/0x111ADC). (high)

| Structure | E3 | E2 | Category |
| --- | --- | --- | --- |
| DTC attribute tables | 0x111100-0x111223 | same | data_table / descriptor / padding |
| **CCP tables (new)** | 0x111224-0x111501 | — | data_table / descriptor |
| diagnostic jump-table pool | 0x111502-0x1116AF | 0x111224-0x1113CD | pointer_table |
| ADC conversion descriptor | 0x1116B0-0x1116C1 | 0x1113CE-0x1113DF | descriptor |
| RDLI source pool | 0x1116C2-0x111AD7 | 0x1113E0-0x1117F3 | pointer_table |

Confidence high unless stated.

---

## 1. DTC / fault attribute tables 0x111100-0x111223 (byte-identical to E2)

Two fault-id spaces:
- **report id** (0x00..0x3B, 60 ids) of the second fault engine second fault engine (`dtc2_set_clear_fault` 0x129DAA report, 0x129EE4 self-test
  report, 0x129C66 cycle maturation, 0x129BCE adaptive clear; status words 0xFD8C.. and `diag_fault_flags`
  0xFDDA..);
- **DTC fault id** (0x00..0x24, 37 ids) of the OBD DTC engine (`dtc_report_fault` 0x134AFC, `dtc_monitor`
  0x134964; status words 0xFD98..).

| Run | Table | Content | E3 users |
| --- | --- | --- | --- |
| 0x11100-0x1113B | report id → chained DTC fault id (0xFF = none) | values 0x00..0x1D | 0x129DAA: `if (tbl[id] != 0xFF) dtc_report_fault(present, tbl[id], step)` |
| 0x1113C-0x11177 | report id → freeze-frame fault code | 0xA0..0xB2, 0xCE..0xD1, 0xB3..0xCB, 0x00, tail 0xF7..0xF0, 0xFA..0xF8 | 0x129DAA, 0x129EE4 → `dtc_freeze_frame_capture` 0x11FCB4 (Renault freeze frame 0xE6B7.., LID 0x90) |
| 0x11178-0x1119C | DTC fault id → status-word index 0..3 (into 0xFD98/9A/9C/9E) | 10 × 0, 9 × 1, 10 × 2, 8 × 3 | `dtc_monitor`, `dtc_report_fault`, `dtc_count_stored` 0x134D7E, `dtc_read_stored_list`, `dtc_pending_monitor_passed` |
| 0x1119D-0x111C1 | DTC fault id / scan slot → external (Renault) fault code byte | 0x21..0x26, 0x2B 0x2C 0x2A 0x2D, 0x28 0x29 0x27, 0x40..0x50, 0x02 0x04 0x01 0x03 0x11 0x12 0x10 | `dtc_report_fault` (→ active-code array 0xE72C), `dtc_confirm` 0x13533C (→ `dtc_freeze_frame_capture`), `dtc_scan_and_latch` 0x138E38 (→ `dtc_latched_code`) |
| 0x111C2-0x111E6 | DTC fault id → monitor type | 0x80 × 30 (counter), 0x40 × 4 (memory), 0x21 × 3 (sample-now) | `dtc_monitor`, `dtc_report_fault` |
| 0x111E7-0x11222 | `dtc_scan_list`: 30 × {u8 scan slot (→ 0x11119D), u8 report id (→ tables 0x11241C / 0x112458)} | report ids 02 03 04 05 06 08 09 0A 0B 30 10 11 12 17 18 19 1A 1B 1C 1E 1F 25 26 27 28 29 2A 2B 2C 2D | `dtc_scan_and_latch` 0x138E38: status `(&0xFD8C)[idx[id]] & mask[id]` |
| 0x11223 | 0xFF filler | padding | — |

The full per-fault list (P-codes, bits, MIL) is in `questions/q_kwp_app.md` §6.4. The E2 note that RAM pointer
0xE464 is parked on the sub-block 0x111170 (`= 0x5170`) is not confirmed: no `0x5170` immediate exists in the E2
or E3 disassembly (low).

## 2. CCP 2.1 tables 0x111224-0x111501 (new in E3)

Data of the CCP slave 0x120000-0x1211C2 (`fn_docs/b15.md`, `subsys/diag_comm_boot.md` §6). The ledger entries call
the code "record service, purpose not resolved"; the CCP analysis (findings_d / b15) resolves it.

| Run | Table | Layout / content | User | Conf |
| --- | --- | --- | --- | --- |
| 0x11224-0x11227 | default record 0x111224 | `55 02 02 17`; 0x5224 is the default pointer written into 7 words of each 16-byte ODT record (0x121030 `ccp_daq_odt_init`); 0x111225-0x111227 also serve as copy-list sources | 0x121030, 0x12106C | med |
| 0x11228-0x1124B | slave-ID copy list 0x111228 | 8 × {src16, len16} + {0,0}: 0x5225/1, 0x0016/6 (cal), 0x403A/6 (0x11003A header string), 0xB804/1 (resource availability), 0xB808/4, 0x000E/8 (cal), 0x4032/8 (0x110032 "RE043000"), 0x5226/2 | EXCHANGE_ID helper 0x12106C (fills 0xBF24-0xBF47) | med |
| 0x1124C-0x11269 | memory **write** permission table 0x11124C | 3 × 10 B {start32, end32, privilege u8, region flag u8}: 0x10FF32-0x10FF35, 0x10800E-0x10801D, 0x108000-0x10FFFF (calibration window, flag → page offset 0xC014/0xC016) | 0x12109A (DNLOAD) | high |
| 0x1126A-0x112AF | memory **read** permission table 0x11126A | 7 × 10 B: 0x10FF24-0x10FF47, RAM 0xC000-0xDFFF, 0xE000-0xE7FF, 0xF600-0xFDFF, 0x8000-0xFFFF, 0x108000-0x10FFFF, 0x110000-0x13FFFF; no match → 0xBC returned to the caller | 0x12109A (UPLOAD / DAQ) | high |
| 0x112B0-0x114AF | CRC-16/CCITT table 0x1112B0 | 256 × u16, poly 0x1021 (0x0000, 0x1021, 0x2042, ..); crc = (crc << 8) ^ T[(crc >> 8) ^ b], init 0xFFFF | BUILD_CHKSUM 0x12111E | high |
| 0x114B0-0x114CD | DAQ list descriptors 0x1114B0 | 6 × 6 B {ODT RAM base (0xB814, 0xB8B4, 0xB954, 0xB9F4, 0xBA94, 0xBB34), ODT count (10, 10, 10, 10, 10, 60), first PID (0x00, 0x10, 0x20, 0x30, 0x80, 0x90), u8, u8}; word 0x1114CE also read by 0x120FBE | GET_DAQ_SIZE 0x120A4A, SET_DAQ_PTR 0x120B86, DAQ engine 0x120EE8 / 0x12041E / 0x120AF4 | high |
| 0x114D0-0x114FB | RAM block list 0x1114D4 (tail of descriptor 5 at 0x1114D0-0x1114D3) | 9 × {base16, len16} + {0,0}: 0xB814/0xA0 ×5 (ODT blocks), 0xBB34/0x3C0, 0xBEF4/0x30 (DAQ list states), 0xB808/4, 0xB80C/2 | SET_S_STATUS STORE / RESUME: 0x11CECE / 0x11D0D4 program these blocks to flash through boot service 0x20E | med |
| 0x114FF-0x11501 | DAQ list numbers 0x1114FC = {0x01, 0x02, 0x03, 0x04, 0x1E, 0x1F} (last 3 bytes unexplained) | CCP list number → index 0..5 | `ccp_daq_list_index` 0x12114E | high |

## 3. Diagnostic jump-table pool 0x111502-0x1116AF (pointer_table, high / med)

16-bit code offsets OR-ed with segment 0x12 or 0x13; several jump tables share one block (runs 0x11502-0x115FF,
0x11600-0x11601, 0x11604-0x116AF). E3 bases and users:

| Base | User | Note |
| --- | --- | --- |
| 0x111502 | `ccp_cro_process` 0x12007A | **new**: CCP command codes 0x01..0x23 |
| 0x111558 | `kwp_svc_read_data_by_lid` 0x12239C | RDLI status 0-4 |
| 0x111562 | `obd_resp_continue` 0x123922 | pager states 1..0x11 (E3: + Mode 07, INFOTYPE 06 retry) |
| 0x111584 | `obd_mode02_read_freeze_frame` 0x123D8E | Mode 02 PIDs 00..0D |
| 0x1115A0 / 0x1115AE / 0x1115BE | `diag_mode09_vehicle_info` 0x12419E / VIN 0x1241FA / CALID 0x12430E | Mode 09 |
| 0x111602 | `knk_chip_param_calc` 0x12EB74 | |
| 0x11160C / 0x111616 | `lam_state_machine` 0x130026 | |
| 0x111620 / 0x111650 | actuator test 0x132CB8 / 0x132DD4 | |
| 0x111680 / 0x111696 | `lamp_fault_priority_a` 0x138F42 / `_b` 0x13904C (segment 0x13 offsets) | ends `80 FF 00 00` |

The E2 Mode-01 PID jump table is gone: E3 Mode 01 uses a compare chain (0x123A52). (high)

## 4. ADC conversion descriptor 0x1116B0-0x1116C1 (descriptor, med)

18 bytes `42 2A 44 2A AE 56 AC 56 01 08 02 01 ..`, passed as 0x56B0 by `ac_pressure_read` 0x11EE2C to the generic
converter (axis pointers cal 0x2A42/0x2A44, sub-pointers 0x56AE/0x56AC, control bytes 01 08 02 01). E2 0x1113CE
(axis cal 0x2524/0x2526). Exact field split not traced (med).

## 5. RDLI source pool 0x1116C2-0x111AD7 (pointer_table, high)

Backing store of ReadDataByLocalIdentifier: each 2-byte entry is a source byte address (cal < 0x4000, program
0x4000-0x7FFF, RAM ≥ 0xC000); the record table 0x111B24 (g_prog11b §2) gives each LID's pointer and length;
`kwp_rdli_emit_block` 0x1222DA emits one byte per entry. `kwp_read_id_block_53e0` 0x122090 fixes the pool start
(r13 = 0x56C2, LID 0x80, 0x18 entries). **0x56C0** (word 0x1116C0 = 0x0000) is the pad/null sentinel. The pool
runs 0x116C2-0x11AA9 (this window and beyond) and 0x11AAC-0x11AD7 (g_prog11b); 0x111AAA is also read by the CCP
helper 0x120B86 (med). Every LID's entries with E3 addresses and units: `questions/q_kwp_app.md` §4.2.

---

## Result

`python3 -I re/tools/ledger.py --ver e3` → 0 unexplained bytes in 0x11000-0x117FF. Lower confidence only for the
field split of the ADC descriptor 0x1116B0, the CCP default record / copy list semantics, and the E2 pointer park
0x5170.

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| DTC attribute tables 0x111100-0x111223 | identical bytes and addresses | same | none | high |
| Users of the DTC tables | 0x129DAA, 0x129EE4, 0x134964, 0x134AFC, 0x13533C, 0x138E38 | 0x12A1A4, 0x13462E, 0x134504, 0x13835A | relocation | high |
| CCP tables | 0x111224-0x111501 | — | new CCP slave | high |
| Jump-table pool | 0x111502-0x1116AF, adds CCP / Mode 07 / INFOTYPE 06 entries, no Mode 01 table | 0x111224-0x1113CD | relocation + new states | high |
| ADC descriptor | 0x1116B0 (axes cal 0x2A42/0x2A44) | 0x1113CE (cal 0x2524/0x2526) | relocation | high |
| RDLI pool | 0x1116C2-0x111AD7, sentinel 0x56C0 | 0x1113E0-0x1117F3, sentinel 0x53DE | relocation; LID 0xAA + 1 entry | high |
| Session codes / service table head | moved to the g_prog11b window (0x111AD8 / 0x111ADC) | 0x1117F4 / 0x1117F8 in this window | relocation | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) |
| --- | --- |
| `dtc_scan_and_latch` reads status words at 0xFD90 indexed by table 0x112132 | correct for E2; the second fault engine has two word arrays: live 0xFD90.. (E3 0xFD8C..) and `diag_fault_flags` 0xFDDA.. (used by the adaptive clear) |
| RAM pointer 0xE464 parked on 0x111170 (`= 0x5170`) | not found as an immediate in either disassembly (low; probably a decompiler artefact) |
| the pool 0x111224-0x1113CD backs only three jump tables (0x52CC, 0x52DC, 0x530A) | it backs at least the RDLI status, OBD pager, Mode 01 (E2 only), Mode 02, Mode 09, VIN/CALID, knock, lambda, actuator and lamp tables (E3 list in §3) |
