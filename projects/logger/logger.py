#!/usr/bin/env python3
"""
EMS3132 (Dacia Logan 1.6 8V K7M, sw S110140011A / cal 8200488276) live-data logger
over an ELM327 (Bluetooth or USB) on the OBD2 K-line, ISO 14230 / KWP2000.

*** UNTESTED ON THE CAR. ***  Written from the static reverse-engineering only
(re/FIRMWARE.md §13-14, re/questions/q_kwp_app.md, q_units.md, projects/logger/LOGGER_DESIGN.md).

*** READ-ONLY. ***  The script only ever sends these KWP services:
    0x10 StartDiagnosticSession, 0x21 ReadDataByLocalIdentifier,
    0x3E TesterPresent, 0x82 StopCommunication.
Anything else is refused by send_kwp() (whitelist). There is no write, no
security access, no IO control, no routine, no DTC clear, no flashing.

Verify the identifiers against YOUR ECU before trusting any value: run with
--probe first and compare the LID 0x81 ID string with "X7LLSRAHH6H01438".
If your ECU runs different software the LID layout may differ.

Requirements: Python 3.8+, pyserial (pip install pyserial).
Usage:
    python -I logger.py --port COM5 --probe          # one-shot check
    python -I logger.py --port COM5 --lids A2,A4     # log to CSV until Ctrl-C
    python -I logger.py --mock --probe               # dry run, no adapter needed
"""

import argparse
import csv
import datetime as _dt
import sys
import time

# ---------------------------------------------------------------- configuration
PORT = "COM5"          # Bluetooth SPP outgoing COM port (Windows) or /dev/rfcomm0, /dev/ttyUSB0
BAUD = 38400           # ignored by most BT adapters; USB ELM327 clones are 38400 or 9600
LIDS = ["A2", "A4"]    # LIDs polled round-robin (see DECODE below)
SESSION = "C0"         # StartDiagnosticSession sub-function: C0, B0, A0 or 80
INIT = "slow"          # "slow" = 5-baud init to 0x7A (ATSP4); "fast" = fast init (ATSP5)
ECU_ADDR = 0x7A        # KWP physical/init address for the enhanced dispatcher
TESTER_ADDR = 0xF1     # the ECU requires source 0xF1
MIN_GAP_S = 0.055      # P3: minimum gap between ECU reply and next request
CMD_TIMEOUT_S = 3.0    # host-side timeout waiting for the ELM '>' prompt
INIT_TIMEOUT_S = 8.0   # the first request also does the 5-baud init (~2.5 s)
RESP_COUNT_SUFFIX = True   # append " 1" so the ELM returns after one response (ELM v1.3+)
MAX_FAILS = 3          # consecutive failed polls before re-init
MAX_REINITS = 5        # consecutive failed re-inits before giving up

ALLOWED_SIDS = {0x10, 0x21, 0x3E, 0x82}      # read-only whitelist; do NOT extend

NRC_TEXT = {0x10: "generalReject", 0x11: "serviceNotSupported", 0x12: "subFunctionNotSupported/invalidFormat",
            0x21: "busyRepeatRequest", 0x22: "conditionsNotCorrect", 0x78: "responsePending"}


# ---------------------------------------------------------------- decode table
# Each LID: (expected data length after "61 <LID>", [fields]).
# Field: (name, unit, (offsets...), fn(*bytes) -> value). Sources: LOGGER_DESIGN.md §3.
def _word(h, l):
    return h * 256 + l


def _map_kpa(x):           # ECU's own OBD PID 0x0B conversion (0x124FA8); sensor fit to be confirmed on car
    return round(x * 92 / 256) + 10


def _temp(x):              # coolant / IAT, OBD PID 05/0F convention
    return round(0.625 * x - 40, 1)


def _o2(x):                # OBD: raw*125/64 * 0.005 V
    return round(x * 0.009766, 3)


def _tps(x):
    return round(x * 100 / 255, 1)


def _adv(x):               # 0.375 deg/bit, TDC at raw ~61 (+-1 deg, confirm with timing light)
    return round(0.375 * x - 23, 2)


def _injms(h, l):          # 4 us T1 ticks, excludes dead-time adder F762
    return round(_word(h, l) * 0.004, 3)


def _raw(x):
    return x


def _bit(n):
    return lambda lo, hi: ((hi << 8 | lo) >> n) & 1


RPM = lambda h, l: _word(h, l)

