#!/usr/bin/env python3
"""Tuner app for the car's EMS3132 (E2 code + calibration 8200483739): live logging, log viewer, calibration editor,
patches, flashing, backup/restore - one local web page over the project's own tools.

  python3 -I projects/tuner/tuner.py                 # then open http://127.0.0.1:8780 (KKL cable kkl:/dev/ttyUSB0)
  python3 -I projects/tuner/tuner.py --sim           # no car: simulated K-line for live data, flashing and backups
                                                     # run in the boot-code emulator / simulated ECU

Standard library only, no internet. The server owns the cable: live logging (projects/logger/gui_logger.py's engine)
is disconnected before a job that needs the port. Every ECU-side action is a subprocess of the existing, self-tested
tool, output streamed to the page:
  flash    projects/dumper_flasher/flash_write.py   (minimal session: no programming record, only changed sectors)
  backup   projects/dumper_flasher/l2_dump.py       (full 256 KB read, saved read-only under dumps/backups/)
  patches  projects/two_step/build_two_step.py
  NVM view projects/dumper_flasher/nvm_decode.py    (non-immobilizer fields only)
Writing to the ECU follows CLAUDE.md "Flashing": the owner presses the button; the page enables it only when
flash_write.py --selftest has passed for the current tool files and --dry-run and --emulate have passed for that
exact image (results cached in a JSON file under dumps/tuner/), and asks for a typed confirmation.
Images live in projects/dumper_flasher/dumps/ (git-ignored: they hold the immobilizer data and the VIN).
"""
import argparse
import datetime as _dt
import hashlib
import importlib.util
import json
import os
import re
import subprocess
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DF = os.path.join(ROOT, "projects", "dumper_flasher")
DUMPS = os.path.join(DF, "dumps")
TUNED = os.path.join(DUMPS, "tuner")
BACKUPS = os.path.join(DUMPS, "backups")
JSON = ".json"                       # suffixes kept apart so check_refs.py does not read them as file names
GATES = os.path.join(TUNED, "gates" + JSON)
LOG_DIR = os.path.join(ROOT, "projects", "logger", "logs")
IMAGE_DIRS = ("", "patched", "tuner", "backups")
TOOL_FILES = [os.path.join(DF, f) for f in ("flash_write.py", "l2_flash_ops.py", "l2_flash_ops_ghidra.s",
                                            "l2_cal_erase.py", "l2_cal_erase_ghidra.s", "l2_prog_erase_ghidra.s",
                                            "image_tools.py", "l2_dump.py", "l2_payload.py")] + \
             [os.path.join(ROOT, "projects", "security_verifier", "emu_boot.py")]
sys.path.insert(0, HERE)
sys.path.insert(0, DF)
import calmodel as cm                # noqa: E402
import flash_write as fw             # noqa: E402
import image_tools as it             # noqa: E402
import l2_dump as ld                 # noqa: E402

spec = importlib.util.spec_from_file_location("gui_logger", os.path.join(ROOT, "projects", "logger", "gui_logger.py"))
gl = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gl)

SIZE = 0x40000


def sha(data):
    return hashlib.sha256(bytes(data)).hexdigest()


def tool_hash():
    h = hashlib.sha256()
    for p in TOOL_FILES:
        h.update(open(p, "rb").read())
    return h.hexdigest()[:16]


# ---------------------------------------------------------------- images

def image_path(rel):
    """Resolve an image id (path relative to dumps/) safely."""
    p = os.path.normpath(os.path.join(DUMPS, rel))
    if not p.startswith(DUMPS + os.sep) or not p.endswith(".bin") or not os.path.isfile(p):
        raise ValueError("no such image: %s" % rel)
    return p


def load_image(rel):
    d = bytearray(open(image_path(rel), "rb").read())
    if len(d) != SIZE:
        raise ValueError("%s is not a 256 KB image" % rel)
    return d


_info_cache = {}


