#!/usr/bin/env python3
"""Read-only probe of the Logan's ABS unit (Bosch ABS 8) over the OBD K-line, raw KKL cable.

Address 0x01, ISO 14230 fast init (DDT2000 X90 addressing: function "ABS-VDC", address 1, "KWP2000 FastInit
MonoPoint"). Request layouts from the DDT2000 definition ABS8_X90_V1.6 (Bosch, supplier 037, diag version 28);
the identification says which definition the unit matches.

  1. fast init, `10 C0` (a refusal is ignored: the reads may work in the default session)
  2. `21 80` identification, `21 B0` dates, `21 D1` vehicle configuration, `21 02` tyre data, `21 E0` fill status
  3. `21 C2` system status (brake-light switch, ABS / REF function OK, supply voltage), `21 C0` wheel speeds
  4. `17 FF 00` stored faults, then `12 00 04 <dtc>` the freeze frame of each
  5. with --watch S: poll the wheel speeds for S seconds while driving; print every moment one wheel reads apart
     from the other three (a sensor or tone-ring dropout looks like this, and it is what makes an ABS cycle over
     bumps), optional CSV; then the faults again
  6. `82` StopCommunication

*** READ-ONLY. ***  Allowed: 10 C0, 21 with LIDs 80 B0 C0 C2 D1 02 E0, 17 FF 00, 12 00 04 xx xx, 3E, 82. Never sent:
the VIN read (21 81), writes (3B: vehicle configuration, tyre index, VIN, dates), IO control (30: valves and pump,
wheel-speed output), routines (31/32: hydraulic test, bleeding, evacuate-and-fill, tone-ring tooth count), fault
clearing (14). Every request and answer is printed.

Usage (from the project root, no other tool on the line):
    python3 -I projects/abs_probe/abs_probe.py --port kkl:/dev/ttyUSB0                  # ignition on, engine off
    python3 -I projects/abs_probe/abs_probe.py --port kkl:/dev/ttyUSB0 --watch 600 --csv <file>   # driving
    python3 -I projects/abs_probe/abs_probe.py --mock --watch 10                         # no hardware
"""
import argparse
import importlib.util
import os
import statistics
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("logger", os.path.join(HERE, "..", "logger", "logger.py"))
lg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lg)

ABS_ADDR = 0x01
READ_LIDS = {0x80, 0xB0, 0xC0, 0xC2, 0xD1, 0x02, 0xE0}      # not 0x81 (VIN)
WHEELS = ("FL", "FR", "RL", "RR")

# DDT2000 ABS8_X90_V1.6 lists (French texts translated)
DTC_NAMES = {0x500F: "front-right wheel-speed sensor", 0x501F: "front-left wheel-speed sensor",
             0x502F: "rear-right wheel-speed sensor", 0x503F: "rear-left wheel-speed sensor",
             0x5046: "wheel-speed sensors (generic)", 0x50C3: "ABS module", 0x50C6: "brake-pedal switch",
             0x50CC: "module supply voltage"}
STANDARD_FAULT = {1: "open circuit", 2: "short to ground", 3: "short to +bat", 4: "parameter at low limit",
                  5: "parameter at high limit", 6: "implausible", 7: "no signal", 8: "below low threshold",
                  9: "above high threshold", 10: "stuck low", 11: "stuck high", 12: "lines shorted together",
                  13: "internal electronic fault", 14: "network fault", 15: "diagnosis error",
                  16: "communication disturbed", 17: "micro-cuts", 18: "abnormal voltage", 19: "out of range",
                  20: "open circuit or short to ground", 21: "open circuit or short to +bat",
                  22: "init / config invalid", 23: "init invalid", 24: "fault"}
SPECIFIC_FAULT = {4: "interference between one or more wheels", 5: "vehicle configuration not programmed",
                  6: "vehicle configuration invalid", 12: "tyre index not selected",
                  13: "mechanical or magnetic problem on the tone ring"}
VEHICLE = {1: "L90/B90 (44 pole pairs)", 2: "K90/F90 large brake 54 mm (44 pole pairs)",
           3: "K90/F90 small brake 48 mm (44 pole pairs)", 4: "L90/B90 except EQTSUV (48 pole pairs)",
           5: "K90/F90/U90 large brake 54 mm (48 pole pairs)", 6: "K90/F90 small brake 48 mm (48 pole pairs)",
           7: "B-Cross Brazil", 8: "B-Cross Europe", 255: "no configuration"}
