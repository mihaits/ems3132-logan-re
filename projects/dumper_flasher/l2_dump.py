#!/usr/bin/env python3
"""Full 256 KB backup over K-line: level-2 SecurityAccess, RAM loader, read everything (boot block and EEPROM too).

Sequence (KKL cable, ignition on, engine OFF):
  1. 5-baud init + 10 C0, then 21 F0/F1: the unit's own seed constant from its factory programming record.
     No key is sent unless the record reads, passes its CRC and equals ems3132_keygen.SEED_CONST.
  2. 27 FD -> seed (watching for the ignition-on window; NRC 22 = not yet), key from ems3132_keygen_lvl2
     (checked against the boot code itself by ../security_verifier/emu_boot.py), 27 FE <key> sent ONCE -> 67 FE.
     A wrong key would write 0x00 -> cal 0x7FF0 (no damage to the engine function, but persistent).
  3. 3D x4: the l2_payload.py RAM image -> 7D each;  31 FA 00 -> 71 FA 01: the payload starts and says "OK".
  4. Raw protocol to the payload: 'R' seg hi lo n -> A5 seg hi lo n <n bytes> <sum16 lo hi>  (n = 0: 256).
     Sanity first (seed constant at 0x103DA2, cal header 0x108000 vs the level-1 dump), then 0x100000-0x13FFFF
     in 256-byte blocks, each checked by its sum and re-read on error.  'X' -> the ECU resets and starts normally.
  5. Checks: cal + program = car_8200483739_l1full.bin byte for byte; boot, program and calibration CRC stamps
     recompute; seed/key constants as known.
Output <out>.bin + <out>.map, default prefix dumps/car_8200483739_full (map: 1 byte per byte, 1 = read). Git-ignored: it holds the immobilizer
data of the car's ECU and its VIN. This tool never prints the EEPROM area.

Validate on the car in three key cycles (one accepted seed request per power-on):
  python3 -I projects/dumper_flasher/l2_dump.py --stage probe       # 27 FD seed + no-grant NRCs, NO key
  python3 -I projects/dumper_flasher/l2_dump.py --stage sanity      # key once, loader, known reads, reset
  python3 -I projects/dumper_flasher/l2_dump.py                     # full 256 KB (default --stage full)
  python3 -I projects/dumper_flasher/l2_dump.py --selftest [--stage ...]   # offline, simulated ECU
"""
import argparse
import importlib.util
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
sys.path.insert(0, HERE)
import ems3132_keygen as kg          # noqa: E402
import ems3132_keygen_lvl2 as kg2    # noqa: E402
import l2_payload as pl              # noqa: E402

SIZE = 0x40000
SEG0 = 0x10                          # flash at 0x100000: image offset o -> segment 0x10 + o >> 16
L1FULL = os.path.join(HERE, "dumps", "car_8200483739_l1full.bin")
OUT = os.path.join(HERE, "dumps", "car_8200483739_full")
ALLOWED_SIDS = {0x10, 0x21, 0x27, 0x31, 0x3D, 0x82}


def log(msg):
    print("%s %s" % (time.strftime("%H:%M:%S"), msg), flush=True)


def _a001_table():
    t = []
    for n in range(256):
        c = n
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
        t.append(c)
    return t


A001 = _a001_table()


def a001(data, c):
    """CRC-16/A001 (reflected), table-driven; same result as the bitwise form in the boot's crc16_a001 0x2BD2."""
    t = A001
    for b in data:
        c = (c >> 8) ^ t[(c ^ b) & 0xFF]
    return c


def stamps(img):
    """((stored, computed) boot, program, calibration) per the E2 CRC layout (re/e2/FIRMWARE.md 13.4)."""
    w = lambda o: int.from_bytes(img[o:o + 2], "little")
    d = lambda o: int.from_bytes(img[o:o + 4], "little")
    bs, be = d(0x3EF8), d(0x3EFC)
    ip = d(0x10442) - 0x100000 if d(0x10442) >= 0x100000 else d(0x10442)
    boot = (w(0x3EF4), a001(img[bs:be + 1], w(ip)) if be < 0x4000 else None)
    n = w(0x10012)                       # E2: 3 segments; an erased table (0xFFFF) means no program in the image
    rng = [(d(0x10014 + 8 * i) - 0x100000, d(0x10018 + 8 * i) - 0x100000) for i in range(n)] if n <= 8 else None
    prog = (w(0x10010), a001(b"".join(img[s:e + 1] for s, e in rng), w(0x10070)) if rng is not None else None)
    lo, hi = d(0xFFE4) - 0x100000, d(0xFFE8) - 0x100000
    cal = (w(0xFFE0), a001(img[lo:hi + 1], w(0x805A)))
    return boot, prog, cal


