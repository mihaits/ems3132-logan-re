# Diagnostics, communication, boot loader and checksums (EMS3132, E3)

Analysis of the E3 image `logan16_S110140023A_E3_full.bin` (software `S110140023A`), checked against the E2 image
`logan16_S110140011A_E2_full.bin`. Prefixes: `boot_`, `kline_`/`asc0_`, `kwp_`, `obd_`/`diag_`, `dtc_`, `crc16_`,
`cks_`, `ccp_`.

Confidence is marked per claim. Boot addresses `0x0000-0x3FFF` are file offsets = run-time addresses (segment 0).
Program addresses are written `0x11xxxx-0x13xxxx` (file = addr − 0x100000). "cal 0xNNNN" = calibration offset
(file 0x8000 + off, run-time 0x108000 + off). RAM/SFR are 16-bit.

Function-level detail: boot `re/e3/fn_docs/b00.md`-`b03.md`, application KWP `b16.md`, OBD `b17.md`/`b18.md`,
CCP `b15.md`, DTC engine `b29.md`/`b30.md`. Exact wire layouts and the identifier map: `questions/q_kwp_app.md`.

**E3 in one line:** the boot block is the E2 boot block with three code changes (reset self-test, RAM-download
window, one K-line time-out reload) and new data (CRC stamps, ID strings, programming records); the application
diagnostics keep the E2 KWP service set and add OBD Mode 07, a rewritten Mode 06, PIDs 0x30/0x31, a pending-DTC
list and a CCP 2.1 calibration slave on a second CAN node. (high)

---

## 1. Boot block (0x0000-0x3FFF)

The E3 boot block differs from E2 in 973 bytes: code only at 0x12C6-0x12C9, 0x1A06-0x1D75 and 0x23BE-0x23F9;
everything else is data at 0x3D76-0x3FFE. Every boot-internal address and boot RAM address is the same as in E2.
(high, byte comparison)

### 1.1 Reset and the decision to start the application (high)

`boot_reset_entry` 0x19F4 (reset vector, boot vector 0 = `JMPS 0x0019F4`):

| Step | E3 behaviour | Evidence |
| --- | --- | --- |
| Hardware variant | reads RP0H (0xF108) bits 1-2 (CSSEL strap): `RP0H & 6 ≠ 0` = variant A, `= 0` = variant B (PSW.USR0 set as flag) | 0x1A06-0x1A6A |
| Bus set-up | variant A: BUSCON0-4 = 0x44AF/0x84AF/0x048F/0x84BF/0x84BF; variant B: 0x45AF/0x85AF/0x052F/0x85BF/0x85BF + XPERCON = 0x0C03; both: SYSCON 0xE20E, ADDRSEL1 0x1406, ADDRSEL2/3/4 0x8000 | high (values), med (variant meaning) |
| Stack | STKOV 0xFB7A, STKUN = SP = 0xFC16, `einit` | |
| GPR test | r0-r15 pattern test, endless loop (watchdog reset) on failure | 0x1B20 |
| SYSCON check | `srst` if (SYSCON ^ 0xE206) & 0xFF87 ≠ 0 | |
| RAM tests | internal RAM 0xF626-0xFDF8 (bit 1), external RAM 0xE000-0xE77E (bit 2), variant B also 0xC000-0xD7FE (bit 2); each range is left zeroed | 0x1B46-0x1BA2 |
| Byte-lane tests | 0xEF00-0xEFFF (bit 4), variant B also 0xEE00-0xEEFF (bit 10) | 0x1B72-0x1BB4 |
| Result | `boot_reset_selftest_status` 0xFCA8 = r15 (bit 0 WDT reset, 1 internal RAM, 2 external RAM, 4 byte lanes, 10 variant-B lanes); `jmpa boot_decide` | 0x1BB6-0x1BDC |

External RAM 0xE780-0xEFFF (apart from the 0xEF00 line test cells) is not cleared, so the NV mirror 0xE780-0xE7FF
survives a warm reset. (high)

`boot_decide` 0x19C2 → `boot_check_programmed` 0x2C54 reads **cal 0x7FF2** (0x10FFF2):

| cal 0x7FF2 | Return | Action |
| --- | --- | --- |
| 0xF0..0xFE | 0 | `boot_mode_flag` 0xFC19 = 0x10, far jump (`far_call_trampoline` 0x33DC) to `[0x110416]` = **0x11858E `init_main`** |
| < 0xF0 | 0xFF | 0xFC19 = 0x30, `boot_main_loop` 0x323E |
| 0xFF | 1 | same as above |

E3 cal 0x7FF2 = 0xF0. cal 0x7FF2 is the only start gate: no checksum is verified before the application starts.
(high) The life cycle of the byte: cleared to 0x00 before the calibration is erased (0x7E0, 0x1368), set to 0xF0
only by `boot_mark_programmed` 0x7BC after a verified download and programming-record write. (high)

`boot_mode_flag` 0xFC19: 0x10 application, 0x20 seed issued / programming session, 0x30 boot loop. (high)

### 1.2 Boot / reprogramming loop (high)

`boot_main_loop` 0x323E (never returns):

