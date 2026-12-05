# Gap g_cal (E3): calibration bytes, file 0x8000-0xFFFF

Byte-coverage closure of the E3 calibration (`firmware/extracted/logan16_S110140023A_E3_full.bin`). Result:
**0 unexplained bytes** in 0x8000-0xFFFF (`python3 -I re/tools/ledger.py --ver e3`). The explanations are in
`re/e3/ledger/explained_e3_j.tsv`. That file sorts before `re/e3/ledger/explained_e3_port.tsv`, so where the pattern-ported E2
notes were wrong for E3 (or wrong in E2 already) the E3 note wins. Corrections are marked below.

Conventions: cal offset = file offset - 0x8000; runtime = 0x108000 + cal offset (DPP0 = page 0x42).

## 0. How the run list was closed

| Step | Effect |
| --- | --- |
| Start | 41 calibration runs unexplained (after the E2 explanations ported by pattern) |
| Recovered table calls | The E3 export lost the head of `extmod_duty_calc` 0x12A65A (0x12A65A-0x12A69B not disassembled). The byte scan for `calls` to the lookup routines found only that site group; three rows added to `re/e3/tables/indirect.tsv` -> tables 0x0A2B, 0x0AF3, 0x0ADF (278 tables). Closed the 222-byte run at 0x8A2C. |
| Recovered scalar reads | 170 direct and indexed cal references present in the E3 disassembly (or in the lost function heads, decoded from the bytes and matched to E2) were missing from `calrefs.tsv` (functions ac_request 0x11E2AA, lam_adapt_run 0x135D16, ign_mode_advance_sum 0x12B6AA, lam_controller 0x1302E4, diag_model_load 0x13423C, ...). Added; `coverage.py` re-run -> 1460 scalars. References 0x0200-0x023F from OS/NVM functions were left out (not calibration: same value in E2 and E3, consistent with the E2 export). |
| Hand explanations | the remaining 29 runs plus all ported E2 notes, re-checked: table below |
| Ledger tool defect | `ledger.py` sizes a byte *column* axis as 2 bytes (it treats a missing `kind` as equidistant). Column axes 0x1366, 0x1370, 0x1A38 are therefore explained explicitly. `coverage.py` sizes them correctly. |

## 1. Layout change E2 -> E3 (high)

| Item | E2 | E3 |
| --- | --- | --- |
| ID block | cal 0x0000-0x005B `F000F005RE1F00F0...S120146075E0F0` | cal 0x0000-0x005B `RE043000RE043043000000RE043000111RE00043000000111RE00043000000111RE0004300000010126208AA  43` |
| CRC init word (cal 0x005A) | 0x3046 | 0x3334 |
| Override/pointer lists | six blank 82-byte lists cal 0x005E-0x0249, readers 0x13C6E8/0x13C762 | **absent**; 0x13C6E8 has no E3 counterpart. `func_map.tsv` pairs E2 0x13C762 with E3 0x11EF4C only by neighbour (score 0.61): 0x11EF4C reads ADDRSEL2 and no calibration, so no list reader survives (med). E2 cal 0x025E = E3 cal 0x005E |
| Further shift | - | 3 bytes removed between cal 0x00B0 and 0x00EF (E2 0x02F2 = E3 0x00EF) -> E2 - 0x203 from there; more shifts where E3 inserted data (cal 0x1340-0x13B0 new knock tables, 0x2A00+, 0x2D12-0x2D4A, 0x3400+) |
| End of used calibration | cal 0x7FCF (file 0xFFCF) | cal 0x77DF (file 0xF7DF) |
| CRC record | file 0xFFE0 | file 0xF7F0 |
| App-valid byte | cal 0x7FF2 = 0xF0 | cal 0x7FF2 = 0xF0 (unchanged) |

## 2. Identification and stamps

| File | Category | E3 content | Conf |
| --- | --- | --- | --- |
| 0x8000-0x805B | string_id | ID ASCII above. Outside the CRC range (start 0x10805E). Word 0x805A = CRC init 0x3334, read by boot 0x2810 at 0x2ABE via far pointer prog 0x110462 | high |
| 0x805C-0x805D | padding | FF FF | high |
| 0xF7DC-0xF7DF | checksum_stamp | 9B CA DB 00 = last 4 bytes inside the CRC range (same bytes as E2 0xFFCC) | high |
| 0xF7F0-0xF7FB | checksum_stamp | CRC descriptor `{0x7E7B, 0x0001, start 0x10805E, end 0x10F7DF}`, far pointer at prog 0x11045E; boot 0x2810 reads word0 at 0x2B90 | high |

