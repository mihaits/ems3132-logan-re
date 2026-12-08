# q_kwp_app — Application-side diagnostic communication (KWP2000 / ISO 14230 + OBD-II), E3

**Image:** `firmware/extracted/logan16_S110140023A_E3_full.bin` (EMS3132, C167, 16 MHz, Dacia Logan K7M, software
`S110140023A`). Static analysis only. Program addresses `0x11xxxx-0x13xxxx` (file = addr − 0x100000); "cal 0xNNNN"
= calibration offset (file 0x8000 + off); RAM/SFR 16-bit. Confidence per claim.

This document is the **basis for a data logger**: request/response layouts and the ReadDataByLocalIdentifier
(RDLI) map are given byte by byte with E3 RAM sources and units. The record table 0x111B24 and the source pool
0x1116C2 were dumped from the E3 image for this write-up; every RAM cell was checked against its E3 writer
(`q.py xref`). Function detail: `re/e3/fn_docs/b16.md` (KWP), `b17.md`/`b18.md` (OBD), `b29.md`/`b30.md` (DTC).

---

## 0. Answer status

**Fully answered (high):** transport and call-back path; both dispatchers and their tables; all SIDs; the
complete RDLI map (every LID, every byte, E3 source); identification; ReadDTC/ClearDTC and the full DTC list with
E3 status bits, MIL and pending-list eligibility; I/O-control and routine tables; OBD Modes 01/02/03/04/06/07/09.

**Partial (med):** units of some internal cells (marked "no unit"); the physical output behind each I/O-control LID
and routine; the meaning of flag-word bytes FD68-FD93 inside the status LIDs.

**Immobilizer / security access:** purpose/inputs/outputs only. No seed/key algorithm, stored code or bypass.

**E3 vs E2 for a logger (high):** same SIDs, sessions, LIDs, lengths and byte order; only the RAM addresses moved
(the logger reads by LID, so it needs no change), plus LID 0xAA has a 13th byte. OBD gained Mode 07, Mode 06 TIDs
0x81-0x84 and PIDs 0x30/0x31.

---

## 1. Transport: how a K-line request reaches the application (high)

The application uses the **boot block's ASC0 K-line driver** (`subsys/diag_comm_boot.md` §2); it has no UART code of
its own.

| Item | E3 |
| --- | --- |
| Physical | ASC0, 10417 Bd (S0BG = 0x2F at 16 MHz), one K-line, half-duplex (ECU echo discarded by rx state 2) |
| ISRs | `asc0_rx_isr` 0x3406 / `asc0_tx_isr` 0x35AA (boot), tables 0x3BA / 0x3C8 |
| Link | `kline_init_sm` 0x1E0C, called by task 11 `os_task11_kline` 0x11BD72 (boot export 0x212) and every 4 ms through `kline_init_tick` (export 0x216, from 0x11BD84) |
| Init | **5-baud only**, address **0x7A** (enhanced, sets `kline_proto_flags` 0xFDFE.0), 0xFA (.1) or **0x33** (OBD, .2). ECU: 0x55, KB1 0xD0 (0xE9 for 0x33), KB2 0x8F; tester ~KB2 = 0x70; ECU ~address (0x85 / 0xCC). Fast init is not accepted. |
| Request frame | `fmt tgt F1 data… cs`: fmt = 0x80 + len (len 1..63 in bits 0-5, no length byte); tgt 0x7A (physical; 0xFF broadcast with FDFE.1); OBD: fmt 0xC0 + len, tgt 0x33; cs = byte sum |
| Response frame | `80+len F1 src data… cs`, src = 0x7A, or 0xFC6A in OBD mode (`obd_resp_msgid`, set to 0x7A by the OBD dispatcher) |
| Buffer | request and response in place at **0xFC1D** (SID / response SID), 0xFC1E (sub-function / LID / PID), 0xFC1F.. data; length 0xFC5C |
| Timing | session time-out 5.12 s (0xFC63 × 64 × 4 ms) restarted by every frame → send TesterPresent < 5 s apart; inter-byte gap > 200 ms (> 30 ms for 0x33) restarts the header; response starts ≈ 8 ms (0x7A) / 32 ms (0x33) after the request (fc64 = 2 / 8 ticks of 4 ms, med) |

Dispatch: with the application running, the boot dispatcher 0x4B8 still handles its own entries without flag b2:
SID 0x21 LIDs 0x80 and 0xF0-0xFF, SID 0x27, SID 0x31 routines 0x81/0x82, SID 0x34 and SID 0x35 (boot-only entries,
e.g. `21 9A`, give NRC 0x11). Its catch-all entries, SIDs 0x3D/0x3E/0x82 (flag b2) and SIDs not in the boot table go
to the application KWP dispatcher **0x121F6E** (call-back 0x110476). Note: `21 80` is answered by the boot handler 0x816, which calls the application fill 0x122090 (same
24 bytes as §4). Address-0x33 frames go to `obd_service_dispatch` **0x123860** (call-back 0x110422). (high)

### 1.1 Comm call-back table 0x110472 (high)

| idx | Address | E3 target | Role |
| --- | --- | --- | --- |
| 0 | 0x110472 | 0x121F18 | session start: `kwp_session_mask` 0xE6BE = 1, clear FD06.6 |
| 1 | 0x110476 | 0x121F6E | **`kwp_service_dispatch`** |
| 2 | 0x11047A | 0x121FB6 | session end: clear FD06.7, FDC8.0-3 (routine A0 outputs), 0x132B66 |
| 3 | 0x11047E | 0x12208E | `rets` |
| 4 | 0x110482 | 0x122090 | LID 0x80 24-byte ident fill (pool 0x1116C2) |
| 5 | 0x110486 | 0x118650 | `hw_outputs_safe_state` before hand-over to the boot loader |
| 6 | 0x11048A | 0x121FF8 | K-line hook: application has more to send |
| 7-9 | 0x11048E.. | 0x12FFF6 | `rets` |
| 10, 11 | 0x11049A / 0x11049E | 0x11FDCC / 0x11FDD6 | permission gates (immobilizer checks) |
| 12-15 | 0x1104A2-0x1104AE | 0x11FDEE / 0x11FE1E / 0x11FE36 / 0x11FE0A | permission gates for seed / routine 0x82 (three immobilizer checks; 0x11FE0A = (FD1A.13 or FD1A.14) and FD68.7) |
| 16, 17 | 0x1104B2.. | 0x12FFF8 | return-0 stub |

---

## 2. Two service dispatchers (high)

| Dispatcher | Address | Table | Entries | Addressing |
| --- | --- | --- | --- | --- |
| KWP2000 enhanced `kwp_service_dispatch` | 0x121F6E (`kwp_find_service` 0x12214A) | **0x111ADC** | 12 × {SID, access, far handler} | physical, target 0x7A |
| OBD-II `obd_service_dispatch` | 0x123860 | **0x111D74** | 9 × {SID, min length, far handler} | functional, target 0x33 |

Both: look up the SID, check length, far-call the handler (`os_far_call`), negative response `kwp_neg_resp`
0x1220A0 = `7F <SID> <NRC>`. OBD responses end in `kwp_send_response` 0x124640 (status 0 → SID + 0x40, 1 → NRC
0x22, 2 → 0x12, 3 → 0x78). OBD request length must be 1..7. (high)

---

## 3. KWP2000 service table 0x111ADC (high)

