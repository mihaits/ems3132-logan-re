# q_kwp_app — Application-side diagnostic communication (KWP2000 / ISO 14230 + OBD-II)

**Image:** `firmware/extracted/logan16_S110140011A_E2_full.bin` (EMS3132, C167, 16 MHz, Dacia Logan K7M).
Static analysis only. Addresses are mapped program addresses `0x11xxxx` (file = addr − 0x100000) unless written
as a 16-bit RAM/SFR/cal value. Calibration offset = cal-addr; file = 0x8000 + offset. Confidence tagged per claim.

This document is the **basis for a data logger**, so the request/response byte layouts and the
ReadDataByLocalIdentifier → RAM-variable map are given exactly.

---

## 0. Answer status

**Fully answered (high confidence):**
- How K-line requests reach the application, the shared boot ASC0 driver, the comm-callback vtable 0x110472.
- The two service dispatchers (KWP2000 enhanced + OBD-II legislated), their service tables, and all SIDs.
- The complete ReadDataByLocalIdentifier data-logging map (every LID → the exact ordered list of RAM/cal source bytes).
- ReadECUIdentification strings, the ReadDTC/ClearDTC services and the **full DTC list** (fault id → P-code → status bit).
- InputOutputControl / RoutineControl actuator-test tables.
- OBD-II modes 01/02/03/04/06/09, the PID/INFOTYPE set, and the calibration that enables/disables the ISO path.

**Partial / medium:** per-fault *setter function* linkage (the monitors that call `dtc_report_fault` are
enumerated, but a 1:1 fault-id→monitor map is only partly traced); the exact selection boundary between the
KWP and OBD dispatchers on the wire; a handful of unnamed telemetry RAM cells in the data-logging lists.

**Immobilizer / security-access** code is documented at purpose/in/out level only (per task boundary). No
seed/key algorithm, code or bypass is derived.

---

## 1. Transport: how a K-line request reaches the application

The application re-uses the **boot block's single ASC0 K-line UART driver** (documented in
`subsys/diag_comm_boot.md` §2). Nothing in the application re-implements the UART; it polls/serves the same code.

- **Physical layer:** ASC0, 10417 Bd (S0BG=0x2F at 16 MHz), ISO 9141 / ISO 14230 half-duplex on one K-line.
- **ISRs:** `asc0_rx_isr` (0x3406) / `asc0_tx_isr` (0x35AA) with the rx/tx state tables at boot 0x3BA / 0x3C8.
- **Init / wake-up:** `kline_init_sm` (0x1E0C) does the 5-baud slow init / fast init, recognises the ISO address
  (0x33) / key bytes (0x7A,0xFA,0x33), programs the baud and sets protocol flags `kline_proto_flags` (0xFDFE):
  bit0 = fast-init/KWP2000 vs ISO9141. (HIGH)
- **Application task hook — task bit 11 `os_task11_kline` (0x11BC96):** the scheduler's bit-11 task is a one-line
  far-call through the vector slot at seg2:0x212, which holds **0x1E0C** (`kline_init_sm`). So the running
  application services the K-line by invoking the boot init/receive state machine on its scheduler. (HIGH — asm
  `extp #2; mov r4,0x212; calls os_far_call`.)
- **Receive buffer:** received request bytes land at `0x108000 + (addr & 0x3FFF)` (the shared download/scratch
  window). The parsed **request header** gives the service and length; the service byte and data are presented to
  the dispatcher through the shared response/request cell block beginning at **0xFC1D** (see §4).

### Comm-callback vtable 0x110472 (HIGH)
`FUN_000400` (boot, called from `kline_init_sm`) far-calls **entry 0 of the 16-entry far-pointer table at
0x110472** when `boot_mode_bits` (0xFD06) bit2 is clear. This table is the **application's set of callbacks that the
shared K-line transport invokes by index** — it is how the boot/transport layer hands a request to the application:

| idx | file off | far ptr | function | role |
|----|----|----|----|----|
| 0 | 0x10472 | 0x122812 | `dtc_ff_init` | comm-start / response-slot init |
| 1 | 0x10476 | 0x122868 | **`kwp_service_dispatch`** | **main KWP2000 request router** |
| 2 | 0x1047A | 0x1228B0 | `kwp_session_cleanup` | comm-stop / session teardown |
| 3 | 0x1047E | 0x122988 | `stub_ret` | (bare `rets`) |
| 4 | 0x10482 | 0x12298A | `kwp_read_id_block_53e0` | fixed 24-byte ID block reader |
| 5 | 0x10486 | 0x118624 | `hw_outputs_safe_state` | all outputs off before reprogramming |
| 6 | 0x1048A | 0x1228F2 | `kwp_read_data_by_lid` | dynamic (0xE1) RDLI response builder |
| 7–9 | 0x1048E.. | 0x13DE38 | `stub_ret` | (bare `rets`) |
| 10 | 0x1049A | 0x1241FE | `kwp_immo_access_check_40` | immo gate (level 0x40) |
| 11 | 0x1049E | 0x124208 | `kwp_immo_access_gate` | immo-comm-ready + authorized gate |
| 12 | 0x104A2 | 0x124220 | `obd_cond_engine_run_keyon_noimmo` | OBD condition predicate |
| 13 | 0x104A6 | 0x124250 | `obd_cond_immo_gate_a` | OBD condition predicate |
| 14 | 0x104AA | 0x124268 | `obd_cond_immo_gate_b` | OBD condition predicate |
| 15 | 0x104AE | 0x12423C | `obd_cond_engine_run_keyon` | OBD condition predicate |

### Response / request cell block (shared buffer, HIGH)
All handlers assemble the reply in internal RAM starting at **0xFC1D**:

