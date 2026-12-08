#!/usr/bin/env python3
"""Identify-only probe of the Logan's body computer (UCH) over the OBD K-line, raw KKL cable.

The UCH answers on the same K-line as the engine ECU (connector pin 34 of the UCH, forum pin list), at diagnostic
address 0x26 (ddt4all addressing table: "26": ["UCH", "Body Control Module"]). This script only finds out whether
and how it answers:

  1. 5-baud (slow) init to the address: prints the key bytes.
  2. if that fails and --fast is given: ISO 14230 fast init (25 ms low / 25 ms high + StartCommunication 0x81).
  3. identification: `1A 80` (ReadEcuIdentification) and, if refused, `10 C0` then `1A 80` again,
     then `21 80` (the UCH answers this one: Renault part, Siemens hardware, software version).
  4. with --states S: poll `21 DC` (input states) and `21 DD` (output states) for S seconds and print every change
     of the named bits (rear-screen defrost request and relay, doors, lights, wipers ...).
  5. `82` StopCommunication.

*** READ-ONLY. ***  Allowed services: 10, 1A, 21 (LIDs 0x80, 0xDC, 0xDD only), 3E, 82. No other LID is read, no
security access, no writes, no routines, no IO control. Nothing here reads the UCH's immobilizer or key data
(out of scope, CLAUDE.md "Scope"). Every request and answer is printed.

Usage (from the project root, ignition ON, engine off, no other tool on the line):
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --fast        # also try fast init
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --addr 26,7A  # 7A = engine ECU, control
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --fast --states 60   # watch switch states
    python3 -I projects/uch_probe/uch_probe.py --mock                                # no hardware
"""
import argparse
import importlib.util
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("logger", os.path.join(HERE, "..", "logger", "logger.py"))
lg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lg)

ALLOWED = {0x10, 0x1A, 0x21, 0x3E, 0x82}
ALLOWED_LIDS = {0x80, 0xDC, 0xDD}        # ident, input states, output states; nothing else (no immobilizer LIDs)
UCH_ADDR = 0x26

# State bits of the X90 UCH (Siemens, ident DiagVersion 09 / supplier 001 / soft 0522 / version 0500), from the
# DDT2000 definition "UCH transv 7_0": (LID, data byte after "61 LID", DDT BitOffset, name). DDT counts BitOffset
# from the MSB (value bit = 7 - offset): to be confirmed on the car with the rear-screen button. Items about the
# transponder line, the APV code LED and the lock-verification LED are left out on purpose.
STATE_BITS = [
    (0xDC, 0, 1, "in: rear-screen defrost request"), (0xDC, 0, 2, "in: rear washer"),
    (0xDC, 0, 5, "in: central-locking button unlock"), (0xDC, 0, 6, "in: central-locking button lock"),
    (0xDC, 0, 7, "in: ignition on (APC)"), (0xDC, 1, 5, "in: rear wiper"), (0xDC, 1, 7, "in: rear wiper park"),
    (0xDC, 2, 0, "in: front washer"), (0xDC, 2, 1, "in: rear doors open"), (0xDC, 2, 2, "in: front wiper park"),
    (0xDC, 2, 3, "in: front doors open"), (0xDC, 2, 4, "in: left indicator"), (0xDC, 2, 5, "in: right indicator"),
    (0xDC, 2, 6, "in: hazard switch"), (0xDC, 2, 7, "in: side lights"), (0xDC, 3, 0, "in: airbag crash line"),
    (0xDC, 3, 7, "in: front wiper interval"), (0xDC, 4, 0, "in: seat belt unbuckled"),
    (0xDC, 4, 1, "in: rear fog switch"), (0xDC, 4, 4, "in: dipped/main/front fog"),
    (0xDC, 4, 5, "in: vehicle speed pulse"), (0xDC, 5, 6, "in: engine running"),
    (0xDD, 0, 0, "out: courtesy light timed"), (0xDD, 0, 1, "out: indicator double rate"),
    (0xDD, 0, 2, "out: indicator nominal rate"), (0xDD, 0, 3, "out: left indicator"),
    (0xDD, 0, 4, "out: right indicator"), (0xDD, 0, 5, "out: unlock passenger and rear doors"),
    (0xDD, 0, 6, "out: unlock driver door"), (0xDD, 0, 7, "out: lock doors"),
    (0xDD, 1, 0, "out: courtesy light supply"), (0xDD, 1, 2, "out: rear fog light"),
    (0xDD, 1, 7, "out: front wiper"), (0xDD, 2, 0, "out: rear-screen defrost relay"),
    (0xDD, 2, 3, "out: alarm relay"), (0xDD, 2, 6, "out: rear wiper"), (0xDD, 5, 7, "out: buzzer"),
]


