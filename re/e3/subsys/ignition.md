# Ignition advance, dwell, knock control (EMS3132 E3 S110140023A, K7M)

Static analysis only. Image `firmware/extracted/logan16_S110140023A_E3_full.bin`. Addresses: functions/flash = CPU
address (0x1xxxxx, file = addr − 0x100000); RAM = 0xCxxx-0xFDFF; calibration "cal 0xNNNN" = offset into the calibration
(flash 0x108000 + offset, file 0x8000 + offset); "prog 0xNNNN" (0x4000-0x7FFF) = program flash 0x110000 + (NNNN − 0x4000).
Flag bits are written in **decimal** (FD4A.12 = bit 12), as in the E3 fn_docs; the E2 document used hex digits.
Confidence: **H** high, **M** medium, **L** low. The E2 document is `re/e2/subsys/ignition.md`; differences are listed
in §6, errors found in the E2 text in §7.

## 1. Spark-advance unit (H for the step, M for the zero point)

Raw advance byte (E0D8, E3B0, E114..E117, E119, all retards and corrections) = **0.375 deg crank per bit**,
**deg BTDC = 0.375 * raw - 23** (raw 61.3 = TDC; the 0x3F = 63 "safe" value is 0.6 deg BTDC). Unchanged from E2.

Evidence (E3 code):
- OBD mode-01 PID 0x0E (timing advance): `ign_obd_pid0e_convert` 0x124736 (byte-identical to E2 0x12500E):
  `A = round(E119 * 3/4) + 0x52`. OBD defines deg = A/2 - 64, so deg = 0.375*raw + 41 - 64 = **0.375*raw - 23**.
  (The neighbouring PIDs 0x05/0x0F use the temperature converter `diag_pid_temp_conv` 0x124686, 0x0C RPM.)
- Output stage `out_ign_load_isr_vars` 0x12B9B2 stores `255 - raw` per cylinder (F756..F759); the CC1/CC2 coil ISRs use
  `(255-raw) << 4` as a 1/256-tooth count (`ign_coil_a_adv16` F948 / `ign_coil_b_adv16` F956), i.e. 1 raw = 1/16 tooth
  of the 60-2 wheel = 6/16 = 0.375 deg. Two independent confirmations.
- Consistency: cranking tables give 74-106 raw = 4.75-16.75 deg; warm cranking 84-90 = 8.5-10.75 deg; warm idle
  spark curve cal 0x109A ends at 74 (4.75 deg); the live base map cal 0x0199 spans **70-187** raw = 3.25..47.1 deg
  (E2 58-170); knock max retard 30 = 11.25 deg. The constant 63 (0x3F) is used as the init value
  (`ign_base_advance_init` 0x126B88), fixed-timing value cal 0x0B20, filler of the alternate maps cal 0x024D/0x03B5
  and the E118 default - an "about TDC" value. The 0.6 deg gap between 61.3 and 63 cannot be resolved statically
  (the OBD constant 82 may be rounded); verify with a timing light (`../questions/q_units.md` §9).

## 2. Data flow

```
task os_task6_16ms 0x1393F4:  0x126B92 ign_base_advance_calc -> E0D8 (base + coolant/after-start), E0D7 (fuel VE map)
task os_task15_tdc 0x139148:  0x12B4BE ign_final_advance     -> 0x12B6AA ign_mode_advance_sum -> E3B0
                                                 -> per cylinder: E3B0 - E145[cyl] (knock) -> clamp 0..255 -> E114..E117
                                                 -> 0x12B9B2: F756..F759 = 255 - adv  (consumed by CC1/CC2 coil ISRs)
                              E119 = adv of next cylinder ((E0E6+1)%4)  (OBD PID 0x0E, torque model)
task os_task14_cc0 0x1391EE:  0x12E526 knk_eval_cylinder -> 0x12EED2 knk_retard_control -> E145[4]
                              (E3: + knk_oct_* adaptation 0x12F6F4.., calibrated off, §2.5.1; publish 0x12F7A4 -> F78E)
```

