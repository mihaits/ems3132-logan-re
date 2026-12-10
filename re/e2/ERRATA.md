# E2 documentation errata

Errors in the E2 (`S110140011A`) documentation found during the E3 port (2026). Each was found while rewriting an E3
document ("Corrections to the E2 document" sections of `../e3/subsys/`, `../e3/questions/`, `../e3/gaps/`, the
findings files `../e3/port/findings_*.md` and `../e3/port/fixlist.md`) and was checked against the E2 code or data with
`python3 -I re/tools/q.py --ver e2`. The E2 documents themselves are left unchanged; read them together with this
list. Addresses in the "evidence" column are **E2** addresses (cal = calibration offset, file 0x8000 + off). The E3
counterpart of each item is in `../e3/FIRMWARE.md`.

"Checked" in the evidence column = re-read from the E2 code/bytes for this list; the others rest on the cited E3
document, where the same code was verified (E2 and E3 identical after relocation).

## FIRMWARE.md

| E2 document / section | Wrong statement | Correct statement | Evidence (E2) | Conf |
| --- | --- | --- | --- | --- |
| FIRMWARE §14.1 access byte | bit6 = requires immobilizer authorisation; bit5 = requires authorisation + engine running | bit6 = allowed only while **not** authorised; bit5 = refused only while authorised and running (FD6C.7). Corrected in §14.1 | asm 0x1241C0-0x1241F8 (allowed when `immo_is_authorized` = 0); car: `27 81` gate 0x124220 (same test) accepted only at ignition-on — checked 2026-12-08 | high |
| FIRMWARE §14.2 (unit-confirmed cells) | E280 battery ≈ high byte of V·2048 → V ≈ x/8 (med) | V = 8 + x/32: E280 = high byte of q12(max(E56C − 0x4000, 0) · 0x4000). Corrected in §14.2, row added to §8.2 | 0x13B730-0x13B764 — checked 2026-12-08; car logs 12.0 V engine off, 14.2-14.6 V charging | high |
| FIRMWARE §9.2 bit 9, §15 cal 0x033E (for the car) | FDB4.9 output disabled (cal 0x33E.6 = 0) | true for the E2 image (0x84) only: the car's calibration has cal 0x33E = 0xC6, bit 6 = 1, so the lamp driver 0x12FE4A (most likely the MIL) runs on the car. Corrected in §9.2 and §15 | car full read, cal 0x033E — checked 2026-12-08 | high |
| FIRMWARE §9.1 P2.5 / P2.8 / P2.9 / ch12, sensors_idle_ac §2-§4 | P2.5 unknown gear switch; P2.8 unknown load (or cabin blower); P2.9 power-steering switch; ch12 unknown (octane / fuel-grade candidate) | P2.5 reverse switch, **P2.8 power-steering pressure switch**, P2.9 heated-windscreen selection (and inverted, brake switch), ch12 information from an LPG ECU. Corrected in place | DDT2000 definition "SIRIUS32 - EMS3132 - Soft RE1" (LID A2 bit names) + car logs (FD7A = 0x98: VSS, A/C, PS connected; FD6C.3 only when steering at low speed) — checked 2026-12-08 | high |
| FIRMWARE §9.1 P2.5, FD7A row, §18 item 6; two_step README; logger `connected` | P2.5 "not connected on the car (FD7A.1 = 0)"; FD7A.1 = reverse switch connected | FD7A.1 is the latch "low-gear limit was used" (set with FD50.0, restored from NV FDD6.1) and FD6C.1 is read only when cal 0x033A bit 7 = 1 (car 0x00), so the car data cannot show the wiring. The service manual shows P2.5 unwired: reverse-lamp switch 155 wired to the lamp only. Corrected in place | 0x13BA12-0x13BA34, 0x13B8A2; car logs run 1-5 (FD6C.1 = 0, FD7A = 0x98); Logan service manual X90 (2004), plate 3-42 "Lumini mers inapoi": switch 155 → H66P → lamp 172 only; plate 3-49 (injection, K7M710): no wire from 155 to ECU 120 — checked 2026-12-08 | high |
| FIRMWARE §7.2, §14.1, fuel.md, sensors_idle_ac §2.2, names 0xFD6C, ERRATA row "fn_docs b25 idle_control" | FD6C.7 = engine running / synced | FD6C.7 = ignition on (+APC) (as q_os_rest §power states already said) | DDT2000 name; FD6C.7 = 1 in the engine-off car runs — checked 2026-12-08 | high |
| FIRMWARE §12, §14.1 (2026-12-08 row above), names 0xFD6E | FD6E.10 = authorise copy of FDFC.0 | DDT2000 names FD6E.10 "protected state" and FD6E.11 "code learned"; the car logs (11 = 1, 10 = 0) fit DDT. The code-derived meaning of FDFC.0 and the §14.1 gate polarity are **open** (FIRMWARE §18 item 16), not overturned | DDT2000 + car logs — 2026-12-08 | med |
| FIRMWARE §2.1, §13.4, §17 (row "0xF7F0") | the record at file 0xFFE0 `{F5FF, 0001, 0x10805E, 0x10FFCF}` is a flash-tool stamp, not checked by the firmware | it is the **calibration CRC descriptor**: CRC-16/A001 over cal 0x10805E-0x10FFCF, init = cal word 0x005A (0x3046); recomputed 0xF5FF = stored word. Checked by the boot background checker (tester routine 0x82, application self-test fault 0x36) | boot 0x2810 (word0 read at 0x2B90); recomputed — checked | high |
| FIRMWARE §13.4 | "Nothing is checked at run time" | the application starts the background CRC check of boot, program and calibration (fc78 = 0x1000); the report call-back posts faults 0x38 / 0x37 / 0x36. It does not block start-up (only cal 0x7FF2 does) | 0x12A08C `mov 0xfc78,r4` in 0x12A060; 0x12A5C2 posts 0x36/0x37/0x38 — checked | high |
| FIRMWARE §2.1, gaps/g_prog12 | bank-end words `9B CA DB 00` are tool-written checksum/signature stamps | a fixed block-end marker (decodes as `trap #0x65; rets`), also inside the calibration CRC range (cal 0x7FCC); not a checksum | cal 0x7FCC, 0x11FFFC, 0x13FFFC | high |
| FIRMWARE §3.1 slot 0x206 | 0x2810 = `tp_state_machine`, boot download/transport engine, inert unless a K-line download session is active | 0x2810 = **`cks_bg_verify_step`**, the background flash CRC checker (one byte per idle call); active once the application has started a check | boot 0x2810; caller 0x118564 | high |
| FIRMWARE §3.1 slot 0x222 | 0x3230 = 8 ms comm timer (decrements 0xFCA6) | 0x3230 decrements the **security-access delay** 0xFCA6 (1250 × 8 ms ≈ 10 s) | boot 0x3230 | med |
| FIRMWARE §3.2 table 0x110416 | slots [1..7] are diagnostic call-backs (slot [6] 0x12A5C2, named `tps_selftest_debounce`) | slot [6] is the **memory-check report call-back** of the CRC checker (faults 0x36-0x38); the name `tps_selftest_debounce` is wrong (E3 name `cks_report_callback`) | 0x12A5C2 — checked | high |
| FIRMWARE §3.2 table 0x110472 | [0] comm-start / response slot init; [6] dynamic-LID response builder; [10]/[11] immobilizer-authorisation gates; [12-15] OBD condition predicates | [0] session start (0xE6BE = 1); [6] "application has more to send" K-line hook; [10]-[15] boot permission gates (LIDs 0xF0-0xFF, upload, seed request, routine 0x82; function level only) | boot 0x0400-0x0466, 0x122812, 0x1228F2, 0x1241FE.. | med |
| FIRMWARE §4.4 | trap 0x64/0x65/0x66 store a counter address in 0xE7AC "with complement 0xE7AE" | 0xE7AE = address − 0x6393 (checked by `lib_check_pair_6393`) | 0x11BCD2 `sub 0xfe0c,#0x6393` — checked | high |
| FIRMWARE §4.5 | the CC22 ISR walks 40 step routines that bit-bang a serially clocked output frame | the steps are per-output diagnostic check / arm / SPI-send triples of the smart driver (bits 8-14) plus test edges on P8.5, P8.0 and P7.3; 0xFF1C is the constant-zero SFR, not an output | 0x116E82, table 0x11064E, 0x116F48 (`out_diag_ch_bit9_spi_send`) — checked | high |
| FIRMWARE §6.2 Dwell | F912 = 16 · CURVE_0E9C(battery) | F912 = 16 · (curve 0x0E9C(battery) · curve 0x0E98(RPM) / 128 + signed byte prog 0x111E40); this path is active because cal 0x340 bit 2 = 0; maps 0x0EA4/0x0EF5 belong to the unused path | 0x12BDF4 (0x12BDFC cal 0x340, 0x12BEE6 0xE9C, 0x12BEFC 0xE98, 0x12BF14 0x5E40) — checked | high |
| FIRMWARE §1.1 ch12, q_io §2 | thresholded on/off input "2.25 V, hysteresis" | plain 2.25 V comparison: upper and lower thresholds are both 0x1CD | 0x12B47E/0x12B482 `mov r13/r14,#0x1cd` — checked | high |
| FIRMWARE §8.2 coolant/IAT | scale 0.625·raw − 40 "med-high" | **high**: OBD PIDs 0x05/0x0F send round(raw·5/8), and OBD defines A − 40 °C | 0x124F5E | high |
| FIRMWARE §9.1 P2.7 | debounced (inverted) + duty capture; no consumer → spare | CC7 capture input of the alternative A/C PWM request (`ac_request`); used only with cal 0x340 bit 5 = 1 (not set). The debounced bit has no reader | `ac_request`, `isr_cc7_pwm_capture` 0x11778C | med |
| FIRMWARE §9.1 P7.0 | PWM channel 0, load unconfirmed — purge candidate (low) | canister-purge valve PWM: only the purge code programs PWM0 | purge 0x1263AA → PWM0 setter | med |
| FIRMWARE §9.1 P8.0 / P8.5 | output-request framework; loads unknown | **O2-sensor heaters**: P8.0 upstream (`lam_heater1_drive` 0x12FD9A), P8.5 downstream (`lam_heater2_drive` 0x12FDB6; never driven in E2 because cal 0x33E bit 1 = 0) | 0x12FD9A, 0x12FDB6 — checked | high |
| FIRMWARE §9.2 bit 9, §15 cal 0x033E bit 6, §17 row "FDB4.9" | optional aux output (0x12FE4A), disabled, purpose unknown | a lamp driver with steady / blink / bulb-check states, most likely the **MIL**; disabled in E2 by cal 0x33E bit 6 = 0 (enabled in E3) | 0x12FE4A (reads cal 0x33E, writes FDB4.9), 0x12FE00 — checked | med |
| FIRMWARE §9.5 fans | low fan on at 96 °C (cal 0x355 = 218) | cal 0x355 = **220 = 97.5 °C**; 218 is cal 0x357 (after-run stop, 96.3 °C); high fan > 226 (101.3 °C), overheat > 248 (115 °C) | cal 0x355 = 0xDC, 0x357 = 0xDA — checked | high |
| FIRMWARE §10 (cal 0x1787-0x19C3) | cranking/ignition parameter records and 3-byte step descriptors | cal 0x1787-0x17C3 = SID 0x30 actuator parameter records (IO-control pool); cal 0x1905-0x1973 = `dtc_debounce_cfg`, 37 × {confirm count, MIL-off count, report step} | `dtc_confirm` 0x134D86 (`mov r1,#0x1905`) — checked | high/med |
| FIRMWARE §10, §14.5 (cal 0x2912-0x2969) | one 37-word DTC P-code table | three blocks: 37 code words cal 0x2912-0x295B, **MIL mask** cal 0x295C-0x2963 (4 words), misfire code words cal 0x2964-0x2969 (0x2956/0x2958 are inside the code table) | 0x134DC6 `mov r4,[r2+#0x295c]` — checked | high |
| FIRMWARE §10, §14.1, §14.2 | memory windows prog 0x111A28 / 0x111A70 are all 0xFF → WriteMemoryByAddress and DDLI 0xE1 locked | the windows hold real values: RAM {0xE000+0x5D0, 0xE62E+0x150, 0xE780+0x14, 0xE7AC+0x14, 0xE7C0+0x40, …}, flash {0x108000+0x0E, 0x10805E+0x2DA2, 0x110000+0x0E, 0x1104F0+0x2FB10}; the services work inside them | file 0x11A28 / 0x11A70 bytes — checked | high |
| FIRMWARE §11 routines | `nvm_restore_all` 0x1192B0, `nvm_save_all` 0x1197E0 | roles reversed: 0x1192B0 **writes** the snapshot (only erases/programs flash via `flash_program_copy`), 0x1197E0 **reads** it (flash → RAM); 0x119C28 `eep_find_newest` returns the first blank sub-page; 0x137CE8 (`nvm_powerdown_save`) is the start-up load | callees of 0x1192B0 (0x13DE18, 0x13DDE4) and 0x1197E0 — checked | high |
| FIRMWARE §11 | fast power-down subset 0x111F72 = first two blocks | group 0x111F72 is used by the **start-up** loader 0x137CE8 (reader with r12 = 0x5F72 when FD44 bits are clear); power-down always writes group 0x111F4E | 0x137D04 `mov r12,#0x5f72; calls 0x1197e0` — checked | high |
| FIRMWARE §11 health bits | 0xFD58: 0x2000/0x4000 = error/virgin | 0x2000 = both banks blank (virgin), 0x4000 = no valid snapshot (blank or footer mismatch); 0x1000 CRC OK, 0x0800 record write error, 0x0400 flash program done, 0x0080 snapshot loaded | reader 0x1197E0; both-blank sets 13+14 at 0x119830, re-traced 2026-12-08 with the start-up order (FIRMWARE §11) — checked | high |
| FIRMWARE §13.1 | a separate branch (state 9) handles fast-init / odd-parity address bytes | only 5-baud init is accepted; `kline_init_sm` is the whole link-layer state machine (state 9-12 path purpose low) | boot 0x1E0C | high |
| FIRMWARE §13.2 | handlers 0xEDA transfer data, 0x115C flash program/erase | 0x115C = memory read (SID 0x35), 0xEDA = flash write (SID 0x34 sub 0x81/0x82), 0x1258 = RAM write (SID 0x3D), 0xBF8 = send-key, 0xCD4 = flash erase, 0xD6A = flash CRC routine | boot command table 0x27A.. | high |
| FIRMWARE §13.3 | request-seed = sub-function 0x81, send-key = 0xFD | 0x81 / 0xFD = request seed, 0x82 / 0xFE = send key (handler 0xBF8). Purpose level only | boot 0x0B20/0x0B36 (0x81/0xFD), 0x0C28 (0x82) — checked | high |
| FIRMWARE §14.2 LID 0xA2 | E280 (battery) ≈ high byte of V·2048 → V ≈ x/8 | E280 = high byte of 4·(V·2048 − 0x4000): **V = 8 + x/32** (saturates at 16 V) | `adc_battery_filter` 0x13B730 (0x13B74E-0x13B764) — checked | med-high |
| FIRMWARE §14.2, §18 item 7 | cells E3AF, E0EC, E12B, E3D9, E31D, E36F:E36E, E391, E685 unnamed | E3AF = knock signal average (high byte), E0EC = external-module duty 2, E12B = knock adaptive retard max, E3D9 = `lam_factor_mean` high byte, E31D = purge flow high byte, E36F:E36E = filtered fuel rate, E391 = idle-air integrator high byte, E685 = idle-up adaptation counter | writers mapped by position from the E3 export | med |
| FIRMWARE §14.2 LID 0xAF | the 21 bytes are the DTC status words (implied: all faults) | word FDA2 is dumped only partly; the faults 30-36 (FDA3) are in **LID 0xAD byte 6** | record table 0x111840 | high |
| FIRMWARE §14.3 Mode 09 | InfoType 02 VIN, 04 CALID / 06 CVN from cal 0x2372-0x238B | the INFOTYPE mask cal 0x2EA = 0x30 advertises **03 and 04 only**; INFOTYPE 06 (CVN) returns the calibration CRC accumulator 0xFC7E of the boot checker; cal 0x2372 is the CALID | cal 0x02EA = 30 00 00 00 — checked; handler 0x124A82 | high |
| FIRMWARE §14.3 "Open", §18 item 8 | whether a scan tool gets OBD answers depends on cal 0x033C bit 0 | the bit only gates the copy to the CAN application queue (0x11A9D2); the K-line OBD answer does not depend on it (bench test still advised) | 0x11A9D2 | med |
| FIRMWARE §14.5 | confirmed copies 0xFDE4/E8/EC/F0, **pending** 0xFDE6/EA/EE/F2 | 0xFDE6.. is the **MIL page** (masked with cal 0x295C, cleared after 3 fault-free evaluations); E2 has no pending page or list | `dtc_confirm` 0x134D86 (0x134DA4, 0x134DC6) — checked | high |
| FIRMWARE §14.5 (implied by the DTC table and §14.3) | the 37 OBD faults are stored and light the MIL | with `dtc_debounce_cfg` byte 0 = 0 for every id, `dtc_confirm` always takes the clear path: **no OBD fault is ever confirmed or stored** (Mode 03 empty from this path) and the MIL driver is off (cal 0x33E bit 6 = 0); the Renault fault memory of the second engine still records faults | cal 0x1905.. (byte 0 = 0) — checked; 0x134D86 | high (code), med (car effect) |
| FIRMWARE §14.5 id 36 | misfire-group companion, no code | the **fuel-system monitor** `lam_adapt_run` (no P-code) | 0x1354F6 | high |
| FIRMWARE §14.5 ids 31 / 33 | "no code" slots without a monitor | id 31 = monitor E (`diag_mon_e_run` 0x1367DA), id 33 = monitor A (`diag_mon_a_run` 0x135188); both report, neither has a P-code | 0x1367DA, 0x135188 | med |
| FIRMWARE §15 cal 0x033F | bit5 = P8.5 O2 heater-2 output | bit 5 **set disables** the P8.5 heater-2 driver (`lam_heater2_drive` returns) | 0x12FDBA-0x12FDC2 `movb RL4,0x33f; andb #0x20; jmpr cc_NE` — checked | high |
| FIRMWARE §18 items 13-14 (2026-12-07) | the seed constant boot 0x3DA2 is not K-line-readable; it can only be inferred from seeds (probe) or bench-read | 0x3DA2 is the ~CRC-16/X.25 word of factory programming record 0 (boot 0x3D74-0x3DA3), returned by LID 21 F1 (boot 0x089C) with no SecurityAccess, also in application mode | car live 2026-12-08 (`21 F1` → `…5c 9d d8`); rule checked on 7/7 records of E2/E3/donor; checked | high |