def check(payload):
    if payload[0] not in ALLOWED or (payload[0] == 0x21 and payload[1] not in ALLOWED_LIDS):
        raise ValueError("request %s refused: identify-only probe" % bytes(payload).hex(" "))


def show(label, data):
    txt = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    print("  %-10s %s   |%s|" % (label, data.hex(" "), txt))


class UchLink(lg.KLineKwp):
    """The logger's raw K-line transport with another target address and its own init."""

    def __init__(self, path, addr):
        super().__init__(path, "C0")
        self.addr = addr

    def send_kwp(self, payload, timeout=1.0, p3=None):
        check(payload)
        lg.ECU_ADDR = self.addr                          # the transport reads the target from this global
        lg.ALLOWED_SIDS = ALLOWED
        return super().send_kwp(payload, timeout, p3)

    def slow_init(self):
        """5-baud init. Returns the key bytes (KB1, KB2) or None."""
        if not self._quiet(0.3, 0.6):
            self.stop_periodic()
        self._five_baud(self.addr)
        sync = self._read(3, 0.6)
        if len(sync) != 3 or sync[0] != 0x55:
            print("  slow init: no sync (got %s)" % (sync.hex(" ") or "nothing"))
            return None
        time.sleep(0.03)                                 # W4
        self.ser.write(bytes([sync[2] ^ 0xFF]))
        self._read(1, 0.1)                               # our echo
        inv = self._read(1, 0.1)
        print("  slow init: sync 55, key bytes %02X %02X, address complement %s"
              % (sync[1], sync[2], inv.hex() or "none"))
        if inv != bytes([self.addr ^ 0xFF]):
            return None
        self.t_last = time.monotonic()
        return sync[1], sync[2]

    def fast_init(self):
        """ISO 14230 fast init: 25 ms low, 25 ms high, then StartCommunication. Returns its answer or None."""
        self._quiet(0.3, 0.6)
        t = time.monotonic()
        self.ser.break_condition = True
        while time.monotonic() < t + 0.025:
            pass
        self.ser.break_condition = False
        while time.monotonic() < t + 0.050:
            pass
        f = bytes([0x81, self.addr, lg.TESTER_ADDR, 0x81])
        f += bytes([sum(f) & 0xFF])
        self.ser.reset_input_buffer()
        self.ser.write(f)
        self._read(len(f), 0.05)                         # our echo
        self.t_last = time.monotonic()
        try:
            fr = self._frame(0.3)
        except lg.LinkError as ex:
            print("  fast init: %s" % ex)
            return None
        if not fr:
            print("  fast init: no answer")
            return None
        src, data = fr
        print("  fast init: answer from %02X: %s" % (src, data.hex(" ")))
        return data if data[:1] == b"\xC1" else None


class MockUch:
    """Canned answers: slow init works, 1A 80 refused until 10 C0, then a fake identification."""

    def __init__(self, path, addr):
        self.addr, self.session = addr, False

    def setup_adapter(self):
        return "mock K-line"

    def slow_init(self):
        print("  slow init: sync 55, key bytes D0 8F, address complement %02x" % (self.addr ^ 0xFF))
        return 0xD0, 0x8F

    def fast_init(self):
        return None

    def send_kwp(self, payload, timeout=1.0, p3=None):
        check(payload)
        sid = payload[0]
        if sid == 0x10:
            self.session = True
            return bytes([0x50])
        if sid == 0x1A and not self.session:
            raise lg.LinkError("negative response 12 subFunctionNotSupported/invalidFormat to 1a 80")
        if sid == 0x1A:
            return bytes([0x5A, 0x80]) + b"8200000000MOCK"
        if sid == 0x21 and payload[1] in (0xDC, 0xDD):
            k = int(time.monotonic() * 2) % 2                # the defrost button "pressed" every other 0.5 s
            if payload[1] == 0xDC:
                return bytes([0x61, 0xDC, 0x01 | (k << 6), 0, 0x01, 0, 0, 0x02])
            return bytes([0x61, 0xDD, 0, 0, k << 7, 0, 0, 0])
        if sid == 0x21:
            raise lg.LinkError("negative response 11 serviceNotSupported to 21 80")
        return bytes([sid + 0x40])

    def close(self):
        pass


