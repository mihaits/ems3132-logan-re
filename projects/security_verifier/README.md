# security_verifier — EMS3132 SecurityAccess level-1 keygen + on-car verifier

## Goal
Reproduce and prove the EMS3132 SecurityAccess level-1 (sub-functions `0x81`/`0x82`, the flash
read/write/erase level) seed→key algorithm for the owner's car (E2 program code, cal 8200483739), and
verify it against the physical ECU **without risking the ECU's persistent failure marker**. This is the
access that `projects/dumper_flasher/` needs for a full backup and reflash.

## Status
- **2026-12-07: level-1 key VERIFIED on the car** (`27 82` → `67 82`, twice; `SEED_CONST = 0x9DD8`, `KEY_CONST = 0x3F3F`,
  no `0x7FF0` marker). Details: `re/e2/FIRMWARE.md` §18 item 13.
- **2026-12-08: the seed constant is readable without a key.** α (boot `0x3DA2`) is the `~CRC-16/X.25` word of the
  factory programming record (boot `0x3D74`), which LIDs `21 F0`/`21 F1` return with no SecurityAccess, even with the
  engine running. On the car `21 F1` ends `5c 9d d8` → `0x9DD8`. The rule holds on every record of E2, E3 and the
  donor (7/7). `--read-alpha` reads it; the key test (and `../dumper_flasher/l1_read.py`) re-reads it and sends no
  key if it differs from `SEED_CONST`. The probe / tie-break history below is how α was found before this.
- **Algorithm: confirmed byte-for-byte against the E2 image.** `crc16_ccitt` (boot `0x06CC`),
  `kwp_key_calc_lvl1` (`0x1476`), `kwp_key_lvl1_mix_a/b` (`0x1558`/`0x15DA`) and the four saturating-arith
  helpers (`0x165A` mul, `0x16A2` `divl`, `0x16E0` sub, `0x16FC` add) match the Ghidra export. `kwp_get_seed`
  (`0x13F2`), which Ghidra could not disassemble, was hand-decoded from the raw image bytes and reproduces
  `w0 = CRC16-CCITT([0x13,0xF6,ms_hi,ms_lo])`, `w1 = CRC16-CCITT([ms_hi,ms_lo,0x13,0xF6])` over all 65536 ms
  values (0 mismatches). Offline self-test passes (2000 vectors + published CRC anchor `0x6F91`).
- **Run against the car 2026-12-07: get_seed is NOT E2 `0x13F6`.** Four seeds (`--probe`) all resolve to the
  constant pair **`{0x9220, 0x9DD8}`** and to none of E2 `0x13F6` / sibling `0x1C0E` — so the car's boot seed
  constant (boot `0x3DA2`) differs from the E2 image even though the program region is 100 % E2, and the keygen
  as shipped (`SEED_CONST = 0x13F6`) would be **rejected**. No key was sent.
- **Seed constant resolved 2026-12-07: boot `0x3DA2` = `0x9DD8`.** `--probe --vary` (6 seeds, gaps 3.6–51 s)
  broke the CRC-sibling tie decisively — residual MAD 2 ms under `0x9DD8` vs 2444 ms under `0x9220`, ratio 1222:1.
- **A key is still not risk-free.** `k_lo` also uses the key constant boot `0x3D72` (E2 `0x3F3F`), which seeds
  don't reveal and which can't be assumed on this non-standard boot block. Before a key: either accept a
  one-marker risk with `SEED_CONST = 0x9DD8`, or bench-read `0x3DA2`+`0x3D72` for certainty. See
  `re/e2/FIRMWARE.md` §18 item 13.

## Files
Level 2 (2026-12-08): **proven on the car** (`27 FE` → `67 FE` in two runs, first time right). Before that,
`ems3132_keygen_lvl2.py` was verified against the boot code by `emu_boot.py`, which runs the
E2 boot loader's seed handler 0x0B02 and send-key handler 0x0BF8 instruction by instruction. The emulator first has
to reproduce the car's real level-1 seed and grant the car-accepted level-1 key; it then grants level 2 for every
key from the keygen (a key word-order bug was found and fixed this way). Level-2 seed = `27 FD`, key = `27 FE`.
Run: `python3 -I emu_boot.py [--seeds N]`.

| File | What |
| --- | --- |
| `emu_boot.py` | offline C167 interpreter over the Ghidra listing: runs the boot loader's own security-access, RAM-download and run handlers; self-test vs the car's level-1 truth, then levels 1 and 2 with random seeds |
| `ems3132_keygen_lvl2.py` | level-2 key (`kwp_key_algo` 0x1714), verified by `emu_boot.py` |
| `ems3132_keygen.py` | pure algorithm: CRC, mixes, `key_bytes_from_seed`, ECU-side `ecu_get_seed`, offline seed resolution (`resolve_seed`/`identify_seed`/`recover_candidates`), `progrec_ok` / `seed_const_from_progrec` (α from the 48-byte programming record), `selftest()` |
| `verify_keygen.py` | on-car tool: `--read-alpha` (no key), `--probe` (no key), `--resolve` (offline), the plain key test (α pre-check first), `--selftest`; SID whitelist `{0x10,0x21,0x27,0x82}` enforced in code |

Run everything from this folder with `python3 -I`.

## What it relies on in the reference
Car = **E2** (`re/e2/`), not E3 — see `../../CLAUDE.md` and `../dumper_flasher/CAR_VS_E2.md`.
- Security-access flow and handlers: `re/e2/subsys/diag_comm_boot.md` §3, `re/e2/fn_docs/b01.md` (dispatch, FD0A
  flags, `kwp_flash_write_block` 0xEDA), `re/e2/fn_docs/b02.md` (CRC 0x6CC, the FCA6 lockout timer).