### 2.1 Base advance `ign_base_advance_calc` 0x126B92 (H) -> E0D8
Identical to E2 0x126F76 apart from addresses. Inputs RPM x8 `crank_rpm_x8` E46E (20-point word axis cal 0x2A6E,
searched by `ign_rpm_axis_search` 0x126D16 and re-used through `lib_axis_save_x` 0x13E746), load `sens_map` E29A
(9-point axis prog 0x5DC5: 0, 32, ..., 255). All base maps are 20 (RPM) x 9 (load) bytes.
```
E0D7 = FD4C.5 ? MAP_0720 : MAP_066C             (NOT ignition: fuel VE multiplier, see 2.6)
E2D2 = sat(2*E195)   E2D3 = E29A / (255-E7F8)  (RPM-zoom and normalised load for the 9x9 maps)
base = FD4A.12 ? MAP_05B8 : FD4C.4 ? (FD20.9 ? MAP_03B5 : MAP_024D) : (FD20.9 ? MAP_0301 : MAP_0199)
base += CURVE_0469(RPM)  if FD68.6 && FD2A.1 && !FD4A.12          (0..3 raw, 1400-2450 rpm)
a = EQ2D(E211 > cal 0x0142 ? 0x047D : 0x04CE)(E2D2,E2D3) - 128    (after-start correction)
b = FD4A.12 ? 0 : EQ2D_051F(coolant E253, load E29A) - 128         (warm-up: +13 raw = +4.9 deg cold)
E0D8 = clamp(base + (E213*a + (255-E213)*b)/255, 0, 255)           (clamp at 0x126CF0..0x126D06)
```
E213 = `ign_afterstart_weight` (`ign_afterstart_weight_update` 0x1376A2, task 15): 255 after start, decremented by
cal 0x1BA3 (50) every 4 calls unless start-class bits FD40.13/FD40.15/FD42.0/FD42.2 (E2 FD46.1/.3/.4/.6) are set (then
reset to 255 / raised by cal 0x1BA4 = 20). cal 0x0142 = 0 (coolant-at-start threshold). In this calibration 0x04CE is
neutral (all 128) and 0x047D gives up to -40 raw (-15 deg) in the mid RPM-zoom/low-load zone right after start (same
values as E2).

**E3 base map 0x0199 (H for the bytes):** identical to E2 0x039C at light load (load columns 0..128 below 3900 rpm);
**+6..+23 raw (+2.3..+8.6 deg) at load columns 192..255 at all RPM, +11..+26 raw at load 128..160 above 3900 rpm**,
-4..-8 raw at 6000 rpm / load 192..255. Range 70..187 raw (E2 58..170). Detailed cell table: `../tables/TABLES.md`
(0x0199).

Map selection flags in this calibration:
- **FD4A.12** (map 0x05B8): needs option cal 0x0137 bit 7 = 1; cal 0x0137 = 0x00 -> never set (dormant). Driven by the
  RPM/vehicle-speed ratio `vss_nv_ratio` E2B0 (> cal 0x2233) and FD68.1 (digital input P2.5) (`sensors_idle_ac.md` §2.1).
- **FD4C.4 / FD4C.5** (`ign_altmode_switch` 0x13CB80; alternative spark maps 0x024D/0x03B5 = flat 63 and alternative E0D7
  map 0x0720): whole function gated by cal 0x013B bit 0; cal 0x013B = 0xC6, bit 0 = 0 -> FD4C.4/.5/.6/.7 are cleared
  every pass: **dormant**. See §3.
- **FD20.9** (map 0x0301): digital state of **A/D channel 12** (`adc_ch12_thresh_in` 0xF99C, threshold 0x1CD through
  `lib_hysteresis_u16` 0x117F66 with both thresholds 0x1CD, i.e. no hysteresis, 0x12B088/0x12B08C) in `adc_ch12_threshold_input` 0x12B048 (task 9, 4 ms), enabled by
  `ign_knk_opts` cal 0x0135 bit 2 = 1 (0x0135 = 0xC5) plus FD68.7 and `adc_batt_filt` E596 > cal word 0x2C8C with a
  delay. Physical signal unknown (fuel-grade / octane switch candidate, L). Map 0x0301 is more advanced at part load than
  0x0199 (values unchanged from E2 0x0504).

### 2.2 Mode and correction sum `ign_mode_advance_sum` 0x12B6AA (H structure, M/L meaning of individual terms)
E3B2 = `ign_mode`, state machine (cal 0x0B21..0x0B2C; lim = min(E13F/2, cal 0x0B21 = 34); E194 = RPM/32,
E13E = `idle_target_rpm32`, E13F = `idle_target_base`):
- **0 crank**: leaves when E194 > lim - cal 0x0B22 (5). Advance = **E196** (`ign_crank_advance_calc` 0x132584).
- **1 run**: normal. Goes back to 0 if E194 < lim - cal 0x0B23 (19).
- **2 closed-throttle / idle-speed spark control**: entered from 1 when E194 < cal 0x0B24 (128 = 4096 rpm), the idle
  condition holds (FD68.5, or FD8C.12 && FDDA.12) and E194 <= E13E + band, band = cal 0x0B25 = 16 (512 rpm) or, when
  FD4A.11 is set, cal 0x0B26 = **5 (160 rpm; E2 2 = 64 rpm)**. Back to 1 when E194 > E13E + cal 0x0B27 (56) (or cal 0x0B28
  = 41 when FD4A.11), or when the idle condition drops. Verified in the asm 0x12B70A..0x12B7E6.

