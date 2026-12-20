#!/usr/bin/env python3
"""Identify the dash lamps the engine ECU drives (FIRMWARE §18 item 18) with the ECU's own actuator test.

  python3 -I projects/features/lamp_test.py --port kkl:/dev/ttyUSB0 --lid 94 --cycles 3   # FDB4.9 (MIL candidate)
  python3 -I projects/features/lamp_test.py --port kkl:/dev/ttyUSB0 --lid 9E --cycles 3   # FDB4.8 (coolant lamp)
  python3 -I projects/features/lamp_test.py --port kkl:sim --lid 94                       # simulated line

Ignition on, engine OFF. The tool waits for the ECU (5-baud init, retried until it answers), sends the actuator test
at once and then reads the lamp block (logger `--lids EC`) to show the output bits while you watch the dash.

What it may send, nothing else (on top of the logger's read-only set): `30 <LID> 00 <cycles>` (start) and
`30 <LID> 11 00` (stop), LID 0x94 or 0x9E only. Both are class-1 output tests (`diag_act_force_on` 0x1328DA: channel 7
→ FDB4.9, channel 4 → FDB4.8); descriptor cal 0x17B4 / 0x17A8 = `00 7D 7D 0A`: 125 × 8 ms on, 125 × 8 ms off, at most
10 cycles; the ECU restores the output afterwards (`diag_act_stop` 0x132788) and aborts the test when the engine turns
(`diag_act_runner` 0x1325BE). Access byte 0x4F: accepted only while the immobilizer has not authorised the engine
(key-on window, FIRMWARE §14.1, §18 item 15); outside it the ECU answers 7F 30 22.
"""
import argparse
import importlib.util
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
spec = importlib.util.spec_from_file_location("logger", os.path.join(ROOT, "projects", "logger", "logger.py"))
lg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lg)

LAMPS = {0x94: "FDB4.9 = MIL (check-engine lamp)", 0x9E: "FDB4.8 = coolant warning lamp"}   # car 2026-12-20


def lamp_requests(lid, cycles):
    return [[0x30, lid, 0x00, cycles], [0x30, lid, 0x11, 0x00]]


class LampKwp(lg.KLineKwp):
    """The logger's raw K-line link plus exactly the two lamp-test requests of one LID."""
    allowed = []

    def send_kwp(self, payload, timeout=1.0, p3=None):
        if payload[0] != 0x30:
            return super().send_kwp(payload, timeout, p3)
        if list(payload) not in self.allowed:
            raise ValueError("refused: only %s" % self.allowed)
        saved = lg.ALLOWED_SIDS
        lg.ALLOWED_SIDS = saved | {0x30}
        try:
            return super().send_kwp(payload, timeout, p3)
        finally:
            lg.ALLOWED_SIDS = saved


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0")
    ap.add_argument("--lid", default="94", choices=["94", "9E", "9e"])
    ap.add_argument("--cycles", type=int, default=3, help="blinks, 1-10 (1 s on, 1 s off each)")
    ap.add_argument("--wait", type=float, default=60, help="seconds to wait for the ECU after you switch the key on")
    ap.add_argument("--delay", type=float, default=0, help="seconds between the connect and the test (keeps the session "
                    "alive with TesterPresent; the immobilizer may close the key-on window meanwhile)")
    a = ap.parse_args()
    lid, cycles = int(a.lid, 16), max(1, min(10, a.cycles))
    if not a.port.startswith("kkl:"):
        sys.exit("raw KKL cable only (kkl:/dev/ttyUSB0 or kkl:sim)")
    LampKwp.allowed = lamp_requests(lid, cycles)
    kwp = LampKwp(a.port[4:], "C0")
    kwp.P3_S = lg.P3_ECU_S
    links = lg.Links(kwp, [lg.DDLI_LAMPS_KEY])
    print("waiting for the ECU: ignition ON, engine OFF (%.0f s)" % a.wait, flush=True)
    end = time.monotonic() + a.wait
    while True:
        try:
            kwp.connect()
            break
        except Exception as ex:
            if time.monotonic() > end:
                sys.exit("no answer: %s" % ex)
            time.sleep(0.3)
    t_conn = time.monotonic()
    while time.monotonic() - t_conn < a.delay:            # keep the session alive until the test starts
        kwp.send_kwp([0x3E])
        time.sleep(0.5)
    t0 = time.monotonic()
    if a.delay:
        print("%.1f s after connect: starting the test" % (t0 - t_conn), flush=True)
    r = kwp.send_kwp([0x30, lid, 0x00, cycles])
    print("%.1f s  30 %02X 00 %02X -> %s" % (0, lid, cycles, bytes(r).hex(" ")), flush=True)
    if bytes(r)[:3] != bytes([0x70, lid, 0x01]):             # car 2026-12-20: `70 94 01` (LID echoed)
        print("not started: 7F 30 22 = key-on window over (immobilizer authorised) or engine turning; "
              "7F 30 11 = channel refused. Ignition off ~30 s and try again.")
        kwp.close()
        return 1
    print("watch the dash: %d blinks on %s (stock timing 1 s on, 1 s off; the gesture image sets 248 ms for the MIL)"
          % (cycles, LAMPS[lid]), flush=True)
    links.last = kwp
    links.ddli_define()
    prev = None
    try:
        while time.monotonic() - t0 < 2 * cycles + 3:
            for key, data in links.cycle([lg.DDLI_LAMPS_KEY]):
                v = lg.decode(key, data)
                now = (v["out_b9"], v["out_b8"], v["mil_req"], v["ct_lamp_req"])
                if now != prev:
                    print("%.1f s  FDB4.9=%d FDB4.8=%d  FD70.10=%d FD70.9=%d  (FDB4 %s, rpm %d)"
                          % ((time.monotonic() - t0,) + now + (v["fdb4"], v["rpm"])), flush=True)
                    prev = now
    finally:
        links.ddli_stop()
        try:
            r = kwp.send_kwp([0x30, lid, 0x11, 0x00])
            print("30 %02X 11 00 -> %s (test stopped / output returned)" % (lid, bytes(r).hex(" ")))
        except Exception as ex:
            print("stop request: %s (normal once the cycles are over: the ECU stops the test itself)" % ex)
        kwp.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
