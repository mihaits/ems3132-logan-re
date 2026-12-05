# Euro 3 on-board diagnosis (EOBD) — monitors, fault handling, OBD services (EMS3132 K7M, S110140023A E3)

New document for E3 (the E2 set had no OBD-monitor document: in E2 the same code exists but the calibration keeps it
off). Static analysis only. All addresses are E3 unless marked E2; cal = calibration offset (file 0x8000 + off);
flag bits decimal. Confidence: **high** = read from code and calibration bytes, **med** = role from data flow,
**low** = inferred. Sources: fn_docs b17/b18 (OBD services), b22 (second fault engine), b26 (lamp driver), b27-b30
(sensors, framework, monitors), findings_d/e/g/h/i. Fuel/lambda background: [fuel.md](fuel.md); K-line/KWP
transport and the CCP slave: [diag_comm_boot.md](diag_comm_boot.md).

**Summary.** E3 turns EOBD on almost entirely by calibration:

| Switch | Cal (E3) | E3 | E2 (cal) | Effect | Conf |
| --- | --- | --- | --- | --- | --- |
| Monitor enable mask → FD70 | 0x140 | 0xA2 | 0x343 = 0x00 | O2-sensor (bit 7), catalyst (bit 5), misfire (bit 1) monitors run | high |
| Fault confirmation (`dtc_debounce_cfg`.+0) | 0x1843 + 3·id | non-zero for 26 ids | 0x1905.. all 0 | faults are confirmed, stored, MIL-requested, pending-listed | high |
| MIL mask | 0x2EC4 (4 words) | FFEF DFFF DF35 ACFF | 0x295C: C10D 1F03 9F01 087F | 25 coded faults request the MIL | high |
| MIL lamp driver | 0x13B bit 6 | set (0xC6) | 0x33E = 0x84 (clear) | lamp output and PID 01 MIL bit driven at all | high (code), med (lamp identity) |
| Misfire blink request | 0x13F bit 6 | set (0x72) | 0x342 = 0x12 (clear) | short-window misfire (id 0x23) blinks the MIL | high (code), med (meaning) |
| Downstream O2 checks, heater, rear trim | 0x15B0-0x15B6, 0x13B bit 1, 0x132 bit 3 | on | off | see fuel.md §5 | high |
| Pending DTCs, PIDs 0x30/0x31, Mode 06 TIDs 81-84, readiness by counter | code | new | absent | new E3 code | high |

## 1. Architecture

```
 sensor / output-stage checks ──► dtc2_set_clear_fault 0x129DAA (60 "slots", KWP fault memory 0xE6C5, 0xFD8C..)
                                        │ table prog 0x111100: slot → OBD fault id (0xFF = none)
 OBD monitors (catalyst, misfire, ─────►▼
 O2 response, fuel system, A, E) ──► dtc_report_fault 0x134AFC (37 OBD fault ids 0x00-0x24)
                                        │ live bit in dtc_status_array 0xFD98/9A/9C/9E
                                        │ new live bit → dtc_pending_add 0x13573E (Mode 07 list)
                                        ▼
                                   dtc_confirm 0x13533C  ── stored page 0xFDE4/E8/EC/F0 (Mode 03)
                                        │                ── MIL page 0xFDE6/EA/EE/F2 & cal 0x2EC4 → FD38.15/FD3A.9
                                        │                ── freeze frame 0x13559C (Mode 02), Renault snapshot 0x11FCB4
                                   dtc_monitor 0x134964 (once per drive cycle, key-off): confirm/heal pass,
                                        pending prune, warm-up counter, readiness force
 MIL: mil_lamp_output 0x12FEFC / mil_lamp_state_calc 0x12FEB2 → FD6C.10, FDB6.9, state 0xF68E
```

| Element | Address | Role | Conf |
| --- | --- | --- | --- |
| Monitor scheduler | `dtc_sensor_monitor_task` 0x1330E6 (8 ms) | copies cal 0x140 into FD70.0/.1/.4/.5/.6/.7 (cal 0x138 bit 3 = 0 selects this path); enable conditions coolant/IAT/baro (cal 0x1702-0x1706); 4-slot priority confirm/heal of the sensor fault bytes 0xE1A5-0xE1A9 (heal timer 0xE017, cal 0x1707) | high (copy), med (rest) |
| Monitor start delays | `dtc_reload_debounce` 0x13365E, `dtc_decrement_debounce` 0x13349C (512 ms, while FD1C.1 running) | a monitor may run only when its down-counter is 0: E48A O2 (cal 0x2E5E = 1602 → ≈ 820 s; alt 0x2E60 = 80), E48C catalyst (0x2E62 = 1915 → ≈ 980 s; alt 0x2E64 = 117), E490 misfire (0x2E66 = 59 → ≈ 30 s; alt 0x2E68 = 61), E492 fuel system (0x2E6E = 59), E48E mon A / E488 mon E (0xFFFF). Alternate values when FD70.3 | med (unit 512 ms × running) |
| Reset pointers | `dtc_monitor_init` 0x1336D2 | 0xE494 → `diag_mon_a_reset` 0x13597C, 0xE498 → `diag_mon_c_reset` 0x136256, 0xE49C → `diag_catmon_reset` 0x133E3E, 0xE4A0 → `diag_mon_e_reset` 0x1372B4 | high |
| Common precondition | `diag_conditions_ok` 0x134742 | FD3C.12, FD14.3 (or FD70.3), FD14.6, FD40.12, FD38.5 all clear | high (code), med (bits) |
| Sensor-fault gates | `diag_sensor_fault_debounce` 0x134574 (4 ms), `diag_fast_latch_update` 0x134734 | debounced "relevant fault present" bits FD36.15, FD38.0-.7 that block the monitors | med |
| Diagnostic models | `diag_model_load` 0x13423C (E1B8, E4B4), `diag_model_exh_temp` 0x1343CE (E4C0, window FD36.14) | load and exhaust-temperature proxies for the enable windows | med (load), low (temp) |

