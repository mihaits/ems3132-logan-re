#!/usr/bin/env python3
"""
EMS3132 (Dacia Logan 1.6 8V K7M) live-data logger over an ELM327 (Bluetooth or USB)
on the OBD2 K-line, ISO 14230 / KWP2000.

Primary target: E3 (Euro 3) software S110140023A, cal 8201010375 (the owner's car).
Secondary:      E2 software S110140011A (--ver e2): same LIDs, lengths and byte order,
                except LID 0xAA (E2 12 bytes, E3 13 bytes).

*** UNTESTED ON THE CAR. ***  Written from the static reverse-engineering only
(re/e3/questions/q_kwp_app.md §4, re/e3/questions/q_units.md, projects/logger/LOGGER_DESIGN.md).

*** READ-ONLY. ***  The script only ever sends these KWP services:
    0x10 StartDiagnosticSession, 0x21 ReadDataByLocalIdentifier,
    0x3E TesterPresent, 0x82 StopCommunication.
Anything else is refused by send_kwp() (whitelist). There is no write, no
security access, no IO control, no routine, no DTC clear, no DDLI, no flashing.

Run --probe first: it prints LID 0x80 (calibration ident, compared with the
E3 image) and LID 0x81 (the VIN stored in the ECU - your car's own VIN), and
checks every LID length against the selected decode table.

Requirements: Python 3.8+, pyserial (pip install pyserial) - not needed for --mock.
Usage:
    python -I logger.py --port COM5 --probe          # one-shot check
    python -I logger.py --port COM5 --lids A2,A4     # log to CSV until Ctrl-C
    python -I logger.py --mock --probe               # dry run, no adapter needed
    python -I logger.py --ver e2 ...                 # E2 (S110140011A) decoding
"""

import argparse
import csv
import datetime as _dt
import sys
import time

# ---------------------------------------------------------------- configuration
PORT = "COM5"          # ELM: COM5, /dev/rfcomm0, /dev/ttyUSB0, bt:<MAC>; raw KKL cable: kkl:/dev/ttyUSB0
BAUD = 38400           # ignored by most BT adapters; USB ELM327 clones are 38400 or 9600
LIDS = ["A2", "A4"]    # LIDs polled round-robin (see DECODE below)
SESSION = "C0"         # StartDiagnosticSession sub-function: C0, B0, A0 or 80 (80 needed for LIDs 0x90-0x97)
VER = "e2"             # decode table: e2 = the car (E2 code S110140011A + cal 8200483739, default) or e3 (S110140023A)
ECU_ADDR = 0x7A        # 5-baud init / physical target address of the enhanced KWP dispatcher
TESTER_ADDR = 0xF1     # the ECU requires source 0xF1
MIN_GAP_S = 0.055      # P3: minimum gap between ECU reply and next request (ISO default; ECU limit unknown)
CMD_TIMEOUT_S = 3.0    # host-side timeout waiting for the ELM '>' prompt
INIT_TIMEOUT_S = 8.0   # the first request also does the 5-baud init (~2.5 s)
RESP_COUNT_SUFFIX = True   # append " 1" so the ELM returns after one response (ELM v1.3+)
MAX_FAILS = 3          # consecutive failed polls before re-init
MAX_REINITS = 5        # consecutive failed re-inits before giving up

ALLOWED_SIDS = {0x10, 0x21, 0x3E, 0x82}      # read-only whitelist; do NOT extend

NRC_TEXT = {0x10: "generalReject", 0x11: "serviceNotSupported", 0x12: "subFunctionNotSupported/invalidFormat",
            0x21: "busyRepeatRequest", 0x22: "conditionsNotCorrect", 0x78: "responsePending"}

# Identification as stored in the analysed images (q_kwp_app.md §4.2 / §7). LID 0x81 is the VIN written into the
# ECU, so a car's own ECU shows its own VIN; LID 0x80 holds calibration part numbers (5 of its 24 bytes are
# overwritten by the boot loader from programming record 0, so a few bytes may differ legitimately).
IDENT = {
    "e3": {"vin": b"X7LLSRABH8H137285",
           "lid80": bytes.fromhex("82 00 91 53 12 15 30 30 31 82 00 59 83 93 00 E0 43 00 83 02 22 FF 00 00")},
    "e2": {"vin": b"X7LLSRAHH6H014386",           # E2 image VIN; lid80 = the car's own ident (sw 8200483739)
           "lid80": bytes.fromhex("82 00 48 37 39 15 30 30 31 82 00 32 63 80 00 E1 F0 00 8F 07 E0 FF 00 00")},
}


