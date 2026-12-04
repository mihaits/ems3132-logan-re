# EMS3132 (Dacia Logan K7M) — OBD2 / K-line live-data logger: design

**Scope.** Read-only live-data logging over the OBD2 socket with a cheap Bluetooth ELM327. Nothing here writes ECU
memory, actuates outputs, clears codes or touches security access. Everything below comes from the static RE
(`re/FIRMWARE.md` §8, §13, §14; `projects/dumper_flasher/FIRMWARE_s21_tooling.md`; `re/questions/q_kwp_app.md`; `re/questions/q_units.md`) and is **untested on the
car**. Items marked **[CAR]** need a capture or measurement before the values are trusted.

Companion script: [`logger.py`](logger.py) (pyserial only).

---

## 1. Feasibility verdict

**Feasible, with one caveat about the adapter.**

| Question | Answer | Source / confidence |
| --- | --- | --- |
| Physical layer | Single K-line on ASC0 (P3.10 TxD0 / P3.11 RxD0), **10417 Bd** (16 MHz, S0BG=0x2F → within 0.2 % of 10400). No L-line. OBD2 socket **pin 7** = K-line (standard; ECU-side pin to confirm by continuity [CAR]). | FIRMWARE §13.1, q_io — high |
| Protocol | ISO 14230 (KWP2000) framing: format byte `0x80 | len` (len 1..63 in the low 6 bits, no separate length byte), target, source **must be 0xF1**, data, 8-bit additive checksum. | `asc0_rx_hdr` 0x3474 — high |
| Init | **5-baud slow init** is the documented path. Accepted addresses: **0x7A** (Renault "enhanced" KWP — sets `kline_proto_flags.0`), 0xFA, **0x33** (OBD functional). ECU replies `55`, KB1 `D0` (`E9` for 0x33), KB2 `8F`; tester sends `~KB2 = 70`; ECU sends `~addr` (`85` for 0x7A). A fast-init branch also exists (state 9) but its exact behaviour is less certain. | `kline_init_sm` 0x1E0C — high constants, med byte order |
| Addressing | Physical mode (`fmt & 0xC0 = 0x80`) for the KWP enhanced dispatcher. Target byte is not checked by the parser; use **0x7A**. Functional mode (`0xC0`, target 0x33) only after a 0x33 init, for the OBD-II dispatcher. | FIRMWARE §13.1 — high |
| Timing | Boot/shared driver constants: **30 ms** (inter-byte/P2-class), **200 ms**, **2000 ms** (idle → link dropped). Tester should keep P3 ≥ 55 ms between ECU reply and next request (ISO default), and send something at least every **~1.5 s** when idle. | q_kwp_app §1 — med |
| Keep-alive | `3E` → `7E`, no parameter. Any valid request also resets the idle timer, so a continuous poll loop needs no explicit TesterPresent. | `kwp_svc_tester_present` 0x1229DC — high |
| Security | **None needed.** The application service table has **no SID 0x27**. All live LIDs (0xA0–0xCF, 0x80–0x82) are access `0x0F` → readable in any session. | q_kwp_app §3, §4.2 — high |
| Generic OBD-II Mode 01 | Handlers and PIDs exist (0C rpm, 0B MAP, 05 ECT, 0F IAT, 11 TPS, 0E advance, 14/15 O2, 06/07 trims, 0D speed). But cal `0x033C.0 = 0` disables the auxiliary OBD TX queue; whether answers come back is **[CAR]**. | FIRMWARE §14.3; FIRMWARE_s21_tooling.md §21.2 |

### What a stock ELM327 can and cannot do

- **Can, out of the box:** ISO 14230-4 with 5-baud init (`ATSP4`) or fast init (`ATSP5`), standard OBD Mode 01 PIDs to
  address 0x33 — if the ECU answers them (see the gate above).