| FIRMWARE §13.2 write path | `34 82` (program) needs FD0A.3, the program-erased flag | `34 82` writes when FD0A.3 **or FD0A.2** (calibration erased) is set: a calibration-only session can program into the non-erased program flash if it sends `34 82`. Corrected in §13.2; the flashers never send `34 82` outside a program erase. The earlier emulator result "34 82 refused" came from a hole in the Ghidra export (0x2E14-0x2E2A, the program-class end check of `boot_addr_range_valid`, missing from `export_named/disasm/000000.s`), now embedded in `projects/security_verifier/emu_boot.py` | `kwp_flash_write_block` 0x0EDA, 0x0F54-0x0F66; 0x2DBA-0x2E2E decoded with Ghidra from the image — checked 2026-12-10 | high |

## subsys/ documents

| E2 document / section | Wrong statement | Correct statement | Evidence (E2) | Conf |
| --- | --- | --- | --- | --- |
| subsys/os.md (boot export) | +0x206 → "0x2D78 background K-line/flash service" | +0x206 → 0x2810 `cks_bg_verify_step` (background CRC checker) | boot 0x200 table | high |
| subsys/os.md (mask table) | "0x7FFF, 0xBFC5, …" | single-bit clear masks 0x7FFF, 0xBFFF, 0xDFFF … 0xFFFE | table 0x11074E | high |
| subsys/os.md (`init_main`) | FD5A.13 = (flash 0x10FFFE ≠ 0xFFFF) described as a feature flag | the flag is written and never read in E2 | `init_main` 0x118576 | high |
| subsys/os.md (fatal traps) | trap 0x65 listed without users | trap 0x65 is raised only by the end-of-code guard words 0x11FFFC / 0x13FFFC | 0x11FFFC, 0x13FFFC | med |
| subsys/crank_isr.md | synced per-tooth table 0x110504…0x1105FA, 40 entries | **42 entries** (21 per revolution; second revolution from 0x110582) | prog 0x110504 | high |
| subsys/crank_isr.md | 180° copies of the 30° segment times "0xF9B2..0xF9A0" | 0xF9B2..0xF9BC (ascending; 0xF9A0 is the ADC scan timestamp) | 0x113836-0x11385E — checked | high |
| subsys/crank_isr.md (dwell) | table cal 0x0EA4 active, cal 0x340 bit 2 selects it; the other path uses 0x0E98/0x0E9C | reversed: with cal 0x340 = 0x02 (bit 2 clear) the curve product 0x0E98 × 0x0E9C + prog 0x111E40 is active; maps 0x0EA4/0x0EF5 unused | 0x12BDF4 — checked | high |
| subsys/crank_isr.md | trap 0x48 handler "not analysed"; CC22 sequencer purpose low | trap 0x48 = idle-stepper CC19 bank init; CC22 = output-driver diagnostic sequencer | 0x11692A, 0x116E82 | high |
| subsys/crank_isr.md (open question) | the channel field (9) of the injected-conversion descriptor does not match the MAP slot | descriptor word goes to ADDAT2, bits 12-15 = channel: 0x9000 = ch9 MAP, 0x2000 = ch2 knock — consistent | prog 0x110600 | high |
| subsys/ignition.md §2.1 | FD26.6 input (map 0x0504) is "channel 0" | A/D **channel 12** (RAM 0xF980) | 0x12B43E | high |
| subsys/ignition.md §2.2 | IAT correction range +16..−5 raw | **+16..−15 raw** (curve 0x1CFE minimum 113) | cal 0x1CFE — checked | high |
| subsys/ignition.md §2.2 | in the mode-2 entry test cal 0x0D29 (= 2) is added ("+2") to the cal 0x0D28 band | cal 0x0D29 **replaces** the band cal 0x0D28 (= 16) when FD4E.F is set; exit thresholds 0x0D2A/0x0D2B (56/41) chosen the same way | cal 0x0D28 = 10 02 38 29 — checked | high |
| subsys/ignition.md §2.2, fn_docs b23 `ign_antijerk_idle_corr` 0x12BF68 | E10A (anti-jerk) from tables 0x0F71..0x0FC2 selected by load bits; E10B (idle PID) from 0x0FD6/0x0FE6 | swapped: E10A (mode 1, anti-jerk) uses curves 0x0FD6/0x10A3/0x109A, map 0x0FE6, gear array 0x0FDF; E10B (mode 2, idle-speed PID) uses curves 0x0F71..0x0FC2 selected by start-class bits FD46.1..4 | 0x12BF68 (roles checked in the identical E3 code 0x12BB72) | med |
| subsys/ignition.md §2.4 | T1 = 3.2 µs/tick (20 MHz) | 4 µs/tick (16 MHz): the 5th dwell breakpoint 58·16·4 µs = 3.71 ms | T01CON 0x43 | high |
| subsys/ignition.md §2.4 | E566 scale unconfirmed, likely 0.5 mV/bit → 6..24 V | E566 = `adc_ubatt` = max(key − offset, battery) in **V·2048**; dwell breakpoints 5.9..32 V | 0x13B730 | high |
| subsys/ignition.md §4 | link to the nitrous patch document written relative to the old single-version layout | after the move to the version folder the link needs one more `../` level (target: the patch document in the nitrous project) | — | high |
| subsys/fuel.md | E281 = "exhaust temperature model" input | E281 = vehicle speed `vss_speed` (the lambda bias uses its second curve above a speed threshold, heater 1 is switched off above a speed) | OBD PID 0x0D / LID 0xA3 read E281 | high |
| subsys/fuel.md §5 | (no downstream O2 trim or downstream heater path described) | both exist in E2 (rear trim 0x12F9BC-0x12FD99, heater 2 0x12FDB6) but are disabled by cal 0x335 bit 3 = 0 and cal 0x33E bit 1 = 0 | 0x12F9BC | high |
| subsys/fuel.md (purge) | coolant enable threshold cal 0x376 | coolant cal **0x374 = 160**, IAT cal 0x375 = 80; cal 0x376 (= 0) is not the coolant limit | cal 0x0374 = A0 50 00 — checked | high |
| subsys/fuel.md | FD30.0 = fault ramp | FD30.0 = integrator "slow" latch (factor near the last switch value, slope ∝ RPM) | `lam_integrate` | med |
| subsys/fuel.md | open-loop target has a knock term only | it also has an IAT term (cal 0x15D8·E223) | open-loop target code | med |
| subsys/fuel.md | one coolant limit and one RPM offset set for the overrun cut | two coolant limits (cal 0xB47 without valid gear, 0xB48 with gear) and A/C variants of every RPM offset selected by the A/C-on flag / A/C torque | 0x129A26 | high |
| subsys/sensors_idle_ac.md §1.3 | ch0/ch1 and ch12 "unknown" | ch0/ch1 = O2-heater feedback 1/2; ch12 = option-gated threshold input of the alternate spark map | 0x1315AC, 0x12B43E | high |
| subsys/sensors_idle_ac.md §1.5 / §4.2 | fan-on threshold cal 0x355 = 218 (96 °C) | 220 (97.5 °C); 218 = cal 0x357 (after-run stop); coolant lamp on > 252 (117.5 °C) | cal 0x355 — checked | high |
| subsys/sensors_idle_ac.md §1.5 | temperature scale med | high (OBD PIDs 0x05/0x0F) | 0x124F5E | high |
| subsys/sensors_idle_ac.md §1.5 | "MAP has no kPa" | OBD PID 0x0B reports kPa = round(E26F·92/256) + 10 | 0x124FA8 | high |
| subsys/sensors_idle_ac.md §3.1 | stepper "phase table prog 0x44F0"; cal "0xAF87/0xAF88/0xAF8C" | the phase table was a decompiler artefact; the positioning state machine uses cal 0x2F86/0x2F87/0x2F88/0x2F8C (the quoted values were file offsets) | 0x11698C | high |
| subsys/sensors_idle_ac.md §3.2 | idle adaptation cal "0x9218 / 0xA7B0 / 0xA7B2" | cal 0x1218 / 0x27B0 / 0x27B2 (file offsets were quoted) | idle adaptation | high |
| subsys/sensors_idle_ac.md §3.2 | MAP-fault idle floor = 0xA0 | **cal 0x1279 = 0x38 (56 = 896 rpm)**; 0xA0 is cal 0x127A, the coolant threshold (60 °C) of the power-steering floor | cal 0x1279 = 38 A0 — checked | high |
| subsys/sensors_idle_ac.md §4.1 | FDB4.9 "maybe O2 heater" | lamp driver, most likely the MIL, disabled in E2 by cal 0x33E bit 6 | 0x12FE4A — checked | med |
| subsys/diag_comm_boot.md | rx table starts with 0x23B6; `asc0_rx_hdr` = state 5, `asc0_rx_data` = state 6; tx table starts with 0x35A8 | rx table {0x3428, 0x343E, 0x3452, 0x345E, 0x3474, 0x3504, 0x35A8}: header = state 4, data = state 5; tx table {0x35CC .. 0x3670} | boot 0x3BA/0x3C8 | high |
| subsys/diag_comm_boot.md, questions/q_kwp_app.md | received bytes go to the download buffer 0x108000 + (addr & 0x3FFF) | received bytes go to 0xFC1D..; `crc16_a001_byte` accumulates through a near RAM pointer | boot 0x3504, 0x2C22 | high |
| subsys/diag_comm_boot.md | CRC poly 0x9FA7 | reflected poly **0xA001** (CRC-16/ARC family) | boot 0x2BD2 | high |
| subsys/diag_comm_boot.md | the application uses none of the boot CRC primitives | the NVM code uses `crc16_a001` through export 0x22E; the application starts the background CRC checker | export 0x22E; 0x12A08C | high |
| subsys/diag_comm_boot.md | command table entry = {handler, key, length}; SecurityAccess send-key = 0xFD | entry = {u8 match, u8 flags, u8 length, u8 0, u16 handler}; 0x81/0xFD = request seed, 0x82/0xFE = send key | boot 0x27A.., 0x0B02/0x0BF8 — checked | high |
| subsys/diag_comm_boot.md | the security-access section described the key computation | removed by project rule (purpose / inputs / outputs only) | CLAUDE.md | high |
| subsys/diag_comm_boot.md | `kline_init_sm` is a slow-init/fast-init detector at "0x1D52" | the whole link-layer state machine at 0x1E0C; only 5-baud init | boot 0x1E0C | high |
| subsys/diag_comm_boot.md | entry to the diagnostic layer is "FUN_12C8A2" | `dtc_monitor` runs from `os_worker_list_b` once per drive cycle at key-off | 0x134504 | med |
| subsys/diag_comm_boot.md | boot RAM-download window "0x108000+" | RAM 0xE000-0xE1FF | boot 0x1258 | high |
| subsys/diag_comm_boot.md | application KWP read/clear DTC services and the RDLI map not located | fully mapped (FIRMWARE §14) | — | high |
| subsys/nvm.md | function names `nvm_restore_all` / `nvm_save_all` / `eep_find_newest`; trampoline 0x13E12E = `flash_crc_accumulate` | writer / reader / first blank sub-page (see FIRMWARE §11 row); 0x13E12E = `os_far_call` (push/rets trampoline); the CRC is boot 0x2BD2 | 0x13E12E | high |
| subsys/crank_isr.md, tachometer | no dedicated tacho output; RPM may go to the dash over CAN (L) | the X90 has no CAN wiring; the service manual's pin allocation has a **tachometer signal on pin 70** (MCU source not identified) | service manual 17B-25 (Alocare pini calculator); FIRMWARE §9.4/§9.6 — checked 2026-12-08 | high (pin, no CAN) |