# ---------------------------------------------------------------- link

class KLine:
    """KWP part via projects/logger/logger.py KLineKwp (own SID whitelist on the loaded module), raw part on its
    serial port. The KKL cable echoes every byte we send; raw reads drop it."""
    def __init__(self, port):
        import verify_keygen as vk
        spec = importlib.util.spec_from_file_location("logger", os.path.join(ROOT, "projects", "logger", "logger.py"))
        lg = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(lg)
        lg.ALLOWED_SIDS = ALLOWED_SIDS
        self.kwp = vk.RepoKwp(lg.KLineKwp(port.split(":", 1)[1] if port.startswith("kkl:") else port))
        self.ser = self.kwp.inner.ser

    def connect(self): self.kwp.connect()
    def send(self, p, timeout=1.5): return self.kwp.send(p, timeout)
    def close(self): self.kwp.close()

    def raw_read(self, n, timeout):
        buf, end = b"", time.monotonic() + timeout
        while len(buf) < n and time.monotonic() < end:
            buf += self.ser.read(n - len(buf))
        return buf

    def raw_cmd(self, cmd, n_resp, timeout=2.0):
        self.ser.reset_input_buffer()
        self.ser.write(cmd)
        echo = self.raw_read(len(cmd), 0.2)
        if echo != cmd:
            raise IOError("echo %s for %s" % (echo.hex(" "), cmd.hex(" ")))
        return self.raw_read(n_resp, timeout)


class SimLink:
    """Offline ECU for --selftest: boot handlers run in emu_boot (21 F0/F1 served from the car's record), the
    payload protocol answered from an image; one corrupted block checks the re-read path."""
    def __init__(self):
        import emu_boot as eb
        self.eb, self.e = eb, eb.ecu()
        eb.boot_state(self.e)
        self.e.w16(0xFD06, 0)                     # application mode first
        self.img = bytearray(open(eb.IMAGE, "rb").read())
        self.img[0x3D74:0x3DA4] = kg.CAR_PROGREC0           # the car's factory record (incl. 0x9DD8)
        self.img[0x8000:] = open(L1FULL, "rb").read()[0x8000:]
        self.gate_polls, self.raw, self.out, self.bad_once = 2, False, b"", {0x123400}

    def connect(self):
        if self.gate_polls:
            self.gate_polls -= 1
            raise IOError("no 5-baud init response (ignition off)")

    def close(self): pass

    def send(self, p, timeout=1.5):
        e, eb = self.e, self.eb
        if p[:1] == [0x21] and p[1] in (0xF0, 0xF1):
            i = 0 if p[1] == 0xF0 else 24
            return bytes([0x61, p[1]]) + kg.CAR_PROGREC0[i:i + 24]
        if p[:1] == [0x21] and p[1] in (0x9A, 0x9B, 0x9C):
            e.mem[0xFC1D:0xFC1F] = bytes(p[:2])
            e.call(0x09B0)
            return bytes(e.mem[0xFC1D:0xFC1D + e.mem[0xFC5C]])
        if p[:2] == [0x27, 0xFD]:
            e.w16(0xFD06, 1 << 4)
            r = eb.request_seed(e, 0xFD, 0x4321)
            return bytes(r)
        if p[:2] == [0x27, 0xFE]:
            r, flags, marker = eb.send_key(e, 0xFE, bytes(p[2:6]))
            return bytes(r[:2]) if r[0] == 0x67 else bytes(r)
        if p[0] in (0x3D, 0x31):
            e.mem[0xFC1D:0xFC1D + len(p)] = bytes(p)
            e.w8(0xFC5C, len(p))
            e.call(0x1258 if p[0] == 0x3D else 0x0E06)
            n = e.mem[0xFC5C]
            r = bytes(e.mem[0xFC1D:0xFC1D + n])
            if r[:3] == b"\x71\xfa\x01":
                self.raw, self.out = True, b"OK"
            return r
        return bytes([0x7F, p[0], 0x11])

    def raw_read(self, n, timeout):
        r, self.out = self.out[:n], self.out[n:]
        return r

    def raw_cmd(self, cmd, n_resp, timeout=2.0):
        assert self.raw
        seg, a, n = cmd[1], cmd[2] << 8 | cmd[3], cmd[4] or 256
        if cmd[0] == ord("X"):
            return b""
        phys = seg << 16 | a
        data = bytes(self.img[phys - 0x100000:phys - 0x100000 + n]) if seg >= 0x10 else \
            bytes(self.img[phys:phys + n])
        s = sum(data) & 0xFFFF
        if phys in self.bad_once:
            self.bad_once.discard(phys)
            data = data[:10] + bytes([data[10] ^ 1]) + data[11:]
        return (bytes([0xA5]) + cmd[1:]) + data + s.to_bytes(2, "little")


