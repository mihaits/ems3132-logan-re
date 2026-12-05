# Findings — scope d (E3 0x11FC00–0x1247FF, file 0x1FC00–0x247FF)

E3 image `S110140023A`; all addresses E3 unless marked E2. Docs: `re/e3/fn_docs/b15.md`–`b18.md`; names
`re/e3/names/e3_d.json`; ledger `re/e3/ledger/explained_e3_d.tsv`.

## 1. Summary of functional differences

| What | Where (E3) | Effect | Conf |
| --- | --- | --- | --- |
| **CCP 2.1 slave (CAN Calibration Protocol)** — new | 0x120000–0x1211C2 (+ tables 0x111228–0x111543, transport 0x11CAB0/0x11CACA) | full calibration/measurement protocol over CAN: connect, MTA, upload/download, checksum, cal-page select, seed/key, 6 DAQ lists | high |
| OBD **Mode 07** (pending DTCs) — new | 0x124158, table 0x111D74 entry 6, pager state 3 | `47` + up to 3 pending DTCs per frame | high |
| OBD Mode 06 rewritten | 0x123F7E | TIDs 00/20/40/60/80 masks + test TIDs 81–84 (E2: TIDs 01, 02) | high |
| OBD Mode 01: PIDs 0x30, 0x31 added | 0x123A52 (compare chain) | warm-ups since clear (0xE717), distance since clear (0xE695:0xE694); not advertised in PID 20 mask | high |
| Mode 01 PID 01 byte D logic changed | 0x123B78–0x123BBC | readiness bits from FDD2.14/FDD4.6 masked by cal 0x00DF (E2 used FD76.12/14) | high |
| Mode 02 freeze-frame-present check | 0x123DF8–0x123ED6 | PIDs 03–0D → NRC 0x12 when 0xE696 = 0 | high |
| Mode 04 MIL off at once | 0x1247CE (new) called from 0x123F4E | clears FD6C.10, FD5A.8, FDB6.9 | high |
| Mode 09 INFOTYPE 00 mask | cal 0x00E7 = FC 00 00 00 | INFOTYPE 01–06 advertised (E2 0x30: 03/04) | high |
| Mode 09 INFOTYPE 05 | 0x1245C8 | answer `49 05 01` (E2 `49 05 01 01`) | high |
| Mode 09 INFOTYPE 06 (CVN) retry | 0x1245D6 + pager state 0x11 (0x123958) | while the checksum runs: NRC 0x78 and automatic re-issue | high |
| OBD service table 9 entries | 0x111D74 (E2 0x111A90, 8) | adds SID 0x07 | high |
| OBD pager 17 states | 0x123922, table 0x111562 | state 3 = Mode 07, 0x11 = INFOTYPE 06 retry | high |
| KWP services | 0x121F6E–0x12362A | **unchanged** (tables relocated +0x2E4, same SIDs/access/LIDs/RIDs) | high |
| RDLI LID 0xAA | record 0x111B78 (len 0x0D), pool 0x111826 | **13 bytes** (E2 12): extra byte 0xF78E | high |
| O2 heater output drivers moved | 0x11FF96, 0x11FFB2 | same logic, relocated bits | high |
| OBD cal block moved | cal 0x0D6–0x0F4 (E2 0x2D6–0x2F7) | layout changed after 0xE5 (§4) | high |

## 2. CCP slave (new E3 feature)

Not a Euro 3 / EOBD monitor: a calibration-tool interface (ASAP CCP 2.1) on the on-chip CAN. Command handlers
documented in b15 (one section each). Key facts:

- CRO 0xC09E–0xC0A5 (+ length 0xC0A6), DTO 0xC0A8–0xC0AF (+ length 0xC0B0). Station address **0x0001**. Version 2.1.
- Dispatcher `ccp_cro_process` 0x12007A, jump table 0x111502 (codes 0x01–0x23). Supported: CONNECT, SET_MTA,
  DNLOAD, UPLOAD, TEST, START_STOP, DISCONNECT, START_STOP_ALL, GET_ACTIVE_CAL_PAGE, SET_S_STATUS, GET_S_STATUS,
  BUILD_CHKSUM (CRC-16/CCITT, ≤ 128 B), SHORT_UP, SELECT_CAL_PAGE, GET_SEED, UNLOCK, GET_DAQ_SIZE, SET_DAQ_PTR,
  WRITE_DAQ, EXCHANGE_ID, GET_CCP_VERSION, DNLOAD_6. Refused with 0x36: CLEAR_MEMORY, PROGRAM, MOVE, DIAG_SERVICE,
  ACTION_SERVICE, PROGRAM_6 (no flash programming over CCP).