| Item | Detail |
| --- | --- |
| Set-up | FD06.4 = 1 ("running in the boot loop"), T1 at 4 µs (`boot_t1_init` 0x3384), **P6.6 = 1 (main relay held)**, ADC AN13 started, fc78 = 0, K-line I/O set-up 0x1D78/0x1DA6 |
| 1 ms tick | T1 − 0xFCA0 > 250: 0xFC96++ (ms counter), `boot_adc_key_sample` 0x3396 (AN13 average of 8 → 0xFC6E) |
| K-line event | FD00.11 → `kline_init_sm` 0x1E0C |
| 4 ms | `kline_init_tick` 0x1DF2 |
| 8 ms | WDTCON = 0xF101 + SRVWDT; `kwp_sa_delay_tick` 0x3230; key-off logic: AN13 average < 0x8E → release P6.6 and wait, SRST when the key returns |
| ASC0 | S0RIC/S0TIC polled; `trap #0x2B` / `trap #0x2A` enter `asc0_rx_isr` / `asc0_tx_isr` |
| Every pass | `cks_bg_verify_step` 0x2810 (background CRC checker, §4) |

The same loop is entered from the application when a tester requests a seed (`kwp_security_request_seed` 0xB02 in
application mode, §3.3). (high)

### 1.3 Boot export table 0x200 (application → boot) (high)

Fifteen far pointers {offset, segment 0} at 0x202 + 4k (byte-identical to E2); E3 readers:

| Slot | Target | E3 application reader |
| --- | --- | --- |
| 0x202 | 0x323E `boot_main_loop` | none |
| 0x206 | 0x2810 `cks_bg_verify_step` | `os_scheduler_loop` 0x118428 (read at 0x118578), idle path |
| 0x20A | 0x269C flash sector erase | `flash_erase_page` 0x13EA52 (read at 0x13EA5E); new: 0x11CDCC (CCP store, §6) |
| 0x20E | 0x24CC flash program | `flash_program_copy` 0x13EA1E; new: 0x11CF88, 0x11D0D4 (CCP store) |
| 0x212 | 0x1E0C `kline_init_sm` | `os_task11_kline` 0x11BD72 |
| 0x216 | 0x1DF2 `kline_init_tick` | 0x11BD84 (from the 4 ms hook `os_hook_task9_ph0` 0x13E8B8) |
| 0x21A | 0x1D78 `kline_io_setup` | `init_main` (at 0x1185EC) |
| 0x21E | 0x1DA6 `kline_io_setup2` | power-on hook 0x13E870 (at 0x13E87C) |
| 0x222 | 0x3230 `kwp_sa_delay_tick` | 0x13E8CE (8 ms hook) |
| 0x226, 0x22A | 0x33D0 `rets` | none |
| 0x22E | 0x2BD2 `crc16_a001` | `nvm_write_snapshot` 0x119368 / `nvm_read_snapshot` 0x119898 (7 sites) |
| 0x232, 0x236 | 0x33D2 (write 0 to far byte, return 0) | none |
| 0x23A | 0x3F28 (erased flash) | none |

The protected flash services run only when 0xFCD0..0xFCD3 hold an arming pattern (0xFCD0 ∈ {0x53, 0x65},
0xFCD1 ∈ {0xAC, 0x96}, 0xFCD2/0xFCD3 = 0xF0/0x5A); 0x2E70 executes `srst` if 0xFCD2/0xFCD3 are not F0/5A after a
write. (high)

### 1.4 Boot → application call-back tables (high)

The boot code reads two far-pointer tables in the application header (fixed addresses, DPP1 = 0x44). Targets
are E3 values:

| Entry | Address | E3 target | Use |
| --- | --- | --- | --- |
| 0x110416 [0] | 0x110416 | 0x11858E `init_main` | application entry |
| [1] / [2] | 0x11041A / 0x11041E | 0x121FCE / 0x121FD8 | K-line hooks: address-0x33 frame / response done |
| [3] / [4] / [5] | 0x110422 / 0x110426 / 0x11042A | 0x123860 `obd_service_dispatch` / 0x12383E `obd_svc_session_abort` / 0x123922 `obd_resp_continue` | OBD (address 0x33) path |
| [6] | 0x11042E | 0x12A1C8 | memory-check result report (faults 0x36/0x37/0x38) |
| [7] | 0x110432 | 0x1239AC `obd_svc_stopcomm_clear` | stopCommunication hook |
| [8] | 0x110436 | 0x12FFF6 (`rets`) | unused |
| CRC pointers | 0x11043A / 0x11043E / 0x110442 / 0x11045E / 0x110462 | 0x110010 / 0x110070 / 0x003FE6 / **0x10F7F0** / 0x10805A | program table / program init word / boot init word / calibration table / calibration init word (§4) |
| 0x110472 [0] | 0x110472 | 0x121F18 | session start (0xE6BE = 1, clear FD06.6) |
| [1] | 0x110476 | 0x121F6E | **application KWP dispatcher** |
| [2] | 0x11047A | 0x121FB6 | session end |
| [3] | 0x11047E | 0x12208E (`rets`) | post-response |
| [4] | 0x110482 | 0x122090 | LID 0x80 ident fill |
| [5] | 0x110486 | 0x118650 `hw_outputs_safe_state` | outputs safe before hand-over to the boot loop |
| [6] | 0x11048A | 0x121FF8 | K-line hook, application has more to send |
| [7..9] | 0x11048E.. | 0x12FFF6 (`rets`) | unused |
| [10] / [11] | 0x11049A / 0x11049E | 0x11FDCC / 0x11FDD6 | permission gates: LID 0xF0-0xFF, upload 0x35 (quarantined bodies) |
| [12] / [15] | 0x1104A2 / 0x1104AE | 0x11FDEE / 0x11FE0A | permission gates: requestSeed 0x81 / 0xFD |
| [13] / [14] | 0x1104A6 / 0x1104AA | 0x11FE1E / 0x11FE36 | permission gates: routine 0x82 start / result |
| [16..17] | 0x1104B2.. | 0x12FFF8 (`movb RL4,#0; rets`) | unused |

