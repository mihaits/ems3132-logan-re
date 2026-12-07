#!/usr/bin/env python3
"""EMS3132 SecurityAccess LEVEL-2 (sub-functions 0x81 seed / 0xFE sendKey) keygen -- WIP.

Reverses the boot-loader key algorithm `kwp_key_algo` (0x1714), which guards the level-2 grant
FD0A.8 -- the grant that unlocks `3D` RAM-download (to 0xE000-0xE1FF) + `31 FA` run, i.e. the
full-firmware K-line dump path (see projects/dumper_flasher/LEVEL2_VALIDATION.md).

STATUS (2026-12-08): VERIFIED AGAINST THE BOOT CODE ITSELF. emu_boot.py executes the E2 boot loader's seed
handler 0x0B02 and send-key handler 0x0BF8 instruction by instruction; the same emulator reproduces the car's
real level-1 seed and grants the car-accepted level-1 key. For random seeds the emulated 0x0BF8 grants level 2
(67 FE, FD0A.8) for every key from key_from_seed. This found and fixed a key word-order bug (FCCC first). Not
yet sent to the car. The seed side is shared with level-1 (get_seed 0x13F2, boot const 0x3DA2 = the
car's 0x9DD8), so no new seed work is needed. Only the key transform differs. All of 0x1714 and its
helpers are now reversed and transcribed:
  0x1714 kwp_key_algo      - key_from_seed()                               [HIGH, full trace]
  0x1998 lib_popcount32    - popcount32()                                  [HIGH]
  0x194c/1900/18b4 xform0/1/2 - xform() byte perms                         [HIGH, traced byte-exact]
  0x2bd2 crc16_a001        - crc16_a001()                                  [HIGH, anchor 0x4B37]
  0xFF1C = ZEROS SFR = 0   - final combine is a plain XOR with the CRCs    [HIGH]
Resolved 2026-12-07 (were MED, now traced from the disasm):
  - normalize(): parity-gated 32-bit >>1 + nested top-bit set (0x1774/0x1794)  [HIGH]
  - transform index = w1.hi % 3 -> xform0/1/2 (selection compares remainder to 0/1/2)  [HIGH]
  - seed word order: caller 0x0B02 (0x0b94-0x0b9a) passes r12=w0=(s2<<8|s3), r13=w1=(s0<<8|s1)  [HIGH]
STILL NOT CONFIRMED ON THE ECU: offline tracing can be wrong. Before driving a key onto the car,
confirm against a captured genuine level-2 (seed,key) pair (zero risk) -- a wrong key writes the
persistent 0x7FF0 marker, exactly like level-1. See ../dumper_flasher/LEVEL2_VALIDATION.md Stage 0.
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
    """0x176a-0x17a6: if popcount(32-bit seed) is ODD, logical-shift the 32-bit value (w1<<16|w0)
    right by 1 AND, iff original w0 bit0 is set, set bit31. (Both steps are nested under the odd
    branch -- 0x1794 is only reached after 0x1774 falls through. Traced byte-exact from the E2 disasm.)"""
    v = (((w1 & 0xFFFF) << 16) | (w0 & 0xFFFF))
    if popcount32(w0, w1) & 1:                      # 0x1774: popcount odd
        v >>= 1                                     # 0x1778-0x178a: 32-bit >>1
        if w0 & 0x0001:                             # 0x1794: AND orig w0.lo bit0
            v |= 0x80000000                         # 0x179c: set bit31
    return v & 0xFFFF, (v >> 16) & 0xFFFF


def key_from_seed(seed4):
    """4 wire seed bytes [w0.hi,w0.lo,w1.hi,w1.lo] -> 4 wire key bytes. WIP (see module docstring)."""
    if len(seed4) != 4:
        raise ValueError("seed must be 4 bytes")
    # Caller 0x0B02 passes r12=w0, r13=w1 to 0x1714 (0x0b94-0x0b9a). get_seed returns r4,r5; the seed
    # response bytes (0x0bae+) are r5.hi,r5.lo,r4.hi,r4.lo. So for wire seed [s0,s1,s2,s3]:
    # r5=(s0<<8|s1), r4=(s2<<8|s3); 0x1714 gets r12=w0=r4=(s2<<8|s3), r13=w1=r5=(s0<<8|s1).
    w0 = (seed4[2] << 8) | seed4[3]                # r12  (0x1714 buf word 0)
    w1 = (seed4[0] << 8) | seed4[1]                # r13  (0x1714 buf word 1); idx = w1.hi % 3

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
    k_lo = xw0 ^ crc1                               # 0x188c -> FCCA
    k_hi = xw1 ^ crc2                               # 0x1890 -> FCCC
    # send-key 0x0BF8 builds r13 from key bytes 0-1 and r12 from bytes 2-3; kwp_key_check_lvl2 0x18A0 compares
    # r13 with FCCC and r12 with FCCA. So FCCC goes first on the wire (the first draft had the words swapped;
    # found 2026-12-08 by emu_boot.py, which runs the boot code itself).
    return bytes([k_hi >> 8, k_hi & 0xFF, k_lo >> 8, k_lo & 0xFF])


def selftest():
    ok = True
    anchor = crc16_a001(b"123456789", 0xFFFF)
    print("[%s] crc16_a001 anchor: 0x%04X (expect 0x4B37)" % ("+" if anchor == 0x4B37 else "-", anchor))
    ok &= anchor == 0x4B37
    # determinism + runs without error over the captured car seeds
    for h in ("a624ab04", "5c1bc6bb", "9dad7f80"):
        k1 = key_from_seed(bytes.fromhex(h))
        k2 = key_from_seed(bytes.fromhex(h))
        print("    seed %s -> lvl2 key %s (byte-exact to disasm; not ECU-confirmed)" % (h, k1.hex(" ")))
        ok &= k1 == k2
    print("[%s] structural self-test %s" % ("+" if ok else "-", "passed" if ok else "FAILED"))
    print("NOTE: proves the A001 anchor + determinism. The algorithm is a byte-exact transcription of the")
    print("E2 disasm but is NOT yet confirmed on the ECU; check against a captured level-2 (seed,key) pair.")
    return ok


if __name__ == "__main__":
    import sys
    sys.exit(0 if selftest() else 1)