# ---------------------------------------------------------------- steps

def unlock(link, deadline, send_key=True):
    """Seed constant check, then 27 FD / 27 FE with the key sent at most once.
    Returns (granted, seed, record); with send_key=False it stops after the seed (no key)."""
    import verify_keygen as vk
    polls = 0
    while time.monotonic() < deadline:
        polls += 1
        try:
            link.connect()
        except BaseException as e:
            if isinstance(e, KeyboardInterrupt):
                raise
            time.sleep(0.2)
            continue
        rec, note = vk.read_progrec(link, 1.5)
        if rec is None:
            log("21 F0/F1: %s -- no key without a verified seed constant; re-watching" % note)
            link.close(); time.sleep(0.8)
            continue
        alpha = kg.seed_const_from_progrec(rec)
        if alpha != kg.SEED_CONST:
            log("seed constant 0x%04X != SEED_CONST 0x%04X -- stopping, nothing sent" % (alpha, kg.SEED_CONST))
            return False, None, rec
        log("seed constant 0x%04X confirmed (21 F1) -> 27 FD" % alpha)
        try:
            r = link.send([0x27, 0xFD], timeout=1.5)
        except Exception as e:
            r = b""
            log("27 FD: %s" % e)
        if len(r) < 6 or r[:2] != b"\x67\xfd":
            log("no seed: %s -- re-watching" % (r.hex(" ") if r else "no answer"))
            link.close(); time.sleep(0.8)
            continue
        seed = bytes(r[2:6])
        if not send_key:
            log("seed %s (no key sent)" % seed.hex(" "))
            return False, seed, rec
        key = kg2.key_from_seed(seed)
        log("seed %s -> level-2 key %s (sent once)" % (seed.hex(" "), key.hex(" ")))
        try:
            resp = link.send([0x27, 0xFE] + list(key), timeout=1.5)
        except Exception as e:
            log("27 FE: no clean answer (%s) -- stopping, no retry" % e)
            return False, seed, rec
        log("27 FE -> %s" % resp.hex(" "))
        return resp[:2] == b"\x67\xfe", seed, rec
    log("deadline after %d polls -- NO key sent" % polls)
    return False, None, None


def probe(link, seed):
    """Stage 1 checks in the boot loop, no key: the seed resolves under SEED_CONST, and the boot-only / level-2
    services answer with their 'no grant' NRCs (nothing is written)."""
    ms = kg.resolve_seed(seed, kg.SEED_CONST)
    checks = [(len(ms) == 1, "seed resolves under 0x%04X to ms %s (the level-2 seed uses the same constant)"
               % (kg.SEED_CONST, ms))]
    for req, want, what in (([0x21, 0x9A], b"\x7f\x21\x22", "boot-only ID read 21 9A"),
                            (list(pl.frames()[0]), b"\x7f\x3d\x11", "RAM download 3D (first payload frame)"),
                            ([0x31, 0xFA, 0x00], b"\x7f\x31\x11", "run routine 31 FA 00")):
        try:
            r = link.send(req, timeout=1.5)
        except Exception as e:
            r = str(e).encode()
        checks.append((r[:3] == want, "%s -> %s (expect %s: boot loop, no level-2 grant)"
                       % (what, r.hex(" ") if isinstance(r, bytes) else r, want.hex(" "))))
    for ok, text in checks:
        log("[%s] %s" % ("+" if ok else "-", text))
    return all(ok for ok, _ in checks)


