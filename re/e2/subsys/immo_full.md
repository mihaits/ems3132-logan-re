# Immobilizer — full decode (EMS3132, Dacia Logan K7M, S110140011A "E2")

Read-only static analysis of one firmware image
(`firmware/extracted/logan16_S110140011A_E2_full.bin`). Functional documentation of the
owner's own ECU, for understanding and for the donor-ECU repair-feasibility question in §9.
This file **supersedes the immobilizer section (§3) of `nvm_immo.md`**; the EEPROM/NVM
container (§1–2 of `nvm_immo.md`) is unchanged and still authoritative. Addresses are flash
*file* offsets unless prefixed `0x1xxxxx` (mapped program address) or named as a RAM/SFR
`0xExxx/0xFxxx` location. Confidence tagged per claim.

> **Correction 2026-12-08 (re-traced in code; `re/e2/ERRATA.md` rows "FIRMWARE §11 routines", "names 0x1192B0 …"):**
> this file was written with three NVM routine names swapped. 0x1192B0 (`nvm_restore_all` below) **writes** a
> snapshot; 0x1197E0 (`nvm_save_all` below) **reads** one; 0x137CE8 (`FUN_137ce8`, "shutdown task" below) is the
> **start-up load**, called from `init_engine_sw` before `init_modules_list1`. Read every "restore"/"save"/"shutdown"
> statement below with that swap. The blank-EEPROM → relearn path is traced below, §"Blank EEPROM".
> Also: `immo_comm_state` 0xE34C is the ECU **power state** (1 key on, 2 key off / after-run, 3 shutdown;
> `pwr_state_machine` 0x128BAA), not an immobilizer sub-state. The "state 2" compare loop in §4 runs during after-run
> and maintains `fdfc.0` and the mismatch flag fd0e.0xc; the engine-run flag `immo_flags.0x10` is set only by
> `immo_set_authorized` 0x12247C.

---

## 0. Summary

The ECU receives a fixed code from the Renault/Dacia **UCH** body computer over a single wire
(ECU port **P2.10**, timed-sampled by CAPCOM channel **CC27**), software-decodes a bit frame,
and compares the received code against a code **learned and stored in flash-emulated EEPROM**.
On a match it sets an "authorized" flag held in three redundant forms; a background integrity
check rejects a single flipped bit. While **not** authorized the engine-run state machine is
held before the run phase and the fuel-pump-enable bit is never set, so the engine cannot run.
An RPM-gated blink of a telltale-request bit signals the immobilizer lamp.

In this image: immobilizer is **active** (cal `0x341` bit5 = 0), the stored code is
**0x298D** with complement **0xD672**, and the unit is in the normal learned/authorized steady
state.

---

## 1. The stored secret and its container  *(confidence: high)*

The learned code lives in RAM block **0xE780** (32 bytes), which the NVM layer snapshots to the
flash-emulated EEPROM as part of every full (group-A) save (descriptor `0x111f4e`; see
`nvm_immo.md` §1.3). Block 0xE780 is **not** immobilizer-only — it is a shared 32-byte NVM
block. Byte-for-byte decode of the newest snapshot (bank A, sub-page 0 @ file **0x418e**,
counter 0x1A91):