## 2. Monitors

Every monitor has two reset aliases (one in `init_modules_list2` 0x12C5E8, one in `os_worker_list_a` 0x12C3CA), a
reset, an enable condition that sets a request bit in FD72, a run state machine and, in E3, a readiness-clear handler
(event codes 0/2/3/5 from `os_dispatch_group_b` 0x12C6CA and `dtc_clear_and_rebuild` 0x138CBE).

| Monitor | Run function (task) | Fault id → code | Enable (cal value) | Active in E3 | Readiness bit | Mode 06 | Conf |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Catalyst efficiency | `diag_catmon_task` 0x1337B4 (8 ms) | 0x20 → **P0420** | FD70.5 ← cal 0x140 bit 5 = 1; `diag_monitor_master_gate` 0x1340BA | **yes** | FDD2.14 | TID 0x82 | high |
| Misfire | `diag_mon_d_run` 0x13656A (180°, `os_task13_tdc` 0x1391F8) | 0x22 / 0x23 → **P0300-P0304** | FD70.1 ← cal 0x140 bit 1 = 1 | **yes** | FDD4.11 | TID 0x83 | high |
| Upstream O2 response / ageing ("monitor C") | `diag_mon_c_run` 0x136006 (8 ms) | 0x1E → **P0130** | FD70.7 ← cal 0x140 bit 7 = 1; needs rear trim active FD6A.5 | **yes** | FDD4.6 | TID 0x81 | high (code), med (meaning) |
| Fuel system | `lam_adapt_run` 0x135D16 (8 ms) | 0x24 → none (0xFFFF) | FD70.0 ← cal 0x140 bit 0 = **0** | **no** (enable bit clear; see §2.4) | FDD4.5 | TID 0x84 | high |
| Monitor A (lambda shift between two ignition/torque phases) | `diag_mon_a_run` 0x135994 (32 ms) | 0x21 → none | FD70.4 ← bit 4 = 0; coolant > cal 0x18B7 = 0xFF, IAT > 0x18B8 = 0xFF, baro_inv < 0x18B9 = 0 | **no** | — | — | high (disabled) |
| Monitor E (intrusive enrichment, counts O2-lean time) | `diag_mon_e_run` 0x13719C (8 ms) | 0x1F → none | FD70.6 ← bit 6 = 0; cal 0x1A6A = 0xFF, RPM window cal 0x32C4 = 0xFFFF / 0x32C6 = 0, cal 0x1A63 = 0xFF, pass count cal 0x32C2 = 0xFFFF | **no** | — | — | high (disabled) |
| Downstream O2 sensor (circuit/plausibility) | `lam_read_sensors` 0x13143A (8 ms) | slot 0x11 → id 0x0B → **P0136** | thresholds cal 0x15B0 = 0xF6, 0x15B2 = 0x02, 0x15B3/4 = 0x25, 0x15B6 = 1 | **yes** (E2 thresholds disabled) | (components) | — | high |
| Upstream O2 sensor (circuit) | `lam_read_sensors` 0x13143A | slot 0x10 → id 0x0A → **P0130** | cal 0x15A8..0x15AD | yes | (components) | — | high |
| O2 heaters | output-stage scan `fault_react` 0x1283C4 (slots 0x28/0x2A); `lam_heater_control` 0x13198A resistance (slots 0x29/0x2B) | 0x18 → **P0135**, 0x1A → **P0141**; 0x19/0x1B → none | downstream heater needs cal 0x13B bit 1 (set) | yes | — (PID 01 heater bit not supported) | — | high (mapping), med (which check gives which slot) |

### 2.1 Catalyst monitor (`diag_catmon_task` 0x1337B4)
- States 0 → 0x10 → 0x20 → 0x21 → 0x30 → 0x40 → 0x50 (state 0xE4B2). Steady-state window with hysteresis
  (`diag_steadystate_window_a/_b` 0x133ECA/0x133FA4 → FD72.5): vehicle speed cal 0x170C/0x170D, RPM/32
  0x1711/0x1712, load 0x1716/0x1717, load agreement 0x171B, coolant 0x171D (set A; set B when FD70.3). Master gate
  0x1340BA: FD70.5, rear delay E428 = 0, start delay E48C = 0, FD2A.5 (closed loop), FD36.14 (exhaust-temp window,
  cal 0x1833/0x1834), stability counter E1B7 ≤ cal 0x172D (high).
