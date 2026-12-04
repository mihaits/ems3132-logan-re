# Nitrous: what the firmware means for the plan (moved from re/FIRMWARE.md §16; design only)

Section references (§x) point into `../../re/FIRMWARE.md`.


1. **Retard patch point: 0x12B954-0x12B969** (22 bytes) inside `ign_final_advance` 0x12B8B4. The original bytes
   implement the cal 0x353 fixed-advance override, dead in this calibration, so they can be replaced in place. At
   that point r9 = each cylinder's advance after knock retard, before the 0..255 clamp, in crank, run and idle
   modes. Sketch (ignition.md §4): `jnb <armed bit>, 0x12B96A` · `movbz r4, 0x0D1F` · `sub r9, r4` · `jmpr 0x12B96A`
   · NOP fill. Cal 0x0D1F holds N steps of 0.375°. The retard shows up in OBD PID 0x0E and in LID 0xA4/0xAA (E0FB),
   so it can be verified with the logger.
2. **Arming input**: the "armed bit" in the `jnb` must come from a pin. Options: (a) pin 18 / ch10 with a patch at
   0x120CCA (read 0xF984 > threshold; mind the A/C logic and DTC 0x13 if the A/C is ever used); (b) a spare digital
   input — **P2.7** has a debounce path but no consumer (FDB6.7), P2.4 has a capture ISR and no consumer; both need
   their connector pin found first (§18 item 6). Testing a port bit directly in the `jnb` avoids needing RAM.
3. **Fuel**: the 6000 rpm fuel-cut limiter stays; VE map 0x086F and full-load lambda curve 0x15AE are the levers if
   the kit does not bring its own fuel.
4. **Knock**: up to 11.25° pull, and the 5.25° per-cylinder lock-out after repeated high-load knock. Watch
   E0FB/E12B in the logger.
5. **Checksum**: none is enforced at run time; keep cal 0x7FF2 in 0xF0..0xFE; check what the flashing tool expects.
6. **Before any patch**: assemble and verify the bytes, bench-test on a spare ECU, keep a full read of the car's own
   ECU. Nothing has been flashed from this work.

---