def boot_ident(link):
    """21 9A/9B/9C after the grant: the boot block's ID strings (printed, compared with the E2 image)."""
    sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
    import emu_boot as eb
    e = eb.ecu(); eb.boot_state(e); e.w16(0xFD0A, 0x101)
    for lid in (0x9A, 0x9B, 0x9C):
        try:
            r = link.send([0x21, lid], timeout=1.5)
        except Exception as e2:
            r = str(e2).encode()
        e.mem[0xFC1D:0xFC1F] = bytes([0x21, lid]); e.call(0x09B0)
        ref = bytes(e.mem[0xFC1D:0xFC1D + e.mem[0xFC5C]])
        text = bytes(c if 32 <= c < 127 else 0x2E for c in r[2:]).decode() if isinstance(r, bytes) else r
        log("21 %02X -> %s  [%s]" % (lid, text, "= E2 boot" if r == ref else "differs from the E2 image: expected in the per-unit date/serial and the application/calibration IDs"))


def load_payload(link):
    for f in pl.frames()[:-1]:
        for attempt in range(3):
            try:
                r = link.send(list(f), timeout=1.5)
            except Exception as e:
                r = str(e).encode()
            if r[:1] == b"\x7d":
                break
        else:
            raise IOError("3D at %02X%02X refused: %s" % (f[3], f[4], r.hex(" ") if isinstance(r, bytes) else r))
    log("payload loaded (%d x 3D) -> 31 FA 00" % (len(pl.frames()) - 1))
    r = link.send([0x31, 0xFA, 0x00], timeout=1.5)
    if r[:3] != b"\x71\xfa\x01":
        raise IOError("31 FA 00 -> %s" % r.hex(" "))
    hello = link.raw_read(2, 2.0)
    if hello != b"OK":
        raise IOError("payload did not start: %r" % hello)
    log("payload running (\"OK\")")