- Resources: CAL 0x01, DAQ 0x02 (PGM 0x40 has a key check but is never offered). Availability 0xB804 = 3 if FD56.2
  else 2. Privileges unlocked via GET_SEED/UNLOCK (algorithm not analysed — boundary).
- Memory access (table 0x11126A read / 0x11124C write): RAM 0xC000–0xDFFF, 0xE000–0xE7FF, 0xF600–0xFDFF, cal and
  program flash readable with CAL|DAQ; writable only 0x10FF32–35 and the calibration window 0x108000–0x10FFFF,
  redirected by the calibration-page offset 0xC014/0xC016 (SELECT_CAL_PAGE, 0x11EEE2 / 0x11EF4C, scope c).
- DAQ: 6 lists (CCP numbers 1, 2, 3, 4, 0x1E, 0x1F), ODT counts 10/10/10/10/10/60, PIDs 0x00/0x10/0x20/0x30/0x80/0x90,
  7 bytes per ODT, byte-pointer elements. Triggers: list from 0xE0E6 by 0x139148/0x1391F8, list 4 by task 0x139276,
  list 5 one ODT per call by 0x1394FC, pending lists by `ccp_task` (OS task slot 0x1106EA).
- Start-up: 0x11EF6C loads RESUME state from NV 0xE642/0xE643 and calls `ccp_cold_start_event` (event `FE 20`).
- SET_S_STATUS STORE (FD66.7) and RESUME (FD66.8) requests are handled in 0x11CDC2.. (scope c).

Unresolved: who sets FD66.3 (CRO received) and FD66.4 (not found as bit ops in the export; probably the CAN
receive ISR via a word write — low). CAN identifiers of CRO/DTO are in the CAN object configuration (scope c).
Whether the car's harness connects CAN is unknown (needs the car).

## 3. OBD / KWP diagnostics — exact E3 layouts

### 3.1 OBD service table 0x111D74 ({SID, len, off, seg})
`01/2→0x123A52, 02/3→0x123D8E, 03/1→0x123F08, 04/1→0x123F4E, 06/2→0x123F7E, 07/1→0x124158, 09/2→0x12419E,
3E/1→0x1220E2, 82/1→0x1220BE`.

### 3.2 Mode 01 PIDs (response `41 PID data`)
00 (4 B cal 0x0D6 = 9E 3E B8 10), 01 (4 B), 03 (2), 04 (1, 0xE0B4), 05 (1), 06 (1, 0xE407), 07 (1, 0xE095), 0B (1),
0C (2), 0D (1), 0E (1), 0F (1), 11 (1), 13 (1, cal 0x0E1 = 03), 14 (2), 15 (2), 1C (1, cal 0x0E0 = 06 EOBD),
20 (4, cal 0x0DA = 80 00 00 00), 21 (2, 0xE68F:0xE68E), **30 (1, 0xE717)**, **31 (2, 0xE695:0xE694)**.

### 3.3 Mode 02 PIDs (`42 PID 00 data`)
00 (cal 0x0E2 = 7E 38 00 00), 02 (0xE693:0xE692), 03 (2), 04 (0xE711), 05 (0xE715 conv), 06 (0xE712), 07 (0xE713),
0B (0xE716 conv), 0C (0xE690 ×4), 0D (0xE714); frame ≠ 0 or no freeze frame (0xE696 = 0) → `7F 02 12`.

### 3.4 Mode 06 (`46 TID CID Vhi Vlo Lhi Llo`)
See b18 0x123F7E: TID 81 (0xE762 / 0xE763), 82 (0xE688 hi / 0xE70F, catalyst monitor), 83 (0xE6B5:0xE6B4 / FFFF),
84 (0xE6AF:0xE6AE with max 0xE6B3:0xE6B2 CID 00 and min 0xE6B1:0xE6B0 CID 80, two frames).

### 3.5 Mode 07 / 03
`47`/`43` + 3 DTC words per frame (pad 0), more frames via the pager. Mode 07 list 0xE69A, count 0xE742.

### 3.6 Mode 09
INFOTYPE 00 mask FC000000; 01 → 5; 02 → VIN 5 frames from 0x110110 ("X7LLSRABH8H137285"); 03 → 8; 04 → CALID
8 frames (cal 0x22B8–0x22BC as ASCII hex "8200846794", pad, cal 0x22C2–0x22D1 raw "8200915312"); 05 → 1;
06 → CVN `49 06 01 00 00 [0xE33D] [0xE33C]` = calibration CRC accumulator 0xFC7E (corrected in phase 2; not a boot checksum).

