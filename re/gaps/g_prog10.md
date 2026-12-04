# Gap g_prog10 — program flash file 0x10000-0x10FFF (application header, vectors, OS and dispatch tables)

Scope: every unexplained run in program-flash file offsets 0x10000-0x10FFF (run-time
0x110000-0x110FFF). 24 runs, **1013 bytes**, all resolved. After this work **0 bytes remain
unexplained in scope** (`python -I re/tools/ledger.py`).

Most of these tables are reached by **base + index** (`[base + k*stride]`, `jmpi [r]`, far-call
`[tbl + 4i]`), so the individual entries never appear in `memrefs.tsv` and the ledger listed them
as unexplained even though the table bases are well documented. The embedded 32-bit far pointers
*are* in `memrefs.tsv` (dataref), which is why several descriptor runs are chopped into fragments.

File offset -> run-time: add 0x100000. 16-bit DPP form: program flash offset `off` in seg 0x11 is
`0x4000 + off` under DPP1=0x44 (so a code word `0x47xx` = 0x1147xx), and `0x11xxxx` far pointers
are stored little-endian offset-then-segment.

---

## 1. Application header 0x110000-0x110071 (header / string_id / descriptor)

```
10000  52 45 31 46 30 30 30 30 52 45 31 46 30 30 ff ff   "RE1F0000RE1F00".. 
10010  ba 2f                                              header word 0x2FBA (read by boot 0x002810)
10012  03 00                                              segment-table count = 3
10014  10 02 11 00  ff ff 11 00                           seg 0x11: start 0x110210  end 0x11FFFF
1001c  00 00 12 00  ff ff 12 00                           seg 0x12: start 0x120000  end 0x12FFFF
10024  00 00 13 00  ff ff 13 00                           seg 0x13: start 0x130000  end 0x13FFFF
1002c  ff ff ff ff                                        terminator / pad
10032  "RE1F0000RE1F00" "S120147031A0111" "RE100F000111F0" repeated id/version strings
```

- **0x10000-0x1000F `app_hdr_id`** (header): ASCII dataset identifier `RE1F0000` (Renault/Siemens
  software-id form), stored twice, padded with 0xFFFF. First bytes of the application image. The
  boot K-line transport state machine `tp_state_machine` 0x002810 reads the following header word
  @0x110010.
- **0x10012-0x1002B `app_segment_table`** (descriptor): a programming/download range table —
  `u16 count=3`, then three `{start_addr32, end_addr32}` pairs that exactly cover the three
  application flash segments 0x11/0x12/0x13 (0x110210..0x13FFFF). Terminated by 0xFFFFFFFF at
  0x1002C. This is the block list a reflash/checksum tool walks; it is not an OS table.
- **0x10030-0x1006F `app_hdr_strings`** (string_id): a run of ASCII identification strings
  (`RE1F0000`, `S120147031A0111`, `RE100F000111F0`) — software part number (S120147031A),
  application/calibration dataset ids. Informational; boot 0x002810 reads header word @0x110070.

Confidence: **high** for the segment table (addresses self-describe the three app segments); **med**
for the exact field meaning of the repeated strings (ASCII content is unambiguous, their individual
roles are by convention).

## 2. VIN trailer byte 0x110122 (string_id)

The 17-char VIN `X7LLSRAHH6H014386` lives at 0x110110-0x110120 (each byte referenced by the OBD
Mode-09 INFOTYPE-02 frame builders `diag_m09_vin_msg1..5` 0x124AF0/0x124B14/0x124B44/0x124B74/
0x124BA4, see b18.md). Immediately after it is a 3-byte trailer 0x110121-0x110123 = `88 42 5C`.
`kwp_svc_*` 0x122D1E reads 0x110123 and tests `== 0x5C` (a VIN-present sentinel) before returning
the VIN; 0x123406 (WriteDataByLocalId) also reads it. The lone unexplained byte **0x110122 = 0x42**
is the middle field of that trailer (count/checksum pair 0x110121-0x110122 ahead of the 0x5C
sentinel). Confidence **med** (role of the two non-sentinel bytes not pinned).

## 3. Interrupt-redirect vector table 0x110210 (pointer_table)

Base 0x110210; each slot is a 4-byte `JMPS seg,off` (opcode 0xFA). Most slots jump to real ISRs
(already classified as code). Three slots were unexplained:

| file | slot | bytes | target | meaning |
|---|---|---|---|---|
| 10210 | 0 | fa 13 3e de | JMPS 0x13DE3E | `reti` stub (vector 0) |
| 10228 | 6 | fa 11 28 02 | JMPS 0x110228 | **unused** vector -> itself (endless loop -> WDT reset) |
| 10238 | 10 | fa 11 38 02 | JMPS 0x110238 | **unused** vector -> itself (WDT reset) |

