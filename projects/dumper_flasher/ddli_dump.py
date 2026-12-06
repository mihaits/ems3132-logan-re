#!/usr/bin/env python3
"""Partial flash read of the car's EMS3132 over K-line through DDLI (SID 0x2C) + RDLI 0xE1. No security access.

Per block of 24 bytes (raw KKL cable, `--port kkl:/dev/ttyUSB0`):
  2C E1 04                     clear the E1 definition
  2C E1 (03 pos 02 addr24) x4  three times: 12 two-byte items. The ECU keeps adding items only while each request
                               carries exactly 4 (`kwp_svc_ddli` E2 0x122FA8 sets FD16.8 otherwise)
  21 E1 04                     read the list. This also starts a periodic repeat every ~48 ms...
  21 E1 05                     ...so it is stopped at once, sent inside the gap after the reply (P3 = 0)
The ECU accepts requests with no P3 gap (measured 2026-12-06), so the cable runs with P3 = 2 ms: ~100 B/s, which is
the K-line wire speed for this request pattern (~170 bytes on the wire per 24 bytes read).
With an ELM327 (8-byte request limit) each definition holds a single item and the periodic stream cannot be
stopped cleanly: usable only for a few words.

Only the ECU's DDLI definition table in RAM is written; flash is never touched. Windows: E2 `diag_mem_range_check`
(re/e2/questions/q_kwp_app.md §5), confirmed on the car: cal 0x10805E-0x10ADFF, program 0x1104F0-0x13FFFF and the two
14-byte headers. Not readable this way: boot block, EEPROM emulation, cal 0x10AE00-0x10FFFF, program header
0x11000E-0x1104EF.

Checks: every frame's KWP checksum and echo; the calibration ID field (cal 0x235C, the source of LID 0x80) against a
live `21 80`; a re-read of random blocks at the end (`--verify`, default 3 %).

Output: <out>.bin (256 KB image, 0xFF where not read), <out>.map (1 byte per 2-byte word: 1 = read),
<out>.nv (64-byte RAM snapshot of the NV adaptives 0xE7C0-0xE7FF), <out>.json (live stats). Resumable: rerun with
the same --out. `--http 8771` serves live stats at http://127.0.0.1:8771.

  python3 -I projects/dumper_flasher/ddli_dump.py --port kkl:/dev/ttyUSB0 --out projects/dumper_flasher/dumps/car --http 8771
"""
import argparse
import importlib.util
import json
import os
import random
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("logger", os.path.join(HERE, "..", "logger", "logger.py"))
lg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(lg)
lg.ALLOWED_SIDS = {0x10, 0x21, 0x2C, 0x3E, 0x82}   # this tool only: + DDLI (RAM definition table, no flash access)

BASE = 0x100000
SIZE = 0x40000
REGIONS = [                                          # (name, start, end, step): step > 2 = sparse sample
    ("cal header", 0x108000, 0x10800E, 2),
    ("prog header", 0x110000, 0x11000E, 2),
    ("program sample", 0x110500, 0x140000, 0x400),   # one word per KB: which software is it?
    ("calibration", 0x10805E, 0x10AE00, 2),
    ("program", 0x1104F0, 0x140000, 2),
]
NV = (0x00E7C0, 0x00E800)                            # RAM copy of the NV adaptives (lambda trims, knock, baro)
CAL_ID = 0x10A35C                                    # E2 cal 0x235C: LID 0x80 source (22 bytes + 2 pad; 9-13 overwritten)
REFS = {"E2": "logan16_S110140011A_E2_full.bin", "E3": "logan16_S110140023A_E3_full.bin"}
PAGE = 0x100                                         # granularity of the GUI map


def load_refs():
    d = os.path.join(HERE, "..", "..", "firmware", "extracted")
    return {k: open(os.path.join(d, f), "rb").read() for k, f in REFS.items() if os.path.exists(os.path.join(d, f))}