def image_info(rel, ref, on_car):
    p = image_path(rel)
    st = os.stat(p)
    key = (rel, st.st_mtime, st.st_size)
    if key not in _info_cache:
        d = open(p, "rb").read()
        if len(d) != SIZE:
            return None
        stamps = ld.stamps(d)
        bad, desc = fw.check_image(bytearray(d), ref, True)
        ident = d[0x8000 + 0x237C:0x8000 + 0x2386].decode("ascii", "replace")
        meta = {}
        for suffix in ("_patches" + JSON, "_changes" + JSON):
            mp = p[:-4] + suffix
            if os.path.exists(mp):
                try:
                    meta = json.load(open(mp))
                except ValueError:
                    pass
        _info_cache[key] = {
            "id": rel, "name": os.path.basename(rel), "dir": os.path.dirname(rel) or "dumps",
            "sha": sha(d), "mtime": time.strftime("%Y-%m-%d %H:%M", time.localtime(st.st_mtime)),
            "readonly": not os.access(p, os.W_OK), "ident": ident,
            "stamps": {n: {"stored": "%04X" % s, "ok": s == c or (n == "boot" and c is None)}
                       for n, (s, c) in zip(("boot", "program", "calibration"), stamps)},
            "boot_blank": d[:0x4000] == b"\xff" * 0x4000,
            "flashable": not bad, "issues": bad, "desc": desc,
            "sectors": ["0x%05X" % s for s in it.changed_sectors(d, ref)],
            "cal_bytes": sum(1 for a in range(0x8000, 0xFFF0) if d[a] != ref[a]),
            "options": meta.get("options"), "note": meta.get("note", ""),
            "test": "_selftest" in rel or "reconstructed" in rel,
        }
    info = dict(_info_cache[key])
    info["on_car"] = on_car == info["sha"]
    return info


def history():
    if not os.path.exists(fw.HISTORY):
        return []
    out = []
    for line in open(fw.HISTORY):
        try:
            out.append(json.loads(line))
        except ValueError:
            pass
    return out


def list_images():
    ref = bytearray(open(fw.REFERENCE, "rb").read())
    h = history()
    on_car = h[-1]["sha256"] if h else sha(ref)
    out = []
    for sub in IMAGE_DIRS:
        d = os.path.join(DUMPS, sub)
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            if f.endswith(".bin"):
                try:
                    info = image_info(os.path.join(sub, f) if sub else f, ref, on_car)
                except (ValueError, OSError):
                    info = None
                if info:
                    out.append(info)
    return {"images": out, "on_car": on_car, "reference": os.path.basename(fw.REFERENCE),
            "history": h[-20:]}


def safe_name(name):
    n = re.sub(r"[^A-Za-z0-9_.-]+", "_", name.strip())[:60].strip("._")
    if not n:
        raise ValueError("empty name")
    return n[:-4] if n.endswith(".bin") else n


def save_calibration(body):
    base = load_image(body["base"])
    ref = bytearray(open(fw.REFERENCE, "rb").read())
    img = bytearray(base)
    cm.apply_edits(img, body.get("edits", []))
    it.fix_cal_stamp(img)
    name = safe_name(body["name"])
    os.makedirs(TUNED, exist_ok=True)
    p = os.path.join(TUNED, name + ".bin")
    if os.path.exists(p) and not body.get("overwrite"):
        raise ValueError("dumps/tuner/%s.bin exists (tick overwrite)" % name)
    open(p, "wb").write(img)
    json.dump({"tool": "projects/tuner/tuner.py", "time": time.strftime("%Y-%m-%d %H:%M:%S"), "base": body["base"],
               "note": body.get("note", ""), "changes_vs_base": cm.describe_diff(base, img),
               "changes_vs_car_read": cm.describe_diff(ref, img),
               "stamps": {"calibration": "%04X" % ld.stamps(img)[2][0]}},
              open(os.path.join(TUNED, name + "_changes" + JSON), "w"), indent=1)
    return {"id": "tuner/%s.bin" % name, "changes": cm.describe_diff(base, img)}