DECODE = {
    0xA2: (18, [
        ("idle_sw", "flag", (0, 1), _bit(5)),
        ("wot", "flag", (0, 1), _bit(6)),
        ("ac_req", "flag", (0, 1), _bit(15)),
        ("rpm", "rpm", (7, 8), RPM),
        ("map", "kPa", (9,), _map_kpa),
        ("tps", "%", (10,), _tps),
        ("o2_up", "V", (11,), _o2),
        ("o2_down", "V", (12,), _o2),
        ("ect", "C", (13,), _temp),
        ("iat", "C", (14,), _temp),
        ("batt", "V", (15,), lambda x: round(x / 8, 2)),
        ("E3AF", "raw", (16,), _raw),
        ("E0EC", "raw", (17,), _raw),
    ]),
    0xA3: (14, [
        ("rpm", "rpm", (9, 10), RPM),
        ("speed", "km/h", (11,), _raw),
        ("ac_torque", "raw", (12,), _raw),
        ("pin18_v", "V", (13,), lambda x: round(0.180 + 0.01314 * 2 * x, 3)),
    ]),
    0xA4: (16, [
        ("rpm", "rpm", (10, 11), RPM),
        ("E3D9", "raw", (12,), _raw),
        ("inj_ms", "ms", (13, 14), _injms),
        ("adv", "degBTDC", (15,), _adv),
    ]),
    0xA6: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("E3D9", "raw", (12,), _raw),
        ("E0C5", "raw", (13,), _raw),
        ("E31D", "raw", (14,), _raw),
        ("o2_up", "V", (15,), _o2),
        ("o2_down", "V", (16,), _o2),
    ]),
    0xA7: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("E3D9", "raw", (12,), _raw),
        ("idle_target", "rpm", (14, 15), RPM),
        ("E22D", "raw", (16,), _raw),
    ]),
    0xA9: (24, [
        ("rpm", "rpm", (0, 1), RPM),
        ("batt", "V", (2,), lambda x: round(x / 8, 2)),
        ("map", "kPa", (3,), _map_kpa),
        ("tps", "%", (4,), _tps),
        ("ect", "C", (5,), _temp),
        ("iat", "C", (6,), _temp),
        ("o2_up", "V", (7,), _o2),
        ("o2_down", "V", (8,), _o2),
        ("speed", "km/h", (9,), _raw),
        ("tps_closed_learn", "raw", (10,), _raw),
        ("baro", "kPa", (11,), lambda x: _map_kpa(255 - x)),
        ("E3AF", "raw", (12,), _raw),
        ("E12B", "raw", (13,), _raw),
    ]),
    0xAA: (12, [
        ("rpm", "rpm", (0, 1), RPM),
        ("E3D9", "raw", (2,), _raw),
        ("lam_adapt_add", "counts", (3,), lambda x: x - 128),
        ("lam_adapt_mul", "%", (4,), lambda x: round((x - 128) * 100 / 128, 1)),
        ("inj_ms", "ms", (5, 6), _injms),
        ("adv", "degBTDC", (7,), _adv),
        ("E0C5", "raw", (8,), _raw),
        ("E31D", "raw", (9,), _raw),
        ("E36F", "raw", (10,), _raw),
        ("E36E", "raw", (11,), _raw),
    ]),
    0xAB: (10, [
        ("rpm", "rpm", (0, 1), RPM),
        ("idle_target", "rpm", (2, 3), RPM),
        ("E391", "raw", (4,), _raw),
        ("idle_adapt_E7CF", "raw", (5,), _raw),
    ]),
    # Session 0x80 only (access 0x08, derived - confirm on car). Raw 10-bit ADC words.
    0x95: (24, [("adc%d_v" % ch, "V", (2 * i, 2 * i + 1),
                 lambda h, l: round(((h << 8 | l) & 0x3FF) * 5 / 1023, 3))
                for i, ch in enumerate(range(15, 3, -1))]),
}


# ---------------------------------------------------------------- transport
class LinkError(Exception):
    pass