- Key-calc / seed / mixes: `re/e2/fn_docs/b01.md` (`kwp_get_seed` 0x13F2, `kwp_key_calc_lvl1` 0x1476,
  `kwp_key_check_lvl1` 0x1534, mixes 0x1558/0x15DA).
- The app-mode gate on `27 81`: `re/e2/fn_docs/b17.md` / `re/e2/NAMES.md` `obd_cond_engine_run_keyon_noimmo`
  (0x124220) — in the program region, which the car dump confirmed is 100 % E2.
- K-line transport: reuses `../logger/logger.py`'s `KLineKwp` when present, else a built-in equivalent.

## The one unknown, and how the probe measures it
Across E2 and E3 the keygen **code** is byte-identical; the only image-specific input is the seed constant at
boot flash `0x3DA2` (**E2 `0x13F6`**, E3 `0x0188`; the key constant `0x3D72 = 0x3F3F` is shared). The car's boot
block is **not K-line-readable**, so that word can't be dumped — but it can be inferred from a captured seed.

`resolve_seed` brute-forces the 65536 ms values and checks whether a seed was produced under a given constant.
Caveat (baked into the tool): the seed map has a 1-bit CRC null space — a constant `c` and its sibling
`c ^ 0x0FF8` produce **identical seeds** but **different keys** (`k_lo` uses the constant), so seeds alone cannot
tell them apart. The **ms-vs-wall-clock** check breaks the tie: under the wrong constant the recovered ms values
are XOR-scrambled and do not track elapsed time. So three seeds a fraction of a second apart both pin the
constant to `0x13F6` and rule out the sibling.

## Usage
```
python3 -I verify_keygen.py --selftest                      # offline algorithm check, no car
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --read-alpha   # NO KEY: this unit's seed constant via 21 F0/F1
python3 -I verify_keygen.py --resolve 6e263179[,<seed>...]  # offline analysis of captured seed(s)
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --probe --seeds 3   # NO KEY: capture + resolve on the car
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --probe --vary      # NO KEY: varied-gap capture to break the const/sibling tie
python3 -I verify_keygen.py --tiebreak 5c1bc6bb:-,dc4738e4:9800,...     # offline: break the tie from captured seeds:elapsed_ms
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0          # the key test (sends a key)
```

`--probe --vary` captures one seed per diag session with deliberately varied gaps (`--gaps`, default
`0.5,9,22,36,48` s). Because each `27 81` reboots the ECU, a seed's ms counts from that session's reboot ≈ the
measured gap since the previous seed; the real constant's ms tracks those gaps (residual = ms − gap ≈ a constant
latency, low spread) while its CRC-sibling's does not. It prints a verdict and is **decisive only** when the
winner's residual std ≤ 250 ms and the loser's is ≥ 5× worse (≥ 3 timed seeds) — otherwise `[~]` inconclusive,
and you do the bench read instead. Still no key is ever sent. Keep ignition ON / engine OFF for the ~2–3 min run.
Exit codes: `0` = confirmed (probe) / key accepted (key test) / α matches (`--read-alpha`); `1` = not confirmed / key
rejected / α differs; `2` = refused by the gate; `3` = no response / nothing captured; `4` = key test stopped before
the seed request because the unit's α differs from `SEED_CONST` or its record fails the CRC check.

## Safety / side effects (read before the car)
- **A wrong key is persistent.** `sendKey` with a wrong key writes `0x00 → cal 0x7FF0` and arms the FCA6 retry
  delay (~1.25 s, up to ~10 s), on every later session until a reflash. That region is not K-line-readable, so it
  can't be inspected or cleared short of reprogramming. **`--probe` never sends a key and so never writes it.**
- **Any seed request drops the ECU into the boot loader** (engine off): cycle ignition OFF ~30 s before driving.
- **App-mode gate:** `27 81` often answers `7F 27 22` on a healthy car (engine/key-on/immo-authorized). Try at
  ignition-on before the immo is authorized, or with the immo link inactive; in the boot loop the gate is gone.
- Read-only otherwise: no memory read/write/erase/download service is ever sent. Not the immobilizer.

## Recommended order on the car
Now: `--read-alpha` (no key, any time, engine may run). If it prints MATCH, the key test can follow; it re-checks α
itself and exits with code 4 without a seed request if α differs (or the record answers with a bad CRC).

Historical order (before the programming-record read was found):
1. `--probe --seeds 3` first (zero marker risk). GO only if seeds resolve under `0x13F6` **and** timing rules out
   the sibling.
2. Only then the key test. By then acceptance is a near-formality.

## Next steps
- **Break the `0x9220`/`0x9DD8` tie:** run `--probe --vary` on the car (ignition ON, engine OFF, ~2–3 min). If
  it returns `[+]` DECISIVE, set `ems3132_keygen.SEED_CONST` to the winner, re-run `--selftest`, then the one-shot
  key test. If `[~]` inconclusive, read boot `0x3DA2` off-chip via `projects/dumper_flasher/` (bench). See
  `re/e2/FIRMWARE.md` §18 item 13.
- Level `0xFD`/`0xFE` (algo `0x1714`: CRC-16/A001, 3-way seed-selected transform, XOR) is **not** implemented and
  not needed for backup/reflash — add only if a RAM-download level is ever required.
