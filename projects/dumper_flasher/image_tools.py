#!/usr/bin/env python3
"""Image helpers shared by the flasher, the patch builders and the tuner app (E2 layout, re/e2/FIRMWARE.md 13.4).

  sector_of(off)                 AM29F200 sector (start, end) of a file offset
  changed_sectors(a, b)          program sectors (0x10000/0x20000/0x30000) whose content differs
  fix_cal_stamp(img)             recompute the calibration CRC stamp (cal 0x7FE0)
  keep_program_stamp(img, ref)   keep the program CRC stamp at ref's value by setting the 2-byte CRC fill word in a
                                 patched sector, so a program patch erases only its own sector(s), never 0x10000 just
                                 for the stamp
The fill words sit in erased flash that nothing reads (ledger: after isr_trap66_fatal_reset 0x11BCFE and after
lib_shl3_s16_sat 0x13E9E8, both "before erased flash"), inside the program CRC ranges, just below the tool marks
at 0x1FFFC / 0x3FFFC.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import l2_dump as ld                 # noqa: E402

SIZE = 0x40000
SECTORS = ((0x0000, 0x4000), (0x4000, 0x6000), (0x6000, 0x8000), (0x8000, 0x10000),
           (0x10000, 0x20000), (0x20000, 0x30000), (0x30000, 0x40000))      # AM29F200 bottom-boot
PROGRAM_SECTORS = SECTORS[4:]
PROG_STAMP = 0x10010
CAL_STAMP = 0xFFE0
CRC_FILL = {0x10000: 0x1FFFA, 0x30000: 0x3FFFA}     # sector: file offset of its 2-byte CRC fill word (0xFFFF stock)


def sector_of(off):
    return next(s for s in SECTORS if s[0] <= off < s[1])


def changed_sectors(a, b):
    return [s for s, e in PROGRAM_SECTORS if a[s:e] != b[s:e]]


def w16(img, off):
    return img[off] | img[off + 1] << 8


def fix_cal_stamp(img):
    st, cs = ld.stamps(img)[2]
    img[CAL_STAMP:CAL_STAMP + 2] = cs.to_bytes(2, "little")
    return cs


def fix_program_stamp(img):
    cs = ld.stamps(img)[1][1]
    img[PROG_STAMP:PROG_STAMP + 2] = cs.to_bytes(2, "little")
    return cs


def keep_program_stamp(img, ref, like=None):
    """img: bytearray with program patches, ref: the image whose program stamp must stay. Restores the stamp word,
    then solves the CRC fill word of a changed sector (CRC-16 is affine over GF(2), so 16 bits always reach any
    value). like (optional): the image on the car; a sector whose content equals like apart from its fill word takes
    like's fill word, so it stays byte for byte as on the chip and the flasher does not rewrite it. Returns the fill
    offset used, or None when no fill word had to be solved."""
    img[PROG_STAMP:PROG_STAMP + 2] = ref[PROG_STAMP:PROG_STAMP + 2]
    for fo in CRC_FILL.values():                     # start from the stock fill
        img[fo:fo + 2] = ref[fo:fo + 2]
    fixed = set()
    if like is not None:
        for sec, fo in CRC_FILL.items():
            e = sec + 0x10000
            if img[sec:fo] + img[fo + 2:e] == like[sec:fo] + like[fo + 2:e]:
                img[fo:fo + 2] = like[fo:fo + 2]
                fixed.add(sec)
    want = w16(ref, PROG_STAMP)
    if ld.stamps(img)[1][1] == want:
        return None
    changed = changed_sectors(img, ref)
    cand = [s for s in changed if s in CRC_FILL and s not in fixed] or \
           [s for s in CRC_FILL if s not in fixed] or [0x30000]
    fo = CRC_FILL[cand[0]]
    crc = lambda x: (img.__setitem__(slice(fo, fo + 2), x.to_bytes(2, "little")), ld.stamps(img)[1][1])[1]
    base = crc(0)
    cols = [crc(1 << i) ^ base for i in range(16)]   # linear part: crc(x) = base ^ sum(cols[i] for set bits)
    target = want ^ base
    # Gaussian elimination over GF(2): find x with sum x_i * cols[i] = target
    rows = [(cols[i], 1 << i) for i in range(16)]
    basis = []                                       # (pivot value, combination)
    for v, c in rows:
        for bv, bc in basis:
            if v ^ bv < v:
                v, c = v ^ bv, c ^ bc
        if v:
            basis.append((v, c))
            basis.sort(reverse=True)
    x, t = 0, target
    for bv, bc in basis:
        if t ^ bv < t:
            t, x = t ^ bv, x ^ bc
    assert t == 0, "CRC fill: no solution"
    assert crc(x) == want
    return fo


def describe(img, ref):
    """Short human summary of how img differs from ref (calibration bytes, program sectors)."""
    cal = sum(1 for a in range(0x8000, 0xFFF0) if img[a] != ref[a])
    secs = changed_sectors(img, ref)
    return "%d calibration bytes, program sectors %s" % (cal, ", ".join("0x%05X" % s for s in secs) or "none")