class Elm327:
    def __init__(self, ser, verbose=False):
        self.ser = ser
        self.verbose = verbose
        self.last_rx = 0.0

    def _log(self, *a):
        if self.verbose:
            print("   ", *a, file=sys.stderr)

    def cmd(self, text, timeout=CMD_TIMEOUT_S):
        """Send one line, return the lines before the '>' prompt."""
        self.ser.reset_input_buffer()
        self.ser.write((text + "\r").encode("ascii"))
        self._log(">>", text)
        buf = b""
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            chunk = self.ser.read(self.ser.in_waiting or 1)
            if chunk:
                buf += chunk
                if b">" in chunk:
                    break
        else:
            raise LinkError("timeout waiting for ELM prompt after %r" % text)
        lines = [l.strip() for l in buf.replace(b">", b"").decode("ascii", "replace").replace("\n", "\r").split("\r")]
        lines = [l for l in lines if l and l != text]
        self._log("<<", lines)
        return lines

    def at(self, text, need_ok=True):
        lines = self.cmd(text)
        if need_ok and not any("OK" in l for l in lines):
            raise LinkError("adapter refused %s: %s" % (text, lines))
        return lines


def parse_frames(lines):
    """Turn ELM hex lines (headers on) into a list of (src, data) KWP frames. Checks length and checksum."""
    frames = []
    for line in lines:
        up = line.upper()
        if up.startswith(("BUS INIT", "SEARCHING")):
            if "ERROR" in up:
                raise LinkError(line)
            continue
        if any(e in up for e in ("NO DATA", "UNABLE", "ERROR", "STOPPED", "BUFFER FULL", "?")):
            raise LinkError(line)
        hx = up.replace(" ", "")
        if not hx or len(hx) % 2 or any(c not in "0123456789ABCDEF" for c in hx):
            continue
        b = list(bytes.fromhex(hx))
        if len(b) >= 4 and b[0] & 0x80:                     # header: fmt tgt src [len] data [cs]
            n, i = b[0] & 0x3F, 3
            if n == 0:
                n, i = b[3], 4
            data = b[i:i + n]
            if len(data) != n:
                raise LinkError("short frame (adapter truncated? need ATAL): " + line)
            rest = b[i + n:]
            if rest and (sum(b[:i + n]) & 0xFF) != rest[0]:
                raise LinkError("checksum mismatch: " + line)
            frames.append((b[2], data))
        else:                                               # adapter ignored ATH1: bare data
            frames.append((None, b))
    return frames


class Kwp:
    def __init__(self, elm, session=SESSION, init=INIT, resp_count=RESP_COUNT_SUFFIX):
        self.elm = elm
        self.session = int(session, 16)
        self.init = init
        self.resp_count = resp_count
        self.t_last = 0.0

    def setup_adapter(self):
        e = self.elm
        e.cmd("ATZ", timeout=5)
        time.sleep(0.5)
        ver = " ".join(e.cmd("ATI"))
        for c in ("ATE0", "ATL0", "ATS0", "ATH1", "ATAL"):
            e.at(c)
        e.at("ATSP4" if self.init == "slow" else "ATSP5")
        e.at("ATIIA%02X" % ECU_ADDR)
        e.at("ATKW0")
        e.at("ATSH82%02X%02X" % (ECU_ADDR, TESTER_ADDR))
        e.at("ATWM81%02X%02X3E" % (ECU_ADDR, TESTER_ADDR))
        e.at("ATSW32")
        e.at("ATST32")
        e.at("ATAT1")
        return ver

    def send_kwp(self, payload, timeout=CMD_TIMEOUT_S):
        """Send one KWP request (service bytes only). Returns response data incl. positive SID."""
        sid = payload[0]
        if sid not in ALLOWED_SIDS:
            raise ValueError("SID 0x%02X refused: logger is read-only" % sid)
        wait = MIN_GAP_S - (time.monotonic() - self.t_last)
        if wait > 0:
            time.sleep(wait)
        req = "".join("%02X" % x for x in payload)
        for _ in range(4):                                   # retries for NRC 0x21 / 0x78
            lines = self.elm.cmd(req + (" 1" if self.resp_count else ""), timeout)
            self.t_last = time.monotonic()
            frames = parse_frames(lines)
            for src, data in frames:
                if src not in (None, ECU_ADDR) or not data:
                    continue
                if data[0] == sid + 0x40:
                    return data
                if data[0] == 0x7F and len(data) >= 3 and data[1] == sid:
                    if data[2] in (0x21, 0x78):
                        time.sleep(0.1)
                        break
                    raise LinkError("negative response %02X %s to %s" % (data[2], NRC_TEXT.get(data[2], "?"), req))
            else:
                raise LinkError("no matching response to %s: %s" % (req, lines))
        raise LinkError("ECU stayed busy for %s" % req)

    def connect(self):
        """Close any old link, then StartDiagnosticSession (the ELM does the bus init on this first request)."""
        try:
            self.elm.at("ATPC", need_ok=False)
        except LinkError:
            pass
        r = self.send_kwp([0x10, self.session], timeout=INIT_TIMEOUT_S)
        if len(r) < 2 or r[1] != self.session:
            raise LinkError("unexpected session response %s" % r)

    def read_lid(self, lid):
        r = self.send_kwp([0x21, lid])
        if len(r) < 2 or r[1] != lid:
            raise LinkError("LID mismatch: asked %02X got %s" % (lid, r[:2]))
        return r[2:]

    def close(self):
        try:
            self.send_kwp([0x82], timeout=1.0)
        except Exception:
            pass
        try:
            self.elm.at("ATPC", need_ok=False)
        except Exception:
            pass


