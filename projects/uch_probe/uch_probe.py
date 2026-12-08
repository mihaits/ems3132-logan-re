#!/usr/bin/env python3
"""Identify-only probe of the Logan's body computer (UCH) over the OBD K-line, raw KKL cable.

The UCH answers on the same K-line as the engine ECU (connector pin 34 of the UCH, forum pin list), at diagnostic
address 0x26 (ddt4all addressing table: "26": ["UCH", "Body Control Module"]). This script only finds out whether
and how it answers:

  1. 5-baud (slow) init to the address: prints the key bytes.
  2. if that fails and --fast is given: ISO 14230 fast init (25 ms low / 25 ms high + StartCommunication 0x81).
  3. identification only: `1A 80` (ReadEcuIdentification) and, if refused, `10 C0` then `1A 80` again,
     then `21 80` (the engine ECU's identification LID number, tried in case the UCH uses the same one).
  4. `82` StopCommunication.

*** READ-ONLY, IDENTIFY-ONLY. ***  Allowed services: 10, 1A, 21 (LID 0x80 only), 3E, 82. No other LID is read, no
security access, no writes, no routines, no IO control. Nothing here reads the UCH's immobilizer or key data
(out of scope, CLAUDE.md "Scope"). Every request and answer is printed.

Usage (from the project root, ignition ON, engine off, no other tool on the line):
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --fast        # also try fast init
    python3 -I projects/uch_probe/uch_probe.py --port kkl:/dev/ttyUSB0 --addr 26,7A  # 7A = engine ECU, control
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
ALLOWED_LIDS = {0x80}
UCH_ADDR = 0x26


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


def probe(link, addr, fast):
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
    ask(link, [0x82])
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0", help="raw KKL cable, kkl:<device>")
    ap.add_argument("--addr", default="26", help="comma list of hex addresses (default 26 = UCH)")
    ap.add_argument("--fast", action="store_true", help="try fast init when the 5-baud init gets no answer")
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
            probe(link, addr, args.fast)
        finally:
            link.close()
            if not args.mock:
                link.ser.close()


if __name__ == "__main__":
    main()