The self-jump is the standard "unused vectors jump to themselves" guard (os.md §1). Confidence
**high** (opcode + target decode directly).

## 4. RAM-test preserve boundary filler 0x110412 (padding)

Boot reset `FUN_0019f4` reads two preserve-top pointers for the power-on RAM test:
[0x110410]=0xE77E (external RAM top) and [0x110414]=0xFDF8 (internal RAM top). The word between
them, **0x110412 = 0xFFFF**, is unused filler (not referenced). Confidence **high**.

## 5. Boot->application far-pointer callback tables (pointer_table)

Two tables of 32-bit far pointers the boot block far-calls into the application (kwp subsystem,
os.md §1). Real targets are dataref; the **dummy `rets` stubs** were unexplained:

- **0x110416 table**, entry [8] @0x110436 = `&0x13DE38` (rets no-op). Head [0]=app init 0x118576.
- **0x110472 table** (18 entries), entries [7..9] @0x11048E = `&0x13DE38`, entries [16..17]
  @0x1104B2 = `&0x13DE3A`. 0x13DE38/0x13DE3A are shared `rets`/`reti` return stubs used to fill
  unused callback slots.

Confidence **high** (table bases documented in os.md; targets decode to known stubs).

## 6. Crank per-tooth scheduler tables 0x1104F2-0x1105FF (descriptor)

Walked by `isr_cc24_tooth_scheduler` 0x113000 (bank 0xFA14); see crank_isr.md §4. Function offsets
are 16-bit, segment 0x11.

- **0x1104F2-0x110503 crank pre-sync acquisition table**: word pairs `{check_fn_off, action_fn_off}`
  used during sync acquisition — 0x1130B0/0x1130CA (start T5/T4), 0x1130D4 (`sync_first_tooth`),
  0x113138 (`sync_check_teeth`), 0x1131EE (`sync_gap_search`), 0x113578/0x1135A0/0x1135A6
  (`sync_gained`/reset). `isr_trap5f_sync_reset` 0x1140C0 sets r8 = 0x44F4 (=0x1104F4). The word
  @0x1104F0 (0xF070) is a separately-referenced header read by 0x119E9C (dataref, already covered).
- **0x110504-0x110581 synced schedule table A**: 21 entries of 6 bytes `{tooth u16 (1..60),
  check_fn_off, action_fn_off}`. Key actions: tooth 1 gap-verify 0x11334E/0x113D0E; tooth 15/45
  `crank_segment_180` 0x1136E8 (RPM, cylinder counter); tooth 56 `sync_gap_arm` 0x1133DE/0x113E02.
- **0x110582-0x1105FF schedule table B** (teeth 61..120 / second revolution): 21 entries, same
  6-byte layout.

Confidence **med** (layout and tooth decode confirmed, function roles per crank_isr.md).

## 7. Injection / angle-event dispatch jump table 0x110608 (pointer_table)

16-bit code offsets (seg 0x11), targets 0x114552..0x117914. It is a shared dispatch array for
several angle/output state machines:
- `isr_cc25_inj_scheduler` 0x11453E: per-cylinder state list, `mov r8,0x4608/0x460A/0x460E` then
  `jmpi [r8]` (crank_isr.md §7: entries 0x1145A8/0x1146C0/0x1147D8/0x1148F0, one per cylinder).
- XP1 continuation dispatcher 0x114CEA: `mov r12,0x4612` -> default state 0x110612 (os.md §3.6).
- PWM-module ISR 0x1178D0: table @0x11069E (crank_isr.md line 197).

