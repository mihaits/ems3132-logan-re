# Immobilizer — E3 (EMS3132, Dacia Logan K7M, S110140023A "E3")

Read-only static analysis of the owner's own ECU image
(`firmware/extracted/logan16_S110140023A_E3_full.bin`). Functional documentation at the
purpose / inputs / outputs level only (quarantine boundary): **no frame bit-algorithm listing,
no stored-code value, no bypass.** For the mechanism in full detail see the E2 document
`../../e2/subsys/immo_full.md`; the E3 code is the E2 code relocated, so this file records the
**E3 addresses, flag words and calibration offsets** and the points directly re-verified in the
E3 image, and points at the E2 document for the rest.

Addresses are mapped program addresses (`0x1xxxxx`) or RAM/SFR (`0xExxx` / `0xFxxx`); "cal
0xNNNN" is a calibration offset. Confidence tagged per claim. E3 flag words are shifted relative
to E2 (`../../../../re/e3/port/bit_map.tsv`); the RAM NVM block (0xE780 region) and the EEPROM
record offsets are unchanged.

---

## 0. Summary

The ECU receives a fixed code from the Renault/Dacia **UCH** body computer over a single wire
(ECU port **P2.10**, timed-sampled by CAPCOM channel **CC27**), software-decodes a serial bit
frame, and compares the received code against a code **learned and stored** in the
flash-emulated EEPROM. On a match it sets an "authorized" state held in three redundant forms,
guarded by an integrity check. While **not** authorized the engine-run state machine is held
before the run phase and the fuel-pump-enable latch is never set, so the engine cannot run.
The immobilizer is **active** in this image (option cal **0x013E** bit 5 = 0). The ECU never
reads the key transponder; it only validates the code the UCH sends. (high)

The E3 immobilizer is the E2 design relocated. The engine-run gate `0x129302` is **byte-identical
to E2 `0x1296FC` after address translation** (252/252 instructions, `fdiff`), and the input
sampler, the authorize/lock setters, the integrity check and the gate readers were each
re-verified in the E3 image (below).

---

## 1. Input line and sampler  *(confidence: high)*

`immo_line_sample_isr` **0x116CDE** (CC27 ISR, register bank 0xFAF6):
- reads **P2.10** (`bmov r0.0, 0xFFC0.0xA` — bit 10 of port P2) and shifts it into the sample
  register **0xF8B8** (E2: 0xF89C);
- reloads **CC27 (0xFE76) += 0x401** each entry → fixed sample interval (timed software
  sampling, not a UART);
- after 8 samples maintains the task-pending / overrun bits (`0xFD04.A`, `0xFD00.A`, `0xFD02.A`)
  that schedule the decoder.

So the immo line is read exactly as in E2: one wire, one bit per sample, majority-filtered in
the decoder. (Decoder internals: E2 doc §3; not restated here.)

---

## 2. Decode / compare / learn / state machine  *(ported from E2, confidence med)*

Same function set as E2, relocated. E3 addresses (names `../names/immo_full.json`):

| Function | E3 | role (see E2 doc) |
|---|---|---|
| `immo_frame_decode` | 0x1213A8 | assemble the received code from the sample stream |
| `immo_get_bit` | 0x121D74 | 3-sample majority vote → one bit |
| `immo_rx_repeat_check` | 0x121DA8 | repeat-count / stability |
| `immo_state_machine` | 0x1211C4 | handshake → compare driver (task `immo_periodic_task` 0x13951C) |
| `immo_compare_dispatch` | 0x121A72 | sub-selector into compare/learn |
| `immo_learn_compare` | 0x121A96 | learn (two identical receptions) / compare |
| `immo_compare_step2/3` | 0x121B2C / 0x121BEC | guard/stop handling |
| `immo_finalize` | 0x121C52 | latch result |
| `immo_key_on_manager` | 0x12186A | key-on sequencing, virgin/relearn, key counter |
| `immo_eep_write_records` | 0x121E5A | persist discrete records |