### 3.7 KWP2000 (enhanced) — unchanged service set
Service table 0x111ADC (12 SIDs, same access bytes), sessions 0x111AD8, RDLI ranges 0x111D00, records 0x111B24,
WDLI 0x111BE4, ECUReset 0x111BF4, routines 0x111C14 / stop 0x111C50, I/O 0x111C58. Memory windows 0x111D0C (9 RAM) /
0x111D54 (4 flash; second length 0x2DA2 → 0x3F22).
**Correction for E2 and E3:** the windows are real values, not all 0xFF — WriteMemoryByAddress / DDLI-0xE1 are not
locked out (E2 FIRMWARE §14 and q_kwp_app §5 say otherwise; record in §17).

### 3.8 RDLI (SID 0x21) LID map — E3 (record table 0x111B24, scatter pool 0x1116C2, pad pointer 0x56C0 = 0x00)
Every E2 LID keeps its length, byte order and meaning; RAM addresses are the E3 relocations (e.g. RPM E444/E445 →
E474/E475, MAP E26F → E29D, TPS E270 → E29E, O2 E15D/E15E → E188/E189, coolant/IAT E226/E227 → E254/E255,
speed E281 → E2AF, inj PW E532/E533 → E564/E565, advance E0FB → E114, ADC buffer F97A.. → F996..). Differences:
LID 0xAA gains byte 13 (0xF78E = high byte of 0xE686, or 0xFF when FD8C.9; writer 0x12F7A4, meaning low); LID 0x80
cal 0x235C.. → 0x22A2..; LID 0x82 cal 0x2543/0x2542 → 0x2A61/0x2A60; LID 0xAE cal 0x033E/0343/033F/0341 →
0x013B/0140/013C/013E. Request `21 LID`, response `61 LID data`.