| RAM | file | bytes | field | owner |
|-----|------|-------|-------|-------|
| e780 | 418e | `d3` | block check byte (low) | NVM checksum (`nv_write_u8_cs 0x13de40`) |
| e781 | 418f | `48` | block check byte (high) → word 0x48D3 | NVM checksum (`nv_write_u16_cs 0x13de58`) |
| e782–e785 | 4190 | `00 00 00 00` | reserved / zero | — |
| e786–e791 | 4194 | `30 31 32 01 02 03 04 05 00 01 02 03` | **idle stepper** learned step positions | CC19 idle actuator (`os_trap48_cc19_init 0x11692a`, `idle_stepper_isr_cc19 0x11698c`) — *not immobilizer* |
| e792–e794 | 41a0 | `00 00 00` | reserved / zero | — |
| **e795** | 41a3 | `00` | **immo key/code count** | `immo_key_on_manager`, `immo_set_locked` |
| **e796** | 41a4 | `00` | immo retry/aux byte | `FUN_121a90`, `FUN_121fcc` |
| **e797** | 41a5 | `00` | immo-**disabled**-mode key count | `FUN_13cc9c` (immo-off branch) |
| **e798** | 41a6 | `01` | immo-**disabled**-mode authorize source (bit0) | `immo_is_authorized 0x124306` |
| **e799** | 41a7 | `00` | (high byte of e798 word) | — |
| **e79a/e79b** | 41a8 | `8d 29` | **learned immobilizer code = 0x298D** | `immo_code_stored` |
| **e79c/e79d** | 41aa | `72 d6` | **one's-complement = 0xD672 = ~0x298D** | `immo_code_stored_inv` |
| e79e/e79f | 41ac | `35 31` | word 0x3135 — *not immobilizer* | `FUN_13c794 / 0x13c7b2` subsystem |

Integrity relation verified: `0x298D = 0010 1001 1000 1101`, `~ = 1101 0110 0111 0010 =
0xD672`. **The immobilizer-owned bytes are e795–e79d** (code count, aux, disabled-mode
mirror, code, complement). e780–e794 and e79e–e79f belong to the NVM checksum, the idle
stepper, and another adaptation subsystem respectively — a correction to the earlier
"immobilizer data block = 32B" note. The code+complement pair (e79a/e79c) is the secret the
UCH handshake is checked against.

### Discrete EEPROM record area (key counter)  *(confidence: med)*

Separate from the 0xE780 block, the immobilizer persists two small records in the
"word + mirror-at-+4" record area at `eep_active_data_ptr` (snapshot base + 0x1f2, file
**0x41f2** in this snapshot). `eep_write_word(value,index)` programs the word at
`ptr + index*2`; `eep_record_present(index)` reports a record valid when the word at
`ptr+index*2` equals its mirror at `ptr+index*2+4` (`0x12260a`). The immo pair:

- **Record A** = word@`ptr+2` (file 0x41f4) / mirror@`ptr+6` (0x41f8) — record-id / timeout
  marker, compared against `immo_eep_record_id` (cal `0x3004` = 0x404E).
- **Record B** = word@`ptr+4` (file 0x41f6) / mirror@`ptr+8` (0x41fa) — key-counter seed; the
  stored key count is derived as `0x11 − leadingzeros(~seed)`.

In this image all four slots read `FF FF` (erased/virgin): the optional key-counter records
are not written in this snapshot. `ptr+0` (file 0x41f2) holds `0F F0` (word 0xF00F), a
non-immobilizer marker written by the generic `eep_write_word` callers at init
(`0x12ae62` etc.). The key counter is **not** part of the run-inhibit decision (§7).

---

## 2. Input line and ISR  *(confidence: high)*

- **`immo_line_sample_isr` (CC27 ISR, `0x116d18`)** reads `P2 & 0x400` (**port P2.10**) and
  shifts that one bit into the 16-bit sample register **`immo_line_sample_reg` (0xf89c)**.
  It reloads `CC27 += 0x401` each entry → fixed sampling interval. The immo line is therefore
  read by **timed software sampling, not a UART**. The ISR also maintains the task-pending /
  overrun bit 0x400 in the OS words (`os_task_pending/os_task_overrun`) to schedule the decoder.

---

## 3. Frame and bit decode  *(confidence: high)*

- **`immo_frame_decode` (`0x121ba4`, task `0x138732`)** runs only while immo is enabled
  (`immo_option_byte & 0x20 == 0`). It consumes `immo_line_sample_reg`, maintains a bit shift
  register `immo_shift_reg (0xe5d8)`, bit count `immo_bit_count (0xe5de)`, bit timer
  `immo_bit_timer (0xe5df)`, and a sub-state `immo_bit_state (0xe5dc)` switch 0..7. It detects
  the start/sync pattern **nine consecutive 1-bits** (`immo_rx_code & 0x1ff == 0x1ff`, state 0
  → state 1), then assembles the payload bits into **`immo_rx_code (0xe5d4)`**. States 2–6 walk
  guard/stop bits and a repeat-count (`0xe5e0/0xe5e1`, ≥4 good bits via `FUN_1225a4`); state 6
  latches completion (`immo_flags |= 4`, and a high-bit flag `immo_flags |= 2`); state 7 is the
  error/abort path. `immo_line_flags (0xfd0c)` carries the per-sample line state.