The gates 0x11FDCC, 0x11FDD6, 0x11FDEE, 0x11FE1E, 0x11FE36 have quarantined (immobilizer) bodies: only their role
as permission gates is stated. 0x11FE0A returns 1 when (FD1A.13 or FD1A.14) and FD68.7 (engine running / key on,
med).

---

## 2. K-line / ASC0 driver (high structure, med detail)

ASC0 is the single K-line UART (ISO 9141 / ISO 14230), 10417 Bd (S0BG = 0x2F at 16 MHz). The same boot code serves
boot and application: the application's ASC0 vectors are the boot vectors (0xA8 `JMPS 0x0035AA`, 0xAC
`JMPS 0x003406`). Interrupt handlers run on the private register bank CP = 0xFCD6.

| Dispatcher | State RAM | Table | Entries |
| --- | --- | --- | --- |
| `asc0_rx_isr` 0x3406 | `asc0_rx_state` 0xFC66 (clamp 6) | 0x3BA | [0] 0x3428 line busy, [1] 0x343E store byte, [2] 0x3452 discard (echo), [3] 0x345E first byte, [4] 0x3474 `asc0_rx_hdr`, [5] 0x3504 `asc0_rx_data`, [6] 0x35A8 `ret` |
| `asc0_tx_isr` 0x35AA | `asc0_tx_state` 0xFC67 (clamp 7) | 0x3C8 | [0] 0x35CC to rx, [1] 0x35D4 init done, [2] 0x35EC target 0xF1, [3] 0x3600 source, [4] 0x3626 data, [5] 0x363A checksum, [6] 0x3646 frame done, [7] 0x3670 `ret` |

Frame handling (high):
- **Header** (`asc0_rx_hdr`, rx state 4): 3-byte sliding window ending in source **0xF1**. Format byte: length in
  bits 0-5 (1..63, no separate length byte); physical mode needs `fmt & 0xC0 = 0x80`; when the link was opened with
  address 0x33 (FDFE.2) it needs `fmt & 0xC0 = 0xC0` and target 0x33. Inter-byte gap ≥ 30 ms (0x33 mode) or
  ≥ 200 ms restarts the header search.
- **Data** (`asc0_rx_data`, rx state 5): bytes go to the shared buffer from **0xFC1D** (SID first), length in 0xFC5C;
  trailing checksum = sum of all bytes. Target check: 0x33 in OBD mode, else 0x7A (or 0xFF broadcast when FDFE.1).
  Good frame: FD06.13 (request ready), FD06.5 = broadcast, receiver off for turnaround, K-line task event.
- **Response**: `kline_init_sm` state 14 writes the format byte `0x80 | len`, then tx states send 0xF1, the source
  (0x7A, or 0xFC6A in OBD mode), the data from 0xFC1D and the checksum; tx state 6 re-enables reception.

### 2.1 K-line link state machine `kline_init_sm` 0x1E0C (high)

State `kline_init_state` 0xFC5D (0..15, jump table 0x39A). Called on K-line events (FD00.11, task 11 in the
application) and by `kline_init_tick` 0x1DF2 every 4 ms when the delay counter 0xFC64 expires.

| State | Function |
| --- | --- |
| 0-3 | idle detection, then **5-baud address reception** on P3.11 (RXD0) and P3.7 (both must agree): 200 ms bits, majority of 3 samples. Accepted: 0x7A → FDFE.0, 0xFA → FDFE.1, 0x33 → FDFE.2 (application mode only), other bit-7 even-parity addresses → state 9. A line that returns high within 200 ms aborts, so ISO 14230 fast init (25 ms wake-up) is not accepted. |
| 4-7 | sync 0x55, KB1 = 0xD0 (0xE9 for address 0x33), KB2 = 0x8F, expect ~KB2 = 0x70 from the tester |
| 8 | open session: address 0x33 → session time-out 5.12 s and hook 0x110426; else time-out 256 ms and `kwp_session_start_hook` 0x400; send ~address (0x85 for 0x7A, 0xCC for 0x33); FDFE.3 = session open |
| 9-12 | secondary handshake for "other" addresses (purpose low) |
| 13 | session: time-out reload; on a frame: address 0x33 → hooks 0x110422/0x11041A; else `kwp_dispatch_request` 0x416 |
| 14 | start response (format byte) |
| 15 | response sent: stopCommunication → hooks and `kline_session_end` 0x244A; more to send (FD06.7) → reload time-out and re-arm; pending post-response job (FD06.9) → `kwp_post_response_hook` 0x452 |

Session time-out: 0xFC63 (outer, 0x14) × 64 × 4 ms = 5.12 s (`kwp_p3_timeout_tick` 0x249E). In the boot loop every
session end (time-out or stopCommunication) goes through 0x43A → 0x5EE, which zeroes 0xE7A0-0xE7BF and
0xFDFC-0xFDFF and executes `srst`. (high)

**E3 change (high):** in state 15 E3 reloads the session time-out (fc63 = 0x14, fc62 = 0x3F) **before** the address
test when FD06.7 is set (0x23BE-0x23F9), so long multi-frame OBD (address 0x33) responses also restart the
5.12 s time-out. E2 reloaded it only for non-0x33 sessions.

---

## 3. KWP2000 services in the boot loader (high)

### 3.1 Dispatch (high)