| LID | Access | Len | E3 source bytes in response order (RAM unless cal:/pad) |
| --- | --- | --- | --- |
| 81 | 0F | var | ECU ID: 19 bytes 0x110110 if 0x110123 = 0x5C |
| E0 | 4C | var | DDLI 0xE0 items |
| E1 | 0F | var | DDLI 0xE1 memory items |
| 80 | 0F | 24 | cal:22A2 cal:22A3 cal:22A4 cal:22A5 cal:22A6 cal:22A7 cal:22A8 cal:22A9 cal:22AA cal:22AB cal:22AC cal:22AD cal:22AE cal:22AF cal:22B0 cal:22B1 cal:22B2 cal:22B3 cal:22B4 cal:22B5 cal:22B6 cal:22B7 pad pad |
| A0 | 0F | 7 | FD8D FDDB FD8C FDDA FD8F FDDD FD6C |
| A1 | 0F | 20 | FD78 FD79 FD7A FD8E FDDC FD7D FD7E FD7F FD91 FDDF FD82 FD83 FD84 FD90 FDDE FD87 FD88 FD89 FD93 FDE1 |
| A2 | 0F | 18 | FD68 FD69 FD6A FD6B FD76 FD8D FDDB E475 E474 E29D E29E E189 E188 E254 E255 E2AE E3DF E105 |
| A3 | 0F | 14 | FD68 FD69 FD6A FD6B FD76 FD8C FDDA FD8F FDDD E475 E474 E2AF E076 E2FE |
| A4 | 0F | 16 | FD6D FD6E FD6F FD6A FD6B FD78 FD79 FD7A FD8E FDDC E475 E474 E409 E565 E564 E114 |
| A5 | 0F | 13 | FD6D FD6E FD6F FD6A FD6B FD7D FD7E FD7F FD91 FDDF E475 E474 E409 |
| A6 | 0F | 17 | FD6D FD6E FD6F FD6A FD6B FD82 FD83 FD84 FD90 FDDE E475 E474 E409 E0DE E34D E189 E188 |
| A7 | 0F | 17 | FD6D FD6E FD6F FD6A FD6B FD87 FD88 FD89 FD93 FDE1 E475 E474 E409 E3BD E3DD E3DC E25B |
| A8 | 0F | 8 | FD6A FD6B FD68 FD69 FD6D FD6E FD6F FD74 |
| A9 | 0F | 24 | E475 E474 E2AE E29D E29E E254 E255 E189 E188 E2AF E76B E7F8 E3DF E144 E7C5 E7C4 E7C7 E7C6 E7C9 E7C8 E7CB E7CA E7CD E7CC |
| AA | 0F | 13 | E475 E474 E409 E7E0 E7E1 E565 E564 E114 E0DE E34D E39F E39E F78E |
| AB | 0F | 10 | E475 E474 E3DD E3DC E3C1 E7CF E3BD E6F9 E6F7 E6F8 |
| AC | 0F | 4 | FD7B FD80 FD85 FD8A |
| AD | 0F | 22 | FD70 FD71 FD72 FD73 FD75 FD9F FDF1 FDF3 E4EF E4EE E209 E1F3 E1F0 E1F1 E1F2 E4A9 E1AA E1F5 E451 E453 E68F E68E |
| AE | 0F | 12 | cal:013B E0B9 E0BA cal:0140 cal:013C cal:013E E762 E763 E68D E68B E689 E70F |
| AF | 0F | 21 | FD99 FDE5 FDE7 FD98 FDE4 FDE6 FD9B FDE9 FDEB FD9A FDE8 FDEA FD9D FDED FDEF FD9C FDEC FDEE FD9E FDF0 FDF2 |
| BD | 0F | 24 | pad pad pad pad pad pad pad pad E0B3 pad E63B E63C E63D E6F5 E6F4 pad pad pad pad pad pad pad pad pad |
| C6 | 0F | 10 | E671 E670 E675 E674 E673 E672 E677 E676 E679 E678 |
| C7 | 0F | 18 | E779 E778 E77B E77A E665 E664 E669 E668 E66D E66C E341 E340 E667 E666 E66B E66A E66F E66E |
| 90 | 08 | 24 | E6B7 E6B8 E6B9 E6BA E6BB E6BC E6BD E64F E64E E64D E64C FD77 pad pad pad pad pad pad pad pad pad pad pad pad |
| 91 | 08 | 24 | E647 E646 E645 E644 E64B E64A E649 E648 E685 E684 E683 E682 E7C3 E7C2 E631 E6F6 E630 E62E E62F E6FA E6C2 E6B6 E6C0 pad |
| 92 | 08 | 24 | FDDB FDDA FDDD FDDC FDDF FDDE FDE1 FD8D FD8C FD8F FD8E FD91 FD90 FD93 FDE2 FD94 FDE0 FD92 pad pad pad pad pad pad |
| 93 | 08 | 24 | FDB9 FDB8 pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad pad |
| 94 | 08 | 24 | F8CF F8CE F8CB F8CA F8B5 F8B4 F9F5 F9F4 F9F3 F9F2 FDCD FDCC F9FF F9FE pad pad pad pad pad pad pad pad pad pad |
| 95 | 08 | 24 | F997 F996 F999 F998 F99B F99A F99D F99C F99F F99E F9A1 F9A0 F9A3 F9A2 F9A5 F9A4 F9A7 F9A6 F9A9 F9A8 F9AB F9AA F9AD F9AC |
| 96 | 08 | 24 | F9AF F9AE F9B1 F9B0 F9B3 F9B2 F9B5 F9B4 E5C9 E5C8 pad pad pad pad pad pad pad pad pad pad pad pad pad pad |
| 97 | 08 | 24 | F8F7 F8F6 F8F9 F8F8 F8FB F8FA F8F7 F8F6 F8F9 F8F8 F88B F88A F943 F942 F941 F940 pad pad pad pad pad pad pad pad |
| 82 | 0F | 19 | cal:2A61 cal:2A60 E09F E0A0 E0A1 E0A2 E0A3 E0A4 E0A5 E0A6 E0A7 E0A8 E0A9 E0AA E0AB E0AC E0AD E0AE E0AF |

## 4. Calibration-structure changes (OBD block)

| E3 cal | E2 cal | Content (E3 value) |
| --- | --- | --- |
| 0x0D6–0x0D9 | 0x2D6 | Mode 01 PID 00 mask 9E 3E B8 10 (same) |
| 0x0DA–0x0DD | 0x2DA | PID 20 mask 80 00 00 00 (same) |
| 0x0DE / 0x0DF | 0x2DE / 0x2DF | PID 01 support bytes 05 / 21 (same) |
| 0x0E0 / 0x0E1 | 0x2E0 / 0x2E1 | OBD standard 06, O2 present 03 (same) |
| 0x0E2–0x0E5 | 0x2E2 | Mode 02 mask 7E 38 00 00 (same) |
| 0x0E6 (1 B) | 0x2E6–0x2E9 (4 B) | Mode 06 TID-80 mask F0 (E2: TID-00 mask C0 00 00 00) |
| 0x0E7–0x0EA | 0x2EA–0x2ED | Mode 09 INFOTYPE mask FC 00 00 00 (E2 30 00 00 00) |
| 0x0EB.. / 0x0F4.. | 0x2EE / 0x2F7 | PID 04 load curves (E3 block 3 bytes shorter) |
| 0x0139 | 0x033C | `obd_iso_tx_enable` (bit0 = 0) |
| 0x013B–0x0140 | 0x033E–0x0343 | option bytes read by LID 0xAE |
| 0x0060 | 0x0260 | `sync_phase_source` (routine 0xA4) |
| 0x22A2 / 0x22B8 | 0x235C / 0x2372 | LID 0x80 ID block / CALID-CVN block |
| 0x2A60 | 0x2542 | LID 0x82 header bytes |