| addr | name | meaning |
|----|----|----|
| 0xFC1D | `kwp_resp_sid` | response SID (= request SID + 0x40), or 0x7F for a negative response. Also holds the *request* SID while the dispatcher is matching. |
| 0xFC1E | `kwp_req_subfn` | saved request sub-function / PID / LID byte |
| 0xFC1F | `kwp_resp_byte0` | response data byte 0 |
| 0xFC20..0xFC25 | `kwp_resp_byte1..6` | response data bytes 1..6 |
| 0xFC5C | `kwp_resp_ready` | length / pending-state flag (also carries request length on entry) |
| 0xFC6A | `obd_resp_msgid` | OBD message/format id (0x7A idle) |

A separate transport task takes `kwp_resp_sid..` + `kwp_resp_ready` and sends it on the K-line. For the legislated
OBD path a second queue `FUN_11a9d2` (TX descriptors at 0xF7C0/0xF7D8/0xF7DC) exists and is gated by cal
`obd_iso_tx_enable` 0x033C bit0 (**= 0 in this calibration**, §10).

### Timing (from boot driver, MED)
P2/P3 timing constants 0x1E (30 ms), 200 ms, 2000 ms enforced in `asc0_rx_data` (0x3504) against `boot_ms_counter`
(0xFC96) / `kline_rx_timestamp` (0xFCAC); computed response timing stored in `kline_p2_timing` (0xFC64). These are
the boot/shared values; the application does not redefine them.

---

## 2. Two service dispatchers

The firmware carries **two** independent diagnostic service routers sharing the ASC0 driver and the 0xFC1D buffer:

1. **KWP2000 "enhanced" / manufacturer diagnostics** — `kwp_service_dispatch` (0x122868), table **0x1117F8**.
   Reached as vtable[1] (§1). Physical addressing, tester address 0xF1.
2. **OBD-II / legislated (ISO 14230-4 / ISO 9141-2) diagnostics** — `obd_service_dispatch` (0x124342), table
   **0x111A90**. Reached by far pointer from the receive path (functional addressing 0x33). Resets `obd_resp_msgid`
   (0xFC6A=0x7A), clears `boot_mode_bits.7`, `obd_resp_page_state` (0xE0A0), range-checks length ≤7, then matches SID.

Both routers: scan their table for the request SID, verify the request length, far-call the handler via `os_far_call`
(0x13E12E), and emit a negative response (`kwp_neg_resp` 0x12299A) with NRC 0x11 (no match) or 0x12 (length/subfn).
Positive response SID = request SID + 0x40.

---

## 3. KWP2000 service table 0x1117F8 (12 × 6-byte entries) (HIGH)

Entry layout `{ SID(1), access(1), handler_off(word LE), seg=0x12(word) }`:

| SID | Service (ISO 14230) | Pos SID | access | Handler |
|----|----|----|----|----|
| 0x10 | StartDiagnosticSession | 0x50 | 0x0F | `kwp_svc_session_control` 0x122C1E |
| 0x11 | ECUReset | 0x51 | 0x0F | `kwp_svc_ecu_reset` 0x123634 |
| 0x14 | ClearDiagnosticInformation | 0x54 | 0x8F | `kwp_svc_clear_diag` 0x1235A8 |
| 0x21 | ReadDataByLocalIdentifier | 0x61 | 0x0F | `kwp_svc_read_data_by_lid` 0x122C96 |
| 0x2C | DynamicallyDefineLocalId | 0x6C | 0x0F | `kwp_svc_ddli` 0x122FA8 |
| 0x30 | InputOutputControlByLocalId | 0x70 | 0x4F | `kwp_svc_io_control` 0x1238D0 |
| 0x31 | StartRoutineByLocalId | 0x71 | 0x0F | `kwp_svc_start_routine` 0x123706 |
| 0x32 | StopRoutineByLocalId | 0x72 | 0x0F | `kwp_svc_stop_routine` 0x123816 |
| 0x3B | WriteDataByLocalId | 0x7B | 0x0F | `kwp_svc_write_data_by_lid` 0x123406 |
| 0x3D | WriteMemoryByAddress | 0x7D | 0x4C | `kwp_svc_write_mem_by_addr` 0x123324 |
| 0x3E | TesterPresent | 0x7E | 0x8F | `kwp_svc_tester_present` 0x1229DC |
| 0x82 | StopCommunication | 0xC2 | 0x8F | `kwp_svc_stop_comm` 0x1229B8 |

**No SecurityAccess (0x27) in the application table** — security access lives only in the boot loader
(`kwp_security_access` 0xB02). The application gates writes/resets on **immobilizer authorization** instead (§4.2).

Access byte: bit7 = allowed while in programming/boot session (`boot_mode_bits` 0xFD06 bit5); bits6/5 feed the immo
gate `kwp_immo_access_check` (0x1241C0): bit6 (0x40) ⇒ allowed only while the immobilizer has **not** authorised the
engine; bit5 (0x20) ⇒ refused only while authorised and the ignition is on (FD6C.7). The meaning of the
"authorised" flag FDFC.0 is open (FIRMWARE §18 item 16). Refused → NRC 0x22. Detail and the RID
table: FIRMWARE.md §14.1, §14.4. (high)

**NRCs** (`kwp_neg_resp`): 0x11 serviceNotSupported, 0x12 subFunction/requestOutOfRange, 0x21 busyRepeatRequest,
0x22 conditionsNotCorrect, 0x78 responsePending (OBD finalizer only).

### 3.1 Session control (SID 0x10)
Sub-function (session) codes table 0x1117F4 = `{0xC0, 0xB0, 0xA0, 0x80}`. Match sets `kwp_session_mask` (0xE64A)
= `1<<index`; every later service checks `(kwp_session_mask & record_access_mask) == kwp_session_mask`
(`kwp_session_permitted` 0x122A74). Session 0x80 is refused unless `kline_proto_flags`&1 (fast-init/KWP). The four
sessions therefore have request sub-functions **0x80, 0xA0, 0xB0, 0xC0**. Request: `10 <sess>`; response `50 <sess>`.