# ---------------------------------------------------------------- gates

def load_gates():
    try:
        return json.load(open(GATES))
    except (OSError, ValueError):
        return {}


def save_gate(kind, key, ok, summary):
    g = load_gates()
    g.setdefault(kind, {})[key] = {"ok": ok, "time": time.strftime("%Y-%m-%d %H:%M"), "summary": summary}
    os.makedirs(TUNED, exist_ok=True)
    json.dump(g, open(GATES, "w"), indent=1)


def gates_for(rel):
    th = tool_hash()
    g = load_gates()
    out = {"tool_hash": th, "selftest": g.get("selftest", {}).get(th)}
    if rel:
        k = sha(load_image(rel))[:16] + ":" + th
        out["dryrun"] = g.get("dryrun", {}).get(k)
        out["emulate"] = g.get("emulate", {}).get(k)
    out["ready"] = all((out.get(x) or {}).get("ok") for x in ("selftest", "dryrun", "emulate")) if rel else False
    return out


# ---------------------------------------------------------------- jobs

class Jobs:
    """One subprocess at a time, its output streamed as 'job' events."""
    PORT_KINDS = {"flash", "check", "backup"}

    def __init__(self, engine, sim):
        self.engine, self.sim = engine, sim
        self.proc = None
        self.cur = None
        self.lines = []
        self.lock = threading.Lock()

    def snapshot(self):
        return {"job": self.cur, "lines": self.lines[-400:]}

    def emit(self, line):
        self.lines.append(line)
        del self.lines[:-3000]
        prog = None
        m = re.search(r"written (\d+)/(\d+) blocks", line) or re.search(r"read back (\d+)/(\d+) blocks", line)
        if m:
            prog = [int(m.group(1)), int(m.group(2)), "write" if "written" in line else "read-back"]
        m = re.search(r"(\d+)/262144 B", line)
        if m:
            prog = [int(m.group(1)), SIZE, "read"]
        if prog:
            self.cur["progress"] = prog
        self.engine.publish("job", {"line": line, "job": self.cur})

    def command(self, kind, body):
        py = [sys.executable, "-u", "-I"]
        fwp = os.path.join(DF, "flash_write.py")
        port = body.get("port") or "kkl:/dev/ttyUSB0"
        rel = body.get("img")
        img = image_path(rel) if rel else None
        if kind == "selftest":
            return py + [fwp, "--selftest"], "flash_write.py --selftest (boot code emulated, ~15 min)"
        if kind == "dryrun":
            return py + [fwp, "--image", img, "--dry-run"], "dry run of %s" % rel
        if kind == "emulate":
            return py + [fwp, "--image", img, "--emulate"], "emulated session for %s (~6 min)" % rel
        if kind == "flash":
            g = gates_for(rel)
            if not g["ready"]:
                raise ValueError("gates not passed for this image and tool version")
            if body.get("confirm") != "FLASH " + sha(load_image(rel))[:8]:
                raise ValueError("confirmation text does not match")
            if self.sim:
                return py + [fwp, "--image", img, "--emulate"], "SIMULATED write of %s (boot-code emulator)" % rel
            return py + [fwp, "--image", img, "--port", port], "WRITE %s to the ECU" % rel
        if kind == "check":
            if self.sim:
                raise ValueError("the post-flash check needs the car")
            return py + [fwp, "--image", img, "--port", port, "--stage", "check"], "post-flash check"
        if kind == "backup":
            os.makedirs(BACKUPS, exist_ok=True)
            stamp = _dt.datetime.now().strftime("%Y-%m-%d_%H%M")
            if self.sim:
                out = os.path.join(BACKUPS, "sim_full_" + stamp)
                return py + [os.path.join(DF, "l2_dump.py"), "--selftest", "--out", out], "SIMULATED full read"
            out = os.path.join(BACKUPS, "car_full_" + stamp)
            self.cur_out = out + ".bin"
            return py + [os.path.join(DF, "l2_dump.py"), "--port", port, "--out", out, "--compare", "none"], \
                "full 256 KB read -> dumps/backups/%s.bin" % os.path.basename(out)
        if kind == "nvm":
            return py + [os.path.join(DF, "nvm_decode.py"), img], "EEPROM fields of %s (non-immobilizer only)" % rel
        if kind == "two_step":
            name = safe_name(body.get("name") or "two_step")
            out = os.path.join(DUMPS, "patched", name + ".bin")
            args = [os.path.join(ROOT, "projects", "two_step", "build_two_step.py"), "--in", img, "--out", out,
                    "--rpm", str(int(body.get("rpm", 3500))), "--trigger", body.get("trigger", "wot"),
                    "--retard", str(float(body.get("retard", 0))), "--cut", "fuel"]
            return py + args, "build two-step image patched/%s.bin" % name
        raise ValueError("unknown job %s" % kind)

    def start(self, body):
        kind = body.get("kind")
        with self.lock:
            if self.proc and self.proc.poll() is None:
                raise ValueError("a job is running: %s" % self.cur["title"])
            self.cur_out = None
            cmd, title = self.command(kind, body)
            if kind in self.PORT_KINDS and not self.sim and self.engine.kwp:
                self.engine.cmds.put({"op": "disconnect"})
                t = time.monotonic()
                while self.engine.kwp and time.monotonic() - t < 5:
                    time.sleep(0.1)
            self.lines = []
            self.cur = {"kind": kind, "title": title, "img": body.get("img"), "running": True, "rc": None,
                        "start": time.strftime("%H:%M:%S"), "progress": None, "th": tool_hash()}
            if body.get("img"):
                self.cur["sha"] = sha(load_image(body["img"]))[:16]
            self.proc = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                         bufsize=1)
            self.emit("$ " + " ".join(os.path.relpath(c, ROOT) if c.startswith(ROOT) else c for c in cmd[1:]))
            threading.Thread(target=self.pump, args=(self.proc, kind), daemon=True).start()
        return self.cur

    def pump(self, proc, kind):
        for line in proc.stdout:
            line = line.rstrip("\n")
            if "VIN" in line:                     # never stream the VIN
                line = re.sub(r"VIN\S*\s*\S+", "VIN (hidden)", line)
            self.emit(line)
        rc = proc.wait()
        cur = self.cur
        cur.update(running=False, rc=rc)
        if kind in ("selftest", "dryrun", "emulate"):
            tail = [l for l in self.lines if l.startswith("[")][-1:] or self.lines[-1:]
            key = cur["th"] if kind == "selftest" else cur["sha"] + ":" + cur["th"]
            ok = rc == 0 and (kind != "selftest" or not any(l.startswith("[-]") for l in self.lines))
            save_gate(kind, key, ok, tail[0] if tail else "")
        if kind == "backup" and rc == 0 and getattr(self, "cur_out", None) and os.path.exists(self.cur_out):
            os.chmod(self.cur_out, 0o444)        # backups are read-only
            self.emit("backup marked read-only: %s" % os.path.relpath(self.cur_out, ROOT))
        self.emit("[exit %d]" % rc)

    def stop(self):
        if self.proc and self.proc.poll() is None:
            if self.cur and self.cur["kind"] == "flash" and not self.sim:
                raise ValueError("a write cannot be stopped from the page (the ECU would stay in the boot loader; "
                                 "the tool stops by itself on any error)")
            self.proc.terminate()