Advance per mode (returned in r4, stored E3B0 by the caller):
```
mode 0: E196
mode 1: E0D8 + E123 + E251 + (E380>>8) + E212 - E129 - E128 - E127 - E126 - E190 - E22A - E12A
        FD1E.7 set: replaced by table 0x0B2C(load E29A) (E121 = 0), or 0x0BE0(load) when FD1E.8 (E121 = 0xFF);
        after FD1E.7 drops: blend from table 0x0BE0 back to the sum with weight E121, decremented by cal 0x0B2B per call
mode 2: E140 + E124 + E212 - E127   (FD1C.3: ramp from E3B0 by +cal 0x0B29 (5) every cal 0x0B2A (1) calls up to E140)
```
| term | writer | meaning | conf |
|---|---|---|---|
| E196 `ign_crank_adv` | 0x132584 | cranking advance: 1D cal 0x167D (coolant > cal 0x167C = 64) or 0x1686 (cold) over (E468-64)/4; cal 0x1699 = 74 if FD1C.3 | H |
| E140 `ign_idle_adv` | 0x12E1F6 | idle advance: min(cal 0x10C2, (E13D-E13F)*cal 0x10C3>>8) + curve 0x109A(coolant) [+0x10A5 if FD1E.5] [+0x10B0/0x10B9(`ac_torque` E076) if FD6E.10] - E220 - `fuel_afterstart_idle_spark` 0x137D40 | M |
| E123 `ign_antijerk_corr` | 0x12BB72 (arg 2, mode 1) | anti-jerk (surge damping) correction from RPM oscillation E3BA/E3B8 around reference E3B6: curve 0x0DD3(RPM), map 0x0DE3(RPM x load), gear-indexed array 0x0DDC[E2B1], curves 0x0EA0/0x0E97 | M |
| E124 `ign_idle_speed_corr` | 0x12BB72 (arg 1, mode 2) | idle-speed spark PID: (E3B6 - E46E)/8 through 9-point curves 0x0D9B/0x0DA4/0x0DAD/0x0DB6, default 0x0DBF (P) and 0x0D6E/0x0D77/0x0D80/0x0D89/0x0D92 selected by start-class bits FD40.15/FD42.0/FD40.13/FD40.14 | M |
| E251 `ign_iat_corr` | 0x139674 | IAT correction = E256 = EQ1D 0x1C42(IAT E252)-128 (**+16..-21 raw**, E2 +16..-15), only when MAP E29A > cal 0x1C53 (109) and not closed throttle (FD68.5) | M |
| E380 `ign_adv_offset_filt` | 0x1290A2 | filtered advance offset (target E0E3 from map 0x07E3, RPM-zoom x E18E) when FD6E.7; map all 0 here | L |
| E212 `ign_cyl_trim` | 0x1376A2 | per-cylinder trim by E0E6 from cal 0x1A83..0x1A8A, two sets selected by idle closed-loop flag FD26.7 (E3 change, §6); disabled anyway: cal 0x0135 bit 6 = 1, and all 8 bytes are 0 | H |
| E128 `ign_retard_evt_fd1e_f` | 0x12C0F6 | one-shot retard from curve 0x0EA9(load) on FD1A.2, low RPM/load, decays by cal 0x0EB5; curve all 0 here | L |
| E129 | 0x12C0F6 | closed-throttle ramp retard (FD68.5): ramp E12D (+cal 0x0ECB / -cal 0x0ECC) x curve 0x0EB6 x 0x0ECE(load) | L |
| E126 | 0x12C0F6 | event retard on FD1A.9 (curves 0x0ED7/0x0EE0 by 2*E194) x 0x0ECE(load), decays cal 0x0EEB / 0x0EEC | L |
| E127 | 0x12C0F6 | event retard on FD1A.7: set to cal 0x0EF1 (80 raw = 30 deg), decays by cal 0x0EF2 (E3 2, E2 6) per 2 calls; also used in mode 2 | L |
| E190 `ign_tipin_retard` | 0x131F94 | tip-in (load transient) retard: (predicted load E18F - E29A) x cal 0x1630[rpm idx] above thresholds cal 0x162E/0x162F | M |
| E22A `ign_retard_fd70` | 0x13878C | retard curve 0x1C38(load) when FD6C.11; curve all 0 here | L |
| E12A `ign_retard_e282` | 0x12C0F6 | retard min(curve 0x0F0A(RPM), curve 0x0EF6(RPM) x curve 0x0F1E(E2DA)/256) when cal 0x0EF3 < `vss_nv_ratio` E2B0 < cal 0x0EF4 and coolant > cal 0x0EF5 (96); E2DA = load-transient magnitude from E18F/E462. **E3 calibration makes it much stronger (§6)** | M (code) / L (meaning) |