**Correction to E2 g_cal §5:** the record word0 is a real CRC16/A001: init = cal word 0x005A, range start..end.
Recomputed: E3 CRC(init 0x3334, 0x805E-0xF7DF) = 0x7E7B; E2 CRC(init 0x3046, 0x805E-0xFFCF) = 0xF5FF. Both match the
stored word0 (high). The 9B CA DB 00 bytes are inside the range in both images.

## 3. Arrays, records and tables (data_table / descriptor)

| File | Cal object | Reader (E3) | Conf | Note |
| --- | --- | --- | --- | --- |
| 0x80AA-0x80B0 | byte array [0xE098] at 0x00AA | lam_adapt_learn 0x11F872 | med | extent inferred |
| 0x80B1-0x80BA | byte array [0xE098] at 0x00B1 | lam_adapt_learn 0x11F920 | med | extent inferred |
| 0x89A9-0x8A04 | dtc2 fault-counter step table, 46 x {step, ageing mask (0x55 = none)} | dtc2_set_clear_fault 0x129DFC, 0x129D0A-0x129D34 | high/med | **corrects** E2 "full-load/enrichment array" |
| 0x8B1C-0x8B1F | ign_spare_cyl_offsets[4] | ign_final_advance 0x12B53E | med | all 0 |
| 0x8D46-0x8D4C | 7-byte array 0x0D46 (all 0x10) | os_overrun_dashpot_eval 0x12C07E | med | **corrects** E2 "dwell alt map cells" |
| 0x8D54-0x8D5A | 7-byte array 0x0D54 | ign_antijerk_idle_corr 0x12BC0A | med | |
| 0x8DDC-0x8DE2 | 7-byte array 0x0DDC | ign_antijerk_idle_corr 0x12BF58 | med | |
| 0x906E-0x9071 | idle_target_min[4] | idle_target_rpm 0x12E10C/0x12E12E | med | |
| 0x90D7-0x90FE | knk_ratio_offset[20] 0x10D7, knk_ratio_gain[20] 0x10EB | knk_eval_cylinder 0x12E642/0x12E652 | high | |
| 0x9203-0x9216 | knk_hiload_thr[20] 0x1203 | knk_eval_cylinder 0x12E5FA | high | |
| 0x9219-0x921D | knk_recovery_delays[5] | knk_recovery_delay_set 0x12EEBC | high | |
| 0x9227-0x9276 | knk_window_start_cyl1..4 [20] | knk_eval_cylinder 0x12E924-0x12E942 | high | |
| 0x9280-0x9293 | knk_window_len[20] 0x1280 | 0x12E964 | high | |
| 0x92B1-0x92B8 | knk_freq_cyl_ofs[4], knk_gain_cyl_ofs[4] | 0x12EBCC, 0x12EE1E | high | |
| 0x931D-0x9330 | knk_int_tc[20] | 0x12EE44 | high | |
| 0x9360-0x9374 | axes 0x1360, 0x1363 (2-point zone axes), 0x1366, 0x1370 (4-point column axes) | knock adaptation 0x12F990, 0x12FA7C, 0x12FE2E | high | **new in E3**, dormant |
| 0x9630-0x966B | 3 x 20-byte RPM arrays 0x1630/0x1644/0x1658 | load_transient_model 0x132200/0x1321E8/0x1321DA | high | |
| 0x96C5-0x9701 | SID 0x30 actuator parameter records, 4 B at 0x16C6..0x16FE | pool prog 0x1121B0 -> kwp_io_control 0x122FD6 | med | **corrects** E2 "cranking/ignition block" |
| 0x9843-0x98B1 | dtc_debounce_cfg, 37 x {confirm thr, default count, step} | 0x1341E4, dtc_confirm 0x1353BE, dtc_report_fault 0x134BDC, ... | high | **corrects** E2 "3-byte ignition step records" |
| 0x9A38-0x9A45 | column axis 0x1A38 (13 pts) of word map 0x3108 | diag_mon_d_compute 0x13702A | high | |
| 0xA224-0xA229 | vss_gear_table, 6 N/V thresholds per gear | gear-detect loop 0x13CA8A | high | E3 00 DA 7A 57 3E 25, E2 00 D6 75 4F 3A 2D; **corrects** E2 "dead-time tail" |
| 0xA2A2-0xA2B7 | KWP LID 0x80 identification bytes | RDLI address pool prog 0x1116C2-0x1116ED | med | BCD 8200915312, '001', BCD 8200598393 |
| 0xA2BD-0xA2C1 | BCD 8200661124 inside the Mode 09 block | none | med | E2 slot also unread |
| 0xAA4A-0xAA5D | lam_adapt_ls_coeff_a[5]/_b[5] | lam_adapt_learn 0x11F9D6/0x11F9DA | high | |
| 0xAC6C-0xAC75 | 5-word array 0x2C6C | dtc2_status_rollup 0x12A006 | med | **corrects** E2 "rev-limiter margin words" |
| 0xACEA-0xACF9 | knk_threshold_alt[4], knk_threshold[4] | knk_eval_cylinder 0x12E6A4/0x12E6AE | high | |
| 0xAE7A-0xAEC3 | dtc_code_table, 37 words | 0x135736, dtc_get_code 0x135718 | high | **corrects** E2 "idle/load sequence table" (E2 FIRMWARE §10 already had it right) |
| 0xAEC4-0xAECB | dtc_mil_mask, 4 words | dtc_update_mil 0x134D54, 0x13502E, 0x1353A2 | high | |
| 0xB386-0xB38D | 4 parameter words of sensor descriptors | descriptors prog 0x62CC/0x6320 (IAT), 0x6332 (coolant) | med | |
| 0xB500-0xB527 | 10 CAN message-object config dwords | table prog 0x1107AE, CAN init 0x11A4F2 | high | same values as E2; **corrects** E2 "crank-sync tooth ratios" |
| 0xB539-0xB542 | can_nm_handler per-channel steps (dec 0x3539, inc 0x353E) | 0x11AEEA, 0x11AF26 | high | |
| 0xB544-0xB555 | C-runtime init entry: value 1 + copy record to RAM 0xF7B8 (lib_rand seed) | consumer not located | med | E2 same at 0x2FDA |

