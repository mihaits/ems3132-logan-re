# Level-2 access → full K-line dump: staged on-car validation

**Goal.** Reach the boot-loader **level-2** grant (`FD0A.8`, `27 FE` sendKey, algo `kwp_key_algo` 0x1714),
then use **`3D` RAM-download (→ 0xE000–0xE1FF) + `31 FA` run** to execute a small reader that dumps the whole
256 KB flash — **including the boot block** `0x0000–0x3FFF` (α `0x3DA2`, β `0x3D72`) and EEPROM-emulation
`0x4000–0x7FFF` — over K-line, without opening the ECU. See `re/e2/FIRMWARE.md` §18 item 14 and
`TOOLING_FEASIBILITY.md` §2 (the "RAM loader" row).

**Only one step writes anything to the ECU: Stage 2 (the level-2 key).** A wrong level-2 key writes the
persistent `0x7FF0` marker + arms the ~10 s delay, same as level-1. The RAM loader itself only *reads* flash
and transmits — it cannot brick (no flash write), and a buggy payload only triggers a recoverable watchdog
reset. So the gating risk is Stage 2, which is why Stage 0 (offline proof) must pass first.

## Stage 0 — prove the level-2 keygen
`ems3132_keygen_lvl2.py` reverses 0x1714 end-to-end.
- **(a) byte-exact trace vs the E2 disasm — DONE 2026-12-07.** All three previously-MED items resolved and the
  code fixed: `normalize()` (the parity-gated 32-bit >>1 with the nested top-bit set, 0x1774/0x1794); the
  transform index = `w1.hi % 3` → xform0/1/2 (the selection compares the remainder to 0/1/2); and the seed word
  order — caller `0x0B02` (0x0b94–0x0b9a) passes `r12=w0=(s2<<8|s3)`, `r13=w1=(s0<<8|s1)` for wire seed
  `[s0,s1,s2,s3]` (a real bug: the first draft had the words reversed). A001 anchor + determinism pass.
- **(b) independent confirmation — STILL OPEN (needs hardware).** Offline tracing can still be wrong, and (a)
  only proves faithfulness to the image, not correctness on the ECU. Capture a genuine level-2 `(seed, key)`
  pair (a CLIP/clone or dealer session doing `27 81`/`27 FE` on any EMS3132) with the logger and confirm
  `key_from_seed(seed)` reproduces that key. One pair confirms it outright and is zero-risk. This is the gate
  for Stage 2.

Do not proceed to Stage 2 until 0(b) passes. Stage 1 and the Stage 3 payload work can proceed in parallel.

## Stage 1 — on-car, NO key, zero risk: reach the boot loop and read the seed
The level-2 seed is the **shared** `get_seed` (0x13F2, α = `0x9DD8` already resolved), so this adds no seed
risk. Steps (reuses the existing `verify_keygen.py --probe` transport):
1. Ignition on, engine off, KKL cable.
2. `27 81` → the ECU drops into the boot loader and returns the 4-byte seed (confirmed behaviour: the relay
   click). Confirm the seed resolves under `0x9DD8` (sanity; identical to level-1).
3. Confirm the **boot-mode service table** answers (e.g. an ID read `21 9A`–`9C`, or that `35`/`3D`/`31`
   sub-functions return `7F …` NRCs rather than silence) — i.e. we are genuinely in the boot loop where the
   level-2 services live. Capture the NRCs.
Deliverable: confirmation we can enter boot mode and get the seed. Tool: extend `verify_keygen.py` with a
`--probe2` that stays in the boot loop and pokes the boot-mode SIDs read-only (no key, SID whitelist
`{0x10,0x21,0x27,0x3E}`).

## Stage 2 — on-car, the one-shot level-2 key (ONLY after Stage 0)
1. In the boot loop, `27 81` → seed; compute key with the **verified** `ems3132_keygen_lvl2.key_from_seed`.
2. Confirm with the owner, then `27 FE <key>` → expect `67 FE` (granted, `FD0A.8` set).
3. If rejected (`7F 27 35`): the marker is written; stop. Re-examine Stage 0.
Same confirm-before-send discipline as level-1. Prefer to have done Stage 0(b) (a captured pair) so this is a
formality, not a gamble.

