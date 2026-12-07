#!/usr/bin/env python3
"""Level-1 boot-loader reader: SecurityAccess 27 81/82, then SID 35 80 over the cal and program flash (K-line, KKL).

Wire format, from the E2 boot code (kwp_read_memory 0x115C, boot_addr_range_valid 0x2DBA, boot_read_mem 0x2EC0):
  request   35 80 AH AM AL N           address = file offset of the 256 KB image (AH:AM:AL), 1 <= N <= 48
  response  75 80 AH AM AL N <N data> C_lo C_hi    C = ~crc16 (poly 0x8408 reflected, init 0xFFFF) over 75..data
  readable  cal file 0x8000-0xFFEF, 0xFFF0-0xFFF7 (separate class: a block may not straddle 0xFFEF/0xFFF0),
            program 0x10000-0x3FFFF. NRC 33 without FD0A.1 (the level-1 grant), NRC 12 for a bad range/length.
Boot block 0x0000-0x3FFF and EEPROM emulation 0x4000-0x7FFF are NOT readable this way (level-2 / bench).

Safety: the only SIDs on the wire are 10 (session), 21 F0/F1 (programming record), 27 (security access), 35 80 (read)
and 82 (end). The key is the car-proven level-1 key (ems3132_keygen, SEED_CONST 0x9DD8 / KEY_CONST 0x3F3F) and is sent
AT MOST ONCE per run: a wrong key writes a persistent marker (0x00 -> cal 0x7FF0). Before the seed request the unit's
own seed constant is read from its factory programming record (21 F0/F1, no key); a mismatch stops the run. The `27 81` request is gated in application mode (NRC 22
once the immobilizer authorizes), so the tool watches the line and asks for the seed right after ignition-on.
After the run the ECU sits in the boot loader: ignition OFF ~30 s before starting the engine.

Before streaming, a block the earlier DDLI dump already holds is read back and compared (plus the program stamp word
at 0x10010 = 0x2FBA): no match, no dump. Output <out>.bin (256 KB, 0xFF where not read) and <out>.map (1 byte per
image byte: 1 = read by 35 80, 2 = taken from the DDLI dump, 0 = not read); a re-run resumes, after a new ignition
cycle and one new key. --missing seeds a new image with the DDLI dump and reads only what it lacks (~22 KB, 468
requests: cal 0x0000-0x005F, cal 0x2DF0-0x7FF7, program 0x10000-0x1050F); without it the whole range is read.

  python3 -I projects/dumper_flasher/l1_read.py --port kkl:/dev/ttyUSB0 --out projects/dumper_flasher/dumps/car_8200483739_l1full
  python3 -I projects/dumper_flasher/l1_read.py --missing --port kkl:/dev/ttyUSB0      # only what the DDLI dump lacks
  python3 -I projects/dumper_flasher/l1_read.py --selftest        # offline, against a simulated ECU
"""
import argparse
import importlib.util
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
import ems3132_keygen as kg       # noqa: E402
import verify_keygen as vk        # noqa: E402

SIZE = 0x40000
BLOCK = 48
REGIONS = ((0x8000, 0xFFF0), (0xFFF0, 0xFFF8), (0x10000, 0x40000))     # [start, end) per address class
PRIORITY = ((0xAE00, 0xFFF0), (0xFFF0, 0xFFF8), (0x1000E, 0x104F0))     # gaps of the DDLI dump, read first
REF = os.path.join(HERE, "dumps", "car_8200483739.bin")                 # DDLI dump (+ .map, 1 byte per word)
CHECK_AT = 0x10000            # program header: 0x10000-0x1000D in the DDLI dump, stamp word 0x2FBA at 0x10010
ALLOWED_SIDS = {0x10, 0x21, 0x27, 0x35, 0x82}
NRC_TEXT = {0x12: "subFunctionNotSupported", 0x22: "conditionsNotCorrect", 0x33: "securityAccessDenied",
            0x35: "invalidKey", 0x36: "exceededNumberOfAttempts"}


def crc16_x25(data):
    c = 0xFFFF
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c