### 2.3 Final per-cylinder value `ign_final_advance` 0x12B4BE (H)
Identical to E2 0x12B8B4 after relocation. cal 0x014D = 0 (all bits) -> always `E3B0 = ign_mode_advance_sum()`,
mode flag RL7 = 1; the cal 0x014D bit 4 fixed-advance path (cal 0x0B1A/0x0B1B/0x0B20) and the bits 3/2 per-cylinder
offsets cal 0x0B1C..0x0B1F (all 0) are dead. Loop for cyl = 0..3 (firing-order index):
```
12b534 mov r9,0xe3b0
12b548..12b55c  if mode==1: r9 -= E145[cyl]            (knock retard, sub r9,r4 at 0x12B55C)
12b55e..12b572  if cal 0x0150.0 && 0x0150.1: r9 = E29D (fixed-advance override, dead: cal 0x0150 = 0)
12b574..12b588  clamp r9 to 0..255
12b58c movb [r5+#0xe114],RL4
```
E119 = E114[(E0E6+1)%4]; E11A..E11F = history of (E0D8 + E380>>8 - E119) (torque/efficiency model, read by
`diag_mon_d_run` 0x13656A). `out_ign_load_isr_vars` 0x12B9B2: F756..F759 = 255 - E114..E117, F755 = cal 0x0C94 (0x4B),
clears the multi-spark words F930/F932 and FD5C.11.
Cylinders 0/2 (cyl 1/4) are fired by CC1 `isr_cc1_ign_coil_a` 0x114E70 on P2.1, 1/3 (cyl 3/2) by CC2 `isr_cc2_ign_coil_b`
0x11541E on P2.2 (wasted spark; anchor teeth 0x5A/0x1E of the 120-count T0 tooth counter in `ign_coil_a_anchor_tooth`
F94C / `ign_coil_b_anchor_tooth` F95A, reference teeth 0x13/0x4F in F94E/F95C). Spark time = ref + 0x21 teeth +
(255-adv)/16 teeth (`out_ign_a_dwell_start` 0x114FE4).

Coil-ISR changes in E3 (`../port/findings_b.md`, H for code):
- `isr_cc8_dwell_limit` 0x115A5E guards coil A only (FD5E.6), `isr_cc9_dwell_limit` 0x115A8E coil B only (FD5E.10); the
  schedule alternates CC8/CC9 with toggle FD5E.5. E2 let either guard serve either coil after an owner test (M that an
  out-of-order A-A sequence could let the wrong guard fire; static only).
- Spark-cut test calibration moved: cal 0x2900..0x2903 (E2 0x23E2..0x23E5), values 00 00 00 FF unchanged.

### 2.4 Dwell (H location, H units) — `dwell_calc` 0x12B9FE (tasks 0x1393F4 and `ign_crank_mode_init` 0x12B44C)
cal 0x013D bit 2 = 0 (0x013D = 0x02) -> used path:
```
F92E = 16 * ( CURVE_0C99(Ubatt E598, axis cal 0x2C98, 8 pts) * CURVE_0C95(RPM E468, axis cal 0x2C8E, 4 pts) / 128
              + (signed byte prog 0x11212A = 0) )            [T1 ticks, 4 us]
```
CURVE_0C95 = 128,128,128,128 (no RPM effect). CURVE_0C99 = 157,115,93,77,58,36,24,9 over battery breakpoints
0x2F00, 0x3E80, 0x4640, 0x4E40, 0x5DC0, 0x84C0, 0xBB80, 0xFFC0. E598 = `adc_ubatt` = max(key voltage - prog word
0x1123BE, battery voltage) from `adc_battery_filter` 0x13C272, both in **V x 2048** (`../questions/q_units.md` §5), so
the breakpoints are **5.9, 7.8, 8.8, 9.8, 11.7, 16.6, 23.4, 32.0 V**. T1 runs at fCPU/64 = 4 us/tick (`hw_init_capcom_timers`
0x11801E: T01CON high byte 0x43, fCPU 16 MHz). 1 curve bit = 16 x 4 us = 64 us: 58 -> **3.71 ms at 11.7 V**, about
3.1 ms at 14 V. In `out_ign_a_dwell_start` 0x114FE4 the dwell is limited to 30 teeth
(F950 = min(F92E, 0x1E00*toothperiod/256)); CC8/CC9 are the hardware maximum-dwell guards (§2.3). Alternative (disabled)
path: 2D maps 0x0CA1 / 0x0CF2 (battery x RPM/32), switch by FD22.12 (load-step boost, timer E122, cal 0x0D43..0x0D45).

### 2.5 Knock control (H for structure)
**Hardware.** One sensor into a TPIC8101/HIP9011-type knock chip:
- SPI (SSC) frame of 5 bytes `knk_spi_frame` F727..F72B sent by `knk_ssc_send_frame` 0x116074 (SSCBR 0xF0B4 = 0x0F,
  SSCCON 8-bit MSB-first master; chip select P6.3 = 0xFFCC.3 low), queued by `isr_cc0_knock_window` 0x1164B2 at each
  cylinder segment:
  - F727 = 0x46: prescaler/SDO command (01 PPPP S), prescaler code 3.
  - F728 = 0xE0 | cal 0x1331 (=1) -> 0xE1: channel-select command.
  - F729 = F724 & 0x3F: band-pass centre-frequency code (00 FFFFFF).
  - F72A = 0x80 | F725: gain code (10 GGGGGG).
  - F72B = 0xC0 | F726: integrator time-constant code (110 TTTTT).