TYRE = {79: "185/70 R14", 91: "165/80 R14 or 195/55 R16", 94: "185/65 R15", 152: "195/60 R16", 255: "invalid (FF)"}
FILL = {0: "fill OK", 1: "fault during filling", 255: "new unit"}
IDENTS = {("28", "037", "EF9E", "0101"): "ABS8_X90_V1.6", ("28", "037", "FCB0", "0101"): "ABS8_X90_V1.6",
          ("24", "037", "972A", "0205"): "ABS8_X90_V1_0", ("24", "037", "ED6B", "0101"): "ABS8_X90_V1_2"}


def check(p):
    p = bytes(p)
    ok = (p in (b"\x10\xC0", b"\x17\xFF\x00", b"\x3E", b"\x82")
          or (len(p) == 2 and p[0] == 0x21 and p[1] in READ_LIDS)
          or (len(p) == 5 and p[:3] == b"\x12\x00\x04"))
    if not ok:
        raise ValueError("request %s refused: read-only probe" % p.hex(" "))


def field(d, first, offset=0, count=8):
    """DDT2000 data item: FirstByte counts from 1 over the whole answer (byte 1 = 0x61), BitOffset from the MSB,
    multi-byte values big-endian."""
    n = (offset + count + 7) // 8
    v = int.from_bytes(d[first - 1:first - 1 + n], "big")
    return (v >> (8 * n - offset - count)) & ((1 << count) - 1)


def decode_ident(d):
    diag, sup = "%02X" % d[7], d[8:11].decode("ascii", "replace")
    soft, ver = d[16:18].hex().upper(), d[18:20].hex().upper()
    return [("Renault part", d[2:7].hex().upper()), ("diag version", diag), ("supplier", sup),
            ("software (after-sales) / version", "%s / %s" % (soft, ver)),
            ("software (supplier) / version", "%s / %s" % (d[22:24].hex().upper(), d[24:26].hex().upper())),
            ("built", "week %d of %s" % (field(d, 12), 2000 + field(d, 13))),
            ("DDT2000 definition", IDENTS.get((diag, sup, soft, ver), "no exact match; layouts from ABS8_X90_V1.6"))]


def decode_status(d):
    return {"brake pedal": "pressed" if field(d, 4, 0, 1) else "released",
            "ABS function": "OK" if field(d, 4, 1, 1) else "FAULT", "REF function": "OK" if field(d, 4, 2, 1) else
            "FAULT", "supply": "%.2f V" % (field(d, 3) * 0.08)}


def decode_speeds(d):
    """-> (FL, FR, RL, RR, vehicle) km/h"""
    return tuple(field(d, b, 0, 16) / 100 for b in (3, 5, 7, 9, 11))


def decode_dtcs(d):
    out = []
    for i in range(field(d, 2)):
        r = d[2 + 3 * i:5 + 3 * i]
        if len(r) < 3:
            break
        code, st = field(r, 1, 0, 16), r[2]
        kind = field(r, 3, 3, 5)
        text = (SPECIFIC_FAULT if st & 0x80 else STANDARD_FAULT).get(kind, "type %d" % kind)
        out.append((code, DTC_NAMES.get(code, "unknown"), text, "current" if st & 0x20 else "",
                    "history" if st & 0x40 else ""))
    return out


def decode_ff(d):
    return {"count": field(d, 3), "speeds FL/FR/RL/RR": "%d/%d/%d/%d km/h" % tuple(field(d, b) for b in (4, 5, 6, 7)),
            "supply": "%.2f V" % (field(d, 8) * 0.08), "brake pedal": "pressed" if field(d, 9, 0, 1) else "released",
            "ABS regulating": "yes" if field(d, 9, 1, 1) else "no",
            "REF regulating": "yes" if field(d, 9, 2, 1) else "no"}