## 4. Bytes with no reader (unused_constant)

| File | Bytes | Conf |
| --- | --- | --- |
| 0x87DB-0x87DD | 3E 80 41 (E2 3E 85 41) | low |
| 0x8888 | 00 | low |
| 0x9375-0x9378 | 00 00 00 00 | low |
| 0xAA42-0xAA45 | AE 07 32 F3 (also unread in E2) | low |
| 0xAA60-0xAA61 | 17 00 | low |
| 0xAC5C-0xAC5F | 00 00 FF FF | low |
| 0xADE4-0xADE7, 0xADEA-0xADF3 | 0/FFFF/0x0780/0xEC00/0x4380 words | low |
| 0xB543 | FF | low |

"No reader" means: no direct, indexed (`[rN+#addr]`) or immediate reference in the E3 disassembly, and no 16-bit or
far pointer to the bytes in program flash. Dynamic pointer arithmetic from a neighbouring base cannot be excluded.

## 5. Ported notes that did not apply

`re/e3/ledger/explained_e3_port.tsv` line `0a95a 0a95b` ("same offset") points at erased 0xFF in E3; restated as erased.
Its other lines are restated with E3 readers in `explained_e3_j.tsv` (several E2 descriptions were wrong, see §3).

## 6. Comparison with the stock calibration file (high)

`firmware/reference/s110140023a_8201010375.bin` (stock 32 KB calibration 8201010375) differs from this image in 27
bytes; every other byte, including all of 0x77E0-0x7FFF except the two below, is equal.

| Cal | This image | Stock | Meaning |
| --- | --- | --- | --- |
| 0x0051-0x0055 | ASCII `26208` (ID `10126208AA`) | `44315` (`10144315AA`) | calibration ID, outside the CRC range |
| 0x1A9C-0x1A9F | 0A 16 16 15 | 00 02 05 0A | after-start idle-air curve, first 4 points (data) |
| 0x1BA7-0x1BAA | 13 13 13 13 | 00 03 05 0D | after-start idle-spark curve, first 4 points (data) |
| 0x22A3-0x22A6 | BCD 8200915312 (with 0x22A2) | BCD 8201010375 | part number, LID 0x80 |
| 0x22B5-0x22B6 | 02 22 | 03 23 | LID 0x80 field (meaning not confirmed) |
| 0x22C5-0x22CB | ASCII `8200915312` | ASCII `8201010375` | part number, Mode 09 block |
| 0x77F0-0x77F1 | 0x7E7B | 0xFEA3 | CRC word; CRC16/A001(init 0x3334, cal 0x005E-0x77DF) gives 0x7E7B for the image and 0xFEA3 for the stock file (recomputed) |
| 0x7FF2 | 0xF0 | 0xFF | "programmed" marker (set by the boot loader after a flash, not part of a calibration file) |

The CRC recomputation also confirms the E2 algorithm on a third file. A modified calibration therefore needs only the
word at cal 0x77F0 recomputed. The ID block 0x0000-0x005D is outside the range, but its last word (cal 0x005A) is the
CRC init value, so changing the ID tail changes the expected CRC too.
