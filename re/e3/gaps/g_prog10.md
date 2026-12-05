# Gap g_prog10 — program flash file 0x10000-0x10FFF (application header, vectors, OS, CAN1/CAN2 tables), E3

Scope: every ledger run that Ghidra code and direct memory references did not cover in program-flash file
0x10000-0x10FFF (run-time 0x110000-0x110FFF) of the E3 image `S110140023A`. Explanations are in
`re/e3/ledger/explained_e3_a2.tsv` (E3 analysis) and `re/e3/ledger/explained_e3_port.tsv` (E2 entries ported by pattern):
**46 entries, 1458 bytes**; the E3 ledger reports **0 unexplained bytes** in scope. File offset + 0x100000 =
run-time address.

Most of these tables are reached by base + index (`[base + 4i]`, `jmpi [r]`), so their entries never appear in
`memrefs.tsv`; embedded 32-bit far pointers are credited as dataref and chop the runs into fragments.

E3 layout change in this window: the OS task table grew from 17 to 32 entries, so every table after 0x1106E6 moved
**+0x40**, and a new CAN2 table block 0x1108E2-0x11099F follows the CAN1 tables. (high)

---

## 1. Application header 0x110000-0x110073 (descriptor / string_id)

```
10000  "RE043000RE0430" ff ff                     dataset id (E2 "RE1F0000RE1F00")
10010  fb bd                                      program CRC 0xBDFB (E2 0x2FBA), read by boot 0x2810 via [0x11043A]
10012  03 00                                      range count 3
10014  10 02 11 00  ff ff 11 00                   0x110210-0x11FFFF
1001c  00 00 12 00  fb ff 12 00                   0x120000-0x12FFFB   (E2 0x12FFFF)
10024  00 00 13 00  ff ff 13 00                   0x130000-0x13FFFF
1002c  ff ff ff ff                                terminator
10030  00 ff "RE043000RE0430" "10086355AA  " "111RE0004300" ×3 "43"
10070  34 33                                      program CRC init word "43" = 0x3334 (E2 "F0"), via [0x11043E]
```

| Run | Content | Conf |
| --- | --- | --- |
| 0x10012-0x1002B | program CRC range table (count + 3 × {start32, end32}) for `cks_bg_verify_step` 0x2810; E3 leaves 0x12FFFC-0x12FFFF outside (erased) | high |
| 0x10030-0x1004C, 0x1004F-0x10058, 0x1005B-0x10064, 0x10067-0x1006F | ID strings; 0x110040 "10086355AA  " is returned by boot LID 0x9C; the rest has no reader (roles by convention) | high (bytes), med (roles) |

The program CRC (CRC-16/A001, init 0x3334, chained over the three ranges) recomputes to 0xBDFB. (high)

## 2. VIN trailer byte 0x110122 (string_id, med)

VIN "X7LLSRABH8H137285" at 0x110110-0x110120 (Mode 09 INFOTYPE 02 frames 0x12420C.., RDLI LID 0x81), trailer
0x110121-0x110123 = `CB 1C 5C`. 0x110123 = 0x5C is the "record valid" marker tested by `kwp_rdli_case0_read`
0x122424 and set by `kwp_svc_write_data_by_lid` 0x122B0C; the record (20 bytes, staging buffer 0xF77A) is written by
`diag_flash_prog_id` 0x122104. The unexplained middle byte 0x110122 (0x1C) has no separate reader; LID 0x81 returns
0x110110-0x110122 (19 bytes). Role of 0xCB/0x1C not pinned (med).

## 3. Interrupt-redirect table 0x110210 (pointer_table, high)

Slot n at 0x110210 + 4n = `JMPS seg,off`. Unexplained slots:

| Run | Slots | Content |
| --- | --- | --- |
| 0x10210-0x10213 | 0 | `JMPS 0x11FFFE` (lone `reti` at the end of segment 0x11; E2 `JMPS 0x13DE3E`); unused, boot vector 0 is the reset |
| 0x1021C-0x1022B | 3-6 | `JMPS self` (reserved traps 3/5, STKOF 4 goes to boot 0x368E; slot 6 is unreachable: boot vectors 0x18/0x28 jump straight to boot trap entries 0x3692/0x3696) |
| 0x1022C-0x1023B | 7-10 | `JMPS self` |
| 0x1023C-0x1025F | 0x0B-0x10 | `JMPS self` (0x0B-0x0F); slot 0x10 = `JMPS 0x1164B2` `isr_cc0_knock_window` |
| 0x102C0-0x10303 | 0x2C-0x3C | 0x2D `hw_ssc_tx_isr` 0x115F4A, 0x2E 0x115F88, 0x2F 0x115FA4, 0x31 CC17 0x113EB0, 0x33 CC19 0x116952, 0x34 CC20 0x116CA4, 0x36 CC22 0x116E48, 0x38 CC24 0x113000, 0x39 CC25 0x114538, 0x3A CC26 1 ms 0x116112, 0x3B CC27 0x116CDE (immobilizer sampler, quarantined), 0x3C CC28 0x116382; 0x2C/0x30/0x32/0x35/0x37 self |
| 0x10398-0x103DB | 0x62-0x72 | 0x62 0x116D26, 0x63 0x1167D8, 0x64/0x65/0x66 fatal-reset traps 0x11D214/0x11D22E/0x11D248, 0x67-0x72 self |

A `JMPS self` slot loops until the watchdog resets the CPU. E3 retargets two slots outside these runs: XP1 (0x41,
0x110314) → **0x11D262** (CAN2 interrupt, new) and XP3 (0x43, 0x11031C) → 0x114CD4 (the injection-prime software
interrupt, on XP1 in E2). Full vector list: `fn_docs/b03.md`-`b06.md`, `findings_a2.md` §3.

## 4. RAM-test boundary words 0x110410-0x110415 (padding / data_table)

`0x110410` = 0xE77E, `0x110412` = 0xFFFF, `0x110414` = 0xFDF8. The E2 boot reset read 0x110410/0x110414 as the
RAM-test upper limits; **the E3 boot reset uses immediates** (0x1B58 `mov r1,#0xFDF8`, 0x1B68 `#0xE77E`) and reads
none of them. In E3 all three words are unreferenced leftovers (runs 0x10412-0x10413 padding, 0x10414-0x10415).
(high)

## 5. Boot → application call-back tables (pointer_table, high)

| Run | Entries | Target |
| --- | --- | --- |
| 0x10436-0x10439 | 0x110416 [8] | 0x12FFF6 (`rets`; E2 0x13DE38) |
| 0x1048E-0x10499 | 0x110472 [7..9] | 0x12FFF6 |
| 0x104B2-0x104B9 | 0x110472 [16..17] | 0x12FFF8 (`movb RL4,#0; rets`; E2 0x13DE3A) |

Full tables: `subsys/diag_comm_boot.md` §1.4.

## 6. Crank tooth tables 0x1104F2-0x1105FF (descriptor, high layout / med roles)

Walked by `isr_cc24_tooth_scheduler` 0x113000.

| Run | Table | Content |
| --- | --- | --- |
| 0x104F2-0x10503 | pre-sync list (header word 0x1104F0 = 0xF070) | {check, action} word pairs (seg 0x11 offsets) for sync acquisition; started by `isr_trap5f_sync_reset` 0x1140AA (r8 = 0x44F4) |
| 0x10504-0x10581 | synced table A (teeth 1..60) | 21 × {tooth u16, check off, action off}; e.g. teeth 15/45 → `crank_segment_180` 0x1136DC; r8 = 0x4504; rewound by `sync_cycle_wrap` 0x11351C |
| 0x10582-0x105FF | table B (teeth 61..120) | same layout, r8 = 0x4582 |

Tooth numbers identical to E2; handler offsets follow the relocated crank code (−0x0C after 0x1136DB).

## 7. ADC injected-conversion descriptors and the angle-event dispatch table (high / med)

| Run | Content | User |
| --- | --- | --- |
| 0x10602-0x10607 | descriptors 0x110600 {channel word, destination}: {0x9000 → 0xF92C MAP}, {0x2000 → 0xF922 knock} (E2 0xF910 / 0xF906) | `adc_isr_inject_done` 0x1140BC |
| 0x10614-0x10615, 0x10626-0x10627, 0x10634-0x106A5 | jump table 0x110608 (79 × u16 seg-0x11 offsets): entry 6 = 0x114DB0, entry 15 = 0x11536E, entries 22-78 → 0x11591C..0x1178DA | `isr_cc25_inj_scheduler` 0x114538, XP3 handler 0x114CD4 (default 0x110612), CC22 sequencer 0x116E48 (0x11064E-0x11069E), `isr_pwm_dispatch` 0x117896 (0x11069E) |

Not every state's trigger is traced (med).

