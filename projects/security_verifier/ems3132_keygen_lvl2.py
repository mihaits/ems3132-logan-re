#!/usr/bin/env python3
"""EMS3132 SecurityAccess LEVEL-2 (sub-functions 0x81 seed / 0xFE sendKey) keygen -- WIP.

Reverses the boot-loader key algorithm `kwp_key_algo` (0x1714), which guards the level-2 grant
FD0A.8 -- the grant that unlocks `3D` RAM-download (to 0xE000-0xE1FF) + `31 FA` run, i.e. the
full-firmware K-line dump path (see projects/dumper_flasher/LEVEL2_VALIDATION.md).

STATUS: STRUCTURE COMPLETE, NOT YET VERIFIED BYTE-EXACT. The seed side is shared with level-1
(get_seed 0x13F2, boot const 0x3DA2 = the car's 0x9DD8), so no new seed work is needed. Only the
key transform differs. All helpers are reversed from the E2 disassembly:
  0x1714 kwp_key_algo      - this file's key_from_seed()
  0x1998 lib_popcount32    - popcount32()            [HIGH]
  0x194c/1900/18b4 xform0/1/2 - xform()  byte perms  [HIGH, traced byte-exact]
  0x2bd2 crc16_a001        - crc16_a001()            [HIGH, matches §13.4]
  0xFF1C = ZEROS SFR = 0   - so the final combine is a plain XOR with the CRCs [HIGH]
UNVERIFIED (need a byte-exact trace or a captured level-2 (seed,key) pair to confirm):
  - normalize(): the popcount-parity 32-bit >>1 and the top-bit-set step (0x176a-0x17a6) [MED]
  - transform select index: read as (w1.hi % 3) via the divu at 0x17a6 [MED: confirm quotient
    vs remainder and which byte]
  - seed word order into 0x1714 from caller 0x0B02 (assumed r12=w0, r13=w1) [MED]
Do NOT drive a key onto the car from this until it is verified; a wrong level-2 key writes the
persistent 0x7FF0 marker, exactly like level-1.
"""

# --- buffer constants baked into 0x1714 (immediates in the code) ---
C_45 = (0x65, 0x96)     # bytes written to buf[4],buf[5]   (0x172e/0x1732)
C_AB = (0xAC, 0x53)     # bytes written to buf[10],buf[11] (0x1758/0x1760)


def crc16_a001(data, crc=0xFFFF):
    """crc16_a001 (0x2BD2): reflected CRC-16 poly 0xA001, LSB-first. init 0xFFFF here = CRC-16/MODBUS.
    Known answer: crc16_a001(b'123456789') == 0x4B37."""
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def popcount32(w0, w1):
    """lib_popcount32 (0x1998): number of set bits in the 32-bit value (w1<<16 | w0)."""
    return bin(((w1 & 0xFFFF) << 16) | (w0 & 0xFFFF)).count("1")


def _bytes_of(w0, w1):
    """buf[0..3] little-endian: (w0.lo, w0.hi, w1.lo, w1.hi)."""
    return [w0 & 0xFF, (w0 >> 8) & 0xFF, w1 & 0xFF, (w1 >> 8) & 0xFF]


# transform = permutation of the 4 (normalised) seed bytes, then packed to two words.
# consumption order c0,c1,c2,c3 -> word0 = c2<<8|c3, word1 = c0<<8|c1   (traced from 0x1900)
_PERM = {
    0: (1, 0, 3, 2),   # xform0 0x194c: [b1,b0,b3,b2]
    1: (0, 1, 2, 3),   # xform1 0x1900: [b0,b1,b2,b3]
    2: (2, 3, 0, 1),   # xform2 0x18b4: [b2,b3,b0,b1]
}


def xform(b, idx):
    """b = [b0,b1,b2,b3]; returns (word0, word1) per the selected permutation."""
    c = [b[i] for i in _PERM[idx]]
    return ((c[2] << 8) | c[3]), ((c[0] << 8) | c[1])


