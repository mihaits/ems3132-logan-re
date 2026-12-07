#!/usr/bin/env python3
"""Read-only on-car verifier for the EMS3132 SecurityAccess keygen (level 0x81/0x82).

What it does (and nothing else):
  5-baud K-line init to the ECU (0x7A) + StartDiagnosticSession 10 C0
  21 80      read the live identification (LID 0x80) -- hardware / software numbers
  27 81      requestSeed          -> 67 81 <seed 4 bytes>
  <keygen>   compute the key from the seed (default: the level-1 algorithm from the
             car's own E2 boot code; pluggable candidates for testing alternatives)
  27 82 key  sendKey              -> 67 82 = KEY ACCEPTED (keygen verified on the car)
                                   or 7F 27 35 = rejected
  82         endCommunication (best effort)

It never sends any memory read/write/erase/download service. The handshake itself is the
only thing on the wire. SID whitelist enforced in code.

Known side effects you must understand before running it on the car:
  - A WRONG key makes the ECU record the failure persistently: it programs 0x00 into
    calibration 0x7FF0 (file 0xFFF0; 0xFF = virgin, per the reference E2 image) and sets
    the security retry delay (~1.25 s in the E2 boot loop). Every later session then
    starts with that delay until the marker is reprogrammed away. One test, one bit.
  - ANY successful seed request (27 81) hands the ECU over from the application to the
    boot loader (outputs safe, engine won't start): cycle ignition OFF for ~30 s after
    the run before driving.
  - In application mode the seed request is permission-gated by the ECU (0x124220:
    engine-run flags AND key-on AND immobilizer NOT authorized). On a healthy car with
    the key authorized, 27 81 typically answers 7F 27 22 (conditionsNotCorrect) -- that
    is the gate, not a keygen failure. In that case try the request immediately after
    ignition-on (before the UCH handshake authorizes the immo), or with the immo link
    inactive. Once the ECU is in the boot loop, the gate no longer applies.

Usage:
  python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --read-alpha  # NO-KEY: the unit's seed constant (21 F1)
  python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --probe     # NO-KEY: capture + resolve seeds
  python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --probe --seeds 5
  python3 -I verify_keygen.py --resolve 6e263179                  # offline: analyse a captured seed
  python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0            # the car test (sends a key)
  python3 -I verify_keygen.py --port kkl:COM3 --yes              # no confirm prompt
  python3 -I verify_keygen.py --selftest                         # offline, no car
  python3 -I verify_keygen.py --port kkl:/dev/ttyUSB0 --plugin FILE
                                                # FILE = a python module exposing a function
                                                # keygen(seed4_bytes) -> 4 key bytes

Recommended order on the car: run --read-alpha FIRST (2026-12-08: the per-unit seed constant is the CRC word of
the factory programming record, readable with 21 F0/F1 without a key, even with the engine running). The key test
reads it again and refuses to send a key if it differs from SEED_CONST. --probe (seed sampling) is the older,
indirect way to the same constant.
Older note: run --probe FIRST. It never sends a key, so it cannot write the
failure marker; if it confirms the E2 model, the subsequent key test is a near-formality. Only a
wrong key (the plain run, not --probe) writes the persistent marker.

Requires: pyserial for the real run (nothing for --selftest). Run it from this folder;
if the repo tree is present it reuses projects/logger/logger.py's proven K-line stack
(same code the dumper used on 2026-12-06); otherwise a built-in equivalent is used.
"""
import argparse
import importlib.util
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ems3132_keygen as kg            # noqa: E402

ECU_ADDR = 0x7A
TESTER_ADDR = 0xF1
SESSION = 0xC0
ALLOWED_SIDS = {0x10, 0x21, 0x27, 0x82}   # verifier whitelist: session, LID read, security access, end

NRC_TEXT = {0x10: "generalReject", 0x11: "serviceNotSupported", 0x12: "subFunctionNotSupported",
            0x21: "busyRepeatRequest", 0x22: "conditionsNotCorrect", 0x35: "invalidKey",
            0x36: "exceededNumberOfAttempts", 0x78: "responsePending"}


# ---------------------------------------------------------------- transport

def open_transport(port):
    """Reuse projects/logger/logger.py's KLineKwp when the repo tree is present;
    otherwise fall back to the built-in equivalent (same wire protocol)."""
    repo_logger = os.path.join(HERE, "..", "logger", "logger.py")
    if os.path.exists(repo_logger):
        import importlib.util
        spec = importlib.util.spec_from_file_location("logger", repo_logger)
        lg = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(lg)
        lg.ALLOWED_SIDS = ALLOWED_SIDS
        path = port.split(":", 1)[1] if port.startswith("kkl:") else port
        return RepoKwp(lg.KLineKwp(path)), "repo logger KLineKwp"
    return BuiltInKwp(port), "built-in KWP transport"


