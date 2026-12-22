#!/usr/bin/env python3
"""Live dashboard for the EMS3132 K-line logger: a local web page fed by the same read-only link code as logger.py.

  python3 -I projects/logger/gui_logger.py                  # then open http://127.0.0.1:8770
  python3 -I projects/logger/gui_logger.py --mock           # fake ECU, no hardware
  python3 -I projects/logger/gui_logger.py --port kkl:sim   # simulated K-line: engine ECU, UCH and ABS

Standard library only, no internet needed (the page has no external assets). The server owns the adapter; the page
connects/disconnects, picks the LID preset and starts/stops CSV recording (same columns as logger.py, raw hex
included) into projects/logger/logs/. Read-only: logger.py's SID whitelist (10/21/3E/82) applies; the "block" presets
add the fixed E1 definition (2C E1, ECU RAM table only, logger.py DDLI_ADDRS).
"""
import argparse
import csv
import datetime as _dt
import importlib.util
import json
import os
import queue
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("logger", os.path.join(HERE, "logger.py"))
lg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lg)

PRESETS = {                                    # name: LIDs polled round-robin
    "block": ["E1"],                           # custom E1 block (A2 + A4 values), 22 Hz on the car, raw cable only
    "block+uch": ["E1", "26DC", "26DD", "26DE"],
    "block+all": ["E1", "26DC", "26DD", "26DE", "01C0", "01C2"],
    "launch": ["EB"],                          # launch block: E1 stream with the two-step cells, 22 Hz, raw cable
    "launch+mode": ["ED"],                     # feature block: launch cells + gesture mode, set rpm, skipped sparks
    "fast": ["A2"],                            # ~3.7 Hz on the KW901; raw KKL cable 25 Hz (car, P3 5 ms)
    "engine": ["A2", "A4"],
    "drive": ["A2", "A3", "A4", "AA"],
    "idle": ["A2", "A7", "AB"],
    "faults": ["A2", "AF", "AD"],              # fault words decoded to P-codes (FIRMWARE §14.5)
    "uch": ["26DC", "26DD", "26DE"],           # body computer: inputs, outputs, coded values (KKL cable only)
    "abs": ["01C0", "01C2"],                   # ABS: wheel speeds, status (KKL cable only)
    "ecu+uch": ["A2", "A4", "26DC", "26DD", "26DE"],   # UCH read once per second between engine rows
    "ecu+abs": ["A2", "A4", "01C0", "01C2"],
    "all": ["A2", "A4", "26DC", "26DD", "26DE", "01C0", "01C2"],
}
LOG_DIR = os.path.join(HERE, "logs")