# ---------------------------------------------------------------- unit conversions (q_units.md, q_kwp_app.md §4.1)
def _word(h, l):
    return h * 256 + l


def _map_kpa(x):           # ECU's own OBD PID 0x0B conversion (E3 0x1246D0); sensor fit to be checked on the car
    return round(x * 92 / 256) + 10


def _temp(x):              # coolant / IAT, OBD PID 05/0F convention (high)
    return round(0.625 * x - 40, 1)


def _o2(x):                # OBD PID 14/15: raw*125/64 * 5 mV
    return round(x * 0.009766, 3)


# TPS byte = ADC/4 (0-255 <-> 0-5 V; E2 0xE26D, E3 0xE29E): 45 = 0.88 V at closed throttle on the car.
# Throttle opening is measured from the ECU's learned closed position (LID A9 byte 10), read once at start,
# to the pedal-on-the-floor plateau measured on the car (engine-off sweep, 228-232 -> 230 = 4.51 V).
TPS_CLOSED = 45
TPS_WOT = 230


def _tps_v(x):
    return round(x * 5 / 255, 3)


def _tps(x):
    return round(min(100.0, max(0, x - TPS_CLOSED) * 100 / (TPS_WOT - TPS_CLOSED)), 1)


def _adv(x):               # 0.375 deg/bit, TDC at raw ~61.3 (+-1 deg, confirm with a timing light)
    return round(0.375 * x - 23, 2)


def _injms(h, l):          # 4 us T1 ticks, excludes the dead-time adder
    return round(_word(h, l) * 0.004, 3)


def _batt(x):              # batt_volt_norm = high byte of 4*(V*2048 - 0x4000): V = 8 + x/32 (med-high)
    return round(8 + x / 32, 2)


def _ratio128(x):          # lambda factor / adaptive, 0x80 = 1.0
    return round(x / 128, 3)


def _pct128(x):            # (x - 128) * 100 / 128 %
    return round((x - 128) * 100 / 128, 1)


def _s8(x):
    return x - 256 if x > 127 else x


def _raw(x):
    return x


def _hex(*b):
    return "".join("%02X" % x for x in b)


def _bit(n):               # bit n of a little-endian flag word sent as (lo, hi)
    return lambda lo, hi: ((hi << 8 | lo) >> n) & 1


def _bbit(n):              # bit n of a single flag byte
    return lambda x: (x >> n) & 1


def _adc_v(h, l):          # raw 10-bit ADC word (C167 ADDAT keeps the channel number in bits 12-15)
    return round(((h << 8 | l) & 0x3FF) * 5 / 1023, 3)


def _adc_batt(h, l):       # ch8: 28.2 mV per count at the battery
    return round(((h << 8 | l) & 0x3FF) * 0.0282, 2)


def _vss_kmh(h, l):        # km/h = 169984 / VSS period (4 us), med
    p = _word(h, l)
    return round(169984 / p, 1) if p else 0


def _rpm_t180(a, b, c, d):  # 180 deg period u32 in 4 us -> rpm = 7.5e6 / T180
    t = (a << 24) | (b << 16) | (c << 8) | d
    return round(7.5e6 / t) if t else 0


RPM = _word