### 3.2 Communication start/stop, tester present
- **Start:** there is no application StartCommunication SID; the link is opened by the boot 5-baud/fast init, then
  SID 0x10 selects the session.
- **TesterPresent (0x3E):** request `3E`; response `7E`. No sub-parameter checked. (HIGH)
- **StopCommunication (0x82):** request `82`; sets `boot_mode_bits`|=0x40, response `C2`. (MED)

---

## 4. ReadDataByLocalIdentifier (SID 0x21) — the data-logging map (HIGH)

Request: `21 <LID>`. Response: `61 <LID> <data…>`. `kwp_svc_read_data_by_lid` (0x122C96) / case body
`kwp_rdli_case0_read` (0x122D1E):

1. `kwp_rdli_find_record` (0x122ABC): validate LID against the 6 ranges at **0x111A1C** =
   `{80–80, 82–82, 90–9F, A0–CF, E0–E1, 81–81}`, then find its record in the 32-entry table at **0x111840**
   (stride 6), check the per-record session mask and immo access. Returns 0 ok / 1 subfn / 2 not-found /
   3 session / 4 immo → maps to NRC 0x12 / 0x11 / 0x22 / 0x22.
2. Special LIDs: **0x81** = ECU-ID (§7); **0xE0/0xE1** = dynamically-defined (SID 0x2C); default = copy the record's
   scatter list.

### Record format 0x111840 (HIGH)
`{ LID(1), access(1), len(word LE), scatter_ptr(word LE) }`. `len` = number of bytes returned. `scatter_ptr` (a
16-bit DPP1 pointer → program flash 0x110000+(ptr&0x3FFF)) points at an **array of `len` 16-bit source addresses**;
`kwp_copy_scatter_to_resp` (0x122BD4) reads **one byte from each source address** and appends it to the response.
Each source word maps by DPP: `0x0000–0x3FFF` → calibration byte (0x108000+w), `0x4000–0x7FFF` → program-flash byte,
`0xC000–0xFFFF` → **live RAM byte** (the telemetry). Padding entries point at 0x1113DE (a constant 0x00).

### 4.1 The LID map (every record, in response-byte order)

Legend: `Rxx` = known-named RAM var (see `re/e2/names/merged.tsv`); `cal:xxxx` = calibration const; `pad` = 0x00.
Access 0x0F = all sessions; **0x08 = extended/factory block**; 0x4C/0x4F = immo-gated.

**LID 0x81** (len inline) — ECU identification, 19 bytes from 0x110110 (see §7), returned only if marker
0x110123 == 0x5C.
**LID 0xE0 / 0xE1** — dynamically defined by SID 0x2C; layout is tester-defined (see §5).

**LID 0x80** (24 B, access 0F) — fixed identification block: cal bytes 0x235C..0x2371 (a 24-byte ASCII/ID field
just below the CALID/CVN block at 0x2372).

**LID 0xA0** (7 B) — digital-input / status snapshot: `FD91, FDDB, FD90, FDDA, FD93, FDDD, FD70`.

**LID 0xA1** (20 B) — status-bit snapshot: `FD7C, FD7D, FD7E, FD92, FDDC, FD81, FD82, FD83, FD95, FDDF, FD86, FD87,
FD88, FD94, FDDE, FD8B, FD8C, FD8D, FD97, FDE1`.

**LID 0xA2** (18 B) — **main live sensor block**: `FD6C, FD6D, FD6E(immo_status_word), FD6F, FD7A, FD91, FDDB,
E445, E444(RPM word hi/lo — see note), E26F, E270(sens_tps_raw4), E15E(lam_o2_up), E15D(lam_o2_down),
E226(sens_coolant_raw_conv), E227(IAT conv), E280, E3AF, E0EC`.

**LID 0xA3** (14 B) — engine/vehicle block: `FD6C, FD6D, FD6E, FD6F, FD7A, FD90, FDDA, FD93, FDDD, E445, E444,
E281(vss_speed), E078(ac_torque), E2CE(ac_pressure_half)`.

**LID 0xA4** (16 B) — fuel/ignition block: `FD71, FD72, FD73, FD6E, FD6F, FD7C, FD7D, FD7E, FD92, FDDC, E445, E444,
E3D9, E533, E532(inj_pw_common), E0FB(ign_adv_cyl)`.

**LID 0xA5** (13 B) — `FD71, FD72, FD73, FD6E, FD6F, FD81, FD82, FD83, FD95, FDDF, E445, E444, E3D9`.

**LID 0xA6** (17 B) — lambda block: `FD71, FD72, FD73, FD6E, FD6F, FD86, FD87, FD88, FD94, FDDE, E445, E444, E3D9,
E0C5, E31D, E15E(lam_o2_up), E15D(lam_o2_down)`.

**LID 0xA7** (17 B) — idle block: `FD71, FD72, FD73, FD6E, FD6F, FD8B, FD8C, FD8D, FD97, FDE1, E445, E444, E3D9,
E38D, E3AD, E3AC(idle_target_rpm), E22D`.

**LID 0xA8** (8 B) — status flags: `FD6E, FD6F, FD6C, FD6D, FD71, FD72, FD73, FD78`.

**LID 0xA9** (24 B) — **wide live block incl. TPS-learn / sensor adaptives**: `E445, E444, E280, E26F,
E270(sens_tps_raw4), E226(sens_coolant_raw_conv), E227, E15E, E15D, E281(vss_speed), E6C1(sens_tps_closed_learn),
E7F8(load_baro_inv), E3AF, E12B, E7C5, E7C4, E7C7, E7C6, E7C9, E7C8, E7CB, E7CA, E7CD, E7CC`.