Unexplained entries (0x110614=0x4DC6, 0x110626=0x5382, and the tail 0x110634-0x1106A5) are states
not individually referenced by a direct `mov r8,#imm`. Confidence **med** (CC25 `jmpi` confirms it
is a code-offset dispatch table; not every state's trigger is traced).

## 8. OS scheduler tables 0x1106A6-0x11076D (pointer_table / data_table)

All documented in os.md §3; reached by base+index from `os_scheduler_loop` 0x11845E and `os_tick`
0x1182A8.

| range | name | layout | user |
|---|---|---|---|
| 0x1106A6-0x1106E9 | `os_task_table` | 17 far ptrs x4B (bit15 0x13866A .. bit0 0x138738, [16]=0x118090) | `[0x1106A6+4i]` |
| 0x1106EC(+1..3) @0x1106F0-0x1106FB | L1 alarm cbs | 0x1180BC(16ms),0x1180FE(64ms),NULL | os_tick |
| 0x1106FE(+1) @0x110702-0x110705 | L2 alarm cb | 0x1181C0 (512ms) | os_tick |
| 0x11070E-0x11074D | `os_job_table` | 16 far ptrs x4B (job0 0x138992..job8 0x138AA0, 9-15 dummy 0x138AAC) | `[0x11070E+4*id]` |
| 0x11074E-0x11076D | `os_prio_clear_mask` | 16x u16 0x7FFF,0xBFFF..0xFFFE | AND-clear dispatched task bit |

Only the fragments not covered by dataref far pointers of the L0/L1/L2 alarm tables fell in scope
(entry [0] of each alarm level and the count bytes 0x1106EA/0x1106FC/0x110706/0x11070C were already
dataref). Confidence **high** (os.md derives all of these from the dispatcher/tick asm).

## 9. On-chip CAN configuration and dispatch 0x11076E-0x1108A1

CAN stack = b13.md (controller 0xEF00, message objects 0xEF10+16n, XP0 vector 0x40).

| range | name | layout | user |
|---|---|---|---|
| 0x11076E-0x1107A9 | `can_msgobj_cfg_table` | 10x6B `{cal_cfg_ptr 0x2F9x, msgobj 0xEF10+16n, handler_off 0x47xx}` | CAN init / `can_hw_config` 0x11A422 |
| 0x1107AA-0x110847 | `can_obj_descriptors` | 16B/object records; handler-offset field at +0x0C (base 0x1107B8 used by `can_if_handler` 0x11A1EC `n*0x10+0x1107B8`); embeds RX-decoder far ptrs 0x11B43E-0x11B686 | `can_hw_config` 0x11A422, `can_if_handler` 0x11A1EC |
| 0x110848-0x110867 | `can_rx_handler_tbl` | 16x u16 seg-0x11 offsets (0x476E..0x47A4; 0x0000=inactive) | `can_hw_config` `[0x110848+2n]`; RX pollers `can_rx_poll_obj` 0x11A6C8 / `can_rx_poll_fifo` 0x11A71A base 0x11084A (`[r4+0x484A]`) |
| 0x110868-0x110887 | `can_prio_clear_mask` | 16x u16 0x7FFF..0xFFFE | `can_pop_highest_bit` 0x11A6A4 (select/clear highest pending RX object by leading-zero count; `[r4+0x4868]`) |
| 0x110888-0x11088F | pad | 8x 0x00 | reserved/alignment |
| 0x110890 / 0x110891 | `can_node_id` / pad | byte 0x05 / 0xFF | `can_nm_handler` 0x11AAAA, `can_lamp_*` 0x11BB34/0x11BB62 (dataref) |
| 0x110892-0x1108A1 | `can_app_cmd_jmp_tbl` | 8x u16 -> 0x11A9E6/0x11AA00/0x11AA12/0x11AA24/0x11AA46/0x11AA68/0x11AA88/0x11AA8C | `can_app_cmd_dispatch` 0x11A9D2: `cmp idx,#7; shl idx,#1; add #0x4892; mov r4,[r4]; jmpi [r4]` |

The run-time code at 0x11A9DE proves the 8-entry jump table at 0x110892 — this is the
command-dispatch table that **b13.md's open questions said "was not located in this batch"**. Its
handlers push CAN app opcodes (0x2B '+', 0x29 ')', 0x2A '*', etc.) into `can_app_sm_b` 0x11AF20 /
`can_nm_handler` 0x11AAAA / `can_app_sm_c` 0x11B1C2.

Confidence: **high** for the clear-mask table, the jump table (both decode from asm) and
`can_msgobj_cfg_table` layout; **med** for the 16-byte descriptor records (layout varies past object
5; field-level meaning per b13.md is med/low since no bus trace exists).

---

## Users referenced (function addresses)

boot 0x002810, boot reset 0x0019F4, isr_cc24_tooth_scheduler 0x113000, isr_trap5f_sync_reset
0x1140C0, isr_cc25_inj_scheduler 0x11453E, XP1 0x114CEA, PWM ISR 0x1178D0, ADEINT 0x1140D2,
os_scheduler_loop 0x11845E, os_tick 0x1182A8, can_hw_config 0x11A422, can_if_handler 0x11A1EC,
can_rx_poll_obj 0x11A6C8, can_rx_poll_fifo 0x11A71A, can_pop_highest_bit 0x11A6A4,
can_app_cmd_dispatch 0x11A9D2, can_nm_handler 0x11AAAA, diag VIN builders 0x124AF0 family,
kwp_svc 0x122D1E / 0x123406.

## Open questions

- `app_hdr_strings` (0x110030-0x11006F): exact split between software / hardware / calibration
  version fields is by convention, not traced to a reader (only boot word @0x110070 is referenced).
- VIN trailer 0x110121-0x110122 (`88 42`): count vs checksum vs supplier code — not pinned.
- Injection dispatch table 0x110608: per-state triggers past the 4 per-cylinder entries are not all
  traced; the array is shared with the XP1/PWM dispatchers.
- CAN 16B descriptor records past object index 5 (0x11080C+) use a shifted field layout; left at
  record granularity.
