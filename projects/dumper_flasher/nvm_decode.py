#!/usr/bin/env python3
"""Decode the non-immobilizer NVM fields of a full 256 KB EMS3132 (E2) read.

Usage: python3 -I projects/dumper_flasher/nvm_decode.py dumps/car_8200483739_full.bin

Prints decoded values only (counters, adaptations, freeze frame, catalyst-monitor result). The immobilizer-owned
cells (0xE620-0xE62D, 0xE642, 0xE792-0xE79F, 0xFDF8/9) are never read; raw EEPROM bytes are never printed.
Layout: re/e2/FIRMWARE.md §11, re/e2/subsys/nvm.md. Field addresses: re/e2/NAMES.md.
"""
import struct
import sys

BLOCKS = [(0xE61E, 0x160), (0xFDD0, 0x2A), (0xE780, 0x20), (0xFDFA, 2), (0xE7C0, 0x40)]  # descriptor 0x111F4E
SKIP = [(0xE620, 0xE62D), (0xE642, 0xE642), (0xE792, 0xE79F), (0xFDF8, 0xFDF9)]       # immobilizer-owned
FOOTER = 0x5CB4A746


def snapshots(d):
    out = []
    for i in range(16):
        o = 0x4000 + i * 0x400
        c = struct.unpack_from("<I", d, o)[0]
        if c != 0xFFFFFFFF and (FOOTER - c) & 0xFFFFFFFF == struct.unpack_from("<I", d, o + 0x3FC)[0]:
            out.append((c, o))
    return sorted(out)


def ram(d, o):
    m, p = {}, o + 4
    for a, n in BLOCKS:
        for k in range(n):
            if not any(s <= a + k <= e for s, e in SKIP):
                m[a + k] = d[p + k]
        p += n
    return m


def temp(x):               # coolant / IAT byte, OBD convention
    return round(0.625 * x - 40, 1)


def kpa(x):                # MAP byte, ECU's own PID 0x0B conversion
    return round(x * 92 / 256) + 10


def main():
    d = open(sys.argv[1], "rb").read()
    if len(d) != 0x40000:
        sys.exit("expected a full 256 KB read")
    snaps = snapshots(d)
    if not snaps:
        sys.exit("no valid NVM snapshot")
    m = ram(d, snaps[-1][1])
    b = m.__getitem__
    w = lambda a: m[a] | m[a + 1] << 8
    u32 = lambda a: w(a) | w(a + 2) << 16
    run = u32(0xE6C4)
    print(f"snapshots (counter): {[c for c, _ in snaps]}, newest used")
    print(f"engine run time      {run} min = {run / 60:.0f} h; key cycles {u32(0xE6C8)}")
    print(f"resets               unexpected/watchdog {b(0xE630)}, traps 64/65/66 {b(0xE631)}/{b(0xE62E)}/{b(0xE62F)}, "
          f"boot-mode power-ons {w(0xE7C2)}")
    print(f"coil driver errors   {w(0xE63E)} / {w(0xE640)}")
    if w(0xFDD2) & 4:      # dtc_freeze_frame_capture 0x1227C0: first fault-report event only, latched by FDD2.2
        code = b(0xE643)   # freeze-frame code from table 0x11113C, indexed by fault-report id
        ids = d[0x1113C:0x1113C + 60]
        rid = f"fault-report id 0x{ids.index(code):02X}" if code in ids else "unknown fault-report id"
        print(f"freeze frame         code 0x{code:02X} = {rid} at run time {u32(0xE6CC)} min "
              f"({(run - u32(0xE6CC)) / 60:.0f} h ago): {b(0xE644) * 32} rpm, MAP {kpa(b(0xE645))} kPa, "
              f"coolant {temp(b(0xE646))} C, battery byte {b(0xE647)}, {b(0xE648)} km/h, IAT {temp(b(0xE649))} C")
    else:
        print("freeze frame         none captured")
    active = [hex(b(0xE6B0 + i)) for i in range(10) if b(0xE6B0 + i) != 0xFF]
    print(f"OBD                  active list {active or 'empty'}, MIL distance {w(0xE70C)} km, "
          f"OBD freeze-frame DTC 0x{w(0xE710):04X}")
    integ, lim = w(0xE706), b(0xE68B)
    if lim:                # diag_catmon_task 0x1333D2: P0420 when integrator >> 8 > threshold
        print(f"catalyst monitor     {integ >> 8} (integrator {integ}) vs limit {lim} (level {w(0xE708)}): "
              f"{'FAIL' if integ >> 8 > lim else 'pass'}, {100 * (integ / 256) / lim:.0f} % of the limit")
    else:
        print("catalyst monitor     no completed result stored")
    print(f"knock                learned retard cyl 1-4 {[b(0xE7F4 + i) for i in range(4)]}, "
          f"gain divisors {[b(0xE687 + i) for i in range(4)]}")
    print(f"lambda adaptives     additive {b(0xE7E0)}, multiplicative {b(0xE7E1)} (defaults 128); "
          f"bands hi {[b(0xE7E7 + i) for i in range(5)]} lo {[b(0xE7EC + i) for i in range(5)]}")
    print(f"barometric pressure  {kpa(255 - b(0xE7F8))} kPa; closed-throttle TPS learn {b(0xE6C1)}; "
          f"idle air adaptive {w(0xE7CE)}; stepper position {b(0xE786)}")
    print(f"crank phase (part load) ok {w(0xE6E4)}, wrong {w(0xE6E8)}, inconclusive {w(0xE6EC)}; "
          f"in-doubt starts {w(0xE6F0)}; cam agreement {w(0xE720)}/{w(0xE722)}")
    print("history (counter, run time min, key cycles, unexpected resets):")
    for c, o in snaps:
        h = ram(d, o)
        print(f"  {c}  {h[0xE6C4] | h[0xE6C5] << 8 | h[0xE6C6] << 16 | h[0xE6C7] << 24}  "
              f"{h[0xE6C8] | h[0xE6C9] << 8 | h[0xE6CA] << 16}  {h[0xE630]}")


if __name__ == "__main__":
    main()
