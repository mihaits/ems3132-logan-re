# E3 port findings — scope f (0x12A8B8–0x1307FF)

Ignition final advance and output stage, knock evaluation and retard control, idle / torque pieces, lambda state
machine. Docs: `../fn_docs/b23.md`–`b26.md`. Names: `../names/e3_f.json`. Ledger: `../ledger/explained_e3_f.tsv`
(2 runs, 132 bytes, code heads missing from the export). Saved from the scope-f agent's report.

## 1. Retard patch point (projects/nitrous/PATCH_RETARD.md)

The patch range in E3 is **0x12B55E–0x12B573** (file 0x2B55E), inside `ign_final_advance` 0x12B4BE (E2 0x12B8B4).
The function is identical to E2 after relocation, with the patch at the same offset (+0xA0).

| Item | E2 | E3 |
| --- | --- | --- |
| Original bytes | `c2 f4 53 03 68 41 2d 07 c2 f4 53 03 68 42 2d 03 f3 f8 6f e2 c0 89` | `c2 f4 50 01 68 41 2d 07 c2 f4 50 01 68 42 2d 03 f3 f8 9d e2 c0 89` |
| Override option byte | cal 0x0353 = 0 (dead) | cal 0x0150 = 0 (dead) |
| RAM in the override | 0xE26F | 0xE29D |
| r9 at the patch point | signed advance after knock subtract, before 0..255 clamp | same: per-cylinder knock retard E145[cyl] subtracted at 0x12B55C, clamp at 0x12B574 |
| Relative jumps | — | unchanged; no fix-up needed |
| Spare cal for N | 0x0D1F..0x0D22 | **0x0B1C..0x0B1F** (all 0; read only when cal 0x014D bits 4/3/2 are set, and cal 0x014D = 0) |
| Patched `movbz r4,N` | `C2 F4 1F 0D` | **`C2 F4 1C 0B`** |
| Alt-map flags to avoid | FD50.0 / FD50.8 / FD26.6 | **FD4A.12 / FD4C.4 / FD20.9** |
| Knock fixed fallback | cal 0x034F = 0x0E (5.25°) | cal 0x014C = 0x0E + (0x80 − map 0x13B1); the map is all 0x80, so the result is the same |

- Surrounding logic is identical (high): mode-sum call, cal 0x014D options, cylinder loop, clamp, stores to
  `ign_adv_cyl` 0xE114..0xE117, `ign_adv_next` 0xE119 and history 0xE11A..0xE11F.
- An arming bit in a flag word must use the E3 bit address; a port pin (0xFFxx) does not move.

## 2. Functional E3 vs E2 changes

| What | Where (E3) | Effect | Conf |
| --- | --- | --- | --- |
| New knock adaptation: per-cylinder factor E170[4], 4 load cells × 4 cylinders in E6FF[16], global weight E686, combined factor E174, mean E175 | 0x12F6F4–0x12FE62 (15 `knk_oct_*` functions); hooks in `knk_retard_control` 0x12EED2, 0x12E992, 0x12E9AC, 0x12EABE, init lists 0x12C516/0x12C5E8, 0x12C712 | With cal 0x0137 bit 5 set, adaptive retard = 0x100 − (E170[cyl] + E174). **cal 0x0137 = 0x00 and all its tables are neutral/zero in S110140023A: inactive, applied retard equals E2.** The key-on routine still runs; E686 = 0 after every key-on with this calibration | med |
| F78E = E686 high byte (0xFF on FD8C.9) | `knk_oct_adapt_publish` 0x12F7A4, called from `os_task14_cc0` | F78E is KWP LID 0xAA byte 12 (scope d) | low |
| `knk_retard_control` limp path and cold branch | 0x12F3E2–0x12F426 | include the (0x80 − E174) and map 0x13B1 terms; neutral values → same as E2 | high |
| `vss_network_speed` absorbs the head of E2's quarantined network-speed/immobilizer routine | 0x12A98C | now called by `os_job0_32ms`; cal 0x013E bit 6 = 0, so the network speed path is skipped (as in E2) | med |
| `jmpr cc_C` → `cc_ULE` in `ign_antijerk_idle_corr` | 0x12BCD0 | only the tie case (E3B6 == rpm8) changes branch; correction 0 either way | med |
| `lam_state_machine` state-0 wait curve | 0x130110 | 13-point coolant axis cal 0x1485 + curve cal 0x2D54 (E2: generic 9-point axis prog 0x111ADB + curve cal 0x27F4); same end points, finer cold resolution | med |
| Init/call lists | 0x12C516, 0x12C5E8, 0x12C712 | add the `knk_oct` init/reset/key-on calls and new function 0x11EF6C | high |
| `hw_init_os_tick_cc26` moved | 0x12FFDE (E2 0x13DCEA, byte-identical), called by `init_main` at 0x1185AC | none | high |

