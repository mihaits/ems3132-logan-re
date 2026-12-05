# Findings, scope e — E3 0x124800-0x12A8B7 (fn_docs b19-b22)

Image E3 `S110140023A` against E2 `S110140011A`. Addresses are E3 unless marked E2.

## 1. Functional differences (code)

| What | Where (E3) | Effect | Conf |
|---|---|---|---|
| Two calls added to the power state machine, both only when FD56.2 is set | `pwr_state_machine` 0x1287DE: 0x1288EA → 0x11EFA0; 0x128A06 → 0x11CDCC (just before `os_power_off` 0x13E99C) | 0x11EFA0 copies 0xC012/0xC013 → 0xE642/0xE643. 0x11CDCC compares cal bytes with a copy at 0x11004C.. and can run a flash-write sequence (flash_unlock_key) at shutdown. FD56.2 is set at 0x118760 when 0xF108 bits 1-2 are 0 (hardware/variant condition). Purpose not resolved | high (code), low (meaning) |
| Fault 0x36 forced to "passed" | `cks_report_callback` 0x12A1C8 (named `tps_selftest_debounce` at the time; renamed in phase 2), new test at 0x12A224 `jb FD56.2` | On the FD56.2 variant, fault id 0x36 is always reported OK (FD1E.4 cleared, 0x129EE4(0,0x36)) | high (code), low (meaning) |
| No other logic change in scope | all other changed functions | flag relocation, call/table relocation, `jmpr`→`jmpa` | high |

No function reads the crank-acceleration outputs 0xE35A/0xE36A beyond the E2 consumers (0x13656A, 0x136F90, the
phase test). **No sign of an added misfire monitor in this range.** Purge logic unchanged (no new purge diagnosis here).
No new DTC slots in the second fault engine (attribute tables still 60 entries).

## 2. Structural changes (no behaviour change)

| What | Where | Detail | Conf |
|---|---|---|---|
| Phase-test flags moved from bit area to RAM bytes | 0x1247DE, 0x125468, 0x12555A (+ one read in 0x137982) | E2 FD18.3-.F, FD1A.0/.1 → bytes 0xE0C5/0xE0C6 (map in b19 intro and `names/e3_e.json`); E2 FD16.A-.F, FD18.0-.2 → FD14.3-.B | high |
| Purge flags moved to a RAM byte | 0x125DBE, 0x1264B6, 0x1264EC, 0x126534, 0x12664E, 0x1266F8, 0x12690E | E2 FD1A.E/.F, FD1C.0-.4 → byte 0xE0D0 bits 7..1; E2 FD1A.8-.D → FD16.2-.7; E2 FD72.6 → FD6E.6 | high |
| General bit-area shift | whole scope | E2 FD1C/FD1E/FD20/FD22 bit n → E3 FD16/FD18/FD1A/FD1C bit n+3 (crosses words) | high |
| Output routines regrouped | E2 0x126330 fan_output, 0x126372 lamp_coolant_output, 0x128E12 pump_relay_output, 0x128E2E main_relay_output, 0x128E58 stub | now 0x11FEEE, 0x11FF30, 0x11FF4C, 0x11FF68, 0x11FF92 (outside scope; sections kept in b19/b21) | high |
| Moved functions reported as "new" | 0x128A62, 0x128A6E | = E2 0x128E5A / 0x128E66 pump power-down hooks; the port paired E2 0x128E5A with the stub 0x11FF94 | high |
| Output-stage descriptor table | 0x12830E/0x128378/0x1283C4 | program flash 0x111E2C (DPP1 0x5E2C), E2 0x111B42; SPI status words now 0xF8F6..0xF900 | high |
| Fault attribute tables / pending-word base | 0x129BCE..0x129FCE | 0x112132/0x11216E → 0x11241C/0x112458; pending words `idx*2−0x274` → 0xFD8C+2·idx (E2 −0x270 → 0xFD90); 0x111100/0x11113C unchanged | high |
| NVM record offset written as a sum | `init_engine_sw` 0x128700 | 0x40+0x20+0x160+0x2A+0x2 = 0x1EC (E2: one constant 0x1EC) | high |

## 3. Calibration