# ---------------------------------------------------------------- decode tables
# Each LID: (expected data length after "61 <LID>", [fields]).
# Field: (name, unit, (offsets...), fn(*bytes) -> value). Offsets are 0-based into the data after "61 <LID>".
# Byte layouts and E3 RAM sources: q_kwp_app.md §4.2 (listed per field in LOGGER_DESIGN.md §3).
# E2 uses the same offsets (only the RAM addresses differ) except LID 0xAA.
DECODE_E3 = {
    0xA2: (18, [
        ("closed_thr", "flag", (0, 1), _bit(5)),          # FD68 eng_throttle_flags
        ("full_thr", "flag", (0, 1), _bit(6)),
        ("running", "flag", (0, 1), _bit(7)),
        ("ac_on", "flag", (0, 1), _bit(15)),               # A/C accepted (P2.3 request + delay); E2 FD6C.15, car-confirmed
        ("closed_loop", "flag", (2,), _bbit(7)),           # FD6A.7 (PID 03 source)
        ("rpm", "rpm", (7, 8), RPM),                       # E475:E474
        ("map", "kPa", (9,), _map_kpa),                    # E29D
        ("tps_v", "V", (10,), _tps_v),                     # E29E
        ("tps", "%", (10,), _tps),                         # opening above the learned closed position
        ("o2_up", "V", (11,), _o2),                        # E189
        ("o2_down", "V", (12,), _o2),                      # E188
        ("ect", "C", (13,), _temp),                        # E254
        ("iat", "C", (14,), _temp),                        # E255
        ("batt", "V", (15,), _batt),                       # E2AE
        ("knock_avg_hi", "raw", (16,), _raw),              # E3DF
        ("extmod_duty2", "raw", (17,), _raw),              # E105
    ]),
    0xA3: (14, [
        ("rpm", "rpm", (9, 10), RPM),
        ("speed", "km/h", (11,), _raw),                    # E2AF
        ("ac_torque", "raw", (12,), _raw),                 # E076
        ("pin18_v", "V", (13,), lambda x: round(0.180 + 0.02628 * x, 3)),   # E2FE = E2FC/2
    ]),
    0xA4: (16, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),         # E409
        ("inj_ms", "ms", (13, 14), _injms),                # E565:E564
        ("adv", "degBTDC", (15,), _adv),                   # E114 (cyl index 0, after knock retard)
    ]),
    0xA5: (13, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
    ]),
    0xA6: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
        ("adv_transient", "raw_s8", (13,), _s8),           # E0DE, signed
        ("purge_flow_hi", "raw", (14,), _raw),             # E34D
        ("o2_up", "V", (15,), _o2),
        ("o2_down", "V", (16,), _o2),
    ]),
    0xA7: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
        ("idle_step_hi", "raw", (13,), _raw),              # E3BD
        ("idle_target", "rpm", (14, 15), RPM),             # E3DD:E3DC
        ("thermal_warn", "level", (16,), _raw),            # E25B, 0..3
    ]),
    0xA9: (24, [
        ("rpm", "rpm", (0, 1), RPM),
        ("batt", "V", (2,), _batt),
        ("map", "kPa", (3,), _map_kpa),
        ("tps_v", "V", (4,), _tps_v),
        ("tps", "%", (4,), _tps),
        ("ect", "C", (5,), _temp),
        ("iat", "C", (6,), _temp),
        ("o2_up", "V", (7,), _o2),
        ("o2_down", "V", (8,), _o2),
        ("speed", "km/h", (9,), _raw),
        ("tps_closed_learn", "raw", (10,), _raw),          # E76B
        ("baro", "kPa", (11,), lambda x: _map_kpa(255 - x)),   # E7F8 = 255 - baro
        ("knock_avg_hi", "raw", (12,), _raw),              # E3DF
        ("knock_adapt_max", "raw", (13,), _raw),           # E144
        ("crank_adapt_a", "raw", (14, 15), _word),         # E7C5:E7C4 .. E7CD:E7CC
        ("crank_adapt_b", "raw", (16, 17), _word),
        ("crank_adapt_c", "raw", (18, 19), _word),
        ("crank_adapt_d", "raw", (20, 21), _word),
        ("crank_adapt_e", "raw", (22, 23), _word),
    ]),
    0xAA: (13, [
        ("rpm", "rpm", (0, 1), RPM),
        ("lam_factor", "ratio", (2,), _ratio128),          # E409
        ("lam_adapt_add", "counts", (3,), lambda x: x - 128),   # E7E0
        ("lam_adapt_mul", "%", (4,), _pct128),             # E7E1
        ("inj_ms", "ms", (5, 6), _injms),
        ("adv", "degBTDC", (7,), _adv),
        ("adv_transient", "raw_s8", (8,), _s8),            # E0DE
        ("purge_flow_hi", "raw", (9,), _raw),              # E34D
        ("fuel_rate_filt", "raw", (10, 11), _word),        # E39F:E39E
        ("knock_oct_hi", "raw", (12,), _raw),              # F78E (E3 only; 0 = feature off, 0xFF = knock-sensor fault)
    ]),
    0xAB: (10, [
        ("rpm", "rpm", (0, 1), RPM),
        ("idle_target", "rpm", (2, 3), RPM),
        ("idle_air_int_hi", "raw", (4,), _raw),            # E3C1
        ("idle_adapt_hi", "raw", (5,), _raw),              # E7CF
        ("idle_step_hi", "raw", (6,), _raw),               # E3BD
        ("idle_up_adapt", "raw", (7,), _raw),              # E6F9
        ("step_cnt_a", "raw", (8,), _raw),                 # E6F7
        ("step_cnt_b", "raw", (9,), _raw),                 # E6F8
    ]),
    0xAD: (22, [
        ("mon_enable", "hex", (0,), _hex),                 # FD70: .0 fuel sys .1 misfire .5 catalyst .7 O2
        ("dtc_w3_live_hi", "hex", (5,), _hex),             # FD9F: faults 30-36
        ("misfire_mon", "raw", (8, 9), _word),             # E4EF:E4EE
        ("misfire_cyl4_hi", "raw", (10,), _raw),           # E209
        ("cat_integr_hi", "raw", (15,), _raw),             # E4A9
        ("o2_heat_up_r_hi", "raw", (18,), _raw),           # E451
        ("o2_heat_dn_r_hi", "raw", (19,), _raw),           # E453
        ("km_mil_on", "km", (20, 21), _word),              # E68F:E68E
    ]),
    0xAF: (21, [                                           # DTC status words {live, stored, MIL-request}, hex
        ("dtc_w0", "hex", tuple(range(0, 6)), _hex),
        ("dtc_w1", "hex", tuple(range(6, 12)), _hex),
        ("dtc_w2", "hex", tuple(range(12, 18)), _hex),
        ("dtc_w3_lo", "hex", tuple(range(18, 21)), _hex),
    ]),
    # ---- session 0x80 only (access 0x08): run with --session 80
    0x94: (24, [
        ("vss_kmh_period", "km/h", (0, 1), _vss_kmh),      # F8CF:F8CE
        ("freq_in_period", "4us", (2, 3), _word),          # F8CB:F8CA
        ("cc7_high", "4us", (4, 5), _word),                # F8B5:F8B4 (P2.7 input)
        ("rpm_t180", "rpm", (6, 7, 8, 9), _rpm_t180),      # F9F5..F9F2
        ("sync_status", "hex", (10, 11), _hex),            # FDCD:FDCC
        ("cam_edge_deg", "deg", (12, 13), _word),          # F9FF:F9FE
    ]),
    0x95: (24, [(name, unit, (2 * i, 2 * i + 1), fn) for i, (name, unit, fn) in enumerate([
        ("adc15_v", "V", _adc_v), ("adc14_v", "V", _adc_v), ("adc13_key_v", "V", _adc_v),
        ("adc12_v", "V", _adc_v), ("adc11_iat_v", "V", _adc_v), ("adc10_pin18_v", "V", _adc_v),
        ("adc9_map_v", "V", _adc_v), ("adc8_batt", "V", _adc_batt), ("adc7_o2up_v", "V", _adc_v),
        ("adc6_ect_v", "V", _adc_v), ("adc5_o2dn_v", "V", _adc_v), ("adc4_tps_v", "V", _adc_v)])]),
    0x96: (24, [
        ("adc3_coil_v", "V", (0, 1), _adc_v),
        ("adc2_knock_v", "V", (2, 3), _adc_v),
        ("adc1_o2heat2_v", "V", (4, 5), _adc_v),
        ("adc0_o2heat1_v", "V", (6, 7), _adc_v),
        ("ect_proc_word", "raw", (8, 9), _word),           # E5C9:E5C8
    ]),
}