- The test forces the lambda controller, integrates the downstream O2 response E188 (filters
  `diag_o2_down_filt1/2` 0x1344B4/0x1344E2) against the lambda factor through the slew model E4A4/E4AA/E4AC
  (0x134110, 0x134154, rates cal 0x2E74-0x2E78), curves cal 0x172E (setpoint) and 0x173F (threshold) (med: oxygen
  storage through the downstream response is the likely quantity). How the excursion amplitude is produced while the
  forced-excursion step curves cal 0x1528/0x1531 are zero is not resolved (low).
- Result: `dtc_report_fault(1|0, 0x20)` at 0x133DC6/0x133DD6; stored 0xE688 = integrator E4A8, 0xE70F = E1AA,
  0xE68A = E1AF (NVM area). FD74.13 = last result fail. FD36.2 = test completed this cycle.
- Readiness (`diag_slew_lambda_sync` 0x1341A2, E3 rule): once per monitor reset (latch FD36.13), FDD2.14 is set at
  once on a pass; on a fail, counter 0xE710 += cal 0x18A3 (= `dtc_debounce_cfg`[0x20].+0 = 3) and FDD2.14 is set when
  it reaches 0xFF (≈ 85 failed runs). E2 set FDD2.14 on every completed pass of the crossing branch (high).
- E3 calibration: curve 0x172E point 3/4 45/41 → 50/44, curve 0x173F lowered (23..12 → 18..11) (high, values).

### 2.2 Misfire monitor (`diag_mon_d_run` 0x13656A)
- Enable `diag_mon_d_enable_cond` 0x136D7E → FD72.1: FD70.1, start delay E490 = 0, RPM 600-4500 (cal 0x2F3E/0x2F40),
  coolant > cal 0x191B or FD70.3, engine synced FD68.7, no transient/cut/fault flags, crank-acceleration adaptations
  learned (E7F1, E7F2 ≠ 0), MAP threshold curves 0x191C/0x1925 (high).
- Signal (`diag_mon_d_compute` 0x136F90): crank acceleration `crank_accel_a` 0xE35A per segment against a
  reference (E4F2..E4FA) with a threshold from map 0x2F4E (or 0x3108 when cal 0x13B bit 3; clear in E3); MAP and RPM
  transient flags exclude segments (cal 0x2F4C = 180 rpm) (med).
- Counting: per-cylinder counts E205-E208; short window E4E4/E4E8 against cal 0x2F44 = 400 / 0x2F46 = 15315 →
  id **0x23**; long window E4EA/E4EC against cal 0x2F48 = 2000 / **0x2F4A = 85 (E2 125)** with consecutive count
  cal 0x1A23 = 8 → id **0x22**. 400 / 2000 segments = 200 / 1000 crankshaft revolutions, the EOBD catalyst-damage and
  emission windows (med for that reading). Cylinder bits FDD4.7-.10 (`diag_misfire_percyl_ratio` 0x136EC2, share >
  cal 0x1A29 = 0x33 ≈ 20 %) choose P0301-P0304 or P0300 (several) in `dtc_get_code` (high).
- Id 0x23 has no MIL-mask bit; with cal 0x13F bit 6 set, `dtc_report_fault` mirrors its fail bit FD74.9 into FD3A.0,
  which makes the lamp driver blink (§5). Id 0x22 requests a steady MIL (high code, med meaning).
- Readiness: on the first completion per cycle (latch FD40.1) a pass sets FDD4.11; fails add cal 0x18AC (id 0x23,
  = 1) / 0x18A9 (id 0x22, = 3) to E766/E767, FDD4.11 when they reach 0xFF (E3 only). Mode 06 TID 0x83 = E6B4,
  segments with misfire (saturating), cleared by `diag_misfire_m06_count_reset` 0x137178 (FD1C.0 and FD40.2 = old
  FD1A.15) (high action, low trigger meaning).

### 2.3 Upstream O2 response / ageing — monitor C (`diag_mon_c_run` 0x136006)
- Enable `diag_mon_c_enable_cond` 0x13628C (steady cruise with hysteresis; E3 values set A: speed 63-130, RPM/32
  58-119 (1856-3808 rpm), coolant > 0xB8, MAP < 0xCA, load step < 10) and `diag_mon_c_precond` 0x1364FA (FD70.7,
  start delay E48A = 0, **rear trim active FD6A.5**, activation count ≤ cal 0x18D7) (high).
- `diag_mon_c_accumulate` 0x136400 measures the mean time between upstream switches (8 ms ticks, after cal
  0x18D5/0x18D6 switches; complete when the sum > cal 0x18D3/0x18D4 ·256) → E1F3, and latches the signed high byte of
  the downstream-trim offset `lam_rear_offset` 0xE426 → E1F0 (high).
- Fault id 0x1E (P0130) if E1F3 > limit E1F4 = curve 0x18EA(load) or E1F0 outside the window from curves
  0x18D8/0x18E1(E1F3). Because the precondition needs the rear trim, this monitor can only run when cal 0x132 bit 3
  is set — i.e. in E3 (high).
- Readiness FDD4.6 (latch FD3C.11; fail counter E764 += cal 0x189D = 3). Mode 06 TID 0x81: value E762 = E1F3,
  limit E763 = E1F4 (E2 0xE6BB/0xE6BC).