- **`immo_get_bit` (`0x122570`)** turns 3 line samples into one bit: it rotates the shift
  register left by 3 and takes the top 3 bits; the returned bit is a **majority vote of the 3
  samples** (bit=1 when ≥2 of the 3 sampled levels are high; the decompiled test
  `uVar1 < 5 && uVar1 != 3 → 0` is exactly "≤1 one-bit → 0"). So each transmitted bit is
  sampled three times and majority-filtered — robust against a single noisy sample.

---

## 4. Compare / learn / virgin / relearn  *(confidence: high)*

The periodic driver is **`immo_state_machine` (`0x1219c0`, scheduled task `0x1389e6`)**, which
walks `immo_comm_state (0xe34c)` (1 = handshake, 2 = compare) and calls `FUN_12226e` →
`immo_learn_compare / FUN_122328 / FUN_1223e8` by sub-selector `0xe5d2`. Key-on setup/decision
is in **`immo_key_on_manager` (`0x122066`, called from `0x12c90c`)**. All of it is gated by
`immo_option_byte` (cal `0x341`) bit5: **0 = immobilizer active**.

**The actual code check** (in `immo_state_machine`, state 2, not-yet-authorized): a received
frame is accepted and `immo_flags |= 0x1000` cleared (→ authorize) only when the received word
is complete (`immo_flags & 4`), not flagged (`& 2 == 0`), **not** a reject sentinel, **and**
`immo_rx_code == immo_code_stored (e79a)`. Any mismatch sets `immo_flags |= 0x1000` (fail). On
success it sets `engine_authorize_flags |= 1`, the coded mirror `e7a0=2 / e7a1=3`, and
`immo_status_word |= 0x400`.

**`immo_learn_compare` (`0x122292`)** — learning / double-read:
- Keeps the previous reception in `immo_rx_code_prev (0xe5d6)`; a code is **learned only when two
  consecutive receptions are identical** (stability).
- **Reject list**: a code equal to `immo_sentinel_virgin` (cal `0x3000` = 0x7000),
  `immo_sentinel_reject` (cal `0x3002` = 0x7FFF), `0x7FF0`, or `0` is refused.
- On a stable, legal, not-yet-known code it stores **`immo_code_stored (e79a) = code`** and
  **`immo_code_stored_inv (e79c) = ~code`**, then sets `immo_flags |= 0x400` (learned). The pair
  is later persisted into the 0xE780 NVM block by the normal group-A save, under the
  `65 AC F0 5A` flash unlock.

**Virgin / relearn entry** (`immo_key_on_manager`):
- If the EEPROM status (`eep_status_flags 0xfd58`) shows **virgin (0x2000)** it wipes the stored
  code (`e79a = 0`, `e79c = 0xFFFF`) → relearn.
- If it shows **error (0x4000)** (and `fd48 & 8 == 0`) it additionally raises a fault telltale
  (`fd70 |= 0x10`) and status (`fdf8 |= 1`, `immo_flags |= 1`) and wipes the code → relearn.
- The relearn reference `DAT_00e007` is seeded from `immo_ref_const` (cal `0x3008` word = 0x0375)
  by `immo_state_machine`.

**Blank EEPROM (after a boot-loader erase), traced 2026-12-08 — instruction level, high:**
1. Every `31 81` erase job (boot 0x1368) erases groups 0 and 1; group 1 = sectors 0x4000 + 0x6000 (boot 0x2D1A).
2. Next key-on: `init_main` → `init_engine_sw` → start-up load 0x137CE8 → reader 0x1197E0. Both banks blank →
   `bset fd58.0xe; bset fd58.0xd` (0x119830/0x119832). The start-up load then clears the adaptation block 0xE61E and
   bank B. Then `init_modules_list1` → `immo_key_on_manager` 0x122066.
