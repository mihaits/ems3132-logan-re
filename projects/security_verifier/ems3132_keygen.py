#!/usr/bin/env python3
"""EMS3132 (Dacia Logan K7M, Siemens/Continental) SecurityAccess seed/key.

Derived from the car's own E2 boot code (software S110140011A, calibration 8200483739;
the E3 boot block differs from E2 only at 0x12C6-0x12C9, 0x1A06-0x1D75, 0x23BE-0x23F9,
so these functions are byte-identical in both images; the data constants are read from
the E2 image). Provenance of every function below is given as the boot-block address.

Wire protocol (KWP on K-line, 10.4 kbit/s, ECU address 0x7A, tester 0xF1):
  request  27 81                     ->  67 81 <seed 4 bytes>   (flash-access level)
  request  27 82 <key 4 bytes>       ->  67 82                  (accepted)
                                       or  7F 27 35              (rejected: +1.25 s delay,
                                                                               persistent 0x00 -> cal 0x7FF0)
Seed and key are both 4 bytes, big-endian two 16-bit words.

Algorithm (level 0x81 -> 0x82, the flash read/write/erase level):

    seed = [w0.hi, w0.lo, w1.hi, w1.lo]
    w0   = CRC([0x13, 0xF6, ms_hi, ms_lo])         ; ms = the ECU's 1 ms counter, 0xFC96
    w1   = CRC([ms_hi, ms_lo, 0x13, 0xF6])         ; 0x13F6 = boot constant word [0x3DA2]

    key  = [k_hi.hi, k_hi.lo, k_lo.hi, k_lo.lo]
    k_hi = CRC([A(w0).hi, A(w0).lo, B(w1).hi, B(w1).lo, 0x3F, 0x3F])
    k_lo = CRC([0x13, 0xF6, A(w1).hi, A(w1).lo, B(0x3F3F).hi, B(0x3F3F).lo])
    A(x) = sat( (x mod 178) * 0xAA - (x div 178) * 0x3F );  if < 0: += 0x7673
    B(x) = sat( (x mod 177) * 0xAB - (x div 177) * 2   );  if < 0: += 0x763D
    (x taken as signed 16-bit; div truncates toward zero; ops saturate at int16 -- no-op
     for these operand ranges, implemented for fidelity)

CRC = reflected CRC-16/CCITT: init 0xFFFF, polynomial 0x8408 (LSB-first), no final XOR,
each data byte processed LSB-first (bit-exact port of boot 0x06CC).

Level 0xFD -> 0xFE (ID strings / RAM download; NOT needed for a flash backup) uses
kwp_key_algo 0x1714 with three byte-repacking variants and CRC-16/A001; not implemented
here -- add it if that level is ever needed.
"""
import random

# boot-block constants (E2 image, file = address for 0x0000-0x3FFF)
SEED_CONST = 0x9DD8   # car's per-unit word at boot 0x3DA2 (probe-resolved 2026-12-07, read keyless via 21 F1
                      # 2026-12-08: seed_const_from_progrec; E2 default was 0x13F6)
KEY_CONST  = 0x3F3F   # word at boot 0x3D72 (read by kwp_key_calc_lvl1 0x1476)
MIXA_NEG_ADD = 0x7673
MIXB_NEG_ADD = 0x763D


# ---------------------------------------------------------------- CRC (boot 0x06CC)

def crc16_ccitt(data: bytes, crc: int = 0xFFFF) -> int:
    """Reflected CRC-16/CCITT, init 0xFFFF, poly 0x8408 LSB-first, no final XOR.

    Literal port of the boot loop at 0x06CC: for each byte, for each of its 8 bits
    (LSB first): if (crc ^ b) & 1: crc = (crc >> 1) ^ 0x8408 else crc >>= 1; b >>= 1.
    Known answer: crc16_ccitt(b"123456789") == 0x6F91 (CRC-16/X-25 without its final XOR).
    """
    for b in data:
        for _ in range(8):
            if (crc ^ b) & 1:
                crc = (crc >> 1) ^ 0x8408
            else:
                crc >>= 1
            b >>= 1
    return crc