- Integration window: P2.0 driven by CC0 (0x1164B2). Start/end F8D2/F8D4 = deg*16/6 (1/16 tooth) from
  `knk_window_to_ticks` 0x118C8C(E2E3, E2E4). E2E3 = per-cylinder table cal 0x1227/0x123B/0x124F/0x1263 [RPM row F7B6]
  (10..15) + EQ1D 0x1277(load E299) (0..5); length E2E4 = cal 0x1280[F7B6] (14..28). Units = deg crank from the
  segment reference. F7B6 = saved row index of the RPM axis cal 0x2A6E (written by the row-save routine at 0x13E778).
  E3 fix: the three tooth wraps in 0x1164B2 now wrap a computed tooth 120 to 0 (`jmpr cc_C`, 0x1164D6/0x116648/0x11665E);
  E2 could program tooth 120, which never matches.
- Integrator output read by A/D **channel 2** through channel injection (CC0 sets `adc_inject_req` F9BA.14;
  `adc_isr_inject_done` 0x1140BC, descriptor table 0x110600: entry 1 = {0x2000 ch2, F922} -> **`knk_integrator_adc` F922**).

**Chip parameters** `knk_chip_param_calc` 0x12EB74: frequency code = EQ1D(RPM/32) from 0x1294 (load < cal 0x12AF),
0x129D (< cal 0x12B0) or 0x12A6, + per-cyl offset cal 0x12B1 + E166, max 63 (codes 32..44, unchanged). A frequency
self-search state machine (E3F4, jump table prog 0x5602, cal 0x1332..0x133F) exists but is disabled (RPM window
cal 0x1334/0x1335 = 0/0). Gain = 2D map 0x12B9 (RPM x load, axis prog 0x5DE1) + per-cyl cal 0x12B5, max 63 ->
E16A[cyl], F725 (**E3 raises the mid-range gain cells, §6**). Integrator TC = cal 0x131D[F7B6] (0..10).

**Detection** `knk_eval_cylinder` 0x12E526 (per segment, E14D = cylinder that just closed its window):
- E3E0 = scaled F922 (prog bytes 0x11212B/0x11212C = 0x10/0x00); E150[cyl] = E3E0 / cal 0x10CB (64) (or / per-cyl gain
  E6FB[cyl] if FD6A.0).
- FD28.4 = load E299 > cal 0x1203[F7B6] (255 below RPM row 6, then 161; **E3: 143/125/107 at the top three rows**):
  "high-load knock zone" (adaptation).
- FD28.1 = detection enabled: coolant > cal 0x10FF (160), E194 < cal 0x1100, !FD68.5 (not closed throttle), !FD28.6, !FD28.3.
- Background E3E2[cyl] (word): follows E150 up/down with rates cal 0x1102/0x1103; ratio E3EA[cyl] =
  (E150 - offset cal 0x10D7[rpm row]) * cal 0x10EB[rpm row] / (background + cal 0x10D6), Q14. **E3 offset and gain
  curves changed (§6).**
- **Knock** (FD28.2) when E3EA > threshold word cal 0x2CF2[cyl] (0x2CEA[cyl] if FD68.6); all = 0x4000 (ratio 1.0).
- Per-cyl gain adaptation E6FB (FD6A.0, cal 0x10CC..0x10D4, 0x2CE8).

**Retard** `knk_retard_control` 0x12EED2:
- On knock: step = 9x9 table (intensity E3EA>>8 on axis cal 0x11F9: 40..200, x RPM/32) from cal 0x1106 (load < cal
  0x1104 = 107, all 0), 0x1157 (< cal 0x1105 = 193: **3..10 raw**, E2 3..13) or 0x11A8 (>= 193: **3..13 raw = 1.1..4.9 deg**,
  E2 3..18); E15D[cyl] += step, max cal 0x1217 = **30 (11.25 deg)**. E161[cyl] knock count (max 4).
- Recovery: after delay E060[cyl] (cal 0x1219+E161: 11,33,50,62,69 events; cal 0x121E = 7 during load transients
  E14F >= cal 0x1218), E15D -= cal 0x10C9 (2 raw = 0.75 deg).
- Adaptive E7F4..E7F7 (backed-up RAM, written through `nv_write_u8_cs` 0x13EA72 which keeps checksum E780): only in
  the FD28.4 zone, not during FD4C.6; with cal 0x0135 bit 0 = 1 each knock adds 3; cap cal 0x1223 = 12 (4.5 deg), or
  cal 0x1221 = 19 (7.1 deg) when >= 2 cylinders have adaptive values (FD28.5, `knk_adapt_multicyl_flag` 0x12F444);
  re-seeding lower bound floor0(E144 - cal 0x1222) with **cal 0x1222 = 5 (E2 13)**. Decay cal 0x10CA (2) every
  cal 0x1220 (32) knock-free events (E034).
- Applied E145[cyl] = E15D + (FD28.4 ? adaptive : 0) + (0x80 - E174), only when coolant > cal 0x1224 (160); cold:
  E145 = 0x80 - E174. E174 = 0x80 in this calibration, so the extra term is 0 (as E2).