| Item | E2 | E3 | Note | Conf |
|---|---|---|---|---|
| Cal offsets in scope | 0x25F-0x3A0, 0x9xx-0xBxx | −0x203 (0x339 → 0x136, 0x260 → 0x060, 0x9D7 → 0x7D4, 0xC2E → 0xA2B) | values unchanged unless listed | high |
| Full-load threshold curve | 0xB7A: E0×13, DA AA A1 81 7A 41 20 | 0x977: FF×11, CA AE 95 65 45, 00×4 | used by `fuel_fullload_detect` 0x129A8A; axis not resolved | high (bytes), low (effect) |
| Option byte | 0x33E = 0x84 | 0x13B = 0xC6 | bits 1 and 6 added (bit 7 fan/lamp, bit 2 purge, bit 3 ign_altmode unchanged) | high |
| Option byte | 0x342 = 0x12 | 0x13F = 0x72 | bits 5, 6 added; KWP-reported E0BA changes 0x1A → 0x7A | high |
| Option byte | 0x343 = 0x00 | 0x140 = 0xA2 | only E3 reader is 0x1330E6 (outside scope) | high |
| Start gate value | 0x300A = 23 | 0x3F8A = 23 | unchanged | high |

## 4. Overturned E2 claim (applies to E2 too)

The E2 b20 doc said the crank-acceleration adaptation is dormant because "cal 0x1D7..0x1DC are all 0". The code reads
cal **0x9D7..0x9DC** (E2) / **0x7D4..0x7D9** (E3) = 3C 7A 10 10 74 10 in both images: gear mask gears 2-5, scales 122/116,
learn gains 16. So the tone-wheel correction learning (0x127492, 0x12786C, 0x12806E) and the scaled channel-A output are
**active**. Candidate for FIRMWARE §17. Confidence high for offsets/values, med for the "active" behaviour.

## 5. Port-map / naming errors found (outside this scope's files)

| E3 address | Port says | Actually | Conf |
|---|---|---|---|
| 0x13F4B2 FUN_13f4b2 | func_map pairs E2 lib_mul_u16_q12_sat 0x13E83A with 0x13F496 | 0x13F4B2 is lib_mul_u16_q12_sat (same code); 0x13F496 is a different (×/256 saturating) routine | high |
| 0x13EA0C FUN_13ea0c | — | crank_phase_cnt_clear (E2 0x13DDD2: E778 = E77A = 0) | high |
| 0x138206 restart_mode_select | port pairs E2 0x12FF0E with 0x12FFF8 | pwr_relay_mode_set (byte-identical to E2 0x12FF0E) | high |
| 0x13E99C | port pairs E2 os_power_off 0x13DD62 with 0x12394C | os_power_off is 0x13E99C | high |
| 0x11FF94 pump_handler_powerdown | — | bare `rets` (E2 stub_ret_129640), anti-jerk publish hook | high |
| 0x11EFA0 obd_m01_pid13_case | — | name looks wrong: copies 0xC012/0xC013 → 0xE642/0xE643, only caller pwr_state_machine | med |
| 0x1286F0 FUN_1286f0, caseD_0..6 0x12866A-0x1286DA | separate functions | parts of crank_output_enable_seq 0x128654 | high |
| bit_map.tsv | E2 FD1A.F → FD16.6, FD1C.0 → FD6E.6 (1 vote each) | E0D0.6 / E0D0.5 (byte flags) | high |

The E3 Ghidra export has no disassembly for 0x1286F6-0x128739, 0x128AF0-0x128B31, 0x128B74-0x128BB5,
0x12A65A-0x12A69B (this is also why `fdiff.py` shows those functions as changed); checked on raw bytes: relocation only.

## 6. Not resolved

- Meaning of FD56.2 (hardware/variant flag) and of 0x11CDCC / 0x11EFA0 (§1).
- Axis and effect of the changed full-load curve cal 0x977.
- New option bits cal 0x13B.1/.6, 0x13F.5/.6, cal 0x140: readers are outside scope (0x13F: 0x11E0BA, 0x11E694,
  0x11EA56, 0x12CDA8, 0x12D726, ...; 0x140: 0x1330E6).
