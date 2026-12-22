#!/usr/bin/env python3
"""
EMS3132 (Dacia Logan 1.6 8V K7M) live-data logger on the OBD2 K-line, ISO 14230 / KWP2000, through a raw
KKL cable (--port kkl:/dev/ttyUSB0, ~25 requests/s at P3 5 ms) or an ELM327 (USB, or Bluetooth with --port bt:<MAC>).

Target: the owner's car, E2 program code S110140011A with its own calibration 8200483739 (--ver e2, default).
--ver e3 selects the S110140023A table: same LIDs and byte order, LID 0xAA 13 bytes instead of 12.
Working on the car since 2026-12-05 (projects/logger/README.md). Sources: re/e2/FIRMWARE.md §8.2 (units),
§14.2 (LID map), §14.5 (fault table), re/e2/NAMES.md (cell names).

*** READ-ONLY. ***  The script only ever sends these KWP services:
    0x10 StartDiagnosticSession, 0x21 ReadDataByLocalIdentifier,
    0x3E TesterPresent, 0x82 StopCommunication.
Anything else is refused by send_kwp() (whitelist). There is no write, no
security access, no IO control, no routine, no DTC clear, no DDLI, no flashing.
The other nodes on the line (raw KKL cable only) get the same services, from their own LID whitelists:
the UCH body computer (keys 26xx) and the ABS unit (keys 01xx).
One exception, only when LID E1 (or the launch block EB) is polled (raw cable): 0x2C DynamicallyDefineLocalIdentifier
for identifier E1, with one of the fixed lists of 12 engine RAM words in DDLI_SETS (ddli_request_ok()). It fills the ECU's diagnostic
"what to send for E1" table in RAM, which only the 21 E1 answer reads; it is gone at the next power-down.

--probe prints LID 0x80 (calibration ident, compared with the car's), LID 0x81 (the VIN stored in the ECU),
the decoded fault words and every LID, checking each length against the decode table.

Requirements: Python 3.8+, pyserial (pip install pyserial) - not needed for --mock.
Usage (from the project root):
    python3 -I projects/logger/logger.py --port kkl:/dev/ttyUSB0 --probe        # one-shot check
    python3 -I projects/logger/logger.py --port kkl:/dev/ttyUSB0 --lids A2,A4   # log to CSV until Ctrl-C
    python3 -I projects/logger/logger.py --mock --probe                         # dry run, no adapter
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
MIN_GAP_S = 0.055      # P3 through an ELM: minimum gap between ECU reply and next request (ISO default)
P3_ECU_S = 0.005       # P3 on the raw cable to the engine ECU: it accepts a request with no gap after its answer
                       # (measured 2026-12-06, projects/dumper_flasher/ddli_dump.py runs at 2 ms)
P3_NODE_S = 0.010      # first try for the UCH / ABS; on a failure a node falls back to the ISO timing below
P3_ISO_S = 0.060       # ISO 14230 P3min 55 ms
IDLE_NODE_S = 0.060    # bus idle before a fast init when switching nodes (ISO: P3min after StopCommunication)
IDLE_ISO_S = 0.300     # ISO W5, the safe value (and the fallback)
NODE_PERIOD_S = 1.0    # with ECU LIDs in the poll: read each other node once per this many seconds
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


# ---------------------------------------------------------------- fault words (re/e2/FIRMWARE.md §14.5)
# The tester-visible fault table: 37 ids, each one bit in one of four status words. Every word comes in three
# copies: live (FD9C/9E/A0/A2), stored = confirmed, Mode 03 (FDE4/E8/EC/F0) and the MIL page (FDE6/EA/EE/F2,
# re/e2/ERRATA.md). LID AF carries words 0-2 and the low byte of word 3; LID AD bytes 5-7 carry the high byte of
# word 3 (ids 30-36). The ids and codes are E2's; --ver e3 decodes the same bits without checking E3's table.
# id: (word, bit, code, meaning); code None = the ECU reports no P-code for this id
FAULT_IDS = {
    0: (0, 13, "P0105", "MAP sensor"), 1: (0, 12, "P0120", "throttle position"),
    2: (0, 11, "P0115", "coolant temperature"), 3: (0, 10, "P0110", "intake air temperature"),
    4: (0, 9, "P0325", "knock sensor"), 5: (0, 7, "P0500", "vehicle speed"),
    6: (0, 6, "P0335", "crank sensor"), 7: (0, 5, "P0335", "crank sensor (second condition)"),
    8: (0, 4, None, ""), 9: (0, 1, "P0600", "serial link (immobilizer)"),
    10: (1, 15, "P0130", "upstream O2 circuit"), 11: (1, 14, "P0136", "downstream O2 circuit"),
    12: (1, 13, None, ""),
    13: (1, 7, "P0201", "injector 1"), 14: (1, 6, "P0202", "injector 2"),
    15: (1, 5, "P0203", "injector 3"), 16: (1, 4, "P0204", "injector 4"),
    17: (1, 3, "P0351", "coil A primary"), 18: (1, 2, "P0352", "coil B primary"),
    19: (2, 14, "P0230", "fuel-pump relay"), 20: (2, 13, None, ""), 21: (2, 7, None, ""), 22: (2, 6, None, ""),
    23: (2, 5, "P0443", "canister-purge valve"), 24: (2, 4, "P0135", "upstream O2 heater"),
    25: (2, 3, None, ""), 26: (2, 2, "P0141", "downstream O2 heater"), 27: (2, 1, None, ""), 28: (2, 0, None, ""),
    29: (3, 7, "P0505", "idle air control"),
    30: (3, 15, "P0130", "upstream O2 rationality"), 31: (3, 14, None, ""),
    32: (3, 13, "P0420", "catalyst efficiency"), 33: (3, 12, None, ""),
    34: (3, 10, "P030x", "misfire"), 35: (3, 9, "P030x", "misfire"), 36: (3, 8, None, "misfire companion"),
}
FAULT_BITS = {(w, b): i for i, (w, b, _, _) in FAULT_IDS.items()}
FAULT_KINDS = ("live", "stored", "mil")
_SHARED = {c for c in (v[2] for v in FAULT_IDS.values()) if c and sum(v[2] == c for v in FAULT_IDS.values()) > 1}


def fault_label(fid):
    """P-code; 'P0335-7' where several ids share a code; 'id8' where the ECU reports no code."""
    code = FAULT_IDS[fid][2]
    return ("%s-%d" % (code, fid) if code in _SHARED else code) if code else "id%d" % fid


def _faults(words):
    """words: {word index: 16-bit value} -> 'P0136 id12 w2.b9' (sorted by id; unknown bits as w<word>.b<bit>)."""
    out = []
    for w, v in sorted(words.items()):
        for b in range(16):
            if v >> b & 1:
                fid = FAULT_BITS.get((w, b))
                out.append((fid if fid is not None else 100 + 16 * w + b,
                            fault_label(fid) if fid is not None else "w%d.b%d" % (w, b)))
    return " ".join(lbl for _, lbl in sorted(out))


def _af_faults(kind):      # LID AF: per word {hi live, hi stored, hi MIL, lo live, lo stored, lo MIL}; word 3 low byte only
    k = FAULT_KINDS.index(kind)
    return lambda *b: _faults({0: b[k] << 8 | b[3 + k], 1: b[6 + k] << 8 | b[9 + k],
                               2: b[12 + k] << 8 | b[15 + k], 3: b[18 + k]})


def _ad_faults(x):         # LID AD bytes 5/6/7 = high byte of word 3 (live FDA3, stored FDF1, MIL FDF3)
    return _faults({3: x << 8})


RPM = _word


def _mbit(off):            # DDT bit numbering: BitOffset 0 = MSB
    return lambda x: (x >> (7 - off)) & 1


def _names(table):         # table: [(byte, offset, name)] -> fn(*bytes) listing the set bits
    return lambda *b: " ".join(n for i, o, n in table if b[i] >> (7 - o) & 1)

# ---------------------------------------------------------------- decode tables
# Each LID: (expected data length after "61 <LID>", [fields]).
# Field: (name, unit, (offsets...), fn(*bytes) -> value). Offsets are 0-based into the data after "61 <LID>".
# Byte layouts: re/e2/FIRMWARE.md §14.2. Comments give the car's (E2) RAM source; names re/e2/NAMES.md.
# E3 (S110140023A) has the same offsets and units with other RAM addresses; only LID 0xAA differs.
DECODE_E2 = {
    # Bit names of FD6C / FD6E / FD7A: the DDT2000 definition "SIRIUS32 - EMS3132 - Soft RE1" (LID A2 bytes 0-4),
    # checked against the car logs (re/e2/FIRMWARE.md §9.1). Immobilizer status bits FD6E.10/.11 are not decoded.
    0xA2: (18, [
        ("closed_thr", "flag", (0, 1), _bit(5)),          # FD6C.5 throttle closed ("pied levé")
        ("full_thr", "flag", (0, 1), _bit(6)),            # FD6C.6 full throttle
        ("key_on", "flag", (0, 1), _bit(7)),              # FD6C.7 ignition on (+APC); 1 with the engine off too
        ("ps_switch", "flag", (0, 1), _bit(3)),           # FD6C.3 power-steering pressure switch level (P2.8)
        ("reverse_sw", "flag", (0, 1), _bit(1)),          # FD6C.1 reverse-gear switch (P2.5; unwired on the car, and read only if cal 0x33A.7 = 1)
        ("ac_on", "flag", (0, 1), _bit(15)),              # FD6C.15 A/C compressor request accepted, car-confirmed
        ("closed_loop", "flag", (2,), _bbit(7)),          # FD6E.7 lambda (richness) regulation active
        ("idle_reg", "flag", (2,), _bbit(6)),             # FD6E.6 idle-speed regulation active
        ("rear_trim", "flag", (2, 3), _bit(5)),           # FD6E.5 double lambda loop (downstream O2 trim) active
        ("run_latch", "flag", (2, 3), _bit(15)),          # FD6E.15 tooth signal present / run latch (engine_run_gate)
        ("connected", "ids", (4,), _names([             # FD7A: inputs seen connected (car: vss ac ps)
            (0, 0, "vss"), (0, 1, "heated-windscreen"), (0, 2, "auto-gearbox"), (0, 3, "ac"), (0, 4, "ps"),
            (0, 5, "brake"), (0, 6, "reverse-used"), (0, 7, "lpg")])),
        ("rpm", "rpm", (7, 8), RPM),                      # E445:E444
        ("map", "kPa", (9,), _map_kpa),                   # E26F sens_map_raw
        ("tps_v", "V", (10,), _tps_v),                    # E270 sens_tps_raw4
        ("tps", "%", (10,), _tps),                        # opening above the learned closed position
        ("o2_up", "V", (11,), _o2),                       # E15E lam_o2_up
        ("o2_down", "V", (12,), _o2),                     # E15D
        ("ect", "C", (13,), _temp),                       # E226
        ("iat", "C", (14,), _temp),                       # E227
        ("batt", "V", (15,), _batt),                      # E280 batt_volt_norm
        ("knock_avg_hi", "raw", (16,), _raw),             # E3AF knk_signal_avg high byte
        ("extmod_duty2", "raw", (17,), _raw),             # E0EC
    ]),
    0xA3: (14, [
        ("rpm", "rpm", (9, 10), RPM),
        ("speed", "km/h", (11,), _raw),                   # E281
        ("ac_torque", "raw", (12,), _raw),                # E078 compressor torque estimate
        ("pin18_v", "V", (13,), lambda x: round(0.180 + 0.02628 * x, 3)),   # E2CE = E2CC/2
    ]),
    0xA4: (16, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),        # E3D9 lam_factor_mean high byte
        ("inj_ms", "ms", (13, 14), _injms),               # E533:E532
        ("adv", "degBTDC", (15,), _adv),                  # E0FB ign_adv_cyl[0], after knock retard
    ]),
    0xA5: (13, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
    ]),
    0xA6: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
        ("adv_transient", "raw_s8", (13,), _s8),          # E0C5 ign_transient_offset_out, signed
        ("purge_flow_hi", "raw", (14,), _raw),            # E31D lam_purge_flow high byte
        ("o2_up", "V", (15,), _o2),
        ("o2_down", "V", (16,), _o2),
    ]),
    0xA7: (17, [
        ("rpm", "rpm", (10, 11), RPM),
        ("lam_factor", "ratio", (12,), _ratio128),
        ("idle_step_hi", "raw", (13,), _raw),             # E38D idle_step_cmd high byte
        ("idle_target", "rpm", (14, 15), RPM),            # E3AD:E3AC idle_target_rpm
        ("thermal_warn", "level", (16,), _raw),           # E22D gauge_warn_level, 0..3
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
        ("tps_closed_learn", "raw", (10,), _raw),         # E6C1 sens_tps_closed_learn
        ("baro", "kPa", (11,), lambda x: _map_kpa(255 - x)),   # E7F8 load_baro_inv = 255 - baro
        ("knock_avg_hi", "raw", (12,), _raw),             # E3AF
        ("knock_adapt_max", "raw", (13,), _raw),          # E12B knk_retard_adapt_max
        ("crank_adapt_a", "raw", (14, 15), _word),        # E7C5:E7C4 .. E7CD:E7CC tone-wheel adaptation
        ("crank_adapt_b", "raw", (16, 17), _word),
        ("crank_adapt_c", "raw", (18, 19), _word),
        ("crank_adapt_d", "raw", (20, 21), _word),
        ("crank_adapt_e", "raw", (22, 23), _word),
    ]),
    0xAA: (12, [
        ("rpm", "rpm", (0, 1), RPM),
        ("lam_factor", "ratio", (2,), _ratio128),         # E3D9
        ("lam_adapt_add", "counts", (3,), lambda x: x - 128),   # E7E0
        ("lam_adapt_mul", "%", (4,), _pct128),            # E7E1
        ("inj_ms", "ms", (5, 6), _injms),
        ("adv", "degBTDC", (7,), _adv),
        ("adv_transient", "raw_s8", (8,), _s8),           # E0C5
        ("purge_flow_hi", "raw", (9,), _raw),             # E31D
        ("fuel_rate_filt", "raw", (10, 11), _word),       # E36F:E36E inst_fuel_rate_filt
    ]),
    0xAB: (10, [
        ("rpm", "rpm", (0, 1), RPM),
        ("idle_target", "rpm", (2, 3), RPM),
        ("idle_air_int_hi", "raw", (4,), _raw),           # E391 idle_air_integrator high byte
        ("idle_adapt_hi", "raw", (5,), _raw),             # E7CF
        ("idle_step_hi", "raw", (6,), _raw),              # E38D
        ("idle_up_adapt", "raw", (7,), _raw),             # E685 idle_batt_adapt
        ("step_cnt_a", "raw", (8,), _raw),                # E683
        ("step_cnt_b", "raw", (9,), _raw),                # E684
    ]),
    0xAD: (22, [
        ("mon_enable", "hex", (0,), _hex),                # FD74: .0 fuel sys .1 misfire .5 catalyst .7 O2
        ("mon_faults_live", "ids", (5,), _ad_faults),     # FDA3: fault ids 30-36 (FAULT_IDS)
        ("mon_faults_stored", "ids", (6,), _ad_faults),   # FDF1
        ("mon_faults_mil", "ids", (7,), _ad_faults),      # FDF3
        ("misfire_mon", "raw", (8, 9), _word),            # E4BD:E4BC
        ("misfire_cyl4_hi", "raw", (10,), _raw),          # E1DB
        ("cat_integr_hi", "raw", (15,), _raw),            # E479
        ("o2_heat_up_r_hi", "raw", (18,), _raw),          # E421
        ("o2_heat_dn_r_hi", "raw", (19,), _raw),          # E423
        ("km_mil_on", "km", (20, 21), _word),             # E70D:E70C obd_mil_distance
    ]),
    0xAF: (21, [                                          # fault status words, ids 0-29 (FAULT_IDS)
        ("faults_live", "ids", tuple(range(21)), _af_faults("live")),
        ("faults_stored", "ids", tuple(range(21)), _af_faults("stored")),
        ("faults_mil", "ids", tuple(range(21)), _af_faults("mil")),
        ("dtc_raw", "hex", tuple(range(21)), _hex),
    ]),
    # ---- session 0x80 only (access 0x08): run with --session 80
    0x94: (24, [
        ("vss_kmh_period", "km/h", (0, 1), _vss_kmh),     # F8B3:F8B2 VSS period
        ("freq_in_period", "4us", (2, 3), _word),         # F8AF:F8AE crank_freq_in_period
        ("cc7_high", "4us", (4, 5), _word),               # F899:F898 cc7_high_time (P2.7 input)
        ("rpm_t180", "rpm", (6, 7, 8, 9), _rpm_t180),     # F9D9..F9D6 180 deg period
        ("sync_status", "hex", (10, 11), _hex),           # FDCB:FDCA
        ("cam_edge_deg", "deg", (12, 13), _word),         # F9E3:F9E2 crank_phase_input_angle (P8.1)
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
        ("ect_proc_word", "raw", (8, 9), _word),          # E597:E596
    ]),
}

# E3: same offsets; LID 0xAA has a 13th byte, the knock-adaptation octane cell (E3 F78E: 0 = feature off,
# 0xFF = knock-sensor fault). The battery byte is the same batt_volt_norm cell (E3 E2AE).
DECODE_E3 = dict(DECODE_E2)
DECODE_E3[0xAA] = (13, DECODE_E2[0xAA][1] + [("knock_oct_hi", "raw", (12,), _raw)])
# E2 only: LID 0x93 (session 0x80) = FDB7 FDB6, the debounced P2 inputs (io_debounce_p2_inputs 0x117F58: FDB6
# follows P2 XOR 0x180 on the bits of mask 0x3A8, so bits 7 and 8 read inverted). Bit = FDB6 as the code uses it.
DECODE_E2[0x93] = (24, [
    ("fdb6_p2_3", "flag", (1,), _bbit(3)), ("fdb6_p2_5", "flag", (1,), _bbit(5)),   # P2.5: reverse / two-step input
    ("fdb6_p2_7", "flag", (1,), _bbit(7)), ("fdb6_p2_8", "flag", (0,), _bbit(0)),   # P2.8: power-steering switch
    ("fdb6_p2_9", "flag", (0,), _bbit(1)),
])

DECODE_BY_VER = {"e2": DECODE_E2, "e3": DECODE_E3}
DECODE = DECODE_E2     # replaced in main() by --ver

# ---------------------------------------------------------------- UCH (body computer) tables
# The car's UCH: Siemens, Renault 8200296328, address 0x26, KWP2000 fast init only (car run 2026-12-08). Layouts from
# its DDT2000 definition "UCH transv 7_0" (projects/uch_probe/README.md); bit offsets count from the MSB (DDT).
# Keys are (0x26 << 8) | LID, so "--lids A2,26DC" polls both nodes. Immobilizer-related identifiers are never read
# (UCH_NEVER) and immobilizer-related fields of the blocks that are read are left out.
UCH_ADDR = 0x26
UCH_LIDS = {0x80, 0x81, 0x94, 0xD0, 0xD1, 0xDC, 0xDD, 0xDE}
UCH_NEVER = {0xA2, 0xD8, 0xDB}            # APV code, APV info, immobilizer states


UCH_FAULTS_LIVE = [
    (0, 0, "eeprom"), (0, 1, "indicator-lamp"), (0, 3, "airbag-link"), (0, 4, "rear-wiper-park"),
    (0, 5, "front-wiper-park"), (0, 6, "lock-button-at-key-on"), (0, 7, "unlock-button-at-key-on"),
    (2, 0, "defrost-out-open-or-gnd"), (2, 1, "defrost-out-short-12V"), (2, 4, "diesel-valve-ack"),
    (3, 6, "alarm-out-open-or-gnd"), (3, 7, "alarm-out-short-12V")]
UCH_FAULTS_STORED = [
    (6, 0, "eeprom"), (6, 1, "indicator-lamp"), (6, 3, "airbag-link"), (6, 4, "rear-wiper-park"),
    (6, 5, "front-wiper-park"), (8, 0, "defrost-out-open-or-gnd"), (8, 1, "defrost-out-short-12V"),
    (8, 4, "diesel-valve-ack"), (9, 6, "alarm-out-open-or-gnd"), (9, 7, "alarm-out-short-12V")]
UCH_CONFIG = [
    (0, 0, "hazard-after-crash"), (0, 4, "defrost-impulse-input"), (0, 5, "diesel-F8Q"),
    (0, 6, "perimeter-protection"), (0, 7, "overspeed-alarm"), (1, 0, "light-fade"), (1, 1, "factory-mode"),
    (1, 3, "crash-unlock-by-customer"), (1, 4, "lock-while-driving"), (1, 6, "auto-relock"),
    (2, 1, "trailer-indicator-buzzer"), (2, 2, "defrost-only-engine-running"), (2, 3, "rear-wiper"),
    (2, 4, "fog-light-X06"), (2, 5, "lock-button-one-position"), (2, 6, "single-door-opening"),
    (3, 0, "belt-buzzer"), (3, 1, "RF-remote"), (3, 3, "aftermarket-alarm"), (3, 4, "RF-remote-two-buttons"),
    (3, 5, "interior-lighting"), (3, 7, "airbag-link")]


def _uch(lid):
    return UCH_ADDR << 8 | lid


DECODE_UCH = {
    _uch(0xDC): (6, [                                     # inputs and vehicle states
        ("uch_defrost_req", "flag", (0,), _mbit(1)), ("uch_rear_washer", "flag", (0,), _mbit(2)),
        ("uch_lock_btn_unlock", "flag", (0,), _mbit(5)), ("uch_lock_btn_lock", "flag", (0,), _mbit(6)),
        ("uch_ignition", "flag", (0,), _mbit(7)), ("uch_rear_wiper", "flag", (1,), _mbit(5)),
        ("uch_rear_wiper_park", "flag", (1,), _mbit(7)), ("uch_front_washer", "flag", (2,), _mbit(0)),
        ("uch_rear_doors_open", "flag", (2,), _mbit(1)), ("uch_front_wiper_park", "flag", (2,), _mbit(2)),
        ("uch_front_doors_open", "flag", (2,), _mbit(3)), ("uch_ind_left_sw", "flag", (2,), _mbit(4)),
        ("uch_ind_right_sw", "flag", (2,), _mbit(5)), ("uch_hazard_sw", "flag", (2,), _mbit(6)),
        ("uch_side_lights", "flag", (2,), _mbit(7)), ("uch_airbag_crash", "flag", (3,), _mbit(0)),
        ("uch_front_wiper_int", "flag", (3,), _mbit(7)), ("uch_belt_unbuckled", "flag", (4,), _mbit(0)),
        ("uch_rear_fog_sw", "flag", (4,), _mbit(1)), ("uch_headlights", "flag", (4,), _mbit(4)),
        ("uch_speed_pulse", "flag", (4,), _mbit(5)), ("uch_engine_running", "flag", (5,), _mbit(6)),
    ]),
    _uch(0xDD): (6, [                                     # output states
        ("uch_courtesy_timed", "flag", (0,), _mbit(0)), ("uch_ind_fast", "flag", (0,), _mbit(1)),
        ("uch_ind_nominal", "flag", (0,), _mbit(2)), ("uch_ind_left", "flag", (0,), _mbit(3)),
        ("uch_ind_right", "flag", (0,), _mbit(4)), ("uch_unlock_pass_rear", "flag", (0,), _mbit(5)),
        ("uch_unlock_driver", "flag", (0,), _mbit(6)), ("uch_lock_doors", "flag", (0,), _mbit(7)),
        ("uch_courtesy_supply", "flag", (1,), _mbit(0)), ("uch_rear_fog", "flag", (1,), _mbit(2)),
        ("uch_front_wiper", "flag", (1,), _mbit(7)), ("uch_defrost_relay", "flag", (2,), _mbit(0)),
        ("uch_alarm_relay", "flag", (2,), _mbit(3)), ("uch_rear_wiper_out", "flag", (2,), _mbit(6)),
        ("uch_buzzer", "flag", (5,), _mbit(7)),
    ]),
    _uch(0xDE): (20, [                                    # coded values
        ("uch_speed", "km/h", (1, 2), _word),
        ("uch_ind_lamp_current", "A", (5,), lambda x: round(x / 76, 2)),
        ("uch_batt", "V", (12,), lambda x: round(x * 20 / 255, 2)),
    ]),
    _uch(0x94): (17, [                                    # faults (transponder / engine-link items left out)
        ("uch_faults_live", "ids", tuple(range(17)), _names(UCH_FAULTS_LIVE)),
        ("uch_faults_stored", "ids", tuple(range(17)), _names(UCH_FAULTS_STORED)),
        ("uch_reset_count", "count", (15,), _raw),
        ("uch_crash_count", "count", (16,), _raw),
    ]),
    _uch(0xD0): (4, [                                     # factory configuration, general (option bits)
        ("uch_config", "ids", (0, 1, 2, 3), _names(UCH_CONFIG)),
    ]),
    _uch(0xD1): (56, [                                    # factory configuration, timers (selection)
        ("uch_defrost_time", "min", (46,), lambda x: round(x * 0.84, 1)),
        ("uch_defrost_inhibit", "ms", (47,), lambda x: x * 25),
        ("uch_courtesy_time", "s", (5,), lambda x: round(x * 0.8, 1)),
        ("uch_ind_period", "ms", (54,), lambda x: x * 100),
        ("uch_relock_timer", "s", (42,), _raw),
        ("uch_lock_speed", "km/h", (38,), _raw),
    ]),
}

# ---------------------------------------------------------------- ABS tables
# The car's ABS: Bosch ABS 8, Renault 7701059138, soft 6FAA, address 0x01, KWP2000 fast init; refuses 10 C0 and
# answers every read in its default session (car run 2026-12-09). Layouts from DDT2000 ABS8_X90_V1.6
# (projects/abs_probe/README.md). Never read: 21 81 (VIN).
ABS_ADDR = 0x01
ABS_LIDS = {0x80, 0xB0, 0xC0, 0xC2, 0xD1, 0x02, 0xE0}
ABS_NEVER = {0x81}


def _abs(lid):
    return ABS_ADDR << 8 | lid


def _abs_dev(*b):
    """Largest gap (km/h) of one wheel from the median of the other three: a sensor or tone-ring dropout."""
    w = [(b[i] << 8 | b[i + 1]) / 100 for i in (0, 2, 4, 6)]
    gaps = []
    for i in range(4):
        o = sorted(w[:i] + w[i + 1:])
        gaps.append(abs(w[i] - o[1]))
    return round(max(gaps), 2)


DECODE_ABS = {
    _abs(0xC0): (10, [                                    # wheel speeds, 0.01 km/h, big-endian
        ("abs_fl", "km/h", (0, 1), lambda h, l: (h << 8 | l) / 100),
        ("abs_fr", "km/h", (2, 3), lambda h, l: (h << 8 | l) / 100),
        ("abs_rl", "km/h", (4, 5), lambda h, l: (h << 8 | l) / 100),
        ("abs_rr", "km/h", (6, 7), lambda h, l: (h << 8 | l) / 100),
        ("abs_vehicle", "km/h", (8, 9), lambda h, l: (h << 8 | l) / 100),
        ("abs_dev", "km/h", tuple(range(8)), _abs_dev),
    ]),
    _abs(0xC2): (2, [                                     # status
        ("abs_batt", "V", (0,), lambda x: round(x * 0.08, 2)),
        ("abs_brake", "flag", (1,), _mbit(0)), ("abs_ok", "flag", (1,), _mbit(1)),
        ("abs_ref_ok", "flag", (1,), _mbit(2)),
    ]),
}

# Other nodes on the K-line: address -> name, readable LIDs, never-read LIDs, session (None = none: default session)
NODES = {UCH_ADDR: ("UCH", UCH_LIDS, UCH_NEVER, "C0"), ABS_ADDR: ("ABS", ABS_LIDS, ABS_NEVER, None)}

for _k, _v in list(DECODE_UCH.items()) + list(DECODE_ABS.items()):
    DECODE_E2[_k] = DECODE_E3[_k] = _v


# ---------------------------------------------------------------- custom block E1 (DDLI, raw cable only)
# One 24-byte block with the A2 + A4 values the dashboard uses, read with a single `21 E1` instead of `21 A2` +
# `21 A4`. Defined after every ECU connect: `2C E1 04` clears the list, then three `2C E1` requests of exactly four
# items `03 <pos> 02 <addr24>` (the ECU stops adding when a request carries another count; E2 kwp_svc_ddli 0x122FA8,
# re/e2/questions/q_kwp_app.md §5). Each item is one aligned RAM word, low byte first. All inside the ECU's DDLI RAM
# windows (E000-E5CF, FD10-FDF7); no immobilizer or EEPROM cells. Sequence proven on the car by
# projects/dumper_flasher/ddli_dump.py (flash and RAM words, 2026-12-06).
DDLI_ADDRS = [0xFD6C, 0xFD6E, 0xE444, 0xE26E, 0xE270, 0xE15E, 0xE226, 0xE280, 0xE532, 0xE3D8, 0xE0FA, 0xE15C]
DDLI_RAM_WINDOWS = [(0xE000, 0xE5CF), (0xFD10, 0xFDF7)]
DDLI_E1 = (24, [                                          # byte i = DDLI_ADDRS[i // 2] + i % 2
    ("closed_thr", "flag", (0, 1), _bit(5)), ("full_thr", "flag", (0, 1), _bit(6)),     # FD6C
    ("key_on", "flag", (0, 1), _bit(7)), ("ps_switch", "flag", (0, 1), _bit(3)),
    ("ac_on", "flag", (0, 1), _bit(15)),
    ("closed_loop", "flag", (2,), _bbit(7)), ("idle_reg", "flag", (2,), _bbit(6)),      # FD6E
    ("rear_trim", "flag", (2, 3), _bit(5)), ("run_latch", "flag", (2, 3), _bit(15)),
    ("rpm", "rpm", (5, 4), RPM),                          # E445:E444
    ("map", "kPa", (7,), _map_kpa),                       # E26F
    ("tps_v", "V", (8,), _tps_v), ("tps", "%", (8,), _tps),                                # E270
    ("o2_up", "V", (10,), _o2),                           # E15E
    ("ect", "C", (12,), _temp), ("iat", "C", (13,), _temp),                                # E226, E227
    ("batt", "V", (14,), _batt),                          # E280
    ("speed", "km/h", (15,), _raw),                       # E281 (as LID A3)
    ("inj_ms", "ms", (17, 16), _injms),                   # E533:E532
    ("lam_factor", "ratio", (19,), _ratio128),            # E3D9
    ("adv", "degBTDC", (21,), _adv),                      # E0FB
    ("o2_down", "V", (23,), _o2),                         # E15D
])
DDLI_KEY = 0xE1
DECODE_E2[DDLI_KEY] = DECODE_E3[DDLI_KEY] = DDLI_E1

# Launch block: the same `21 E1` stream with the two-step cells instead of the warm-up ones (E2 only). Polled as key
# "EB" (not an ECU LID: the ECU still sees identifier E1). Cells: projects/two_step/README.md §2 (FD6C.1 trigger,
# FD50.0 second limit active, E282 N/V ratio, 0xFF = no speed = "stopped", FD7A.1 latched "used"), fuel.md §4
# (FD20.0 overrun cut, FD20.7 rev-limit cut).
DDLI_LAUNCH_KEY = 0xEB
DDLI_LAUNCH_ADDRS = [0xFD6C, 0xFD50, 0xE444, 0xE280, 0xE282, 0xE26E, 0xE270, 0xE0FA, 0xE532, 0xFD20, 0xFD7A, 0xE3D8]
DDLI_LAUNCH = (24, [                                      # byte i = DDLI_LAUNCH_ADDRS[i // 2] + i % 2
    ("closed_thr", "flag", (0, 1), _bit(5)), ("full_thr", "flag", (0, 1), _bit(6)),     # FD6C
    ("twostep_trig", "flag", (0, 1), _bit(1)),            # FD6C.1 = trigger (WOT build: FD6C.6)
    ("twostep_active", "flag", (2, 3), _bit(0)),          # FD50.0 = second rev limit selected
    ("vss_present", "flag", (2, 3), _bit(7)),             # FD50.7 = speed pulses present
    ("rpm", "rpm", (5, 4), RPM),                          # E445:E444
    ("batt", "V", (6,), _batt),                           # E280
    ("speed", "km/h", (7,), _raw),                        # E281
    ("nv_ratio", "raw", (8,), _raw),                      # E282: rpm/speed ratio, 255 = no speed ("stopped")
    ("map", "kPa", (11,), _map_kpa),                      # E26F
    ("tps_v", "V", (12,), _tps_v), ("tps", "%", (12,), _tps),                              # E270
    ("adv", "degBTDC", (15,), _adv),                      # E0FB
    ("inj_ms", "ms", (17, 16), _injms),                   # E533:E532
    ("overrun_cut", "flag", (18, 19), _bit(0)),           # FD20.0
    ("limiter_cut", "flag", (18, 19), _bit(7)),           # FD20.7 = rev-limit fuel cut
    ("twostep_used", "flag", (20, 21), _bit(1)),          # FD7A.1 (latched)
    ("lam_factor", "ratio", (23,), _ratio128),            # E3D9
])
DECODE_E2[DDLI_LAUNCH_KEY] = DDLI_LAUNCH

# Lamp block: the dash-lamp requests FD70 and the SPI output image FDB4 (FIRMWARE §9.2, §18 item 18) with context. Key
# "EC" (E2 only), same `21 E1` stream.
DDLI_LAMPS_KEY = 0xEC
DDLI_LAMPS_ADDRS = [0xFD70, 0xFDB4, 0xFD72, 0xFD60, 0xFD6C, 0xFD6E, 0xE444, 0xE226, 0xFD36, 0xFD62, 0xE5B0, 0xE5B2]
_w16 = lambda lo, hi: "%04X" % (hi << 8 | lo)
DDLI_LAMPS = (24, [                                       # byte i = DDLI_LAMPS_ADDRS[i // 2] + i % 2
    ("fd70", "hex", (0, 1), _w16), ("mil_req", "flag", (0, 1), _bit(10)), ("ct_lamp_req", "flag", (0, 1), _bit(9)),
    ("fdb4", "hex", (2, 3), _w16), ("out_b9", "flag", (2, 3), _bit(9)), ("out_b8", "flag", (2, 3), _bit(8)),
    ("fd72", "hex", (4, 5), _w16), ("fd60", "hex", (6, 7), _w16),
    ("key_on", "flag", (8, 9), _bit(7)), ("fd6e", "hex", (10, 11), _w16),
    ("rpm", "rpm", (13, 12), RPM), ("ect", "C", (14,), _temp),
    ("fd36", "hex", (16, 17), _w16), ("act_test", "flag", (16, 17), _bit(9)),                # FD36.9 actuator test
    ("fd62", "hex", (18, 19), _w16),
    ("feat_magic", "hex", (20,), lambda x: "%02X" % x), ("twostep_off", "flag", (21,), _bbit(0)),  # E5B0 / E5B1
    ("gesture_cnt", "raw", (22,), _raw), ("gesture_tmr", "raw", (23,), _raw),                  # E5B2 / E5B3
    # E5B0-E5B4: projects/features/feature_patch.py (gesture switch state; random RAM without that patch)
])
DECODE_E2[DDLI_LAMPS_KEY] = DDLI_LAMPS

# Feature block: launch cells plus the state of the pedal-gesture patch (projects/features/feature_patch.py --modes 3/4;
# E5B0-E5B7 mean nothing without it). Key "ED" (E2 only), same `21 E1` stream. FD62.13 / .14: the coil A / B interrupt
# sets its bit when it skips a coil cycle and clears it when it runs one (0x114F28-0x114F48, 0x1154D4-0x1154F4).
DDLI_FEAT_KEY = 0xED
DDLI_FEAT_ADDRS = [0xFD6C, 0xFD50, 0xE444, 0xE280, 0xE282, 0xE26E, 0xFD62, 0xFD20, 0xE0FA, 0xE5B0, 0xE5B4, 0xE5B6]
DDLI_FEAT = (24, [                                        # byte i = DDLI_FEAT_ADDRS[i // 2] + i % 2
    ("full_thr", "flag", (0, 1), _bit(6)), ("twostep_trig", "flag", (0, 1), _bit(1)),     # FD6C
    ("twostep_active", "flag", (2, 3), _bit(0)), ("vss_present", "flag", (2, 3), _bit(7)),  # FD50
    ("rpm", "rpm", (5, 4), RPM),                          # E445:E444
    ("batt", "V", (6,), _batt), ("speed", "km/h", (7,), _raw),                            # E280 / E281
    ("nv_ratio", "raw", (8,), _raw),                      # E282, 255 = "stopped"
    ("tps_rel", "raw", (10,), _raw), ("map", "kPa", (11,), _map_kpa),                     # E26E / E26F
    ("skip_a", "flag", (12, 13), _bit(13)), ("skip_b", "flag", (12, 13), _bit(14)),       # FD62: last cycle skipped
    ("overrun_cut", "flag", (14, 15), _bit(0)), ("limiter_cut", "flag", (14, 15), _bit(7)),  # FD20
    ("adv", "degBTDC", (17,), _adv),                      # E0FB
    ("feat_magic", "hex", (18,), lambda x: "%02X" % x),   # E5B0: A5 = patch running
    ("feat_mode", "raw", (19,), _raw),                    # E5B1: 0 fuel cut, 1 spark cut, 2 off
    ("rpm_set_state", "raw", (21,), _raw),                # E5B5: 0 no, 1 selecting, 2 saved value shown
    ("launch_rpm", "rpm", (23, 22), RPM),                 # E5B7:E5B6 (--modes 4)
])
DECODE_E2[DDLI_FEAT_KEY] = DDLI_FEAT
DDLI_SETS = {DDLI_KEY: DDLI_ADDRS, DDLI_LAUNCH_KEY: DDLI_LAUNCH_ADDRS, DDLI_LAMPS_KEY: DDLI_LAMPS_ADDRS,
             DDLI_FEAT_KEY: DDLI_FEAT_ADDRS}
assert all(a % 2 == 0 and any(lo <= a and a + 1 <= hi for lo, hi in DDLI_RAM_WINDOWS)
           for addrs in DDLI_SETS.values() for a in addrs)


def ddli_item(pos, addr):
    return [0x03, pos, 0x02, addr >> 16 & 0xFF, addr >> 8 & 0xFF, addr & 0xFF]


def ddli_request_ok(p):
    """The only 0x2C requests the logger sends: clear E1, or four items of one fixed list (DDLI_SETS) at their
    positions."""
    p = list(p)
    if p == [0x2C, 0xE1, 0x04]:
        return True
    if len(p) != 2 + 4 * 6 or p[:2] != [0x2C, 0xE1]:
        return False
    items = [p[2 + 6 * j:8 + 6 * j] for j in range(4)]
    return any(all(1 <= it[1] <= len(addrs) and it == ddli_item(it[1], addrs[it[1] - 1]) for it in items)
               for addrs in DDLI_SETS.values())


def kname(key):
    """A2 for engine LIDs, 26DC / 01C0 for the other nodes."""
    return "%02X" % key if key <= 0xFF else "%04X" % key
SESSION80_LIDS = {0x93, 0x94, 0x95, 0x96}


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
    if len(data) != exp and not (lid > 0xFF and len(data) >= exp):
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
            col = name if count[name] == 1 else "%s_%s" % (name, kname(lid))
            keymap[(lid, name)] = col
            cols.append("%s[%s]" % (col, unit))
    return cols, keymap


# ---------------------------------------------------------------- mock adapter (dry run, no hardware)
# Raw bytes the mock ECU puts into named fields (warm idle-ish engine).
MOCK_RAW = {
    "map": [83], "tps": [10], "o2_up": [46], "o2_down": [70], "ect": [208], "iat": [112], "batt": [192],
    "speed": [50], "adv": [115], "lam_factor": [128], "lam_adapt_add": [126], "lam_adapt_mul": [131],
    "baro": [255 - 250], "idle_target": [0x03, 0x20], "inj_ms": [0x02, 0x9A], "pin18_v": [40],
    "knock_oct_hi": [0x00], "adv_transient": [0xFE], "thermal_warn": [0], "km_mil_on": [0, 0],
    "vss_kmh_period": [0x0D, 0x48], "rpm_t180": [0, 0, 0x22, 0x6A], "sync_status": [0x10, 0x00],
}


# Mock flag and fault bytes: engine running, closed loop, run latch set; fault id 11 (P0136) live + stored,
# id 32 (P0420) on the MIL page.
MOCK_BYTES = {
    0xA2: {0: 0x80, 1: 0x00, 2: 0x80, 3: 0x80, 4: 0x98},
    0xAF: {i: 0x40 if i in (6, 7) else 0 for i in range(21)},
    0xAD: {5: 0x00, 6: 0x00, 7: 0x20},
}


class MockSerial:
    """Fake ELM327 + ECU answering with plausible E2 (or E3) frames, for testing the script without a car."""

    def __init__(self, ver="e2"):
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
        data = mock_ecu_data(self.ver, req, self.t0)
        frame = [0x80 | len(data), TESTER_ADDR, ECU_ADDR] + data
        frame.append(sum(frame) & 0xFF)
        pre = "BUS INIT: ...OK\r" if req[0] == 0x10 else ""
        return pre + "".join("%02X" % x for x in frame)

    def close(self):
        pass


VER_SIM = ["e2"]           # decode table the simulated ECU answers with (set by main)
_T0 = time.monotonic()


# RAM sources of LIDs A2 / A3 / A4 (E2, re/e2/FIRMWARE.md §14.2): the mock ECU's RAM for the E1 block is what its
# own A2 / A3 / A4 answers put there, so E1 must decode to the same values as A2 + A4.
LID_SRC_E2 = {
    0xA4: [0xFD71, 0xFD72, 0xFD73, 0xFD6E, 0xFD6F, 0xFD7C, 0xFD7D, 0xFD7E, 0xFD92, 0xFDDC, 0xE445, 0xE444, 0xE3D9,
           0xE533, 0xE532, 0xE0FB],
    0xA3: [0xFD6C, 0xFD6D, 0xFD6E, 0xFD6F, 0xFD7A, 0xFD90, 0xFDDA, 0xFD93, 0xFDDD, 0xE445, 0xE444, 0xE281, 0xE078,
           0xE2CE],
    0xA2: [0xFD6C, 0xFD6D, 0xFD6E, 0xFD6F, 0xFD7A, 0xFD91, 0xFDDB, 0xE445, 0xE444, 0xE26F, 0xE270, 0xE15E, 0xE15D,
           0xE226, 0xE227, 0xE280, 0xE3AF, 0xE0EC],
}
MOCK_E1 = []               # the mock ECU's E1 list: RAM word addresses


def _mock_ram(ver, t0):
    ram = {}
    for lid in (0xA4, 0xA3, 0xA2):                         # A2 last: its flag bytes win
        for a, v in zip(LID_SRC_E2[lid], mock_ecu_data(ver, [0x21, lid], t0)[2:]):
            ram[a] = v
    ram[0xE282] = 0xFF if not ram.get(0xE281) else 40      # launch block: N/V ratio, 0xFF = no speed
    ram[0xE5B0], ram[0xE5B1] = 0xA5, 1                     # feature block: spark mode, launch rpm 4000
    ram[0xE5B6], ram[0xE5B7] = 4000 & 0xFF, 4000 >> 8
    return ram


def mock_ecu_data(ver, req, t0=_T0):
    """The mock ECU's answer (service bytes) to one request: plausible E2 (or E3) frames, rpm sweeping 850-3350."""
    req = list(req)
    sid = req[0]
    k = time.monotonic() - t0
    rpm = int(850 + 2500 * (k % 4) / 4)
    table = DECODE_BY_VER[ver]
    if sid == 0x10:
        data = [0x50, req[1]]
    elif sid == 0x21 and req[1] == 0x81:
        data = [0x61, 0x81] + list(IDENT[ver]["vin"]) + [0xCB, 0x1C]
    elif sid == 0x21 and req[1] == 0x80:
        data = [0x61, 0x80] + list(IDENT[ver]["lid80"] or IDENT["e3"]["lid80"])
    elif sid == 0x2C and req == [0x2C, 0xE1, 0x04]:
        MOCK_E1.clear()
        data = [0x6C, 0xE1]
    elif sid == 0x2C and len(req) >= 8 and req[1] == 0xE1:
        items = [req[i:i + 6] for i in range(2, len(req), 6)]
        ok = len(items) == 4 and len(MOCK_E1) + 4 <= 12 and all(
            len(it) == 6 and it[0] == 0x03 and it[2] == 0x02 and it[3] == 0 and
            any(lo <= (it[4] << 8 | it[5]) and (it[4] << 8 | it[5]) + 1 <= hi for lo, hi in DDLI_RAM_WINDOWS)
            for it in items)
        if ok:                                             # the ECU adds items only from 4-item requests
            MOCK_E1.extend(it[4] << 8 | it[5] for it in items)
        data = [0x6C, 0xE1] if ok else [0x7F, 0x2C, 0x12]
    elif sid == 0x21 and req[1] == 0xE1:
        if req[2:] == [0x05]:
            data = [0x61, 0xE1]
        else:
            ram = _mock_ram(ver, t0)
            data = [0x61, 0xE1] + [ram.get(a + i, 0) for a in MOCK_E1 for i in (0, 1)]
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
        for o, v in MOCK_BYTES.get(req[1], {}).items():
            body[o] = v
        data = [0x61, req[1]] + body
    elif sid == 0x21:
        data = [0x7F, 0x21, 0x12]
    elif sid in (0x3E, 0x82):
        data = [sid + 0x40]
    elif sid == 0x30 and len(req) == 4 and req[1] in (0x94, 0x9E) and req[2] in (0x00, 0x11):
        data = [0x70, req[1], 0x01 if req[2] == 0 else 0x11]   # lamp actuator test (car: 70 94 01)
    else:
        data = [0x7F, sid, 0x11]
    return data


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

    P3_S = 0.06            # gap before each request (ISO P3min 55 ms); the logger sets its own per link
    IDLE_S = 0.3           # bus idle before a fast init (ISO W5)

    def __init__(self, path, session=SESSION, addr=ECU_ADDR, fast=False, ser=None):
        """addr/fast: another node on the same line (UCH 0x26, ABS 0x01: fast init); ser: share an open port.
        session None: no StartDiagnosticSession (the ABS refuses it and reads in its default session).
        path "sim": the simulated K-line of kline_sim.py (engine ECU, UCH, ABS), no hardware."""
        if ser is None and path == "sim":
            ser = _sim_line()
        if ser is None:
            import serial
            ser = serial.Serial(path, 10400, timeout=0.02)
            ser.dtr = ser.rts = False
            try:
                ser.set_low_latency_mode(True)            # FTDI latency timer 16 -> 1 ms (no root needed on Linux)
            except Exception:
                pass
        self.ser = ser
        self.addr, self.fast = addr, fast
        self.session = None if session is None else int(session, 16)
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

    def _fast_init(self):
        """ISO 14230 fast init (25 ms low, 25 ms high, StartCommunication); the UCH and the ABS accept only this."""
        self._quiet(self.IDLE_S, self.IDLE_S + 0.3)
        t = time.monotonic()
        self.ser.break_condition = True
        while time.monotonic() < t + 0.025:
            pass
        self.ser.break_condition = False
        while time.monotonic() < t + 0.050:
            pass
        f = bytes([0x81, self.addr, TESTER_ADDR, 0x81])
        f += bytes([sum(f) & 0xFF])
        self.ser.reset_input_buffer()
        self.ser.write(f)
        self._read(len(f), 0.05)                           # our echo
        fr = self._frame(0.3)
        if not fr or fr[0] != self.addr or fr[1][:1] != b"\xC1":
            raise LinkError("no fast-init response from 0x%02X (got %s)" % (self.addr, fr))
        self.t_last = time.monotonic()

    def connect(self):
        """5-baud init to 0x7A (twice, the second after the ECU's 5.12 s session time-out), then the session.
        A fast-init node (the UCH) gets one fast init instead."""
        if self.fast:
            self._fast_init()
            if self.session is None:
                return
            r = self.send_kwp([0x10, self.session], timeout=1.0)
            if not r or r[0] != 0x50:
                raise LinkError("unexpected session response %s" % " ".join("%02X" % x for x in r))
            return
        for attempt in range(2):
            if attempt:
                time.sleep(5.5)
            if not self._quiet(0.3, 0.6):                  # left-over periodic 21 E1 stream from an earlier run
                self.stop_periodic()
            self._five_baud(self.addr)
            sync = self._read(3, 0.6)                      # 55 KB1 KB2
            if len(sync) == 3 and sync[0] == 0x55:
                time.sleep(0.03)                           # W4
                self.ser.write(bytes([sync[2] ^ 0xFF]))
                self._read(1, 0.1)                         # our echo
                if self._read(1, 0.1) == bytes([self.addr ^ 0xFF]):
                    break
        else:
            raise LinkError("no 5-baud init response from 0x%02X (got %s)" % (self.addr, sync.hex(" ")))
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
        if sid not in ALLOWED_SIDS and not (sid == 0x2C and self.addr == ECU_ADDR and ddli_request_ok(payload)):
            raise ValueError("SID 0x%02X refused: logger is read-only" % sid)
        p3 = self.P3_S if p3 is None else p3
        n = len(payload)
        f = bytes([0x80 | n, self.addr, TESTER_ADDR]) if n < 64 else bytes([0x80, self.addr, TESTER_ADDR, n])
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
                if src != self.addr or not data:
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