`kwp_dispatch_request` 0x416 → `kwp_boot_service_dispatch` 0x4B8. Two-level table:
- service table **0x36A**: 8 × {u8 SID, u8 entry count, far pointer to sub-table};
- sub-tables **0x27A-0x369**: 6-byte entries {u8 match byte (0xFC1E), u8 flags, u8 required length, u8 0,
  u16 handler}. Flags: b0 boot-loop only (NRC 0x11 in the application), b1 any first byte, b2 pass to the
  application dispatcher [0x110476] when the application runs, b3 no length check (else NRC 0x12 on mismatch).

If the boot dispatcher does not handle the request: in the boot loop NRC 0x11; with the application running the
request goes to the application KWP dispatcher 0x121F6E (§5). With the application running, the boot table still
serves its entries without flag b2 (SID 0x21 LIDs 0x80/0xF0-0xFF, 0x27, 0x31 0x81/0x82, 0x34, 0x35). `kwp_send_neg_resp` 0x46C builds {0x7F, SID, NRC},
length 3. NRCs: 0x11, 0x12, 0x22, 0x33, 0x35.

| SID | Sub-function → handler (flags) | Role |
| --- | --- | --- |
| 0x21 | 0x80 → 0x816; 0xF0-0xFF → 0x89C; 0x9A/0x9B/0x9C (boot only) → 0x9B0; * → 0x135E | LID 0x80 ECU ident (24 B); programming-history records; ID strings (need level 0xFE) |
| 0x27 | 0x81, 0xFD → 0xB02; 0x82, 0xFE (len 6) → 0xBF8 | security access (§3.3) |
| 0x31 | 0x81 → 0xCD4; 0x82 (len 3) → 0xD6A; 0xFA (boot only, len 3) → 0xE06 | flash erase; flash CRC check; run downloaded RAM routine |
| 0x34 | 0x81/0x82 → 0xEDA; 0x83 (len 0x38) → 0xFCA; 0x88 (len 0x0A) → 0x10CA | write ≤ 48 B to flash (CCITT-checked frame); write programming record (sets cal 0x7FF2 = 0xF0); write security parameter word 0x3D72 |
| 0x35 | 0x80 (len 6) → 0x115C | read ≤ 48 B (cal 0x8000-0xFFEF, 0xFFF0-0xFFF7, program 0x10000-0x3FFFF); boot block not readable |
| 0x3D | * → 0x1258 (boot only) | write ≤ 48 B to RAM **0xE000-0xE5CE** (needs level 0xFE) |
| 0x82 | * (len 1) → 0x133C | stopCommunication (FD06.6, response 0xC2) |
| 0x3E | * (len 1) → 0x134E | testerPresent (0x7E) |

**E3 change (high):** `kwp_write_ram` 0x1258 allows RAM up to **0xE5CE** (E2 0xE1FF), so a downloaded RAM routine
may be 0x5CF bytes. This is the only change in the boot KWP handlers.

### 3.2 Post-response jobs (high)

`boot_post_response_action` 0x624 runs the job in 0xFCB2 after the positive response has gone out:
1 = flash erase `boot_job_erase_flash` 0x1368 (calibration 0x8000-0xFFFF and EEPROM-emulation sectors 0x4000-0x7FFF
always, program 0x10000-0x3FFFF when requested; the boot sector is never erased; status 0xFCB0);
2 = `jmps 0x00E014` (run the RAM routine validated by 0xE06); 3 = clear FD06.8 (hand-over done).

### 3.3 Security access (function level only)

The algorithm is not documented, by project rule. Purpose, inputs and outputs:

| Function | Purpose | Inputs | Outputs |
| --- | --- | --- | --- |
| `kwp_security_request_seed` 0xB02 | requestSeed, levels 0x81 and 0xFD | link opened with address 0x7A (FDFE.0), no seed outstanding (FD0A.0), delay timer 0xFCA6 = 0, application permission gate [0x1104A2]/[0x1104AE] when the application runs; boot-sector constant 0x3DA2/0x3DA3 and word 0x3D72 | response {0x67, level, 4 seed bytes} in 0xFC1D.., FD0A.0/.6, 0xFC19 = 0x20; in application mode: outputs safe (0x118650), FD06.8, enter `boot_main_loop` |
| `kwp_security_send_key` 0xBF8 | sendKey, levels 0x82 and 0xFE | FD0A.0, key 0xFC1F-0xFC22 | success: FD0A.1 (level 0x82: flash erase/write/read) or FD0A.8 (level 0xFE: ID strings, RAM download/execute), {0x67, level}; failure: NRC 0x35, cal 0x7FF0 programmed to 0x00 (persistent), delay 0xFCA6 = 1250 × 8 ms ≈ 10 s |
| `kwp_get_seed` 0x13F2, key helpers 0x1476-0x19C0 | seed generation and expected-key computation / comparison | as above | internal RAM only |

There is no SID 0x27 in the application service table: a seed request always moves the ECU into the boot loop.
In E3 cal 0x7FF0 = 0xFF (no failed key recorded) and the constant 0x3DA2/0x3DA3 differs from E2 (value not
reproduced). (high)

### 3.4 RAM routine download (high)

SID 0x3D writes the routine into 0xE000-0xE5CE; `kwp_checksum_routine` 0xE06 (`31 FA 00`, level 0xFE) checks the
RAM header: 'M','T' at 0xE012/0xE013 (else NRC 0x40), CRC-16/A001 with init = word 0xE012 over
[far ptr 0xE004 .. word 0xE008], compared with word 0xE000 (else NRC 0x22); on a match it schedules job 2
(jump to 0xE014). (high)

---

## 4. Checksums / CRC (high)

### 4.1 CRC primitives in the boot block

