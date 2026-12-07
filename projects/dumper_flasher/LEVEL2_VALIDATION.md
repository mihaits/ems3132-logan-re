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

## Stage 0 — offline: prove the level-2 keygen byte-exact (NO car)
`ems3132_keygen_lvl2.py` reverses 0x1714 end-to-end but is **not yet verified** (normalize/transform-index/
seed-word-order are MED confidence). Close it by **either**:
- **(a) finish the byte-exact trace** of `normalize()` (0x176a–0x17a6), the `divu`-by-3 transform select
  (0x17a6), and the seed word order the caller `0x0B02` passes to 0x1714; re-run `--selftest`; **or**
- **(b) capture a genuine level-2 `(seed, key)` pair** (a CLIP/clone or dealer session doing `27 81`/`27 FE`
  on any EMS3132) with the logger and confirm `key_from_seed(seed)` reproduces that key. One pair confirms it
  outright and is zero-risk.

Do not proceed to Stage 2 until Stage 0 passes. Stage 1 and the Stage 3 payload work can proceed in parallel.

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

## Current state (2026-12-07)
- Docs: FIRMWARE §18 item 14, TOOLING_FEASIBILITY §2 row added.
- Keygen: `ems3132_keygen_lvl2.py` — structure complete, A001 anchor passes, **not verified** (Stage 0 open).
- Stages 1/2/3: not started on the car. Next concrete step: Stage 0 (finish the byte-exact trace or capture a
  pair), in parallel with writing the `--probe2` boot-mode poke and the dumper payload.