# ---------------------------------------------------------------- mixes (0x1558 / 0x15DA)

def _s16(x: int) -> int:
    x &= 0xFFFF
    return x - 0x10000 if x & 0x8000 else x


def _sat16(v: int) -> int:
    return -0x8000 if v < -0x8000 else 0x7FFF if v > 0x7FFF else v


def mix_a(x: int) -> int:
    """kwp_key_lvl1_mix_a (0x1558): FCC2 -> FCC4, signed in, saturating lib ops."""
    x = _s16(x)
    q = int(x / 0xB2)                      # truncating signed divide (C167 DIV)
    r = x - q * 0xB2
    y = _sat16(-_sat16(q * 0x3F) + _sat16(r * 0xAA))
    if y < 0:
        y = _sat16(y + MIXA_NEG_ADD)
    return y & 0xFFFF


def mix_b(x: int) -> int:
    """kwp_key_lvl1_mix_b (0x15DA): FCC2 -> FCC4, signed in, saturating lib ops."""
    x = _s16(x)
    q = int(x / 0xB1)
    r = x - q * 0xB1
    y = _sat16(_sat16(r * 0xAB) + _sat16(-q - q))
    if y < 0:
        y = _sat16(y + MIXB_NEG_ADD)
    return y & 0xFFFF


# ---------------------------------------------------------------- tester side (what you compute)

def parse_seed(seed4: bytes):
    """Wire seed bytes [w0.hi, w0.lo, w1.hi, w1.lo] -> (w0, w1) as unsigned 16-bit."""
    if len(seed4) != 4:
        raise ValueError("seed must be 4 bytes")
    return (seed4[0] << 8) | seed4[1], (seed4[2] << 8) | seed4[3]


def key_level1(w0: int, w1: int) -> tuple:
    """kwp_key_calc_lvl1 (0x1476): the expected key for SecurityAccess level 0x81/0x82.

    Returns (k_hi, k_lo); the wire key = [k_hi.hi, k_hi.lo, k_lo.hi, k_lo.lo].
    Buffer layouts (verified against the 0x1476 disassembly, byte for byte):
      CRC #1 over [mixA(w0) hi,lo,  mixB(w1) hi,lo,  0x3F, 0x3F]         -> k_hi (FCBE)
      CRC #2 over [0x13, 0xF6,      mixA(w1) hi,lo,  mixB(0x3F3F) hi,lo]  -> k_lo (FCC0)
    """
    m0, m1 = mix_a(w0), mix_b(w1)
    k_hi = crc16_ccitt(bytes([m0 >> 8, m0 & 0xFF, m1 >> 8, m1 & 0xFF, 0x3F, 0x3F]))
    m2, m3 = mix_a(w1), mix_b(KEY_CONST)
    k_lo = crc16_ccitt(bytes([SEED_CONST >> 8, SEED_CONST & 0xFF,
                              m2 >> 8, m2 & 0xFF, m3 >> 8, m3 & 0xFF]))
    return k_hi, k_lo


def key_bytes_from_seed(seed4: bytes) -> bytes:
    """Full tester-side keygen: 4 wire seed bytes -> 4 wire key bytes."""
    w0, w1 = parse_seed(seed4)
    k_hi, k_lo = key_level1(w0, w1)
    return bytes([k_hi >> 8, k_hi & 0xFF, k_lo >> 8, k_lo & 0xFF])


# ---------------------------------------------------------------- ECU side (for offline self-test)

def ecu_get_seed(ms: int) -> tuple:
    """kwp_get_seed (0x13F2) emulation: ms-counter value -> (w0, w1) in FCB6/FCB8.

    CRC #1 over [0x13, 0xF6, ms_hi, ms_lo] -> w0;  CRC #2 over [ms_hi, ms_lo, 0x13, 0xF6] -> w1.
    """
    ms &= 0xFFFF
    hi, lo = ms >> 8, ms & 0xFF
    c = SEED_CONST >> 8, SEED_CONST & 0xFF
    w0 = crc16_ccitt(bytes([c[0], c[1], hi, lo]))
    w1 = crc16_ccitt(bytes([hi, lo, c[0], c[1]]))
    return w0, w1


