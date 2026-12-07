# Non-volatile storage (EEPROM emulation) & immobilizer — EMS3132 (Logan K7M, S110140011A "E2")

Read-only static analysis. Addresses are flash *file* offsets unless prefixed `0x1xxxxx` (mapped
program/cal address) or named as a RAM/SFR `0xExxx/0xFxxx` location. Confidence is tagged per claim.

> **Correction 2026-12-08 (re-traced in code; `re/e2/ERRATA.md` rows "FIRMWARE §11 routines", "names 0x1192B0 …"):**
> this file was written with three NVM routine names swapped. 0x1192B0 (`nvm_restore_all` below) **writes** a
> snapshot; 0x1197E0 (`nvm_save_all` below) **reads** one; 0x137CE8 (`FUN_137ce8`, "shutdown task" below) is the
> **start-up load**, called from `init_engine_sw` before `init_modules_list1`. Read every "restore"/"save"/"shutdown"
> statement below with that swap. The blank-EEPROM → relearn path is traced in `immo_full.md` §"Blank EEPROM".

---

## 1. Flash-emulated EEPROM (file 0x4000–0x7FFF)

### 1.1 Physical layout — two banks of eight 1 KB snapshots  *(confidence: high)*

The 16 KB region is two banks, each eight 1 KB (0x400) sub-pages:

- **Bank A** = 0x4000–0x5FFF, sub-pages 0x4000, 0x4400 … 0x5C00
- **Bank B** = 0x6000–0x7FFF, sub-pages 0x6000, 0x6400 … 0x7C00

Each written sub-page is **one complete snapshot** of all NVM variables, with this frame:

```
+0x000  u32  write counter          (little-endian, monotonically increasing)
+0x004  ...  data blocks (per the descriptor table, see 1.3)
+0x3FC  u32  footer = 0x5CB4A746 - counter   (validity complement)
```

Verified against the image: the footer always equals `0x5CB4A746 − counter` exactly
(e.g. sub-page 0x4000 counter `0x00001A91`, footer `0x5CB48CB5`). The constant's low word
`0xA746` is the symbol `DAT_10a746`; the manager computes the footer as
`0xA746 − counter_lo` / `0x5CB4 − counter_hi` (see `FUN_1192b0`).

**Wear-levelling / ping-pong** *(high)*: the active snapshot is the sub-page with the highest
counter across all 16. New saves are appended to the next blank sub-page of the current bank;
when a bank is full the other bank is erased (`FUN_13de18`) and reused. In this image bank B is
full (counters 0x1A89…0x1A90 across its 8 sub-pages) and bank A has just been started
(sub-page 0 only, counter 0x1A91 = newest overall). Per-sub-page "blank" status is cached in RAM
arrays `DAT_00f6e4[8]` (bank A) and `DAT_00f6ec[8]` (bank B): 0xFF = blank/erased, 0x00 = written.

### 1.2 Core routines  *(confidence: high unless noted)*

| Addr | Role |
|------|------|
| `0x119c62` | `eep_page_is_blank(base,len)` — returns 1 if every byte of the region is 0xFF |
| `0x119cac` | `eep_scan_pages` — fills `f6e4[]`/`f6ec[]` blank-status, finds the newest valid sub-page |
| `0x119c28` | `eep_find_newest(status_ptr,8)` — index of newest written sub-page in a bank |
| `0x1192b0` | export name `nvm_restore_all`; **actually the snapshot writer** (builds a snapshot and programs it to the next sub-page; with both banks blank it writes at 0x4000) |
| `0x1197e0` | export name `nvm_save_all`; **actually the snapshot reader** (newest snapshot → RAM; both banks blank → fd58 bits 13 + 14 at 0x119830) |
| `0x13dde4` | `flash_program_copy(dst,dst_hi,src,len)` — program `len` bytes into flash |
| `0x13de18` | `flash_erase_page(base,hi)` — erase a sub-page/bank |
| `0x13e12e` | `flash_crc_accumulate(acc,addr,hi,len)` — running checksum over a block |
| `0x13e134` | far flash-read helper (register-passed args, lost by decompiler) |
| `0x119bac` | `eep_write_word(index)` — write one 16-bit record into the active snapshot (used by immo) |
| `0x12260a` | `eep_record_present(index)` — record valid if word == its mirror copy at +4 |

**Flash write unlock** *(high)*: before any programming the code stores the magic
`65 AC F0 5A` into `DAT_00fcd0..fcd3` (0xFCD0) and clears it afterward (`FUN_119bac`,
`FUN_122066`). This is the software gate that enables the flash-program primitive.

### 1.3 What is stored — the descriptor table  *(confidence: high)*

`nvm_restore_all`/`nvm_save_all` are driven by a descriptor table of 6-byte entries
`{u16 ram_addr, u16 reserved(0), u16 length}` terminated by a zero word. Two groups exist
(selected by the pointer passed in r12):

