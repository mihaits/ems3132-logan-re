# Nitrous: what the E3 firmware means for the plan (design only)

Target: E3 software S110140023A (the owner's car); E2 values in brackets for reference. References point into
`../../re/e3/` (E3 analysis); the E2 originals are under `../../re/e2/`.

1. **Retard patch point: 0x12B55E–0x12B573** [E2 0x12B954–0x12B969], 22 bytes inside `ign_final_advance` 0x12B4BE.
   The original bytes implement the cal 0x0150 fixed-advance override [E2 cal 0x0353], dead in this calibration, so
   they can be replaced in place. At that point r9 = each cylinder's advance after knock retard, before the 0..255
   clamp, in crank, run and idle modes. N lives in spare **cal 0x0B1C** [0x0D1F], loaded by `movbz r4,0x0B1C` =
   `C2 F4 1C 0B`. The retard shows up in OBD PID 0x0E and in LID 0xA4/0xAA `adv` (E114) — verify it with
   `../logger/`. Sketches (digital arm bit, or pin-18 voltage read in place): [PATCH_RETARD.md](PATCH_RETARD.md) §2.
   Sources: `../../re/e3/port/findings_f.md` §1, `../../re/e3/subsys/ignition.md` §2.3, §4.
2. **Keep cal 0x0150 = 0**: bit 0 also gates the lamp/MIL output path and the coolant-lamp call (`ignition.md` §4).
3. **Arming input** (`../../re/e3/questions/q_io.md` §2, §4; `../../re/e3/subsys/sensors_idle_ac.md` §2):
   (a) **pin 18 / ADC ch10 (0xF9A0)**, read directly by the patch (variant B) — no second patch in the A/C code is
   needed any more [E2 plan: patch at 0x120CCA]; stock A/C logic still sees the override voltage once the A/C has
   been used since key-on (compressor cut, fan high, no MIL); (b) **P2.7** — now identified as the CC7 input of an
   alternative A/C PWM request, unused in this calibration (cal 0x013D bit 5 = 0); its debounced bit FDB8.7 has no
   reader, so it is a clean arm bit **if** a connector pin is wired to it (continuity check); (c) unused ADC ch14/ch15
   (same caveat). P2.4 now has a consumer in E3 — avoid. Never FD4A.12 / FD4C.4 / FD20.9 [E2 FD50.0 / FD50.8 / FD26.6].
4. **Fuel**: the fuel-cut rev limiter is 6000 rpm (cal 0x2C62) [E2 cal 0x2744]; levers if the kit does not bring its
   own fuel: VE map cal 0x066C [0x086F] and the open-loop / full-load lambda curve cal 0x14EC [0x15AE] (reshaped in E3:
   128 up to 2450 rpm, 215–227 at 2900–3900 rpm, 255 from 4200 rpm). `../../re/e3/subsys/fuel.md`, `../../re/e3/tables/TABLES.md`.
5. **Spark baseline**: the E3 base map cal 0x0199 [0x039C] has 2.3–9.8° **more** advance at high load than E2 — size
   N against the E3 values.
6. **Knock**: up to 11.25° per cylinder (E3 steps max 10/13 raw [13/18]), the 5.25° lock-out (cal 0x014C [0x034F]) after
   heavy knock in the high-load zone (zone threshold lowered at high rpm in E3). The new E3 knock (octane)
   adaptation is calibrated off (cal 0x0137 = 0); LID 0xAA byte 12 reads 0. Watch `adv` and `knock_adapt_max` (LID
   0xA9) in the logger.
7. **Checksums (E3)**: the start gate is only cal 0x7FF2 ∈ 0xF0..0xFE. The background CRC checker sets faults 0x37
   (program stamp 0x110010 = 0xBDFB) and 0x36 (calibration descriptor cal 0x77F0, CRC 0x7E7B over 0x10805E–0x10F7DF)
   for a patched image with stale stamps: **no MIL, no P-code** (high), but FD6C.5 and Renault fault bits are set and
   the immobilizer side is not analysed. Recompute both stamps (CRC-16/A001, init 0x3334). Details and evidence:
   [PATCH_RETARD.md](PATCH_RETARD.md) §4. [E2 doc said "no checksum"; corrected for both images.]
8. **Before any patch**: confirm the car's software is S110140023A (`../logger/` `--probe`, then a full read),
   assemble and verify the bytes, bench-test on a spare ECU, keep a full read of the car's own ECU. Nothing has been
   flashed from this work.