def ecu_seed_wire(ms: int) -> bytes:
    """What the ECU puts on the wire for a seed request at ms-counter value ms."""
    w0, w1 = ecu_get_seed(ms)
    return bytes([w0 >> 8, w0 & 0xFF, w1 >> 8, w1 & 0xFF])


# ---------------------------------------------------------------- offline seed resolution (no-key probe)
#
# These resolve a captured wire seed back to the (boot-constant, ms-counter) that produced it, using
# only the ECU-side model above. They send nothing and need no car. Used by verify_keygen.py --probe to
# check, BEFORE any sendKey, whether this unit's get_seed matches the E2 model -- so the one-bit cost of
# a wrong key is never paid on a guess.

# The boot seed-constant lives in boot flash 0x3DA2 and is image-specific (E2 0x13F6, E3 0x0188); the
# key-constant 0x3D72 = 0x3F3F is identical in both. The whole keygen's only image-dependent input is
# this one word, so "will the key be accepted?" reduces to "is this unit's 0x3DA2 == 0x13F6?".
KNOWN_CONSTS = {0x13F6: "E2 (S110140011A)", 0x0188: "E3 (S110140023A)"}

# CRC null space. The seed map (const, ms) -> (w0, w1) is 1-bit rank-deficient: (const, ms) and
# (const ^ SIBLING_MASK, ms ^ SIBLING_MASK) produce the IDENTICAL seed. So from seeds alone a constant
# is indistinguishable from its sibling -- and the sibling changes the key's low word (k_lo uses the
# constant in CRC #2), so it is NOT harmless. Only the ms-vs-wall-clock timing check (the sibling's ms
# values are XOR-scrambled and do not track elapsed time) or the on-car key test breaks the tie.
SIBLING_MASK = 0x0FF8


def sibling_const(const: int) -> int:
    """The constant that is indistinguishable from `const` by seed resolution alone."""
    return const ^ SIBLING_MASK


def resolve_seed(seed4: bytes, const: int = SEED_CONST) -> list:
    """Every ms-counter value (0..0xFFFF) whose ecu_get_seed(const, ms) reproduces this wire seed.

    For a fixed constant the map ms -> (w0, w1) is injective, so the result is [] (no match: this
    constant did not produce the seed) or a single ms. No key is computed or sent.
    """
    w0, w1 = parse_seed(seed4)
    chi, clo = (const >> 8) & 0xFF, const & 0xFF
    out = []
    for ms in range(0x10000):
        hi, lo = ms >> 8, ms & 0xFF
        if crc16_ccitt(bytes([chi, clo, hi, lo])) == w0 and crc16_ccitt(bytes([hi, lo, chi, clo])) == w1:
            out.append(ms)
    return out


def identify_seed(seed4: bytes, consts=None) -> list:
    """Try each candidate boot constant; return [(const, label, ms), ...] that reproduce the seed.

    Empty means the seed matches no known model -- do NOT send a key; use recover_candidates to see
    what constant the unit actually uses.
    """
    consts = KNOWN_CONSTS if consts is None else consts
    return [(c, KNOWN_CONSTS.get(c, "custom"), ms) for c in consts for ms in resolve_seed(seed4, c)]


# -- blind recovery over the whole constant space (forensic fallback) --
# CRC state-unwind: recover the accumulator state from before a known byte was folded in. Lets us peel
# the ms bytes off w0 to get the state after the constant, then look the constant up. One seed has a
# 1-bit-ambiguous result (two preimages); intersecting two seeds pins the constant uniquely.
_PRE_CONST = None