| Function | Algorithm | Users |
| --- | --- | --- |
| `crc16_a001` 0x2BD2 | CRC-16, reflected poly 0xA001, `crc(init, far ptr, len)` (init 0 = CRC-16/ARC) | 0xE06, key helpers, **application NVM code through export 0x22E** |
| `crc16_a001_byte` 0x2C22 | one byte into an accumulator word at a near RAM pointer (r14) | `cks_bg_verify_step` |
| `crc16_ccitt` 0x6CC | reflected poly 0x8408, init 0xFFFF, no final XOR (X.25), near pointer, ≤ 255 bytes | boot download frames (residue 0xF0B8 = frame good), upload response |

New in the E3 application (not boot): a CRC-16/CCITT table (poly 0x1021, init 0xFFFF) at 0x1112B0 for CCP
BUILD_CHKSUM (§6). (high)

### 4.2 Background flash CRC checker `cks_bg_verify_step` 0x2810 (high)

One byte per call, three chained CRC-16/A001 checks. It runs every boot-loop pass and in the application from the
scheduler idle path (export 0x206). Request/status word 0xFC78:

| Check | Start bit | Running | Result bits | Accumulator | Stamp (E3, recomputed, match) | E2 |
| --- | --- | --- | --- | --- | --- | --- |
| Boot block 0x0000-0x36BD | 0x1000 | 0x0800 | 0x2400 pass / 0x2000 fail | 0xFC7C | 0x3EF4 = **0x3229**, init word 0x3FE6 "A0" | 0x2716 |
| Program 0x110210-0x11FFFF, 0x120000-**0x12FFFB**, 0x130000-0x13FFFF | 0x0080 | 0x0040 | 0x0120 pass / 0x0100 fail | 0xFC7A | 0x110010 = **0xBDFB**, init word 0x110070 "43" = 0x3334 | 0x2FBA, 2nd range to 0x12FFFF, init "F0" |
| Calibration 0x10805E-**0x10F7DF** | 0x0004 | 0x0002 | 0x0009 pass / 0x0008 fail | 0xFC7E | descriptor **cal 0x77F0** = {0x7E7B, 1, 0x10805E, 0x10F7DF}, init cal 0x005A "43" | descriptor cal 0x7FE0 {0xF5FF, .., 0x10FFCF} |

Who starts it:
- tester routine `31 82 00` (`kwp_routine82_mem_check` 0xD6A) writes fc78 = 0x80; `boot_mem_check_result` 0x652
  chains the calibration stage; result `31 82 01` → 1 running, 2 pass, 4 calibration bad, 8 program bad;
- the application: `dtc2_cycle_maturation` 0x129C66 (run from `os_worker_list_a` 0x12C3CA, the power-on /
  re-init list, med) writes fc78 = 0x1000 at 0x129C8E; the report call-back 0x12A1C8 chains
  0x80 and 0x04 and reports faults 0x38 (boot), 0x37 (program), 0x36 (calibration) through 0x129EE4.
  **New in E3:** 0x12A1C8 ignores the calibration result when FD56.2 is set (hardware variant B, §7).

The CRCs do **not** block start-up (only cal 0x7FF2 does), but a patched image with stale stamps sets faults
0x36/0x37 and fails a tester's routine 0x82. In E3 the calibration CRC ends at 0x10F7DF, so cal 0x77E0-0x7FFF
(including 0x7FF0/0x7FF2) is outside it. The 4-byte constant `9B CA DB 00` at cal 0x77DC (last bytes of the
CRC range), 0x11DFFC and 0x13FFFC has no reader (block-end marker, low; see gaps/g_prog12.md §6). (high)

Mode 09 INFOTYPE 06 (CVN) returns the calibration accumulator 0xFC7E once the calibration check is complete
(0xFC78 bit 3), i.e. the calibration CRC (0x7E7B for this image, med). (§5.3)

Reference loop (matches the firmware):
```python
def crc16_a001(data, init=0x0000):
    c = init
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c   # stamps: boot init 0x3041, program/cal init 0x3334 (E3)
# crc16_ccitt (boot): same loop, poly 0x8408, init 0xFFFF
```

---

## 5. Application-side diagnostics (high)

### 5.1 How requests reach the application (high)

The running application services the K-line through task 11 (`os_task11_kline` 0x11BD72 → boot `kline_init_sm`
via export 0x212) and the 4 ms hook (export 0x216). Physical (0x7A) requests that the boot dispatcher does not handle
go to the application KWP dispatcher **0x121F6E** (call-back 0x110476); functional address-0x33 requests go to
`obd_service_dispatch` **0x123860** (call-back 0x110422). Both build the response in place in 0xFC1D.., length
0xFC5C. (high)

### 5.2 KWP2000 enhanced services (high)

Service table **0x111ADC** (12 × {SID, access, far handler}); unchanged service set, tables moved +0x2E4 from E2:

| SID | Service | Handler (E3) | Access |
| --- | --- | --- | --- |
| 0x10 | StartDiagnosticSession (0x80/0xA0/0xB0/0xC0) | 0x122324 | 0x0F |
| 0x11 | ECUReset | 0x122D3A | 0x0F |
| 0x14 | ClearDiagnosticInformation | 0x122CAE | 0x8F |
| 0x21 | ReadDataByLocalIdentifier | 0x12239C | 0x0F |
| 0x2C | DynamicallyDefineLocalIdentifier | 0x1226AE | 0x0F |
| 0x30 | InputOutputControlByLocalIdentifier | 0x122FD6 | 0x4F |
| 0x31 / 0x32 | Start / StopRoutineByLocalIdentifier | 0x122E0C / 0x122F1C | 0x0F |
| 0x3B | WriteDataByLocalIdentifier | 0x122B0C | 0x0F |
| 0x3D | WriteMemoryByAddress | 0x122A2A | 0x4C |
| 0x3E / 0x82 | TesterPresent / StopCommunication | 0x1220E2 / 0x1220BE | 0x8F |

