# EMS3132 (Dacia Logan K7M) — OBD2 / K-line live-data logger: design

> **Current state:** the car runs the **E2** program code (S110140011A) with its own calibration 8200483739
> (`../dumper_flasher/CAR_VS_E2.md`): use the **E2 RAM column** below; the E3 columns describe the Russian E3 image only. The
> car answers no Mode 07 (E3-only code). This file is the original design; the decode table in `logger.py` (`DECODE_E2`,
> with E2 RAM sources and names) and the README's car runs are authoritative where they differ.

**Target (original design).** E3 (Euro 3) software **S110140023A**, calibration 8201010375. E2 (S110140011A) is kept
as a secondary column: same services, sessions, LIDs, lengths and byte order; only the RAM addresses behind the bytes
moved, and LID 0xAA has one byte more in E3 (`logger.py --ver e2` selects the E2 table).

**Scope.** Read-only live-data logging over the OBD2 socket with a cheap Bluetooth ELM327. Nothing here writes ECU
memory, actuates outputs, clears codes or touches security access. Everything below comes from the static RE of the
E3 image — `re/e3/questions/q_kwp_app.md` (services, sessions, full LID map), `re/e3/questions/q_units.md` (units),
`re/e3/subsys/diag_comm_boot.md` (K-line link, OBD modes) — and is **untested on the car**. Items marked **[CAR]**
need a capture or measurement before the values are trusted.

Companion script: [`logger.py`](logger.py) (pyserial only).

---

## 1. Feasibility verdict

**Feasible, with one caveat about the adapter.**

| Question | Answer (E3) | Source / confidence |
| --- | --- | --- |
| Physical layer | Single K-line on ASC0, **10417 Bd** (16 MHz, S0BG = 0x2F, within 0.2 % of 10400). Half-duplex, ECU echo discarded. OBD2 socket **pin 7** = K-line (standard; ECU-side pin by continuity [CAR]). | q_kwp_app §1 — high |
| Protocol | ISO 14230 framing: format byte `0x80 | len` (len 1..63 in the low 6 bits, no length byte), target, source **0xF1**, data, 8-bit additive checksum. | diag_comm_boot §2 — high |
| Init | **5-baud slow init only.** Addresses: **0x7A** (enhanced KWP, sets FDFE.0), 0xFA, **0x33** (OBD). ECU replies `55`, KB1 `D0` (`E9` for 0x33), KB2 `8F`; tester `70`; ECU `~addr` (`85` for 0x7A). **Fast init is not accepted** (a line that returns high within 200 ms aborts the address reception). | `kline_init_sm` 0x1E0C — high |
| Addressing | Physical (`fmt & 0xC0 = 0x80`), target **0x7A** for the KWP dispatcher 0x121F6E. Functional `0xC0`, target 0x33 only after a 0x33 init, for the OBD dispatcher 0x123860. | q_kwp_app §1, §2 — high |
| Timing | Session time-out **5.12 s** (0xFC63 × 64 × 4 ms), restarted by every frame; inter-byte gap > 200 ms restarts the header; the ECU starts its response ≈ 8 ms after a 0x7A request (≈ 32 ms for 0x33). The E2 notes said 2 s idle time-out; the code says 5.12 s (both images). | q_kwp_app §1 — high (time-out), med (response delay) |
| Keep-alive | `3E` → `7E`. Any valid request also restarts the time-out, so a continuous poll loop needs no explicit TesterPresent. | `kwp_svc_tester_present` 0x1220E2 — high |
| Security | **None needed.** No SID 0x27 in the application table (0x27 exists only in the boot loader and hands the ECU over to it). All live LIDs have access 0x0F (any session); 0x90-0x97 have 0x08 (session 0x80). The session-start call-back sets session 0xC0 when the link opens, so `21 LID` works even without `10 C0`. | q_kwp_app §3, §4.3 — high |
| Generic OBD-II | **E3 answers Modes 01, 02, 03, 04, 06, 07 (new), 09** on address 0x33 (table 0x111D74). The OBD option bit cal 0x0139.0 = 0 only stops the copy to the CAN queue; the K-line response does not depend on it, so a standard scan tool is expected to work [CAR: confirm]. Not used by this logger (whitelist). | q_kwp_app §9, diag_comm_boot §5 — high (code), [CAR] |