- **Group A** (ptr `0x5f4e` → program flash `0x111f4e`, file 0x11f4e) — full set, used by
  `nvm_restore_all` at init and the full save:
  | RAM block | length | contents (see §2) |
  |-----------|--------|-------------------|
  | `0xE61E` | 0x160 (352) | main adaptation block |
  | `0xFDD0` | 0x2A (42)   | internal-RAM block (DTC / counters) |
  | `0xE780` | 0x20 (32)   | **immobilizer block (holds the learned code)** |
  | `0xFDFA` | 0x02        | 1 status word |
  | `0xE7C0` | 0x40 (64)   | sensor/fuel adaptation block |
  Total payload 492 bytes (fits one 1 KB sub-page with header + footer).
- **Group B** (ptr `0x5f72` → `0x111f72`) — subset `{0xE61E/0x160, 0xFDD0/0x2A}`, the
  frequently-changing part, saved first by the power-down path.

The descriptor pointers come from the caller asm (`mov r12,#0x5f4e` in `FUN_12ae62`,
`FUN_128baa`; `mov r12,#0x5f72` / `#0x5f4e` in `FUN_137ce8`). A second, record-style region is
also addressed relative to the active-snapshot pointer `DAT_00f892` via
`eep_write_word`/`eep_record_present` (word + mirror at +4) — this is where the immobilizer code
and key count are persisted as discrete records.

### 1.4 Decoded snapshot (newest sub-page @ file 0x4004)  *(confidence: med–high)*

`0xE780` block (immo) decodes cleanly:
```
offset  e79a = 0x298D   learned immobilizer code
offset  e79c = 0xD672   = ~0x298D  (one's-complement integrity copy)
```
`0xE7C0` block holds sensor adaptations (e.g. `e7c0: a4 01 … 8e 08`, plus a byte run at
`e7e0`). The `0xE61E` 352-byte block holds many learned values written by adaptation modules
across the firmware; individual fields are only partially identified (open question).

---

## 2. RAM copies, update timing & power-down writeback  *(confidence: med)*

The descriptor blocks ARE the live RAM working copies — adaptation code reads/writes the RAM
addresses directly during running, and the NVM layer snapshots them to flash. Examples of
writers into the `0xE61E` block: `FUN_129fc8`/`FUN_12a3e4` (→ e67f), `FUN_12ee8c` (→ e688),
`FUN_134fc0`/`FUN_135090` (→ e6ba), `FUN_1333a6` (→ e706). The `0xE7C0`/`0xE7E0` block is read
by the injection/fuel calc (`FUN_120ed6`, `FUN_1212c4`, `FUN_121610`).

**Save orchestration**: `FUN_137ce8` is the background/shutdown task that calls `nvm_save_all`
twice — first with group B (`0x5f72`, fast subset) then group A (`0x5f4e`, full) — and also runs
the immobilizer authorize-integrity check `FUN_121ddc`. `nvm_restore_all` runs once at init
(`FUN_12ae62`, `FUN_128baa`). Precise ignition-off / main-relay-hold detection that triggers
`FUN_137ce8` was not traced to the pin level (open question), but the design is the usual
"hold main relay after key-off, flush RAM→flash, drop relay".

Status word `DAT_00fd58` carries EEPROM health bits (e.g. 0x1000 "snapshot CRC OK",
0x2000/0x4000 error/virgin, 0x0800 write-range error); the immobilizer consults 0x2000/0x4000
to decide whether to wipe the learned code and relearn.

---

## 3. Immobilizer  *(confidence: high for the mechanism)*

Renault/Dacia topology: a separate **UCH** body computer sends a rolling/fixed code to the ECU
over a dedicated single wire. This firmware receives it on **port pin P2.10**, sampled by
**CAPCOM channel CC27**.

### 3.1 Input line & frame reception  *(confidence: high)*

- **`FUN_116d18` (CC27 ISR)** reads `P2 & 0x400` (**P2.10**) each interrupt and shifts the bit
  into the 16-bit sample register `DAT_00f89c`. CC27 reloads itself (`CC27 += 0x401`) → fixed
  sampling interval. So the immo line is read by timed software sampling, not a UART.
- **`FUN_121ba4` (frame bit-decoder)** consumes `DAT_00f89c`, maintains a shift register
  `DAT_00e5d8`, bit counter `DAT_00e5de`, bit timer `DAT_00e5df`, and a sub-state
  `DAT_00e5dc` (switch 0..7). It detects the start/sync pattern (`& 0x1ff == 0x1ff`, nine 1-bits)
  and assembles the received code word into **`DAT_00e5d4`**. `FUN_122570` decodes 3-sample
  groups into single bits (pulse-width / Manchester-style encoding).
- `DAT_00fd0c` = line/bit-engine flags; `DAT_00fd0e` = immobilizer state flags (central).

### 3.2 Protocol / compare / learn  *(confidence: high)*

Runs as a periodic task (`FUN_1389e6` → `FUN_1219c0`; init/decision in `FUN_122066`, called from
`FUN_12c90c`). All immo logic is gated by calibration option `cal 0x341 bit5 (0x20)`:
**0 = immobilizer active** (its value in this image is `0x1210`, bit5 clear → active).
`cal 0x337 bit2` is a secondary immo option (set here).