**LID 0xAA** (12 B) — **adaptive/trim block**: `E445, E444, E3D9, E7E0(lam_adapt_add_nv), E7E1(lam_adapt_mul_nv),
E533, E532(inj_pw_common), E0FB(ign_adv_cyl), E0C5, E31D, E36F, E36E`.

**LID 0xAB** (10 B) — idle-adaptive block: `E445, E444, E3AD, E3AC(idle_target_rpm), E391, E7CF, E38D, E685, E683,
E684`.

**LID 0xAC** (4 B) — `FD7F, FD84, FD89, FD8E`.

**LID 0xAD** (22 B) — **emissions-monitor block**: `FD74, FD75, FD76, FD77, FD79, FDA3, FDF1, FDF3, E4BD, E4BC,
E1DB, E1C5, E1C2, E1C3, E1C4, E479, E17F, E1C7, E421, E423, E70D(obd_mil_distance_hi), E70C(obd_mil_distance_lo)`.

**LID 0xAE** (12 B) — config/option snapshot: `cal:033E(ign_altmode_enable), E0A3, E0A4, cal:0343, cal:033F,
cal:0341(immo_option_byte), E6BB, E6BC, E70B, E709, E707, E68B`.

**LID 0xAF** (21 B) — **DTC status-array dump** (live + confirmed + pending words): `FD9D, FDE5, FDE7,
FD9C(dtc_status_array word0), FDE4, FDE6, FD9F, FDE9, FDEB, FD9E(word1), FDE8, FDEA, FDA1, FDED, FDEF,
FDA0(word2), FDEC, FDEE, FDA2(word3), FDF0, FDF2`.

**LID 0xBD** (24 B) — immo/counters snapshot: `pad×8, E09D(kwp_status_immo_byte), pad, E63B, E63C, E63D, E681,
E680, pad×9`.

**LID 0xC6** (10 B) — 5 word-pairs `E6F1:E6F0, E6F5:E6F4, E6F3:E6F2, E6F7:E6F6, E6F9:E6F8` (a stored counter block).

**LID 0xC7** (18 B) — word-pair block `E721:E720, E723:E722, E6E5:E6E4, E6E9:E6E8, E6ED:E6EC, E311:E310, E6E7:E6E6,
E6EB:E6EA, E6EF:E6EE`.

**LID 0x90** (24 B, **access 0x08**) — NVM/counters: `E643..E649, E6CF, E6CE, E6CD, E6CC, FD7B, pad×12`.

**LID 0x91** (24 B, 0x08) — NVM/reset counters: `E6C7..E6C4, E6CB..E6C8, E705..E702, E7C3, E7C2,
E631(os_reset_cnt_trap64), E682, E630(os_reset_cnt_unexpected), E62E(os_reset_cnt_trap65),
E62F(os_reset_cnt_trap66), E686, E64E, E642(immo_key_count_eep), E64C, pad`.

**LID 0x92** (24 B, 0x08) — DTC confirmed/pending word dump: `FDDB, FDDA, FDDD, FDDC, FDDF, FDDE, FDE1, FD91, FD90,
FD93, FD92, FD95, FD94, FD97, FDE2, FD98, FDE0, FD96, pad×6`.

**LID 0x93** (24 B, 0x08) — `FDB7, FDB6(io_p2_debounced), pad×22`.

**LID 0x94** (24 B, 0x08) — **raw crank/timing snapshot**: `F8B3:F8B2(crank_cc6_period), F8AF:F8AE(crank_freq_in_period),
F899:F898, F9D9:F9D8(crank_t180 hi), F9D7:F9D6(crank_t180 lo), FDCB:FDCA(sync_status), F9E3:F9E2(crank_phase_input_angle),
pad×10`.

**LID 0x95** (24 B, 0x08) — **raw ADC channels 15..4** as words (hi,lo pairs), in descending channel order:
`F97B:F97A(adc_scan_buf), F97D:F97C, F97F:F97E(adc_ch13_key), F981:F980(adc_ch12), F983:F982(adc_ch11_iat),
F985:F984(adc_ch10_ac_pressure), F987:F986(adc_ch9_map), F989:F988(adc_ch8_battery), F98B:F98A(adc_ch7_o2b),
F98D:F98C(adc_ch6_coolant), F98F:F98E(adc_ch5_o2), F991:F990(adc_ch4_tps)`.

**LID 0x96** (24 B, 0x08) — **raw ADC channels 3..0** + extra: `F993:F992(adc_ch3_coil), F995:F994(adc_ch2),
F997:F996(adc_ch1), F999:F998(adc_ch0), E597:E596, pad×14`.

**LID 0x97** (24 B, 0x08) — injector/misc timing: `F8DB:F8DA, F8DD:F8DC, F8DF:F8DE, F8DB:F8DA, F8DD:F8DC,
F86F:F86E, F927:F926, F925:F924, pad×8`.

**LID 0x82** (19 B) — **measurement/DTC status block** built by `kwp_build_status_block` (0x123F24): `cal:2543,
cal:2542, E089..E099` (the 17-byte packed status block `kwp_status_block`).

> **RPM note:** `E444/E445` recur as the first two bytes of most live blocks. `E444` low + `E445` is the engine-speed
> word used across diagnostics (= `DAT_00e438`-family RPM, raw = rpm; scale per the engine-speed convention in
> `fuel.md`/`crank_isr.md`). Treat `A2`/`A3`/`A9` as the primary logging blocks: they already contain MAP (E26F),
> TPS (E270), coolant (E226), IAT (E227), both O2 (E15D/E15E), vehicle speed (E281), injector pulse (E532),
> ignition advance (E0FB) and the lambda trims (E7E0/E7E1).