class AbsLink(lg.KLineKwp):
    """The logger's raw K-line transport, fast init to the ABS, with this probe's own whitelist."""

    def __init__(self, path):
        super().__init__(path, "C0", addr=ABS_ADDR, fast=True)

    def send_kwp(self, payload, timeout=1.0, p3=None):
        check(payload)
        lg.ALLOWED_SIDS = {0x10, 0x12, 0x17, 0x21, 0x3E, 0x82}
        return super().send_kwp(payload, timeout, p3)

    def start(self):
        self._fast_init()


class MockAbs:
    """Canned answers; the front-right speed drops out for 0.3 s every 4 s to exercise the watch."""

    def __init__(self):
        self.t0 = time.monotonic()

    def setup_adapter(self):
        return "mock K-line"

    def start(self):
        pass

    def send_kwp(self, payload, timeout=1.0, p3=None):
        check(payload)
        p = bytes(payload)
        if p == b"\x10\xC0":
            return b"\x50"
        if p[:1] == b"\x21":
            lid = p[1]
            if lid == 0x80:
                return (b"\x61\x80" + bytes.fromhex("8200000000") + b"\x28" + b"037" + bytes([23, 5, 0x15, 0x2A, 7])
                        + bytes.fromhex("EF9E 0101 0000 1234 0101"))
            if lid == 0xB0:
                return bytes([0x61, 0xB0, 5, 6, 1, 0, 0, 0])
            if lid == 0xC2:
                return bytes([0x61, 0xC2, 172, 0x60])
            if lid == 0xD1:
                return bytes([0x61, 0xD1, 4])
            if lid == 0x02:
                return bytes([0x61, 0x02, 0x07, 0x5A, 0x06, 0xD6, 0x07, 0xE0, 79])
            if lid == 0xE0:
                return bytes([0x61, 0xE0, 0])
            if lid == 0xC0:
                time.sleep(0.05)                               # ~ the K-line round trip
                t = time.monotonic() - self.t0
                v = 50 + 10 * ((t / 6) % 1)
                w = [v, v, v * 1.002, v * 0.998]
                if t % 4 < 0.3:
                    w[1] = v * 0.4
                return b"\x61\xC0" + b"".join(int(x * 100).to_bytes(2, "big") for x in w + [v])
        if p == b"\x17\xFF\x00":
            return bytes([0x57, 1, 0x50, 0x0F, 0x47])         # FR sensor, history, "no signal"
        if p[:1] == b"\x12":
            return bytes([0x52, 0x00, 3, 61, 0, 62, 62, 170, 0x40])   # FR at 0 km/h, ABS regulating
        if p == b"\x82":
            return b"\xC2"
        raise lg.LinkError("negative response 12 to %s" % p.hex(" "))

    def close(self):
        pass


def ask(link, payload, quiet=False):
    if not quiet:
        print("  > %s" % bytes(payload).hex(" "))
    try:
        r = link.send_kwp(payload, timeout=1.0)
        if not quiet:
            print("  < %s" % r.hex(" "))
        return r
    except lg.LinkError as ex:
        print("  < %s" % ex)
        return None


def show(pairs):
    for k, v in pairs:
        print("      %-34s %s" % (k, v))


def read_faults(link):
    print("\n== stored faults ==")
    r = ask(link, [0x17, 0xFF, 0x00])
    if r is None:
        return
    dtcs = decode_dtcs(r)
    if not dtcs:
        print("      none")
    for code, name, text, cur, hist in dtcs:
        print("      %04X %s: %s %s" % (code, name, text, " ".join(x for x in (cur, hist) if x)))
        ff = ask(link, [0x12, 0x00, 0x04, code >> 8, code & 0xFF])
        if ff is not None:
            show(("  freeze frame " + k, v) for k, v in decode_ff(ff).items())