class RepoKwp:
    """Adapter around the repo's KLineKwp: returns negative responses instead of raising."""
    def __init__(self, inner):
        self.inner = inner

    NEG = re.compile(r"negative response ([0-9A-Fa-f]{2})")

    def connect(self):
        self.inner.connect()

    def send(self, payload, timeout=1.5):
        try:
            r = self.inner.send_kwp(list(payload), timeout=timeout)
            return bytes(r)
        except Exception as e:                      # LinkError("negative response XX ...")
            m = self.NEG.search(str(e))
            if m:
                return bytes([0x7F, payload[0], int(m.group(1), 16)])
            raise

    def close(self):
        try:
            self.inner.send_kwp([0x82], timeout=0.3)
        except Exception:
            pass


class BuiltInKwp:
    """Minimal KWP-on-K-line client for the raw KKL cable (FTDI/CH340). Wire logic matches
    projects/logger/logger.py's KLineKwp: 10400 8N1, 5-baud init via break-condition
    bit-banging, KWP frames [0x80|len target source payload checksum], echo dropped."""

    P3_S = 0.06

    def __init__(self, port):
        path = port.split(":", 1)[1] if port.startswith("kkl:") else port
        import serial
        self.ser = serial.Serial(path, 10400, timeout=0.02)
        self.ser.dtr = self.ser.rts = False
        try:
            self.ser.set_low_latency_mode(True)         # FTDI latency timer 16 -> 1 ms
        except Exception:
            pass
        self.t_last = 0.0

    # -- low-level helpers (same as logger.py) --
    def _read(self, n, timeout):
        buf, end = b"", time.monotonic() + timeout
        while len(buf) < n and time.monotonic() < end:
            buf += self.ser.read(n - len(buf))
        return buf

    def _quiet(self, need_s=0.3, limit_s=8.0):
        end, last = time.monotonic() + limit_s, time.monotonic()
        while time.monotonic() < end:
            if self.ser.read(64):
                last = time.monotonic()
            elif time.monotonic() - last >= need_s:
                return True
        return False

    def _five_baud(self, addr):
        self.ser.break_condition = False
        self._quiet(0.4)
        bits = [0] + [(addr >> i) & 1 for i in range(8)] + [1]
        t = time.monotonic()
        for i, b in enumerate(bits):
            self.ser.break_condition = (b == 0)
            while time.monotonic() < t + 0.2 * (i + 1):
                pass
        self.ser.break_condition = False
        self.ser.reset_input_buffer()

    def connect(self):
        sync = b""
        for attempt in range(2):
            if attempt:
                time.sleep(5.5)
            self._quiet(0.3, 0.6)
            self._five_baud(ECU_ADDR)
            sync = self._read(3, 0.6)                       # 55 KB1 KB2
            if len(sync) == 3 and sync[0] == 0x55:
                time.sleep(0.03)                             # W4
                self.ser.write(bytes([sync[2] ^ 0xFF]))
                self._read(1, 0.1)                           # our echo
                if self._read(1, 0.1) == bytes([ECU_ADDR ^ 0xFF]):
                    break
        else:
            raise SystemExit("no 5-baud init response from 0x%02X (got %s)"
                             % (ECU_ADDR, sync.hex(" ")))
        self.t_last = time.monotonic()
        r = self.send([0x10, SESSION], timeout=1.0)
        if not r or r[0] != 0x50 or (len(r) >= 2 and r[1] != SESSION):
            raise SystemExit("unexpected session response: %s" % r.hex(" "))

    def _frame(self, timeout):
        hdr = self._read(3, timeout)
        if len(hdr) < 3:
            return None
        n = hdr[0] & 0x3F
        if not n:
            ln = self._read(1, 0.05)
            if not ln:
                return None
            hdr, n = hdr + ln, ln[0]
        rest = self._read(n + 1, 0.05 + n * 0.002)
        f = hdr + rest
        if len(rest) != n + 1 or sum(f[:-1]) & 0xFF != f[-1]:
            raise SystemExit("bad frame %s" % f.hex(" "))
        return hdr[2], bytes(f[len(hdr):-1])

    def send(self, payload, timeout=1.5):
        sid = payload[0]
        if sid not in ALLOWED_SIDS:
            raise ValueError("SID 0x%02X refused: verifier is read-only" % sid)
        n = len(payload)
        f = bytes([0x80 | n, ECU_ADDR, TESTER_ADDR]) if n < 64 else \
            bytes([0x80, ECU_ADDR, TESTER_ADDR, n])
        f += bytes(payload) + bytes([sum(f) & 0xFF])
        for _ in range(3):
            wait = self.P3_S - (time.monotonic() - self.t_last)
            if wait > 0:
                time.sleep(wait)
            self.ser.reset_input_buffer()
            self.ser.write(f)
            echo = self._read(len(f), 0.05 + len(f) * 0.0015)
            if echo != f:
                self.t_last = time.monotonic()
                raise SystemExit("echo mismatch (bus busy?): sent %s got %s"
                                 % (f.hex(" "), echo.hex(" ")))
            end = time.monotonic() + timeout
            fr = None
            while time.monotonic() < end:
                fr = self._frame(end - time.monotonic())
                self.t_last = time.monotonic()
                if fr is None:
                    break
                src, data = fr
                if src != ECU_ADDR or not data:
                    continue
                if data[0] == sid + 0x40:
                    return data
                if data[0] == 0x7F and len(data) >= 3 and data[1] == sid:
                    if data[2] == 0x78:                     # response pending
                        end = time.monotonic() + timeout
                        continue
                    return data                              # negative: caller decides
                if data[0] == 0x7F and len(data) >= 3:
                    return data
            if fr is None:
                raise SystemExit("no response to %s" % bytes(payload).hex(" "))
        raise SystemExit("ECU stayed busy for %s" % bytes(payload).hex(" "))

    def close(self):
        try:
            self.send([0x82], timeout=0.3)
        except Exception:
            pass