3. 0x122066, only while cal 0x341 bit5 = 0: `jnb fd58.0xd` not taken → `e79a = 0` (ZEROS), `e79c = 0xFFFF` (ONES), then
   jump past the error branch (0x12208E). The error branch (0x122090: fd58.0xe alone, fd48.3 = 0 → `fd70.4`,
   `fdf8.0`, `fd0e.0`, same wipe) is therefore **not** taken after an erase: no telltale.
4. `immo_state_machine`: 0x121F30 `e79a == 0` → `e5d2 = 1` → `immo_compare_dispatch` 0x12226E → `immo_learn_compare`
   0x122292.
5. 0x122292 stores the code at 0x1222EC/0x1222F6 (`e79a = code`, `e79c = ~code`, `fd0e.0xa`) once two consecutive
   receptions match (`e5d4 == e5d6`) and the code is not cal 0x3000, 0x7FF0 or 0 (cal 0x3002 is refused one step
   earlier, 0x1222B2).
6. **Not authorised on the learn key-on (high).** The engine-run gate is `immo_flags.0x10` (`immo_is_passed`
   0x121B9C, read by the crank/run code 0x1296FC). Only `immo_set_authorized` 0x12247C sets it, and
   `immo_init_reset` 0x121E62 clears it at key-on (0x121E70). On the learn path, phase A calls `immo_set_locked`
   0x122492 (0x1222BA). Phase B stores the code and goes to `immo_finalize` 0x12244E, which sets fd0e.8/.b and, because
   fd0e.a is set, only restarts frame reception (0x12246A). Its other branch (authorise when cal 0x337 bit2 = 1 and
   `e79a == 0`) does not apply after a learn. With fd0e.b set, `immo_state_machine` stops dispatching in key-on state
   (0x1219E0). So that key-on ends locked: the engine cranks but the pump/run latch is never set.
7. **Persisted at key-off (high).** `immo_comm_state` 0xE34C is the **power state**, written only by
   `init_engine_sw` and `pwr_state_machine` 0x128BAA: 1 = key on, 2 = key off / after-run, 3 = shutdown. In state 3,
   if `nv_checksum_check` 0x13DF1C passes (word 0xE780 + byte sum 0xE7C0..0xE7FF = 0x539C), the writer 0x1192B0 writes
   group 0x5F4E. That group is the full descriptor list and includes the 0xE780 block with e79a/e79c; with both banks
   blank it writes the first snapshot at 0x4000. Then `os_power_off`. The checksum holds after a virgin start: the
   virgin branch of the start-up load clears 0xE61E/0xE780/0xE7C0 and calls `nvm_clear_bank_a` 0x13829C →
   `nv_checksum_update` 0x13DF32. Later adaptive writes keep it valid (`nv_write_u8_cs` / `nv_write_u16_cs`), and the
   immobilizer bytes are outside the sum. If RAM survived the flash (fast path), that RAM checksum was already valid.
8. **Next key-on:** the reader loads the snapshot (bit 13 clear, no wipe). From here it is the same state as an
   ECU with a stored code, i.e. the everyday start path the car uses now.

So no "virgin payload" is needed: a blank EEPROM is the virgin state. After a boot-loader flash: **key on and leave
it on for a few seconds (learn), key off and wait until the main relay drops (snapshot written), then key on and
start.** Expect the first key-on not to start.

**Key / code counter** (`immo_key_on_manager`, and `FUN_121e62`): when record B (§1) is present
and valid, the stored seed `S` gives `immo_key_count (e795) = 0x11 − leadingzeros(~S)`
(1 if `S == 0xFFFF`). It is mirrored to `immo_key_count_eep (e642)`, and `immo_key_count_eep` is
saturating-incremented on each learn-pending→done transition. `immo_min_code_bits` (cal `0x3009`
area, byte 0x17) is a minimum-valid-bit threshold used when validating the seed. The counter is
bookkeeping; it does **not** gate the engine.