### What a stock ELM327 can and cannot do

- **Can, out of the box:** ISO 14230-4 with 5-baud init (`ATSP4`) and the standard OBD modes to address 0x33 — on E3
  this should give Mode 01 PIDs (rpm, MAP, ECT, IAT, TPS, advance, O2, trims, load), Mode 03/07 codes, Mode 09 VIN /
  CALID / CVN. Do **not** use `ATSP5` (fast init): the ECU ignores it.
- **Needs configuration, but no custom firmware:** the **enhanced KWP dispatcher** with `21 <LID>`. The ELM327 is a
  raw KWP pipe once you set:
  - `ATIIA 7A` — 5-baud init address 0x7A instead of 0x33 (ELM327 v1.4+; **the #1 thing cheap clones get wrong**).
  - `ATSH 82 7A F1` — physical header (format 0x82, target 0x7A, source 0xF1). All logger requests are 2 data bytes.
  - `ATKW0` — do not reject the key bytes `D0 8F`.
  - `ATAL` — **allow long messages**; the live LIDs return 15–26 data bytes.
  - `ATWM 81 7A F1 3E` + `ATSW 32` — the ELM's own keep-alive must be physical 3E to 0x7A, every 1.0 s (well inside
    the ECU's 5.12 s).
  - `ATH1` — show header + checksum so the script can check length, source address and checksum.
- **Cannot:** bit-exact init/timing control, sub-10 ms latency, reliable flash work. For those use a wired FTDI
  K-line cable (`../dumper_flasher/`).

---

## 2. Exact link sequence

Wire bytes (what the ECU sees). `CS` = sum of all preceding bytes of the frame, mod 256.

```
1. 5-baud init on K-line, address 0x7A           (ELM: ATSP4 + ATIIA 7A, triggered by the first request)
     ECU → 55 D0 8F     tester → 70     ECU → 85
2. StartDiagnosticSession 0xC0
     tester → 82 7A F1 10 C0 CS(=0xBD)
     ECU    → 82 F1 7A 50 C0 CS
3. Identification (sanity check before logging)
     tester → 82 7A F1 21 80 CS          ECU → 9A F1 7A 61 80 <24 bytes cal ident> CS   (served by the boot table)
     tester → 82 7A F1 21 81 CS          ECU → 95 F1 7A 61 81 <17-char VIN + CB 1C> CS
4. Poll loop, round-robin over the configured LIDs, e.g.
     tester → 82 7A F1 21 A2 CS          ECU → 94 F1 7A 61 A2 <18 bytes> CS
     tester → 82 7A F1 21 A4 CS          ECU → 92 F1 7A 61 A4 <16 bytes> CS
     tester → 82 7A F1 21 AA CS          ECU → 8F F1 7A 61 AA <13 bytes> CS      (E2: 8E … <12 bytes>)
5. If the loop pauses > ~4 s: TesterPresent
     tester → 81 7A F1 3E CS(=0x2A)      ECU → 81 F1 7A 7E CS
6. (optional) StopCommunication on exit
     tester → 81 7A F1 82 CS             ECU → 81 F1 7A C2 CS
```

ELM327 command script (what `logger.py` sends):

```
ATZ           reset
ATE0  ATL0  ATS0      echo off, no linefeeds, no spaces
ATH1          headers (+ checksum) on
ATAL          allow long messages (> 7 data bytes)
ATSP4         ISO 14230-4, 5-baud init (the only init the ECU accepts)
ATIIA7A       init address 0x7A
ATKW0         don't check key bytes
ATSH827AF1    physical header
ATWM817AF13E  keep-alive = physical TesterPresent
ATSW32        keep-alive period 50 × 20 ms = 1.0 s
ATST32        response timeout 50 × 4 ms = 200 ms  (ATAT1 adaptive on top)
10C0 1        → bus init happens here; expect "BUS INIT: ...OK" then "82F17A50C0xx"
2180 1 / 2181 1       → cal ident / VIN
21A2 1 / 21A4 1 / ...  poll
```

The trailing ` 1` tells the ELM327 (v1.3+) to return after **one** response instead of waiting out ATST.
`--no-count` removes it if a clone chokes on it.

**Sessions.** Codes table 0x111AD8 = {C0, B0, A0, 80}; `kwp_session_mask` 0xE6BE = 1 << index. Live LIDs have
access 0x0F (all sessions). The engineering LIDs **0x90–0x97** have access **0x08 = session 0x80 only** (high, from
the record table). `10 80` is refused (NRC 0x11) unless the link was opened with address 0x7A, which the logger does.
SID 0x10 only sets the mask — no other side effect. NRCs: `7F 10 11` refused session; `7F 21 11` LID not in the table;
`7F 21 12` bad range; `7F 21 22` wrong session / immobilizer gate.

---

## 3. Decode table (E3; E2 column where it differs)

Response = `61 <LID> d0 d1 …`; offsets below are 0-based into `d`. Word variables come out **high byte first**
(the record lists `W+1, W`). Confidence H/M/L. Field names are the CSV column names in `logger.py`.
Unit formulas: `q_units.md` §0/§8 and `q_kwp_app.md` §4.1 — unchanged from E2 except where noted.

### LID 0xA2 — main sensor block (18 bytes)

| off | E3 RAM | E2 RAM | field | formula | unit | conf |
| --- | --- | --- | --- | --- | --- | --- |
| 0,1 | FD68, FD69 | FD6C, FD6D | `eng_throttle_flags` lo/hi: `closed_thr` .5, `full_thr` .6, `running` .7 | bits | flag | M |
| 2 | FD6A | FD6E | `closed_loop` = .7 (set by `lam_cl_start`), `rear_trim` = .5 (`lam_rear_enable`) | bits | flag | H |
| 3 | FD6B | FD6F | `run_latch` = FD6E.15 (run / fuel-pump enable latch, `engine_run_gate`); bit 2 = FD6E.10, 0 in every car log (`re/e2/FIRMWARE.md` §18 item 16) | bit | flag | H |
| 4..6 | FD76 FD8D FDDB | FD7A FD91 FDDB | flag / fault-status bytes | not decoded | — | — |
| 7,8 | E475:E474 | E445:E444 | `rpm` (filtered) | `d7·256 + d8` | rpm | H |
| 9 | E29D | E26F | `map` | `round(x·92/256) + 10` (PID 0x0B formula) | kPa | H formula / **[CAR]** sensor |
| 10 | E29E | E270 | `tps` | `x·100/255` | % | H |
| 11 | E189 | E15E | `o2_up` (control sensor, ch7) | `x·0.009766` | V | H |
| 12 | E188 | E15D | `o2_down` (monitor sensor, ch5; heated and diagnosed in E3) | `x·0.009766` | V | H |
| 13 | E254 | E226 | `ect` | `0.625·x − 40` | °C | H |
| 14 | E255 | E227 | `iat` | `0.625·x − 40` | °C | H |
| 15 | E2AE | E280 | `batt` (`batt_volt_norm`) | **`8 + x/32`** (E2 notes said `x/8`: wrong for both) | V | M-H |
| 16 | E3DF | E3AF | `knock_avg_hi` (`knk_signal_avg` hi) | raw | — | **[CAR]** |
| 17 | E105 | E0EC | `extmod_duty2` (serial-module duty) | raw | — | L |

### LID 0xA3 — vehicle block (14 bytes)

| off | E3 RAM | E2 RAM | field | formula | unit | conf |
| --- | --- | --- | --- | --- | --- | --- |
| 0..8 | FD68 FD69 FD6A FD6B FD76 FD8C FDDA FD8F FDDD | FD6C … FDDD | flags | not decoded | — | — |
| 9,10 | E475:E474 | E445:E444 | `rpm` | word | rpm | H |
| 11 | E2AF | E281 | `speed` | `x` | km/h | H unit / M ≈5295 pulses/km **[CAR]** |
| 12 | E076 | E078 | `ac_torque` (compressor load estimate 15..255) | raw | — | M |
| 13 | E2FE | E2CE | `pin18_v` (A/C pressure /2) | `0.180 + 0.02628·x` | V | M |

### LID 0xA4 — fuel / ignition (16 bytes)

| off | E3 RAM | E2 RAM | field | formula | unit | conf |
| --- | --- | --- | --- | --- | --- | --- |
| 0..9 | FD6D FD6E FD6F FD6A FD6B FD78 FD79 FD7A FD8E FDDC | FD71 … FDDC | flags | not decoded | — | — |
| 10,11 | E475:E474 | E445:E444 | `rpm` | word | rpm | H |
| 12 | E409 | E3D9 | `lam_factor` (`lam_factor_mean` hi) | `x/128` (0x80 = 1.0) | ratio | M |
| 13,14 | E565:E564 | E533:E532 | `inj_ms` (`inj_pw_common`) | `word · 0.004` | ms | H (excl. dead time) |
| 15 | E114 | E0FB | `adv` — final advance, cyl index 0, after knock retard | `0.375·x − 23` | °BTDC | H step / M offset ±1° **[CAR]** |

### LID 0xA5 (13 B), 0xA6 / 0xA7 (17 B)

Bytes 0..9 are flag bytes (not decoded), 10,11 = `rpm`, 12 = `lam_factor` (E409) in all three.

| LID | off | E3 RAM | E2 RAM | field | formula | conf |
| --- | --- | --- | --- | --- | --- | --- |
| A6 | 13 | E0DE | E0C5 | `adv_transient` (`ign_transient_offset_out`) | signed raw | M |
| A6 | 14 | E34D | E31D | `purge_flow_hi` | raw | L |
| A6 | 15 / 16 | E189 / E188 | E15E / E15D | `o2_up` / `o2_down` | `x·0.009766` V | H |
| A7 | 13 | E3BD | — | `idle_step_hi` (stepper command hi) | raw | M |
| A7 | 14,15 | E3DD:E3DC | E3AD:E3AC | `idle_target` | word, rpm | H |
| A7 | 16 | E25B | E22D | `thermal_warn` | 0..3 | L |

### LID 0xA9 — wide sensor block (24 bytes)

| off | E3 RAM | E2 RAM | field | formula | unit | conf |
| --- | --- | --- | --- | --- | --- | --- |
| 0,1 | E475:E474 | E445:E444 | `rpm` | word | rpm | H |
| 2 | E2AE | E280 | `batt` | `8 + x/32` | V | M-H |
| 3 | E29D | E26F | `map` | `round(x·92/256) + 10` | kPa | H / **[CAR]** |
| 4 | E29E | E270 | `tps` | `x·100/255` | % | H |
| 5 / 6 | E254 / E255 | E226 / E227 | `ect` / `iat` | `0.625x − 40` | °C | H |
| 7 / 8 | E189 / E188 | E15E / E15D | `o2_up` / `o2_down` | `x·0.009766` | V | H |
| 9 | E2AF | E281 | `speed` | `x` | km/h | H |
| 10 | E76B | E6C1 | `tps_closed_learn` | raw (TPS raw/4 units) | — | M |
| 11 | E7F8 | E7F8 | `baro` (255 − learned baro at key-on) | `round((255−x)·92/256) + 10` | kPa | M |
| 12 | E3DF | E3AF | `knock_avg_hi` | raw | — | L |
| 13 | E144 | E12B | `knock_adapt_max` (`knk_retard_adapt_max`) | raw | — | L **[CAR]** |
| 14..23 | E7C5:E7C4 … E7CD:E7CC | E7C5 … E7CC | `crank_adapt_a..e` (crank-acceleration adaptives) | raw words | — | L |

### LID 0xAA — adaptives / trims (E3 13 bytes, E2 12 bytes)

| off | E3 RAM | E2 RAM | field | formula | unit | conf |
| --- | --- | --- | --- | --- | --- | --- |
| 0,1 | E475:E474 | E445:E444 | `rpm` | word | rpm | H |
| 2 | E409 | E3D9 | `lam_factor` | `x/128` | ratio | M |
| 3 | E7E0 | E7E0 | `lam_adapt_add` (NV) | `x − 128` | counts | M |
| 4 | E7E1 | E7E1 | `lam_adapt_mul` (NV) | `(x − 128)·100/128` | % | M |
| 5,6 | E565:E564 | E533:E532 | `inj_ms` | `word·0.004` | ms | H |
| 7 | E114 | E0FB | `adv` | `0.375x − 23` | °BTDC | H/M |
| 8 | E0DE | E0C5 | `adv_transient` | signed raw | — | M |
| 9 | E34D | E31D | `purge_flow_hi` | raw | — | L |
| 10,11 | E39F:E39E | E36F:E36E | `fuel_rate_filt` | raw word | — | L |
| 12 | **F78E** | — (absent) | `knock_oct_hi` — knock-adaptation weight E686 hi; **0x00** with this calibration (feature off, cal 0x0137 = 0), **0xFF** on a knock-sensor fault (FD8C.9) | raw | — | H code / M meaning |

### LID 0xAB — idle (10 bytes)

`rpm` (0,1), `idle_target` E3DD:E3DC (2,3), `idle_air_int_hi` E3C1 (4), `idle_adapt_hi` E7CF (5), `idle_step_hi`
E3BD (6), `idle_up_adapt` E6F9 (7), `step_cnt_a` / `step_cnt_b` E6F7 / E6F8 (8, 9). All raw except rpm. (M)

### LID 0xAD — emissions monitors (22 bytes, E3 meaning)

`mon_enable` FD70 (E2 FD74; 0: .0 fuel system, .1 misfire, .5 catalyst, .7 O2 sensor), `mon_faults_live` /
`mon_faults_stored` / `mon_faults_mil` (5, 6, 7: high byte of fault word 3 = ids 30-36, E2 FDA3 / FDF1 / FDF3, decoded
to P-codes as for 0xAF), `misfire_mon` E4EF:E4EE (8,9), `misfire_cyl4_hi` E209 (10), `cat_integr_hi` E4A9 (15), `o2_heat_up_r_hi` /
`o2_heat_dn_r_hi` E451 / E453 (18, 19), `km_mil_on` E68F:E68E (20, 21, = OBD PID 0x21). In E2 the monitors are
calibrated off, so most of these stay static.

### LID 0xAF — DTC status words (21 bytes)

Words 0-2: 6 bytes each (live hi, stored hi, MIL hi, live lo, stored lo, MIL lo); word 3: low byte only (3 bytes).
Decoded with the E2 fault table (`re/e2/FIRMWARE.md` §14.5, `FAULT_IDS` in `logger.py`) to `faults_live`,
`faults_stored`, `faults_mil`: space-separated P-codes, `id<n>` for ids without a code, `P0335-7` where ids share a
code. `dtc_raw` keeps the 21 bytes as hex.

### Session 0x80 LIDs (`--session 80`)

| LID | field | source (E3) | formula | conf |
| --- | --- | --- | --- | --- |
| 94 | `vss_kmh_period` | F8CF:F8CE VSS period (4 µs) | `169984 / period` km/h | M |
| 94 | `freq_in_period`, `cc7_high` | F8CB:F8CA, F8B5:F8B4 (P2.7 high time) | raw, 4 µs | M |
| 94 | `rpm_t180` | F9F5..F9F2 180° period, u32, 4 µs | `7.5e6 / T180` rpm | H |
| 94 | `sync_status`, `cam_edge_deg` | FDCD:FDCC, F9FF:F9FE | hex / raw deg | M |
| 95 | `adc15_v` … `adc4_tps_v` | raw ADC words F997:F996 … F9AD:F9AC (ch15 → ch4) | `(word & 0x3FF)·5/1023` V; `adc8_batt` = `(word & 0x3FF)·0.0282` V | H |
| 96 | `adc3_coil_v`, `adc2_knock_v`, `adc1_o2heat2_v`, `adc0_o2heat1_v`, `ect_proc_word` | F9AF:F9AE … F9B5:F9B4, E5C9:E5C8 | as above | H |

0x95 is the best source for the MAP calibration and for the pin-18 (ch10) voltage of the nitrous arm signal.

### Other LIDs worth knowing

| LID | what | use |
| --- | --- | --- |
| 0x80 | 24-byte cal ident (cal 0x22A2-0x22B7 + 2 pad; 5 bytes overwritten from programming record 0 by the boot handler) | `--probe` compares it with the E3 image |
| 0x81 | VIN stored in the ECU (17 chars + `CB 1C`); E3 image "X7LLSRABH8H137285", E2 "X7LLSRAHH6H014386" | your ECU shows the car's own VIN |
| 0x82 | status block (19 B) | not decoded |
| 0x90 / 0x91 | (session 0x80) Renault freeze frame; run-time / power-on / reset counters | later |
| 0xBD, 0xC6, 0xC7 | immobilizer/CAN state bytes (purpose only), cam-phase test counters | not logged |

**Not exposed by any static LID:** per-cylinder advance E115–E117 (only cyl index 0, E114), per-cylinder knock
retard E145[k], dwell F92E, VE factor, calculated load (only via OBD PID 04). In E3 the DDLI windows are real
(`2C E1` + `21 E1` can read RAM 0xE000–0xE5CF, 0xE62E–0xE77D, 0xF686–0xFB79, 0xFD10–0xFDF7 and others,
`q_kwp_app.md` §5), but SID 0x2C is outside this logger's whitelist on purpose; a separate, reviewed tool would be
needed (see `../dumper_flasher/TOOLING_FEASIBILITY.md` §2).

---

## 4. Polling-rate ceiling (estimates, measure on the car)

Per request at 10400 Bd (≈0.96 ms/byte): request 6 bytes ≈ 6 ms, ECU response delay ≈ 8 ms (E3 code, med),
response 19–30 bytes ≈ 18–29 ms, the script's P3 gap 55 ms (ISO default; the ECU itself enforces no minimum that
was found — lower `MIN_GAP_S` only after a clean run), plus ELM327 processing and **Bluetooth SPP latency (typically
15–40 ms per round trip)**.