def decode(lid, data):
    exp, fields = DECODE[lid]
    if len(data) != exp:
        raise LinkError("LID %02X: %d bytes, expected %d (different software?)" % (lid, len(data), exp))
    return {name: fn(*(data[o] for o in offs)) for name, unit, offs, fn in fields}


def columns(lids):
    """CSV columns; a field name used by several LIDs gets the LID appended (rpm_A2, rpm_A4)."""
    count = {}
    for lid in lids:
        for f in DECODE[lid][1]:
            count[f[0]] = count.get(f[0], 0) + 1
    cols, keymap = [], {}
    for lid in lids:
        for name, unit, _, _ in DECODE[lid][1]:
            col = name if count[name] == 1 else "%s_%02X" % (name, lid)
            keymap[(lid, name)] = col
            cols.append("%s[%s]" % (col, unit))
    return cols, keymap


# ---------------------------------------------------------------- mock adapter (dry run, no hardware)
class MockSerial:
    """Fake ELM327 + ECU answering with plausible frames, for testing the script without a car."""

    def __init__(self):
        self.out = b""
        self.t0 = time.monotonic()

    @property
    def in_waiting(self):
        return len(self.out)

    def reset_input_buffer(self):
        self.out = b""

    def read(self, n=1):
        d, self.out = self.out[:n], self.out[n:]
        return d

    def write(self, b):
        t = b.decode().strip().upper().replace(" ", "")
        if t.startswith("AT"):
            r = {"ATZ": "ELM327 v1.5", "ATI": "ELM327 v1.5"}.get(t, "OK")
        else:
            r = self._ecu(bytes.fromhex(t[:-1] if len(t) % 2 else t))
        self.out += (r + "\r\r>").encode()
        return len(b)

    def _ecu(self, req):
        sid = req[0]
        k = time.monotonic() - self.t0
        rpm = int(850 + 2500 * (k % 4) / 4)
        if sid == 0x10:
            data = [0x50, req[1]]
        elif sid == 0x21 and req[1] == 0x81:
            data = [0x61, 0x81] + list(b"X7LLSRAHH6H01438") + [0x36, 0x88, 0x42]
        elif sid == 0x21 and req[1] in DECODE:
            n = DECODE[req[1]][0]
            data = [0x61, req[1]] + [0x80] * n
            body = data[2:]
            for name, unit, offs, fn in DECODE[req[1]][1]:
                if name == "rpm":
                    body[offs[0]], body[offs[1]] = rpm >> 8, rpm & 0xFF
                elif name == "inj_ms":
                    body[offs[0]], body[offs[1]] = 0x02, 0x9A   # 666 * 4 us = 2.66 ms
            data[2:] = body
        elif sid == 0x21:
            data = [0x7F, 0x21, 0x12]
        elif sid in (0x3E, 0x82):
            data = [sid + 0x40]
        else:
            data = [0x7F, sid, 0x11]
        frame = [0x80 | len(data), TESTER_ADDR, ECU_ADDR] + data
        frame.append(sum(frame) & 0xFF)
        pre = "BUS INIT: ...OK\r" if sid == 0x10 else ""
        return pre + "".join("%02X" % x for x in frame)

    def close(self):
        pass


# ---------------------------------------------------------------- main
def open_port(args):
    if args.mock:
        return MockSerial()
    try:
        import serial
    except ImportError:
        sys.exit("pyserial missing: pip install pyserial")
    return serial.Serial(args.port, args.baud, timeout=0.05)