For a logger that wants **raw, unscaled** sensor counts, use **LID 0x95/0x96** (direct ADC words, channel map in
`FIRMWARE.md`: ch4 TPS, ch5/ch7 O2, ch6 coolant, ch8 battery, ch9 MAP, ch10 A/C pressure, ch11 IAT, ch13 key).

### 4.2 Access / immobilizer gating (function level only)
`kwp_session_permitted` (0x122A74) enforces the session bit; `kwp_immo_access_check` (0x1241C0) /
`diag_immo_status_bits` (0x124186) / `immo_is_authorized` (0x124306) gate immo-protected records: bit 6 records only
before authorisation, and `diag_immo_status_bits` packs key state and run latch, not immobilizer data (FIRMWARE.md
§14.1, §14.4). Most RDLI records use
access 0x0F (readable in any session, no immo requirement), so **the whole data-logging map above is readable with
only a session started (SID 0x10) and TesterPresent (0x3E) kept alive** — no security access needed. (HIGH)

---

## 5. DynamicallyDefineLocalId (0x2C) and memory-address services

- **DDLI (0x2C):** `kwp_svc_ddli` (0x122FA8). Sub-function 0xE0 defines **one** item of identifier 0xE0 from a
  record LID (stored in `kwp_ddli_e0_def` 0xE6D0, mask 0xE64B). Sub-function 0xE1 defines a **list of up to 12
  memory-address items** (addr+len) into `kwp_ddli_e1_def` (0xE2D8), count in `kwp_ddli_e1_count` (0xE09B); each
  range validated by `kwp_check_mem_access`. byte0 = 4 clears the whole 0xE1 definition. The defined block is then
  read back with **RDLI LID 0xE0 / 0xE1**. Response `6C`. (HIGH)
- **ReadMemoryByAddress:** there is **no SID 0x23** in either table. Arbitrary reads are only possible via DDLI-0xE1
  + RDLI-0xE1, and that path is subject to the read window whitelist.
- **WriteMemoryByAddress (0x3D):** `kwp_svc_write_mem_by_addr` (0x123324). Request `3D <addr hi..lo> <len> <data…>`,
  len 1–6. Range-checked by `kwp_check_mem_access` (0x124138) → `diag_mem_range_check` (0x124272). Read window table
  0x111A28 (9 entries), write window table 0x111A70 (4 entries). **Both window tables are all-0xFF in this
  calibration**, so WriteMemoryByAddress and DDLI-0xE1 arbitrary access are **effectively locked out** here. (HIGH
  structure, MED lock-out.) Response `7D`.
- **WriteDataByLocalId (0x3B):** `kwp_svc_write_data_by_lid` (0x123406). LID 0x81 + 19 bytes writes the ECU-ID /
  programming staging record (`diag_prog_id_buf` 0xF77A, committed to flash by `diag_flash_prog_id` 0x1229FE during
  power-down). Other LIDs use the write-record table 0x111900 (e.g. LID 0xD1 → 0x12E6B2). Response `7B`.

---

## 6. ReadDTC / ClearDTC and the full DTC list

### 6.1 Services
- **KWP ClearDiagnosticInformation (0x14):** `kwp_svc_clear_diag` (0x1235A8). Request `14 <grp hi> <grp lo>` with
  sub-function 0x00 or 0xFF and `kwp_resp_byte0==0`. 0xFF → `FUN_138138(2)` clear-all; else `FUN_1381E0(0)` clear
  current group. Response `54`. (HIGH)
- **KWP ReadDTC:** the application reports stored DTCs through the OBD mode-03 path (§6.3) and through the status
  blocks (LID 0xAF/0x82/0x92). `dtc_count_stored` (0x13485E) returns the number of confirmed DTCs;
  `dtc_read_stored_list` (0x13492A) pages them out 3-at-a-time. There is **no dedicated KWP SID 0x18/0x17/0x19**
  in table 0x1117F8 — DTC read/clear in this ECU is done via OBD modes 03/04 and via the RDLI status LIDs.
- **DTC numbering:** each internal fault id maps to a 2-byte SAE P-code via `dtc_get_code` (0x1350CE) reading the
  code table **0x10A912** (id×2). On the wire a DTC is the 2-byte code, high byte first.

### 6.2 Fault status storage
`dtc_status_array` 0xFD9C is four 16-bit words indexed by the **status-word index** table 0x111178; the fault's bit
within its word comes from the **bit-mask** table 0x1121E6. Live words 0xFD9C/9E/A0/A2; confirmed copies
0xFDE4/E8/EC/F0; pending 0xFDE6/EA/EE/F2. The **monitor-type** table 0x1111C2 says how the fault is handled:
0x80 = latched/report-now, 0x40 = memory/debounced, 0x21/0x20 = sample-now (enable-condition gated).

### 6.3 OBD Mode 03 / 04
- **Mode 03 (read stored DTCs):** `diag_mode03_read_dtc` (0x124900). Response SID **0x43**, multi-frame (3 DTCs per
  frame) via `dtc_read_stored_list`. (HIGH)
- **Mode 04 (clear DTC + freeze frame):** `diag_mode04_clear_dtc` (0x124946). Allowed only if `diag_immo_status_bits()&3==0`;
  calls `FUN_1381E0(0)`. Response SID **0x44**, else NRC 0x22. (HIGH)

### 6.4 Full DTC list (derived from code table 0x10A912 + status tables) (HIGH for codes)