**Learn and virgin behaviour (from E2, applies to E3):** a code is learned only after **two
consecutive identical receptions**; sentinel/degenerate values are refused; "virgin" EEPROM
status wipes the stored code and relearns on the next key-on; "error" status does the same and
raises a fault telltale. The live P2.10/CC27 handshake and compare run on **every** key-on.
(Re-verifying the E3 decode line-by-line was not done; confidence med, ported by address match.)

---

## 3. Authorization state and setters  *(confidence: high, re-verified in E3)*

Held redundantly so a single flipped bit cannot force authorization:

| Form | E3 | E2 |
|---|---|---|
| run-time "immo OK" flag | **`immo_flags` 0xFD0E bit 4** | 0xFD0E bit 4 (0x10) |
| plain authorize flag | **`engine_authorize_flags` 0xFDFC bit 0** | 0xFDFC bit 0 |
| status-word copy | **`immo_status_word` 0xFD6A bit 10** (0x400) | 0xFD6E bit 0x400 |
| coded mirror | **0xE7A0 / 0xE7A1** = {1,2} locked, {2,3} authorized | same RAM |
| coded mirror (flag 2) | 0xE7A2 / 0xE7A3 | same RAM |

- `immo_is_ok_runtime` **0x1213A0**: returns `immo_flags.4` — the flag the engine code consumes.
- `immo_set_authorized` **0x121C80**: `bset FD0E.4`, `bset FDFC.0`, `E7A0=2 / E7A1=3`,
  `bset FD6A.A`, `bset FD0E.0`.
- `immo_set_locked` **0x121C96**: clears those, `E7A0=1 / E7A1=2`, `clr FD6A.A`, `E795=0`
  (key count).
- `immo_authorize_integrity_check` **0x1215E0**: checks `E7A0 = FDFC.0 + 1`, `E7A1 = E7A0 + 1`
  and the `E7A2/E7A3` pair against `FDFC.1`. Any mismatch returns a fault. The coded mirror and
  the plain flag must agree, so the authorize flag cannot be forced by flipping one bit.

---

## 4. Readers of the authorize state  *(confidence: high, re-verified in E3)*

Readers of `immo_is_ok_runtime` 0x1213A0 (`immo_flags.4`) in the E3 image:

| Reader | E3 | purpose |
|---|---|---|
| `engine_run_gate` | 0x129302 | the live engine-run / fuel-pump gate (§5) |
| `crank_run_inhibit_code` | 0x129B84 | overrun/cut control byte (part of `fuel_cut_logic`) |
| `load_map_update` | 0x13BAD2 | load/map path |
| `caseD_3` | 0x12C93C | start-path case |
| `immo_lamp_driver` | 0x128274 | immobilizer telltale (§6) |

The KWP getter `immo_is_authorized` **0x11FED4** reads `FDFC.0` (or the immo-disabled mirror
`0xE798.0`) and feeds **diagnostics only** (`immo_kwp_status_*` 0x11FD8E / 0x11FDEE / 0x11FE0A,
`immo_kwp_comm_status` 0x11FD54). The live engine gate is `immo_flags.4`, not this getter — same
split as E2.

---

## 5. What is inhibited on failure  *(confidence: high)*

`engine_run_gate` **0x129302** (byte-identical to E2 0x1296FC) calls `immo_is_ok_runtime`
0x1213A0; when immobilizer is active and not authorized the run block is skipped:

- the run/pump latch **`immo_status_word` 0xFD6A bit 15** (0x8000) is **never set**
  (`jb 0xFD6A.F` / `bset 0xFD6A.F` at 0x129422/0x12942E, then `calls 0x12C5D8` → fuel-pump
  prime/run). No authorization → the pump is never enabled → no rail pressure.
- the crank state machine does not advance to the run phase.
- `crank_run_inhibit_code` 0x129B84 writes the overrun/cut byte differently when not authorized.

This is a **positive-enable** design: nothing is actively "cut"; the pump-enable latch and the
crank→run transition are only reached on authorization. There is no single "immo cut" branch.
(This is a security property of the firmware, recorded here for completeness; it is not a repair
or defeat procedure.)

The E3 fuel path records the same thing from the other side: `../../../../re/e3/subsys/fuel.md` §4 lists
"immobilizer not authorised" among the conditions that force fuel to zero.