# E2: identical offsets; LID 0xAA is 12 bytes (no knock-adaptation byte). The battery byte is the same
# batt_volt_norm cell (E2 E280), so V = 8 + x/32 applies to E2 too (q_kwp_app.md, corrections).
DECODE_E2 = dict(DECODE_E3)
DECODE_E2[0xAA] = (12, [f for f in DECODE_E3[0xAA][1] if f[0] != "knock_oct_hi"])

DECODE_BY_VER = {"e3": DECODE_E3, "e2": DECODE_E2}
DECODE = DECODE_E3     # replaced in main() by --ver
SESSION80_LIDS = {0x94, 0x95, 0x96}


# ---------------------------------------------------------------- transport
class LinkError(Exception):
    pass


class Elm327:
    def __init__(self, ser, verbose=False):
        self.ser = ser
        self.verbose = verbose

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
    def __init__(self, elm, session=SESSION, resp_count=RESP_COUNT_SUFFIX):
        self.elm = elm
        self.session = int(session, 16)
        self.resp_count = resp_count
        self.t_last = 0.0

    def setup_adapter(self):
        e = self.elm
        e.cmd("ATZ", timeout=5)
        # ATZ stops the old link's 3E keep-alive; the ECU only drops a session after 5.12 s of bus silence and
        # ignores a 5-baud init until then (seen on the car: BUS INIT ERROR on a quick re-run)
        time.sleep(0.5 if isinstance(self.elm.ser, MockSerial) else 6.0)
        ver = " ".join(e.cmd("ATI"))
        for c in ("ATE0", "ATL0", "ATS0", "ATH1", "ATAL"):
            e.at(c)
        e.at("ATSP4")                                       # ISO 14230-4 with 5-baud init: the only init the ECU accepts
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
        # the car (E3) answers a bare `50` without the session echo the RE predicted; accept both
        if not r or r[0] != 0x50 or (len(r) >= 2 and r[1] != self.session):
            raise LinkError("unexpected session response %s" % " ".join("%02X" % x for x in r))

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
        hint = ""
        for v, tab in DECODE_BY_VER.items():
            if tab is not DECODE and lid in tab and tab[lid][0] == len(data):
                hint = " - matches the %s layout, try --ver %s" % (v.upper(), v)
        raise LinkError("LID %02X: %d bytes, expected %d (different software?)%s" % (lid, len(data), exp, hint))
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
# Raw bytes the mock ECU puts into named fields (warm idle-ish engine, E3 scaling).
MOCK_RAW = {
    "map": [83], "tps": [10], "o2_up": [46], "o2_down": [70], "ect": [208], "iat": [112], "batt": [192],
    "speed": [50], "adv": [115], "lam_factor": [128], "lam_adapt_add": [126], "lam_adapt_mul": [131],
    "baro": [255 - 250], "idle_target": [0x03, 0x20], "inj_ms": [0x02, 0x9A], "pin18_v": [40],
    "knock_oct_hi": [0x00], "adv_transient": [0xFE], "thermal_warn": [0], "km_mil_on": [0, 0],
    "vss_kmh_period": [0x0D, 0x48], "rpm_t180": [0, 0, 0x22, 0x6A], "sync_status": [0x10, 0x00],
}