No SecurityAccess, ReadMemoryByAddress or ReadDTCByStatus in the application. Memory windows (0x111D0C: 9 RAM
windows, 0x111D54: 4 flash windows) hold real values, so WriteMemoryByAddress and DDLI 0xE1 work inside them.
Identifier map and wire layouts: `questions/q_kwp_app.md`.

### 5.3 OBD-II / EOBD services (high)

Table **0x111D74**, 9 entries (E2 8): Modes 01, 02, 03, 04, 06, **07 (new)**, 09, plus 0x3E and 0x82. E3 changes:

| Item | E3 | E2 |
| --- | --- | --- |
| Mode 01 PIDs | E2 set + **0x30** (warm-ups since clear, 0xE717) and **0x31** (km since clear, 0xE695:0xE694), not advertised in PID 0x20 | 00-21 |
| Mode 01 PID 01 byte D | readiness incomplete bits from FDD2.14 (catalyst) and FDD4.6 (O2 sensor) masked by cal 0x00DF | FD76.12/.14 |
| Mode 02 | PIDs 03-0D answer NRC 0x12 when no freeze frame is stored (0xE696 = 0) | always answered |
| Mode 04 | also switches the MIL off at once (`obd_mode04_mil_off` 0x1247CE) | |
| Mode 06 | TIDs 00/20/40/60/80 (support), 81 (O2 monitor period), 82 (catalyst), 83 (misfire count), 84 (fuel-system mean lambda with min/max, two frames) | TIDs 00, 01, 02 |
| Mode 07 | pending DTCs from the list 0xE69A (§5.4), 3 per frame | absent |
| Mode 09 | INFOTYPE 00 mask cal 0x00E7 = FC 00 00 00 (01-06); 06 = CVN with automatic retry (pager state 0x11) | mask 30 00 00 00 |
| OBD calibration block | cal 0x00D6-0x00F4 | cal 0x02D6-0x02F7 |

`obd_iso_tx_enable` cal 0x0139 bit 0 = 0 (as E2 cal 0x033C): the auxiliary OBD copy to the CAN application queue
stays off; the K-line response path does not depend on it. (high)

### 5.4 DTC / fault subsystem (high structure, med meanings)

Per-fault tables (fault id 0..0x24, 37 faults): status-word index 0x111178, monitor type 0x1111C2 (0x80 counter,
0x40 memory, 0x2x sample-now), external id 0x11119D, bit mask **0x1124D0** (E2 0x1121E6), debounce configuration
cal **0x1843** (3 B per fault; E2 0x1905), P-code table cal **0x2E7A** (E2 0x2912), MIL mask cal **0x2EC4** (E2
0x295C). Status words: live `dtc_status_array` **0xFD98/9A/9C/9E** (E2 0xFD9C/9E/A0/A2), stored 0xFDE4/E8/EC/F0,
MIL-request page 0xFDE6/EA/EE/F2.

| Function | E3 | Role |
| --- | --- | --- |
| `dtc_report_fault` | 0x134AFC | central report entry from the monitors; **E3:** calls `dtc_pending_add` 0x13573E on a new live bit |
| `dtc_monitor` | 0x134964 | end-of-cycle engine (run once per drive cycle at key-off via `os_worker_list_b` 0x12C4AC, med); **E3:** prunes the pending list, counts warm-ups 0xE717, readiness-force counter 0xE741 (inert, cal 0x18B6 = 0) |
| `dtc_confirm` / `dtc_update_status` | 0x13533C / 0x1354D8 | confirm (stored bit, MIL request, freeze frame) / heal (counter 0xE722, reload cal 0x18B2 = 37 warm-up cycles) |
| `dtc_update_mil` | 0x134D40 | MIL FD38.15 / FD3A.9 from 0xFDE6 page & cal 0x2EC4 |
| `dtc_get_code` | 0x1356AA | fault id → P-code (misfire ids 0x22/0x23 → P0300-P0304 by FDD4.7-.10) |
| `dtc_count_stored` / `dtc_read_stored_list` | 0x134D7E / 0x134E4A | Mode 01 PID 01 count / Mode 03 pages |
| `dtc_pending_add` / `_prune` / `_read_list` | 0x13573E / 0x1357F8 / 0x134F78 | **new:** pending list 0xE69A[10] codes, count 0xE742, ids 0xE743[3][10] |
| `dtc_mil_distance_counter` | 0x135008 | km with MIL on 0xE68E (PID 0x21); **new:** km since clear 0xE694 (PID 0x31) |
| `dtc_freeze_frame_capture_2` | 0x13559C | OBD freeze frame 0xE690-0xE716, fault id 0xE696, code 0xE692 |
| `dtc_build_active_list` | 0x13486A | clear codes; **E3:** also init mode 2, and clears the new counters and pending list |

A second fault-id space (60 ids, tables 0x111100/0x11113C, engine 0x129DAA/0x129EE4, status words 0xFDDA..) handles
reporting to the Renault-specific blocks, freeze-frame capture `dtc_freeze_frame_capture` 0x11FCB4 and adaptive
clearing (0x129BCE). The full fault list with E3 status bits, MIL and pending eligibility is in
`questions/q_kwp_app.md` §6.4.