- **Knock-limit fallback**: if knock occurs with E15D >= cal 0x1225 (27 = 10.1 deg) in the high-load zone, the cylinder
  bit is set in `knk_limit_mask` E165: its dynamic and adaptive retard are replaced by **cal 0x014C = 14 raw (5.25 deg)
  + (0x80 - map 0x13B1)** when warm and in the FD28.4 zone, else (0x80 - map 0x13B1); map 0x13B1 is all 0x80, so the
  result is 14 / 0 as in E2. Same path on knock-sensor fault FD8C.9. E165 is cleared only by `knk_reset` 0x12EE72.
- Sensor diagnosis `knk_sensor_diag` 0x12F470: noise |F922 - mean E400| vs curve 0x2D00(RPM), open circuit F922 <
  cal word 0x2CFE (60) -> fault id 0x34 (0x129EE4) / DTC slot 0x06 (`dtc2_set_clear_fault` 0x129DAA).

#### 2.5.1 New in E3: knock (octane) adaptation, calibrated off (M code, H that it is inactive)
15 new functions `knk_oct_*` 0x12F6F4..0x12FE62 plus hooks in `knk_retard_control` (path 0x12F244), `knk_adapt_store_wrap`
0x12E992, `knk_adapt_reset` 0x12EABE and the init lists 0x12C516 / 0x12C5E8 / 0x12C712. Enabled by **cal 0x0137 bit 5**.

| Part | Address | Function | Conf |
|---|---|---|---|
| Fast-retard input | 0x12F244 in 0x12EED2 | E149[cyl] = floor0(0x80 - E15D[cyl]); FD28.0 = FD28.4 && E3F2 == 0 && !FD8C.9; FD26.15 = map 0x13B1 < cal 0x1351 | M |
| Per-cylinder factor | `knk_oct_adapt_update` 0x12F6F4, `_cyl_learn` 0x12FA5C, `_cyl_recover` 0x12F9DC, `_cyl_restore` 0x12FB92 | E170[cyl] (0x80 = neutral) lowered while the cylinder knocks (curves 0x1381/0x1389, threshold map 0x1391, floor cal 0x147C), raised back by curve 0x1379 | M |
| Load cells | `knk_oct_cell_select` 0x12F990 | 2x2 cells (RPM axis cal 0x1360, MAP axis cal 0x1363), store E6FF[cell + 4*cyl], 16 bytes | M |
| Global factor | `knk_oct_global_update` 0x12FD24, `_steps` 0x12FCD0, `_limit` 0x12FE2E, `_factor` 0x12FDCC | weight E686 (16 bit) from the cylinder mean E175; E174 = min(0x80, 0x80 + (map 0x13B1 - 0x80)*E686/0x10000) | M |
| Effect | 0x12EED2 | adaptive retard := 0x100 - (E170[cyl] + E174) (cap 0xFF) replaces E7F4[cyl] | M |
| Key-on / reset | `knk_oct_adapt_keyon` 0x12F828, `_reset` 0x12F7BA, `_init` 0x12F8E6, `_clear` 0x12F940 | cells pulled towards 0x80 (cal 0x1479), E686 scaled by coolant (cal 0x1476/0x1477/0x1482/0x1483) | M |
| Publish | `knk_oct_adapt_publish` 0x12F7A4 (task 14) | F78E = E686 >> 8, or 0xFF when FD8C.9; F78E is byte 13 of KWP LID 0xAA | M |

**In S110140023A cal 0x0137 = 0x00 and all its tables are neutral/placeholders** (map 0x13B1 all 0x80; cal 0x1465,
0x2D12..0x2D53 ramps/zeros), so the applied retard equals E2. The key-on routine still runs: E686 = 0 after every key-on
(cal 0x1477 = 0), so LID 0xAA byte 13 reads 0x00 (0xFF with a knock-sensor fault).

### 2.6 E0D7 (M)
Not an ignition value: maps 0x066C/0x0720 (RPM x load, 72..252) are multiplied into injection quantities
(`diag_model_load` 0x13423C: q*E0D7/128 -> E4BE; `fuel_calc_base` 0x13B0C8: q*(256+2*E0D7)/256 -> E57E). It is a
fuel/VE correction map that is computed in the ignition function and switched together with the spark map by FD4C.5.
E3 changes map 0x066C: -3..-17 in the two highest-load columns below 3500 rpm, up to +40 at full load above 3200 rpm
(`../tables/TABLES.md`).

## 3. FD4C.4 / FD4C.5 / E2BE (`ign_altmode_switch` 0x13CB80) — "knock" refuted
E2BE `ign_altmode_timer` is a saturating timer incremented by `ign_altmode_timer_tick` 0x13CCA0 (task 15);
0x13CB80 / `ign_altmode_reset` 0x13CCB0 reset it. 0x13CB80 runs in task 4 (32 ms). When cal 0x013B bit 0 = 1 and
FD1C.0 && coolant > cal 0x2236 && !FD4A.12 && E596 > cal word 0x3492 && table 0x2241(RPM, normalised load) > cal 0x223D,
FD4C.7 ("alternate mode requested") is set; then after E2BE > cal 0x223A/0x223B/0x223C it sets FD6E.11, FD4C.4
(spark maps 0x024D/0x03B5 = 63 raw, about TDC) and FD4C.5 (fuel map 0x0720); leaving uses cal 0x2237/0x2238/0x2239.
FD4C.6 blocks knock adaptation during the transition. It also drives P7.3 through 0x13CB3C. Nothing here reads the
knock sensor. Staged spark + fuel map switch with a knock-learn freeze looks like a fuel-type (LPG) changeover or
similar alternative mode (L). In this calibration cal 0x013B bit 0 = 0 and table 0x2241 = 0, so it is **inactive**
(as in E2).