| SID | Service | Pos | Access | Handler (E3) | Request → response |
| --- | --- | --- | --- | --- | --- |
| 0x10 | StartDiagnosticSession | 0x50 | 0x0F | `kwp_svc_session_control` 0x122324 | `10 ss` → `50 ss` |
| 0x11 | ECUReset | 0x51 | 0x0F | `kwp_svc_ecu_reset` 0x122D3A | `11 mm` (mm ≥ 0x80: 0xFF → 0x138C28, 0x80 → 0x138C64, 0x82 → 0x138C52, 0x83 → 0x138C8E) → `51 00` |
| 0x14 | ClearDiagnosticInformation | 0x54 | 0x8F | `kwp_svc_clear_diag` 0x122CAE | `14 gg 00`, gg = 0xFF (→ `nvm_clear_group_misc` 0x138C16) or 0x00 (→ `dtc_clear_and_rebuild` 0x138CBE(0)) → `54` |
| 0x21 | ReadDataByLocalIdentifier | 0x61 | 0x0F | `kwp_svc_read_data_by_lid` 0x12239C | `21 LID` → `61 LID data` (§4) |
| 0x2C | DynamicallyDefineLocalIdentifier | 0x6C | 0x0F | `kwp_svc_ddli` 0x1226AE | §5 |
| 0x30 | InputOutputControlByLocalIdentifier | 0x70 | 0x4F | `kwp_svc_io_control` 0x122FD6 | §8 |
| 0x31 | StartRoutineByLocalIdentifier | 0x71 | 0x0F | `kwp_svc_start_routine` 0x122E0C | §8 |
| 0x32 | StopRoutineByLocalIdentifier | 0x72 | 0x0F | `kwp_svc_stop_routine` 0x122F1C | §8 |
| 0x3B | WriteDataByLocalIdentifier | 0x7B | 0x0F | `kwp_svc_write_data_by_lid` 0x122B0C | §5 |
| 0x3D | WriteMemoryByAddress | 0x7D | 0x4C | `kwp_svc_write_mem_by_addr` 0x122A2A | §5 |
| 0x3E | TesterPresent | 0x7E | 0x8F | `kwp_svc_tester_present` 0x1220E2 | `3E` → `7E` |
| 0x82 | StopCommunication | 0xC2 | 0x8F | `kwp_svc_stop_comm` 0x1220BE | `82` → `C2` (FD06.6, link closed after the response) |

No SecurityAccess (0x27 exists only in the boot loader and hands the ECU over to it), no ReadMemoryByAddress (0x23),
no ReadDTC (0x17/0x18). Access byte: low nibble = session mask; bit 6 (0x40) = allowed only while the immobilizer
has **not** authorised the engine, bit 5 = refused only while authorised and running FD68.7 (gate
`kwp_immo_access_check` 0x11FD8E), bit 7 =
allowed in the boot loop. NRCs: 0x11 not supported, 0x12 sub-function / length / range, 0x21 busy, 0x22
conditions not correct.

### 3.1 Sessions (high)

Session codes table 0x111AD8 = {0xC0, 0xB0, 0xA0, 0x80}; `kwp_svc_session_control` sets `kwp_session_mask` 0xE6BE =
1 << index: 0xC0 → 0x01, 0xB0 → 0x02, 0xA0 → 0x04, **0x80 → 0x08**. A service or record is allowed when
`(0xE6BE & access) == 0xE6BE` (`kwp_session_permitted` 0x12217A). So access 0x0F records are readable in every
session and access 0x08 records only in session 0x80. `10 80` is refused (NRC 0x11) unless the link was opened with
address 0x7A (FDFE.0). Setting the mask is the only effect of SID 0x10. The session-start call-back sets 0xE6BE = 1
(session 0xC0) when the link opens, so `21 LID` with access 0x0F works without SID 0x10. (high)

---

## 4. ReadDataByLocalIdentifier (SID 0x21) — the data-logging map (high)

`21 LID` → `61 LID <data>`. `kwp_rdbli_find` 0x1221C2: the LID must be in one of the ranges at 0x111D00
{0x80, 0x82, 0x90-0x9F, 0xA0-0xCF, 0xE0-0xE1, 0x81}, then its record is found in the 32-entry table **0x111B24**
(6 B each: {LID u8, access u8, len u16, pool pointer u16}), session and immobilizer access are checked. Status
1 → NRC 0x12, 2 (LID not in table) → NRC 0x11, 3 (session) / 4 (immobilizer) → NRC 0x22.

The pool pointer (DPP1, 0x4000-0x7FFF → 0x110000 + (p & 0x3FFF)) points at `len` 16-bit source addresses;
`kwp_rdli_emit_block` 0x1222DA appends **one byte from each**: 0x0000-0x3FFF = calibration byte,
0x4000-0x7FFF = program-flash byte, 0xC000-0xFFFF = RAM byte. Pad entries point at 0x56C0 (0x1116C0 = 0x00).
Before copying, `kwp_build_status_block` 0x12362A refreshes the LID 0x82 block and 0xE0B3 is rebuilt.

**Byte order:** a word variable at address W appears as `W+1, W` = **high byte first** (big-endian on the wire).
In the tables below `E475:E474` means one big-endian word. A lone odd address (e.g. `E409`) is the high byte of the
word at the even address below it.

### 4.1 Units of the main live cells (E3 addresses)