**E3 calibration changes that switch the Euro-3 behaviour on (high):** monitor enable mask cal 0x0140 = 0xA2 (O2
sensor, catalyst, misfire monitors on; E2 cal 0x0343 = 0x00); MIL mask cal 0x2EC4 now covers the coded faults
(the E2 mask cal 0x295C covers only fault 28, which has no P-code); debounce byte +0 (cal 0x1843 + 3·id) non-zero for the coded faults
(E2: all 0), which also makes them eligible for the pending list.

---

## 6. CCP 2.1 calibration slave on CAN2 (new in E3)

| Item | E3 | Conf |
| --- | --- | --- |
| CAN2 node | on-chip CAN module 0xEE00, interrupt XP1 (vector 0x41 → 0x11D262), task FDAA.15 0x11BDB4; bit timing 0x4900 (500 kbit/s at 16 MHz, med); CAN1 0xEF00 unchanged | high |
| Message objects | config table 0x110902: object 1 (0xEE10) receive std ID 0x7E8, objects 2-5 transmit 0x7EA-0x7ED (C167 numbering, objects 1-15) (ID decode med) | med |
| CRO / DTO | CRO 0xC09E-0xC0A5 (len 0xC0A6), received by the object-0 call-back 0x11CA40 (sets FD66.3, ledger e3_c); DTO 0xC0A8-0xC0AF sent by `ccp_send_crm` 0x11CAB0 | high |
| Protocol | dispatcher `ccp_cro_process` 0x12007A, jump table 0x111502; station address 0x0001; version 2.1; CONNECT, SET_MTA, DNLOAD(_6), UPLOAD, SHORT_UP, BUILD_CHKSUM (CRC-16/CCITT ≤ 128 B), GET/SELECT_CAL_PAGE, GET/SET_S_STATUS, GET_SEED/UNLOCK, DAQ (6 lists), EXCHANGE_ID, TEST, START_STOP(_ALL), DISCONNECT. No flash programming (PROGRAM, CLEAR_MEMORY, MOVE → error 0x36) | high |
| Memory access | read table 0x11126A (RAM 0xC000-0xDFFF, 0xE000-0xE7FF, 0xF600-0xFDFF, cal, program); write table 0x11124C (0x10FF32-0x10FF35 and the calibration window 0x108000-0x10FFFF, redirected by the calibration-page offset 0xC014/0xC016) | high |
| Resources | CAL 0x01, DAQ 0x02; availability 0xB804 = 3 with FD56.2 (variant B), else 2 (DAQ only); GET_SEED/UNLOCK at purpose level only (seed 0x11EECC, check 0x11EED6 not analysed) | high |
| Store / resume | SET_S_STATUS STORE/RESUME (FD66.7/.8, 0x11CDC2..) writes the DAQ RAM blocks (list 0x1114D4) to flash through boot services 0x20A/0x20E (0x11CDCC, 0x11CF88, 0x11D0D4); resume state NV 0xE642/0xE643 | med |

On a production (variant A) unit CCP offers DAQ only, i.e. measurement but not calibration writes. Whether the
CAN pins are wired on the car is unknown (needs the car). (med)

---

## 7. Hardware variant B (E3, med-low)

`boot_reset_entry` and the new application routine 0x118756 test RP0H bits 1-2. Variant B: different bus timing
and XPERCON, extra RAM 0xC000-0xD7FE and byte lane 0xEE00 tested, FD56.2 set, ADDRSEL2 = 0x1083 (CS2 over
0x108000-0x10FFFF) with a write test of 0x10FFF0/0x10FFFE, the calibration CRC fault suppressed, CCP CAL resource
offered. Reading: a development / calibration-RAM board. A production ECU is expected to be variant A (check
RP0H / the P0H.1-2 strap on the board).

---

## Open questions

- Which hardware variant the car's ECU is (RP0H strap) and whether CAN2 / CCP is wired.
- Meaning of the boot-sector strings 0x3F74 "S120161004A5" and 0x3FE8 "111RE000" (no boot reader).
- Purpose of the `kline_init_sm` state 9-12 path (low).
- Whether a generic OBD scan tool on K-line (address 0x33) gets answers on this build (bench test).

---

## E3 vs E2