- **`FUN_122292` (learn/compare step)**:
  - Double-read stability: keeps previous code in `DAT_00e5d6`; acts only when two consecutive
    receptions match.
  - **Reject list**: a code equal to `cal 0x3000` (=0x7000), `cal 0x3002` (=0x7FFF), `0x7FF0`,
    or `0` is refused (virgin/illegal sentinels).
  - **Learn**: on a stable, legal, not-yet-known code it stores `DAT_00e79a = code` and
    `DAT_00e79c = ~code`, then sets `fd0e |= 0x400` (learned). The pair is later persisted to
    EEPROM via `eep_write_word` (guarded by the 0x65ACF05A unlock).
- **`FUN_122066` (key-on manager)**:
  - If the EEPROM is flagged virgin/error (`fd58` 0x2000/0x4000), it wipes the stored code
    (`e79a=0`, `e79c=0xFFFF`) and enters relearn.
  - Maintains a **key/code count** `DAT_00e795` (= `0x11 − leadingzeros(~code)`), mirrored to
    `DAT_00e642` and persisted; cal `0x3004` (=0x404E) and `0x3009` (=0x17) are the record id and
    minimum-valid-bit threshold.

### 3.3 Authorization, anti-tamper, and what is inhibited  *(confidence: med–high)*

The "engine authorized" decision is held redundantly:

- `DAT_00fdfc` bit0 = authorized, bit1 = learn-pending; copied to `DAT_00fd6e` bit10 (0x400).
- Coded mirror bytes `DAT_00e7a0/e7a1` and `DAT_00e7a2/e7a3` encode the same two bits as
  `{1,2}=locked` / `{2,3}=authorized` triplet relationships.
- **`FUN_12247c`** sets the authorized state (`fd0e|0x10|1`, `fdfc|1`, `fd6e|0x400`,
  `e7a0=2,e7a1=3`); **`FUN_122492`** sets the locked/failed state (clears those, `e7a0=1,e7a1=2`).
- **`FUN_121ddc`** is an **anti-tamper integrity check** (run from the shutdown task and
  `FUN_138210`): it verifies the `e7a0/e7a1/e7a2/e7a3` triplets are mutually consistent with the
  `fdfc` bits and flags a fault if a single RAM bit was flipped — so the authorize flag cannot be
  trivially forced.
- **`FUN_124306`** is the canonical "is authorized" getter: returns `fdfc & 1` when immo is
  enabled, or `DAT_00e798 & 1` when `cal 0x341 bit5` disables immo (then always authorized). It
  feeds the KWP2000 immo-status PIDs (`FUN_1241c0`/`FUN_124220`) and the engine-enable path.

When authorization fails the engine is prevented from running (fuel/injection + start inhibit):
the authorize flag chain (`fdfc.0`/`fd6e.10`/coded `e7a0-a3`) is what the fuel-delivery enable
consumes. The exact injector-driver instruction that gates on this flag was not pinned down with
certainty (open question — see below), but the signal path to it is established.

### 3.4 Warning lamp  *(confidence: low–med)*

Immo status propagates into the status/telltale words `DAT_00fd70`/`DAT_00fd18` handled by the
`0x1250a6`/`0x125bd0`/`0x126210` output-management cluster, which drives the dash telltales and
assembles the KWP status bytes. The specific immo-lamp output bit/pin was not isolated.

---

## 4. Calibration items (immo)

| cal off | value (E2) | meaning |
|---------|-----------|---------|
| 0x0341  | 0x1210 (bit5=0) | immo option byte; **bit5 (0x20)=1 disables immo** |
| 0x0337  | 0xC504 (bit2=1) | secondary immo option |
| 0x3000  | 0x7000 | reject/virgin sentinel code |
| 0x3002  | 0x7FFF | reject sentinel code |
| 0x3004  | 0x404E | immo EEPROM record id |
| 0x3008  | 0x0375 | default/ref constant (→ `DAT_00e007`) |
| 0x3009  | 0x17   | minimum valid code-bit count |

(The two NVM descriptor tables are in **program flash** at `0x111f4e` / `0x111f72`, file
offsets 0x11f4e / 0x11f72 — not in the calibration segment.)

---

## 5. Open questions
- Per-field decode of the 352-byte `0xE61E` adaptation block (idle adapt, lambda trims, knock
  adapt, TPS min) — block boundaries known, individual offsets only partially mapped.
- Exact ignition-off / main-relay-hold detection that triggers `FUN_137ce8` (pin level).
- The precise injector/fuel-pump instruction gated by the authorize flag, and the immo-lamp
  output bit/pin.
- Contents of the `0xFDD0` (42 B) block — likely DTC memory / key-cycle & fault counters
  (written at init by `FUN_11a00a`); odometer/hours not clearly located in this calibration.
- The 3-sample bit encoding in `FUN_122570` (exact symbol timing).