| Cell | Name | Unit / formula | Conf | Evidence |
| --- | --- | --- | --- | --- |
| E475:E474 | `crank_rpm_filt` | rpm = raw (filtered engine speed) | high | writer `crank_rpm_filt` 0x13253C; E2 §8 |
| E29D | `sens_map_raw` | kPa = round(raw·92/256) + 10 (the ECU's own PID 0x0B conversion) | high (formula) | `diag_pid_load_conv` 0x1246D0 |
| E29E | `sens_tps_raw4` | % = raw·100/255 (ADC/4) | high | PID 0x11 = raw |
| E189 / E188 | `lam_o2_up` / `lam_o2_down` | V = raw × 0.00977 (raw·125/64 × 5 mV) | high | `diag_pid_o2_conv` 0x124764 |
| E254 / E255 | `sens_coolant_raw_conv` / `sens_iat_conv` | °C = 0.625·raw − 40 | high | `diag_pid_temp_conv` 0x124686 |
| E2AE | `batt_volt_norm` | V = 8 + raw/32 (high byte of 4·(V·2048 − 0x4000)) | med-high | `adc_battery_filter` 0x13C272 |
| E2AF | `vss_speed` | km/h = raw | high | PID 0x0D |
| E565:E564 | `inj_pw_common` | injector open time = raw × 4 µs (0 = cut) | high | E2 §8, same code |
| E114 | `ign_adv_cyl` [cyl 0] | °BTDC = 0.375·raw − 23 | high step / med offset | same scale as PID 0x0E source E119 |
| E409 | high byte of `lam_factor_mean` E408 | λ correction = raw/128 (0x80 = 1.0) | med | `lam_state_machine` 0x130026 |
| E7E0 / E7E1 | `lam_adapt_add_nv` / `lam_adapt_mul_nv` | 0x80 = neutral | med | |
| E3DD:E3DC | `idle_target_rpm` | rpm = raw | high | `idle_target_rpm` 0x12DF74 |
| E76B | `sens_tps_closed_learn` | TPS raw/4 units (as E29E) | med | `sens_tps_process` 0x13BCA6 |
| E7F8 | `load_baro_inv` | 255 − baro in MAP units → baro kPa = round((255 − raw)·92/256) + 10 | med | |
| E2FE | `ac_pressure_half` | E2FC/2; V_pin ≈ 0.180 + 0.0263·raw; bar scale not in code | med/low | `ac_pressure_read` 0x11EE2C |
| E076 | `ac_torque` | compressor torque/load estimate 15..255, no unit | med | `ac_torque_estimate` 0x11ECC2 |
| E68F:E68E | `obd_mil_distance` | km with MIL on (PID 0x21) | high | `dtc_mil_distance_counter` 0x135008 |

Cells without a confirmed unit are named in the tables; log them against known conditions to scale them.

### 4.2 The LID map (every record, response-byte order, E3 sources)

Access 0x0F = any session; 0x08 = session 0x80 only; 0x4C = session + immobilizer gate.

**LID 0x81** (access 0x0F, len inline) — 19 bytes from 0x110110 if the marker 0x110123 = 0x5C (it is), else NRC 0x22:
`58 37 4C 4C 53 52 41 42 48 38 48 31 33 37 32 38 35 CB 1C` = VIN **"X7LLSRABH8H137285"** + 0xCB 0x1C. (high)

**LID 0xE0** (0x4C) / **0xE1** (0x0F) — dynamically defined (§5).

**LID 0x80** (0x0F, 24 B) — cal 0x22A2-0x22B7 + 2 pad: `82 00 91 53 12 15 30 30 31 82 00 59 83 93 00 E0 43 00 83 02
22 FF 00 00` (BCD part numbers 8200915312 and 8200598393 visible, med). The boot path `21 80` returns the same
24 bytes and then overwrites 5 bytes from programming record 0 (0x3D7D-0x3D81) (high).

**LID 0x82** (0x0F, 19 B) — cal 0x2A61 (0x00), cal 0x2A60 (0x17), then the 17-byte status block 0xE09F-0xE0AF built
by `kwp_build_status_block` 0x12362A (per byte: bit 7 debounce state, bit 6 confirmed flag, bits 5-0 fault counter
from 0xE634-0xE63C) (med structure, low per-byte meaning).

**LID 0xA0** (0x0F, 7 B) — flag bytes: `FD8D FDDB FD8C FDDA FD8F FDDD FD6C` (FD8C/FD8E/FD90/FD92 flag words; FDDA-FDE1
= second fault-system status words 0xFDDA..; FD6C = `diag_lamp_status` low byte).

**LID 0xA1** (0x0F, 20 B) — flag bytes: `FD78 FD79 FD7A FD8E FDDC FD7D FD7E FD7F FD91 FDDF FD82 FD83 FD84 FD90 FDDE FD87
FD88 FD89 FD93 FDE1`.

**LID 0xA2** (0x0F, 18 B) — main live block:

| # | Src | Content | # | Src | Content |
| --- | --- | --- | --- | --- | --- |
| 1 | FD68 | `eng_throttle_flags` lo (.5 closed, .6 full, .7 running) | 10 | E29D | MAP (kPa formula) |
| 2 | FD69 | same word hi | 11 | E29E | TPS (%) |
| 3 | FD6A | flag byte (.7 = closed-loop/fuel-system state used by PID 0x03) | 12 | E189 | O2 upstream (V) |
| 4 | FD6B | flag byte | 13 | E188 | O2 downstream (V) |
| 5 | FD76 | `status_fd7a` lo | 14 | E254 | coolant (°C) |
| 6 | FD8D | flag byte | 15 | E255 | IAT (°C) |
| 7 | FDDB | fault status hi | 16 | E2AE | battery (V = 8 + x/32) |
| 8 | E475 | rpm hi | 17 | E3DF | knock signal average hi (`knk_signal_avg` E3DE), no unit |
| 9 | E474 | rpm lo | 18 | E105 | `extmod_duty2` (serial-module duty), no unit |

**LID 0xA3** (0x0F, 14 B): `FD68 FD69 FD6A FD6B FD76 FD8C FDDA FD8F FDDD` (flags), `E475 E474` rpm, `E2AF` speed km/h,
`E076` A/C torque estimate, `E2FE` A/C pressure/2.

**LID 0xA4** (0x0F, 16 B): `FD6D FD6E FD6F FD6A FD6B FD78 FD79 FD7A FD8E FDDC` (flags), `E475 E474` rpm, `E409` λ-mean
factor hi, `E565 E564` injector pulse (4 µs), `E114` advance cyl 0.

**LID 0xA5** (0x0F, 13 B): `FD6D FD6E FD6F FD6A FD6B FD7D FD7E FD7F FD91 FDDF` (flags), `E475 E474` rpm, `E409`.

**LID 0xA6** (0x0F, 17 B): `FD6D FD6E FD6F FD6A FD6B FD82 FD83 FD84 FD90 FDDE` (flags), `E475 E474`, `E409`,
`E0DE` transient advance offset (`ign_transient_offset_out`, signed, med), `E34D` purge flow hi (`lam_purge_flow`
E34C, no unit), `E189` O2 up, `E188` O2 down.

**LID 0xA7** (0x0F, 17 B): `FD6D FD6E FD6F FD6A FD6B FD87 FD88 FD89 FD93 FDE1` (flags), `E475 E474`, `E409`, `E3BD`
stepper command hi (`idle_step_cmd` E3BC), `E3DD E3DC` idle target rpm, `E25B` thermal warning level 0..3.

**LID 0xA8** (0x0F, 8 B): `FD6A FD6B FD68 FD69 FD6D FD6E FD6F FD74` (flags).

**LID 0xA9** (0x0F, 24 B) — wide live block: `E475 E474` rpm, `E2AE` battery, `E29D` MAP, `E29E` TPS, `E254` coolant,
`E255` IAT, `E189` O2 up, `E188` O2 down, `E2AF` speed, `E76B` TPS closed-throttle learn, `E7F8` 255 − baro, `E3DF`
knock signal avg hi, `E144` max adaptive knock retard (`knk_retard_adapt_max`, no unit), then five NV crank
acceleration adaptives as words `E7C5:E7C4 E7C7:E7C6 E7C9:E7C8 E7CB:E7CA E7CD:E7CC` (`crank_accel_adapt_a..e`).

**LID 0xAA** (0x0F, **13 B**, E2 12): `E475 E474` rpm, `E409` λ-mean factor hi, `E7E0` additive trim, `E7E1`
multiplicative trim, `E565 E564` injector pulse, `E114` advance, `E0DE` transient advance offset, `E34D` purge flow
hi, `E39F E39E` filtered instantaneous fuel rate (`inst_fuel_rate_filt`, no unit), **`F78E` (new)** = high byte of
the global knock-adaptation factor E686 (`knk_oct_adapt_publish` 0x12F7A4), 0xFF when FD8C.9 is set; the feature is
inactive in this calibration (cal 0x0137 = 0x00) (high code, med meaning).

**LID 0xAB** (0x0F, 10 B): `E475 E474` rpm, `E3DD E3DC` idle target rpm, `E3C1` idle-air integrator hi (E3C0),
`E7CF` learned idle air offset hi (`idle_adapt` E7CE), `E3BD` stepper command hi, `E6F9` idle-up adaptation counter,
`E6F7` / `E6F8` stepper step counters A / B.

**LID 0xAC** (0x0F, 4 B): `FD7B FD80 FD85 FD8A` (flags).

**LID 0xAD** (0x0F, 22 B) — emissions-monitor block: `FD70` (`diag_monitor_enable_flags` lo: .0 fuel system, .1
misfire, .4 monitor A, .5 catalyst, .6 monitor E, .7 O2 sensor), `FD71 FD72 FD73 FD75` (flags), `FD9F` (live DTC word
3 hi = faults 30-36), `FDF1 FDF3` (stored / MIL-request word 3 hi), `E4EF E4EE` misfire-monitor working word
(`diag_mon_d_run`), `E209` misfire count cyl 4 hi (E208), `E1F3` monitor-C mean O2 switch period (8 ms ticks / 2),
`E1F0 E1F1 E1F2` monitor-C test value / min / max (−0x80 bias), `E4A9` catalyst-monitor integrator hi (E4A8),
`E1AA` catalyst pass/fail threshold, `E1F5` monitor-C counter, `E451` / `E453` upstream / downstream heater
resistance hi (E450 / E452), `E68F E68E` km with MIL on.

**LID 0xAE** (0x0F, 12 B) — options and monitor results: cal 0x013B (= 0xC6, O2-heater / option bits), `E0B9`
`E0BA` option status bytes, cal 0x0140 (= 0xA2, monitor enable mask), cal 0x013C (= 0x00), cal 0x013E (= 0x10,
VSS option bits), `E762` / `E763` Mode 06 TID 0x81 value / limit (O2 monitor period), `E68D` monitor-C load at end
hi (E68C), `E68B` catalyst result word hi (E68A), `E689` catalyst integrator result hi (E688), `E70F` catalyst result
byte.

**LID 0xAF** (0x0F, 21 B) — DTC status dump, per status word {live, stored, MIL-request}:
`FD99 FDE5 FDE7 FD98 FDE4 FDE6` (word 0 hi then lo), `FD9B FDE9 FDEB FD9A FDE8 FDEA` (word 1), `FD9D FDED FDEF FD9C
FDEC FDEE` (word 2), `FD9E FDF0 FDF2` (word 3 low bytes only; the high byte with faults 30-36 is in LID 0xAD).
Bit positions per fault: §6.4.

**LID 0xBD** (0x0F, 24 B): 8 × pad, `E0B3` packed status byte (immobilizer/engine state, purpose only), pad,
`E63B` `E63C` CAN node-lost bits, `E63D` (written by `extmod_reset_variant` 0x12A406), `E6F5` shutdown marker,
`E6F4` serial-module present state, 9 × pad.

**LID 0xC6** (0x0F, 10 B) — NV cam-phase test counters (words): `E671:E670` phase-in-doubt starts, `E675:E674`,
`E673:E672` part-load results after event, `E677:E676`, `E679:E678` idle results after event.

**LID 0xC7** (0x0F, 18 B) — NV cam-phase counters (words): `E779:E778` `E77B:E77A` P8.1 agreement A/B, `E665:E664`
part-load OK, `E669:E668` part-load wrong, `E66D:E66C` part-load inconclusive, `E341:E340` phase sum (signed),
`E667:E666` idle OK, `E66B:E66A` idle wrong, `E66F:E66E` idle inconclusive.

**LID 0x90** (0x08, 24 B) — Renault freeze frame: `E6B7` fault id, `E6B8` throttle, `E6B9` MAP, `E6BA` coolant,
`E6BB` battery hi, `E6BC` speed, `E6BD` IAT, `E64F E64E E64D E64C` run-time minutes at capture (u32 big-endian),
`FD77` flags, 12 × pad.

**LID 0x91** (0x08, 24 B) — counters: `E647 E646 E645 E644` engine run-time minutes (u32), `E64B E64A E649 E648`
power-on count (u32), `E685 E684 E683 E682` NV-restored u32, `E7C3 E7C2` boot-mode power-on count, `E631` trap-0x64
resets, `E6F6` stepper total steps (low byte), `E630` unexpected/watchdog resets, `E62E` trap-0x65 resets, `E62F`
trap-0x66 resets, `E6FA` knock-sensor diagnostic counter, `E6C2` reset-cause counter, `E6B6` immobilizer NV byte
(written by the immobilizer code, `re/e2/subsys/immo_full.md`), `E6C0` reset counter C, pad.

**LID 0x92** (0x08, 24 B) — flag/status words: `FDDB FDDA FDDD FDDC FDDF FDDE FDE1 FD8D FD8C FD8F FD8E FD91 FD90 FD93
FDE2 FD94 FDE0 FD92`, 6 × pad.

**LID 0x93** (0x08, 24 B): `FDB9 FDB8` debounced P2 inputs (`io_p2_debounced`, mask 0x3A8), 22 × pad.

**LID 0x94** (0x08, 24 B) — raw timing: `F8CF:F8CE` VSS input period (4 µs; km/h ≈ 169984 / period, med),
`F8CB:F8CA` frequency-input period, `F8B5:F8B4` CC7 high time (4 µs), `F9F5 F9F4 F9F3 F9F2` 180° period (u32,
4 µs), `FDCD:FDCC` `sync_status`, `F9FF:F9FE` cam (P8.1) edge angle (degrees), 10 × pad.

**LID 0x95** (0x08, 24 B) — raw ADC words (10-bit, 5 V / 1023 ≈ 4.89 mV per count), channel 15 down to 4
(E3: ch n at 0xF9B4 − 2n): `F997:F996` ch15, `F999:F998` ch14, `F99B:F99A` ch13 ignition key, `F99D:F99C` ch12,
`F99F:F99E` ch11 IAT, `F9A1:F9A0` ch10 A/C pressure, `F9A3:F9A2` ch9 MAP, `F9A5:F9A4` ch8 battery (28.2 mV/count at
the pin), `F9A7:F9A6` ch7 O2 upstream, `F9A9:F9A8` ch6 coolant, `F9AB:F9AA` ch5 O2 downstream, `F9AD:F9AC` ch4 TPS.

**LID 0x96** (0x08, 24 B): `F9AF:F9AE` ch3 coil feedback, `F9B1:F9B0` ch2 (knock slot), `F9B3:F9B2` ch1 O2-heater-2
feedback, `F9B5:F9B4` ch0 O2-heater-1 feedback, `E5C9:E5C8` coolant-processing word (written by
`sens_coolant_process` 0x1397D2, no unit), 14 × pad.

**LID 0x97** (0x08, 24 B) — output-stage diagnostics: `F8F7:F8F6 F8F9:F8F8 F8FB:F8FA` SPI output-driver fault
debounce words (`out_diag_fault_debounce` 0x1188F6), the first two repeated (`F8F7:F8F6 F8F9:F8F8`), `F88B:F88A`
idle-stepper ISR word (0x116952), `F943:F942` `F941:F940` coil-B ADC diagnostic words (`isr_ign_coil_adc_diag`
0x115ABE), 8 × pad.

> Logger choice: `21 A2`, `21 A3`, `21 A9`, `21 AA` give rpm, MAP, TPS, both O2, coolant, IAT, battery, speed,
> injector pulse, advance and trims with access 0x0F. Raw ADC (`21 95`/`21 96`) needs `10 80` first.

### 4.3 Access / immobilizer gating (function level)

`kwp_session_permitted` 0x12217A checks the session bit; `kwp_immo_access_check` 0x11FD8E / `diag_immo_status_bits`
0x11FD54 / `immo_is_authorized` 0x11FED4 gate access-0x40/0x20 records. Every live-data LID
has access 0x0F or 0x08: **no security access is needed for logging**. (high)

---

## 5. Dynamic identifiers, memory and write services (high)

- **DDLI (0x2C)** `kwp_svc_ddli` 0x1226AE: sub-function 0xE0 defines one item of identifier 0xE0 from a record LID
  (stored at 0xE654.., mask 0xE6BF); sub-function 0xE1 defines up to 12 memory items {address, length} (0xE308..,
  mask 0xE338, count 0xE0B1), each checked by `kwp_check_mem_access` 0x11FD06 against the RAM or flash windows;
  first data byte 4 clears the 0xE1 definition. Read back with `21 E0` / `21 E1` (0xE1 may be multi-frame, FD14.1).
  Response `6C`.
- **Memory windows** (`diag_mem_range_check` 0x11FE40), real values in E2 and E3:

  | Table | Windows {start, length} |
  | --- | --- |
  | RAM 0x111D0C (9) | 0xE000+0x5D0, 0xE62E+0x150, 0xE780+0x14, 0xE7AC+0x14, 0xE7C0+0x40, 0xEF00+0x100, 0xF686+0x4F4, 0xFD10+0xE8, 0xFDFA+4 |
  | Flash 0x111D54 (4) | 0x108000+0x0E, 0x10805E+**0x3F22** (E2 0x2DA2), 0x110000+0x0E, 0x1104F0+0x2FB10 |

  So any RAM in the windows can be read through DDLI 0xE1 + RDLI 0xE1, and calibration 0x10805E-0x10BF7F and
  program 0x1104F0-0x13FFFF through the flash windows. (high)
- **WriteMemoryByAddress (0x3D)** `kwp_svc_write_mem_by_addr` 0x122A2A: `3D a? a? a? n data…`, n 1-6, RAM windows only,
  access 0x4C (session + immobilizer gate). Response `7D`.
- **WriteDataByLocalIdentifier (0x3B)** `kwp_svc_write_data_by_lid` 0x122B0C: LID 0x81 + 19 bytes → `diag_prog_id_buf`
  0xF77A, marker 0xF78D = 0x5C, FD12.14; `diag_flash_prog_id` 0x122104 programs the 20 bytes to 0x110110 at
  power-down (`pwr_state_machine` 0x1287DE). Other LIDs: table 0x111BE4 (0xD1 → 0x12E2CC). Response `7B`.

---

## 6. ReadDTC / ClearDTC and the full DTC list

### 6.1 Services (high)

- KWP `14 FF 00` / `14 00 00` (§3). No KWP ReadDTC SID: stored codes are read with OBD Mode 03, pending codes with
  Mode 07, raw status with RDLI LIDs 0xAF / 0xAD / 0x92.
- OBD Mode 03 `diag_mode03_read_dtc` 0x123F08 → `dtc_read_stored_list` 0x134E4A: `43` + 3 codes per frame,
  multi-frame through the pager (state 1).
- OBD Mode 04 `diag_mode04_clear_dtc` 0x123F4E: refused (NRC 0x22) when `diag_immo_status_bits` & 3; else
  `dtc_clear_and_rebuild` 0x138CBE(0) and **(E3)** `obd_mode04_mil_off` 0x1247CE (clears FD6C.10, FD5A.8, lamp bit
  FDB6.9 unless FD5A.7). Response `44`.
- **OBD Mode 07 (E3)** `obd_mode07_read_pending_dtc` 0x124158 → `dtc_pending_read_list` 0x134F78: `47` + 3 codes per
  frame from 0xE69A (count 0xE742), pager state 3.
- On the wire a DTC is 2 bytes, high byte first (P0105 → `01 05`).

### 6.2 Fault status storage (high)

Fault id 0..0x24. Status-word index table 0x111178, bit-mask table **0x1124D0**, type table 0x1111C2 (0x80 counter,
0x40 memory, 0x21 sample-now). Words: live **0xFD98/0xFD9A/0xFD9C/0xFD9E**, stored 0xFDE4/E8/EC/F0, MIL-request
0xFDE6/EA/EE/F2. Codes from cal **0x2E7A** (`dtc_get_code` 0x1356AA), MIL mask cal **0x2EC4** (4 words, applied to the
MIL-request page by `dtc_update_mil` 0x134D40), debounce configuration cal **0x1843** (3 B per fault: confirm
threshold, default count, counter step).

### 6.3 Pending list, readiness counters (E3, high)

`dtc_pending_add` 0x13573E adds a fault when its live bit is first set, only if debounce byte 0 (cal 0x1843 + 3·id)
≠ 0; up to 10 codes, 3 internal faults per code; `dtc_pending_prune` 0x1357F8 removes an entry at the end of a
cycle when all its faults are absent and their monitors completed. Warm-ups since clear 0xE717 (PID 0x30),
km since clear 0xE694 (PID 0x31) are cleared by `dtc_build_active_list` 0x13486A (clear codes).

### 6.4 Full DTC list (E3, read from the image)

Pending = eligible for the Mode 07 list (debounce byte 0 ≠ 0). MIL = bit set in the cal 0x2EC4 mask.

| id | Code | Status bit | Type | MIL | Pending | Debounce (cal 0x1843) | Monitored signal |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | P0105 | FD98.13 | 0x80 | yes | yes | 03 03 00 | MAP sensor (ch9) |
| 1 | P0120 | FD98.12 | 0x80 | yes | yes | 03 03 01 | throttle position (ch4) |
| 2 | P0115 | FD98.11 | 0x80 | yes | yes | 03 03 01 | coolant temperature (ch6) |
| 3 | P0110 | FD98.10 | 0x80 | yes | yes | 03 03 01 | intake air temperature (ch11) |
| 4 | P0325 | FD98.9 | 0x80 | yes | yes | 02 03 01 | knock sensor |
| 5 | P0500 | FD98.7 | 0x80 | yes | yes | 02 03 56 | vehicle speed |
| 6 | P0335 | FD98.6 | 0x80 | yes | yes | 03 03 10 | crank sensor |
| 7 | P0335 | FD98.5 | 0x80 | yes | yes | 03 03 08 | crank sensor (second condition) |
| 8 | — | FD98.4 | 0x80 | no | no | 00 03 00 | no code |
| 9 | P0600 | FD98.1 | 0x80 | yes | yes | 03 03 01 | serial communication (immobilizer link) |
| 10 | P0130 | FD9A.15 | 0x80 | yes | yes | 03 03 00 | upstream O2 circuit (ch7) |
| 11 | P0136 | FD9A.14 | 0x80 | yes | yes | 03 03 00 | downstream O2 circuit (ch5) |
| 12 | — | FD9A.13 | 0x80 | no | no | 00 03 00 | no code |
| 13-16 | P0201-P0204 | FD9A.7-.4 | 0x80 | yes | yes | 03 03 01 | injector 1-4 circuit |
| 17 / 18 | P0351 / P0352 | FD9A.3 / .2 | 0x80 | yes | yes | 03 03 01 | coil A / coil B primary |
| 19 | P0230 | FD9C.14 | 0x80 | yes | yes | 03 03 01 | fuel-pump relay circuit |
| 20-22 | — | FD9C.13 / .7 / .6 | 0x80 | no | no | 00 03 00 | no code |
| 23 | P0443 | FD9C.5 | 0x80 | yes | yes | 03 03 01 | canister-purge valve circuit |
| 24 | P0135 | FD9C.4 | 0x80 | yes | yes | 03 03 01 | upstream O2 heater |
| 25 | — | FD9C.3 | 0x80 | no | no | 00 03 00 | no code |
| 26 | P0141 | FD9C.2 | 0x80 | yes | yes | 03 03 01 | downstream O2 heater |
| 27 | — | FD9C.1 | 0x80 | no | no | 00 03 00 | no code |
| 28 | — | FD9C.0 | 0x80 | **yes** | no | 00 00 0D | no code, but lights the MIL (also in E2) |
| 29 | P0505 | FD9E.7 | 0x80 | yes | yes | 03 03 FF | idle air control (stepper) |
| 30 | P0130 | FD9E.15 | 0x40 | yes | yes | 03 03 FF | upstream O2 ageing (monitor C 0x136006, Mode 06 TID 0x81) |
| 31 | — | FD9E.14 | 0x40 | no | no | 00 03 FF | monitor E 0x13719C (intrusive enrichment test), disabled |
| 32 | P0420 | FD9E.13 | 0x40 | yes | yes | 03 03 FF | catalyst efficiency (`diag_catmon_task` 0x1337B4, TID 0x82) |
| 33 | — | FD9E.12 | 0x40 | no | no | 00 03 FF | monitor A 0x135994 (lambda shift), disabled |
| 34 | P0301 (P0300-P0304) | FD9E.10 | 0x21 | yes | yes | 03 03 FF | misfire (`diag_mon_d_run` 0x13656A), code chosen by FDD4.7-.10 |
| 35 | P0302 (P0300-P0304) | FD9E.9 | 0x21 | no | yes | 01 03 FF | misfire (second report path, FD74.9) |
| 36 | — | FD9E.8 | 0x21 | no | no | 00 03 FF | fuel-system monitor (`lam_adapt_run` 0x135D16) |

Misfire code variants: `dtc_get_code` selects P0301/P0302/P0303/P0304/P0300 from cal 0x2EBE/0x2EC0/0x2ECC/0x2ECE/
0x2ED0 by FDD4.7-.10. The P-code table is byte-identical to E2; status bits keep their positions (words moved
0xFD9C.. → 0xFD98..). (high for codes, bits, MIL and debounce bytes; med for the monitor names of ids 31/33/36)

**Fault reporters** (`dtc_report_fault` 0x134AFC callers): 0x129E94, 0x129DAA, 0x135994, 0x13719C, 0x13656A,
0x135D16, 0x136E3A, 0x136006, 0x1337B4. A second 60-id fault space (tables 0x111100/0x11113C, engine
0x129DAA/0x129EE4, words 0xFDDA..) feeds the Renault freeze frame (LID 0x90) and adaptive clearing.

---

## 7. Identification

| Item | Source (E3) | Content | Conf |
| --- | --- | --- | --- |
| LID 0x81 / Mode 09 INFOTYPE 02 (VIN) | 0x110110-0x110120 | "X7LLSRABH8H137285" (trailer CB 1C 5C) | high |
| LID 0x80 | cal 0x22A2-0x22B7 | §4.2 | high |
| Mode 09 INFOTYPE 04 (CALID) | cal 0x22B8-0x22BC as ASCII hex "8200846794" + 0x00 pad (frames 1-4), cal 0x22C2-0x22D1 raw "8200915312" + zeros (frames 5-8) | high |
| Mode 09 INFOTYPE 06 (CVN) | 0xFC7E = calibration CRC accumulator of the boot checker (§9) | `49 06 01 00 00 7E 7B` expected when the check has completed (med for the value) |
| Boot LIDs 0x9A-0x9C (boot loop, level 0xFE) | boot 0x3F00.., 0x3F20 "FOIX", 0x3F50 "S120151001AD", 0x3F80 "S110140023A0", 0x3F8C "877141290", 0x3F98 "07110018061734", 0x3FA6 "S120161004Z9", 0x3FDA "S120150040A0", application 0x110040 "10086355AA", calibration 0x10804E "10126208AA" | high |

---

## 8. Input/output control and routines

- **InputOutputControlByLocalIdentifier (0x30)** 0x122FD6: `30 LID ctrl [value]`, length 4, LID ≥ 0x80, ctrl 0x00
  take over / 0x01 return / 0x11 reset to default; map 0x111C58 (42 × 4 B {LID, 0, descriptor pointer}: LIDs
  0x80-0xA8 and 0xB5) → actuator descriptors 0x1121B0-0x11222B; primitives `diag_act_validate_descriptor` 0x132BC4,
  `diag_act_start` 0x132C12, `diag_act_stop_byid` 0x132C84, `diag_act_query` 0x132CA2. Access 0x4F (immobilizer
  gate). Response `70 LID state`. (high structure, med physical output)
- **Routines (0x31 / 0x32)**, table 0x111C14 (10 B each), stop table 0x111C50:

  | RID | Handler | State 0 (start) | State 1 (result) |
  | --- | --- | --- | --- |
  | 0xA0 | 0x1231A2 (stop 0x123254) | set FDC8.0-3 (4-channel actuator test), 1 | 1 if all four set, else 2 |
  | 0xA1 | 0x1232CC | set FD18.8, 1 | 1 while FD18.8 |
  | 0xA2 | 0x1234C8 | set FD12.12, 1 (0x21 busy) | 1 when FD70.3 acknowledges |
  | 0xA3 | 0x12336C | set FD14.0, `nvm_clear_group_a_full` 0x138BDE, 2 | 2 |
  | 0xA4 | 0x12340A | needs cal 0x0060 ≠ 0 (else NRC 0x11); set FD14.7, 1 (0x21 busy) | 1 when FD14.3 |
  | 0xA6 | 0x123576 | set FD12.13, clear 0xF730 high nibble, 1 (0x21 busy) | 1 while FD12.13 |

  `31 RID [state]` → `71 RID result` (1 running/OK, 2 not complete, 0x21 busy). These drive actuators or clear
  adaptations: not for a logger. (high dispatch, med meaning)

---

## 9. OBD-II / EOBD (ISO 14230-4) — table 0x111D74 (high)

| SID | Mode | Req len | Resp | Handler (E3) |
| --- | --- | --- | --- | --- |
| 0x01 | current data | 2 | 0x41 | `obd_mode01_read_current_data` 0x123A52 |
| 0x02 | freeze frame | 3 | 0x42 | `obd_mode02_read_freeze_frame` 0x123D8E |
| 0x03 | stored DTCs | 1 | 0x43 | `diag_mode03_read_dtc` 0x123F08 |
| 0x04 | clear DTCs | 1 | 0x44 | `diag_mode04_clear_dtc` 0x123F4E |
| 0x06 | test results | 2 | 0x46 | `diag_mode06_test_results` 0x123F7E |
| **0x07** | **pending DTCs** | 1 | 0x47 | **`obd_mode07_read_pending_dtc` 0x124158** |
| 0x09 | vehicle information | 2 | 0x49 | `diag_mode09_vehicle_info` 0x12419E |
| 0x3E / 0x82 | tester present / stop | 1 | 0x7E / 0xC2 | 0x1220E2 / 0x1220BE |

Multi-frame: a frame with more to follow sets FD06.7 and the pager state 0xE0B6; the link layer re-enters
`obd_resp_continue` 0x123922 (table 0x111562): 1 Mode 03, 2 Mode 06 TID 0x84 frame 2, **3 Mode 07**, 4-8 VIN,
9-0x10 CALID, **0x11 INFOTYPE 06 re-issue**.

### 9.1 Mode 01 PIDs (`41 PID data`)

| PID | Bytes | Source (E3) → encoding |
| --- | --- | --- |
| 00 | 4 | cal 0x00D6 = 9E 3E B8 10 (PIDs 01, 03-07, 0B-0F, 11, 13-15, 1C, 20) |
| 01 | 4 | A = `dtc_count_stored` 0x134D7E \| 0x80 if MIL FD6C.10; B = cal 0x00DE & 7 (0x05: misfire + components supported) + incomplete bits 0x10/0x20/0x40 from FDD4.11 / FDD4.5 / FDD4.0; C = cal 0x00DF = 0x21 (catalyst, O2 sensor supported); D = 0xE0B8: bit 0 catalyst incomplete (FDD2.14), bit 5 O2 sensor incomplete (FDD4.6) (polarity med) |
| 03 | 2 | fuel system: bit 0 = !FD6A.7 (open loop), bit 1 = FD6A.7 (closed loop); byte 2 = 0 |
| 04 | 1 | `obd_calc_pid04_load` 0x1239BE → 0xE0B4, % = raw·100/255 |
| 05 | 1 | round(0.625·E254) → °C = A − 40 |
| 06 | 1 | 0xE407 (`lam_factor` hi) → STFT % = (A − 128)·100/128 |
| 07 | 1 | 0xE095 (`lam_adapt_mul`) → LTFT % = (A − 128)·100/128 |
| 0B | 1 | round(E29D·92/256) + 10 kPa |
| 0C | 2 | live rpm 0xE468 × 4 → rpm = (A·256 + B)/4 |
| 0D | 1 | E2AF km/h |
| 0E | 1 | round(0.75·E119) + 0x52 → ° = A/2 − 64 |
| 0F | 1 | round(0.625·E255) → °C = A − 40 |
| 11 | 1 | E29E → % = A·100/255 |
| 13 | 1 | cal 0x00E1 = 0x03 (B1S1 + B1S2) |
| 14 | 2 | O2 B1S1 round(E189·125/64) (A·0.005 V) + STFT 0xE407 |
| 15 | 2 | O2 B1S2 round(E188·125/64) + 0x00 |
| 1C | 1 | cal 0x00E0 = 0x06 (EOBD) |
| 20 | 4 | cal 0x00DA = 80 00 00 00 (PID 21 only) |
| 21 | 2 | E68F:E68E km with MIL on |
| **30** | 1 | **E717 warm-ups since codes cleared (E3, not advertised)** |
| **31** | 2 | **E695:E694 km since codes cleared (E3, not advertised)** |

Unsupported PID → NRC 0x12.

### 9.2 Mode 02 (`42 PID 00 data`)

Frame number must be 0. Support mask cal 0x00E2 = 7E 38 00 00 (PIDs 02-07, 0B-0D). PID 02 = DTC that stored the
frame (0xE693:0xE692); 03 FDD2.15, 04 0xE711, 05 0xE715 (temperature conv.), 06 0xE712, 07 0xE713, 0B 0xE716 (MAP
conv.), 0C 0xE690 × 4, 0D 0xE714. **E3:** PIDs 03-0D give NRC 0x12 when no freeze frame is stored (0xE696 = 0).
Capture: `dtc_freeze_frame_capture_2` 0x13559C at fault confirmation.

### 9.3 Mode 06 (E3, rewritten)

Response `46 TID CID Vhi Vlo Lhi Llo`:

| TID | Response bytes after TID | Meaning |
| --- | --- | --- |
| 00, 20, 40, 60 | FF 00 00 00 01 | support: only "next range" |
| 80 | FF F0 00 00 00 | cal 0x00E6 = 0xF0 → TIDs 81-84 |
| 81 | 00 00 [E762] 00 [E763] | O2 sensor monitor (monitor C): mean switch period, limit |
| 82 | 00 00 [E688 hi] 00 [E70F] | catalyst monitor result, limit |
| 83 | 00 [E6B5] [E6B4] FF FF | misfire count (+1 per misfire segment), no limit |
| 84 | frame 1: 00 [E6AF E6AE] [E6B3 E6B2]; frame 2: 80 [E6AF E6AE] [E6B1 E6B0] | fuel system: mean lambda factor with max (CID 0x00) and min (CID 0x80) limits (cal 0x2F1A / 0x2F18) |
| other | NRC 0x12 | |

(high layout; med monitor meanings, from findings_g)

### 9.4 Mode 09

| INFOTYPE | Response | Note |
| --- | --- | --- |
| 00 | `49 00 01 FC 00 00 00` | cal 0x00E7 mask: INFOTYPE 01-06 (E2 0x30: 03, 04) |
| 01 | `49 01 05` | VIN frame count |
| 02 | 5 frames `49 02 n …` | VIN from 0x110110 |
| 03 | `49 03 08` | CALID frame count |
| 04 | 8 frames | CALID (§7) |
| 05 | `49 05 01` | CVN count (E2 `49 05 01 01`) |
| 06 | `49 06 01 00 00 [E33D] [E33C]` | CVN = 0xFC7E (calibration CRC) when 0xFC78 bit 3 (calibration check done); while it runs: NRC 0x78 and automatic re-issue (pager 0x11); FD18.15 → NRC 0x22 |

### 9.5 OBD transmit option

`obd_iso_tx_enable` cal **0x0139** bit 0 = 0 (E2 cal 0x033C): the OBD request/response copy to the CAN application
queue (`can_app_cmd_dispatch` 0x11AAAE, commands 3-6) stays off. The K-line response itself does not depend on it.
(high)

---

## 10. Wire-format quick reference (for the logger)

Payload bytes only; the ISO 14230 header (`80+len F1 7A`/`C0+len 33 F1`) and checksum are added by the driver.
Multi-byte values big-endian.

```
Init (5 baud)         : tester 0x7A @5 Bd → ECU 55 D0 8F → tester 70 → ECU 85
StartDiagnosticSession : req 10 <sess>        resp 50 <sess>     sess ∈ {80, A0, B0, C0}; 80 = all LIDs
TesterPresent          : req 3E               resp 7E            (< 5 s apart)
StopCommunication      : req 82               resp C2
ReadDataByLocalId      : req 21 <LID>         resp 61 <LID> <data> (§4.2)
   live block          : req 21 A2            resp 61 A2 <18 bytes>
   LID AA              : req 21 AA            resp 61 AA <13 bytes>   (E2: 12)
   raw ADC ch15..4     : req 21 95            resp 61 95 <24 bytes>   (session 80)
ECU id / VIN           : req 21 81            resp 61 81 <19 bytes "X7LLSRABH8H137285" CB 1C>
DDLI memory item       : req 2C E1 …          resp 6C ;  read with 21 E1
WriteDataByLocalId     : req 3B <LID> <data>  resp 7B
WriteMemoryByAddress   : req 3D <addr> <n> <data> resp 7D (RAM windows, immobilizer gate)
InputOutputControl     : req 30 <LID> <ctrl> [val] resp 70 <LID> <state>   ctrl 00 / 01 / 11
Start/StopRoutine      : req 31|32 <RID> [state]   resp 71|72 <RID> <result>  RID A0-A4, A6
ClearDiagnosticInfo    : req 14 FF 00 | 14 00 00   resp 54
Negative response      : 7F <SID> <NRC>       NRC 11 12 21 22 (78 OBD)

OBD-II (5-baud address 0x33):
  Mode 01 : 01 <PID>          → 41 <PID> <data>        (§9.1)
  Mode 02 : 02 <PID> 00       → 42 <PID> 00 <data>
  Mode 03 : 03                → 43 <3 × 2 bytes>        multi-frame
  Mode 04 : 04                → 44
  Mode 06 : 06 <TID>          → 46 <TID> <CID> <V> <L>
  Mode 07 : 07                → 47 <3 × 2 bytes>        multi-frame (E3)
  Mode 09 : 09 <INFOTYPE>     → 49 <INFOTYPE> …
```

---

## 11. Open questions / needs a measurement on the car

1. Does a generic OBD scan tool on K-line (5-baud 0x33) get Mode 01/03/07/09 answers on this car? Expected yes (the
   path does not depend on cal 0x0139); confirm on the bench.
2. Units of the cells marked "no unit" (E3DF, E105, E34D, E39F:E39E, E144, E4EF:E4EE, E5C9:E5C8, flag bytes): log
   LIDs 0xA2/0xA9/0xAA/0xAD against known conditions.
3. Battery formula V = 8 + x/32 for E2AE: compare with a meter (saturates at 16 V).
4. The physical output behind each I/O-control LID and routine (provoke on the bench, not for a logger).
5. Polarity of the Mode 01 PID 01 byte D readiness bits: read `01 01` after clearing codes and after a full drive
   cycle.

---

## E3 vs E2

| What | E3 | E2 | Effect | Conf |
| --- | --- | --- | --- | --- |
| KWP service table, sessions, LID ranges, RDLI records, WDLI, ECUReset, routines, I/O map | 0x111ADC, 0x111AD8, 0x111D00, 0x111B24, 0x111BE4, 0x111BF4, 0x111C14/0x111C50, 0x111C58 | 0x1117F8, 0x1117F4, 0x111A1C, 0x111840, 0x111900, 0x111910, 0x111930/0x11196C, 0x111974 | +0x2E4, same contents | high |
| RDLI source pool | 0x1116C2.. (pad 0x56C0) | 0x1113E0.. (0x53DE) | relocation | high |
| LID 0xAA | 13 bytes, byte 13 = F78E | 12 bytes | new knock-factor byte | high |
| LID RAM sources | e.g. rpm E475:E474, MAP E29D, TPS E29E, O2 E189/E188, coolant/IAT E254/E255, battery E2AE, speed E2AF, PW E565:E564, advance E114, ADC F996-F9B5 | E445:E444, E26F, E270, E15E/E15D, E226/E227, E280, E281, E533:E532, E0FB, F97A-F999 | relocation | high |
| LID cal sources | 0x80: cal 0x22A2; 0x82: cal 0x2A61/0x2A60; 0xAE: cal 0x013B/0x0140/0x013C/0x013E | 0x235C; 0x2543/0x2542; 0x033E/0x0343/0x033F/0x0341 | relocation (values: 0x0140 = 0xA2 vs 0x0343 = 0x00) | high |
| Memory windows | flash window 2 length 0x3F22 | 0x2DA2 | more calibration readable | high |
| OBD table | 0x111D74, 9 entries | 0x111A90, 8 | Mode 07 | high |
| Mode 01 | PIDs 0x30/0x31 added; PID 01 byte D from FDD2.14/FDD4.6 | FD76.12/.14 | Euro 3 | high |
| Mode 02 | NRC 0x12 without freeze frame | always data | | high |
| Mode 04 | MIL off at once | | | high |
| Mode 06 | TIDs 81-84 | TIDs 01, 02 | Euro 3 monitors | high |
| Mode 09 | mask FC000000, INFOTYPE 05 shorter, 06 retry | mask 30000000 | | high |
| OBD cal block | cal 0x00D6-0x00F4, `obd_iso_tx_enable` cal 0x0139 | 0x02D6-0x02F7, 0x033C | relocation | high |
| VIN / CALID | "X7LLSRABH8H137285", CALID cal 0x22B8 "8200846794" | "X7LLSRAHH6H014386", cal 0x2372 | data | high |
| DTC tables | mask 0x1124D0, cal 0x2E7A / 0x2EC4 / 0x1843, words 0xFD98.. | 0x1121E6, 0x2912 / 0x295C / 0x1905, 0xFD9C.. | relocation; MIL mask and debounce byte 0 now active | high |
| Pending list, warm-up / distance counters | 0xE69A/0xE742/0xE743, 0xE717, 0xE694 | — | Euro 3 | high |
| Handlers | b16-b18 addresses (e.g. dispatcher 0x121F6E, OBD 0x123860) | 0x122868, 0x124342 | relocation | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) | Source |
| --- | --- | --- |
| received request bytes land at 0x108000 + (addr & 0x3FFF) | they land in 0xFC1D.. (`asc0_rx_data`) | b02 0x3504 |
| `kline_init_sm` does slow init and fast init | only 5-baud init is accepted | b01 0x1E0C |
| comm call-back entry 0 = `dtc_ff_init`, entry 6 = dynamic RDLI builder, entries 12-15 = OBD condition predicates | entry 0 = session start (0xE6BE = 1), entry 6 = "application has more to send" K-line hook; entries 10-15 = boot permission gates for LIDs 0xF0-0xFF, upload, seed and routine 0x82 | b00 header |
| WriteMemoryByAddress / DDLI 0xE1 locked out: both window tables all 0xFF | the windows hold real values (9 RAM, 4 flash); the services work inside them | b16 header |
| LID 0xA2 cell "E280 (battery) V ≈ x/8" (FIRMWARE §14.2) | the cell is `batt_volt_norm` = high byte of 4·(V·2048 − 0x4000): V = 8 + x/32 | 0x13C272 |
| LID 0x91 byte "E642 immo_key_count_eep" | immobilizer NV byte (`immo_key_count_eep`, see `re/e2/subsys/immo_full.md`) | was skipped under the former quarantine rule |
| LID 0xAF lists FD9C as word 0 low, … and covers all faults | word 3 is dumped low byte only; faults 30-36 (word 3 high byte) are in LID 0xAD byte 6 | §4.2 |
| ids 36 "misfire-group companion", 31/33 "no code" without monitor | 36 = fuel-system monitor, 31 = monitor E, 33 = monitor A (all without P-code) | findings_g b30 |
| Mode 06 mask C0000000 = TIDs 01/02; Mode 09 mask 0x30000000 = INFOTYPE 02 + 04 + 06 | E2 0x30 = INFOTYPE 03 and 04 only | b18 |
| INFOTYPE 06 "performance" / CVN rendered from cal 0x2372 | INFOTYPE 06 = CVN = the calibration CRC accumulator 0xFC7E of the boot checker; cal 0x2372 (E3 0x22B8) is the CALID | b18 0x1245D6 |
| a request to `21 80` is handled by the application | `21 80` is handled by the boot table (0x816), which calls the application fill 0x122090 and overwrites 5 bytes from programming record 0 | b00 0x816 |
| LID 0xA2/0xA9 cells E3AF, E0EC, E12B "unnamed"; E3D9/E31D/E36F/E391/E685 unnamed | E3AF = `knk_signal_avg` hi, E0EC = `extmod_duty2`, E12B = `knk_retard_adapt_max`, E3D9 = `lam_factor_mean` hi, E31D = `lam_purge_flow` hi, E36F:E36E = `inst_fuel_rate_filt`, E391 = idle-air integrator hi, E685 = idle-up adaptation counter (E2 addresses) | writers in the E3 export, mapped by position |