class MockSerial:
    """Fake ELM327 + ECU answering with plausible E3 (or E2) frames, for testing the script without a car."""

    def __init__(self, ver="e3"):
        self.out = b""
        self.t0 = time.monotonic()
        self.ver = ver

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
        table = DECODE_BY_VER[self.ver]
        if sid == 0x10:
            data = [0x50, req[1]]
        elif sid == 0x21 and req[1] == 0x81:
            data = [0x61, 0x81] + list(IDENT[self.ver]["vin"]) + [0xCB, 0x1C]
        elif sid == 0x21 and req[1] == 0x80:
            data = [0x61, 0x80] + list(IDENT[self.ver]["lid80"] or IDENT["e3"]["lid80"])
        elif sid == 0x21 and req[1] in table:
            n = table[req[1]][0]
            body = [0x80] * n
            if req[1] in (0x95, 0x96):                         # ADC words: channel number in bits 12-15, ~2.5 V
                chans = list(range(15, 3, -1)) if req[1] == 0x95 else [3, 2, 1, 0]
                for i, ch in enumerate(chans):
                    w = (ch << 12) | 0x200
                    body[2 * i], body[2 * i + 1] = w >> 8, w & 0xFF
            for name, unit, offs, fn in table[req[1]][1]:
                if name == "rpm":
                    body[offs[0]], body[offs[1]] = rpm >> 8, rpm & 0xFF
                elif name in MOCK_RAW and len(MOCK_RAW[name]) == len(offs):
                    for o, v in zip(offs, MOCK_RAW[name]):
                        body[o] = v
            data = [0x61, req[1]] + body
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


class BtSerial:
    """Bluetooth SPP adapter over a raw RFCOMM socket (Linux, no rfcomm bind / root needed)."""

    def __init__(self, mac, channel=1):
        import socket
        self._timeout = socket.timeout
        self.sock = socket.socket(socket.AF_BLUETOOTH, socket.SOCK_STREAM, socket.BTPROTO_RFCOMM)
        self.sock.settimeout(10)
        self.sock.connect((mac, channel))
        self.sock.settimeout(0.05)
        self.buf = b""

    def _fill(self):
        try:
            d = self.sock.recv(4096)
            if d:
                self.buf += d
        except (self._timeout, BlockingIOError):
            pass

    @property
    def in_waiting(self):
        self._fill()
        return len(self.buf)

    def read(self, n=1):
        if not self.buf:
            self._fill()
        out, self.buf = self.buf[:n], self.buf[n:]
        return out

    def write(self, data):
        self.sock.sendall(data)

    def reset_input_buffer(self):
        self.buf = b""
        self.sock.setblocking(False)
        try:
            while self.sock.recv(4096):
                pass
        except (BlockingIOError, OSError):
            pass
        self.sock.settimeout(0.05)

    def close(self):
        self.sock.close()