| What | E3 address | E2 address | Effect | Conf |
| --- | --- | --- | --- | --- |
| Reset self-test rewritten, hardware variant from RP0H | boot 0x1A06-0x1BDF (+ NOP pad 0x1D24-0x1D75) | 0x1A06-0x1D75 | variant B bus/RAM tests; RAM-test limits now constants (header words 0x110410/0x110414 unused); 0xFCAA no longer written | high |
| Bus set-up variant A | BUSCON4 0x84BF, ADDRSEL2-4 0x8000 | 0x44BF, 0x00C1 | timing / chip-select windows | high (values) |
| RAM download window | `kwp_write_ram` 0x1258 (constant at 0x12C6) | same | end 0xE5CE (E2 0xE1FF) | high |
| K-line state 15 time-out reload | 0x23BE-0x23F9 | same | OBD multi-frame responses restart the 5.12 s time-out | high |
| Boot CRC stamp | 0x3EF4 = 0x3229 | 0x2716 | follows the boot change | high |
| Program CRC | 0x110010 = 0xBDFB, range 2 ends 0x12FFFB, init "43" | 0x2FBA, 0x12FFFF, "F0" | stamp to update when patching | high |
| Calibration CRC descriptor | cal 0x77F0 {0x7E7B, 0x10805E-0x10F7DF}, pointer 0x11045E | cal 0x7FE0 {0xF5FF, ..0x10FFCF} | cal tail 0x77E0-0x7FFF not covered | high |
| Boot data | programming records 0x3D76-0x3DD3 ("FFOIX", "FLINSECOS_"), seed constant 0x3DA2/0x3DA3, ID strings 0x3F50, 0x3F74, 0x3F80 "S110140023A0", 0x3F8C, 0x3F98, 0x3FDA, 0x3FE8 | same addresses | different history / IDs | high |
| Application / calibration IDs (LID 0x9C) | 0x110040 "10086355AA", 0x10804E "10126208AA" | "S120147031A0", "S120146075E0" | | high |
| Boot → application call-backs | 0x110416/0x110472 targets (§1.4) | E2 0x1228C8.. | relocation; unused slots → 0x12FFF6/0x12FFF8 | high |
| Calibration self-test fault suppressed on variant B | 0x12A224 `jb FD56.2` | — | no fault 0x36 on variant B | high |
| New boot flash-service users | 0x11CDCC, 0x11CF88, 0x11D0D4 | E2 `flash_program_copy` 0x13DDE4 | CCP store; E3 `flash_program_copy` is 0x13EA1E | high |
| Application KWP tables | 0x111AD8-0x111D73 | 0x1117F4-0x111A8F | +0x2E4, same contents except LID 0xAA (13 B) and flash window 2 length 0x3F22 (E2 0x2DA2) | high |
| OBD service table | 0x111D74, 9 entries | 0x111A90, 8 | Mode 07 added | high |
| OBD Modes 01/02/04/06/09 | §5.3 | | Euro-3 content | high |
| DTC tables / RAM | mask 0x1124D0, cal 0x1843/0x2E7A/0x2EC4, status 0xFD98.. | 0x1121E6, cal 0x1905/0x2912/0x295C, 0xFD9C.. | relocation; P-code table contents identical | high |
| Pending DTC list, warm-up and distance-since-clear counters | 0x13573E/0x1357F8/0x134F78, 0xE69A/0xE742/0xE743, 0xE717, 0xE694 | — | Euro-3 OBD | high |
| MIL mask, debounce thresholds, monitor enable | cal 0x2EC4, cal 0x1843 byte 0, cal 0x0140 = 0xA2 | MIL mask hits only fault 28 (no code), byte 0 = 0, cal 0x0343 = 0 | E3 lights the MIL and runs the O2/catalyst/misfire monitors | high (data), med (effect) |
| CCP 2.1 slave on CAN2 | 0x120000-0x1211C2, tables 0x111224-0x111501, 0x1108E2-0x11099F | — | measurement (and calibration on variant B) over CAN | high |
| Fatal-reset trap handlers | 0x11D214/0x11D22E/0x11D248 | 0x11BCCA/0x11BCE4/0x11BCFE | relocation | high |

## Corrections to the E2 document

| E2 document said | Correct (E2 and E3) | Source |
| --- | --- | --- |
| rx table 0x3BA starts with 0x23B6; `asc0_rx_hdr` = state 5, `asc0_rx_data` = state 6; tx table starts with 0x35A8 | rx table = {0x3428, 0x343E, 0x3452, 0x345E, 0x3474, 0x3504, 0x35A8}: header = state 4, data = state 5; tx table = {0x35CC .. 0x3670} | b02 0x3406 |
| received bytes go to the download buffer 0x108000 + (addr & 0x3FFF) | received bytes go to 0xFC1D..; `crc16_a001_byte` accumulates through a near RAM pointer | b02 0x3504, 0x2C22 |
| `tp_state_machine` 0x2810 is the transport state machine | 0x2810 is the background flash CRC checker `cks_bg_verify_step` | b02 |
| command table entry = {handler, key, length}; handler list (0x115C flash program/erase, etc.) | entry = {u8 match, u8 flags, u8 length, u8 0, u16 handler}; 0x115C = memory read (SID 0x35), 0xEDA = flash write (SID 0x34 0x81/0x82), 0x1258 = RAM write (SID 0x3D), 0xBF8 = sendKey | b00/b01 |
| SecurityAccess sendKey = sub-function 0xFD | 0x81/0xFD = requestSeed, 0x82/0xFE = sendKey | b00 0xB02/0xBF8 |
| the security-access section described the key computation | removed: security access is documented at purpose/inputs/outputs level only (project boundary) | CLAUDE.md |
| CRC poly 0x9FA7 | reflected poly 0xA001 (CRC-16/ARC family) | b02 0x2BD2 |
| the application uses none of the boot CRC primitives | the NVM code uses `crc16_a001` through export 0x22E; the application starts the background CRC checker (fc78 = 0x1000, E2 0x12A060) | b00 0x200, 0x652 |
| the 0xF80C/0xFFE0 record is a flash-tool stamp, never checked | it is the calibration CRC-16/A001 descriptor {CRC, count, start, end}, init = word cal 0x005A; it is recomputed by the boot checker (tester routine 0x82 and the application self-test, fault 0x36). It does not block start-up | b02 0x2810 |
| `kline_init_sm` is a slow-init/fast-init detector at "0x1D52" | the whole link-layer state machine at 0x1E0C; only 5-baud init is accepted | b01 |
| application KWP read/clear DTC services and the RDLI map not located; 0x21/0x22/0x23 compares are enable conditions | fully mapped (§5, q_kwp_app) | b16-b18 |
| entry to the diagnostic layer is "FUN_12C8A2" | `dtc_monitor` runs from `os_worker_list_b` (E3 0x12C4AC) once per drive cycle at key-off (med) | b29 |
| boot RAM-download window for the RAM routine "0x108000+" | RAM 0xE000-0xE1FF (E2) / 0xE5CE (E3) | b01 0x1258 |