def watch(link, seconds, csv_path):
    """Poll 21 C0 (21 C2 every 10th poll). An event = one wheel more than max(3 km/h, 8 %) apart from the median of
    the other three while the car does over 8 km/h; printed once with its largest gap when it ends."""
    print("\n== wheel-speed watch %d s: drive over the bumps that trigger it ==" % seconds)
    csv = open(csv_path, "w") if csv_path else None
    if csv:
        csv.write("t_s,FL,FR,RL,RR,vehicle,brake\n")
    t0, n, brake, open_ev, events = time.monotonic(), 0, "", {}, 0
    last_print = 0.0
    while time.monotonic() - t0 < seconds:
        if n % 10 == 0:
            st = ask(link, [0x21, 0xC2], quiet=True)
            brake = decode_status(st)["brake pedal"] if st else brake
        r = ask(link, [0x21, 0xC0], quiet=True)
        n += 1
        if r is None:
            continue
        t = time.monotonic() - t0
        sp = decode_speeds(r)
        if csv:
            csv.write("%.3f,%s,%s\n" % (t, ",".join("%.2f" % x for x in sp), brake))
        for i, w in enumerate(WHEELS):
            others = statistics.median(sp[j] for j in range(4) if j != i)
            gap = sp[i] - others
            bad = others > 8 and abs(gap) > max(3.0, 0.08 * others)
            if bad:
                ev = open_ev.setdefault(w, [t, gap, others])
                if abs(gap) > abs(ev[1]):
                    ev[1], ev[2] = gap, others
            elif w in open_ev:
                ts, g, o = open_ev.pop(w)
                events += 1
                print("  %7.2f s  %s %+.1f km/h from the others (%.1f km/h) for %.0f ms, brake %s"
                      % (ts, w, g, o, 1000 * (t - ts), brake))
        if t - last_print >= 2:
            last_print = t
            print("  %7.2f s  FL %6.2f  FR %6.2f  RL %6.2f  RR %6.2f  veh %6.2f km/h  brake %s  (%.1f polls/s)"
                  % ((t,) + sp + (brake, n / t)))
    if csv:
        csv.close()
    print("  %d events in %d polls" % (events, n))


def probe(link, watch_s, csv_path):
    print("\n== ABS at 0x%02X ==" % ABS_ADDR)
    try:
        link.start()
    except lg.LinkError as ex:
        print("  no answer: %s" % ex)
        return False
    ask(link, [0x10, 0xC0])
    print("\n== identification ==")
    r = ask(link, [0x21, 0x80])
    if r is not None and len(r) >= 26:
        show(decode_ident(r))
    r = ask(link, [0x21, 0xB0])
    if r is not None and len(r) >= 8:
        show([("manufactured", "%02d-%02d-%02d (yy-mm-dd)" % (r[2], r[3], r[4])),
              ("after-sales date", "%02d-%02d-%02d" % (r[5], r[6], r[7]))])
    print("\n== configuration ==")
    r = ask(link, [0x21, 0xD1])
    if r is not None and len(r) >= 3:
        show([("vehicle selection", VEHICLE.get(r[2], r[2]))])
    r = ask(link, [0x21, 0x02])
    if r is not None and len(r) >= 9:
        show([("tyre circumference", "%d mm (min %d, max %d)" % (field(r, 3, 0, 16), field(r, 5, 0, 16),
                                                                 field(r, 7, 0, 16))),
              ("tyre size", TYRE.get(r[8], r[8]))])
    r = ask(link, [0x21, 0xE0])
    if r is not None and len(r) >= 3:
        show([("hydraulic fill status", FILL.get(r[2], r[2]))])
    print("\n== status ==")
    r = ask(link, [0x21, 0xC2])
    if r is not None and len(r) >= 4:
        show(decode_status(r).items())
    r = ask(link, [0x21, 0xC0])
    if r is not None and len(r) >= 12:
        show(zip(WHEELS + ("vehicle",), ("%.2f km/h" % x for x in decode_speeds(r))))
    read_faults(link)
    if watch_s:
        watch(link, watch_s, csv_path)
        read_faults(link)
    ask(link, [0x82])
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0", help="raw KKL cable, kkl:<device>")
    ap.add_argument("--watch", type=float, default=0, metavar="S", help="poll the wheel speeds for S seconds")
    ap.add_argument("--csv", dest="log_path", help="with --watch: write every poll to this CSV file")
    ap.add_argument("--mock", action="store_true", help="canned answers, no hardware")
    args = ap.parse_args()
    if not args.mock and not args.port.startswith("kkl:"):
        sys.exit("needs the raw KKL cable: --port kkl:/dev/ttyUSB0")
    link = MockAbs() if args.mock else AbsLink(args.port[4:])
    print("adapter:", link.setup_adapter())
    try:
        probe(link, args.watch, args.log_path)
    finally:
        if not args.mock:
            link.ser.close()


if __name__ == "__main__":
    main()