class Dump:
    def __init__(self, out):
        self.out = out
        self.img = bytearray(open(out + ".bin", "rb").read()) if os.path.exists(out + ".bin") else bytearray(b"\xFF" * SIZE)
        self.map = bytearray(open(out + ".map", "rb").read()) if os.path.exists(out + ".map") else bytearray(SIZE // 2)
        self.refs = load_refs()
        self.t0 = time.time()
        self.bytes_session = 0
        self.rate = 0.0
        self.errors = 0
        self.reinits = 0
        self.last_error = ""
        self.cur = None
        self.state = "starting"
        self.checks = {}
        self.log = []
        self.status_text = "{}"

    def save(self):
        for ext, data in ((".bin", self.img), (".map", self.map)):
            tmp = self.out + ext + ".tmp"
            with open(tmp, "wb") as f:
                f.write(data)
            os.replace(tmp, self.out + ext)

    def done(self, a):
        return self.map[(a - BASE) // 2]

    def note(self, msg):
        self.log = (self.log + ["%s %s" % (time.strftime("%H:%M:%S"), msg)])[-14:]
        print(msg, file=sys.stderr, flush=True)

    def status(self):
        """Stats for the page. Fully read pages are cached, so a call costs ~1-2 pages of work: a long pure-Python
        walk here holds the GIL and makes the K-line thread miss the ~17 ms gap for the stream stop."""
        regions = []
        todo = 0
        for name, a, b, step in REGIONS:
            if step == 2:
                got = self.map[(a - BASE) // 2:(b - BASE) // 2].count(1)
                n = (b - a) // 2
            else:
                ws = range((a - BASE) // 2, (b - BASE) // 2, step // 2)
                got, n = sum(self.map[w] for w in ws), len(ws)
            todo += (n - got) * 2
            regions.append({"name": name, "start": a, "end": b, "step": step, "done": got * 2, "total": n * 2})
        cache = self.__dict__.setdefault("page_cache", {})
        pages, same_tot, read_tot = [], {k: 0 for k in self.refs}, 0
        for pi, p in enumerate(range(BASE, BASE + SIZE, PAGE)):
            if pi in cache:
                st, same, got = cache[pi]
            else:
                o = p - BASE
                m = self.map[o // 2:(o + PAGE) // 2]
                got = m.count(1)
                readable = any(a < p + PAGE and p < b for _, a, b, step in REGIONS if step == 2)
                st = {"r": 0 if not readable else 1 if got == 0 else 3 if got == len(m) else 2}
                same = {}
                if got:
                    idx = [i for i in range(len(m)) if m[i]]
                    for k, ref in self.refs.items():
                        same[k] = sum(1 for i in idx if self.img[o + 2 * i:o + 2 * i + 2] == ref[o + 2 * i:o + 2 * i + 2])
                        st[k] = round(same[k] / got, 3)
                if got == len(m):
                    cache[pi] = (st, same, got)
            pages.append(st)
            read_tot += got
            for k in same:
                same_tot[k] += same[k]
        match = {k: (round(same_tot[k] / read_tot, 4) if read_tot else None) for k in self.refs}
        s = {"state": self.state, "cur": self.cur, "elapsed": round(time.time() - self.t0),
             "bytes_session": self.bytes_session, "rate": round(self.rate, 1),
             "eta_s": round(todo / self.rate) if self.rate > 0 else None, "todo": todo,
             "errors": self.errors, "reinits": self.reinits, "last_error": self.last_error, "checks": self.checks,
             "regions": regions, "pages": pages, "page": PAGE, "base": BASE, "match": match, "log": self.log,
             "updated": time.strftime("%H:%M:%S")}
        self.status_text = json.dumps(s)
        tmp = self.out + ".json.tmp"
        with open(tmp, "w") as f:
            f.write(self.status_text)
        os.replace(tmp, self.out + ".json")


def item(pos, addr):
    return [0x03, pos, 0x02, addr >> 16 & 0xFF, addr >> 8 & 0xFF, addr & 0xFF]


def read_block(kwp, addrs):
    """Define len(addrs) 2-byte items (1, or a multiple of 4) and read them back. Returns the bytes."""
    raw = isinstance(kwp, lg.KLineKwp)
    kwp.send_kwp([0x2C, 0xE1, 0x04])
    rc, kwp.resp_count = kwp.resp_count, False      # >= 8-byte request: no room for the ELM ' 1' suffix
    try:
        for i in range(0, len(addrs), 4):
            kwp.send_kwp([0x2C, 0xE1] + sum((item(i + j + 1, a) for j, a in enumerate(addrs[i:i + 4])), []))
    finally:
        kwp.resp_count = rc
    r = kwp.send_kwp([0x21, 0xE1, 0x04])
    if raw:                                          # stop the periodic repeat inside the gap after the reply
        try:
            s = kwp.send_kwp([0x21, 0xE1, 0x05], timeout=0.2, p3=0)
            if len(s) != 2:
                raise lg.LinkError("stream frame instead of stop reply")
        except lg.LinkError:
            if not kwp.stop_periodic():
                raise lg.LinkError("could not stop the periodic E1 stream")
    data = bytes(r[2:])
    if len(data) != 2 * len(addrs):
        raise lg.LinkError("E1 returned %d bytes, expected %d" % (len(data), 2 * len(addrs)))
    return data


def connect(args, d):
    if args.port.startswith("kkl:"):
        kwp = lg.KLineKwp(args.port[4:], "C0")
        kwp.P3_S = args.p3 / 1000
        kwp.connect()
        d.note("link up (raw K-line, P3 %d ms)" % args.p3)
        return kwp.ser, kwp, 12
    ser = lg.BtSerial(*_bt(args.port)) if args.port.startswith("bt:") else \
        __import__("serial").Serial(args.port, 38400, timeout=0.05)
    elm = lg.Elm327(ser, verbose=args.verbose)
    kwp = lg.Kwp(elm, "C0", True)
    kwp.setup_adapter()
    elm.at("ATST%02X" % args.st)                     # ELM response timeout (x4 ms) for the suffix-less defines
    kwp.connect()
    d.note("link up (ELM, ATST %02X, one item per read)" % args.st)
    return ser, kwp, 1


def _bt(port):
    mac, _, ch = port[3:].partition("/")
    return mac, int(ch or 1)


def blocks_of(addrs, items):
    blocks = [addrs[k:k + items] for k in range(0, len(addrs), items)]
    if items > 1 and blocks and len(blocks[-1]) % 4:          # a short tail: 4-item groups, then singles
        tail = blocks.pop()
        cut = len(tail) - len(tail) % 4
        blocks += ([tail[:cut]] if cut else []) + [[x] for x in tail[cut:]]
    return blocks


def serve(d, port):
    page = os.path.join(HERE, "gui", "index.html")

    class H(BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def do_GET(self):
            body, ctype = ((open(page, "rb").read(), "text/html; charset=utf-8") if self.path in ("/", "/index.html")
                           else (d.status_text.encode(), "application/json") if self.path == "/status"
                           else (b"not found", "text/plain"))
            self.send_response(200 if ctype != "text/plain" else 404)
            self.send_header("Content-Type", ctype)
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

    srv = ThreadingHTTPServer(("127.0.0.1", port), H)
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    print("live stats: http://127.0.0.1:%d" % port, file=sys.stderr, flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", required=True, help="kkl:/dev/ttyUSB0 (raw cable), bt:<MAC> or a serial ELM port")
    ap.add_argument("--out", required=True, help="path prefix for the <out>.bin, <out>.map, <out>.nv and <out>.json files")
    ap.add_argument("--p3", type=float, default=2, help="raw cable: gap before each request, ms (default 2; 0 measured OK)")
    ap.add_argument("--st", type=lambda s: int(s, 16), default=0x0C, help="ELM only: ATST value, hex")
    ap.add_argument("--regions", default=None, help="comma list of region names to read (default all)")
    ap.add_argument("--verify", type=float, default=3.0, help="re-read this %% of the blocks at the end (default 3)")
    ap.add_argument("--http", type=int, default=0, help="serve live stats on this local port")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    d = Dump(args.out)
    want = [r for r in REGIONS if not args.regions or r[0] in args.regions.split(",")]
    d.status()

    def status_loop():                               # stats off the K-line thread (a full map walk takes ~0.3 s)
        while True:
            time.sleep(1.5)
            try:
                d.status()
            except Exception:
                pass
    threading.Thread(target=status_loop, daemon=True).start()
    if args.http:
        serve(d, args.http)
    ser, kwp, items = connect(args, d)
    state = {"ser": ser, "kwp": kwp}

    def read(block):
        for attempt in range(5):
            try:
                return read_block(state["kwp"], block)
            except (lg.LinkError, OSError) as ex:
                d.errors += 1
                d.last_error = "0x%06X: %s" % (block[0], ex)
                d.note(d.last_error)
                if attempt >= 1:
                    d.reinits += 1
                    try:
                        state["ser"].close()
                    except Exception:
                        pass
                    time.sleep(1)
                    state["ser"], state["kwp"], _ = connect(args, d)
        raise SystemExit("giving up at 0x%06X" % block[0])

    d.state = "reading"
    last_save = time.time()
    try:
        ident = bytes(state["kwp"].read_lid(0x80))
        d.note("LID 80: %s" % ident.hex(" "))
        for name, a, b, step in want:
            d.note("region %s 0x%06X-0x%06X%s" % (name, a, b - 1, "" if step == 2 else " every 0x%X" % step))
            for block in blocks_of([x for x in range(a, b, step) if not d.done(x)], items):
                d.cur = block[0]
                t = time.monotonic()
                data = read(block)
                for i, x in enumerate(block):
                    d.img[x - BASE:x - BASE + 2] = data[2 * i:2 * i + 2]
                    d.map[(x - BASE) // 2] = 1
                d.bytes_session += len(data)
                inst = len(data) / (time.monotonic() - t)
                d.rate = inst if d.rate == 0 else 0.95 * d.rate + 0.05 * inst
                if time.time() - last_save > 2:
                    d.save()
                    last_save = time.time()
        d.save()
        # ---- checks
        d.state = "verifying"
        if all(d.done(x) for x in range(CAL_ID, CAL_ID + 24, 2)):
            dump_id = d.img[CAL_ID - BASE:CAL_ID - BASE + 24]
            same = all(dump_id[i] == ident[i] for i in range(22) if not 9 <= i <= 13)   # 22 cal bytes + 2 pad
            d.checks["cal_id_vs_lid80"] = "ok" if same else "MISMATCH %s vs %s" % (dump_id.hex(" "), ident.hex(" "))
            d.note("cal ID field vs live 21 80: %s" % d.checks["cal_id_vs_lid80"])
        flash_words = [x for _, a, b, step in want if step == 2 for x in range(a, b, 2) if d.done(x)]
        sample = blocks_of(flash_words, items)
        random.seed(time.time())
        sample = random.sample(sample, max(1, int(len(sample) * args.verify / 100))) if sample else []
        bad = 0
        for i, block in enumerate(sample):
            d.cur = block[0]
            again = read(block)
            old = b"".join(bytes(d.img[x - BASE:x - BASE + 2]) for x in block)
            if again != old:
                bad += 1
                d.note("re-read MISMATCH at 0x%06X: %s vs %s" % (block[0], old.hex(" "), again.hex(" ")))
            d.checks["reread"] = "%d/%d blocks, %d mismatches" % (i + 1, len(sample), bad)
        d.checks["reread"] = "%d blocks (%d bytes), %d mismatches" % (len(sample), sum(len(b) * 2 for b in sample), bad)
        d.note("re-read check: %s" % d.checks["reread"])
        try:
            nv = read_block(state["kwp"], list(range(NV[0], NV[1], 2))[:12])
            nv += read_block(state["kwp"], list(range(NV[0] + 24, NV[1], 2))[:12])
            nv += read_block(state["kwp"], list(range(NV[0] + 48, NV[1], 2)) + [NV[0]] * 4)[:16]
            open(args.out + ".nv", "wb").write(nv[:64])
            d.note("NV adaptives snapshot (RAM 0xE7C0, 64 B) saved")
        except (lg.LinkError, OSError) as ex:
            d.note("NV snapshot failed: %s" % ex)
        d.state = "finished" if not bad else "finished, re-read mismatches"
        d.note(d.state)
    except KeyboardInterrupt:
        d.state = "stopped"
        d.note("stopped by user (resume with the same command)")
    finally:
        d.cur = None
        d.save()
        d.status()
        try:
            state["kwp"].close()
            state["ser"].close()
        except Exception:
            pass
        if args.http and d.state.startswith("finished"):
            time.sleep(3)                            # let the page fetch the final state


if __name__ == "__main__":
    main()