def ask(link, payload):
    print("  > %s" % bytes(payload).hex(" "))
    try:
        r = link.send_kwp(payload, timeout=1.0)
        show("< answer", r)
        return r
    except lg.LinkError as ex:
        print("  < %s" % ex)
        return None


def probe(link, addr, fast, states=0):
    print("\n== address 0x%02X ==" % addr)
    kb = link.slow_init()
    if kb is None and fast:
        if link.fast_init() is None:
            print("  no answer at 0x%02X" % addr)
            return False
    elif kb is None:
        print("  no answer at 0x%02X (try --fast)" % addr)
        return False
    if ask(link, [0x1A, 0x80]) is None:
        if ask(link, [0x10, 0xC0]) is not None:
            ask(link, [0x1A, 0x80])
    ask(link, [0x21, 0x80])
    if states and addr == UCH_ADDR:
        watch_states(link, states)
    ask(link, [0x82])
    return True


def decode_states(raw):
    """raw: {lid: data bytes after '61 LID'} -> {name: 0/1}"""
    out = {}
    for lid, byte, off, name in STATE_BITS:
        d = raw.get(lid)
        if d is not None and byte < len(d):
            out[name] = (d[byte] >> (7 - off)) & 1
    return out


def watch_states(link, seconds):
    """Poll 21 DC / 21 DD and print every change (plus the raw bytes) for `seconds`."""
    print("\n== state watch %d s: work the switches now (rear-screen button first) ==" % seconds)
    prev, t0 = None, time.monotonic()
    while time.monotonic() - t0 < seconds:
        raw = {}
        for lid in (0xDC, 0xDD):
            try:
                r = link.send_kwp([0x21, lid], timeout=1.0)
                raw[lid] = r[2:]
            except lg.LinkError as ex:
                print("  21 %02X: %s" % (lid, ex))
        st = decode_states(raw)
        ts = time.monotonic() - t0
        if prev is None:
            print("  %6.2f s  raw DC %s  DD %s" % (ts, raw.get(0xDC, b"").hex(" "), raw.get(0xDD, b"").hex(" ")))
            print("           on: %s" % (", ".join(k for k, v in st.items() if v) or "nothing"))
        else:
            ch = [("%s -> %d" % (k, v)) for k, v in st.items() if prev.get(k) != v]
            if ch:
                print("  %6.2f s  %s   (raw DC %s  DD %s)" % (ts, "; ".join(ch), raw.get(0xDC, b"").hex(" "),
                                                           raw.get(0xDD, b"").hex(" ")))
        prev = st
        time.sleep(0.15)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0", help="raw KKL cable, kkl:<device>")
    ap.add_argument("--addr", default="26", help="comma list of hex addresses (default 26 = UCH)")
    ap.add_argument("--fast", action="store_true", help="try fast init when the 5-baud init gets no answer")
    ap.add_argument("--states", type=float, default=0, metavar="S",
                    help="after identifying, watch the input/output state bits (21 DC / 21 DD) for S seconds")
    ap.add_argument("--mock", action="store_true", help="canned answers, no hardware")
    args = ap.parse_args()
    addrs = [int(a, 16) for a in args.addr.split(",") if a.strip()]
    if not args.mock and not args.port.startswith("kkl:"):
        sys.exit("needs the raw KKL cable: --port kkl:/dev/ttyUSB0")
    link = None
    for i, addr in enumerate(addrs):
        if i:
            time.sleep(5.5)                              # let the previous node's session time out (P3max)
        link = MockUch(None, addr) if args.mock else UchLink(args.port[4:], addr)
        if i == 0:
            print("adapter:", link.setup_adapter())
        try:
            probe(link, addr, args.fast, args.states)
        finally:
            link.close()
            if not args.mock:
                link.ser.close()


if __name__ == "__main__":
    main()