class Engine(threading.Thread):
    """Owns the link. Commands come in through a queue; samples and state go out to SSE subscribers."""

    def __init__(self, args):
        super().__init__(daemon=True)
        self.args = args
        self.cmds = queue.Queue()
        self.subs = []
        self.lock = threading.Lock()
        self.state = {"link": "idle", "port": args.port, "ver": args.ver, "preset": "engine", "mock": args.mock,
                      "adapter": "", "vin": "", "ident": "", "rate": 0, "cycle_ms": 0, "errors": 0,
                      "rec": None, "rec_rows": 0, "msg": "", "tps_closed": lg.TPS_CLOSED, "tps_wot": lg.TPS_WOT}
        self.ser = self.kwp = self.links = None
        self.rec = None

    # ---- outbound
    def publish(self, kind, data):
        msg = "event: %s\ndata: %s\n\n" % (kind, json.dumps(data))
        with self.lock:
            for q in list(self.subs):
                try:
                    q.put_nowait(msg)
                except queue.Full:
                    pass

    def set(self, **kw):
        self.state.update(kw)
        self.publish("state", self.state)

    def note(self, text):
        self.set(msg="%s %s" % (time.strftime("%H:%M:%S"), text))
        print(text, file=sys.stderr, flush=True)

    # ---- link
    def open_link(self):
        a = self.state
        self.set(link="connecting")
        lg.DECODE = lg.DECODE_BY_VER[a["ver"]]
        if a["port"].startswith("kkl:") and not a["mock"]:       # raw K-line cable (or kkl:sim), no ELM
            self.kwp = lg.KLineKwp(a["port"][4:], "C0")
            self.kwp.P3_S = lg.P3_ECU_S
            self.ser = self.kwp.ser
        else:
            ns = argparse.Namespace(mock=a["mock"], port=a["port"], baud=38400, ver=a["ver"])
            self.ser = lg.open_port(ns)
            self.kwp = lg.Kwp(lg.Elm327(self.ser), "C0", True)
        self.links = lg.Links(self.kwp, self.lids(), note=self.note)
        adapter = self.kwp.setup_adapter()
        self.links.connect()
        vin = ident = ""
        if self.links.need_ecu:
            lg.learn_tps_closed(self.kwp)
            try:
                vin = bytes(self.kwp.read_lid(0x81))[:17].decode("ascii", "replace")
                ident = " ".join("%02X" % x for x in self.kwp.read_lid(0x80))
            except lg.LinkError as ex:
                self.note("ident read failed: %s" % ex)
        self.set(link="live", adapter=adapter, vin=vin, ident=ident, tps_closed=lg.TPS_CLOSED, errors=0,
                 fault_names={lg.fault_label(i): m or "no code" for i, (_, _, _, m) in lg.FAULT_IDS.items()})
        self.note("connected (%s decoding)" % a["ver"].upper())

    def close_link(self):
        self.stop_rec()
        try:
            if self.links:
                self.links.close()
            if self.ser:
                self.ser.close()
        except Exception:
            pass
        self.ser = self.kwp = self.links = None
        self.set(link="idle", rate=0)

    # ---- recording
    def lids(self):
        return [int(x, 16) for x in PRESETS[self.state["preset"]]]

    def start_rec(self):
        os.makedirs(LOG_DIR, exist_ok=True)
        lids = self.lids()
        cols, keymap = lg.columns(lids)
        path = os.path.join(LOG_DIR, _dt.datetime.now().strftime("gui_%Y%m%d_%H%M%S.csv"))
        fh = open(path, "w", newline="")
        w = csv.writer(fh)
        w.writerow(["time", "t_s", "cycle_ms"] + cols + ["raw_%s" % lg.kname(l) for l in lids])
        self.rec = {"fh": fh, "w": w, "cols": cols, "keymap": keymap, "lids": lids, "t0": time.monotonic()}
        self.set(rec=os.path.relpath(path, os.path.join(HERE, "..", "..")), rec_rows=0)
        self.note("recording to %s" % self.state["rec"])

    def stop_rec(self):
        if self.rec:
            self.rec["fh"].close()
            self.note("saved %d rows to %s" % (self.state["rec_rows"], self.state["rec"]))
            self.rec = None
            self.set(rec=None)

    # ---- command handling
    def handle(self, c):
        op = c.get("op")
        if op == "connect":
            for k in ("port", "ver", "preset"):
                if c.get(k):
                    self.state[k] = c[k]
            self.state["mock"] = bool(c.get("mock", self.state["mock"]))
            if self.kwp:
                self.close_link()
            try:
                self.open_link()
            except Exception as ex:
                self.close_link()
                self.set(link="error")
                self.note("connect failed: %s" % ex)
        elif op == "disconnect":
            self.close_link()
            self.note("disconnected")
        elif op == "preset" and c.get("preset") in PRESETS and not self.rec:
            nodes = lambda: {k >> 8 for k in self.lids() if k > 0xFF} | ({0} if min(self.lids()) <= 0xFF else set())
            before = nodes()
            self.set(preset=c["preset"])
            if self.kwp and before != nodes():
                self.note("preset changes the nodes polled: reconnect")
                self.close_link()
        elif op == "record":
            if self.rec:
                self.stop_rec()
            elif self.kwp:
                self.start_rec()

    def run(self):
        fails = 0
        t_cycles = []                          # (time, requests) of the rows of the last 5 s
        while True:
            try:
                while True:
                    c = self.cmds.get(timeout=0 if self.kwp else 0.5)
                    self.handle(c)
            except queue.Empty:
                pass
            if not self.kwp:
                continue
            lids = self.lids()
            tc = time.monotonic()
            vals, raws, cols = {}, {}, {}
            try:
                got = self.links.cycle(lids)
                for lid, data in got:
                    raws[lg.kname(lid)] = "".join("%02X" % x for x in data)
                    for k, v in lg.decode(lid, data).items():
                        vals.setdefault(k, v)
                        cols[(lid, k)] = v
                fails = 0
            except lg.LinkError as ex:
                lid = getattr(ex, "key", lids[0])
                fails += 1
                self.set(errors=self.state["errors"] + 1)
                self.note("poll failed (%d): %s" % (fails, ex))
                if fails >= lg.MAX_FAILS:
                    try:
                        time.sleep(1.0)
                        self.links.reconnect(lid)
                        self.note("re-init of %s OK" % lg.link_name(lid))
                        fails = 0
                    except Exception as ex2:
                        self.note("re-init failed: %s" % ex2)
                        if fails >= lg.MAX_FAILS + lg.MAX_REINITS:
                            self.close_link()
                            self.set(link="error")
                continue
            now = time.monotonic()
            t_cycles = [x for x in t_cycles if now - x[0] < 5] + [(now, len(got))]
            span = now - t_cycles[0][0]
            rate = sum(n for _, n in t_cycles[1:]) / span if span else 0
            rows = (len(t_cycles) - 1) / span if span else 0
            self.state.update(rate=round(rate, 2), rows=round(rows, 2), cycle_ms=round((now - tc) * 1000))
            if self.rec and self.rec["lids"] == lids:
                r = self.rec
                row = [_dt.datetime.now().isoformat(timespec="milliseconds"), round(tc - r["t0"], 3),
                       self.state["cycle_ms"]]
                by_col = {r["keymap"][key]: v for key, v in cols.items()}
                row += [by_col.get(c.split("[")[0], "") for c in r["cols"]]
                row += [raws.get(lg.kname(l), "") for l in lids]
                r["w"].writerow(row)
                r["fh"].flush()
                self.state["rec_rows"] += 1
            self.publish("sample", {"t": time.time(), "v": vals, "raw": raws, "rate": self.state["rate"],
                                    "rows": self.state["rows"],
                                    "cycle_ms": self.state["cycle_ms"], "rec_rows": self.state["rec_rows"]})