### 2.4 Fuel system (`lam_adapt_run` 0x135D16)
- Three tests on the lambda adaptation (`lam_adapt` E096/E097 vs stored E7E0/E7E1, mean `lam_factor_mean` E408):
  (1) adaptations inside cal 0x18C7..0x18CA but mean outside [cal 0x2F18 = 0x5DC0, 0x2F1A = 0x9C40] (0.73..1.22);
  (2) adaptation drift ≥ cal 0x18CB-0x18CE with mean outside 0x2F1C/0x2F1E; (3) adaptation at a limit (cal
  0x147-0x14A) with mean beyond 0x2F20-0x2F26. With E3 values only test 1 can trigger (high).
- Enable `lam_adapt_enable_cond` 0x135FA4 needs **FD70.0 = cal 0x140 bit 0, which is 0** in E3: the monitor never
  enables, so id 0x24, readiness FDD4.5 and Mode 06 TID 0x84 stay at their reset values (TID 0x84 answers value
  0x8000, min 0, max 0xFFFF after a clear; 0x135CE0). Fault id 0x24 has no P-code, confirm byte 0 and no MIL bit, and
  cal 0x0DE bit 1 (fuel system supported) is 0: consistent (high).
- E3 additions (inert here): readiness by counter E761 (+cal 0x18AF = 0), Mode 06 record E6AE/E6B0/E6B2.

### 2.5 Monitors A and E (calibrated off)
- Monitor A `diag_mon_a_run` 0x135994: two timed phases (FD3A.11 / FD3A.10 → ignition transient load from cal
  0x892, read by 0x128D58/0x128F4C/0x138FA4) and a fault (id 0x21) if the mean lambda shifts by more than curves
  0x2ED4/0x2EF6. Disabled by FD70.4 = 0 and impossible enable limits (above). Purpose unresolved (low). The E2 note
  "no DTC report" was wrong: both images report id 0x21.
- Monitor E `diag_mon_e_run` 0x13719C: sets FD40.3 (forces `fuel_corr_e352` 0x129020 to hold E20A and
  `fuel_calc_enrich` 0x13B542 to E290 = 0x20), counts 8 ms passes with the upstream O2 lean, fault id 0x1F.
  Disabled (above). Purpose unresolved (low).

## 3. Fault handling: report, debounce, confirm, store, heal

| Step | Function | Rule (E3) | Conf |
| --- | --- | --- | --- |
| Report | `dtc_report_fault` 0x134AFC (r12 present, r13 id, r14 step) | by monitor type (prog 0x1111C2): **0x80 counter** — occurrence counter 0xE1C4[id] += `dtc_debounce_cfg`.+2 (cal 0x1845 + 3·id) + step, saturating; the live bit is set at saturation; **0x40 memory** and **0x2x sample-now** — `dtc_debounce` + enable-condition test (`dtc_check_enable_cond` 0x135160). Sets/clears the live bit in 0xFD98 + 2·index (prog 0x111178) with mask prog 0x1124D0; a clear→set edge calls `dtc_pending_add` (E3); inserts the id into the 10-slot active list 0xE736 and calls `dtc_confirm` | high (structure) |
| Second engine | `dtc2_set_clear_fault` 0x129DAA, `dtc2_counter_e653_inc` 0x129E94, `dtc2_set_clear_fault_simple` 0x129EE4 | 60 slots, counters 0xE6C5 (step cal 0x9A9 table), words 0xFD8C.. / 0xFDDA..; Renault snapshot `dtc_freeze_frame_capture` 0x11FCB4 (KWP LID 0x90); forwards to `dtc_report_fault` with id = prog 0x111100[slot] | high |
| Confirm | `dtc_confirm` 0x13533C (from `dtc_report_fault` and `dtc_monitor`; skipped while FD20.8) | cfg +0 = 0 → fault bits cleared in the stored and MIL pages, slot freed (**every id in E2**). cfg +0 > 0: while live and not yet in the MIL page, counter 0xE718[slot] +1; at counter ≥ +0 → set stored bit (0xFDE4 page) and MIL-page bit (0xFDE6 page), MIL request FD38.15/FD3A.9 if the id's bit is in cal 0x2EC4, OBD freeze frame (`dtc_freeze_frame_capture_2` 0x13559C) and Renault snapshot (external id prog 0x11119D); counter := +1 (cal 0x1844.., = 3) | high (code), med (count = one report per cycle) |
| MIL off | `dtc_confirm` | while confirmed and no longer live: counter −1 per call; below 2 the MIL-page bit is cleared and `dtc_update_mil` re-evaluated → MIL off after 3 fault-free evaluations | high (code), med (cycles) |
| Heal (erase) | `dtc_update_status` 0x1354D8 (from `dtc_monitor`) | stored bit set and not live: heal counter 0xE722 −1 when the cycle had a warm-up (FD3A.7), MIL-page bit clear, FD20.8 clear; reload cal 0x18B2 = 37 while live; at 0 → stored bit cleared, freeze frame cleared if it belongs to this id, misfire cylinder bits cleared for ids 0x22/0x23 | high (code), med (37 warm-up cycles) |
| End of cycle | `dtc_monitor` 0x134964 via `os_worker_list_b` 0x12C4AC (`pwr_state_machine` 0x1287DE state 1→2, key-off) | confirm/heal pass over the active list, `dtc_debounce` 0x1350B2 (group flags FD3A.1-.6), **E3:** pending prune, warm-up counter, readiness force | high (code), med (once per cycle) |
| MIL request | `dtc_update_mil` 0x134D40 | FD38.15 / FD3A.9 = any (MIL page & cal 0x2EC4); also forced when cal 0x13F bit 5 (set in E3) and FD68.9 (request from the external-module frame decoder 0x12A44E) | high (code), low (FD68.9 source meaning) |
| Clear codes | `dtc_build_active_list` 0x13486A (init modes 0/2/3/5), readiness-clear handlers 0x133784, 0x135CE0, 0x135FD6, 0x13652A; Mode 04 → `obd_mode04_mil_off` 0x1247CE | clears lists, status pages, MIL, freeze frame, PIDs 0x21/0x30/0x31 counters, readiness bits and counters, pending list, Mode 06 records. E3 also runs the full clear for mode 2 | high |