Note: **cal 0x013B bit 6** (new in E3: 0xC6, E2 0x84) is not part of this switch. Its readers are
`ign_altmode_state_calc` 0x12FEB2 and `aux_output_fdb4_9` 0x12FEFC, which drive output-driver bit FDB6.9 and the CAN
state byte F68E; the logic is a steady/flashing lamp driver and is most likely the **MIL** (`sensors_idle_ac.md` §4.1, M).
The ported "ign_altmode" names of these two functions are misleading.

## 4. Patch analysis

The patch design based on this chain is in `../../../projects/nitrous/PATCH_RETARD.md` (modification work, not part of
the reference). E3 patch point (`../port/findings_f.md` §1, H): **0x12B55E-0x12B573** (file 0x2B55E) inside
`ign_final_advance`, same offset (+0xA0) as E2 0x12B954; original bytes
`c2 f4 50 01 68 41 2d 07 c2 f4 50 01 68 42 2d 03 f3 f8 9d e2 c0 89`; r9 = advance after the knock subtract at 0x12B55C,
before the 0..255 clamp at 0x12B574; relative jumps unchanged. Spare calibration for N: **cal 0x0B1C..0x0B1F** (all 0,
read only with cal 0x014D bits 3/2 set) -> patched `movbz r4,N` = `C2 F4 1C 0B`. Flags to avoid for an arming bit:
FD4A.12 / FD4C.4 / FD20.9. Keep **cal 0x0150 = 0**: besides the override (bits 0+1), bit 0 also disables the
lamp/MIL output path (`aux_output_fdb4_9_gate` 0x12FEA0) and the coolant-lamp call in `fan_output` 0x11FEEE.

## 5. Open questions
- Exact zero (raw 61.3 vs 63 = TDC): timing light at a fixed-advance state.
- Meaning of FD1A.2, FD1A.7, FD1A.9, FD6C.11, FD6E.7 events (retard terms E128/E127/E126/E22A/E380) and FD4A.11
  (alternative idle-spark band / exit thresholds).
- What A/D channel 12 (FD20.9, map 0x0301) is wired to.
- Knock-chip part number and absolute frequency per code.
- Why the knock adaptation (§2.5.1) is present but calibrated off; meaning of FD26.15 / FD28.0.
- The physical load on FDB6.9 (MIL assumed, §3) — check the pinout.