class KLineKwp(Kwp):
    """Raw K-line through a plain USB-serial KKL cable (FTDI/CH340, no ELM): this code does the 5-baud init,
    the KWP framing/checksum and drops the cable's echo. Same interface as Kwp. Port: kkl:/dev/ttyUSB0 or kkl:COM3.
    First car run 2026-12-06: init 55 D0 8F / 85, ~10 requests/s."""

    P3_S = 0.06            # gap before each request (ISO P3min 55 ms)

    def __init__(self, path, session=SESSION):
        import serial
        self.ser = serial.Serial(path, 10400, timeout=0.02)
        self.ser.dtr = self.ser.rts = False
        try:
            self.ser.set_low_latency_mode(True)           # FTDI latency timer 16 -> 1 ms (no root needed on Linux)
        except Exception:
            pass
        self.session = int(session, 16)
        self.resp_count = False
        self.t_last = 0.0

    def _read(self, n, timeout):
        buf, end = b"", time.monotonic() + timeout
        while len(buf) < n and time.monotonic() < end:
            buf += self.ser.read(n - len(buf))
        return buf

    def _quiet(self, need_s=0.3, limit_s=8.0):
        """Wait until the line has been silent for need_s (an old session or a periodic E1 stream ends)."""
        end, last = time.monotonic() + limit_s, time.monotonic()
        while time.monotonic() < end:
            if self.ser.read(64):
                last = time.monotonic()
            elif time.monotonic() - last >= need_s:
                return True
        return False

    def setup_adapter(self):
        return "raw K-line (%s)" % self.ser.port

    def stop_periodic(self, tries=6):
        """Stop a periodic `21 E1` stream (started by `21 E1 04`, repeats every ~48 ms with a ~17 ms gap): wait for a
        stream frame to end, then send `21 E1 05` inside the gap. Returns True once the ECU answers `61 E1`."""
        stop = bytes([0x83, ECU_ADDR, TESTER_ADDR, 0x21, 0xE1, 0x05])
        stop += bytes([sum(stop) & 0xFF])
        for _ in range(tries):
            buf, end, fr = b"", time.monotonic() + 0.3, None
            while time.monotonic() < end and fr is None:
                buf += self.ser.read(64)
                i = buf.find(bytes([TESTER_ADDR, ECU_ADDR]))
                if i >= 1 and len(buf) >= i + 2 + (buf[i - 1] & 0x3F) + 1:
                    f = buf[i - 1:i + 3 + (buf[i - 1] & 0x3F)]
                    if sum(f[:-1]) & 0xFF == f[-1]:
                        fr = f
                    else:
                        buf = buf[i:]
            if fr is None:
                return self._quiet(0.15, 0.3)              # nothing streaming
            self.ser.write(stop)
            got, end = b"", time.monotonic() + 0.15
            while time.monotonic() < end:
                got += self.ser.read(64)
                if got.startswith(stop) and len(got) >= len(stop) + 6:
                    break
            r = got[len(stop):len(stop) + 6]
            if got.startswith(stop) and r[:5] == bytes([0x82, TESTER_ADDR, ECU_ADDR, 0x61, 0xE1]):
                self.t_last = time.monotonic()
                return True
        return False

    def _five_baud(self, addr):
        self.ser.break_condition = False
        self._quiet(0.4)                                   # W0 idle
        bits = [0] + [(addr >> i) & 1 for i in range(8)] + [1]
        t = time.monotonic()
        for i, b in enumerate(bits):
            self.ser.break_condition = (b == 0)
            while time.monotonic() < t + 0.2 * (i + 1):
                pass
        self.ser.break_condition = False
        self.ser.reset_input_buffer()

    def connect(self):
        """5-baud init to 0x7A (twice, the second after the ECU's 5.12 s session time-out), then the session."""
        for attempt in range(2):
            if attempt:
                time.sleep(5.5)
            if not self._quiet(0.3, 0.6):                  # left-over periodic 21 E1 stream from an earlier run
                self.stop_periodic()
            self._five_baud(ECU_ADDR)
            sync = self._read(3, 0.6)                      # 55 KB1 KB2
            if len(sync) == 3 and sync[0] == 0x55:
                time.sleep(0.03)                           # W4
                self.ser.write(bytes([sync[2] ^ 0xFF]))
                self._read(1, 0.1)                         # our echo
                if self._read(1, 0.1) == bytes([ECU_ADDR ^ 0xFF]):
                    break
        else:
            raise LinkError("no 5-baud init response from 0x%02X (got %s)" % (ECU_ADDR, sync.hex(" ")))
        self.t_last = time.monotonic()
        r = self.send_kwp([0x10, self.session], timeout=1.0)
        if not r or r[0] != 0x50 or (len(r) >= 2 and r[1] != self.session):
            raise LinkError("unexpected session response %s" % " ".join("%02X" % x for x in r))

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
            raise LinkError("bad frame %s" % f.hex(" "))
        return hdr[2], bytes(f[len(hdr):-1])

    def send_kwp(self, payload, timeout=1.0, p3=None):
        """p3=0 sends at once: used to hit the gap right after a frame (e.g. to stop a periodic 21 E1 stream)."""
        sid = payload[0]
        if sid not in ALLOWED_SIDS:
            raise ValueError("SID 0x%02X refused: logger is read-only" % sid)
        p3 = self.P3_S if p3 is None else p3
        n = len(payload)
        f = bytes([0x80 | n, ECU_ADDR, TESTER_ADDR]) if n < 64 else bytes([0x80, ECU_ADDR, TESTER_ADDR, n])
        f += bytes(payload)
        f += bytes([sum(f) & 0xFF])
        for _ in range(4):
            wait = p3 - (time.monotonic() - self.t_last)
            if wait > 0:
                time.sleep(wait)
            self.ser.reset_input_buffer()
            self.ser.write(f)
            echo = self._read(len(f), 0.05 + len(f) * 0.0015)
            if echo != f:
                self.t_last = time.monotonic()
                raise LinkError("echo mismatch (bus busy?): sent %s got %s" % (f.hex(" "), echo.hex(" ")))
            end = time.monotonic() + timeout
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
                    if data[2] == 0x78:                    # response pending: keep listening
                        end = time.monotonic() + timeout
                        continue
                    if data[2] == 0x21:                    # busy: repeat the request
                        time.sleep(0.1)
                        break
                    raise LinkError("negative response %02X %s to %s"
                                    % (data[2], NRC_TEXT.get(data[2], "?"), bytes(payload).hex(" ")))
            else:
                continue
            if fr is None:
                raise LinkError("no response to %s" % bytes(payload).hex(" "))
        raise LinkError("ECU stayed busy for %s" % bytes(payload).hex(" "))

    def close(self):
        try:
            self.send_kwp([0x82], timeout=0.3)
        except Exception:
            pass