class Links:
    """The engine ECU link plus, for keys > 0xFF, the other nodes on the same KKL cable (UCH 26xx, ABS 01xx).

    All nodes sit on the one K-line; every request carries its target address. Car run 2026-12-09: the engine ECU
    keeps its session while the UCH is addressed, but the UCH drops its session as soon as a request to the ECU (or
    its 5-baud init) goes on the line and then ignores `21` until a new fast init. So every switch to a fast-init node
    starts with a fast init; its default session answers `21`. The ABS is treated the same way (not yet measured).

    cycle() reads one row: every engine LID, and each other node's LIDs together (one fast init per visit) once per
    node_period while engine LIDs are polled, so the slow body data does not hold up the engine rate.
    Timing: the ECU at P3_ECU_S; the other nodes first at P3_NODE_S / IDLE_NODE_S and, after a failure, at the ISO
    values for the rest of the run."""

    def __init__(self, ecu, keys, node_period=NODE_PERIOD_S, note=None):
        self.ecu = ecu
        self.need_ecu = any(k <= 0xFF for k in keys)
        blocks = [k for k in keys if k in DDLI_SETS]
        if len(blocks) > 1:
            raise ValueError("poll one custom block at a time (E1, EB or EC)")
        self.ddli_key = blocks[0] if blocks else None
        self.ddli = self.ddli_key is not None
        self.streaming = False                             # the ECU is repeating E1 now
        if self.ddli and not isinstance(ecu, KLineKwp):
            raise LinkError("custom block E1/EB needs the raw KKL cable: --port kkl:/dev/ttyUSB0 (or kkl:sim)")
        self.node_period = node_period
        self.note = note or (lambda t: print(t, file=sys.stderr))
        self.last = None                                   # link of the previous request
        self.visited = {}                                  # node address -> time of the last visit
        self.nodes = {}
        for addr in sorted({k >> 8 for k in keys if k > 0xFF}):
            if addr not in NODES:
                raise ValueError("no node at address 0x%02X" % addr)
            if not isinstance(ecu, KLineKwp):
                raise LinkError("the %s needs the raw KKL cable (fast init): --port kkl:/dev/ttyUSB0" % NODES[addr][0])
            link = KLineKwp(None, NODES[addr][3], addr=addr, fast=True, ser=ecu.ser)
            link.P3_S, link.IDLE_S = P3_NODE_S, IDLE_NODE_S
            self.nodes[addr] = link

    @property
    def uch(self):
        return self.nodes.get(UCH_ADDR)

    def connect(self):
        for addr, link in self.nodes.items():
            fast = link.P3_S < P3_ISO_S
            link.P3_S, link.IDLE_S = P3_ISO_S, IDLE_ISO_S   # the first init with the safe timing
            try:
                link.connect()
            except LinkError:                              # a session left open by an earlier run: let it time out
                time.sleep(5.5)
                link.connect()
            if fast:
                link.P3_S, link.IDLE_S = P3_NODE_S, IDLE_NODE_S
            self.last = link
        if self.need_ecu:
            self.ecu.connect()
            self.last = self.ecu                           # the 5-baud init also ends the fast-init sessions
            if self.ddli:
                self.ddli_define()

    def ddli_define(self):
        """Fill the ECU's E1 list with the polled block's addresses (DDLI_SETS) and start its periodic repeat. The car (2026-12-10) refuses a plain
        `21 E1` (NRC 12) and `21 E1 01/02/03` (NRC 11): only `21 E1 04` works, which repeats the block every ~45 ms
        until `21 E1 05`. The logger reads the repeats and stops them only when another request needs the line."""
        e = self.ecu
        self.streaming = False
        e.send_kwp([0x2C, 0xE1, 0x04])
        addrs = DDLI_SETS[self.ddli_key]
        for i in range(0, len(addrs), 4):
            e.send_kwp([0x2C, 0xE1] + sum((ddli_item(i + j + 1, a) for j, a in enumerate(addrs[i:i + 4])), []))
        data = self._ddli_read()
        self.ddli_stop()                                   # callers read other LIDs (ident, A9) before the first row
        if len(data) != 2 * len(addrs):
            raise LinkError("E1 returned %d bytes, expected %d" % (len(data), 2 * len(addrs)))

    def _ddli_read(self):
        e = self.ecu
        if self.streaming:                                 # the newest repeat (one every ~45 ms)
            r = None
            end = time.monotonic() + 0.3
            while time.monotonic() < end and (r is None or e.ser.in_waiting >= 30):   # a whole newer repeat waits
                fr = e._frame(end - time.monotonic())
                if fr is None:
                    break
                if fr[0] == ECU_ADDR and fr[1][:2] == b"\x61\xE1":
                    r = fr[1]
            e.t_last = time.monotonic()
            if r is None:
                self.streaming = False
                raise LinkError("E1 repeat stopped")
        else:
            r = e.send_kwp([0x21, 0xE1, 0x04])
            self.streaming = True
        if len(r) < 2 or r[1] != 0xE1:
            raise LinkError("LID mismatch: asked E1 got %s" % bytes(r[:2]).hex(" "))
        return r[2:]

    def ddli_stop(self):
        """Stop the E1 repeat: `21 E1 05` in the gap after a repeat (P3 = 0), as ddli_dump.py does. Repeats already
        in the input buffer say nothing about where the line is now, so drop them and watch the line: bytes of a
        frame come ~1 ms apart, the gap between repeats is ~17 ms; send in the first gap longer than 4 ms."""
        if not self.streaming:
            return
        self.streaming = False
        e = self.ecu
        try:
            e.ser.reset_input_buffer()
            seen, last, end = False, time.monotonic(), time.monotonic() + 0.3
            while time.monotonic() < end:
                n = e.ser.in_waiting
                if n:
                    e.ser.read(n)
                    seen, last = True, time.monotonic()
                elif seen and time.monotonic() - last > 0.004:
                    st = e.send_kwp([0x21, 0xE1, 0x05], timeout=0.2, p3=0)
                    if len(st) == 2:
                        return
                    break
                else:
                    time.sleep(0.0005)
        except LinkError:
            pass
        if not e.stop_periodic():
            raise LinkError("could not stop the periodic E1 stream")

    def _node_read(self, link, lid):
        if self.last is not link:                          # another node was addressed: this one's session is gone
            self.last = link
            link._fast_init()
        return link.read_lid(lid)

    def read(self, key):
        if key in DDLI_SETS:
            self.last = self.ecu
            return self._ddli_read()
        self.ddli_stop()                                   # any other request needs a quiet line
        if key <= 0xFF:
            self.last = self.ecu
            return self.ecu.read_lid(key)
        addr, lid = key >> 8, key & 0xFF
        link = self.nodes.get(addr)
        if link is None or lid not in NODES[addr][1] or lid in NODES[addr][2]:
            raise ValueError("21 %02X to 0x%02X refused: not in that node's whitelist" % (lid, addr))
        try:
            return self._node_read(link, lid)
        except LinkError as ex:
            if link.P3_S >= P3_ISO_S:
                raise
            link.P3_S, link.IDLE_S = P3_ISO_S, IDLE_ISO_S
            self.note("%s: %s; switching it to ISO timing (P3 %d ms, idle %d ms)"
                      % (NODES[addr][0], ex, P3_ISO_S * 1000, IDLE_ISO_S * 1000))
            self.last = None
            return self._node_read(link, lid)

    def cycle(self, keys):
        """One row: [(key, data)]. A LinkError carries .key, the key that failed."""
        out, now = [], time.monotonic()
        ecu_keys = [k for k in keys if k <= 0xFF]
        groups = {}
        for k in keys:
            if k > 0xFF:
                groups.setdefault(k >> 8, []).append(k)
        todo = list(ecu_keys)
        for addr, ks in groups.items():
            if not ecu_keys or now - self.visited.get(addr, -1e9) >= self.node_period:
                todo += ks
        for k in todo:
            try:
                out.append((k, self.read(k)))
            except LinkError as ex:
                ex.key = k
                raise
            if k > 0xFF:
                self.visited[k >> 8] = now
        return out

    def reconnect(self, key):
        try:
            self.ddli_stop()
        except LinkError:
            self.streaming = False
        link = self.nodes[key >> 8] if key > 0xFF else self.ecu
        link.connect()
        self.last = link
        if link is self.ecu and self.ddli:
            self.ddli_define()

    def close(self):
        try:
            self.ddli_stop()
        except LinkError:
            pass
        for link in list(self.nodes.values()) + ([self.ecu] if self.need_ecu else []):
            link.close()