def _rev_crc_byte(s: int, b: int) -> int:
    """Inverse of one byte of crc16_ccitt: state after -> state before folding byte b."""
    for i in range(7, -1, -1):
        nb = (s >> 15) & 1
        h = s ^ (0x8408 if nb else 0)          # == (state_before >> 1); its bit15 is now 0
        s = ((h << 1) | (nb ^ ((b >> i) & 1))) & 0xFFFF
    return s


def recover_candidates(seed4: bytes) -> list:
    """All (const, ms) over the full space that reproduce this seed -- typically two (1-bit null space).

    The real (const, ms) is always among them; a second seed disambiguates (see recover_const).
    """
    global _PRE_CONST
    if _PRE_CONST is None:                                   # {crc16_ccitt([c_hi, c_lo]): const}
        _PRE_CONST = {crc16_ccitt(bytes([c >> 8, c & 0xFF])): c for c in range(0x10000)}
    w0, w1 = parse_seed(seed4)
    out = []
    for ms in range(0x10000):
        hi, lo = ms >> 8, ms & 0xFF
        state_after_const = _rev_crc_byte(_rev_crc_byte(w0, lo), hi)
        c = _PRE_CONST.get(state_after_const)
        if c is not None and crc16_ccitt(bytes([hi, lo, c >> 8, c & 0xFF])) == w1:
            out.append((c, ms))
    return out


def recover_const(seeds) -> list:
    """Boot constants consistent with EVERY seed in the list (intersection).

    NOT unique: because the null space (SIBLING_MASK) is the same for every seed, a shared constant
    always comes back as the pair {c, c ^ SIBLING_MASK}. More seeds confirm they share a constant but
    never break that pair; use the timing check (resolve under each, compare ms deltas to wall-clock)
    or the key test to pick the real one.
    """
    sets = [set(c for c, _ in recover_candidates(s)) for s in seeds]
    if not sets:
        return []
    keep = sets[0]
    for s in sets[1:]:
        keep &= s
    return sorted(keep)


# -- timing tie-break: pick the real constant out of a CRC-sibling pair --
# recover_const() returns {c, c ^ SIBLING_MASK}; both reproduce every seed but give different keys, so
# the seeds alone can never choose. Each 27 81 reboots the ECU, so a seed's ms counts from that session's
# reboot ~= the wall gap since the previous captured seed. Model: under the TRUE const the recovered ms
# tracks that gap 1:1 (residual ms-gap ~= a constant reboot+sample latency L -> low spread); under the
# sibling (ms ^ SIBLING_MASK) the residual swings widely, because the XOR interacts differently with each
# gap. So deliberately VARIED gaps (seconds..tens of seconds, >> the ~4 s XOR span) separate the two.
TIEBREAK_MAX_TRUE_MAD_MS = 100.0      # the winner's residual MAD (robust spread) must be at least this tight
TIEBREAK_MIN_RATIO = 5.0              # and the loser's MAD must be this many times worse
TIEBREAK_INLIER_TOL_MS = 150.0       # a seed is an "inlier" if its residual is within this of the median
TIEBREAK_MIN_SEEDS = 4               # need this many timed seeds (allows one outlier among them)


def _mean_std(xs):
    n = len(xs)
    if n == 0:
        return 0.0, 0.0
    m = sum(xs) / n
    return m, (sum((x - m) ** 2 for x in xs) / n) ** 0.5


