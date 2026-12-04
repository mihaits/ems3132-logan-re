# Timing-retard patch design (moved from re/subsys/ignition.md §4; analysis only, nothing flashed)

Context: `../../re/subsys/ignition.md` §2.3 (final per-cylinder advance 0x12B8B4) and §2.5 (knock control).


**Recommended point: 0x12B954..0x12B969 inside 0x12B8B4** (22 bytes). Here r9 holds the signed per-cylinder advance
after the knock retard and before the 0..255 clamp, in every mode (crank/run/idle). The original bytes implement the
cal 0x353 fixed-advance override (`c2 f4 53 03 68 41 2d 07 c2 f4 53 03 68 42 2d 03 f3 f8 6f e2 c0 89`), which is dead in
this calibration (0x353 = 0), so they can be replaced in place without a trampoline:
```
12b954: 9A QQ 09 q0     jnb  <armed bit>, 0x12b96a     ; QQ = bitoff, q = bit (format checked against 0x12B9CA 9a 14 29 60)
12b958: C2 F4 1F 0D     movbz r4, 0x0D1F               ; retard N in 0.375 deg steps (cal 0x0D1F)
12b95c: 20 94           sub  r9, r4                    ; same encoding as 0x12B952
12b95e: 0D 05           jmpr cc_UC, 0x12b96a
12b960: (10 bytes unused, e.g. CC 00 NOP)
```
- Effect: E0FB..E0FE, E100 (OBD PID 0x0E shows it) all reduced by N; the clamp floors at raw 0 (-23 deg). Knock retard
  stays active on top.
- Spare calibration: **0x0D1F..0x0D22** (read only at 0x12B934 when cal 0x350.3/.2 select per-cylinder offsets; dead with
  0x350 = 0). Use 0x0D1F for N (e.g. 11 = 4.1 deg, 16 = 6 deg per 50 shot as a starting point; user's tuning decision).
- Armed bit: JNB/JB can test a port pin directly (bitoff 0x80 + (SFR - 0xFF00)/2, e.g. P2 0xFFC0 -> 0xE0, P3 0xFFC4 ->
  0xE2) or a flag word in 0xFD00..0xFDFE (bitoff = (addr - 0xFD00)/2). Which ECU pin is free and how it is wired to a
  port is not established (P2.0..P2.2 are knock window/coils, P2.6 is read by 0x13B95C). No unused RAM was proven;
  testing the pin directly avoids needing RAM. Use JB instead of JNB for an active-low input.
- Do not reuse the alternative maps (FD50.0 / FD50.8 / FD26.6) for this: their flags also drive fuel, knock-learn and
  diagnostic logic.
- Alternative point (run mode only, base map only): before the clamp 0x1270D4 in 0x126F76 - does not cover idle/crank
  modes and changes E0BF, which also feeds E101..E106 (torque model). Less clean.
- Flash/cal checksum handling after patching is not analysed here.
- Nitrous-specific risk noted: if a cylinder knocks with fast retard >= 27 (10.1 deg) at high load, the ECU drops that
  cylinder to a fixed 5.25 deg retard until reset (section 2.5). Consider raising the base retard rather than relying
  on knock control under nitrous.