`dtc_debounce_cfg` (cal 0x1843, 3 bytes per id): +0 = confirm count (also the pending-list enable and the
readiness-counter step), +1 = MIL-off count (3 for all ids except 0x1C), +2 = counter-type report step. In E2 every
+0 is 0; in E3 +0 = 3 for most ids, 2 for 0x04/0x05, 1 for 0x23, and 0 for 0x08, 0x0C, 0x14-0x16, 0x19, 0x1B, 0x1C,
0x1F, 0x21, 0x24 (26 non-zero). Id 0x05 +2 changed 0xFF → 0x56 (high).

## 4. Fault id → P-code table (cal 0x2E7A, little-endian words, sent high byte first)

Status bit = live bit in `dtc_status_array` (index prog 0x111178, mask prog 0x1124D0); the stored and MIL pages use
the same bit at 0xFDE4/0xFDE6 + 4·index. Type: 0x80 counter, 0x40 memory, 0x21 sample-now. Cfg = `dtc_debounce_cfg`
+0/+1/+2. MIL = bit set in cal 0x2EC4. Pending = eligible for the Mode 07 list (+0 ≠ 0). Source "slot" = second
fault engine slot that forwards to this id (prog 0x111100). Code values and table layout are identical in E2; only
cfg and MIL differ (E2: cfg +0 = 0 for all, MIL only id 0x1C). Meanings from the source functions and the E2
reference (`re/e2/FIRMWARE.md` §14.5) (code high, meaning med).

| Id | Code | Meaning | Source | Status bit | Type | Cfg | MIL | Pending |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0x00 | P0105 | MAP sensor | slot 0x02 | FD98.13 | 0x80 | 3 / 3 / 0 | yes | yes |
| 0x01 | P0120 | throttle position | slot 0x03 | FD98.12 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x02 | P0115 | coolant temperature | slot 0x04 | FD98.11 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x03 | P0110 | intake air temperature | slot 0x05 | FD98.10 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x04 | P0325 | knock sensor | slot 0x06 | FD98.9 | 0x80 | 2 / 3 / 1 | yes | yes |
| 0x05 | P0500 | vehicle speed | slot 0x08 | FD98.7 | 0x80 | 2 / 3 / 86 | yes | yes |
| 0x06 | P0335 | crank sensor | slot 0x09 | FD98.6 | 0x80 | 3 / 3 / 16 | yes | yes |
| 0x07 | P0335 | crank sensor (second condition) | slot 0x0A | FD98.5 | 0x80 | 3 / 3 / 8 | yes | yes |
| 0x08 | — | not identified | slot 0x0B | FD98.4 | 0x80 | 0 / 3 / 0 | no | no |
| 0x09 | P0600 | serial link (immobilizer / external module) | slot 0x30 | FD98.1 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x0A | P0130 | upstream O2 circuit (`lam_read_sensors`) | slot 0x10 | FD9A.15 | 0x80 | 3 / 3 / 0 | yes | yes |
| 0x0B | P0136 | downstream O2 circuit / response (`lam_read_sensors`) | slot 0x11 | FD9A.14 | 0x80 | 3 / 3 / 0 | yes | yes |
| 0x0C | — | not identified | slot 0x12 | FD9A.13 | 0x80 | 0 / 3 / 0 | no | no |
| 0x0D | P0201 | injector 1 circuit | slot 0x17 | FD9A.7 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x0E | P0202 | injector 2 circuit | slot 0x18 | FD9A.6 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x0F | P0203 | injector 3 circuit | slot 0x19 | FD9A.5 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x10 | P0204 | injector 4 circuit | slot 0x1A | FD9A.4 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x11 | P0351 | ignition coil A | slot 0x1B | FD9A.3 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x12 | P0352 | ignition coil B | slot 0x1C | FD9A.2 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x13 | P0230 | fuel-pump relay circuit | slot 0x1E | FD9C.14 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x14 | — | not identified | slot 0x1F | FD9C.13 | 0x80 | 0 / 3 / 0 | no | no |
| 0x15 | — | not identified (MAP plausibility slot 0x15 is a different id space) | slot 0x25 | FD9C.7 | 0x80 | 0 / 3 / 0 | no | no |
| 0x16 | — | not identified | slot 0x26 | FD9C.6 | 0x80 | 0 / 3 / 0 | no | no |
| 0x17 | P0443 | canister-purge valve circuit | slot 0x27 | FD9C.5 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x18 | P0135 | upstream O2 heater circuit (output stage) | slot 0x28 | FD9C.4 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x19 | — | upstream O2 heater resistance (`lam_heater_control`) | slot 0x29 | FD9C.3 | 0x80 | 0 / 3 / 0 | no | no |
| 0x1A | P0141 | downstream O2 heater circuit (output stage) | slot 0x2A | FD9C.2 | 0x80 | 3 / 3 / 1 | yes | yes |
| 0x1B | — | downstream O2 heater resistance (`lam_heater_control`) | slot 0x2B | FD9C.1 | 0x80 | 0 / 3 / 0 | no | no |
| 0x1C | — | not identified | slot 0x2C | FD9C.0 | 0x80 | 0 / 0 / 13 | yes (never confirmed) | no |
| 0x1D | P0505 | idle air valve (stepper) | slot 0x2D | FD9E.7 | 0x80 | 3 / 3 / 255 | yes | yes |
| 0x1E | P0130 | upstream O2 response / ageing (monitor C) | `diag_mon_c_run` | FD9E.15 | 0x40 | 3 / 3 / 255 | yes | yes |
| 0x1F | — | monitor E | `diag_mon_e_run` | FD9E.14 | 0x40 | 0 / 3 / 255 | no | no |
| 0x20 | P0420 | catalyst efficiency | `diag_catmon_task` | FD9E.13 | 0x40 | 3 / 3 / 255 | yes | yes |
| 0x21 | — | monitor A | `diag_mon_a_run` | FD9E.12 | 0x40 | 0 / 3 / 255 | no | no |
| 0x22 | P0301 slot → P0300-P0304 | misfire, long (emission) window | `diag_mon_d_run` | FD9E.10 | 0x21 | 3 / 3 / 255 | yes | yes |
| 0x23 | P0302 slot → P0300-P0304 | misfire, short (catalyst-damage) window | `diag_mon_d_run` | FD9E.9 | 0x21 | 1 / 3 / 255 | no (blinks via FD3A.0) | yes |
| 0x24 | — | fuel system | `lam_adapt_run` | FD9E.8 | 0x21 | 0 / 3 / 255 | no | no |