| setup | per frame | one LID | three LIDs round-robin |
| --- | --- | --- | --- |
| wired FTDI K-line, own timing, P3 55 ms | ~90–100 ms | ~10 Hz | ~3.5 Hz each |
| ELM327 USB, `… 1` response count | ~100–120 ms | ~8–10 Hz | ~3 Hz each |
| **ELM327 Bluetooth** | ~120–160 ms | **~6–8 Hz** | **~2–3 Hz each** |
| ELM327 without the ` 1` suffix | + ATST (200 ms) | ~3 Hz | ~1 Hz each |

Recommendation for a nitrous pull: poll **only 0xA4** (rpm + λ factor + injector ms + advance) or alternate
**0xA2 / 0xA4**. 0xA2 + 0xA4 + 0xAA together cover rpm, MAP, TPS, ECT, IAT, both O2, battery, injector, advance,
trims and the E3 knock-adaptation byte. RPM is in every block, so every row is time-aligned against rpm.

---

## 5. Risks and limits

1. **Clone ELM327s.** The most likely failure is the adapter: no `ATIIA`, no `ATAL`, truncated long frames, or broken
   5-baud init. Symptom: `?` after an AT command, `BUS INIT: ...ERROR`, or responses cut at 7 data bytes. Fallbacks:
   reduce to the short LIDs (0xA5 = 13 B, 0xAB = 10 B, 0xAA = 13 B); buy a PIC18F25K80-based clone or use a wired
   FTDI KKL cable. Fast init (`ATSP5`) is **not** a fallback: the ECU does not accept it.