def probe(kwp, lids):
    print("session %02X OK" % kwp.session)
    try:
        ident = kwp.read_lid(0x81)
        print("LID 81 ECU ID: %r  (this RE image: 'X7LLSRAHH6H01438')" % bytes(ident))
    except LinkError as ex:
        print("LID 81:", ex)
    for lid in lids:
        try:
            data = kwp.read_lid(lid)
            print("LID %02X raw: %s" % (lid, " ".join("%02X" % x for x in data)))
            print("        ", decode(lid, data))
        except LinkError as ex:
            print("LID %02X: %s" % (lid, ex))


def main():
    ap = argparse.ArgumentParser(description="EMS3132 K-line live-data logger (read-only, untested on car)")
    ap.add_argument("--port", default=PORT)
    ap.add_argument("--baud", type=int, default=BAUD)
    ap.add_argument("--lids", default=",".join(LIDS), help="comma list, from: " +
                    ",".join("%02X" % k for k in DECODE))
    ap.add_argument("--session", default=SESSION, choices=["C0", "B0", "A0", "80"])
    ap.add_argument("--init", default=INIT, choices=["slow", "fast"])
    ap.add_argument("--out", default=None, help="CSV path (default logan_<time>.csv)")
    ap.add_argument("--raw", action="store_true", help="also log raw hex of every LID")
    ap.add_argument("--probe", action="store_true", help="read ID + each LID once, print, exit")
    ap.add_argument("--no-count", action="store_true", help="don't append the ELM response-count digit")
    ap.add_argument("--seconds", type=float, default=0, help="stop after N seconds (0 = until Ctrl-C)")
    ap.add_argument("--mock", action="store_true", help="fake adapter+ECU, no hardware")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()

    lids = [int(x, 16) for x in args.lids.split(",") if x.strip()]
    bad = [l for l in lids if l not in DECODE]
    if bad:
        sys.exit("no decode table for LID(s) %s" % bad)

    ser = open_port(args)
    elm = Elm327(ser, args.verbose)
    kwp = Kwp(elm, args.session, args.init, not args.no_count)
    try:
        print("adapter:", kwp.setup_adapter())
        kwp.connect()
    except LinkError as ex:
        ser.close()
        sys.exit("init failed: %s\n(try --init fast, --session A0/B0/80, --no-count, -v)" % ex)

    if args.probe:
        probe(kwp, lids)
        kwp.close()
        ser.close()
        return

    cols, keymap = columns(lids)
    header = ["time", "t_s", "cycle_ms"] + cols + (["raw_%02X" % l for l in lids] if args.raw else [])
    path = args.out or _dt.datetime.now().strftime("logan_%Y%m%d_%H%M%S.csv")
    t0 = time.monotonic()
    fails = reinits = rows = 0
    print("logging LIDs %s to %s  (Ctrl-C to stop)" % (",".join("%02X" % l for l in lids), path))
    with open(path, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(header)
        try:
            while not args.seconds or time.monotonic() - t0 < args.seconds:
                tc = time.monotonic()
                row = {}
                raws = {}
                try:
                    for lid in lids:
                        data = kwp.read_lid(lid)
                        raws[lid] = "".join("%02X" % x for x in data)
                        for k, v in decode(lid, data).items():
                            row[keymap[(lid, k)]] = v
                    fails = reinits = 0
                except LinkError as ex:
                    fails += 1
                    print("poll failed (%d/%d): %s" % (fails, MAX_FAILS, ex), file=sys.stderr)
                    if fails >= MAX_FAILS:
                        while True:
                            reinits += 1
                            if reinits > MAX_REINITS:
                                raise SystemExit("link lost, giving up (CSV is saved)")
                            time.sleep(1.0)
                            try:
                                kwp.connect()
                                print("re-init OK", file=sys.stderr)
                                fails = 0
                                break
                            except LinkError as ex2:
                                print("re-init %d failed: %s" % (reinits, ex2), file=sys.stderr)
                    continue
                now = time.monotonic()
                out = [_dt.datetime.now().isoformat(timespec="milliseconds"), round(tc - t0, 3),
                       round((now - tc) * 1000)]
                out += [row.get(c.split("[")[0], "") for c in cols]
                if args.raw:
                    out += [raws.get(l, "") for l in lids]
                w.writerow(out)
                fh.flush()
                rows += 1
                if rows % 20 == 0:
                    print("%d rows, %.1f rows/s, last: %s" % (rows, rows / (now - t0),
                          {k: row[k] for k in list(row)[:6]}))
        except KeyboardInterrupt:
            pass
        finally:
            kwp.close()
            ser.close()
    print("saved %d rows to %s" % (rows, path))


if __name__ == "__main__":
    main()