Misfire codes for ids 0x22/0x23 (`dtc_get_code` 0x1356AA, by FDD4.7-.10): cal 0x2EBE = P0301, 0x2EC0 = P0302,
0x2ECC = P0303, 0x2ECE = P0304, 0x2ED0 = P0300 (high). The `dtc_mil_mask` words sit inside this block (cal
0x2EC4-0x2ECB).

## 5. MIL

| Item | Address | Detail | Conf |
| --- | --- | --- | --- |
| Request | FD38.15 (and FD3A.9 "MIL on" for the distance counter) | from `dtc_update_mil` 0x134D40 | high |
| Blink request | FD3A.0 | set by `dtc_report_fault` for id 0x23 while FD74.9 (short-window misfire failing) if cal 0x13F bit 6 (E3 set; E2 clear) | high |
| Lamp state | `mil_lamp_state_calc` 0x12FEB2 → 0xF68E | 0 off, 1 on (bulb check or FD38.15), 2 blink (FD3A.0); 0 always if cal 0x13B bit 6 clear (E2) | high (code), med (consumer of 0xF68E not traced) |
| Lamp driver | `mil_lamp_output` 0x12FEFC (128 ms job via 0x12FEA0) → FD6C.10, FD5A.8, output image FDB6.9 | engine running: bulb check while counter E015 ≠ 0 (loaded cal 0x1670 = 24 by `mil_lamp_timer_arm` 0x12FE8E; RPM limit cal 0x2E52 = 0xFFFF); blink 3+3 calls (~0.4 s on/off) for FD3A.0; steady for FD38.15; cal 0x13B bit 6 clear → off. FD5A.7 (other lamp user, e.g. KWP actuator test) has priority on FDB6.9 | high (code), med (MIL identity: FD6C.10 is the PID 01 MIL bit and Mode 04 clears the same bits) |
| Mode 04 | `obd_mode04_mil_off` 0x1247CE | clears FD6C.10, FD5A.8, FDB6.9 (unless FD5A.7) at once | high |

fn_docs b26 still titles these three functions `ign_altmode_state_calc` / `aux_output_fdb4_9` / `ign_altmode_arm`;
the merged names (`mil_lamp_*`) are the correct ones. In E2 the driver is disabled (cal 0x33E bit 6 = 0) and no fault
is ever confirmed, so the OBD MIL path is dead in E2 (high).

## 6. Readiness

Bits (set = complete), readers `obd_mode01_read_current_data` 0x123A52 (PID 01), mirrors into FD72 by
`diag_copy_fdd4_fdd2_to_fd76` 0x136D68 (100 ms).