# ---------------------------------------------------------------- logs

def list_logs():
    out = []
    if os.path.isdir(LOG_DIR):
        for f in sorted(os.listdir(LOG_DIR), reverse=True):
            if f.endswith(".csv"):
                p = os.path.join(LOG_DIR, f)
                out.append({"name": f, "kb": round(os.path.getsize(p) / 1024),
                            "mtime": time.strftime("%Y-%m-%d %H:%M", time.localtime(os.path.getmtime(p)))})
    return out


def read_log(name):
    p = os.path.normpath(os.path.join(LOG_DIR, name))
    if not p.startswith(LOG_DIR + os.sep) or not p.endswith(".csv"):
        raise ValueError("no such log")
    return open(p, encoding="utf-8", errors="replace").read()


# ---------------------------------------------------------------- http

def make_handler(engine, jobs, sim):
    web = os.path.join(HERE, "web", "index.html")
    live = os.path.join(ROOT, "projects", "logger", "gui", "index.html")
    base = gl.make_handler(engine)

    class H(base):
        def reply(self, obj, code=200):
            self._send(code, json.dumps(obj).encode(), "application/json")

        def do_GET(self):
            u = urlparse(self.path)
            q = {k: v[0] for k, v in parse_qs(u.query).items()}
            try:
                if u.path in ("/", "/index.html"):
                    return self._send(200, open(web, "rb").read(), "text/html; charset=utf-8")
                if u.path == "/live":
                    return self._send(200, open(live, "rb").read(), "text/html; charset=utf-8")
                if u.path == "/api/app":
                    return self.reply({"sim": sim, "port": engine.state["port"], "job": jobs.snapshot(),
                                      "tool_hash": tool_hash()})
                if u.path == "/api/images":
                    return self.reply(list_images())
                if u.path == "/api/gates":
                    return self.reply(gates_for(q.get("img")))
                if u.path == "/api/cal/catalog":
                    return self.reply(cm.catalog())
                if u.path == "/api/cal/values":
                    return self.reply(cm.values(load_image(q["img"])))
                if u.path == "/api/cal/diff":
                    return self.reply(cm.describe_diff(load_image(q["a"]), load_image(q["b"])))
                if u.path == "/api/logs":
                    return self.reply(list_logs())
                if u.path == "/api/logs/get":
                    return self._send(200, read_log(q["name"]).encode(), "text/csv; charset=utf-8")
                if u.path == "/api/job":
                    return self.reply(jobs.snapshot())
            except (ValueError, KeyError, OSError) as ex:
                return self.reply({"error": str(ex)}, 400)
            return super().do_GET()

        def do_POST(self):
            if self.path == "/api/cmd":
                return super().do_POST()
            n = int(self.headers.get("Content-Length", 0))
            try:
                body = json.loads(self.rfile.read(n) or b"{}")
                if self.path == "/api/cal/save":
                    return self.reply(save_calibration(body))
                if self.path == "/api/job/start":
                    return self.reply(jobs.start(body))
                if self.path == "/api/job/stop":
                    jobs.stop()
                    return self.reply({"ok": True})
            except (ValueError, KeyError, OSError) as ex:
                return self.reply({"error": str(ex)}, 400)
            return self._send(404, b"not found", "text/plain")

    return H


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0", help="cable (raw KKL: kkl:/dev/ttyUSB0)")
    ap.add_argument("--sim", action="store_true", help="no car: kkl:sim for live data; flash = emulated session, "
                    "backup = simulated ECU")
    ap.add_argument("--http", type=int, default=8780)
    a = ap.parse_args()
    args = argparse.Namespace(port="kkl:sim" if a.sim else a.port, ver="e2", mock=False)
    engine = gl.Engine(args)
    engine.start()
    jobs = Jobs(engine, a.sim)
    srv = ThreadingHTTPServer(("127.0.0.1", a.http), make_handler(engine, jobs, a.sim))
    print("tuner: http://127.0.0.1:%d%s  (Ctrl-C to quit)" % (a.http, "  [SIMULATION]" if a.sim else ""), flush=True)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        engine.close_link()
        jobs.stop() if jobs.cur and jobs.cur["kind"] != "flash" else None


if __name__ == "__main__":
    main()