def normalize(w0, w1):
    """0x176a-0x17a6 (MED confidence): parity-conditional 32-bit >>1, then a top-bit set.
    Reversed reading -- VERIFY byte-exact before trusting."""
    v = (((w1 & 0xFFFF) << 16) | (w0 & 0xFFFF))
    if popcount32(w0, w1) & 1:                     # popcount odd -> logical >>1 of the 32-bit seed
        v >>= 1
    if w0 & 0x0001:                                # bit0 of ORIGINAL w0.lo -> set top bit of high word
        v |= 0x80000000
    return v & 0xFFFF, (v >> 16) & 0xFFFF


def key_from_seed(seed4):
    """4 wire seed bytes [w0.hi,w0.lo,w1.hi,w1.lo] -> 4 wire key bytes. WIP (see module docstring)."""
    if len(seed4) != 4:
        raise ValueError("seed must be 4 bytes")
    w0 = (seed4[0] << 8) | seed4[1]
    w1 = (seed4[2] << 8) | seed4[3]

    # --- 12-byte buffer built by 0x1714 (original, pre-normalisation seed bytes) ---
    s = _bytes_of(w0, w1)                          # buf[0..3] = w0.lo,w0.hi,w1.lo,w1.hi
    buf = [0] * 12
    buf[0:4] = s
    buf[4], buf[5] = C_45                          # 0x65, 0x96
    buf[6], buf[7], buf[8], buf[9] = s[3], s[2], s[1], s[0]   # swapped seed: w1.hi,w1.lo,w0.hi,w0.lo
    buf[10], buf[11] = C_AB                        # 0xac, 0x53

    # --- two CRC-16/A001 passes over 6-byte windows (use the ORIGINAL seed bytes) ---
    crc1 = crc16_a001(bytes(buf[6:12]), 0xFFFF)    # 0x1824: window buf[6..11] -> FCC6
    crc2 = crc16_a001(bytes(buf[4:10]), 0xFFFF)    # 0x1842: window buf[4..9]  -> FCC8

    # --- normalise the seed, select a transform by (w1.hi % 3), permute ---
    nw0, nw1 = normalize(w0, w1)
    nb = _bytes_of(nw0, nw1)
    idx = ((w1 >> 8) & 0xFF) % 3                    # 0x17a6 divu-by-3 on buf[6]=w1.hi  (VERIFY)
    xw0, xw1 = xform(nb, idx)

    # --- final combine (0xFF1C = ZEROS = 0, so plain XOR): FCCA, FCCC ---
    k_lo = xw0 ^ crc1                               # 0x188c
    k_hi = xw1 ^ crc2                               # 0x1890
    return bytes([k_lo >> 8, k_lo & 0xFF, k_hi >> 8, k_hi & 0xFF])


def selftest():
    ok = True
    anchor = crc16_a001(b"123456789", 0xFFFF)
    print("[%s] crc16_a001 anchor: 0x%04X (expect 0x4B37)" % ("+" if anchor == 0x4B37 else "-", anchor))
    ok &= anchor == 0x4B37
    # determinism + runs without error over the captured car seeds
    for h in ("a624ab04", "5c1bc6bb", "9dad7f80"):
        k1 = key_from_seed(bytes.fromhex(h))
        k2 = key_from_seed(bytes.fromhex(h))
        print("    seed %s -> lvl2 key %s (UNVERIFIED)" % (h, k1.hex(" ")))
        ok &= k1 == k2
    print("[%s] structural self-test %s" % ("+" if ok else "-", "passed" if ok else "FAILED"))
    print("NOTE: this proves internal consistency + the A001 anchor only. The algorithm is NOT yet")
    print("confirmed against the ECU; verify byte-exact (normalize/idx) or against a captured pair.")
    return ok


if __name__ == "__main__":
    import sys
    sys.exit(0 if selftest() else 1)