def link_name(key):
    return NODES[key >> 8][0] if key > 0xFF else "the ECU"


def _sim_line():
    import importlib.util
    import os
    spec = importlib.util.spec_from_file_location("kline_sim", os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                                            "kline_sim.py"))
    sim = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(sim)
    return sim.SimLine(lambda req: mock_ecu_data(VER_SIM[0], req))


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


def _fault_text(label):
    for fid in FAULT_IDS:
        if fault_label(fid) == label:
            return "%s (%s)" % (label, FAULT_IDS[fid][3] or "no code")
    return label


def probe(links, lids, ver):
    kwp = links.ecu
    for addr in links.nodes:
        try:
            print("%s 0x%02X ident (21 80): %s" % (NODES[addr][0], addr,
                                                  bytes(links.read(addr << 8 | 0x80)).hex(" ").upper()))
        except LinkError as ex:
            print("%s 21 80: %s" % (NODES[addr][0], ex))
    if not links.need_ecu:
        lids = [l for l in lids if l > 0xFF]
    else:
        probe_ecu(kwp, ver)
    _probe_lids(links, lids)


def probe_ecu(kwp, ver):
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


def _probe_lids(links, lids):
    faults = {}
    for lid in lids:
        try:
            data = links.read(lid)
            print("LID %s raw: %s" % (kname(lid), " ".join("%02X" % x for x in data)))
            v = decode(lid, data)
            print("        ", v)
            for kind in FAULT_KINDS:
                for k in ("faults_" + kind, "mon_faults_" + kind):
                    if k in v:
                        faults.setdefault(kind, []).extend(v[k].split())
        except LinkError as ex:
            print("LID %s: %s" % (kname(lid), ex))
    if faults:
        print("faults (LIDs AF + AD, FIRMWARE §14.5):")
        for kind, name in zip(FAULT_KINDS, ("live", "stored", "MIL page")):
            print("  %-9s %s" % (name, ", ".join(_fault_text(x) for x in faults.get(kind, [])) or "none"))