def _median(xs):
    s = sorted(xs)
    n = len(s)
    if n == 0:
        return 0.0
    return s[n // 2] if n % 2 else 0.5 * (s[n // 2 - 1] + s[n // 2])


def tiebreak_by_elapsed(seeds, elapsed_ms, max_true_mad=TIEBREAK_MAX_TRUE_MAD_MS,
                        min_ratio=TIEBREAK_MIN_RATIO, inlier_tol=TIEBREAK_INLIER_TOL_MS):
    """Decide the real constant from per-seed elapsed-time references. Sends nothing.

    seeds        -- 4-byte seeds, each captured in its OWN diag session (the ECU reboots on every 27 81).
    elapsed_ms[i]-- measured wall ms from the previous captured seed to seed i (the reboot->sample gap);
                    elapsed_ms[0] references the ignition epoch and is unknown -> pass None (dropped).

    Under the TRUE const, residual = recovered_ms - gap is ~constant (a small reboot+sample latency); under
    the sibling it swings widely. The decision uses the median and MAD (median absolute deviation), so one
    noisy session cannot veto the rest. Returns a dict: pair, fits{const: {ms, residual, mean, std, median,
    mad, inliers}}, winner, ratio (MAD-based), decisive, reason. Decisive only when the winner's MAD <=
    max_true_mad, loser/winner MAD ratio >= min_ratio, >= TIEBREAK_MIN_SEEDS timed seeds, and at most one
    outlier (inliers >= used-1) -- otherwise inconclusive (never a confident wrong pick; else a bench read).
    """
    pair = recover_const(seeds)
    out = {"pair": pair, "fits": {}, "winner": None, "ratio": None, "decisive": False, "reason": ""}
    if len(pair) != 2:
        out["reason"] = "expected a sibling pair, got %s" % ["0x%04X" % c for c in pair]
        return out
    used = [i for i in range(len(seeds)) if i < len(elapsed_ms) and elapsed_ms[i] is not None]
    for c in pair:
        ms = [(resolve_seed(s, c) or [None])[0] for s in seeds]
        resid = []
        for i in used:
            if ms[i] is None:
                continue
            d = (ms[i] - int(round(elapsed_ms[i]))) % 0x10000
            if d > 0x8000:
                d -= 0x10000                          # centre around the ~constant latency L
            resid.append(d)
        m, sd = _mean_std(resid)
        med = _median(resid)
        mad = _median([abs(r - med) for r in resid])
        inliers = sum(1 for r in resid if abs(r - med) <= inlier_tol)
        out["fits"][c] = {"ms": ms, "residual": resid, "mean": m, "std": sd,
                          "median": med, "mad": mad, "inliers": inliers}
    if len(used) < 3:
        out["reason"] = "need >=%d timed seeds (seed 0 is the epoch and is dropped); got %d" % (
            TIEBREAK_MIN_SEEDS, len(used))
        return out
    c_win = min(pair, key=lambda c: out["fits"][c]["mad"])
    c_los = pair[1] if c_win == pair[0] else pair[0]
    mw, ml = out["fits"][c_win]["mad"], out["fits"][c_los]["mad"]
    ratio = (ml / mw) if mw > 1e-9 else float("inf")
    out["winner"], out["ratio"] = c_win, ratio
    out["decisive"] = (len(used) >= TIEBREAK_MIN_SEEDS and mw <= max_true_mad and ratio >= min_ratio
                       and out["fits"][c_win]["inliers"] >= len(used) - 1)
    out["reason"] = ("winner 0x%04X MAD=%.0f ms (%d/%d inliers), loser 0x%04X MAD=%.0f ms, ratio=%.1f"
                     % (c_win, mw, out["fits"][c_win]["inliers"], len(used), c_los, ml, ratio))
    return out


# ---------------------------------------------------------------- seed constant from the programming record (no key)
# The boot keeps a programming history of 48-byte records at boot 0x3D74 (record 0 = factory) and 0x3DA4 + 0x30*i
# (7 slots, written by 34 83). Byte 45 = 0x5C marks a valid record; bytes 46-47 hold ~CRC-16/X.25 (crc16_ccitt
# below, then inverted) over bytes 0-45, low byte first. SEED_CONST (boot 0x3DA2) is that word of record 0, read in
# address order: the per-unit constant is the factory record's own CRC. Checked on every record of E2 (0x13F6),
# E3 (0x0188), the donor ORI (0x9841) and the car (0x9DD8, live 2026-12-08). The record is readable WITHOUT a key:
# LID 21 F0 = bytes 0-23, 21 F1 = bytes 24-47 (boot kwp_rdlid_prog_history 0x089C; app mode with the engine running).
PROGREC_BASE = 0x3D74
PROGREC_VALID = 0x5C
CAR_PROGREC0 = bytes.fromhex("8200483732 0c 303031 8200 3263 8000 e1f0 000000 ffffffff"      # car record 0, 21 F0
                             "77 00000000 46464f4958202020202000 0506161956 5c 9dd8")      # 21 F1: ... 5C, alpha


def progrec_ok(rec48: bytes) -> bool:
    """True if a 48-byte programming record has the 0x5C marker and its own CRC word checks."""
    return (len(rec48) == 48 and rec48[45] == PROGREC_VALID
            and crc16_ccitt(rec48[:46]) ^ 0xFFFF == int.from_bytes(rec48[46:48], "little"))


def seed_const_from_progrec(rec48: bytes) -> int:
    """SEED_CONST of a unit from its factory programming record (21 F0 + 21 F1 payloads, or boot 0x3D74..0x3DA3)."""
    if not progrec_ok(rec48):
        raise ValueError("not a valid programming record (marker %02X, CRC word %s)"
                         % (rec48[45] if len(rec48) > 45 else -1, rec48[46:48].hex()))
    return int.from_bytes(rec48[46:48], "big")


# ---------------------------------------------------------------- self-test

def selftest(n=2000, verbose=True) -> bool:
    """Offline consistency proof, no car and no serial needed.

    1. CRC anchor: b"123456789" -> 0x6F91 (independent published check value).
    2. Emulated ECU: random ms -> seed on the wire -> tester keygen -> must equal the
       ECU-side expected key computed with the same (w0, w1) the wire bytes decode to.
    3. Worked example printed for eyeballing / cross-checking with other tools.
    """
    ok = True
    a = crc16_ccitt(b"123456789")
    if a != 0x6F91:
        print("CRC anchor FAILED: got %04X, expected 6F91" % a)
        ok = False
    kb = key_bytes_from_seed
    for i in range(n):
        ms = random.getrandbits(16)
        w0, w1 = ecu_get_seed(ms)                     # ECU RAM after get_seed
        wire = ecu_seed_wire(ms)                      # payload the tester receives
        p0, p1 = parse_seed(wire)                     # tester parses the wire bytes
        if (p0, p1) != (w0, w1):
            print("seed parse FAILED at ms=%04X: wire %s" % (ms, wire.hex()))
            ok = False
        kh, kl = key_level1(p0, p1)
        expect = bytes([kh >> 8, kh & 0xFF, kl >> 8, kl & 0xFF])
        if kb(wire) != expect:
            print("keygen FAILED at ms=%04X" % ms)
            ok = False
    # resolver round-trip: a seed built at ms must resolve back to that ms under SEED_CONST, and the
    # full-space recovery must contain the true (const, ms). Checked on a small sample (each is a scan).
    for _ in range(6):
        ms = random.getrandbits(16)
        wire = ecu_seed_wire(ms)
        if resolve_seed(wire, SEED_CONST) != [ms]:
            print("resolve_seed FAILED at ms=%04X" % ms)
            ok = False
        if (SEED_CONST, ms) not in recover_candidates(wire):
            print("recover_candidates FAILED at ms=%04X" % ms)
            ok = False
    if seed_const_from_progrec(CAR_PROGREC0) != 0x9DD8:      # the car's factory record, read live 2026-12-08
        print("programming-record seed constant FAILED")
        ok = False
    if verbose:
        ms = 0x1234
        w0, w1 = ecu_get_seed(ms)
        kh, kl = key_level1(w0, w1)
        print("selftest: %d vectors %s; CRC anchor %s" %
              (n, "PASS" if ok else "FAIL", "PASS" if a == 0x6F91 else "FAIL"))
        print("  worked example: ms=0x1234 -> seed %04X %04X -> wire %s -> key %s" %
              (w0, w1, ecu_seed_wire(ms).hex(" "),
               bytes([kh >> 8, kh & 0xFF, kl >> 8, kl & 0xFF]).hex(" ")))
    return ok


if __name__ == "__main__":
    import sys
    sys.exit(0 if selftest() else 1)