2. **ELM length handling.** If an adapter does not fill the format-byte length, set the header per request
   (`ATSH 82 7A F1` for 2-byte requests, `ATSH 81 7A F1` for 1-byte ones) — the script only sends 2-byte requests,
   except TesterPresent which goes through `ATWM`.
3. **Software identity.** The LID map is from table 0x111B24 of the E3 image (high). E2 and E3 share the layout except
   LID 0xAA; an E4 or other software may differ. `--probe` prints LID 0x80 and compares it with the E3 image, and
   `decode()` names the other version if a LID length matches it (e.g. LID 0xAA 12 bytes → `--ver e2`).
4. **Unscaled cells.** `knock_avg_hi`, `extmod_duty2`, `purge_flow_hi`, `fuel_rate_filt`, `knock_adapt_max`,
   `crank_adapt_*`, idle integrator/adaptive bytes are logged raw; scale them by correlation (warm-up, idle, cruise,
   full-load pull).
5. **MAP kPa** is the ECU's own OBD formula; check against a barometer at key-on (≈100 kPa ↔ raw ≈ 250) and a hand
   vacuum pump [CAR].
6. **Battery** `8 + x/32` saturates at 16 V; check against a meter [CAR].
7. **Spark zero point** ±1° (−23 vs −24) [CAR, timing light].
8. **O2 front/rear**: code proves E189 (ch7) controls and E188 (ch5) monitors; which physical sensor is on which pin
   is a continuity check [CAR].