## 5. Wrong port matches in scope (names corrected in e3_d.json)

| E3 | Port name | Actual | Doc |
| --- | --- | --- | --- |
| 0x11FF94 | pump_handler_powerdown | empty hook (E2 stub_ret_129640) | b15 |
| 0x11FF96 | pump_handler_powerdown2 | lam_heater1_drive (E2 0x12FD9A) | b15 |
| 0x120000 | obd_m02_sub00_case | ccp_cold_start_event | b15 |
| 0x120624 / 0x1208B0 | obd_m01_pid15/14_case | CCP GET_ACTIVE_CAL_PAGE / SELECT_CAL_PAGE | b15 |
| 0x120D42 / 0x120D4E | obd_m01_pid06/07_case | CCP ACTION_SERVICE / PROGRAM_6 | b15 |
| 0x121030 | os_srst_loop | ccp_daq_odt_init | b15 |
| 0x12114E | lib_check_triple_w | ccp_daq_list_index | b15 |
| 0x12394C | os_power_off | obd_resp_continue_case4 | b17 |
| 0x123952 | obd_resp_continue_case1 | obd_resp_continue_case9 | b17 |
| 0x123958 | obd_m01_pid1c_case | obd_resp_continue_case17 | b17 |
| 0x123DB4 | obd_m01_pid00_case | obd_m02_pid00_case | b17 |
| 0x1245D6 | diag_m09_infotype06_perf | INFOTYPE 06 = CVN (name proposal diag_m09_infotype06_cvn) | b18 |

For other owners: the E2 sections of `pump_handler_powerdown` / `pump_handler_powerdown2` (b21) should point to
E3 **0x128A62 / 0x128A6E** (`bclr FD18.10; calls 0x128B46; calls 0x11FF4C`); `os_srst_loop` / `os_power_off` /
`lib_check_triple_w` (b38) have no counterpart at the addresses the port gave (0x121030 / 0x12394C / 0x12114E are
CCP / OBD code); E2 `os_isr_dummy_reti` 0x13DE3E is E3 **0x11FFFE** (vector slot 0x110210). Mode-01 PID case thunks
mapped to 0x11EFA0, 0x12F8E6, 0x13EAB2 are wrong matches (kept as "E2 only" in b17). Functions in my address range
documented in other files and checked only for address: fan_output 0x11FEEE, lamp_coolant_output 0x11FF30 (b19),
pump_relay_output 0x11FF4C, main_relay_output 0x11FF68 (b21), out_main_relay_hold_drive 0x11FFD8 (b26),
crank_phase_test 0x1247DE (b19) — all identical or as reported by fn_status; not edited here.

## 6. Ledger (file 0x1FC00–0x247FF)
Six unexplained runs, all code missing from the Ghidra export (414 bytes): 0x1FF94–0x1FFD5, 0x20000–0x20043,
0x215E0–0x21621 (quarantined immo code), 0x22104–0x22147, 0x23F08–0x23F49, 0x23F7E–0x23FBF →
`explained_e3_d.tsv`. `ledger.py` was not re-run (shared outputs).

## 7. Unresolved / needs the car
- FD66.3/FD66.4 writer (CRO receive) and the CAN IDs used by CCP; whether CAN is wired.
- Meaning of Mode 06 TIDs 81/83/84 beyond the writer functions (monitors in 0x135xxx–0x136xxx, other scope).
- Meaning of LID 0xAA byte 13 (0xF78E) — depends on new E3 code 0x12F6F4–0x12FB92 (other scope).
- Mode 01 PIDs 0x30/0x31 are implemented but not advertised (PID 20 mask = 80 00 00 00); a scan tool may still query them.
- `obd_iso_tx_enable` (cal 0x0139 bit0) = 0, so the second OBD TX queue stays off, as in E2.
