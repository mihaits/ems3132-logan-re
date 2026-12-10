# Gap g_cal — unexplained calibration bytes (file 0x8000–0xFFFF)

Byte-coverage closure for the calibration region. At the start of this pass the ledger
(`re/e2/ledger/unexplained.tsv`) listed **53 runs / 1361 bytes** in `0x8000–0xFFFF` with no code,
table, scalar, direct data-reference or erased-flash explanation. After this pass **0 bytes remain
unexplained** in scope (`re/e2/ledger/explained_g_cal.tsv`).

Method: every run sits between memref-referenced anchor bytes (the "scalars" the ledger already
accounts for). Each run was matched to its enclosing calibration object by (a) the nearest preceding
named symbol in `re/e2/names/merged.tsv`, (b) the reader function obtained from
`q.py xref <runtime-addr>` on the flanking anchor (runtime = file offset + 0x100000, i.e.
`0x108000 + cal_off`), and (c) the byte shape (monotonic = axis/curve, record groups, 0xFFFF
terminators, all-zero = blank). Confidence is **high** where a named symbol + reader pin the object,
**med** where the reader is known but the per-byte meaning is inferred, **low** where the object is
blank or the structure is only inferred from shape.

File-offset → runtime: `rt = 0x108000 + (file − 0x8000)`. The 16-bit DPP form of a cal object is
`file − 0x8000` (DPP0 = 0x42 maps 0x0000–0x3FFF onto 0x108000).

---

## 1. Identification header 0x8000–0x805D  (string_id / padding)

`0x8000–0x805B` is a 92-byte ASCII block, `0x805C–0x805D` is `FF FF`:

```
F000F005RE1F00F0000000RE1F0000111RE100F0000000111RE100F0000000111RE100F0000000S120146075E0F0
```

Renault/Siemens software & calibration identification strings (`RE1F…`/`RE100F0` markers match the
application header at file 0x10000 "RE1F…"; `S120146075E0F0` is a part/version token). This block sits
**before** the CRC-covered calibration: the flash-tool checksum record (see §5) gives
`start = 0x10805E`, so byte 0x805E is the first real calibration variable and 0x8000–0x805D is pure
identification metadata. No application control code reads the strings; the only nearby code touch is
the boot download/handshake, `tp_state_machine` (0x2810), which reads the word at 0x805A. The trailing
`FF FF` is filler terminating the string block at the 0x805E boundary.