No new OBD monitor or DTC in this range. The downstream-O2 trim (`lam_rear_*`) already exists in E2; it moved to
0x131036–0x1313D4.

## 3. Calibration differences seen through this code (E2 → E3)

| E3 cal (E2 cal) | E2 → E3 | Effect |
| --- | --- | --- |
| 0x013B (0x033E) | 0x84 → 0xC6 | **bit 6 turns on the `ign_altmode_state_calc` / `aux_output_fdb4_9` (FDB6.9, FD6C.10) logic**, always off in E2 |
| 0x0132 `fuel_options` (0x0335) | 0x80 → 0x88 | **bit 3 enables the downstream-O2 trim** (`lam_rear_enable` requires it) |
| 0x013F `ac_option_bits` (0x0342) | 0x12 → 0x72 | bits 5 and 6 newly set |
| 0x0B26 (0x0D29) | 0x02 → 0x05 | idle-spark-mode band 64 → 160 rpm above target |
| 0x1078 idle target curve (0x127B) | cold points 1248/1248/1200/1152/1072 → 1200/1200/1152/1104/1056 rpm | cold idle target up to 48 rpm lower |
| 0x1222 (0x1425) | 0x0D → 0x05 | floor for re-seeding the knock adaptive retard |
| 0x1493 `lam_ol_default` (0x1555) | 0x99 → 0xA8 | richer open-loop default |
| 0x1496 (0x1558) | 0xBB → 0xBA | full-load minimum |
| 0x0ECA, 0x0EEF, 0x0EF2..0x0EF4, 0x0EF6, 0x0F0A | changed | `ign_retard_terms_calc` tuning |
| 0x0DBF, 0x0DD3 | changed | anti-jerk / idle spark table entries |
| 0x103F, 0x1043 | changed | off-idle air conditions |
| 0x1214..0x1216 (0x1417..0x1419) | A1 A1 A1 → 8F 7D 6B | no direct reference found (low) |

New calibration areas: 0x0137, 0x1351..0x13C0, 0x1465..0x1484, 0x2D12..0x2D53 (knock adaptation), 0x1485 / 0x2D54
(lambda curve).

## 4. Wrong ported names and map entries

| Ported (wrong) | Correct E3 | Evidence |
| --- | --- | --- |
| 0x11BDB4 `pwr_relay_mode_init` | 0x1381EC `pwr_relay_mode_init` | byte compare |
| 0x12F976 `out_main_relay_hold` | 0x1381F8; 0x12F976 is `knk_oct_map_lookup` | byte compare |
| 0x12FFF8 `pwr_relay_mode_set` | 0x138206; 0x12FFF8 is an unreferenced return-0 stub | byte compare |
| 0x1381EC / 0x1381F8 / 0x138206 restart_* names | `restart_coolant_capture_deferred` 0x13826A, `restart_counter_init` 0x13827A, `restart_mode_select` 0x13828A | E2 bodies, same list positions |
| 0x12F8E6 `obd_m01_pid20_case` | `knk_oct_adapt_init` | decompiled code |
| 0x11FF96 `pump_handler_powerdown2` | `lam_heater1_drive` (0x11FFB2 = `lam_heater2_drive`); `pump_handler_powerdown` / `_powerdown2` are 0x128A62 / 0x128A6E | byte pattern |
| func_map E2 0x13DCEA → 0x13E93C | 0x12FFDE | byte-identical |
| E2 immobilizer routines 0x13C7B2 / 0x13C794 | 0x13D3C4 / 0x13D3A6 | call-list positions (not analysed) |
| FUN_1395E4 | `sens_temp_reset_pair` | body |
| E2 0xE686 | E3 0xE6FA; E3 0xE686 is a new variable | operand compare |

## 5. Export artefacts (not code changes)
- Ghidra splits switch bodies into `caseD_n` functions in E3 only (0x12C798, 0x12CD7A, 0x12EB74, 0x130026); parent
  plus cases match E2 instruction for instruction. Jump tables moved prog 0x530A/0x5314/0x5320/0x532A/0x5334 →
  0x55EC/0x55F6/0x5602/0x560C/0x5616.
- The export is missing 0x12B6AA–0x12B6EB, 0x1302E4–0x130325 and the instruction at 0x12EDC8.
- fdiff reads the immediates 0x3000, 0x4000, 0x7FFF as addresses.
- DPP operands 0x4000..0x7FFF address prog 0x110000 + (operand − 0x4000), so `q.py cal` on them shows unrelated
  bytes; the dwell offset "0x612A" is prog 0x11212A = 0x00.

## 6. Unresolved
- Why the knock adaptation is in the code but calibrated off; meaning of FD26.15 / FD28.0.
- The load driven by the cal 0x013B bit 6 output path (FDB6.9).
- What E3 0xE197 is (input of `idle_fast_governor`).
- Readers of cal 0x013B bit 1, cal 0x013F bits 5/6, cal 0x1214..0x1216.
