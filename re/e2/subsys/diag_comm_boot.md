# Diagnostics, communication, boot loader and checksums (EMS3132)

Analysis of the E2 image `logan16_S110140011A_E2_full.bin`, cross-checked against the E3 image
`logan16_S110140023A_E3_full.bin`. Prefixes: `boot_`, `kline_`/`asc0_`, `kwp_`, `dtc_`, `crc16_`.

Confidence is marked per claim. Addresses are file offsets unless written as `0x11xxxx` (mapped program address,
file = addr − 0x100000) or as a 16-bit RAM/SFR address.

---

## 1. Boot block (0x0000–0x3FFF)

### Reset and the decision to start the application (HIGH)
`boot_reset_entry` (0x19F4, the C167 reset vector) runs stack/RAM/watchdog self-tests, then calls
`boot_decide` (0x19C2):

```
c = boot_check_programmed()          ; FUN_002c54
if c == 0:  fc19 = 0x10; far-jump to application
else:       fc19 = 0x30; boot_main_loop()   ; FUN_00323e
```

`boot_check_programmed` (0x2C54) reads **calibration byte 0x7FF2** (mapped `DAT_10FFF2`):
- `< 0xF0`  → return 0xFF → stay in boot loop
- `== 0xFF` → return 1    → stay in boot loop
- `0xF0..0xFE` → return 0 → run the application

The application jump uses the far-call trampoline `far_call_trampoline` (0x33DC = `push r5; push r4; rets`).
`boot_decide` first loads `r4 = word@0x110416`, `r5 = word@0x110418`; that far pointer is **0x118576**
(the application init entry — matches CONTEXT). So cal 0x7FF2 is the *only* gate that decides boot-vs-app; there
is **no flash checksum self-test that blocks startup** (see §4).

`boot_mode_flag` (RAM 0xFC19): 0x10 = run app, 0x20 = security granted/programming, 0x30 = boot loop.

### Boot / reprogramming loop (HIGH)
`boot_main_loop` (0x323E): enables the watchdog window, sets up ASC0 and port pins, loads cyclic counters
(`0xFC98/9A/9C/9E`), then spins forever:
- on the K-line ms tick it calls `kline_init_tick`/`boot_tick_helper`;
- services `S0RIC`/`S0TIC` by **polling** and calling `asc0_rx_isr`/`asc0_tx_isr` directly (the same code also runs
  as real ASC0 interrupts);
- runs `tp_state_machine` (0x2810) each pass;
- kicks the watchdog (`WDTCON = 0xF101`) and, after a long idle with no valid application, triggers
  `__software_reset()`.

The same loop is re-entered from `kwp_security_access` once programming is granted (see §3).

---

## 2. K-line / ASC0 driver (HIGH structure, MED detail)

ASC0 is the single K-line (ISO 9141 / ISO 14230) UART. Two tiny dispatchers index handler tables in boot flash:

- `asc0_rx_isr` (0x3406): clears `S0RIC`, reads `asc0_rx_state` (RAM 0xFC66, clamped to 6), calls
  `*(word @ 0x3BA + 2*state)`. **rx table @ 0x3BA** (7 entries): `0x23B6 0x3428 0x343E 0x3452 0x345E 0x3474 0x3504`.
- `asc0_tx_isr` (0x35AA): clears `S0TIC`, reads `asc0_tx_state` (RAM 0xFC67, clamped to 7), calls
  `*(word @ 0x3C8 + 2*state)`. **tx table @ 0x3C8** (8 entries): `0x35A8 0x35CC 0x35D4 0x35EC 0x3600 0x3626 0x363A 0x3646`.

Key rx states:
- `asc0_rx_hdr` (0x3474, state 5): reads `S0RBUF`, recognises tester address `0xF1`, parses the KWP2000 **format
  byte** (`&0xC0` == 0x80 physical / 0xC0 with target 0x33) and **length** (`&0x3F`); on a valid header sets
  `fc66 = 6` and stores the length in `0xFC5C`.
- `asc0_rx_data` (0x3504, state 6): stores each received byte to the **download buffer** at
  `0x108000 + (addr & 0x3FFF)`, enforces P2/P3 timeouts (constants 0x1E, 200, 2000 ms via `boot_ms_counter`
  0xFC96 vs `kline_rx_timestamp` 0xFCAC), and on completion toggles `S0CON`/`S0RIC` to turn the line around.

### K-line init / baud detection (HIGH)
`kline_init_sm` (0x1E0C, state in `kline_init_state` 0xFC5D) is the **5-baud slow-init / wake-up** detector.
It bit-bangs the input by sampling `P3.7` on the ms tick, counting bit periods, and matching the key/address bytes
**0x7A ('z')**, **0xFA**, **0x33** (the ISO 9141 init address). It then programs the baud (`S0BG` 1 → 0x2F),
switches ASC0 into UART mode, computes the P2/P3 response timing into `kline_p2_timing` (0xFC64), and sets the
protocol flags `kline_proto_flags` (0xFDFE, ISO9141 vs KWP2000/fast-init). `0xFD0A`/`0xFD06` carry session/mode bits.

