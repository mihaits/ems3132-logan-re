#!/usr/bin/env python3
"""Partial flash read of the car's EMS3132 over K-line through DDLI (SID 0x2C) + RDLI 0xE1. No security access.

Each `2C E1 03 <pos> 02 <addr24>` defines one 2-byte memory item. The ECU only keeps adding items while each request
carries exactly 4 (26 bytes, `kwp_svc_ddli` E2 0x122FA8 sets FD16.8 otherwise); an ELM327 clone takes at most 8 data
bytes, so with an ELM each definition is a single 2-byte item: `2C E1 04` clear, one define, `21 E1` read.
`--items4` uses 4-item requests (needs an adapter that sends long frames, e.g. a raw KKL cable): 8 bytes per read.
Only the ECU's DDLI definition table in RAM is written; flash is never touched. Windows: E2 `diag_mem_range_check`
(re/e2/questions/q_kwp_app.md §5), confirmed on the car 2026-12-05.

Output: <out>.bin (256 KB image, 0xFF where not read), <out>.map (1 byte per 2-byte word: 0 unread, 1 read),
<out>.status.json (live stats for gui/index.html). Resumable: rerun with the same --out.

  python3 -I projects/dumper_flasher/ddli_dump.py --port bt:<adapter MAC> --out projects/dumper_flasher/dumps/car
"""
import argparse
import importlib.util
import json
import os
import sys
import time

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
        self.log = []

    def save(self):
        for ext, data in ((".bin", self.img), (".map", self.map)):
            tmp = self.out + ext + ".tmp"
            with open(tmp, "wb") as f:
                f.write(data)
            os.replace(tmp, self.out + ext)

    def done(self, a):
        return self.map[(a - BASE) // 2]

    def note(self, msg):
        self.log = (self.log + ["%s %s" % (time.strftime("%H:%M:%S"), msg)])[-12:]
        print(msg, file=sys.stderr, flush=True)

    def status(self):
        regions = []
        todo = 0
        for name, a, b, step in REGIONS:
            ws = [(x - BASE) // 2 for x in range(a, b, step)]
            n = len(ws)
            got = sum(self.map[w] for w in ws)
            todo += (n - got) * 2
            regions.append({"name": name, "start": a, "end": b, "step": step, "done": got * 2, "total": n * 2})
        pages = []
        for p in range(BASE, BASE + SIZE, PAGE):
            m = self.map[(p - BASE) // 2:(p - BASE + PAGE) // 2]
            readable = any(a < p + PAGE and p < b for _, a, b, _s in REGIONS)
            got = sum(m)
            st = {"r": 0}
            if readable:
                st["r"] = 1 if got == 0 else (3 if got == len(m) else 2)
                if got:
                    idx = [i for i in range(len(m)) if m[i]]
                    for k, ref in self.refs.items():
                        same = sum(1 for i in idx if self.img[p - BASE + 2 * i:p - BASE + 2 * i + 2] ==
                                   ref[p - BASE + 2 * i:p - BASE + 2 * i + 2])
                        st[k] = round(same / len(idx), 3)
            pages.append(st)
        match = {}
        idx = [i for i in range(len(self.map)) if self.map[i]]
        for k, ref in self.refs.items():
            same = sum(1 for i in idx if self.img[2 * i:2 * i + 2] == ref[2 * i:2 * i + 2])
            match[k] = round(same / len(idx), 4) if idx else None
        s = {"state": self.state, "cur": self.cur, "elapsed": round(time.time() - self.t0),
             "bytes_session": self.bytes_session, "rate": round(self.rate, 2),
             "eta_s": round(todo / self.rate) if self.rate > 0 else None, "todo": todo,
             "errors": self.errors, "reinits": self.reinits, "last_error": self.last_error,
             "regions": regions, "pages": pages, "page": PAGE, "base": BASE, "match": match, "log": self.log,
             "updated": time.strftime("%H:%M:%S")}
        tmp = self.out + ".status.json.tmp"
        with open(tmp, "w") as f:
            json.dump(s, f)
        os.replace(tmp, self.out + ".status.json")


def item_req(pos, addr):
    return [0x2C, 0xE1, 0x03, pos, 0x02, addr >> 16 & 0xFF, addr >> 8 & 0xFF, addr & 0xFF]


def read_block(kwp, addrs):
    """Define len(addrs) 2-byte items (1, or a multiple of 4) and read them back. Returns the bytes."""
    kwp.send_kwp([0x2C, 0xE1, 0x04])
    rc, kwp.resp_count = kwp.resp_count, False      # >= 8-byte request: no room for the ELM ' 1' suffix
    try:
        for i in range(0, len(addrs), 4):
            kwp.send_kwp(sum((item_req(i + j + 1, a)[2 * (j > 0):] for j, a in enumerate(addrs[i:i + 4])), []))
    finally:
        kwp.resp_count = rc
    r = kwp.send_kwp([0x21, 0xE1, 0x04])             # 21 E1 04 = read the E1 list once (05 = stop)
    data = bytes(r[2:])
    if len(data) != 2 * len(addrs):
        raise lg.LinkError("E1 returned %d bytes, expected %d" % (len(data), 2 * len(addrs)))
    return data


def connect(args, d):
    ser = lg.BtSerial(*_bt(args.port)) if args.port.startswith("bt:") else __import__("serial").Serial(args.port, 38400, timeout=0.05)
    elm = lg.Elm327(ser, verbose=args.verbose)
    kwp = lg.Kwp(elm, "C0", True)
    kwp.setup_adapter()
    elm.at("ATST%02X" % args.st)                     # ELM response timeout (x4 ms) for the suffix-less defines
    kwp.connect()
    d.note("link up, ATST %02X" % args.st)
    return ser, kwp


def _bt(port):
    mac, _, ch = port[3:].partition("/")
    return mac, int(ch or 1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", required=True)
    ap.add_argument("--out", required=True, help="path prefix for .bin/.map/.status.json")
    ap.add_argument("--st", type=lambda s: int(s, 16), default=0x0C, help="ELM ATST value, hex (default 0C = 48 ms)")
    ap.add_argument("--regions", default=None, help="comma list of region names to read (default all)")
    ap.add_argument("--items4", action="store_true", help="12 items per read in 4-item requests (long-frame adapter only)")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    d = Dump(args.out)
    want = [r for r in REGIONS if not args.regions or r[0] in args.regions.split(",")]
    items = 12 if args.items4 else 1
    d.status()
    ser, kwp = connect(args, d)
    d.state = "reading"
    last_save = time.time()
    try:
        for name, a, b, step in want:
            d.note("region %s 0x%06X-0x%06X%s" % (name, a, b - 1, "" if step == 2 else " every 0x%X" % step))
            todo = [x for x in range(a, b, step) if not d.done(x)]
            blocks = [todo[k:k + items] for k in range(0, len(todo), items)]
            if items > 1 and blocks and len(blocks[-1]) % 4:        # a short tail: 4-item groups, then singles
                tail = blocks.pop()
                cut = len(tail) - len(tail) % 4
                blocks += ([tail[:cut]] if cut else []) + [[x] for x in tail[cut:]]
            for block in blocks:
                d.cur = block[0]
                t = time.monotonic()
                for attempt in range(4):
                    try:
                        data = read_block(kwp, block)
                        break
                    except (lg.LinkError, OSError) as ex:
                        d.errors += 1
                        d.last_error = "0x%06X: %s" % (block[0], ex)
                        d.note(d.last_error)
                        if attempt >= 1:
                            d.reinits += 1
                            try:
                                ser.close()
                            except Exception:
                                pass
                            time.sleep(2)
                            ser, kwp = connect(args, d)
                else:
                    raise SystemExit("giving up at 0x%06X" % block[0])
                for i, x in enumerate(block):
                    d.img[x - BASE:x - BASE + 2] = data[2 * i:2 * i + 2]
                    d.map[(x - BASE) // 2] = 1
                d.bytes_session += len(data)
                inst = len(data) / (time.monotonic() - t)
                d.rate = inst if d.rate == 0 else 0.9 * d.rate + 0.1 * inst
                if time.time() - last_save > 3:
                    d.save()
                    d.status()
                    last_save = time.time()
        d.state = "finished"
        d.note("finished")
    except KeyboardInterrupt:
        d.state = "stopped"
        d.note("stopped by user")
    finally:
        d.cur = None
        d.save()
        d.status()
        try:
            kwp.close()
            ser.close()
        except Exception:
            pass


if __name__ == "__main__":
    main()