## 6. E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
|---|---|---|---|---|
| All ignition functions | 0x126B92, 0x12B4BE, 0x12B6AA, 0x12B9B2, 0x12B9FE, 0x12E526, 0x12EB74, 0x12EED2, 0x13CB80 | 0x126F76, 0x12B8B4, 0x12BAA0, 0x12BDA8, 0x12BDF4, 0x12E90C, 0x12EF34, 0x12F292, 0x13C03E | relocation (RAM +0x18..+0x30, flags shifted, cal mostly −0x203) | H |
| Base spark map | cal 0x0199 | cal 0x039C | +6..+26 raw (+2.3..+9.8 deg) at high load, light load unchanged; -4..-8 raw at 6000 rpm full load | H (bytes) |
| VE map E0D7 | cal 0x066C | cal 0x086F | -3..-17 high load < 3500 rpm, up to +40 at full load > 3200 rpm | H (bytes) |
| Idle-spark-mode band (FD4A.11 case) | cal 0x0B26 = 5 | cal 0x0D29 = 2 | mode 2 entered up to 160 rpm (E2 64 rpm) above target when FD4A.11 | H |
| IAT spark correction curve | cal 0x1C42 | cal 0x1CFE | points 9..16: 116,111,108,107,... (E2 118,115,113,113,...): up to 6 raw (2.25 deg) more retard at high IAT | H |
| Anti-jerk RPM curve | cal 0x0DD3 | cal 0x0FD6 | 56,56,48,40,56,68.. (E2 64,64,64,48,56,68..): lower gain at low RPM | H (bytes) / M (effect) |
| Idle-speed spark default curve | cal 0x0DBF | cal 0x0FC2 | 45,45,45,45,27,45,45,45,45 (E2 72,72,66,35,27,35,66,72,72): weaker response to large idle-speed errors | H (bytes) / M |
| E12A tip-in/gear-window retard | cal 0x0EF3/0x0EF4 = 100/247, 0x0EF6, 0x0F0A, 0x0F1E | cal 0x10F6/0x10F7 = 200/254, 0x10F9, 0x110D, 0x1121 | wider N/V window; cap curve 60 raw (22.5 deg) up to 1600 rpm, falling to 0 at 3500 rpm (E2 27..53 raw, 0 above 1400 rpm); gain curves reshaped | H (bytes) / L (meaning) |
| Other retard-term cals | cal 0x0ECA = 0 (E2 0x51), 0x0EEF = 5 (3), 0x0EF2 = 2 (6) | 0x10CD, 0x10F2, 0x10F5 | E127 decays slower, other event retards retuned | H (bytes) |
| After-start per-cylinder spark trim | 0x1376A2, cal 0x1A83..0x1A8A (2 sets by FD26.7) | 0x136CE0, cal 0x1B44..0x1B47 | split by idle closed loop; all 0 and disabled (cal 0x0135 bit 6) -> no effect | H |
| Knock window length | cal 0x1280 | cal 0x1483 | 14,14,14,15 at the first four RPM rows (E2 14,14,19,18) | H (bytes) |
| Knock ratio offset / gain | cal 0x10D7 / 0x10EB | cal 0x12DA / 0x12EE | offset 15..50 (E2 9..26), gain curve reshaped: knock ratio less sensitive at mid RPM | H (bytes) / M (effect) |
| Knock chip gain map | cal 0x12B9 | cal 0x14BC | +2..+7 codes in the mid RPM/load cells | H (bytes) |
| Knock high-load zone threshold | cal 0x1203 | cal 0x1406 | last three RPM rows 143/125/107 (E2 161) | H |
| Knock retard steps | cal 0x1157 / 0x11A8 | cal 0x135A / 0x13AB | max step 10 / 13 raw (E2 13 / 18) | H |
| Adaptive re-seed spread | cal 0x1222 = 5 | cal 0x1425 = 13 | tighter adaptive retard spread | H (bytes) / M |
| Knock (octane) adaptation | 0x12F6F4..0x12FE62, cal 0x0137, 0x1351..0x13C0, 0x1465..0x1484, 0x2D12..0x2D53 | — | new code, calibrated off (§2.5.1) | M / H (off) |
| `knk_retard_control` applied/limp terms | 0x12EED2 (+94/−16 insns) | 0x12F292 | extra (0x80 − E174) and (0x80 − map 0x13B1) terms, neutral here | H |
| Knock fallback retard cal | cal 0x014C = 14 | cal 0x034F = 14 | same value | H |
| Knock window tooth wrap | 0x1164B2 (0x1164D6, 0x116648, 0x11665E) | 0x1164EC | tooth 120 wraps to 0 | H |
| Dwell guards | 0x115A5E / 0x115A8E | 0x115A70 / 0x115AC4 | one guard per coil | H |
| Anti-jerk branch tie case | 0x12BCD0 `jmpr cc_ULE` | 0x12C0C6 `jmpr cc_C` | only when E3B6 == E46E; correction 0 either way | M |
| Option byte 0x013B bit 6 | cal 0x013B = 0xC6 | cal 0x033E = 0x84 | lamp/MIL driver FDB6.9 active (not an ignition change) | M |
| Retard patch point | 0x12B55E | 0x12B954 | same bytes pattern, operands relocated (§4) | H |

## 7. Corrections to the E2 document
1. §2.1: the FD26.6 input (map 0x0504) is **A/D channel 12** (RAM 0xF980 = 0xF998 − 2·12), not "channel 0" (label from
   before the ADC addressing fix; `re/e2/questions/q_io.md` §2).
2. §2.2: the IAT correction range is **+16..−15 raw** in E2 (curve 0x1CFE minimum 113), not "+16..−5".
3. §2.2: in the mode-2 entry test, cal 0x0D29 (= 2) **replaces** the cal 0x0D28 band (= 16) when FD4E.F is set; it is not
   added ("+2"). The exit thresholds cal 0x0D2A/0x0D2B (56/41) are chosen the same way.
4. §2.2: the term descriptions of 0x12BF68 need the argument: E10A (anti-jerk, mode 1) uses curves 0x0FD6/0x10A3/0x109A,
   map 0x0FE6 and gear array 0x0FDF; E10B (idle-speed PID, mode 2) uses curves 0x0F71..0x0FC2 selected by start-class
   bits FD46.1..4, not "load bits". (Table/flag roles checked in the E3 asm 0x12BB72; E2 offsets = E3 + 0x203.)
5. §2.4: T1 is 4 µs/tick (16 MHz), not 3.2 µs: the dwell at the 5th breakpoint is 58·16·4 µs = 3.71 ms (already noted in
   E2 `q_units.md` §6).
6. §2.4: E566 is `adc_ubatt` = max(key − offset, battery) in **V·2048** (0.488 mV/bit), so the dwell breakpoints are
   5.9..32 V; "scale unconfirmed, likely 0.5 mV/bit -> 6..24 V" is superseded.
7. §4: the relative link to the patch document should be `../../../projects/nitrous/PATCH_RETARD.md` from `re/e2/subsys/`.