def make_handler(engine):
    page = os.path.join(HERE, "gui", "index.html")

    class H(BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def _send(self, code, body, ctype):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Cache-Control", "no-store")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_GET(self):
            if self.path in ("/", "/index.html"):
                self._send(200, open(page, "rb").read(), "text/html; charset=utf-8")
            elif self.path == "/api/state":
                self._send(200, json.dumps({"state": engine.state, "presets": PRESETS}).encode(), "application/json")
            elif self.path == "/events":
                q = queue.Queue(maxsize=200)
                with engine.lock:
                    engine.subs.append(q)
                self.send_response(200)
                self.send_header("Content-Type", "text/event-stream")
                self.send_header("Cache-Control", "no-store")
                self.end_headers()
                try:
                    self.wfile.write(("event: state\ndata: %s\n\n" % json.dumps(engine.state)).encode())
                    self.wfile.flush()
                    while True:
                        try:
                            msg = q.get(timeout=15)
                        except queue.Empty:
                            msg = ": ping\n\n"
                        self.wfile.write(msg.encode())
                        self.wfile.flush()
                except (BrokenPipeError, ConnectionResetError):
                    pass
                finally:
                    with engine.lock:
                        engine.subs.remove(q)
            else:
                self._send(404, b"not found", "text/plain")

        def do_POST(self):
            if self.path != "/api/cmd":
                return self._send(404, b"not found", "text/plain")
            n = int(self.headers.get("Content-Length", 0))
            try:
                engine.cmds.put(json.loads(self.rfile.read(n) or b"{}"))
                self._send(200, b'{"ok":true}', "application/json")
            except ValueError:
                self._send(400, b'{"ok":false}', "application/json")

    return H


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0",
                    help="adapter: kkl:/dev/ttyUSB0 (raw KKL cable), bt:<MAC> or /dev/ttyUSB0 / COM5 (ELM); editable in the page")
    ap.add_argument("--ver", default="e2", choices=sorted(lg.DECODE_BY_VER), help="decode table (car: e2)")
    ap.add_argument("--mock", action="store_true", help="fake adapter and ECU")
    ap.add_argument("--http", type=int, default=8770, help="local web port")
    args = ap.parse_args()
    engine = Engine(args)
    engine.start()
    srv = ThreadingHTTPServer(("127.0.0.1", args.http), make_handler(engine))
    print("dashboard: http://127.0.0.1:%d  (Ctrl-C to quit)" % args.http, flush=True)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        engine.close_link()


if __name__ == "__main__":
    main()