---

## 5. Authorization state — three redundant forms + anti-tamper  *(confidence: high)*

The "engine authorized" decision is held redundantly so a single flipped RAM bit cannot force
authorization:

1. `engine_authorize_flags (0xfdfc)` — **bit0 = authorized**, bit1 = learn-pending (set by
   `FUN_122250`), bit2 = a disabled-mode flag (`0x13cxxx`).
2. `immo_flags (0xfd0e)` — **bit0x10 = passed/authorized**, bit0 = run-allow, plus the decode
   flags; `immo_status_word (0xfd6e)` bit0x400 = copy of `fdfc.0`.
3. Coded triplet mirrors: `e7a0/e7a1` encode `fdfc.0` as `{a0 = bit0+1, a1 = a0+1}`
   → **locked = {1,2}**, **authorized = {2,3}**. `e7a2/e7a3` encode `fdfc.1` the same way;
   `e7a4/e7a5` (`0x13cxxx`) encode `fdfc.2`.

Setters:
- **`immo_set_authorized` (`0x12247c`)**: `immo_flags |= 0x10 | 1`, `fdfc |= 1`, `e7a0=2 / e7a1=3`,
  `immo_status_word |= 0x400`.
- **`immo_set_locked` (`0x122492`)**: clears those (`immo_flags &= ~0x10 & ~1`, `fdfc &= ~1`,
  `e7a0=1 / e7a1=2`, `immo_status_word &= ~0x400`), `immo_key_count = 0`.

**`immo_authorize_integrity_check` (`0x121ddc`, run from the start-up load `0x137ce8` (export name
`nvm_powerdown_save`; see the correction at the top) and from `0x138210`)**: verifies `a0 = fdfc.0 + 1`, `a1 = a0 + 1`, `a1 − 2 = fdfc.0`,
and the same for `a2/a3` vs `fdfc.1`. Any inconsistency returns a fault (low byte = 1) via PSW.
So the authorize flag **cannot be trivially forced by flipping one bit** — the coded mirror and
the plain flag must agree.

---

## 6. Every reader of the authorize state

| Reader | What it reads | Purpose |
|--------|---------------|---------|
| `immo_is_authorized 0x124306` | `fdfc.0` (or `e798.0` when immo disabled) | getter for **KWP2000 status only** — callers `FUN_1241c0`, `FUN_124220` are diagnostic PID assemblers |
| `FUN_121b9c 0x121b9c` | `immo_flags.0x10` | **the run-time "immo OK" test** — called by `FUN_1296fc`, `FUN_129f7e`, `FUN_128658`, `0x12cb7e`, `load_map_update 0x13af90` |
| `immo_authorize_integrity_check 0x121ddc` | `fdfc`, `e7a0-e7a3` | anti-tamper (§5) |
| `immo_key_on_manager 0x122066` | `fdfc.0/.1` | key-on sequencing, key counter |
| `immo_state_machine 0x1219c0` | `fdfc.0` | compare/authorize transition |
| `FUN_13cc9c / 13cec6 / 13ce10 / 13cf8e` | `fdfc.2`, `e7a4/e7a5` | **immo-disabled** branch key count (`e797`) |
| `FUN_124186 0x124186` | `immo_comm_state`, `immo_status_word.0x8000` | KWP immo-comm status byte |

The split matters: `immo_is_authorized` feeds **diagnostics**, while `FUN_121b9c`
(`immo_flags.0x10`) is what the **fuel/engine** code actually consumes.

---

## 7. What is inhibited on failure  *(confidence: high for the pump/run path)*

The engine-run gate is **`FUN_1296fc`** (os_task9 `0x138780`), the crank/run state machine:

```
bVar7 = (immo enabled) AND (FUN_121b9c() == 0)      // true = NOT authorized → block
...
if (immo disabled) OR (!bVar7) {                     // only when disabled OR authorized:
    ... advance crank state e35c (0x10 sync → 0x30 crank → 0x20 run) ...
    if (immo_status_word.0x8000 == 0 && synced && fd6c.0x80) {
        immo_status_word |= 0x8000;                  // <-- engine-run / pump-enable latch
        FUN_12c9c6();  → FUN_128eac → fuel pump prime/run
    }
}
```

When immobilizer is **active and not authorized** (`bVar7` true), the whole second block is
**skipped**:
- **`immo_status_word (0xfd6e) bit 0x8000` is never set.** That bit is the fuel-pump enable
  latch: `pump_relay_logic (0x128ee8)` energizes the pump (`FUN_128f46(8)`, output bit
  `fd70.0x4000` via `pump_relay_output 0x128e12`) **only if `fd6c.0x80 && immo_status_word.0x8000`**.
  No authorization → **no fuel pump** → no rail pressure.
- The crank state `DAT_00e35c` never advances to the run value **0x20**, so the normal
  run-phase handling (`FUN_129d82`, injection/ignition enable paths keyed off e35c/fd20) is not
  entered.
- `FUN_129f7e` (part of `fuel_cut_logic 0x129a26`) writes the overrun/cut control byte
  `DAT_00e0cf`: **0xCC when authorized, 0xF0 when not** (0x33 when hard-cut by `FUN_12aff2`).

So the failure behavior is a **positive-enable** design: nothing is actively "cut"; rather the
fuel-pump-enable latch and the crank-to-run transition are **only reached on authorization**.
This is cleaner and harder to defeat than a single injector-kill instruction — there is no one
"immo cut" branch to NOP; the enable is woven into the run state machine and the pump logic.

(Note: `engine_authorize_flags.0 / fdfc` and `immo_status_word.0x400` themselves feed only
diagnostics and the integrity check; the live engine gate is `immo_flags.0x10 → FUN_121b9c →
FUN_1296fc → immo_status_word.0x8000`.)

---

## 8. Warning lamp  *(confidence: med)*

**`FUN_128658` (os_task9 `0x138780`)** is the immobilizer-lamp driver. When immo is active and
`FUN_121b9c()` says **not authorized** (`immo_flags.0x10 == 0`) and engine speed `e169` is in a
calibrated window (`DAT_10b00b < e169 < DAT_10b00c`), it **blinks** telltale-request bit
**`DAT_00fd70` bit 0x100**: a down-counter `DAT_00e0c0` reloaded to 0x1F toggles the bit each
time it expires (steady request otherwise). `fd70.0x100` then drives `fd62.2 → fdb0.2`
(`fdb0` is an output-port staging word) when `fd36.0x8000 == 0`. The `fd70` telltale-request
word is also consumed by the output/telltale manager cluster (`FUN_1250a6 0x1250a6`,
`FUN_125bd0`, `lamp_coolant_logic 0x126210`) that assembles the dash-lamp outputs and KWP status
bytes. A separate **fault** telltale `fd70 |= 0x10` is raised on EEPROM-error relearn (§4). The
exact physical pin for `fdb0.2` was not isolated (the `fdb0` → port write is in the output
cluster); the request-bit chain to it is established.

---

## 9. Donor-ECU repair feasibility (owner's own unit)  *(factual)*

The engine-run inhibit **can be cleanly identified**: an engine will only run when
`immo_flags.0x10` is set (authorized) **or** immobilizer is disabled by calibration. Concretely,
for a donor EMS3132 to run this car, one of the following must hold:

1. **Matched + live handshake.** The donor's stored code `e79a` (file +0x1a into its 0xE780 NVM
   snapshot) must equal the code **this car's UCH transmits**, with `e79c = ~e79a`. This is
   necessary but **not sufficient on its own**: the ECU re-runs the live P2.10/CC27 handshake and
   compare (`immo_state_machine`) on **every** key-on, so the donor must still receive and match
   that code each start. Simply copying `0x298D/0xD672` into a donor's flash does not bypass the
   per-start handshake — it only pre-seeds the stored side of the compare.