Status word: 0 = 0xFD9C, 1 = 0xFD9E, 2 = 0xFDA0, 3 = 0xFDA2 (confirmed copy = that word's 0xFDE4/E8/EC/F0 twin).

| id | P-code | status word.bit | monitor type | monitored signal / meaning |
|----|----|----|----|----|
| 0 | **P0105** | FD9C.13 | 0x80 | MAP / baro pressure sensor (ADC ch9) |
| 1 | **P0120** | FD9C.12 | 0x80 | throttle position sensor (ADC ch4) |
| 2 | **P0115** | FD9C.11 | 0x80 | engine coolant temp sensor (ADC ch6) |
| 3 | **P0110** | FD9C.10 | 0x80 | intake air temp sensor (ADC ch11) |
| 4 | **P0325** | FD9C.9 | 0x80 | knock sensor circuit |
| 5 | **P0500** | FD9C.7 | 0x80 | vehicle speed sensor (P2.6/CC6) |
| 6 | **P0335** | FD9C.6 | 0x80 | crankshaft position sensor (primary) |
| 7 | **P0335** | FD9C.5 | 0x80 | crankshaft position sensor (secondary condition) |
| 8 | — | FD9C.4 | 0x80 | (no code assigned; slot reserved) |
| 9 | **P0600** | FD9C.1 | 0x80 | internal/serial communication (immo/serial link) |
| 10 | **P0130** | FD9E.15 | 0x80 | upstream O2 sensor circuit (B1S1) |
| 11 | **P0136** | FD9E.14 | 0x80 | downstream O2 sensor circuit (B1S2) |
| 12 | — | FD9E.13 | 0x80 | (no code) |
| 13 | **P0201** | FD9E.7 | 0x80 | injector cyl 1 circuit (CC13/P2.13) |
| 14 | **P0202** | FD9E.6 | 0x80 | injector cyl 2 circuit (CC14/P2.14) |
| 15 | **P0203** | FD9E.5 | 0x80 | injector cyl 3 circuit (CC11/P2.11) |
| 16 | **P0204** | FD9E.4 | 0x80 | injector cyl 4 circuit (CC12/P2.12) |
| 17 | **P0351** | FD9E.3 | 0x80 | ignition coil A primary (cyl 1+4) |
| 18 | **P0352** | FD9E.2 | 0x80 | ignition coil B primary (cyl 2+3) |
| 19 | **P0230** | FDA0.14 | 0x80 | fuel-pump relay/primary circuit |
| 20 | — | FDA0.13 | 0x80 | (no code) |
| 21 | — | FDA0.7 | 0x80 | (no code) |
| 22 | — | FDA0.6 | 0x80 | (no code) |
| 23 | **P0443** | FDA0.5 | 0x80 | canister-purge (EVAP) valve circuit |
| 24 | **P0135** | FDA0.4 | 0x80 | upstream O2 heater circuit (B1S1) |
| 25 | — | FDA0.3 | 0x80 | (no code) |
| 26 | **P0141** | FDA0.2 | 0x80 | downstream O2 heater circuit (B1S2) |
| 27 | — | FDA0.1 | 0x80 | (no code) |
| 28 | — | FDA0.0 | 0x80 | (no code) |
| 29 | **P0505** | FDA2.7 | 0x80 | idle-air-control / stepper |
| 30 | **P0130** | FDA2.15 | 0x40 (memory) | upstream O2 — rationality/aging (memory) |
| 31 | — | FDA2.14 | 0x40 | (no code) |
| 32 | **P0420** | FDA2.13 | 0x40 (memory) | catalyst efficiency below threshold |
| 33 | — | FDA2.12 | 0x40 | (no code) |
| 34 | **P0301** | FDA2.10 | 0x21 (sample-now) | cylinder-1 misfire (FDD4-bit alternates P0300/0303/0304) |
| 35 | **P0302** | FDA2.9 | 0x21 (sample-now) | cylinder-2 misfire |
| 36 | — | FDA2.8 | 0x21 (sample-now) | (no code; misfire-group companion) |

> `dtc_get_code` special-cases ids 34/35 (`0x22`/`0x23`): it selects the exact code from the small table at
> 0x10A956 (`P0301,P0302,—,P0303,P0304,P0300`) by FDD4 cylinder bits. (Earlier `diag_comm_boot.md`/b29 labelled
> ids 0x22/0x23 as "O2 sensors"; the code table shows **misfire P030x** — the code table is authoritative. MED.)

**Fault reporters:** the generic path is `dtc_report_fault` (0x13462E) → `dtc_confirm`/`dtc_debounce`/
`dtc_update_status`, called from the subsystem monitors `FUN_12A28E`, `FUN_12A1A4`, `FUN_1333D2` (8 ms monitor
dispatcher), `FUN_1354F6`, `FUN_135188`, `FUN_1367DA`, `FUN_135C52`, `FUN_136492`, `FUN_13573A`. A full id→monitor
1:1 map is only partly traced (MED); the P-code column above already identifies the monitored quantity from the
code table, which is the load-bearing fact for a logger/scan tool. Per-fault enable gate cal `0x2201[30]`
(values 0x20,0x80,0x94,0x92,0x8F,0x8D,0x64,0x69,0x32,0x1E,0x0F… then 0x00) tunes debounce/latching.

---

## 7. ReadECUIdentification strings

- **LID 0x81 (19 bytes from 0x110110):** the application-image ID block. Bytes 0x110110..0x110122 =
  `58 37 4C 4C 53 52 41 48 48 36 48 30 31 34 33 38 36 88 42` = ASCII **"X7LLSRAHH6H01438"** followed by `36 88 42`.
  Returned only when the marker byte 0x110123 == 0x5C (it is). (HIGH)
- **LID 0x80 (24 bytes):** fixed cal ID field at cal 0x235C..0x2371 (§4.1). (HIGH)
- **OBD Mode 09 (vehicle info):** `diag_mode09_vehicle_info` (0x124A82), response SID 0x49:
  - INFOTYPE 0x02 **VIN** — 5 frames, ASCII from program flash at **0x110110** onward (same block as LID 0x81;
    VIN begins 'X','7','L','L','S','R','A','H','H','6','H','0','1','4','3','8'…). (HIGH)
  - INFOTYPE 0x04 **CALID** and INFOTYPE 0x06 **CVN** — rendered from `diag_calid_cvn_data` cal 0x2372..0x238B
    (CVN bytes as ASCII-hex, then CALID string). INFOTYPE 0x03 count = 8, INFOTYPE 0x05 count = 1. (MED)

---

## 8. InputOutputControl / actuator tests

- **InputOutputControlByLocalId (0x30):** `kwp_svc_io_control` (0x1238D0). Requires `kwp_resp_ready==4`, sub-function
  (LID) ≥ 0x80, and a control-parameter byte: **0x00 = take-over (force), 0x01 = return-to-ECU, 0x11 =
  reset-to-default**. Request `30 <LID> <ctrl> [value]`; response `70 <LID> <state>`. Record table **0x111974**
  (stride 4, LIDs **0x80–0xA8 and 0xB5 — 42 output channels**), each entry `{LID, 0x00, primitive_off(word)}`
  pointing at the per-channel primitive in program flash (0x111Exx–0x111Fxx). Control primitives `FUN_1327E6`
  (check), `FUN_132834` (set), `FUN_1328A6` (reset default), `FUN_1328C4` (return). (HIGH structure; per-channel
  physical output not individually mapped — MED.)
- **Start/StopRoutineByLocalId (0x31/0x32):** routine table **0x111930** (stride 10), RIDs **0xA0–0xA6**:
  - **0xA0** `kwp_routine_a0` (0x123A9C) — 4-channel actuator self-test (sets FDC6 bits 0–3); stoppable via 0xA0
    `kwp_routine_a0_stop` (0x123B4E) in table 0x11196C.
  - **0xA1** 0x123BC6 (sets FD1E.5), **0xA2** 0x123DC2 (FD16.3 cmd / FD74.3 ack), **0xA3** 0x123C66 (FD16.7 +
    FUN_138100), **0xA4** 0x123D04 (needs engine sync; FD16.14), **0xA6** 0x123E70 (FD16.4, clears F730 hi nibble).
  - Request `31 <RID> [state]`; response `71 <RID> <result>`. Result byte 1 = running/ok, 2 = not-complete,
    0x21 = busy. (HIGH for dispatch/bits; the physical actuator behind each RID is MED.)

---

## 9. OBD-II / EOBD (ISO 14230-4) — modes 01/02/03/04/06/09

`obd_service_dispatch` (0x124342), table **0x111A90** (8 × 6-byte `{SID, len, handler word, seg}`):

| SID | Mode | Resp | Handler |
|----|----|----|----|
| 0x01 | Show current data | 0x41 | `obd_mode01_read_current_data` 0x12451C |
| 0x02 | Read freeze-frame data | 0x42 | `obd_mode02_read_freeze_frame` 0x1247DE |
| 0x03 | Read stored DTCs | 0x43 | `diag_mode03_read_dtc` 0x124900 |
| 0x04 | Clear DTCs / freeze frame | 0x44 | `diag_mode04_clear_dtc` 0x124946 |
| 0x06 | Test results (non-continuous monitors) | 0x46 | `diag_mode06_test_results` 0x124972 |
| 0x09 | Vehicle information | 0x49 | `diag_mode09_vehicle_info` 0x124A82 |
| 0x3E | TesterPresent | 0x7E | 0x1229DC |
| 0x82 | StopCommunication | 0xC2 | 0x1229B8 |

Response finalizer `kwp_send_response` (0x124F18): status 0 → positive SID; 1/2/3 → NRC 0x22/0x12/0x78.

### Mode 01 PID → variable map (HIGH)

Supported-PID mask (PID 0x00) = cal 0x2D6 `0x9E3EB810`; PID 0x20 mask = cal 0x2DA `0x80000000`.

| PID | Meaning | Source → scaling |
|----|----|----|
| 0x00 | supported PIDs 01–20 | cal 0x2D6 (0x9E3EB810) |
| 0x01 | monitor status / MIL | `dtc_count_stored` (DTC count) + MIL bit from FD70.10; readiness `obd_pid01_mil_status` E0A2 from cal 0x2DE/0x2DF, FD76, FDD2/FDD4 |
| 0x04 | calculated load | `obd_pid04_load` E09E = 100·A/255 % (`obd_calc_pid04_load` 0x124488) |
| 0x05 | coolant temp | `diag_pid_temp_conv(0)` = raw×0.625 (A−40 °C) from E226 |
| 0x06 | short-term fuel trim B1 | `lam_factor` high byte (100/128) |
| 0x07 | long-term fuel trim B1 | `lam_adapt_mul` E07F (128 = neutral) |
| 0x0B | intake MAP | `diag_pid_load_conv(0)` from E26F |
| 0x0C | engine RPM (2 B) | `diag_pid0c_rpm_conv(0)` from E438 = rpm×4 → (A·256+B)/4 |
| 0x0D | vehicle speed | `diag_pid_byte_select(1)` = `vss_speed` E281 (km/h) |
| 0x0E | timing advance | `ign_obd_pid0e_convert` from E100 (ign_adv_next) |
| 0x0F | intake air temp | `diag_pid_temp_conv(1)` from E227 (A−40 °C) |
| 0x11 | throttle position | `diag_pid_byte_select(0)` = `sens_tps_raw4` E270 (100·A/255 %) |
| 0x13 | O2 sensors present | cal 0x2E1 = 0x03 (B1S1+B1S2) |
| 0x14 | O2 B1S1 voltage + STFT | `diag_pid_o2_conv(1)` from `lam_o2_up` E15E (A/200 V) + `lam_factor` |
| 0x15 | O2 B1S2 voltage | `diag_pid_o2_conv(0)` from `lam_o2_down` E15D |
| 0x1C | OBD standard | cal 0x2E0 = 0x06 (EOBD) |
| 0x20 | supported PIDs 21–40 | cal 0x2DA (0x80000000) |
| 0x21 | distance with MIL on | `obd_mil_distance_hi/lo` E70D/E70C (16-bit km) |

### Mode 02 (freeze frame)
`obd_mode02_read_freeze_frame` (0x1247DE): frame# must be 0; subset of Mode 01 PIDs (00,02,03,04,05,06,07,0B,0C,0D)
from the frozen snapshot `diag_ff_*` (0xE68C..0xE691, E70E, E710). PID 0x02 returns the DTC that set the frame
(`obd_ff_dtc` E710). Mode-02 supported mask = cal 0x2E2 `0x7E380000`.

### Mode 06 / 09
Mode 06 OBDMID mask = cal 0x2E6 `0xC0000000`; Mode 09 INFOTYPE mask = cal 0x2EA `0x30000000` (INFOTYPE 02 VIN + 04
CALID/CVN + 06 perf).

### OBD transmit gating (important)
The OBD multi-frame TX pump (`obd_resp_continue`/`obd_resp_finish_tx`, queue `FUN_11a9d2` with descriptors
0xF7C0/0xF7D8) is gated by cal **`obd_iso_tx_enable` 0x033C bit0**, which is **0 in this calibration** (byte at file
0x833C = 0x00). The mode handlers still fill the 0xFC1D response buffer, but the auxiliary ISO/queue transport is
disabled; whether a generic scan tool gets OBD answers over the single K-line depends on which transport actually
sends 0xFC1D on this build — **needs a bench check with a generic OBD tool** (§11). (MED)

---

## 10. Wire-format quick reference (for the logger)

All multi-byte values big-endian on the wire. Header/checksum are handled by the ISO 14230 framing in the boot
driver; the payloads below are the service bytes.

```
StartDiagnosticSession : req 10 <sess>              resp 50 <sess>         sess ∈ {80,A0,B0,C0}
TesterPresent          : req 3E                      resp 7E
StopCommunication      : req 82                      resp C2
ReadDataByLocalId      : req 21 <LID>                resp 61 <LID> <data…> (see §4.1 for data length/content)
   e.g. live block A2   : req 21 A2                  resp 61 A2 <18 bytes>
   raw ADC ch4..15      : req 21 95                  resp 61 95 <24 bytes = 12 words>
ReadECUId (app ID)     : req 21 81                   resp 61 81 <19 ASCII bytes "X7LLSRAHH6H01438"…>
WriteDataByLocalId     : req 3B <LID> <data…>        resp 7B
WriteMemoryByAddress   : req 3D <a3 a2 a1 a0> <len> <data…>  resp 7D   (locked out: windows all-FF)
InputOutputControl     : req 30 <LID> <ctrl> [val]   resp 70 <LID> <state>   ctrl: 00 force / 01 return / 11 default
StartRoutine           : req 31 <RID> [state]        resp 71 <RID> <result>  RID ∈ {A0..A6}
StopRoutine            : req 32 <RID> [state]        resp 72 <RID> <result>
ClearDiagnosticInfo    : req 14 <grpHi> <grpLo>      resp 54                 subfn 00=group / FF=all
NegativeResponse       : 7F <reqSID> <NRC>           NRC: 11 12 21 22 78

OBD-II (functional 0x33):
  Mode 01 : req 01 <PID>   resp 41 <PID> <data…>     (PID map §9)
  Mode 02 : req 02 <PID> <frame=00>  resp 42 <PID> <frame> <data…>
  Mode 03 : req 03          resp 43 <n*2 DTC bytes>  (3 DTCs per frame, multi-frame)
  Mode 04 : req 04          resp 44
  Mode 06 : req 06 <OBDMID> resp 46 …
  Mode 09 : req 09 <INFOTYPE>  resp 49 <INFOTYPE> <data…>  (02=VIN,04=CALID/CVN)
```

---

## 11. Open questions / needs a measurement on the car

1. **Does a generic OBD-II scan tool actually get answers over K-line on this build?** The OBD mode handlers are
   complete, PIDs/INFOTYPEs are populated with real variables, EOBD standard = 0x06, O2-present = 0x03 — but the ISO
   TX-queue enable cal 0x033C.0 = 0. A bench test with a KWP/ISO9141 OBD tool (does 0x41/0x49 come back?) would
   resolve which transport sends the 0xFC1D buffer. (The KWP enhanced path at 0x122868 is independent and should
   answer regardless.)
2. **Per-fault monitor linkage:** the fault-id→P-code map is firm (code table), but exactly which monitor sets ids
   8/12/20/21/22/25/27/28/31/33/36 (the "no code" slots) and the precise entry thresholds would be confirmed by
   provoking each fault (unplug a sensor, watch LID 0xAF / Mode 03). 
2b. **id34–36 misfire vs O2 label:** the code table decodes to P0301/P0302 (misfire); an earlier note read them as
   O2. Confirm by provoking a misfire and reading Mode 03.
3. **E444/E445 RPM scaling and the unnamed cells** (E3AF, E0EC, E3D9, E0C5, E31D, E36E/F, E391, E685/3/4, E22D,
   E597/6, etc.) in the live blocks: their engineering units are best confirmed by logging LID 0xA2/0xA9 while the
   engine runs and comparing to a reference gauge.
4. **O2 upstream/downstream assignment** (E15D vs E15E) inherits the unresolved ordering from FIRMWARE.md; a
   bench check of which heater output pairs with which ADC input settles PIDs 0x14/0x15.
5. **WriteMemoryByAddress / DDLI-0xE1**: confirmed locked in this calibration (windows all-0xFF); a different
   calibration could open them.