def crc16_a001(data, c):
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def stamps(img):
    """E2 CRC layout (as projects/two_step/build_two_step.py): ((stored, computed) program, (stored, computed) cal)."""
    w = lambda o: int.from_bytes(img[o:o + 2], "little")
    d = lambda o: int.from_bytes(img[o:o + 4], "little") - 0x100000
    rng = [(d(0x10014 + 8 * i), d(0x10018 + 8 * i)) for i in range(w(0x10012))]
    prog = crc16_a001(b"".join(img[s:e + 1] for s, e in rng), w(0x10070))
    lo, hi = d(0xFFE4), d(0xFFE8)
    cal = crc16_a001(img[lo:hi + 1], w(0x805A)) if 0x8000 <= lo < hi < 0x10000 else None
    return (w(0x10010), prog), (w(0xFFE0), cal)


def blocks(regions):
    """48-byte (or shorter) blocks inside each address class, in order."""
    for lo, hi in regions:
        for cls_lo, cls_hi in REGIONS:
            a, b = max(lo, cls_lo), min(hi, cls_hi)
            while a < b:
                n = min(BLOCK, b - a)
                yield a, n
                a += n


def log(msg):
    print("%s %s" % (time.strftime("%H:%M:%S"), msg), flush=True)


# ---------------------------------------------------------------- transport

def open_transport(port):
    """projects/logger/logger.py KLineKwp (5-baud init, KWP framing) behind security_verifier's RepoKwp adapter,
    with this tool's own SID whitelist on the loaded module instance (logger.py itself stays read-only)."""
    spec = importlib.util.spec_from_file_location("logger", os.path.join(ROOT, "projects", "logger", "logger.py"))
    lg = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(lg)
    lg.ALLOWED_SIDS = ALLOWED_SIDS
    return vk.RepoKwp(lg.KLineKwp(port.split(":", 1)[1] if port.startswith("kkl:") else port))


def read_block(kwp, a, n, tries=4):
    """One 35 80 request -> n bytes, or raise after `tries` bad answers."""
    req = [0x35, 0x80, a >> 16 & 0xFF, a >> 8 & 0xFF, a & 0xFF, n]
    why = ""
    for _ in range(tries):
        try:
            r = kwp.send(req, timeout=1.5)
        except Exception as e:                        # timeout / bad frame / echo: retry
            why = str(e)
            time.sleep(0.2)
            continue
        if r[:1] == b"\x7f":
            why = "NRC %02X (%s)" % (r[2], NRC_TEXT.get(r[2], "?")) if len(r) >= 3 else r.hex(" ")
            if len(r) >= 3 and r[2] in (0x12, 0x33):  # range refused / no grant: retrying cannot help
                break
            continue
        if len(r) != n + 8 or list(r[:6]) != [0x75] + req[1:]:
            why = "bad answer %s" % r.hex(" ")
            continue
        if crc16_x25(r[:6 + n]) ^ 0xFFFF != int.from_bytes(r[6 + n:], "little"):
            why = "CRC mismatch %s" % r.hex(" ")
            continue
        return bytes(r[6:6 + n])
    raise IOError("35 80 %06X/%d failed: %s" % (a, n, why))


class SimKwp:
    """Offline ECU for --selftest: level-1 seed/key with the car's constants, 35 80 from an image."""
    def __init__(self, img, gate_polls=2):
        self.img, self.gate, self.granted, self.seed = img, gate_polls, False, None

    def connect(self):
        if self.gate > 0:
            self.gate -= 1
            raise IOError("no 5-baud init response (ignition off)")

    def send(self, p, timeout=1.5):
        if p[:1] == [0x21] and p[1] in (0xF0, 0xF1):         # factory programming record halves
            i = 0 if p[1] == 0xF0 else 24
            return bytes([0x61, p[1]]) + kg.CAR_PROGREC0[i:i + 24]
        if p[:2] == [0x27, 0x81]:
            self.seed = kg.ecu_seed_wire(int(time.monotonic() * 1000) & 0xFFFF)
            return b"\x67\x81" + self.seed
        if p[:2] == [0x27, 0x82]:
            self.granted = bytes(p[2:]) == kg.key_bytes_from_seed(self.seed)
            return b"\x67\x82" if self.granted else b"\x7f\x27\x35"
        if p[:2] == [0x35, 0x80]:
            if not self.granted:
                return b"\x7f\x35\x33"
            a, n = p[2] << 16 | p[3] << 8 | p[4], p[5]
            if not (0 < n <= BLOCK and any(lo <= a and a + n <= hi for lo, hi in REGIONS)):
                return b"\x7f\x35\x12"
            r = bytes([0x75] + p[1:]) + self.img[a:a + n]
            return r + (crc16_x25(r) ^ 0xFFFF).to_bytes(2, "little")
        return b"\x7f" + bytes(p[:1]) + b"\x11"

    def close(self):
        pass