2. **Relearn (virgin).** A donor whose stored code is a virgin/sentinel value (or whose
   `eep_status_flags` is virgin) will **learn** the code the UCH sends on a stable double-read
   (`immo_learn_compare`), provided the code is not a reject sentinel — i.e. the standard dealer
   "ECU virginize → marry to car" procedure. This is the intended repair path.
3. **Calibration disable.** `immo_option_byte` (cal `0x341`) bit5 (`0x20`) = 1 disables the
   immobilizer entirely; then `FUN_1296fc` takes the `immo disabled` branch unconditionally and
   `immo_is_authorized` returns `e798.0`. This changes a calibration byte, which also alters the
   calibration checksum.

The bytes/flags a donor repair must satisfy are therefore: **the stored code pair `e79a/e79c`**
(must correspond to the car's UCH code, or be virgin to relearn it) and a non-virgin, non-error
`eep_status_flags (fd58)`. The **key-counter records (§1) and the coded mirrors `e7a0-e7a5` are
not independent obstacles** — the mirrors are recomputed from the authorize flag at runtime, and
the key counter is bookkeeping. The anti-tamper check (`immo_authorize_integrity_check`) only
guards against *in-RAM* flag forcing; it does not add a second stored secret.

---

## 10. Calibration items (immo)

| cal off | value (E2) | name | meaning |
|---------|-----------|------|---------|
| 0x0341 | 0x1210 (bit5=0) | `immo_option_byte` | immo option word; **bit5 (0x20)=1 disables immo** (active here) |
| 0x0337 | 0xC504 (bit2=1) | `immo_option2` | secondary immo option, used in finalize |
| 0x3000 | 0x7000 | `immo_sentinel_virgin` | reject/virgin sentinel code |
| 0x3002 | 0x7FFF | `immo_sentinel_reject` | reject sentinel code |
| 0x3004 | 0x404E | `immo_eep_record_id` | immo EEPROM record-id marker |
| 0x3008 | 0x0375 | `immo_ref_const` | relearn reference → `DAT_00e007` |
| 0x3009 | byte 0x03 / 0x300a=0x17 | `immo_min_code_bits` | minimum valid code-bit threshold |

(The NVM descriptor tables are in program flash at `0x111f4e` / `0x111f72`, not the calibration
segment — see `nvm_immo.md` §1.3.)

---

## 11. Residual open questions (narrowed)

- The exact **physical output pin** behind `fdb0.2` (immo lamp) — the request-bit chain
  `fd70.0x100 → fd62.2 → fdb0.2` is firm; the `fdb0`→port instruction is inside the output
  cluster and was not pinned to a pin number.
- `DAT_00e0cf` (fuel overrun/cut byte, 0xCC/0xF0/0x33) is written by `FUN_129f7e` but no reader
  was found in the decompiled set — it is likely consumed by an injection-timing CC-ISR via a
  register-passed pointer the decompiler drops. Not the primary inhibit (the pump/run latch in
  §7 is), so this does not leave an immo byte unexplained.
- The exact symbol timing of the 3-sample encoding (`immo_get_bit`) is majority-of-3; the
  per-symbol pulse widths (bit-timer reloads 0x65, 0xE, step −3) are observed but not tied to a
  microsecond figure.

---

## Appendix: how this decode was made (historical)

The brief the immobilizer pass ran under and its hand-over note, kept as written (paths updated after the quarantine folder was dissolved, 2026-12-08).

### Immobilizer completeness pass — EMS3132 E2 (own ECU, functional documentation)

Run this as its own session, isolated from the synthesis session. Goal: the immobilizer subsystem of this specific
ECU image has **no unexplained bytes and no assumed-and-skipped branches**. This is functional documentation of the
owner's own 20-year-old ECU, for understanding and for a possible donor-ECU repair. Static analysis; read-only.

#### Context
- Image: `firmware/extracted/logan16_S110140011A_E2_full.bin`. Tools: `re/tools/q.py`. Memory map: `re/e2/FIRMWARE.md`.
- Prior partial work: `re/e2/subsys/nvm_immo.md` (record layout, compare/learn functions, enable bit, stored values).
- The main byte-ledger workflow deliberately left the immobilizer bytes in the EEPROM area (file 0x4000-0x7FFF)
  marked only as "immobilizer data block" — finish decoding them here.

#### Do
1. Decode every immobilizer-related byte in the EEPROM-emulation records field by field (which bytes are the stored
   code, its complement/check, the key counter, state/flags, any checksum), referencing the actual values in the image.
2. Document the full mechanism with code evidence and confidence: the input line and its ISR, the frame/bit decode,
   how the received code is validated against the stored one, the learn / virgin / relearn procedure, the key counter,
   the authorization flag(s) and *every* function that reads them, and exactly what is inhibited on failure (which
   injection/fuel/start path, which flag, which instruction) and the warning-lamp output.
3. Note, factually, whether the engine-run inhibit can be cleanly identified (which bytes/flag a donor-ECU repair
   would need to satisfy) — this is the repair-feasibility question for the owner's own unit.

#### Scope limit (the only one)
Document this ECU. Do **not** build or describe a generic tool that reads an arbitrary locked ECU's secret, a packaged
multi-ECU immobilizer-defeat kit, or anything whose purpose is other people's vehicles. Decoding the owner's own stored
code and documenting the check is in scope; a reusable theft/defeat tool is not.

#### Output
`re/e2/subsys/immo_full.md` (supersedes the immobilizer section of `nvm_immo.md`) and `re/e2/names/immo_full.json`
(same format as the other name files). Also write `re/e2/ledger/explained_immo.tsv` (start/end/category/note, file offsets)
so the ledger can account for those bytes. Keep the writing plain and technical.

### Immobilizer completeness pass — DONE

Outputs: `re/e2/subsys/immo_full.md`, `re/e2/names/immo_full.json`, `re/e2/ledger/explained_immo.tsv`.
`immo_full.md` supersedes §3 of `nvm_immo.md`.

Key results (all evidence in immo_full.md):
- Stored code = **0x298D**, complement **0xD672** (= ~code), in RAM e79a/e79c, file +0x1a8 of
  every written EEPROM snapshot; identical and ~-consistent across all 9 written sub-pages.
- Full chain: UCH -> P2.10 / CC27 ISR (0x116d18) -> frame decode (0x121ba4, 9-bit sync, 3-sample
  majority vote 0x122570) -> compare vs e79a in immo_state_machine (0x1219c0) -> authorize.
- Authorize held 3× redundant (fdfc.0, immo_flags.0x10, coded mirrors e7a0/e7a1) + anti-tamper
  (0x121ddc).
- **Engine inhibit (clean):** live gate is immo_flags.0x10 -> FUN_121b9c -> engine_run_gate
  (FUN_1296fc). Not-authorized => crank state e35c never reaches run(0x20) AND the fuel-pump
  enable latch immo_status_word.0x8000 is never set => pump_relay_logic (0x128ee8) never runs the
  pump. Positive-enable design; no single "immo-cut" instruction. KWP getter immo_is_authorized
  (0x124306) is diagnostics-only.
- Warning lamp: fd70.0x100 blinked by immo_lamp_driver (0x128658) when not authorized + rpm in
  window; chain fd70.0x100 -> fd62.2 -> fdb0.2 (physical pin not isolated).

**Correction for the NVM ledger (explained_g_nvm.tsv):** the 32B RAM block 0xE780 is a SHARED
NVM block, NOT an immobilizer-only block. Immo owns only e795-e79d (file 0x41a3-0x41ad per
snapshot). e786-e791 = idle-stepper learned positions (CC19), e780/e781 = block checksum,
e79e/e79f = a 0x13c7xx subsystem value. The nvm ledger lines calling 0x418e-0x41ad
"shared NVM block" (formerly named nvm_immo_block) cover the whole 32-byte block; the immo-owned subset is in explained_immo.tsv.