## Stage 3 — on-car, RAM loader: the full dump (after level-2 granted)
Once `FD0A.8` is set, the boot loader accepts `3D` RAM-download and `31 FA` run.
1. **Build the dumper payload** (≤ 512 bytes, `0xE000–0xE1FF`, C167 assembly):
   - read loop over a tester-supplied `[start,len]` (or the full `0x0000–0x3FFFF`);
   - for each byte, poll `S0TBUF`/`S0TIC` and transmit on ASC0 (the K-line UART) with a trivial frame
     (e.g. raw bytes, or `addr` + byte + running CRC so dropped bytes are detectable);
   - minimal, no stack churn, fits the 0x200-byte window.
   - Prepend the **`'MT'` (0x4D 0x54) header + CRC-16/A001** over the payload that `31 FA` checks
     (`crc16_a001` is in `ems3132_keygen_lvl2.py`); build it with a tiny assembler + a Python wrapper.
2. **Incremental bring-up (validate the loader before a 256 KB run):**
   - first payload: read just a handful of **known** bytes — `0x3DA2`/`0x3D72` (α/β), and `0x108000`
     (= `46 30` "F0" on the car) — and stream them. Confirm `0x108000 == 46 30` and that `0x3D72 == 3F 3F`
     (β) / `0x3DA2 == 9D D8` (α) — this end-to-end-validates the loader AND finally reads β/α directly.
   - then widen to the boot block `0x0000–0x3FFF`, then the whole `0x0000–0x3FFFF`.
3. **Capture + verify:** reassemble the ASC0 stream; cross-check against the DDLI-readable windows (cal/
   program already dumpable) for the overlap, and the program CRC stamp `0x110010 = 0x2FBA` (E2). Keep copies.

## Why this is worth it
- It is the **only K-line path to the boot block** (hence a *direct* read of α/β and a true full backup)
  without the BSL bench strap. The bench BSL loader is the same technique with **no key at all** (C167 ROM
  bootstrap) and remains the guaranteed fallback if the level-2 crack stalls — `TOOLING_FEASIBILITY.md` §2.
- A verified level-2 keygen + loader also gives reflash-grade access over OBD for future work.

## Car run 2026-12-08: all stages PASS — full 256 KB backup taken

| Stage | Result on the car |
| --- | --- |
| 1 probe (no key) | `27 FD` answered at key-on, engine off; the seed resolves under 0x9DD8 and the emulator reproduces it exactly; `21 9A` / `3D` / `31 FA 00` → 7F 21 22 / 7F 3D 11 / 7F 31 11 |
| 2 sanity (one key) | `27 FE` → **67 FE**; loader started; 0x003DA2 = 0x103DA2 = `9d d8`, 0x3D72 = `3f 3f`, record 0x3D74 = `21 F1`, 0x108000 = level-1 dump |
| 3 full | 1024 × 256 B, 991 B/s, 4 min 25 s, 0 re-reads; boot 0x2716 / program 0x2FBA / calibration 0x0816 recompute; cal + program = level-1 dump; boot code = E2 |

Three key cycles were used (one accepted seed request per power-on). Each run sent its key once; no
wrong key was ever sent.

## Update 2026-12-08: Stage 0 done offline, tools built

- **Stage 0(b) replaced by running the boot code.** `../security_verifier/emu_boot.py` executes 0x0B02/0x0BF8
  from the Ghidra listing; validated against the car's level-1 truth (real seed `fd000301`, accepted key `6eb8409b`,
  wrong key → marker), then 300/300 level-2 keys granted. It found a key word-order bug in the keygen (fixed).
- **Stage 1 correction:** the level-2 seed is requested with `27 FD`, not `27 81`. Its application gate (0x12423C)
  has no immobilizer condition; after any accepted seed request no second one is accepted until power-off.
- **Stage 3 built:** `l2_payload.py` (RAM payload + 'MT' header) and `l2_dump.py` (the car run). Full chain passes
  in the emulator (`l2_payload.py --selftest`, `l2_dump.py --selftest`).
- Remaining: the car run. The one write-risk step is still the single `27 FE`.

## Current state (2026-12-07)
- Docs: FIRMWARE §18 item 14, TOOLING_FEASIBILITY §2 row added.
- Keygen: `ems3132_keygen_lvl2.py` — **byte-exact to the E2 disasm** (Stage 0(a) done, a word-order bug fixed),
  A001 anchor passes. Stage 0(b) — an independent on-car/captured-pair confirmation — is the remaining gate.
- Stages 1/2/3: not started on the car. Next concrete step: Stage 0(b) (capture a genuine level-2 pair) — the
  only remaining offline-impossible item — in parallel with writing the `--probe2` boot-mode poke and the
  dumper payload.