## 8. OS scheduler tables 0x1106A6-0x1107AD (pointer_table / data_table, high)

| Run | Table | E3 content | E2 |
| --- | --- | --- | --- |
| 0x106A6-0x106EB, 0x106EE-0x10725 | task table 0x1106A6, **32** far pointers | [0..15] = FD00 bits 15..0 (0x139148 .. 0x13922E); **[16] = 0x11BDB4 (FDAA.15, CAN2 task)**, **[17] = 0x120ED2 (FDAA.14, CCP task)**, [18..31] = 0x1395E0 (`rets`) | 17 entries 0x1106A6-0x1106E9 |
| 0x10726-0x1074D | alarm tables | L0 0x110726 {0x118056 100 ms}; L1 0x11072C {0x118072 16 ms, 0x118082 32 ms, 0x1180C4 64 ms, NULL}, count 0x11073C = 4; L2 0x11073E {0x11812A 256 ms, 0x118186 512 ms}, count 2; L3 0x110748 {0x1181E4 4 s}, count 1 | 0x1106E6.. |
| 0x1074E-0x1078D | job table 0x11074E, 16 far pointers | 0 0x1394BA, 1 0x1394EE, 2 0x13951C, 3 0x139560, 4 0x11F858 `lam_adapt_learn`, 5 0x13956A, 6 0x139578, 7 0x13959A, 8 0x1395D6, 9-15 0x1395E2 | 0x11070E |
| 0x1078E-0x107AD | priority clear-mask 0x11078E, 16 × u16 0x7FFF..0xFFFE | used for FD00 and FDAA dispatch | 0x11074E |

User: `os_scheduler_loop` 0x118428 (`[0x1106A6+4i]` for FD00, `[0x1106E6+4i]` for FDAA, `[r10+0x474E]` jobs),
`os_tick` 0x118266. (high)

## 9. CAN1 configuration 0x1107AE-0x1108E1 (high / med)

Controller 0xEF00, objects 0xEF10 + 16n, XP0 vector 0x40 (`isr_xp0_can` 0x1177C2); stack in `fn_docs/b13.md`.
All tables moved +0x40, contents equivalent.

| Run | Table | Layout | User |
| --- | --- | --- | --- |
| 0x107AE-0x107E9 | message-object config 0x1107AE | 10 × 6 B {cal config pointer 0x3500..0x3524, object 0xEF10+16n, handler offset 0x47xx} | `can_init_2` 0x11A4F2 / 0x11B29E |
| 0x107EA-0x1084B, 0x1084F-0x1085B, 0x1085F-0x1086B, 0x1086F-0x10887 | per-object 16-byte descriptors 0x1107EC + 16n (2 zero bytes at 0x1107EA), handler field +0x0C (base 0x1107F8) | `can_if_handler` 0x11A2BC | med |
| 0x10888-0x10889, 0x1088C-0x108A7 | RX handler offsets 0x110888 (16 × u16, 0 = inactive) | `can_init_2`, `can_rx_poll_obj` 0x11A7A4, `can_rx_poll_fifo` 0x11A7F6 (base 0x11088A) |
| 0x108A8-0x108C7 | clear-mask 0x1108A8 (16 × u16) | `can_pop_highest_bit` 0x11A780 |
| 0x108C8-0x108CF | 8 zero bytes before `can_node_id` 0x1108D0 | padding |
| 0x108D3-0x108E1 | application-command jump table 0x1108D2, 8 × u16 → 0x11AAC2, 0x11AADC, 0x11AAEE, 0x11AB00, 0x11AB22, 0x11AB44, 0x11AB64, 0x11AB68 | `can_app_cmd_dispatch` 0x11AAAE |

## 10. CAN2 tables 0x1108E2-0x11099F (new in E3)

Second on-chip CAN node 0xEE00 (XP1 interrupt 0x11D262), used by the CCP slave (`subsys/diag_comm_boot.md` §6).