9. **Never** send from a logger: `30` (IO control), `31/32` (routines), `3B` (write data), `3D` (write memory), `14`
   (clear codes), `11` (reset), `2C` (DDLI), `27` (would hand the ECU to the boot loader). The script has a whitelist
   and refuses anything except `10`, `21`, `3E`, `82`.
10. **Engine-off ECU.** Key on, engine off: rpm = 0 and many values static — good for the MAP/baro check. The init
    works with the engine stopped.

---

## 6. First-run checklist on the car (E3)

1. Pair the ELM327, note the outgoing COM port (Windows: Bluetooth settings → More Bluetooth options → COM Ports).
2. **Optional, adapter sanity check:** a standard OBD app on the same ELM327 (protocol "ISO 14230-4 KWP 5-baud").
   E3 should answer Mode 01 (rpm, ECT, MAP, …), Mode 03/07 (stored / pending codes) and Mode 09 (VIN, CALID
   "8200846794", CVN). If the app connects, the K-line and the 5-baud init work. If it does not, try the 0x7A path
   below before blaming the ECU [CAR: open question 1 of `q_kwp_app.md` §11].
3. Key on, engine off. Run `python -I logger.py --port COM5 --probe`. Expect: ELM version, `BUS INIT ... OK`,
   `session C0 OK`, the car's own VIN from LID 0x81, LID 0x80 "identical" (or ≤ 5 differing bytes) against the E3
   image, one decoded line for every live LID, **LID 0xAA with 13 bytes** (12 → the ECU is not E3; try `--ver e2`).
4. If init fails: `--session A0` / `B0`; `--no-count`; `-v` to see the adapter dialogue. Not `ATSP5`.
5. Check sanity: coolant ≈ ambient on a cold engine, IAT ≈ ambient, battery ≈ 12.x V (`8 + x/32`), MAP ≈ 95–102 kPa
   and `baro` (LID 0xA9) about the same, TPS ~0–5 % closed and rising with the pedal, `knock_oct_hi` = 0.
6. `--session 80 --lids 95 --probe`: raw ADC volts; compare `adc9_map_v`, `adc10_pin18_v`, `adc8_batt` with a meter.
7. Start the engine, `python -I logger.py --port COM5 --lids A2,A4` — rpm should match the dash, `closed_loop` should
   set once warm, `o2_up` should switch 0.1–0.8 V.
8. Only then trust a logged pull.

---

## 7. Dumper / reflasher path (pointer)

The read/write path, the E3 memory windows, the boot loader, the E3 checksums and the CCP option are in
`../dumper_flasher/TOOLING_FEASIBILITY.md`. The logger never uses any of it.