| Run | Category | Meaning |
| --- | --- | --- |
| 0x8004–0x8059 | string_id | ASCII id strings (0x8000–0x8003 `F000` already memref'd) |
| 0x805C–0x805D | padding | `FF FF` terminator before cal data |

Confidence: high that these are id strings / padding; med on the exact field split (the tokens are not
length-prefixed).

---

## 2. Override / pointer-list descriptor blocks 0x805E–0x8249  (descriptor)

Six fixed 82-byte (0x52) blocks with bases **0x805E, 0x80B0, 0x8102, 0x8154, 0x81A6, 0x81F8**. All six
are **all-zero** in this calibration; the ledger split them into seven zero runs because a handful of
anchor words are memref'd inside them.

Readers (evidence):
- **FUN_13C6E8** (0x13C6E8, called from task-9 dispatch 0x138780) reads the first word of each of the
  six blocks at consecutive instructions 0x13C726/2C/32/38/3E/44 and tests whether **all six are zero**;
  if so it sets `DAT_00C000 = 0x10`. It also calls `FUN_13C762(0x1A6, 0x10)` on block #5.
- **FUN_13C762** (0x13C762) interprets a block as `{ word[0] = count N; word[1..N] = entries }`. For each
  entry it treats the value as an address: if `> 0xDFFF` it performs a (no-op in the decompile)
  touch/write at `(entry & 0x3FFF) + 0x108000`, then writes the status byte `param_2` to `DAT_00C000`.
  With count = 0 (this cal) the loop never runs.
- **FUN_11A422** (0x11A422, init path, callers 0x11A832/0x11A414) reads the config word pair at
  **0x8080/0x8082** (both zero) while building RAM defaults.

Interpretation: a run-time override / patch pointer-list facility (per-block `{count, pointer[]}`
tables with a per-block status code), **unused/blank** in the E2 calibration. The blocks occupy
0x805E–0x8249; 0x824A–0x825D is erased `0xFF` (ledger "erased").

| Run | Block (base) |
| --- | --- |
| 0x8060–0x807F | #1 (0x805E) body |
| 0x8084–0x80AF | #1 tail / #2 (0x80B0) header; config pair 0x8080/0x8082 |
| 0x80B2–0x8101 | #2 (0x80B0) body |
| 0x8104–0x8153 | #3 (0x8102) body |
| 0x8156–0x81A5 | #4 (0x8154) body |
| 0x81A8–0x81F7 | #5 (0x81A6) body — applied by FUN_13C762(0x1A6,0x10) |
| 0x81FA–0x8249 | #6 (0x81F8) body |

Confidence: med on the `{count,pointer[]}` layout (proven by FUN_13C762's loop), low on the functional
purpose (blocks are blank, so the applied behaviour is never exercised here).

---

## 3. Calibration data tables / curves / arrays  (data_table)

These runs are the **bodies** (elements [1..n], extra columns, or sibling arrays) of calibration maps,
curves and parameter arrays whose base element is a memref'd anchor. The reader is the function that
reads the anchor; many maps are reached through `lib_interp2d_u8`. Grouped by subsystem:

### Lambda / fuel
| Run | Object | Reader | Conf |
| --- | --- | --- | --- |
| 0x82AB–0x82AE, 0x82B2–0x82B5, 0x82B9–0x82BA | lam_adapt band/step constants (near DAT_1082A9/B0/BB) | lam_adapt 0x1212C4 | med |
| 0x89DE–0x89E0 | alt VE-map cells (after fuel_ve_map_alt 0x0923) | FUN_128452 | med |
| 0x8A8B | terminating cell of fuel_corr_e352_map (0x0A3A) | fuel map interp | low |
| 0x8BAD–0x8BF3 | full-load/enrichment level array (after fuel_fullload_hyst 0x0BA2) | FUN_1296AA | med |
| 0x8BF6–0x8C07 | fuel parameter bytes | FUN_128F94 | med |
| 0x96F3–0x972D | load_pred_curve (0x16E7) body + load map (curve then 0x40/0x20/0x60 plateaus) | load_transient_model 0x131BB6 | med |
| 0xA2E0–0xA2E3 | inj_deadtime_batt (0x2297) tail, dead-time-vs-battery curve 75 4F 3A 2D 10 07 | FUN_13BEC4 | high |
| 0xA73E–0xA741 | lam_purge_flow_map (0x2582) tail words | FUN_12958E | med |
| 0xA750–0xA757 | rev-limiter margin words (near fuel_revlim_warn 0x274C) | fuel_cut_logic 0x129A26 | med |
| 0xA87C–0xA87F, 0xA882–0xA889 | lam_int_window_hi (0x2834) / 0x2880 integrator-window tables | lam_read_sensors 0x13105C | med |

### Ignition / dwell / knock
| Run | Object | Reader | Conf |
| --- | --- | --- | --- |
| 0x8D22 | per-cyl spare offset, ign_spare_cyl_offsets (0x0D1F) | ign_final_advance 0x12B8B4 | med |
| 0x8F4A–0x8F4F | ign_dwell_map_alt_path_crank (0x0EF5) cells (const 0x10 column) | dwell_calc 0x12BDF4 | med |
| 0x8F58–0x8F5D | ign_dwell_map_alt_path_crank cells | ign_antijerk_idle_corr 0x12BF68 | med |
| 0x8FDF–0x8FE5 | ign_dwell_map_alt_path_crank tail (0x108FDF appears in decomp) | dwell_calc 0x12BDF4 | high |
| 0x92DB–0x9301 | knk_ratio_offset[20] (0x12DA) + knk_ratio_gain[20] (0x12EE) | knk_eval_cylinder 0x12E90C | high |
| 0x940C–0x9419 | knk_hiload_thr[20] (0x1406) body | knock retard 0x12F292 | high |
| 0x941D–0x9420 | knk_recovery_delays[5] (0x141C) tail + transient delay | knk_recovery_delay_set 0x12F266 | high |
| 0x942B–0x9479 | knk_window_start_cyl (0x142A) + knk_step_map_lo/mid/hi (0x1309/0x135A/0x13AB) | knk_retard_control 0x12F292 via lib_interp2d_u8 | high |
| 0x9483–0x9496 | knk_window_len[20] (0x1483) body | knk_chip_param_calc 0x12EF34 | high |
| 0x94B5–0x94BB | knk_freq_cyl_ofs (0x14B4)/knk_gain_cyl_ofs (0x14B8) bodies | knk_chip_param_calc 0x12EF34 | high |
| 0x9520–0x9533 | knk_int_tc (0x1520) body | knk_chip_param_calc 0x12EF34 | high |
| 0x9AFB–0x9B06 | 12-pt monotonic breakpoint axis (22 2A 32 … BC FF) before table 0x1B07 | ign/crank map axis | med |
| 0xA7CC–0xA7DB | knk_threshold_alt (0x27CC)/knk_threshold (0x27D4) per-cyl arrays | knk_eval_cylinder 0x12E90C | high |
| 0xAE1C–0xAE23 | map header before row axis 0x2E24 (word 83 F3 3E 06 ×2) | FUN_137F18 | med |

### Idle / A-C / torque
| Run | Object | Reader | Conf |
| --- | --- | --- | --- |
| 0x9272 | idle-target table cell (near idle_target_min 0x1271) | FUN_12E084 | med |
| 0xA524–0xA527 | A/C pressure diagnostic limit words (ac_press_diag_min 0x2524) | ac_torque_estimate 0x120B60 | high |
| 0xA52C–0xA53D | A/C / torque word array (0x252A; 0x10A52C in decomp) | FUN_120DA0 | med |
| 0xA542–0xA543 | A/C word after 0x2540 | FUN_120ED6 | med |

### Crank sync
| Run | Object | Reader | Conf |
| --- | --- | --- | --- |
| 0xAF97–0xAFBD | tooth-ratio parameter array (after sync_tooth_ratio_max 0x2F66) | FUN_11A09E | med |
| 0xAFD0–0xAFEB | crank-sync parameter record (0x2FCE) | FUN_11BC6C | med |

---

## 4. Record / descriptor tables  (descriptor)

| Run | Structure | Reader | Conf |
| --- | --- | --- | --- |
| 0x9787–0x97C3 | cranking/ignition parameter record block, mixed byte/word fields (after ign_crank_adv_fixed 0x175B) | FUN_134382 | med |
| 0x9906–0x9973 | table of 3-byte records, mostly `03 NN 00` (index/step descriptor sequence) | FUN_134382 | med |
| 0xA35D–0xA371, 0xA378–0xA37B | config/ID records: ASCII `001`, words, and 0xE000-range pointers (after ign_altmode_request_map 0x22FB) | FUN_13C668 | med |
| 0xA912–0xA939, 0xA940–0xA947, 0xA94C–0xA955, 0xA95A–0xA95B, 0xA95E–0xA963 | idle/load state-sequence table: word records separated by `FF FF` terminators (after load_iac_area 0x28D8) | FUN_1333D2, FUN_133D2C, FUN_1350CE | med |

The 0xA912+ table is the richest: contiguous word records (`05 01 20 01 15 01 10 01 25 03 00 05 35 03
35 03`) delimited by `FF FF`, read by two consumers (FUN_1333D2 at 0x1335B2, FUN_133D2C at 0x133D2E,
FUN_1350CE at 0x13513C). The 0xFFFF acts as an end-of-record / end-of-list sentinel.

---

## 5. Flash-tool stamps at end of calibration  (checksum_stamp)

| Run | Meaning |
| --- | --- |
| 0xFFCC–0xFFCF | Final 4 programmed calibration bytes `9B CA DB 00` at the region end (cal_cksum `end = 0x10FFCF`), isolated in erased 0xFF. Written by the external flash tool; no code reads them (xref 0x10FFCC empty). |
| 0xFFE2–0xFFEB | Body of the 12-byte flash-tool checksum record at 0xFFE0: `01 00` (=0x0001), `5E 80 10 00` (start = 0x10805E), `CF FF 10 00` (end = 0x10FFCF). |

The record's word0 (`F5 FF` at 0xFFE0–0xFFE1) is read by boot `tp_state_machine` (0x2810 @ 0x2B90).
Per `re/e2/subsys/diag_comm_boot.md §4`, word0 is **not** reproducible as any firmware CRC of
`[0x805E, end]`; the record is an integrity stamp written by the external flashing tool and is neither
recomputed nor enforced by the running firmware. `start`/`end` bracket the CRC-covered calibration
(0x805E … 0x10FFCF), which is exactly why the id header in §1 (below 0x805E) is outside it.

Confidence: high (matches the existing documented record in E3 and the diag subsystem analysis).

---

## 6. Result

`python -I re/tools/ledger.py` after writing `explained_g_cal.tsv`: **0 of 1361 bytes** remain
unexplained in 0x8000–0xFFFF (0 runs). No run in scope was found to be truly unused: the only
non-functional bytes are (a) the id-string padding `FF FF` at 0x805C, (b) the six blank override
pointer-lists 0x805E–0x8249 (a real, code-read facility that is simply empty in this calibration), and
(c) the external-tool stamps at 0xFFCC/0xFFE0. Everything else is live calibration data with an
identified reader.