def read_block(link, seg, addr, n, tries=5):
    cmd = bytes([ord("R"), seg, addr >> 8, addr & 0xFF, n & 0xFF])
    cnt = n or 256
    why = ""
    for attempt in range(tries):
        try:
            r = link.raw_cmd(cmd, 5 + cnt + 2)
        except Exception as e:
            why = str(e)
            time.sleep(0.05)
            continue
        if len(r) == 7 + cnt and r[:5] == bytes([0xA5]) + cmd[1:] and \
                int.from_bytes(r[5 + cnt:], "little") == sum(r[5:5 + cnt]) & 0xFFFF:
            if attempt:
                log("R %02X:%04X good after %d re-read(s) (%s)" % (seg, addr, attempt, why))
            return r[5:5 + cnt]
        why = "bad block (%d bytes)" % len(r)
        time.sleep(0.05)
    raise IOError("R %02X:%04X: %s" % (seg, addr, why))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0")
    ap.add_argument("--out", default=OUT, help="path prefix for <out>.bin / <out>.map (resumed when present)")
    ap.add_argument("--watch", type=float, default=300, help="seconds to wait for the 27 FD window")
    ap.add_argument("--stage", choices=("probe", "sanity", "full"), default="full",
                    help="probe = 27 FD seed + no-grant checks, NO key; sanity = key once, load the reader, a few "
                         "known reads, reset; full = sanity + the whole 256 KB (default)")
    ap.add_argument("--selftest", action="store_true", help="offline run against a simulated ECU")
    ap.add_argument("--compare", default=L1FULL, help="image whose cal + program the read must equal (default: the "
                    "level-1 read of the stock car); 'none' after the car was flashed with another image: then only "
                    "the three CRC stamps decide")
    args = ap.parse_args()

    assert (kg.SEED_CONST, kg.KEY_CONST) == (0x9DD8, 0x3F3F)
    l1 = open(args.compare, "rb").read() if args.compare != "none" else None
    link = SimLink() if args.selftest else KLine(args.port)
    if args.selftest:
        args.out += "_selftest"
    img = bytearray(open(args.out + ".bin", "rb").read()) if os.path.exists(args.out + ".bin") else bytearray(b"\xff" * SIZE)
    got = bytearray(open(args.out + ".map", "rb").read()) if os.path.exists(args.out + ".map") else bytearray(SIZE)

    def save():
        for ext, data in ((".bin", img), (".map", got)):
            with open(args.out + ext + ".tmp", "wb") as f:
                f.write(data)
            os.replace(args.out + ext + ".tmp", args.out + ext)

    log("level-2 %s stage, out %s.bin (%d bytes already read)" % (args.stage, args.out, sum(got)))
    log("WATCHING %s for %d s -- ignition ON, engine OFF" % (args.port, args.watch))
    if args.stage == "probe":
        _, seed, _ = unlock(link, time.monotonic() + args.watch, send_key=False)
        ok = seed is not None and probe(link, seed)
        link.close()
        log("PROBE %s. No key was sent. The ECU is in the boot loader: ignition OFF ~30 s now."
            % ("PASS" if ok else "FAILED"))
        return 0 if ok else 6
    granted, seed, rec = unlock(link, time.monotonic() + args.watch)
    if not granted:
        log("NOT UNLOCKED -- nothing read. Ignition OFF ~30 s before driving.")
        link.close()
        return 2
    try:
        boot_ident(link)
        load_payload(link)
        # sanity: the seed constant via both address views, the key constant, the factory record (vs 21 F0/F1)
        # and a calibration block we already have from the level-1 read
        a0 = read_block(link, 0x00, 0x3DA2, 2)
        a1 = read_block(link, SEG0, 0x3DA2, 2)
        beta = read_block(link, SEG0, 0x3D72, 2)
        rec0 = read_block(link, SEG0, 0x3D74, 48)
        cal = read_block(link, SEG0, 0x8000, 0)
        checks = [(a0 == a1 == b"\x9d\xd8", "seed constant 0x003DA2 = %s, 0x103DA2 = %s (expect 9d d8)"
                   % (a0.hex(" "), a1.hex(" "))),
                  (beta == b"\x3f\x3f", "key constant 0x103D72 = %s (expect 3f 3f)" % beta.hex(" ")),
                  (rec0 == rec, "factory record 0x103D74 %s the 21 F0/F1 answer" % ("=" if rec0 == rec else "!=")),
                  (l1 is None or cal == l1[0x8000:0x8100], "0x108000 block %s the comparison image"
                   % ("(not compared)" if l1 is None else "=" if cal == l1[0x8000:0x8100] else "!="))]
        for ok, text in checks:
            log("[%s] %s" % ("+" if ok else "-", text))
        if not all(ok for ok, _ in checks):
            raise IOError("sanity check failed -- address mapping is not what the code says; stopping")
        if args.stage == "sanity":
            link.raw_cmd(b"X\x00\x00\x00\x00", 0, 0.2)
            log("SANITY PASS -- loader and key verified on the car; payload told to reset (ECU restarts)")
            return 0
        t0, done = time.monotonic(), 0
        todo = [o for o in range(0, SIZE, 256) if not all(got[o:o + 256])]
        for i, o in enumerate(todo):
            seg, a = SEG0 + (o >> 16), o & 0xFFFF
            img[o:o + 256] = read_block(link, seg, a, 0)
            got[o:o + 256] = b"\x01" * 256
            done += 256
            if i % 64 == 63 or i == len(todo) - 1:
                save()
                rate = done / max(time.monotonic() - t0, 1e-3)
                log("0x%05X  %d/%d B  %.0f B/s  eta %.0f s" % (o, sum(got), SIZE, rate, (SIZE - sum(got)) / max(rate, 1)))
        link.raw_cmd(b"X\x00\x00\x00\x00", 0, 0.2)
        log("done -- payload told to reset; the ECU restarts normally")
    except (IOError, KeyboardInterrupt) as e:
        log("STOPPED: %s -- partial image saved; cycle ignition and re-run to resume (needs a new 27 FD/FE)" % e)
        return 4
    finally:
        save()
        link.close()

    (bs, bc), (ps, pc), (cs, cc) = stamps(img)
    diff = [o for o in range(0x8000, SIZE) if img[o] != l1[o]] if l1 is not None else []
    log("boot stamp 0x%04X computed %s; program 0x%04X computed 0x%04X; calibration 0x%04X computed 0x%04X"
        % (bs, "0x%04X" % bc if bc is not None else "n/a", ps, pc, cs, cc))
    log("cal + program vs %s: %d bytes differ%s" % (os.path.basename(args.compare), len(diff), "" if not diff else
        " (first at 0x%05X)" % diff[0]))
    log("seed constant 0x3DA2 = %s, key constant 0x3D72 = %s; boot record 0x3D74 %s"
        % (img[0x3DA2:0x3DA4].hex(" "), img[0x3D72:0x3D74].hex(" "),
           "valid" if kg.progrec_ok(bytes(img[0x3D74:0x3DA4])) else "INVALID"))
    log("EEPROM area 0x4000-0x7FFF: %d of 16384 bytes non-FF (content not shown)"
        % sum(1 for b in img[0x4000:0x8000] if b != 0xFF))
    good = bc == bs and pc == ps and cc == cs and not diff
    log("RESULT: %s" % ("PASS -- complete, consistent 256 KB backup" if good else "CHECK FAILED -- see above"))
    return 0 if good else 5


if __name__ == "__main__":
    sys.exit(main())