---

## 3. KWP2000 services supported in boot mode (HIGH for dispatch/security/checksum, LOW per-handler)

### Command dispatch table (HIGH)
A table at **flash 0x27E** holds 6-byte entries `{ handler_ptr(word), match_key(word), length(word) }`, ~22 entries
through 0x35C. Handlers (all build their error path through `kwp_send_neg_resp`):

| handler | keys | role |
|---|---|---|
| 0x816 / 0x89C | 0xF0–0xFF, 0x19A | read-only: `kwp_rdlid80_ecu_ident` (0x816, LID 0x80) / `kwp_rdlid_prog_history` (0x89C, LIDs 0xF0–0xFF: 48-byte programming records at 0x3D74, no SecurityAccess; record 0's CRC word = seed constant α, FIRMWARE §18 item 13). Was "parameter / EEPROM-page read-write" (ERRATA: gaps/g_boot.md and FIRMWARE §18 items 13-14 rows) |
| 0x9B0 | 0x19B–0x19C | handler_9b0 |
| **0xB02** | 0x82, 0xFE | **SecurityAccess (0x27)** |
| 0xBF8 | 0xFD, 0x0A00 | handler_bf8 |
| 0xCD4 | 0x82 | handler_cd4 |
| 0xD6A | 0x1FA | handler_d6a |
| **0xE06** | 0x0E00 | **checksum RoutineControl** |
| 0xEDA | 0x881, 0x83 | **transferData / download** |
| 0xFCA | 0x88 | handler_fca |
| 0x10CA | 0x0A00 | handler_10ca |
| 0x115C | 0x0A00 | **memory read** `kwp_read_memory` (SID 0x35 sub 0x80, ≤ 48 B, needs FD0A.1; ERRATA: FIRMWARE §13.2 row; used on the car 2026-12-07) |
| 0x1258 | 0x0600 | handler_1258 |

`kwp_send_neg_resp` (0x46C): `fc1d = 0x7F` (negative-response marker), `fc1f = NRC`, `fc5c = 3`. NRCs observed:
0x11 (serviceNotSupported), 0x12 (subFunctionNotSupported), 0x22 (conditionsNotCorrect), 0x40.

### Security access — seed/key (HIGH flow, MED algorithm)
`kwp_security_access` (0xB02), positive response SID **0x67** (= 0x27+0x40):
- `seed = kwp_get_seed(0x13F6)` (FUN_13F2); 4-byte seed.
- **requestSeed** (subfn 0x81): seed path via `kwp_seed_helper` (0x1476, arg 0x3F3F); seed is returned in
  `kwp_resp_byte0..3` (RAM 0xFC1F–0xFC22).
- **sendKey** (subfn 0xFD): `kwp_key_algo` (0x1714) computes the key.
- On success it sets `fc19 = 0x20`, flags `0xFD0A`, and (if no app is present) re-enters `boot_main_loop` with the
  programming bits set — i.e. access-granted → programming mode.

`kwp_key_algo` (0x1714): normalise the seed (arithmetic shift), then select one of **three transforms**
(`kwp_key_xform0/1/2` at 0x194C/0x1900/0x18B4) by `(seed_high_byte) % 3`; run `crc16_a001` **twice** with init
0xFFFF over a 6-byte buffer built by `kwp_key_buf6` (0x33F0); XOR the two results into the key words
`0xFCC6/FCC8/FCCA/FCCC`. Full bit-exact reproduction needs FUN_13F2/1476/194C/1900/18B4/33F0 (left as LOW-confidence
open work).

### Checksum routine (HIGH)
`kwp_checksum_routine` (0xE06), positive response SID **0x71** (= 0x31+0x40, RoutineControl):
1. verify the **'MT'** signature (0x4D,0x54) at RAM 0xE012/0xE013;
2. `crc = crc16_a001(init = word@0xE012, start = *farptr@0xE004, len = (*0xE008 − *0xE004) + 1)`;
3. compare `crc` to the expected word at `0xE000`; equal → positive (sets state 0x71), else **NRC 0x22**; bad
   signature → **NRC 0x40**.

This is tester-driven: the tester supplies the range and the expected CRC, so the ECU checksums whatever block the
tool just programmed. `transferData` (0xEDA) writes payload into the `0x108000+` region and accumulates a block
checksum with `crc16_ccitt`.

---

## 4. Checksums / CRC (HIGH)

Three CRC primitives live in the boot block; the application uses **none** of them:

- `crc16_a001` (0x2BD2) — `crc16(init, ptr, len)`, **poly 0xA001, reflected** (LSB-first). This is CRC-16/ARC with
  init 0x0000 or CRC-16/MODBUS with init 0xFFFF. Used by the checksum RoutineControl and by the key algorithm.
- `crc16_a001_byte` (0x2C22) — the same poly, folding one byte into an accumulator at `0x108000+(addr&0x3FFF)`;
  used per block by `tp_state_machine` during download.
- `crc16_ccitt` (0x6CC) — **poly 0x8408 (reflected CCITT/X.25), init 0xFFFF**, over the download buffer; the K-line
  block checksum.

Both A001 and CCITT routines were re-implemented in Python and reproduce the firmware bit-algorithms exactly.

### The calibration "checksum" record at file 0xF7F0 (MED)
E3 stores a 12-byte record at file **0xF7F0**: `7B 7E | 01 00 | 5E 80 10 00 | DF F7 10 00` =
`{ word0 = 0x7E7B, 0x0001, start = 0x10805E, end = 0x10F7DF }`. E2 has the equivalent record at the end of its
used calibration (file **0xFFE0**): `{ word0 = 0xF5FF, 0x0001, start = 0x10805E, end = 0x10FFCF }`. In both, `start`
is the first real calibration variable (`DAT_10805E`) and `end` tracks the last calibration byte written (the record
sits 0x11 bytes past `end`).

**Verification result:** `word0` is **not** reproducible as `crc16_a001` or `crc16_ccitt`, nor as a byte/word sum,
of `[0x805E, end]`. Solving for the CRC init that *would* yield the stored word gives different inits per image
(E3 → 0x09C1, E2 → 0xDDB3 for A001), so there is no fixed-init firmware CRC behind it. Conclusion: this record is
written by the **external flashing tool** (its own integrity stamp over the programmed calibration); the firmware
neither recomputes nor enforces it at run time.

**Implication for a correction tool.** To edit calibration (0x8000–0xFFFF) and still have the ECU run, the only
hard requirement is keeping **cal 0x7FF2 in 0xF0..0xFE**. If re-flashing through the official K-line/KWP protocol,
the *tester* computes the acceptance CRC with `crc16_a001` (see `kwp_checksum_routine`) over the range it specifies —
so a tool that re-flashes must send the correct A001 CRC for its blocks; a tool that only reads/patches the dump and
writes it back by other means does not need to touch the 0xF7F0 record.

Reference Python (matches the firmware):
```python
def crc16_a001(data, init=0x0000):
    c = init
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c            # init 0x0000 = CRC-16/ARC, 0xFFFF = CRC-16/MODBUS
# crc16_ccitt: identical loop with poly 0x8408 and init 0xFFFF
```

---

## 5. Application-side diagnostics (MED)

### DTC / fault subsystem (HIGH structure)
`dtc_monitor` (0x134504) runs on the scheduler. It walks the 10-entry active-fault index list
`dtc_active_list` (RAM 0xE6B0, filled by `dtc_build_active_list` 0x13444C) and, for each fault id, reads three
parallel attribute tables in program flash:

| table | file | meaning |
|---|---|---|
| 0x111178 | 0x11178 | fault → status-word index (into the `dtc_status_array` at 0xFD9C), values 0..3 |
| 0x1111C2 | 0x111C2 | fault → monitor-type flag byte (tested as `&0xFE` == 0x80 / 0x40; 0x20 = "sample now") |
| 0x1121E6 | 0x121E6 | fault → status **bit mask** (one bit per fault within its status word) |

Fault status lives in the bit words at `dtc_status_array` 0xFD9C/0xFD9E/0xFDA0/0xFDA2 with confirmed/latched copies
at 0xFDE4/0xFDE8/0xFDEC/0xFDF0. `dtc_check_enable_cond` (0x134B84) maps internal enable-condition IDs (0x1E–0x24)
to status-bit tests and returns the result in PSW.C. `dtc_debounce` (0x134AD6), `dtc_confirm` (0x134D60) and
`dtc_update_status` (0x134EFC) implement the set/debounce/latch transitions; `dtc_set_status` (0x1344C8) writes the
array. MIL and freeze-frame handling hang off these status words (not fully traced).

The entry into the application diagnostic layer is `FUN_12C8A2` (the scheduler task that calls `dtc_monitor`).

### Open questions / LOW-confidence
- The DTC code table (Renault DF / ISO P-codes) and the application KWP2000 read/clear-DTC services
  (0x18/0x14/0x17/0x19) are not yet mapped; only the internal fault-status machinery above is understood.
- Application `readDataByLocalIdentifier` (0x21) and its local-id → RAM-variable map are not located; the 0x21/0x22/0x23
  comparisons found in 0x133xxx–0x135xxx are internal enable-condition IDs, not KWP service IDs.
- Application K-line: the boot ASC0 rx/tx code (0x3406/0x35AA) and `crc16_*` are shared; where the running
  application re-arms ASC0 for tester-present/live-data is not yet traced.
- `kwp_get_seed` and the three key transforms need bit-exact decoding before the seed/key can be reproduced.