# ---------------------------------------------------------------- main
def open_port(args):
    if args.mock:
        return MockSerial(args.ver)
    if args.port.startswith("bt:"):                       # --port bt:AA:BB:CC:DD:EE:FF[/channel]
        mac, _, ch = args.port[3:].partition("/")
        return BtSerial(mac, int(ch or 1))
    try:
        import serial
    except ImportError:
        sys.exit("pyserial missing: pip install pyserial")
    return serial.Serial(args.port, args.baud, timeout=0.05)


def learn_tps_closed(kwp):
    """Take the throttle zero from the ECU's own learned closed position (LID A9 byte 10)."""
    global TPS_CLOSED
    try:
        d = kwp.read_lid(0xA9)
        if len(d) > 10 and 0 < d[10] < 200:
            TPS_CLOSED = d[10]
    except LinkError:
        pass
    print("TPS closed position (learned, LID A9): %d = %.2f V" % (TPS_CLOSED, _tps_v(TPS_CLOSED)))


def probe(kwp, lids, ver):
    print("decode table %s, session %02X OK" % (ver.upper(), kwp.session))
    try:
        vin = bytes(kwp.read_lid(0x81))
        same = vin[:17] == bytes(IDENT[ver]["vin"])
        print("LID 81 VIN in ECU: %r  (%s)" % (vin[:17], "= the VIN of the analysed %s image: a simulated or reference ECU"
              % ver.upper() if same else "this ECU's own VIN; the analysed %s image stores %r" % (ver.upper(), IDENT[ver]["vin"])))
    except LinkError as ex:
        print("LID 81:", ex)
    try:
        c = bytes(kwp.read_lid(0x80))
        ref = IDENT[ver]["lid80"]
        print("LID 80 cal ident: %s" % c.hex(" ").upper())
        if ref is not None:
            diff = sum(1 for a, b in zip(c, ref) if a != b) + abs(len(c) - len(ref))
            print("        vs %s: %s" % ("the car's known ident" if ver == "e2" else "the E3 image", "identical" if not diff else
                                             "%d byte(s) differ (up to 5 may come from the programming record)" % diff))
    except LinkError as ex:
        print("LID 80:", ex)
    for lid in lids:
        try:
            data = kwp.read_lid(lid)
            print("LID %02X raw: %s" % (lid, " ".join("%02X" % x for x in data)))
            print("        ", decode(lid, data))
        except LinkError as ex:
            print("LID %02X: %s" % (lid, ex))