# ---------------------------------------------------------------- the car test

BANNER = """\
READ-ONLY KEYGEN VERIFIER -- what goes on the wire:
  10 C0 (session)   21 80 (identification)   27 81 (requestSeed)
  27 82 <key> (sendKey -- ONLY after your confirmation)   82 (end)
No memory read / write / erase / download service is ever sent.
A WRONG key records a persistent failure marker on the ECU (0x00 -> cal 0x7FF0)
and sets a ~1.25 s retry delay; the marker stays until a full reflash.
After ANY seed request the ECU sits in the boot loader: cycle ignition (off ~30 s)
before driving."""


def load_plugin(path):
    spec = importlib.util.spec_from_file_location("plug", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    for name in ("keygen", "key_bytes_from_seed"):
        fn = getattr(mod, name, None)
        if callable(fn):
            return fn
    raise SystemExit("plugin %s: no keygen(seed4_bytes) -> 4 bytes function found" % path)


def show_identity(data):
    txt = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    print("[.] LID 0x80 raw: %s" % data.hex(" "))
    print("    ascii      : %s" % txt)
    print("    expected   : hardware 8200326380, software 8200483739 (E2 family)")


def read_progrec(kwp, timeout):
    """Factory programming record via 21 F0 + 21 F1 (no key). Returns (48 bytes or None, note)."""
    rec = b""
    for lid in (0xF0, 0xF1):
        try:
            r = kwp.send([0x21, lid], timeout=timeout)
        except BaseException as e:                      # logger raises LinkError, the fallback SystemExit
            if isinstance(e, KeyboardInterrupt):
                raise
            return None, "21 %02X: %s" % (lid, e)
        if not r or len(r) != 26 or r[:2] != bytes([0x61, lid]):
            return None, "21 %02X answered %s" % (lid, r.hex(" ") if r else "nothing")
        rec += r[2:]
    if not kg.progrec_ok(rec):
        return None, "record fails its marker/CRC check: %s" % rec.hex(" ")
    return rec, "ok"


def check_seed_const(kwp, timeout):
    """Pre-key guard: True = the unit's own constant equals SEED_CONST (or the LIDs did not answer: warned).
    False = a different constant, or a record that answers but fails its CRC: no key may be sent."""
    rec, note = read_progrec(kwp, timeout)
    if rec is None and note.startswith("record fails"):
        print("[-] the programming record answered but %s -- not sending a key." % note)
        return False
    if rec is None:
        print("[~] seed constant not readable via 21 F0/F1 (%s); relying on SEED_CONST = 0x%04X" % (note, kg.SEED_CONST))
        return True
    alpha = kg.seed_const_from_progrec(rec)
    if alpha != kg.SEED_CONST:
        print("[-] this unit's seed constant is 0x%04X (factory programming record), the keygen has 0x%04X: "
              "a key would be WRONG. Set SEED_CONST = 0x%04X first. Nothing sent." % (alpha, kg.SEED_CONST, alpha))
        return False
    print("[+] seed constant 0x%04X read from the unit (21 F1) = SEED_CONST" % alpha)
    return True


def read_alpha(port, timeout):
    """No-key read of the unit's seed constant from its factory programming record."""
    kwp, stack = open_transport(port)
    print("[.] %s: 5-baud init to 0x%02X + session 10 %02X" % (stack, ECU_ADDR, SESSION))
    kwp.connect()
    try:
        rec, note = read_progrec(kwp, timeout)
    finally:
        kwp.close()
    if rec is None:
        print("[-] %s" % note)
        return 3
    alpha = kg.seed_const_from_progrec(rec)
    text = bytes(c if 32 <= c < 127 else 0x2E for c in rec).decode()
    print("[.] factory programming record: %s\n    ascii: %s" % (rec.hex(" "), text))
    print("[+] seed constant (boot 0x3DA2) = 0x%04X; keygen SEED_CONST = 0x%04X -> %s"
          % (alpha, kg.SEED_CONST, "MATCH" if alpha == kg.SEED_CONST else "DIFFERENT: set SEED_CONST before any key"))
    return 0 if alpha == kg.SEED_CONST else 1


def car_test(port, keyfn, yes, repeat, timeout):
    print(BANNER)
    print()
    kwp, stack = open_transport(port)
    print("[.] %s: 5-baud init to 0x%02X + session 10 %02X" % (stack, ECU_ADDR, SESSION))
    kwp.connect()
    print("[.] link up")
    try:
        r = kwp.send([0x21, 0x80], timeout=timeout)
        if r and r[0] == 0x61:
            show_identity(r[2:])
        else:
            print("[.] LID 0x80: %s" % (r.hex(" ") if r else "none"))
        if keyfn is kg.key_bytes_from_seed and not check_seed_const(kwp, timeout):
            return 4
        verdict = None
        seed_granted = False
        for attempt in range(1, repeat + 1):
            if attempt > 1:
                wait_s = 3.0      # FCA6 = 1250 ticks ~ 1.25 s (E2 boot loop), with margin
                print("[.] waiting %.0f s for the security retry delay to clear..." % wait_s)
                time.sleep(wait_s)
            r = kwp.send([0x27, 0x81], timeout=timeout)
            if r and r[0] == 0x7F and len(r) >= 3 and r[2] == 0x22 and attempt == 1 and not seed_granted:
                # two causes share NRC 0x22: the retry delay (FCA6, up to ~10 s if a failure
                # was recorded earlier and the app decrements at 8 ms) or the permission gate
                print("[.] requestSeed answered NRC 22 once: waiting 15 s to rule out the "
                      "retry delay, then asking again...")
                time.sleep(15.0)
                r = kwp.send([0x27, 0x81], timeout=timeout)
            if not r or r[0] != 0x67 or len(r) < 6 or r[1] != 0x81:
                if r and r[0] == 0x7F and len(r) >= 3:
                    nrc = r[2]
                    print("[-] requestSeed refused: NRC %02X (%s)" % (nrc, NRC_TEXT.get(nrc, "?")))
                    if nrc == 0x22:
                        print("""    conditionsNotCorrect has two causes here:
    1) the security retry delay still running (FCA6 != 0): a failed key earlier -- this
       power cycle or the persistent marker -- loads 1250 ticks at session start
       (1.25 s in the boot loop, possibly ~10 s while the application decrements it).
       Wait ~15 s and rerun; it is not a keygen failure.
    2) the application-mode permission gate (0x124220: engine-run flags AND key-on AND
       immobilizer NOT authorized). On a healthy car with the key authorized this is
       expected. Try the request right after ignition-on (before the UCH handshake
       completes) or with the immo link inactive; once the ECU is in the boot loop
       (FD06.4) the gate no longer applies.""")
                    verdict = 2
                    break
                raise SystemExit("unexpected requestSeed response: %s" % (r.hex(" ") if r else "none"))
            seed_granted = True
            seed = r[2:6]
            print("[.] seed (attempt %d): %s" % (attempt, seed.hex(" ")))
            key = bytes(keyfn(seed))
            if len(key) != 4:
                raise SystemExit("keygen returned %d bytes, expected 4" % len(key))
            print("[.] key  (computed): %s" % key.hex(" "))
            if not yes:
                ans = input("[?] send this key? a rejection writes the persistent marker "
                            "(y/N) ").strip().lower()
                if ans != "y":
                    print("[.] aborted before sendKey; ECU is in the boot loader: "
                          "cycle ignition before driving.")
                    verdict = 2
                    break
            r = kwp.send([0x27, 0x82] + list(key), timeout=timeout)
            if r == b"\x67\x82":
                print("[+] PASS (attempt %d): ECU answered 67 82 -- KEY ACCEPTED. "
                      "The keygen is verified on this car." % attempt)
                verdict = 0
                break
            if r and len(r) == 3 and r[:2] == b"\x7f\x27":
                nrc = r[2]
                print("[-] FAIL (attempt %d): sendKey answered NRC %02X (%s)"
                      % (attempt, nrc, NRC_TEXT.get(nrc, "?")))
                if nrc == 0x35:
                    print("""    invalidKey: the ECU rejected the key AND recorded the failure persistently
    (0x00 -> cal 0x7FF0, ~1.25 s retry delay on every later session until reflash).
    If the seed bytes arrived correctly, this candidate algorithm is wrong for this unit.""")
                verdict = 1
                continue
            print("[~] Inconclusive: unexpected sendKey response: %s" % (r.hex(" ") if r else "none"))
            verdict = 3
            break
        if verdict == 1 and repeat == 1:
            print("[-] keygen NOT verified on this car.")
    finally:
        kwp.close()
        if seed_granted:
            print("[.] session ended; the ECU is in the boot loader until an ignition cycle "
                  "-- turn it OFF for ~30 s before driving.")
        else:
            print("[.] session ended.")
    return verdict if verdict is not None else 3


# ---------------------------------------------------------------- no-key seed probe

PROBE_BANNER = """\
READ-ONLY SEED PROBE -- NO KEY IS EVER SENT.
  10 C0 (session)   21 80 (identification)   27 81 (requestSeed) x N   82 (end)
It captures seeds only and resolves them offline against the keygen model, to check -- BEFORE
you ever risk a sendKey -- whether this unit's get_seed matches the E2 model (boot constant
0x13F6). A seed request drops the ECU into the boot loader (engine off): cycle ignition (off
~30 s) before driving. A seed request writes NO persistent marker; only a wrong key does, and
this mode never sends one."""


def _timing_fit(ms_seq, times):
    """How many consecutive seed pairs have ms-delta consistent with wall-clock delta, and the total.

    The ms counter (FC96) ticks ~1/ms and wraps at 0x10000 (~65.5 s), so deltas are taken mod 0x10000;
    the wall delta includes comms latency, hence a loose tolerance. Under the WRONG (sibling) constant
    the ms values are XOR-scrambled, so their deltas do not track wall-clock -- that is what breaks the
    const-vs-sibling tie.
    """
    good = tot = 0
    for i in range(1, len(ms_seq)):
        if ms_seq[i] is None or ms_seq[i - 1] is None:
            continue
        dms = (ms_seq[i] - ms_seq[i - 1]) & 0xFFFF
        dwall = (times[i] - times[i - 1]) * 1000.0
        tot += 1
        if abs(dms - dwall) < max(60.0, 0.4 * dwall):
            good += 1
    return good, tot


def analyse_seeds(seeds, times=None, scan_all=False):
    """Offline analysis shared by --probe and --resolve. Sends nothing. Returns an exit code:
    0 = confirmed E2 (key would be accepted), 1 = not confirmed (do not send a key)."""
    E2 = kg.SEED_CONST                                     # 0x13F6
    SIB = kg.sibling_const(E2)                             # 0x1C0E -- seed-indistinguishable from E2
    print()
    print("[.] OFFLINE ANALYSIS -- no key is sent")
    e2_ms, sib_ms = [], []
    confirmed_e2 = True
    for i, seed in enumerate(seeds, 1):
        ident = kg.identify_seed(seed)
        if ident:
            for c, label, ms in ident:
                print("[+] seed %d %s -> const 0x%04X [%s], ms=0x%04X" % (i, seed.hex(" "), c, label, ms))
        else:
            print("[-] seed %d %s -> no match to any known constant" % (i, seed.hex(" ")))
        r_e2 = kg.resolve_seed(seed, E2)
        r_sib = kg.resolve_seed(seed, SIB)
        e2_ms.append(r_e2[0] if r_e2 else None)
        sib_ms.append(r_sib[0] if r_sib else None)
        if not r_e2:
            confirmed_e2 = False
            if scan_all:
                cand = kg.recover_candidates(seed)
                print("    full-space recovery (the pair differs by 0x%04X): %s" % (kg.SIBLING_MASK,
                      ", ".join("const 0x%04X/ms 0x%04X" % (c, m) for c, m in cand)))

    # The const-vs-sibling tie: seeds cannot break it (both reproduce every seed and k_lo differs).
    ambiguity_broken = False
    if confirmed_e2:
        print("[.] NOTE: seeds cannot by themselves tell const 0x%04X from its CRC-sibling 0x%04X "
              "(= 0x%04X^0x%04X);" % (E2, SIB, E2, kg.SIBLING_MASK))
        print("    the sibling would need a different key. 0x%04X is not a value real firmware uses, "
              "and the" % SIB)
        print("    timing check below is what actually rules it out.")
        if times and len(times) == len(seeds) and sum(x is not None for x in e2_ms) >= 2:
            g2, t2 = _timing_fit(e2_ms, times)
            gs, ts = _timing_fit(sib_ms, times)
            print("[.] ms-vs-wall-clock fit:  const 0x%04X -> %d/%d pairs consistent;  "
                  "sibling 0x%04X -> %d/%d" % (E2, g2, t2, SIB, gs, ts))
            for i in range(1, len(e2_ms)):
                if e2_ms[i] is None or e2_ms[i - 1] is None:
                    continue
                dms = (e2_ms[i] - e2_ms[i - 1]) & 0xFFFF
                print("    seed %d->%d: dms(0x%04X)=%-6d wall=%6.0f ms" % (i, i + 1, E2, dms,
                      (times[i] - times[i - 1]) * 1000.0))
            ambiguity_broken = (t2 >= 2 and g2 == t2 and gs < ts)
            print("    => %s" % ("timing fits 0x%04X and NOT the sibling: ambiguity broken, this is E2."
                                 % E2 if ambiguity_broken else
                                 "inconclusive (need >=2 cleanly-timed seeds where only 0x%04X fits)." % E2))
        else:
            print("[.] timing check skipped (need >=2 timed seeds; use --probe --seeds 3+ on the car).")

    print()
    if confirmed_e2 and ambiguity_broken:
        print("[+] VERDICT: seeds resolve under E2 0x%04X AND the timing rules out the sibling." % E2)
        print("    This unit's get_seed matches the keygen; the level-1 key will be accepted. No key")
        print("    was sent -- you can proceed to the key test with high confidence.")
        return 0
    if confirmed_e2:
        print("[~] VERDICT: every seed resolves under E2 0x%04X, but the sibling 0x%04X is not yet ruled"
              % (E2, SIB))
        print("    out by timing. Very likely E2 (the sibling is not a real constant). For certainty,")
        print("    rerun --probe with 3+ seeds spaced ~0.2-2 s apart, or accept the small residual risk.")
        return 0
    print("[-] VERDICT: NOT confirmed as E2 -- do NOT send a key. The resolved constant(s) above show")
    print("    what this unit actually uses; the keygen's 0x%04X would be rejected." % E2)
    return 1


def seed_probe(port, nseeds, timeout):
    """Connect, read identity, request N seeds (never a key), then analyse offline."""
    print(PROBE_BANNER)
    print()
    kwp, stack = open_transport(port)
    print("[.] %s: 5-baud init to 0x%02X + session 10 %02X" % (stack, ECU_ADDR, SESSION))
    kwp.connect()
    print("[.] link up")
    captured, stamps = [], []
    try:
        r = kwp.send([0x21, 0x80], timeout=timeout)
        if r and r[0] == 0x61:
            show_identity(r[2:])
        else:
            print("[.] LID 0x80: %s" % (r.hex(" ") if r else "none"))
        for i in range(1, nseeds + 1):
            r = kwp.send([0x27, 0x81], timeout=timeout)    # requestSeed -- the ONLY security SID used here
            if r and r[0] == 0x7F and len(r) >= 3 and r[2] == 0x22 and i == 1 and not captured:
                print("[.] requestSeed answered NRC 22 once (gate or retry delay); waiting 15 s, "
                      "then asking again...")
                time.sleep(15.0)
                r = kwp.send([0x27, 0x81], timeout=timeout)
            if not r or r[0] != 0x67 or len(r) < 6 or r[1] != 0x81:
                if r and r[0] == 0x7F and len(r) >= 3:
                    print("[-] requestSeed refused: NRC %02X (%s)" % (r[2], NRC_TEXT.get(r[2], "?")))
                    if r[2] == 0x22:
                        print("    NRC 22 = the app-mode gate (engine/key/immo) or the retry delay. Try at "
                              "ignition-on\n    (before the immo is authorized), or with the immo link "
                              "inactive; in the boot loop the gate is gone.")
                else:
                    print("[-] unexpected requestSeed response: %s" % (r.hex(" ") if r else "none"))
                break
            seed = bytes(r[2:6])
            captured.append(seed)
            stamps.append(time.monotonic())
            print("[.] seed %d: %s" % (i, seed.hex(" ")))
    finally:
        kwp.close()
        if captured:
            print("[.] session ended; the ECU is in the boot loader until an ignition cycle -- turn it "
                  "OFF for ~30 s before driving.")
        else:
            print("[.] session ended.")
    if not captured:
        print("[-] no seed captured; nothing to analyse.")
        return 3
    return analyse_seeds(captured, stamps, scan_all=True)


# ---------------------------------------------------------------- varied-gap tie-break (still NO KEY)

VARY_BANNER = """\
VARIED-GAP TIE-BREAK -- NO KEY IS EVER SENT.
  per session: 10 C0 (session)  27 81 (requestSeed)  82 (end)   [21 80 once, for identity]
Each 27 81 reboots the ECU, so a seed's ms counts from that session's reboot. By capturing one seed
per session with DELIBERATELY VARIED gaps, the real constant's ms tracks the measured gaps while its
CRC-sibling's does not -- which picks the real constant (and so the real key) WITHOUT sending a key.
Keep ignition ON / engine OFF for the whole run (~2-3 min). After it, cycle ignition OFF ~30 s."""


def report_tiebreak(seeds, elapsed_ms):
    """Print the timing tie-break for a captured set. Returns 0 (decisive) or 1 (not). Sends nothing."""
    v = kg.tiebreak_by_elapsed(seeds, elapsed_ms)
    print()
    print("[.] TIMING TIE-BREAK -- no key is sent")
    if len(v["pair"]) != 2:
        print("[-] constant recovery did not give a sibling pair: %s -- cannot tie-break."
              % ["0x%04X" % c for c in v["pair"]])
        return 1
    print("[.] sibling pair: 0x%04X / 0x%04X" % tuple(v["pair"]))
    for c in v["pair"]:
        f = v["fits"][c]
        msdisp = " ".join((("0x%04X" % m) if m is not None else "--") for m in f["ms"])
        print("    const 0x%04X: ms=[%s]" % (c, msdisp))
        print("        residual=%s ms" % " ".join("%+d" % r for r in f["residual"]))
        print("        median=%+.0f  MAD=%.0f ms  inliers=%d  (std=%.0f)"
              % (f["median"], f["mad"], f["inliers"], f["std"]))
    for i, s in enumerate(seeds):
        g = elapsed_ms[i] if i < len(elapsed_ms) else None
        print("    seed %d %s  elapsed=%s" % (i, s.hex(" "),
              "epoch (dropped)" if g is None else "%.0f ms" % g))
    print()
    if v["winner"] is None:
        print("[~] INCONCLUSIVE: %s." % v["reason"])
        print("    Do NOT send a key. Recapture with wider/cleaner gaps, or do the bench read (option E).")
        return 1
    if v["decisive"]:
        print("[+] DECISIVE: real constant = 0x%04X  (%s)." % (v["winner"], v["reason"]))
        print("    Set ems3132_keygen.SEED_CONST = 0x%04X, re-run --selftest, then the one-shot key test."
              % v["winner"])
        return 0
    print("[~] NOT DECISIVE: best guess 0x%04X, margin too small (%s)." % (v["winner"], v["reason"]))
    print("    Do NOT send a key. Recapture with wider gaps, or do the bench read (option E).")
    return 1


def seed_probe_vary(port, sleeps, timeout):
    """Capture one seed per session with varied gaps, then break the const/sibling tie. Never a key."""
    print(VARY_BANNER)
    print()
    kwp, stack = open_transport(port)
    print("[.] %s: waiting for the ECU -- switch ignition ON (engine OFF)..." % stack)
    deadline = time.monotonic() + 15 * 60
    while True:
        try:
            kwp.connect()
            break
        except Exception as e:
            if time.monotonic() > deadline:
                print("[-] no ECU response within 15 min (ignition never came up): %r" % e)
                return 3
            time.sleep(1.0)
    print("[.] link up -- hold ignition ON for the whole run (~%d s of captures)"
          % int(sum(sleeps) + 8 * (len(sleeps) + 1)))
    seeds, elapsed_ms, prev_resp = [], [], None
    targets = [None] + list(sleeps)                        # session 0 = ignition epoch (dropped from fit)
    try:
        for idx, slp in enumerate(targets):
            if idx > 0:
                try:
                    kwp.close()
                except Exception:
                    pass
                time.sleep(slp)
                try:
                    kwp.connect()
                except Exception as e:
                    print("[-] session %d: re-init failed (%r); skipping" % (idx, e))
                    continue
            if idx == 0:
                r = kwp.send([0x21, 0x80], timeout=timeout)
                if r and r[0] == 0x61:
                    show_identity(r[2:])
            t_req = time.monotonic()
            r = kwp.send([0x27, 0x81], timeout=timeout)    # requestSeed -- the ONLY security SID used
            t_resp = time.monotonic()
            if not r or r[0] != 0x67 or len(r) < 6 or r[1] != 0x81:
                nrc = r[2] if (r and r[0] == 0x7F and len(r) >= 3) else None
                print("[-] session %d: no seed (%s)" % (idx, ("NRC %02X" % nrc) if nrc is not None
                      else (bytes(r or b"").hex(" ") or "none")))
                continue
            seed = bytes(r[2:6])
            seeds.append(seed)
            elapsed_ms.append(None if prev_resp is None else (t_req - prev_resp) * 1000.0)
            prev_resp = t_resp
            print("[.] session %d: seed %s  (elapsed %s)" % (idx, seed.hex(" "),
                  "epoch" if elapsed_ms[-1] is None else "%.0f ms" % elapsed_ms[-1]))
    finally:
        try:
            kwp.close()
        except Exception:
            pass
        if seeds:
            print("[.] done; the ECU is in the boot loader -- cycle ignition OFF ~30 s before driving.")
    if len(seeds) < 4:
        print("[-] only %d seed(s) captured; need >=4 (1 epoch + >=3 timed). Nothing conclusive." % len(seeds))
        if seeds:
            analyse_seeds(seeds, scan_all=True)
        return 3
    analyse_seeds(seeds, scan_all=True)                    # shows the recovered pair (not E2) first
    return report_tiebreak(seeds, elapsed_ms)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    ap.add_argument("--port", default=None, help="serial device, e.g. kkl:/dev/ttyUSB0 or kkl:COM3")
    ap.add_argument("--plugin", help="python file with keygen(seed4_bytes) -> 4 key bytes")
    ap.add_argument("--yes", action="store_true", help="skip the confirm prompt before sendKey")
    ap.add_argument("--repeat", type=int, default=1, metavar="N",
                    help="test N attempts (each wrong one writes the failure marker; default 1)")
    ap.add_argument("--timeout", type=float, default=1.5, help="response timeout s (default 1.5)")
    ap.add_argument("--selftest", action="store_true", help="offline algorithm self-test, no car")
    ap.add_argument("--probe", action="store_true",
                    help="NO-KEY probe: capture seeds and resolve them offline (validate before any key)")
    ap.add_argument("--seeds", type=int, default=3, metavar="N",
                    help="number of seeds to capture in --probe (default 3)")
    ap.add_argument("--vary", action="store_true",
                    help="with --probe: varied-gap capture to break the const/sibling tie (still NO key)")
    ap.add_argument("--gaps", default="0.5,9,22,36,48", metavar="S",
                    help="with --probe --vary: inter-session sleeps in s, comma-separated (default 0.5,9,22,36,48)")
    ap.add_argument("--read-alpha", action="store_true",
                    help="NO-KEY: read the unit's seed constant from its factory programming record (21 F0/F1)")
    ap.add_argument("--resolve", metavar="HEX",
                    help="offline only: analyse captured seed(s), comma-separated 8-hex-digit words, no car")
    ap.add_argument("--tiebreak", metavar="LIST",
                    help="offline only: seedhex:elapsed_ms[,...] (first elapsed '-' = epoch); break the tie, no car")
    args = ap.parse_args()

    if args.selftest:
        sys.exit(0 if kg.selftest() else 1)

    if args.resolve:                                    # offline analysis of supplied seeds, no port
        seeds = []
        for tok in args.resolve.split(","):
            tok = tok.strip().replace(" ", "")
            if len(tok) != 8:
                ap.error("--resolve expects 8 hex digits per seed (4 wire bytes), got %r" % tok)
            seeds.append(bytes.fromhex(tok))
        sys.exit(analyse_seeds(seeds, scan_all=True))

    if args.tiebreak:                                   # offline tie-break on captured seeds+gaps, no port
        seeds, elapsed = [], []
        for tok in args.tiebreak.split(","):
            h, _, g = tok.strip().partition(":")
            h = h.replace(" ", "")
            if len(h) != 8:
                ap.error("--tiebreak expects seedhex:elapsed_ms, 8 hex digits per seed, got %r" % tok)
            seeds.append(bytes.fromhex(h))
            elapsed.append(None if g.strip() in ("", "-") else float(g))
        sys.exit(report_tiebreak(seeds, elapsed))

    if not args.port:
        ap.error("give --port (e.g. kkl:/dev/ttyUSB0), or --selftest / --resolve / --tiebreak for offline use")

    if args.read_alpha:
        rc = read_alpha(args.port, args.timeout)
        print("[.] exit code %d" % rc)
        sys.exit(rc)

    if args.probe:
        if args.vary:
            sleeps = [float(x) for x in args.gaps.split(",") if x.strip() != ""]
            rc = seed_probe_vary(args.port, sleeps, args.timeout)
        else:
            rc = seed_probe(args.port, max(1, args.seeds), args.timeout)
        print("[.] exit code %d" % rc)
        sys.exit(rc)

    keyfn = kg.key_bytes_from_seed                      # default: E2 boot level-1 algorithm
    keyname = "ems3132 E2 boot level-1 (0x1476 port)"
    if args.plugin:
        keyfn = load_plugin(args.plugin)
        keyname = "plugin %s" % args.plugin
    print("[.] keygen under test: %s" % keyname)
    rc = car_test(args.port, keyfn, args.yes, max(1, args.repeat), args.timeout)
    print("[.] exit code %d" % rc)
    sys.exit(rc)


if __name__ == "__main__":
    main()