## questions/ documents

| E2 document / section | Wrong statement | Correct statement | Evidence (E2) | Conf |
| --- | --- | --- | --- | --- |
| questions/q_kwp_app.md §2, §4.2 | bit6 (0x40) ⇒ require immo authorized; bit5 ⇒ require FD6C.7 + immo | inverted, as FIRMWARE §14.1 row above. Corrected in place | asm 0x1241C0 — checked 2026-12-08 | high |
| questions/q_io.md §3 | `hw_spi_out_build` 0x116F48 splits the image | 0x116F48 is a CC22 diagnostic send step; the builders are 0x117C98 (`hw_spi_out_build`) and 0x117B32 (refresh) | names at 0x116F48 / 0x117C98 / 0x117B32 — checked | high |
| questions/q_io.md §3/§4 | FDB6.9 candidate secondary lamp/relay; P8.0 / P8.5 load unconfirmed | P8.0 / P8.5 are the O2-heater pins (0x12FD9A / 0x12FDB6, requests FD72.3 / FD72.4); P8.5 never driven in E2 | 0x12FDB6 — checked | high |
| questions/q_io.md §2 | ch2 not listed (assumed unused) | ch2 = knock integrator via injected conversion (descriptor 0x2000 → 0xF906) | prog 0x110600 | high |
| questions/q_io.md §4 P2.7 | debounced, no consumer → spare | CC7 capture input of the alternative A/C PWM request (cal 0x340 bit 5 = 0 → not used) | 0x11778C | med |
| questions/q_io.md §4 P7.0-P7.2 | PWM outputs, possible purge | P7.0 = PWM0 = canister-purge valve; no use of P7.1/P7.2 found | purge code | med |
| questions/q_io.md §4 P7.3 | writers in prog 0x114xxx | P7.3 is driven by `out_altmode_p73` 0x13BFFA and tested by the CC22 sequencer | 0x13BFFA | med |
| questions/q_io.md §2 ch12 | 2.25 V with hysteresis | plain comparison, both thresholds 0x1CD | 0x12B47E — checked | high |
| questions/q_io.md §4 | P4 not listed | P4.6 is an output set high at init (probably CAN1 TxD) | `hw_init_ports` | low |
| questions/q_io.md §6 | `can_init` 0x11A4F2 writes the CAN registers | the register set-up is `can_init_2` 0x11A422; `can_init` 0x11A11C only clears the driver state | names — checked | high |
| questions/q_kwp_app.md | `kline_init_sm` does slow init and fast init | only 5-baud init is accepted | boot 0x1E0C | high |
| questions/q_kwp_app.md | call-back entry 0 = `dtc_ff_init`, entry 6 = dynamic RDLI builder, entries 12-15 = OBD condition predicates | as FIRMWARE §3.2 row above | boot 0x0400-0x0466 | med |
| questions/q_kwp_app.md §5 | WriteMemoryByAddress / DDLI 0xE1 locked (window tables all 0xFF) | windows hold real values (9 RAM, 4 flash) | file 0x11A28 / 0x11A70 — checked | high |
| questions/q_kwp_app.md | LID 0xA2 battery cell V ≈ x/8 | V = 8 + x/32 | 0x13B730 — checked | med-high |
| questions/q_kwp_app.md | LID 0xAF covers all faults | word FDA2 partly; faults 30-36 in LID 0xAD byte 6 | 0x111840 | high |
| questions/q_kwp_app.md | id 36 "misfire-group companion", ids 31/33 "no code" without monitor | 36 = fuel-system monitor, 31 = monitor E, 33 = monitor A (no P-codes) | 0x1354F6, 0x1367DA, 0x135188 | high |
| questions/q_kwp_app.md | Mode 09 mask 0x30000000 = INFOTYPE 02 + 04 + 06 | 0x30 = INFOTYPE 03 and 04 only | cal 0x02EA — checked | high |
| questions/q_kwp_app.md | INFOTYPE 06 "performance" / CVN rendered from cal 0x2372 | INFOTYPE 06 = CVN = calibration CRC accumulator 0xFC7E; cal 0x2372 is the CALID | 0x124A82 | high |
| questions/q_kwp_app.md | a request `21 80` is handled by the application | `21 80` is handled by the boot table (0x816), which calls the application fill and overwrites 5 bytes from programming record 0 | boot 0x816 | high |
| questions/q_kwp_app.md | cells E3AF, E0EC, E12B, E3D9, E31D, E36F, E391, E685 unnamed | named (see FIRMWARE §14.2 row) | E3 export writers | med |
| questions/q_os_rest.md §1 | [0x206] = `tp_state_machine` 0x2D78, KWP transport / block download, inert unless a tester session is active | [0x206] = 0x2810 `cks_bg_verify_step`; started by 0x12A060, report call-back 0x12A5C2 posts faults 0x38/0x37/0x36 | 0x12A08C, 0x12A5C2 — checked | high |
| questions/q_os_rest.md §2.1 | 0x222 = comm timer | 0x3230 is the security-access delay timer 0xFCA6 | boot 0x3230 | high |
| questions/q_os_rest.md §2.2 | slot [6] 0x12A5C2 = KWP call-back (`tps_selftest_debounce`) | memory-check report call-back (faults 0x36-0x38); the name is wrong | 0x12A5C2 — checked | high |
| questions/q_os_rest.md §4 | CC22 steps bit-bang a serially clocked frame on FDB4.9 / SFR 0xFF1C | per-output diagnostic check/arm/SPI-send triples plus test edges on P8.5/P8.0/P7.3; 0xFF1C is the constant-zero SFR | 0x116E82 | high |
| questions/q_units.md §2 (+ §0, §8, §9) | "MAP kPa is not computed in the firmware" | OBD PID 0x0B (`diag_pid_load_conv` 0x124FA8) encodes kPa = round(E26F·92/256) + 10 | 0x124FA8 | high |
| questions/q_units.md §3 | temperature scale med; fan-on anchor cal 0x355 = 218 (96 °C) | high; 220 (97.5 °C) | 0x124F5E; cal 0x355 — checked | high |
| questions/q_units.md §6 | injector copies E522+4k → F972, E524+4k → F96A (prose) | **E522+4k → F96A+2k**, **E524+4k → F972+2k** (the quick-reference table was right) | 0x12E7EA-0x12E7F6 — checked | high |
| questions/q_units.md §5 | E566 of unknown scale, dwell breakpoints ≈ 12-48 V / 6-24 V | E566 = `adc_ubatt` in V·2048; breakpoints 5.9-32 V | 0x13B730 | high |
| questions/q_units.md §6 | dwell routine "0x114FFA/0x114FFA" | the 30-tooth cap is in the coil-A state-0 routine 0x114FFA (address repeated by mistake) | 0x114FFA | high |
| questions/q_units.md §0/§7 | E281 km/h unit med | km/h is high (OBD PID 0x0D sends E281 unchanged); only pulses/km is med | PID 0x0D | high |