- **Needs configuration, but no custom firmware:** talking to the **enhanced KWP dispatcher** with the proprietary
  `21 <LID>` identifiers. The ELM327 is a raw KWP pipe once you control:
  - `ATIIA 7A` — 5-baud init address 0x7A instead of 0x33 (ELM327 v1.4+; many "v1.5" clones accept it — **this is the
    #1 thing cheap clones get wrong**).
  - `ATSH 82 7A F1` — physical header (format 0x82, target 0x7A, source 0xF1). The ELM327 fills the length bits of the
    format byte itself in ISO 14230 mode; all logger requests are 2 data bytes anyway (`10 C0`, `21 xx`).
  - `ATKW0` — do not reject the ECU's key bytes `D0 8F` (the ELM expects KB2 = 0x8F, so it should pass anyway, but
    clones vary).
  - `ATAL` — **allow long messages**. Without it the ELM327 truncates/refuses responses with more than 7 data bytes;
    the live LIDs return 14–26 data bytes.
  - `ATWM 81 7A F1 3E` + `ATSW 32` — the ELM's own idle keep-alive must be physical 3E to 0x7A (default is functional
    `C1 33 F1 3E`, which the ECU ignores after a 0x7A init) and must fire every 1.0 s (default ~2.9 s is longer than
    the ECU's 2 s idle timeout).
  - `ATH1` — show header + checksum so the script can check length, source address and checksum itself.
- **Cannot:** anything requiring bit-exact control of the init waveform or inter-byte timing beyond the ELM's
  settings, sub-10 ms latency, or reliable flash work. For those use a wired FTDI K-line cable (§7).

---

## 2. Exact link sequence

Wire bytes (what the ECU sees). `CS` = sum of all preceding bytes of the frame, mod 256.

```
1. 5-baud init on K-line, address 0x7A           (ELM: ATSP4 + ATIIA 7A, triggered by the first request)
     ECU → 55 D0 8F     tester → 70     ECU → 85
2. StartDiagnosticSession 0xC0
     tester → 82 7A F1 10 C0 CS(=0xBD)
     ECU    → 82 F1 7A 50 C0 CS
3. ECU identification (sanity check before logging)
     tester → 82 7A F1 21 81 CS          ECU → 95 F1 7A 61 81 <19 bytes "X7LLSRAHH6H01438"+3> CS
4. Poll loop, round-robin over the configured LIDs, e.g.
     tester → 82 7A F1 21 A2 CS          ECU → 94 F1 7A 61 A2 <18 bytes> CS
     tester → 82 7A F1 21 A4 CS          ECU → 92 F1 7A 61 A4 <16 bytes> CS
     tester → 82 7A F1 21 AA CS          ECU → 8E F1 7A 61 AA <12 bytes> CS
5. If the loop pauses > ~1 s: TesterPresent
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
ATSP4         ISO 14230-4, 5-baud init         (ATSP5 = fast init, try only if 5-baud fails)
ATIIA7A       init address 0x7A
ATKW0         don't check key bytes
ATSH827AF1    physical header
ATWM817AF13E  keep-alive = physical TesterPresent
ATSW32        keep-alive period 50 × 20 ms = 1.0 s
ATST32        response timeout 50 × 4 ms = 200 ms  (ATAT1 adaptive on top)
10C0 1        → bus init happens here; expect "BUS INIT: ...OK" then "82F17A50C0xx"
2181 1        → ECU ID
21A2 1 / 21A4 1 / ...   poll
```

The trailing ` 1` tells the ELM327 (v1.3+) to return after **one** response instead of waiting out ATST for more —
roughly halves the cycle time. Configurable in the script if a clone chokes on it.

**Session choice.** Session sub-functions are `C0, B0, A0, 80` (table 0x1117F4 index 0..3); the session mask is
`1 << index`. Live LIDs have access `0x0F` (all four). The engineering LIDs 0x90–0x97 (raw ADC words, raw crank
period, NVM counters) have access **`0x08` = bit 3 = session `0x80`** (derived from the table order — **[CAR]**:
`10 80`, then `21 95`). `10 80` is refused unless `kline_proto_flags.0` is set, which the 0x7A 5-baud init does.
The session handler only sets the mask — no other side effect (checked in `kwp_svc_session_control` 0x122C1E).
NRC on a refused session is `7F 10 11`; on a refused LID `7F 21 12` (bad range) / `7F 21 22` (wrong session).

---

## 3. Decode table

Response = `61 <LID> d0 d1 …`; offsets below are into `d`. Word variables come out **high byte first** (the scatter
list reads `E445` then `E444`, and the C167 is little-endian, so this is big-endian on the wire). Confidence: H/M/L.

### LID 0xA2 — main sensor block (18 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 0,1 | FD6C, FD6D | status word FD6C (lo, hi) | bit5 idle switch, bit6 WOT, bit15 A/C request | flags | M |
| 2,3 | FD6E, FD6F | status word FD6E (immo/condition flags) | raw | — | — |
| 4 | FD7A | status (bit7 = speed valid) | raw | — | M |
| 5,6 | FD91, FDDB | DTC status bytes | raw | — | — |
| 7,8 | E445:E444 | engine speed (filtered, 32 ms) | `d7·256 + d8` | rpm | H |
| 9 | E26F | MAP (raw ADC/4) | `round(x·92/256) + 10` | kPa | H formula / **[CAR]** sensor |
| 10 | E270 | throttle | `x·100/255` | % | H |
| 11 | E15E | upstream O2 (B1S1, control) | `x·0.009766` | V | H |
| 12 | E15D | downstream O2 (B1S2, cat monitor) | `x·0.009766` | V | H |
| 13 | E226 | coolant | `0.625·x − 40` | °C | M-H |
| 14 | E227 | intake air | `0.625·x − 40` | °C | M-H |
| 15 | E280 | battery (hi byte of V·2048) | `x / 8` | V | M |
| 16 | E3AF | unnamed | raw | — | **[CAR]** |
| 17 | E0EC | ext-module duty/position (unused?) | raw | — | L |

### LID 0xA3 — vehicle block (14 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 0..8 | FD6C FD6D FD6E FD6F FD7A FD90 FDDA FD93 FDDD | status/DTC bytes | raw | — | — |
| 9,10 | E445:E444 | rpm | `d9·256 + d10` | rpm | H |
| 11 | E281 | vehicle speed | `x` | km/h | M (≈5295 pulses/km **[CAR]**) |
| 12 | E078 | A/C torque estimate | raw | — | M |
| 13 | E2CE | A/C pressure index /2 (pin 18, ch10) | `V_pin = 0.180 + 0.01314·(2x)` | V | M |

### LID 0xA4 — fuel / ignition (16 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 0..9 | FD71 FD72 FD73 FD6E FD6F FD7C FD7D FD7E FD92 FDDC | status bytes | raw | — | — |
| 10,11 | E445:E444 | rpm | word | rpm | H |
| 12 | E3D9 | unnamed (fuel-path) | raw | — | **[CAR]** |
| 13,14 | E533:E532 | injector pulse width (common) | `(d13·256 + d14) · 0.004` | ms | H (excl. dead-time F762) |
| 15 | E0FB | final spark advance, cyl index 0 (after knock retard) | `0.375·x − 23` | °BTDC | H step / M offset ±1° **[CAR]** |

### LID 0xA6 — lambda (17 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 10,11 | E445:E444 | rpm | word | rpm | H |
| 12 | E3D9 | unnamed | raw | — | — |
| 13 | E0C5 | ignition transient operand | raw | — | L |
| 14 | E31D | unnamed | raw | — | — |
| 15 | E15E | O2 up | `x·0.009766` | V | H |
| 16 | E15D | O2 down | `x·0.009766` | V | H |

### LID 0xA7 — idle (17 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 10,11 | E445:E444 | rpm | word | rpm | H |
| 14,15 | E3AD:E3AC | idle target | `d14·256 + d15` | rpm | M |
| 16 | E22D | gauge thermal-warning level | 0..3 | — | L |

### LID 0xA9 — wide sensor block (24 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 0,1 | E445:E444 | rpm | word | rpm | H |
| 2 | E280 | battery | `x/8` | V | M |
| 3 | E26F | MAP | `round(x·92/256)+10` | kPa | H/**[CAR]** |
| 4 | E270 | throttle | `x·100/255` | % | H |
| 5 | E226 | coolant | `0.625x − 40` | °C | M-H |
| 6 | E227 | IAT | `0.625x − 40` | °C | M-H |
| 7 | E15E | O2 up | `x·0.009766` | V | H |
| 8 | E15D | O2 down | `x·0.009766` | V | H |
| 9 | E281 | speed | `x` | km/h | M |
| 10 | E6C1 | TPS closed-position learn (raw/4) | raw | — | H |
| 11 | E7F8 | 255 − baro (learned MAP byte at key-on) | baro kPa = `round((255−x)·92/256)+10` | kPa | M |
| 12 | E3AF | unnamed | raw | — | — |
| 13 | E12B | knock-related (retard limit / limp max) | raw | — | L **[CAR]** |
| 14..23 | E7C5..E7CC | sensor/fuel adaptives (5 words, hi-lo) | raw | — | L |

### LID 0xAA — adaptives / trims (12 bytes)

| off | RAM | name | formula | unit | conf |
| --- | --- | --- | --- | --- | --- |
| 0,1 | E445:E444 | rpm | word | rpm | H |
| 2 | E3D9 | unnamed | raw | — | — |
| 3 | E7E0 | lambda adaptive, additive | `x − 128` (128 = neutral) | counts | M |
| 4 | E7E1 | lambda adaptive, multiplicative | `(x − 128)·100/128` | % | M |
| 5,6 | E533:E532 | injector pulse | `word·0.004` | ms | H |
| 7 | E0FB | spark advance | `0.375x − 23` | °BTDC | H/M |
| 8..11 | E0C5 E31D E36F E36E | unnamed / fuel-rate filter (E36E) | raw | — | L |

### Other LIDs worth knowing

| LID | what | use |
| --- | --- | --- |
| 0x81 | app ID, 19 ASCII-ish bytes (`X7LLSRAHH6H01438…`) | identify the ECU before logging |
| 0x80 | 24-byte cal ID field | identify the calibration |
| 0xAF | DTC status words live/confirmed/pending | watch faults appear during a pull |
| 0xAB | idle adaptive (E7CF), idle target | idle tuning |
| 0x94 | (session 0x80) raw VSS period F8B2, 180° period, sync status | km/h = 169984/F8B2 check |
| 0x95/0x96 | (session 0x80) **raw ADC words** ch15→ch4 and ch3→ch0, big-endian; mask `& 0x3FF` (C167 ADDAT keeps the channel number in bits 12-15) | sensor voltage = (raw & 0x3FF)·5/1023 — best for MAP calibration and the pin-18 arm signal |

**Not exposed by any static LID:** per-cylinder advance E0FC–E0FE (only cyl index 0, E0FB), per-cylinder knock retard
E12C[k], dwell F912, lambda controller E3D6, VE factor, calculated load E09E (only via OBD PID 04). DDLI (`2C E1`, then
`21 E1`) could expose arbitrary RAM but the address windows are **all 0xFF in this calibration** — locked. So for
nitrous work the knock-retard picture is "E0FB vs expected map value", not per-cylinder.

---

## 4. Polling-rate ceiling

Per request at 10400 Bd (≈0.96 ms/byte): request 6 bytes ≈ 6 ms, ECU P2 response gap (≈ 25–50 ms, set by the
30 ms constant class), response 22–30 bytes ≈ 21–29 ms, plus ELM327 processing and **Bluetooth SPP latency
(typically 15–40 ms per round trip)**.

| setup | per frame | one LID | three LIDs round-robin |
| --- | --- | --- | --- |
| wired FTDI K-line, own timing | ~60–70 ms | ~14–16 Hz | ~5 Hz each |
| ELM327 USB, `… 1` response count | ~75–90 ms | ~11–13 Hz | ~4 Hz each |
| **ELM327 Bluetooth** | ~90–130 ms | **~8–11 Hz** | **~3 Hz each** |
| ELM327 without the ` 1` suffix | + ATST (200 ms) | ~3–4 Hz | ~1 Hz each |

Recommendation for a nitrous pull: poll **only 0xA4** (rpm + injector ms + advance) or alternate **0xA2 / 0xA4**.
0xA2 + 0xA4 + 0xAA together cover rpm, MAP, TPS, ECT, IAT, both O2, battery, injector, advance and trims at ~3 Hz each.
Use the minimum LID set the question needs; RPM is in every block so every row is time-aligned against rpm.

---

## 5. Risks and limits

1. **Clone ELM327s.** The most likely failure is not the ECU but the adapter: no `ATIIA`, no `ATAL`, truncated long
   frames, or broken 5-baud init. Symptom: `?` after an AT command, `BUS INIT: ...ERROR`, or responses cut at 7 data
   bytes. Fallbacks in order: try `ATSP5` (fast init); reduce to the short LIDs (0xAA = 12 B, 0xA4 = 16 B); buy a
   PIC18F25K80-based clone or use a wired FTDI KKL cable with your own timing.
2. **ELM length handling.** If an adapter does not fill the format-byte length, set the header per request
   (`ATSH 82 7A F1` for 2-byte requests, `ATSH 81 7A F1` for 1-byte ones) — the script only sends 2-byte requests,
   except TesterPresent which goes through `ATWM`.
3. **Identifier/scale trust.** The LID map was dumped directly from table 0x111840 of this image (high). If the car's
   ECU runs different software (not S110140011A / cal 8200488276), the map may differ: **check LID 0x81 / 0x80 first**
   and compare with this image's strings. The script prints them.
4. **Unscaled cells.** E3AF, E0EC, E3D9, E0C5, E31D, E36E/F, E391, E685/3/4, E22D, E12B are logged raw; scale them by
   correlation (warm-up, idle, cruise, full-load pull).
5. **MAP kPa** is the ECU's own OBD reporting formula, not a proven sensor transfer — check against a barometer at
   key-on (≈100 kPa ↔ raw ≈ 250) and a hand vacuum pump [CAR].
6. **Spark zero point** ±1° (−23 vs −24) [CAR, timing light].
7. **O2 front/rear**: code proves E15E controls (front) and E15D monitors (rear); which physical sensor is wired where
   is a continuity check [CAR].
8. **Generic OBD**: may not answer at all (cal 0x033C.0 = 0) — irrelevant to this logger, which uses the enhanced path.
9. **Never** send from a logger: `30` (IO control), `31/32` (routines), `3B` (write data), `3D` (write memory), `14`
   (clear codes), `11` (reset), `2C` (DDLI). The script has a whitelist and refuses anything except `10`, `21`, `3E`,
   `82`.
10. **Engine-off ECU.** Key on, engine off: rpm = 0 and many values static — good for the MAP/baro check. The init
    happens fine with the engine stopped.

---

## 6. First-run checklist on the car

1. Pair the ELM327, note the outgoing COM port (Windows: Bluetooth settings → More Bluetooth options → COM Ports).
2. Key on, engine off. Run `python -I logger.py --port COM5 --probe`. Expect: ELM version string, `BUS INIT ... OK`,
   `50 C0`, the LID 0x81 ID string, one decoded line of each LID.
3. If init fails: `--init fast`; if `10 C0` is refused, `--session A0` / `B0` / `80`.
4. Check sanity: coolant ≈ ambient on a cold engine, IAT ≈ ambient, battery ≈ 12.x V, MAP ≈ 95–102 kPa, TPS ~0–5 %
   closed and rises with the pedal.
5. Start the engine, `python -I logger.py --port COM5 --lids A2,A4` — rpm should match the dash.
6. Only then trust a logged pull.

---

## 7. Dumper / reflasher path (high-level only)

Nothing in this section is implemented; it records what the RE implies so the later work starts from the right place.

- **Hardware:** a **wired USB K-line cable** (FTDI FT232R + L9637/MC33290 "KKL") or a bench bootstrap programmer —
  **never Bluetooth** for any write (dropouts mid-write can brick the ECU).
- **Order of operations:** (1) **full backup read first** (256 KB, including the EEPROM-emulation area 0x4000–0x7FFF
  that holds the immobilizer data); (2) verify the read twice and keep copies; (3) build the modified image (cal change
  or the 0x12B954 retard patch, `projects/nitrous/PATCH_RETARD.md`) with cal 0x7FF2 kept in 0xF0..0xFE; (4) **bench-test on a spare ECU**
  (K-line answers, LID 0xA2 sane, no new DTCs; ideally a crank/cam simulator); (5) only then the car.
- **Read path:** the application has no ReadMemoryByAddress and the DDLI windows are locked, so the application
  cannot be dumped over K-line. Options: C167 bootstrap loader on the bench (BSL pin, ASC0), or a commercial tool with
  EMS3132 support.
- **Boot-loader KWP services involved** (boot table 0x36A): `27` SecurityAccess, `34` RequestDownload, `35`
  RequestUpload, `36`-class transfer (0xEDA), `31` checksum routine (CRC-16/A001, signature `'MT'`), `3D`, `3E`, `82`.
  Flash program/erase targets an AM29F200 via handler 0x115C.
- **Security access — purpose and I/O only:** in the boot loader, `27 81` (request seed) returns a 4-byte seed;
  `27 FD <key>` sends a key that the loader compares with its own computed value; on success the loader enters the
  programming state (`boot_mode_flag` 0xFC19 = 0x20) and accepts download/upload/erase. The key computation is
  **deliberately not documented or derived here**; use a tool that legitimately supports the ECU, or the bench
  bootstrap path, which does not involve it.
- **Never** write the boot block (0x0000–0x3FFF) or the EEPROM-emulation area unless restoring the car's own backup.
