# security_verifier — EMS3132 SecurityAccess keygens (levels 1 and 2) and their checks

## Goal
Reproduce the boot loader's SecurityAccess seed→key algorithms for the owner's car (E2 code, cal 8200483739) and
prove them on the physical ECU **without ever sending a wrong key** (a wrong key writes `0x00 → cal 0x7FF0`, which
stays until a calibration reflash). These keys give `../dumper_flasher/` its backup and (future) reflash access.

## Status (2026-12-08)
| Level | Seed / key | Grants | State |
| --- | --- | --- | --- |
| 1 | `27 81` / `27 82` | FD0A.1: `35 80` read (cal + program), `31 81` erase, `34 81/82/83` write + programming record, `31 82` check | **proven on the car** (2026-12-07, three accepted keys) |
| 2 | `27 FD` / `27 FE` | FD0A.8: `3D` RAM download (0xE000–0xE1FF), `31 FA 00` run it, `21 9A–9C` boot ID strings | **proven on the car** (2026-12-08, two accepted keys; used for the full backup) |

- **Seed constant α (boot 0x3DA2) without a key:** α is the `~CRC-16/X.25` word of the factory programming record
  (boot 0x3D74), which `21 F0`/`21 F1` return with no SecurityAccess, even with the engine running. Car: `0x9DD8`.
  Every key-sending tool reads it first and refuses to send a key if it differs from `SEED_CONST`.
- **Key constant β (boot 0x3D72) = `0x3F3F`:** shared by the family (12-dump corpus), read directly from the car by
  the level-2 RAM loader on 2026-12-08.
- **Gates:** in the application, `27 81` is allowed only before the immobilizer authorises (`0x124220`: ask right
  after ignition-on); `27 FD` has no immobilizer condition (`kwp_lvl2_seed_gate 0x12423C`). After one accepted seed
  request the boot loader refuses another until power-off, so level 1 and level 2 need separate key cycles. Any
  accepted seed request moves the ECU into the boot loader: ignition off ~30 s afterwards.
- **Verification without the car:** `emu_boot.py` runs the boot loader's own handlers (seed 0x0B02, send-key 0x0BF8,
  `3D` 0x1258, `31 FA` 0x0E06) instruction by instruction from the Ghidra listing. It reproduces the car's real seeds
  and grants the car-accepted level-1 key (and writes the marker for a wrong one); then it grants every key from
  both keygens. It found the level-2 key word-order bug before the car ever saw a key.

## Files
| File | What |
| --- | --- |
| `ems3132_keygen.py` | level 1 (`kwp_key_calc_lvl1` 0x1476): CRC, mixes, `key_bytes_from_seed`, ECU-side `ecu_get_seed`, offline seed resolution, `progrec_ok` / `seed_const_from_progrec`, `selftest()`; `SEED_CONST = 0x9DD8`, `KEY_CONST = 0x3F3F` |
| `ems3132_keygen_lvl2.py` | level 2 (`kwp_key_algo` 0x1714): `key_from_seed` (FCCC word first on the wire) |
| `emu_boot.py` | offline C167 interpreter over the boot listing (see above); also used by the dumper self-tests |
| `verify_keygen.py` | on-car level-1 tool: `--read-alpha` (no key), `--probe` (no key), the key test (α pre-check first), `--resolve` / `--tiebreak` (offline), `--selftest`; SID whitelist `{0x10,0x21,0x27,0x82}` in code |

The level-2 car run is done by `../dumper_flasher/l2_dump.py` (`--stage probe | sanity | full`).

## Usage (from this folder)
```
python3 -I verify_keygen.py --selftest                              # level-1 algorithm, offline
python3 -I ems3132_keygen_lvl2.py                                   # level-2 structural self-test, offline
python3 -I emu_boot.py [--seeds N]                                  # run the boot code: levels 1 and 2, offline
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --read-alpha    # NO KEY: this unit's seed constant via 21 F0/F1
python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0                 # level-1 key test (sends one key)
```
Exit codes of `verify_keygen.py`: `0` key accepted / α matches; `1` key rejected / α differs; `2` refused by the gate;
`3` no response; `4` stopped before the seed request (α differs or the record fails its CRC).

## Safety
- **A wrong key is persistent** (`0x00 → cal 0x7FF0` plus a retry delay of ~1.25 s, up to ~10 s, in every later
  session). A calibration erase (`31 81`) clears it. The tools send each key at most once per run and only after the
  α check; `--read-alpha` and `--probe` never send a key.
- Read-only otherwise: these tools send no erase, write or download service. Not the immobilizer.

## What it relies on in the reference
Car = **E2** (`re/e2/`) — see `../../CLAUDE.md` and `../dumper_flasher/CAR_VS_E2.md`.
- Flow and handlers: `re/e2/subsys/diag_comm_boot.md` §3 (dispatch table, FD0A flags), `re/e2/FIRMWARE.md` §14.6
  (programming records) and §18 items 13–14 (the car runs, with the full derivation history).
- Functions: `kwp_get_seed` 0x13F2, `kwp_key_calc_lvl1` 0x1476, `kwp_key_check_lvl1` 0x1534, mixes 0x1558/0x15DA,
  `kwp_key_algo` 0x1714 with xforms 0x18B4/0x1900/0x194C, `kwp_key_check_lvl2` 0x18A0, send-key 0x0BF8.

## History (short)
- 2026-12-07: level-1 algorithm confirmed against the E2 image; `--probe` showed the car's seed constant is not E2's
  0x13F6; `--probe --vary` resolved it to 0x9DD8 (CRC-sibling tie broken by seed timing); β = 0x3F3F from a 12-dump
  corpus and the donor ORI; first key accepted (`fd000301` → `6eb8409b`).
- 2026-12-08: α found to be the factory record's CRC (readable via `21 F1`); `emu_boot.py` built; level-2 keygen word
  order fixed; level 2 accepted on the car and the full 256 KB backup taken.
