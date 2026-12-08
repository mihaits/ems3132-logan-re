# Subproject: UCH (body computer) identify-only probe

**Goal.** Find out whether and how the car's body computer (UCH) answers on the OBD K-line, and identify it. Later,
with its identifier map (ddt4all / DDT2000 database, X90), read switch states such as the heated-rear-screen button.

**Status.** Run on the car 2026-12-08 (raw KKL cable, ignition on, engine off): **the UCH answers at 0x26 with fast
init only**, and identifies itself through `21 80`.

## Car run 2026-12-08 (`--fast --addr 26,7A`)

| Step | UCH 0x26 | Engine ECU 0x7A (control) |
| --- | --- | --- |
| 5-baud init | no sync | `55 D0 8F`, complement `85` |
| fast init (StartCommunication `81`) | **`C1 D0 8F`** (positive, key bytes D0 8F as on the engine ECU) | not tried |
| `1A 80` | NRC 11 (not supported), also after `10 C0` | NRC 11 |
| `10 C0` | `50` (bare, like the engine ECU) | `50` |
| `21 80` | 24 bytes, below | the known ident (sw 8200483739, hw 8200326380) |
| `82` | `C2` | `C2` |

UCH `21 80`: `82 00 29 63 28 09 30 30 31 01 18 52 20 07 05 22 05 00 04 00 05 25 79 45`. Read with the engine ECU's
layout (same KWP ident record):

| Bytes | Value | Reading | Conf |
| --- | --- | --- | --- |
| 0-4 | `82 00 29 63 28` | Renault part number **8200296328** (BCD). Parts listings call 8200296328B the Logan / Logan MCV 2004-2007 body computer | high (number) |
| 5 | `09` | engine ECU has `15` here | — |
| 6-8 | `30 30 31` | ASCII "001", as on the engine ECU | high |
| 9-13 | `01 18 52 20 07` | the engine ECU has its hardware number here (8200326380); here **0118522007**, the same form as the supplier reference "U118522008A" seen on another Logan UCH listing | med |
| 14-23 | `05 22 05 00 04 00 05 25 79 45` | not decoded (versions / dates?) | — |

**Scope.** Read-only and identify-only: services 10, 1A, 21 (LID 0x80 only), 3E, 82. No security access, no writes,
no routines, no IO control. The UCH holds the immobilizer and key data; nothing here reads, derives or documents it
(CLAUDE.md "Scope").

| File | Contents |
| --- | --- |
| [uch_probe.py](uch_probe.py) | 5-baud init (and `--fast`: ISO 14230 fast init) to the UCH address, then `1A 80`, `10 C0` + `1A 80` if refused, `21 80`, `82`. Reuses the logger's raw-K-line transport (`../logger/logger.py`, `KLineKwp`) |

**Relies on (external, unverified).**

| Fact | Source | Conf |
| --- | --- | --- |
| UCH diagnostic address 0x26 | ddt4all addressing table (json addressing file: "26" = UCH, Body Control Module), [commit a83895f](https://github.com/cedricp/ddt4all/commit/a83895fac81c2c56887e2a56f6f7e607df926e6b) | med |
| ddt4all K-line setup: ISO 14230 slow init (ATSP4 + ATIIA addr) or fast init (ATSP5 + ATFI); ISO 9141 variant with slow init | [ddt4all](https://github.com/cedricp/ddt4all) ELM module | med |
| UCH pin 34 = diagnostic K, pin 39 = heated-rear-screen input, pin 31 = its relay output, pin 36 = immobilizer line to the engine ECU | loganclub.ro forum pin list (2011, car not named) | low |

The engine ECU's side is in `../../re/e2/FIRMWARE.md` §12 (the UCH → ECU immobilizer line, P2.10) and §13.1 (K-line).

**Run** (ignition on, engine off, nothing else on the line; 0x7A is the control):
```
python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --fast --addr 26,7A
```

## DDT2000 definition (owner's local copy of the DDT2000 database, not in this repo)

- X90 addressing file: function "UCH" at address 38 = **0x26**, protocol **"KWP2000 FastInit MonoPoint"**: matches
  the car run (high).
- Definition **"UCH transv 7_0"** (Renault, 2009-12-15; "BCM transversale", used on X06, L35, X41, X65 ph2 export,
  X75, **X90**, H79). Its first AutoIdent, DiagVersion 9 / supplier 001 / soft 0522 / version 0500, is exactly the
  car's `21 80` answer, so this is the car's UCH definition (high). Ident layout per the definition: Renault part
  (bytes 0-4), diag version (5), supplier "001" (6-8), **Siemens hardware number 0118522007** (9-13), software
  version 0522 (14-15), software revision 0500 (16-17), hardware revision 0400 (18-19), unit type (20), supplier
  serial (21-23, not recorded here).
- Read-only state blocks used by `--states`: `21 DC` "Lecture Entrées et Etats Véhicule" (inputs: **rear-screen
  defrost request** = data byte 0 BitOffset 1, doors, indicators, lights, wipers, washers, belt, **engine running**
  byte 5 offset 6) and `21 DD` "Lecture Etats des sorties" (outputs: **rear-screen defrost relay** = byte 2 offset 0,
  indicators, locking, wipers, rear fog, buzzer). Bit order: DDT BitOffset from the MSB (med; confirm with the button).
- The heated-rear-screen **timeout is a UCH configuration** ("Durée de dégivrage", "Durée inhibition cde dégivrage",
  "Avec dégivrage arrière si moteur tournant"), written with `3B D0`/`3B D1`; this probe never writes.
- Not read on purpose: `21 DB` (immobilizer states), `21 A2` / `21 D8` (APV code / info), `21 DE` (coded values).

The logger reads the same blocks continuously (`../logger/README.md`, keys `26xx`).

**Next steps.** Run `--states 60` on the car and press the rear-screen button: confirm the bit order and whether the
relay follows only with the engine running. Make fast init the default for 0x26.