def main():
    global DECODE
    ap = argparse.ArgumentParser(description="EMS3132 K-line live-data logger (read-only, untested on car)")
    ap.add_argument("--port", default=PORT)
    ap.add_argument("--baud", type=int, default=BAUD)
    ap.add_argument("--ver", default=VER, choices=sorted(DECODE_BY_VER),
                    help="decode table: e2 = the car (default), e3 = S110140023A")
    ap.add_argument("--lids", default=None, help="comma list, from: " +
                    ",".join("%02X" % k for k in DECODE_E3) + " (default %s; --probe default: all live LIDs)"
                    % ",".join(LIDS))
    ap.add_argument("--session", default=SESSION, choices=["C0", "B0", "A0", "80"],
                    help="80 is needed for LIDs 94/95/96")
    ap.add_argument("--out", default=None, help="CSV path (default logan_<time>.csv)")
    ap.add_argument("--raw", action="store_true", help="also log raw hex of every LID")
    ap.add_argument("--probe", action="store_true", help="read ID + each LID once, print, exit")
    ap.add_argument("--no-count", action="store_true", help="don't append the ELM response-count digit")
    ap.add_argument("--seconds", type=float, default=0, help="stop after N seconds (0 = until Ctrl-C)")
    ap.add_argument("--mock", action="store_true", help="fake adapter+ECU, no hardware")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    DECODE = DECODE_BY_VER[args.ver]

    if args.lids:
        lids = [int(x, 16) for x in args.lids.split(",") if x.strip()]
    elif args.probe:
        lids = [l for l in DECODE if l not in SESSION80_LIDS or args.session == "80"]
    else:
        lids = [int(x, 16) for x in LIDS]
    bad = [l for l in lids if l not in DECODE]
    if bad:
        sys.exit("no decode table for LID(s) %s" % ["%02X" % l for l in bad])
    if args.session != "80" and any(l in SESSION80_LIDS for l in lids):
        print("note: LIDs 94/95/96 need --session 80 (expect NRC 22 otherwise)", file=sys.stderr)

    if args.port.startswith("kkl:"):                      # raw K-line cable, no ELM
        kwp = KLineKwp(args.port[4:], args.session)
        ser = kwp.ser
    else:
        ser = open_port(args)
        kwp = Kwp(Elm327(ser, args.verbose), args.session, not args.no_count)
    try:
        print("adapter:", kwp.setup_adapter())
        kwp.connect()
        learn_tps_closed(kwp)
    except LinkError as ex:
        ser.close()
        sys.exit("init failed: %s\n(the ECU accepts 5-baud init to 0x7A only; try --session A0/B0, --no-count, -v,"
                 " or another adapter)" % ex)

    if args.probe:
        probe(kwp, lids, args.ver)
        kwp.close()
        ser.close()
        return

    cols, keymap = columns(lids)
    header = ["time", "t_s", "cycle_ms"] + cols + (["raw_%02X" % l for l in lids] if args.raw else [])
    path = args.out or _dt.datetime.now().strftime("logan_%Y%m%d_%H%M%S.csv")
    t0 = time.monotonic()
    fails = reinits = rows = 0
    print("logging LIDs %s (%s decoding) to %s  (Ctrl-C to stop)"
          % (",".join("%02X" % l for l in lids), args.ver.upper(), path))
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