## gaps/ documents

| E2 document / section | Wrong statement | Correct statement | Evidence (E2) | Conf |
| --- | --- | --- | --- | --- |
| gaps/g_boot.md | command-table entry {match_key word, length/flags word, handler word}, keys 0x019A, 0x0E00, 0x0881 | {u8 match, u8 flags, u8 length, u8 0, u16 handler}; the "keys" were match byte + flags read as one word | boot 0x27A.. | high |
| gaps/g_boot.md | 0x115C = flash program/erase, 0x0EDA = transfer data; 0xBF8/0xCD4/0xD6A/0xFCA/0x10CA/0x1258 unnamed | 0x115C memory read (SID 0x35), 0xEDA flash write, 0xBF8 send-key, 0xCD4 flash-erase routine, 0xD6A flash CRC routine, 0xFCA programming record, 0x10CA security parameter word, 0x1258 RAM write (SID 0x3D) | boot | high |
| gaps/g_boot.md | 0x33F0 `kwp_key_buf6` builds a 6-byte key buffer | `lib_near_to_far`, a near → far address converter (22 bytes) | boot 0x33F0 | high |
| gaps/g_boot.md | 0x2E18-0x2E2B = branch of a 32-bit compare/subtract helper | program-range end check of `boot_addr_range_valid` 0x2DBA | boot 0x2DBA | high |
| gaps/g_boot.md | 0x3D72 = seed-helper mask constant 0x3F3F; 0x3DA2 = far pointer argument | 0x3D72 = security parameter word (SID 0x34/0x88); 0x3DA2/0x3DA3 = seed constant inside programming record 0 (purpose level only) | boot data | high |
| gaps/g_boot.md, gaps/g_prog10.md | 0x3EF4 = download-region descriptor read by `tp_state_machine`; 0x3FE6.. "RE1001" strings validated by 0x2810; the header words 0x110010/0x110070 read by the transport | 0x3EF4 = boot CRC stamp {CRC, count, start, end}; 0x2810 reads only the init word 0x3FE6; 0x110010 = program CRC, 0x110070 = its init word; the segment table is read by the CRC checker | boot 0x2810 | high |
| gaps/g_boot.md | 0x24E points at "IRQ vector slot file 0x4C" | 0x11004C is inside the application header strings | prog 0x11004C | high |
| gaps/g_prog10.md | stubs 0x13DE38 / 0x13DE3A = `rets` / `reti` | 0x13DE38 = `rets`, 0x13DE3A = `movb RL4,#0; rets` (return-0 stub) | 0x13DE3A | high |
| gaps/g_prog11a.md | the pool 0x111224-0x1113CD backs only three jump tables | it backs the RDLI status, OBD pager, Mode 01/02/09, VIN/CALID, knock, lambda, actuator and lamp jump tables | prog 0x111224 | high |
| gaps/g_prog11a.md | RAM pointer 0xE464 parked on 0x111170 (`= 0x5170`) | not found as an immediate in the disassembly (decompiler artefact) | — | low |
| gaps/g_prog11b.md | permitted flash regions start `{10805E,2DA2}…` | 4 windows: {0x108000,0x0E} {0x10805E,0x2DA2} {0x110000,0x0E} {0x1104F0,0x2FB10} | file 0x11A70 — checked | high |
| gaps/g_prog11b.md, ledger | array 0x111F3E {0x13835A ×2, 0x138464, 0x13856E} = NVM group save/restore routines | `dtc_scan_and_latch` ×2, `lamp_fault_priority_a`, `lamp_fault_priority_b` (DTC / MIL evaluation) | file 0x11F3E — checked | med |
| gaps/g_prog11b.md | table 0x111A90 = positive-response / session dispatch `kwp_resp_dispatch` | the OBD-II service table of `obd_service_dispatch` 0x124342 | prog 0x111A90 | high |
| gaps/g_prog11b.md | access byte checked by `kwp_perm_check` 0x1241C0 | the session part is checked by `kwp_session_permitted` 0x122A74; 0x1241C0 is the immobilizer gate | 0x122A74 | high |
| gaps/g_prog12.md | "no startup checksum; tester-driven CRC only" | no checksum blocks start-up, but the application starts a background CRC self-test (faults 0x36-0x38) | 0x12A08C — checked | high |
| gaps/g_prog12.md | `dtc_monitor` caller 0x12C8A2 | `dtc_monitor` runs from `os_worker_list_b` once per drive cycle at key-off | 0x134504 | med |
| gaps/g_prog12.md | constants after NVM group B (0x00E7, 0x22, 0x23, 0x24) are init constants | 0x22/0x23/0x24 are DTC fault ids (misfire / fuel system) read by `dtc_scan_and_latch` | 0x13835A | med |
| gaps/g_cal.md §5 | CRC record word0 = tool stamp | real CRC-16/A001 (init cal word 0x005A), 0xF5FF recomputed | cal 0x7FE0 — checked | high |
| gaps/g_cal.md §3 | cal 0x0BAC-0x0C07 = full-load / enrichment array | dtc2 fault-counter step table, 46 × {step, ageing mask (0x55 = none)} | cal 0x0BAC = 00 55 40 40 … — checked; `dtc2_set_clear_fault` | high/med |
| gaps/g_cal.md §3 | cal 0x0F49-0x0F4F = dwell alternate-map cells | 7-byte array (all 0x10) read by the overrun dashpot evaluation | cal 0x0F49 — checked | med |
| gaps/g_cal.md §3 | cal 0x1787-0x17C3 = cranking / ignition block | SID 0x30 actuator parameter records (IO-control pool) | `kwp_io_control` | med |
| gaps/g_cal.md §3 | cal 0x1905-0x1973 = 3-byte ignition step records | `dtc_debounce_cfg` (37 × 3 B) | 0x134D86 — checked | high |
| gaps/g_cal.md §3 | cal 0x22DE-0x22E3 = dead-time tail | `vss_gear_table`, 6 N/V thresholds per gear (00 D6 75 4F 3A 2D) | cal 0x22DE — checked | high |
| gaps/g_cal.md §3 | cal 0x274E-0x2757 = rev-limiter margin words | 5-word array read by the dtc2 status roll-up | cal 0x274E — checked | med |
| gaps/g_cal.md §4 | cal 0x2912 = idle/load state-sequence table | `dtc_code_table` (FIRMWARE §10 already had it right) | 0x1350CE | high |
| gaps/g_cal.md §3 | cal 0x2F96-0x2FBD = crank-sync tooth ratios | 10 CAN1 message-object configuration words (IDs 0x1AE, 0x201, …) | cal 0x2F96 = AE 01 00 00 01 02 … — checked; `can_init_2` 0x11A422 | high |