| Run | Table | Layout | User | Conf |
| --- | --- | --- | --- | --- |
| 0x108E2-0x10901 | clear-mask 0x1108E2 | 16 × u16 0x7FFF..0xFFFE | 0x11C2F0 (pending-object pop) | high |
| 0x10902-0x10933 | message-object config 0x110902 | 5 × 10 B {arbitration UAR/LAR (0x00FD, 0x40FD, 0x60FD, 0x80FD, 0xA0FD = std IDs 0x7E8, 0x7EA-0x7ED), 0, object 0xEE10+16n, descriptor pointer 0x4934+12n, RAM slot 0xC03A+2n}; object 0 receive, 1-4 transmit | 0x11C616 (index 0xC058, enable mask 0xC038), 0x11C0E2 (CAN2 init) | med (ID decode) |
| 0x10934-0x1096F | per-object descriptors 0x110934 | 5 × 12 B {object index, flags (bit 1 transmit), u8, DLC 8, handler far pointer (0x11CA40 CRO receive / NULL / 0x11CAA4 DTO sent × 3), 0x0001, back pointer} | 0x11C82A (`calls [0x110938+12n]`) | med |
| 0x10970-0x10978 | default message data 0x110970 (8 × 0x00) + parameter byte 0x110978 = 0x01 (0x110979/0x11097A read by 0x11CA02) | | 0x11C0E2 | med |
| 0x1097C-0x1099F | transmit buffer-pool table 0x11097C | 6 × 6 B {RAM pool 0xC0D2 ×4 / 0xC192 / 0xC1F2, slot count 16/16/16/16/8/1, id 2/2/2/2/3/4, u16 0/0/0/0/1/1} | 0x11CACA | med |

---

## Users referenced (E3)

boot 0x2810, `isr_cc24_tooth_scheduler` 0x113000, `isr_trap5f_sync_reset` 0x1140AA, `adc_isr_inject_done`
0x1140BC, `isr_cc25_inj_scheduler` 0x114538, XP3 0x114CD4, `isr_pwm_dispatch` 0x117896, `os_scheduler_loop`
0x118428, `os_tick` 0x118266, `can_init_2` 0x11A4F2, `can_if_handler` 0x11A2BC, `can_rx_poll_obj` 0x11A7A4,
`can_rx_poll_fifo` 0x11A7F6, `can_pop_highest_bit` 0x11A780, `can_app_cmd_dispatch` 0x11AAAE, CAN2 0x11C0E2 /
0x11C2F0 / 0x11C616 / 0x11C82A / 0x11CACA, VIN frames 0x12420C.., KWP 0x122424 / 0x122B0C.

## Open questions

- Roles of the header strings "RE043000", "111RE0004300" and the VIN trailer bytes 0xCB 0x1C.
- Purpose of the CAN2 IDs 0x7E8 / 0x7EA-0x7ED (CCP CRO/DTO per the descriptor handlers) and whether CAN2 is wired.
- Triggers of the dispatch-table states 22-78 of 0x110608.
- No static activation of OS task FDAA.14 (0x120ED2) was found in the code scan; the CAN2 DTO call-back 0x11CAA4
  raises it (`bor FDAE.14,FDAA.14`, ledger e3_c) (med).

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| Header id, program CRC, range 2 end, init word | "RE043000", 0xBDFB, 0x12FFFB, "43" | "RE1F0000", 0x2FBA, 0x12FFFF, "F0" | new software | high |
| VIN / trailer | "X7LLSRABH8H137285" CB 1C 5C | "X7LLSRAHH6H014386" 88 42 5C | data | high |
| Vector slot 0 | `JMPS 0x11FFFE` | `JMPS 0x13DE3E` | none (unused) | high |
| XP1 / XP3 slots | CAN2 ISR 0x11D262 / injection prime 0x114CD4 | injection prime / self | CAN2 added | high |
| RAM-test words 0x110410-0x110415 | unreferenced | read by boot reset | none | high |
| OS task table | 32 entries (FDAA group: CAN2 task, CCP task) | 17 | second task word | high |
| OS/CAN1 tables | +0x40 | | relocation | high |
| CAN2 tables 0x1108E2-0x11099F | new | — | CCP transport | high |
| Unused call-back stubs | 0x12FFF6 / 0x12FFF8 | 0x13DE38 / 0x13DE3A | relocation | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) |
| --- | --- |
| boot `tp_state_machine` 0x2810 (K-line transport) reads the header words | 0x2810 is the background flash CRC checker; 0x110010 is the program CRC and 0x110070 its init word |
| the segment table is "a block list a reflash/checksum tool walks" | it is read by the boot CRC checker itself (§1) |
| 0x110416 [8] and 0x110472 stubs 0x13DE38/0x13DE3A = `rets`/`reti` | 0x13DE38 = `rets`, 0x13DE3A = `movb RL4,#0; rets` (return-0 stub) (E3 0x12FFF6 / 0x12FFF8) |