# ---------------------------------------------------------------- run

def unlock(kwp, deadline):
    """Watch for the ignition-on window, take ONE seed, send the proven key ONCE. True = 67 82."""
    polls = 0
    while time.monotonic() < deadline:
        polls += 1
        try:
            kwp.connect()                              # 5-baud init: fails until ignition is on
        except BaseException as e:                     # logger raises LinkError, the fallback SystemExit
            if isinstance(e, KeyboardInterrupt):
                raise
            time.sleep(0.2)
            continue
        if not vk.check_seed_const(kwp, 1.5):         # 21 F0/F1: this unit's own seed constant, no key
            log("seed constant check failed -- NO key sent")
            return False
        log("link up -> 27 81")
        try:
            r = kwp.send([0x27, 0x81], timeout=1.5)
        except Exception as e:
            r = b""
            log("27 81: %s" % e)
        if len(r) < 6 or r[:2] != b"\x67\x81":
            if r[:1] == b"\x7f" and len(r) >= 3:
                log("no seed: NRC %02X (%s) -- re-watching" % (r[2], NRC_TEXT.get(r[2], "?")))
            try:
                kwp.close()
            except Exception:
                pass
            time.sleep(0.8)
            continue
        seed = bytes(r[2:6])
        key = bytes(kg.key_bytes_from_seed(seed))
        log("seed %s -> key %s (sent once)" % (seed.hex(" "), key.hex(" ")))
        try:                                           # whatever happens now, no second key in this run
            resp = kwp.send([0x27, 0x82] + list(key), timeout=1.5)
        except Exception as e:
            log("27 82: no clean answer (%s) -- stopping, no retry" % e)
            return False
        log("27 82 -> %s" % resp.hex(" "))
        return resp == b"\x67\x82"
    log("deadline after %d polls -- no seed, NO key sent" % polls)
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--port", default="kkl:/dev/ttyUSB0")
    ap.add_argument("--out", default=os.path.join(HERE, "dumps", "car_8200483739_l1full"),
                    help="path prefix for <out>.bin and <out>.map (resumed when present)")
    ap.add_argument("--watch", type=float, default=300, help="seconds to wait for the ignition-on seed window")
    ap.add_argument("--missing", action="store_true",
                    help="seed a new image with the DDLI dump and read only the bytes it lacks")
    ap.add_argument("--selftest", action="store_true", help="offline run against a simulated ECU (no serial port)")
    args = ap.parse_args()

    assert (kg.SEED_CONST, kg.KEY_CONST) == (0x9DD8, 0x3F3F), "keygen constants are not the car-proven ones"
    ref = open(REF, "rb").read()
    ref_map = open(REF[:-4] + ".map", "rb").read()
    if args.selftest:
        e2 = open(os.path.join(ROOT, "firmware", "extracted", "logan16_S110140011A_E2_full.bin"), "rb").read()
        sim = bytearray(e2[:0x8000]) + ref[0x8000:0x10000] + e2[0x10000:]     # car cal + E2 program
        kwp, args.out = SimKwp(bytes(sim)), args.out + "_selftest"
    else:
        kwp = open_transport(args.port)

    img = bytearray(open(args.out + ".bin", "rb").read()) if os.path.exists(args.out + ".bin") else \
        bytearray(b"\xff" * SIZE)
    got = bytearray(open(args.out + ".map", "rb").read()) if os.path.exists(args.out + ".map") else bytearray(SIZE)
    if args.missing and not any(got):
        for o in range(SIZE):
            if ref_map[o // 2]:
                img[o], got[o] = ref[o], 2

    def save():
        for ext, data in ((".bin", img), (".map", got)):
            with open(args.out + ext + ".tmp", "wb") as f:
                f.write(data)
            os.replace(args.out + ext + ".tmp", args.out + ext)

    log("level-1 reader: SEED_CONST=0x9DD8 KEY_CONST=0x3F3F, out %s.bin, %d bytes already read"
        % (args.out, sum(1 for g in got if g)))
    log("WATCHING %s for %d s -- switch ignition ON now (engine off)" % (args.port, args.watch))
    if not unlock(kwp, time.monotonic() + args.watch):
        log("NOT UNLOCKED -- nothing read. Ignition OFF ~30 s before driving.")
        return 2
    try:
        # zero-risk correctness check against what the DDLI dump already holds
        hdr = read_block(kwp, CHECK_AT, BLOCK)
        known = [i for i in range(BLOCK) if ref_map[(CHECK_AT + i) // 2]]
        bad = [i for i in known if hdr[i] != ref[CHECK_AT + i]]
        log("check 0x%05X: %s  (%d known bytes, %d differ; stamp word %s)"
            % (CHECK_AT, hdr.hex(), len(known), len(bad), hdr[0x10:0x12].hex(" ")))
        if bad or not known or hdr[0x10:0x12] != b"\xba\x2f":
            log("CHECK FAILED -- address encoding or data is not what the firmware says; nothing streamed")
            return 3
        img[CHECK_AT:CHECK_AT + BLOCK], got[CHECK_AT:CHECK_AT + BLOCK] = hdr, b"\x01" * BLOCK
        cal = read_block(kwp, 0x8060, BLOCK)
        if any(ref_map[(0x8060 + i) // 2] and cal[i] != ref[0x8060 + i] for i in range(BLOCK)):
            log("CHECK FAILED at cal 0x0060 vs DDLI dump -- nothing streamed")
            return 3
        log("check passed (program header + cal 0x0060 match the DDLI dump) -- streaming")

        todo = [(a, n) for a, n in list(blocks(PRIORITY)) + list(blocks(REGIONS)) if not all(got[a:a + n])]
        todo = list(dict.fromkeys(todo))
        need = sum(1 for lo, n in blocks(REGIONS) for o in range(lo, lo + n) if not got[o])
        t0, done = time.monotonic(), 0
        for a, n in todo:
            if all(got[a:a + n]):
                continue
            img[a:a + n] = read_block(kwp, a, n)
            got[a:a + n] = b"\x01" * n
            done += n
            if done % (BLOCK * 64) < n:
                save()
                rate = done / (time.monotonic() - t0)
                log("0x%05X  %d/%d B  %.0f B/s  eta %.0f s"
                    % (a, done, need, rate, max(need - done, 0) / max(rate, 1)))
    except (IOError, KeyboardInterrupt) as e:
        log("STOPPED: %s -- partial image saved; re-run after an ignition cycle to resume" % e)
        return 4
    finally:
        save()
        try:
            kwp.close()
        except Exception:
            pass
        log("ECU is in the boot loader: ignition OFF ~30 s before starting the engine")

    (ps, pc), (cs, cc) = stamps(img)
    both = [o for o in range(0x8000, SIZE) if got[o] == 1 and ref_map[o // 2]]
    diff = [o for o in both if img[o] != ref[o]]
    log("image: %d bytes read by 35 80, %d from the DDLI dump, %d of the 0x37FF8 readable not read"
        % (got.count(1), got.count(2), sum(1 for a, n in blocks(REGIONS) for o in range(a, a + n) if not got[o])))
    log("program stamp 0x%04X computed 0x%04X %s; cal stamp 0x%04X computed %s"
        % (ps, pc, "OK" if ps == pc else "MISMATCH", cs,
           "n/a (no valid descriptor at cal 0x7FE0)" if cc is None else
           "0x%04X %s" % (cc, "OK" if cs == cc else "MISMATCH")))
    log("vs DDLI dump: %d bytes read by both, %d differ%s"
        % (len(both), len(diff),
           "" if not diff else " (first at 0x%05X)" % diff[0]))
    log("marker cal 0x7FF0 = 0x%02X (0xFF = no wrong-key record); cal 0x7FF0-0x7FF7: %s"
        % (img[0xFFF0], img[0xFFF0:0xFFF8].hex(" ")))
    return 0 if ps == pc and not diff else 5


if __name__ == "__main__":
    sys.exit(main())