## fn_docs/ and names

| E2 document / section | Wrong statement | Correct statement | Evidence (E2) | Conf |
| --- | --- | --- | --- | --- |
| fn_docs b20 (crank-acceleration adaptation) | dormant because cal 0x1D7..0x1DC are all 0 | the code reads cal **0x9D7..0x9DC** = 3C 7A 10 10 74 10 (gear mask gears 2-5, scales 122/116, learn gains 16): the tone-wheel correction learning (0x127882..) is **active** | 0x127882 `movbz r4,0x9d7`, cal 0x09D7 — checked | high (values), med (active) |
| fn_docs b02 (boot) | nothing sets fc78 = 0x1000, the boot-block CRC check is dead code | the application sets it (0x12A060) | 0x12A08C — checked | high |
| fn_docs b02 `boot_session_reset` | the 0xFCA6 delay (1250) ≈ 1.25 s | it runs on the 8 ms branch → ≈ 10 s | boot 0x3230 | med |
| fn_docs b25 `idle_control` 0x12DE7A | idle closed loop needs "throttle closed FD6C.7" | FD6C.7 = engine running; closed throttle is **FD6C.5** | identical E3 code 0x12DA94 (FD68.5/.7) | high |
| fn_docs b30 (monitor A 0x135188) | monitor A has no DTC report | it reports fault id 0x21 (no P-code) | 0x135188 | high |
| fn_docs b31-b34 `fuel_afterstart_idle_*` | flag "FD24.4" | FD24.2 (mask 4) | same code in E3 | high |
| fn_docs b31-b34 (aux mode) | MAP hysteresis cal "0x2CE1" | cal 0x1CE1 | same code in E3 | high |
| fn_docs `dtc_scan_and_latch` 0x13835A | gate "cal 0x2201+i" | DPP artefact: RAM array 0xE22F+i | 0x13835A | high |
| fn_docs b31-b34 `inj_pw_common` | 0xE536 | **0xE532** (LID 0xA4/0xAA bytes E533:E532) | LID record table | high |
| fn_docs b33 | no sections for 0x138B18 / 0x138B78 / 0x138BF4 / 0x138CD6 | these functions exist (documented for E3 at 0x13962E / 0x139674 / 0x1396F0 / 0x1397D2) | export | high |
| fn_docs (LID 0x80 ident) `kwp_read_id_block_53e0` | pointer list at "0x1153E0" | 0x1113E0 (wrong DPP page) | 0x12298A | med |
| names cal 0x2956/0x2958/0x2964/0x2966/0x2968 `dtc_code_o2_*`, fn_docs b29 `dtc_get_code` | O2 fault DTC code variants | misfire codes P0301/P0302/P0303/P0304/P0300 for fault ids 34/35 (chosen by FDD4 cylinder bits) | 0x1350CE | high |
| names 0x12A5C2 `tps_selftest_debounce` | TPS self-test debounce | CRC-check report call-back (faults 0x36-0x38) | 0x12A5C2 — checked | high |
| names 0x12FE00 `ign_altmode_state_calc`, 0x12FE4A `aux_output_fdb4_9`, 0x12FDDC `ign_altmode_arm`, 0x12FDEE `aux_output_fdb4_9_gate` | alternative-ignition / aux output logic | MIL lamp state, output, bulb-check timer arm and gate | 0x12FE4A — checked | med |
| names RAM 0xF79A `fuel_warmup_map_sel` | warm-up map row selector | saved RPM-axis row index (used by the knock tables) | same code in E3 (0xF7B6) | med |
| names RAM 0xF99C `adc_ch14_avg4` | ch14 average | 4 ms average of **ch13** (key voltage, A/D 0xF97E) | name desc in `names/merged.tsv` — checked | high |
| names 0x1192B0 / 0x1197E0 / 0x119C28 / 0x137CE8 | `nvm_restore_all` / `nvm_save_all` / `eep_find_newest` / `nvm_powerdown_save` | `nvm_write_snapshot` / `nvm_read_snapshot` / `eep_find_first_blank` / `nvm_startup_load` | callees — checked | high (med for 0x137CE8) |
| names 0x123C66 `kwp_routine_a3`, 0x124186 `diag_immo_status_bits`, 0x1241C0 / 0x1241FE / 0x124208 | A3 = "output/test activation"; 0x124186 packs immobilizer status; the gates require authorisation | A3 = adaptation reset (`nvm_clear_group_a_full`); 0x124186 packs key state 0xE34C and run latch FD6E.15; the gates allow only while not authorised. Descriptions corrected in `names/b16.json` (E3 too) | asm — checked 2026-12-08 | high |
| tables/TABLES.md 0x086F (`fuel_ve_map`) | "Second ignition-function output 0xE0BE … Purpose not yet known (dwell or knock-safe limit candidate)" | written by `ign_base_advance_calc` 0x126F76 but read only by `fuel_calc_base` 0x13A586 (0x13A610) and `diag_model_load` 0x133E1E (0x133E98): a fuel/load quantity, not spark | memrefs.tsv 0xE0BE — checked 2026-12-06 | high |
| names 0xE644, 0xE643, catalyst-monitor cells 0xE17F/0xE184/0xE478/0xE68B/0xE706 | E644 `ff_throttle` = throttle byte; E643 = captured fault id; catalyst cells described as status / level / integrator (low-med) | E644 = **engine speed RPM/32** (copy of E169); E643 = freeze-frame code from table 0x11113C (report id 0x11 → 0xB1); E478 = Σ|E15D − E486 high byte|, P0420 when E478>>8 > E17F = curve cal 0x1801(E184); E706/E68B = stored value/limit, Mode 06 TID 0x02. Renamed `ff_rpm32` | `dtc_freeze_frame_capture` 0x1227C0, `diag_catmon_task` 0x133874 / 0x13398E-0x1339DA, `diag_mode06_test_results` 0x124A4C — checked 2026-12-08 | high |
| names b22/b23 0x12A844, 0x12B0FE, E108, cal 0x0C2C/0x0C2D | `extmod_frame_decode_a` decodes a received *serial* frame; `cond_fd24_4_eval` / `ign_blend_e108` / `cond_vss_thr` unnamed conditions (low) | the frame is CAN (`can_rx_frame0` 0x11B43E → F697..F699), the automatic gearbox's status: park/neutral, MIL request and a **shift torque-reduction request** (F697 bits 3:2), gated by cal 0x033E.3 (off in E2 and in the car). FD24.4 = reduction active; while it is set the run-mode spark advance is replaced by map 0x0D2F / 0x0DE3, blended out over E108. Renamed `can_gbx_frame_decode`, `gbx_torqred_active_eval`, `ign_torqred_blend`, `gbx_torqred_min_vss`, `gbx_torqred_delay` (FIRMWARE §9.4) | 0x12A844-0x12AA30, 0x12B0FE, 0x12BAA0 (0x12BCFC-0x12BD36), asm `bset 0xfd6c.0xa` 0x12A92C — checked 2026-12-08 | high (code) / med (gearbox) |

Total: 164 rows (45 FIRMWARE.md, 42 subsys, 30 questions, 26 gaps, 21 fn_docs/names). Rows that repeat one fault in
several documents are listed per document so each document can be corrected on its own; about 110 distinct errors.