| Monitor | Bit | Supported in PID 01 (cal) | Set by (E3) | Active with this cal | Conf |
| --- | --- | --- | --- | --- | --- |
| Misfire | FDD4.11 | yes (cal 0x0DE = 0x05, bit 0) | 0x13656A, pass or fail counter E766/E767 | yes | high |
| Fuel system | FDD4.5 | **no** (cal 0x0DE bit 1 = 0) | 0x135D16 | no (monitor disabled) | high |
| Comprehensive components | FDD4.0 | yes (bit 2) | `diag_warmup_latch` 0x134AC0 when timer 0xE054 (cal 0x18B5 = 0xE1) runs out while running | yes | med |
| Catalyst | FDD2.14 | yes (cal 0x0DF = 0x21, bit 0) | 0x1341A2, pass or counter 0xE710 | yes | high |
| O2 sensor | FDD4.6 | yes (cal 0x0DF bit 5) | 0x136006, pass or counter E764 | yes | high |
| Heated catalyst / EVAP / secondary air / A/C / O2 heater | — | no | — | — | high |

PID 01 bytes (E3): A = stored-DTC count (`dtc_count_stored` 0x134D7E) | 0x80 if FD6C.10; B = cal 0x0DE & 7 plus
"incomplete" bits from FDD4.11/.5/.0 masked by cal 0x0DE; C = cal 0x0DF; D = incomplete bits from FDD2.14 (bit 0) and
FDD4.6 (bit 5) masked by cal 0x0DF (E2 used FD76.12/.14). Readiness force (E3, `dtc_monitor`): 0xE741 += cal 0x18B6
per cycle unless FD34.15; at 0xFF all five bits are set — **inert, cal 0x18B6 = 0** (high).

## 7. Freeze frame, Mode 06, Mode 07, counters

* **OBD freeze frame** (`dtc_freeze_frame_capture_2` 0x13559C, at confirmation, with priority arbitration on FDD4.1-.3):
  fault id 0xE696, DTC 0xE692/0xE693, load 0xE711 (PID 04 via `obd_calc_pid04_load` 0x1239BE), RPM 0xE690,
  STFT/LTFT snapshots 0xE712/0xE713/0xE740 (`lam_factor` E406, `lam_adapt_add_nv` E7E0, `lam_adapt_mul_nv` E7E1),
  speed 0xE714, coolant 0xE715, MAP 0xE716, fuel status (FD6A.7) → FDD2.15. Reset by `dtc_freeze_frame_reset`
  0x13566C (adaptive snapshots 0x80, FDD4.3 = empty). Mode 02 (`42 PID 00 data`, mask cal 0x0E2 = 7E 38 00 00):
  PIDs 02, 03, 04, 05, 06, 07, 0B, 0C, 0D; **E3:** PIDs 03-0D answer NRC 0x12 when 0xE696 = 0 (no frame) (high).
* **Mode 06** (`diag_mode06_test_results` 0x123F7E, rewritten in E3; TID-80 mask cal 0x0E6 = 0xF0):

  | TID | Value | Limit | Monitor | Conf |
  | --- | --- | --- | --- | --- |
  | 0x81 | E762 (mean upstream switch period E1F3) | E763 (limit E1F4) | O2 response (monitor C) | high |
  | 0x82 | E688 high byte (catalyst integrator) | E70F | catalyst | high (source), med (meaning) |
  | 0x83 | E6B5:E6B4 misfire segment count | 0xFFFF | misfire | high |
  | 0x84 | E6AF:E6AE mean lambda | max E6B3:E6B2 (CID 0x00), min E6B1:E6B0 (CID 0x80), two frames | fuel system (inactive) | high |

  E2 answered TIDs 01 and 02 only (mask cal 0x2E6 = C0 00 00 00).
* **Mode 07 / pending list** (new): `dtc_pending_add` 0x13573E (from `dtc_report_fault`) stores up to 10 DTC codes
  0xE69A[10] (count 0xE742) with up to 3 fault ids each (0xE743[3][10]); only ids with cfg +0 ≠ 0. `dtc_pending_prune`
  0x1357F8 (in `dtc_monitor`) removes an entry when all its ids are absent and their monitor completed this cycle
  (`dtc_pending_monitor_passed` 0x1358A8: catalyst FD36.2, id 0x1E FD3C.4, id 0x24 FD3C.1, misfire FD3C.15, others
  the drive-cycle latch FD3A.8). Read by `obd_mode07_read_pending_dtc` 0x124158 through `dtc_pending_read_list`
  0x134F78, 3 codes per `47` frame (high).
* **Mode 03** `diag_mode03_read_dtc` 0x123F08 → `dtc_read_stored_list` 0x134E4A (stored page, codes deduplicated,
  3 per `43` frame) (high).
* **Counters** (Mode 01):

  | PID | RAM | Rule | E3/E2 | Conf |
  | --- | --- | --- | --- | --- |
  | 0x21 distance with MIL on | 0xE68F:0xE68E (sub-km 0xE698) | `dtc_mil_distance_counter` 0x135008 (1 s): +speed per second, +1 km per 3600; reset on the MIL rising edge and when no MIL fault remains | both | high |
  | **0x30** warm-ups since codes cleared | 0xE717 | +1 per `dtc_monitor` run with FD3A.7 (warm-up seen: coolant ≥ start coolant 0xE211 + cal 0x18B3 (= 0x23, ≈ 22 °C) and > cal 0x18B4 (= 0xB0, ≈ 70 °C)), saturating 0xFF | E3 only | high (code), med (°C) |
  | **0x31** distance since codes cleared | 0xE695:0xE694 (sub-km 0xE4D8) | same accumulation as PID 0x21, independent of the MIL; cleared only by clear-codes | E3 only | high |

  PIDs 0x30/0x31 are answered but not advertised (PID 20 mask cal 0x0DA = 80 00 00 00) (high).