---

## 6. Warning lamp  *(confidence: med)*

`immo_lamp_driver` **0x128274** (E2 `FUN_128658`): when immobilizer is active and
`immo_flags.4` says not authorized, and engine speed is in a calibrated window, it blinks the
immobilizer telltale-request bit; otherwise a steady request. A separate fault telltale is
raised on EEPROM-error relearn (§2). The request bit is assembled into the dash-lamp outputs by
the output/telltale cluster; the exact physical pin was not isolated (as in E2).

---

## 7. Stored data and NVM  *(confidence: high for layout, med for E3 records)*

The learned code and its one's-complement, the code/key counter and the disabled-mode mirrors
live in the shared 32-byte RAM block at **0xE780**, snapshotted to the flash-emulated EEPROM by
the normal group-A save. The immobilizer-owned bytes are **0xE795–0xE79D** (count, aux,
disabled-mode mirror, **code 0xE79A**, **complement 0xE79C**); the surrounding bytes belong to
the NVM checksum, the idle stepper and another adaptation subsystem — see E2 doc §1 for the
field-by-field decode (RAM layout is unchanged in E3).

The discrete EEPROM record area (key-counter seed and its mirror) is at file **0x41F4–0x41FB**,
the same offsets as E2; in the E3 image these records read **0xFFFF (virgin)**
(`../ledger/explained_port_immo.tsv`). The stored-code bytes themselves are **not reproduced
here** (quarantine boundary). The byte ledger accounts for the immobilizer bytes via
`../ledger/` (run `ledger.py --ver e3 --with-quarantine`).

---

## 8. Calibration (immo)  *(confidence: high for the option byte)*

| Item | E3 | note |
|---|---|---|
| master option byte | **cal 0x013E** = 0x10 | **bit 5 = 0 → immobilizer active** |
| sentinel / reference constants (virgin, reject, relearn seed, min-bit threshold) | E3 offsets not uniquely matched by the port (`../port/not_ported_immo_full.tsv`) | present and read by the code; the E2 values are in the E2 doc §4; the E3 offsets need a direct trace to pin down |

---

## 9. Relationship to the UCH and to key pairing  *(factual)*

- The ECU validates a code **received from the UCH**; it does not read the key transponder. Key
  learning is a UCH function and is **not** in this firmware (the UCH is a separate module, not
  in this repo).
- The ECU pairs with the UCH: a virgin ECU learns the code it receives (two stable receptions)
  and locks to it; thereafter it requires that code on every key-on.
- The 4-digit immobilizer security code is **not** stored or checked in this ECU firmware — the
  ECU only performs the code match. (Consistent with the security code being a UCH-side item.)

---

## 10. Donor-ECU / own-unit repair feasibility  *(factual, owner's own unit)*

As in E2 (E2 doc §9): the engine-run inhibit is cleanly identified — the engine runs only when
`immo_flags.4` is set (authorized) or the immobilizer is disabled by calibration (cal 0x013E
bit 5 = 1, which is **not** the case here). A replacement ECU for this car must learn/match this
car's UCH and pass the live P2.10/CC27 handshake on every start; a stored code alone is not
sufficient because the handshake re-runs each key-on. This is the feasibility fact for the
owner's own unit; no step-by-step and no code value is given here.

---

## 11. What was re-verified in E3 vs ported

| Re-verified directly in the E3 image (high) | Ported from E2, not re-verified line-by-line (med) |
|---|---|
| input pin P2.10 / CC27 sampler (0x116CDE) | frame decode / bit algorithm internals |
| runtime gate flag `immo_flags.4` (0x1213A0) | learn stability / sentinel reject exact values |
| authorize/lock setters (0x121C80 / 0x121C96) and coded mirror | key-counter seed arithmetic |
| integrity check (0x1215E0) | lamp blink window calibration |
| run gate byte-identical to E2 (0x129302, fdiff 252/252) | discrete-record field decode (virgin here) |
| gate readers (fuel/crank/load/lamp) | sentinel/reference cal offsets (not matched) |
| option byte cal 0x013E bit 5 = active | |