def main():
    global DECODE
    ap = argparse.ArgumentParser(description="EMS3132 K-line live-data logger (read-only)")
    ap.add_argument("--port", default=PORT)
    ap.add_argument("--baud", type=int, default=BAUD)
    ap.add_argument("--ver", default=VER, choices=sorted(DECODE_BY_VER),
                    help="decode table: e2 = the car (default), e3 = S110140023A")
    ap.add_argument("--lids", default=None, help="comma list, from: " +
                    ",".join(kname(k) for k in DECODE_E2) + " (default %s; --probe default: all engine LIDs;"
                    " 26xx = the UCH body computer, 01xx = the ABS, raw KKL cable only)" % ",".join(LIDS))
    ap.add_argument("--session", default=SESSION, choices=["C0", "B0", "A0", "80"],
                    help="80 is needed for LIDs 93/94/95/96")
    ap.add_argument("--out", default=None, help="CSV path (default logan_<time>.csv)")
    ap.add_argument("--raw", action="store_true", help="also log raw hex of every LID")
    ap.add_argument("--probe", action="store_true", help="read ID + each LID once, print, exit")
    ap.add_argument("--no-count", action="store_true", help="don't append the ELM response-count digit")
    ap.add_argument("--seconds", type=float, default=0, help="stop after N seconds (0 = until Ctrl-C)")
    ap.add_argument("--node-period", type=float, default=NODE_PERIOD_S, metavar="S",
                    help="with engine LIDs in the poll: read the UCH / ABS LIDs once per S seconds (default %g)"
                    % NODE_PERIOD_S)
    ap.add_argument("--mock", action="store_true", help="fake ELM adapter + ECU, no hardware (engine ECU only; for"
                    " every node use --port kkl:sim)")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    DECODE = DECODE_BY_VER[args.ver]
    VER_SIM[0] = args.ver

    if args.lids:
        lids = [int(x, 16) for x in args.lids.split(",") if x.strip()]
    elif args.probe:
        lids = [l for l in DECODE if l <= 0xFF and l not in DDLI_SETS and (l not in SESSION80_LIDS or args.session == "80")]
    else:
        lids = [int(x, 16) for x in LIDS]
    bad = [l for l in lids if l not in DECODE]
    if bad:
        sys.exit("no decode table for LID(s) %s" % [kname(l) for l in bad])
    if args.session != "80" and any(l in SESSION80_LIDS for l in lids):
        print("note: LIDs 93/94/95/96 need --session 80 (expect NRC 22 otherwise)", file=sys.stderr)

    if args.port.startswith("kkl:"):                      # raw K-line cable, no ELM
        kwp = KLineKwp(args.port[4:], args.session)
        kwp.P3_S = P3_ECU_S
        ser = kwp.ser
    else:
        ser = open_port(args)
        kwp = Kwp(Elm327(ser, args.verbose), args.session, not args.no_count)
    try:
        links = Links(kwp, lids, args.node_period)
        print("adapter:", kwp.setup_adapter())
        links.connect()
        if links.need_ecu:
            learn_tps_closed(kwp)
    except LinkError as ex:
        ser.close()
        sys.exit("init failed: %s\n(the ECU accepts 5-baud init to 0x7A only, the UCH fast init only; try"
                 " --session A0/B0, --no-count, -v, or another adapter; the ABS fast init only)" % ex)

    if args.probe:
        probe(links, lids, args.ver)
        links.close()
        ser.close()
        return

    cols, keymap = columns(lids)
    header = ["time", "t_s", "cycle_ms"] + cols + (["raw_%s" % kname(l) for l in lids] if args.raw else [])
    path = args.out or _dt.datetime.now().strftime("logan_%Y%m%d_%H%M%S.csv")
    t0 = time.monotonic()
    fails = reinits = rows = 0
    print("logging LIDs %s (%s decoding) to %s  (Ctrl-C to stop)"
          % (",".join(kname(l) for l in lids), args.ver.upper(), path))
    if links.nodes and links.need_ecu:
        print("%s read once per %g s; engine LIDs every row (blank node columns = not read in that row)"
              % (" and ".join(NODES[a][0] for a in links.nodes), args.node_period))
    with open(path, "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(header)
        try:
            while not args.seconds or time.monotonic() - t0 < args.seconds:
                tc = time.monotonic()
                row = {}
                raws = {}
                try:
                    for lid, data in links.cycle(lids):
                        raws[lid] = "".join("%02X" % x for x in data)
                        for k, v in decode(lid, data).items():
                            row[keymap[(lid, k)]] = v
                    fails = reinits = 0
                except LinkError as ex:
                    lid = getattr(ex, "key", lids[0])
                    fails += 1
                    print("poll failed (%d/%d): %s" % (fails, MAX_FAILS, ex), file=sys.stderr)
                    if fails >= MAX_FAILS:
                        while True:
                            reinits += 1
                            if reinits > MAX_REINITS:
                                raise SystemExit("link lost, giving up (CSV is saved)")
                            time.sleep(1.0)
                            try:
                                links.reconnect(lid)
                                print("re-init of %s OK" % link_name(lid), file=sys.stderr)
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
            links.close()
            ser.close()
    print("saved %d rows to %s" % (rows, path))


if __name__ == "__main__":
    main()