* **Mode 09**: INFOTYPE mask cal 0x0E7 = FC 00 00 00 (01-06; E2 0x30); CALID and CVN (calibration CRC accumulator 0xFC7E, retry while
  computing) — details in diag_comm_boot.md.

## 8. Open questions / car checks

* Whether `dtc_confirm` counts once per drive cycle or once per report (decides 1-3 cycles vs 1-3 reports to store a
  fault); car: provoke a sensor fault and watch Mode 07 then Mode 03 over drive cycles.
* That `dtc_monitor` runs exactly once per cycle (watch 0xE717 after a warm drive).
* Catalyst monitor measured quantity and the excursion source; physical meaning of the slew model 0xE4A4..0xE4AC.
* Writers of FD34.15, decrement of the timers E025-E028/E03C/E03D/E072/E073/E015; meaning of FD20.8 (blocks
  confirmation), FD70.3 (alternate window/delay set), FD1A.15/FD1C.0.
* Fault ids 0x08, 0x0C, 0x14-0x16, 0x1C: source slots identified, physical checks not.
* Consumer of the lamp state 0xF68E; whether the physical MIL is FDB6.9 on this harness (car: key-on bulb check).

## E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
| --- | --- | --- | --- | --- |
| Monitor enable mask | cal 0x140 = 0xA2 | cal 0x343 = 0x00 | catalyst, misfire, O2 monitors run | high |
| Confirm byte `dtc_debounce_cfg`.+0 | cal 0x1843.. (26 ids non-zero) | cal 0x1905.. (all 0) | faults stored and MIL-requested only in E3 | high |
| MIL mask | cal 0x2EC4 | cal 0x295C | 25 coded faults request the MIL (E2: only id 0x1C, never confirmed) | high |
| MIL driver enable | cal 0x13B bit 6 | cal 0x33E bit 6 | lamp driven only in E3 | high |
| Misfire blink / forced MIL options | cal 0x13F bits 6 / 5 (0x72) | cal 0x342 (0x12) | blink on id 0x23; forced MIL with FD68.9 | high (code) |
| Misfire long-window threshold | cal 0x2F4A = 85 | cal 0x29E2 = 125 | more sensitive emission misfire detection | high (value) |
| Catalyst curves | cal 0x172E, 0x173F | cal 0x17F0, 0x1801 | changed threshold/setpoint | high (values) |
| Catalyst result / readiness | 0xE70F, counter 0xE710, latch FD36.13 | 0xE68B, none | readiness once per reset, by counter on fail | high |
| Readiness by counter | E761, E764, E766/E767, 0xE710 | — | readiness completes after repeated fails | high |
| Pending list, Mode 07 | 0x13573E/0x1357F8/0x1358A8/0x134F78, 0x124158 | — | new | high |
| PIDs 0x30 / 0x31 | 0xE717, 0xE694 | — | new | high |
| Readiness force counter | 0xE741, cal 0x18B6 = 0 | — | new, inert | high |
| Mode 06 | TIDs 81-84, cal 0x0E6 = 0xF0 | TIDs 01, 02 | rewritten; TID 81/82 reuse the E2 data | high |
| Mode 02 empty frame | NRC 0x12 when 0xE696 = 0 | always answered | | high |
| Mode 04 | lamp off at once (0x1247CE) | — | | high |
| Clear codes, init mode 2 | full clear | FDD4.0 only | | high |
| Monitor resets | latches FD3C.2/FD3C.11/FD40.1/FD36.13 added | — | once-per-cycle readiness | high |
| Downstream O2 diagnosis | cal 0x15B0-0x15B6 enabled | cal 0x1672-0x1678 disabled | P0136 checks active | high |
| Downstream heater | cal 0x13B bit 1 | cal 0x33E bit 1 | P0141 path and heater active | high |
| Table relocations | mask prog 0x1124D0, cal 0x1843/0x2E7A/0x2EC4, status 0xFD98.. | 0x1121E6, cal 0x1905/0x2912/0x295C, 0xFD9C.. | relocation; P-code contents identical | high |

## Corrections to the E2 documents

* E2 `re/e2/FIRMWARE.md` §14.5 lists fault 36 (0x24) as a "misfire-group companion": it is the fuel-system monitor
  `lam_adapt_run` (E3 0x135D16; b30, high).
* E2 monitor A note "no DTC report" was wrong: id 0x21 is reported in both images (b30, high).
* E2 docs imply stored DTCs and a MIL: with `dtc_debounce_cfg`.+0 = 0 for every id, `dtc_confirm` always takes the
  clear path, and the MIL driver is disabled by cal 0x33E bit 6 = 0, so the E2 calibration never stores an OBD
  fault, never shows Mode 03 codes from this path and never lights the MIL through it (high code, med effect on the
  car — the Renault fault memory 0xE6C5 still records faults).
