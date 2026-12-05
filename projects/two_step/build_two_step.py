"""Build an E3 (S110140023A) image with a two-step launch limiter, for bench testing only. Nothing is flashed.

The stock code already has a second rev limit (cal 0x2C60) selected by flag FD4A.12, which `vss_pulse_monitor`
0x13C49E sets when option cal 0x0137 bit 7 = 1, the trigger bit FD68.1 = 1 and the car is stopped
(vss_nv_ratio E2B0 > cal 0x2233, or a VSS fault). This script switches that path on and recalibrates it
(README.md §2-§3):

  cal 0x0137 |= 0x80            option bit on
  cal 0x2C60  = launch rpm      second limit (word, rpm)
  cal 0x2233/0x2234 = 0xFE      set and keep only while E2B0 = 0xFF (stopped / crawling)
  cal 0x05B8 <- cal 0x0199      spark map used under FD4A.12 (stock: 7-22 deg ATDC) = the normal base map - retard
  cal 0x1500 <- cal 0x14EC      full-load lambda curve under FD4A.12 = the normal one
  cal 0x098B <- cal 0x0977      full-load threshold curve under FD4A.12 = the normal one
  --trigger wot: prog 0x13C55E  bmov FD68.1,FDB8.5 (input P2.5) -> bmov FD68.1,FD68.6 (full throttle)
  --cut spark: the factory spark-cut test block in both coil ISRs (0x114EDA, 0x115488, 88 bytes each) becomes
               "skip this spark if FD4A.12 and RPM E468 > cal word 0x2900"; cal 0x2900 = launch rpm and the fuel
               limit cal 0x2C60 = launch rpm + --fuel-margin as a backstop (README.md §5)

then recomputes the calibration CRC stamp (descriptor cal 0x77F0) and, if code changed, the program stamp
(0x110010). Both stamps of the input are checked first, so a wrong or modified base image is refused.

Run: python3 -I projects/two_step/build_two_step.py --in <car read> --out <output image> [--rpm 3500]
     [--trigger p25|wot] [--retard DEG] [--cut fuel|spark] [--fuel-margin RPM]
"""
import argparse, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DEFAULT_IN = os.path.join(ROOT, 'firmware', 'extracted', 'logan16_S110140023A_E3_full.bin')
CAL = 0x8000                     # file offset of cal 0x0000
PROG_STAMP, CAL_DESC = 0x10010, CAL + 0x77F0
PROG_INIT, CAL_INIT = 0x10070, CAL + 0x005A
PROG_RANGES = ((0x10210, 0x2FFFC), (0x30000, 0x40000))   # 0x110210-0x12FFFB, 0x130000-0x13FFFF (end exclusive)
TRIGGER_AT = 0x3C55E             # prog 0x13C55E in vss_pulse_monitor
TRIGGER = {'p25': bytes.fromhex('4a5c3451'),   # bmov 0xfd68.1, 0xfdb8.5  (debounced P2.5, stock)
           'wot': bytes.fromhex('4a343461')}   # bmov 0xfd68.1, 0xfd68.6  (full-throttle flag)
SPARK_CUT_RPM = CAL + 0x2900    # cal word, read only by the two coil ISRs
# coil ISR test blocks: (file offset, stock 88 bytes, replacement). Replacement, coil A (coil B: CC2/0xF95A, r8/0x4628,
# FD5E.3, skip state 0x1158F6; same relative jumps):
#   jnb   0xfd4a.0xc, done        9A 25 2A C0   launch flag FD4A.12 off -> normal spark
#   exts  #0x10, #1               D7 00 10 00
#   mov   r0, 0xa900              F2 F0 00 A9   r0 = cal word 0x2900 (spark-cut rpm)
#   cmp   r0, 0xe468              42 F0 68 E4   RPM
#   jmpr  cc_NC, done             9D 23         RPM <= limit -> normal spark
#   cmp   CC1, 0xf94c / jmpr cc_NE, done          (stock: only at the anchor-tooth event ...)
#   cmp   r7, 0x461a  / jmpr cc_NE, done          (... and in state 0)
#   bset  0xfd5e.0x2 ; jmpa cc_UC, 0x115348       (stock skip path: no dwell, no spark this cycle)
#   nop x 26                                      (dead)
#   done = 0x114F32 (stock: bclr 0xfd5e.0x2, normal spark)
_NOPS = 'cc00' * 26
SPARK_CUT = (
    (0x14EDA,
     'd7001000f3f000a92d2742414cf93d2442f71a463d21d7001000f3f001a92d10258f5af7d7001000f3f002a943f05af7ed06e100f7f05af7'
     '2f2fea004853 0d0cc2f05bf7258f5bf7d7101000f40003a93d032f2fea004853',
     '9a252ac0d7001000f2f000a942f068e49d2342414cf93d2042f71a463d1d2f2fea004853' + _NOPS),
    (0x15488,
     'd7001000f3f000a92d2742425af93d2442f828463d21d7001000f3f001a92d10258f5af7d7001000f3f002a943f05af7ed06e100f7f05af7'
     '3f2fea00f6580d0cc2f05bf7258f5bf7d7101000f40003a93d033f2fea00f658',
     '9a252ac0d7001000f2f000a942f068e49d2342425af93d2042f828463d1d3f2fea00f658' + _NOPS),
)
SPARK_CUT = tuple((o, bytes.fromhex(a.replace(' ', '')), bytes.fromhex(b)) for o, a, b in SPARK_CUT)
COPIES = ((0x0199, 0x05B8, 180), (0x14EC, 0x1500, 20), (0x0977, 0x098B, 20))   # (from, to, bytes)


def crc16_a001(data, c):
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def stamps(img):
    """(computed program CRC, computed calibration CRC) of an image"""
    p = crc16_a001(b''.join(img[s:e] for s, e in PROG_RANGES), int.from_bytes(img[PROG_INIT:PROG_INIT + 2], 'little'))
    lo, hi = (int.from_bytes(img[CAL_DESC + o:CAL_DESC + o + 4], 'little') - 0x100000 for o in (4, 8))
    c = crc16_a001(img[lo:hi + 1], int.from_bytes(img[CAL_INIT:CAL_INIT + 2], 'little'))
    return p, c


def word(img, o):
    return int.from_bytes(img[o:o + 2], 'little')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--in', dest='inp', default=DEFAULT_IN, help='256 KB E3 image (use the read of the car\'s own ECU)')
    ap.add_argument('--out', required=True)
    ap.add_argument('--rpm', type=int, default=3500, help='launch limit, rpm (default 3500)')
    ap.add_argument('--trigger', choices=TRIGGER, default='p25',
                    help='p25 = switch on input P2.5 (calibration only); wot = full throttle, no wiring (code patch)')
    ap.add_argument('--retard', type=float, default=0.0,
                    help='degrees taken off the copied spark map while the launch limit is active (default 0)')
    ap.add_argument('--cut', choices=('fuel', 'spark'), default='fuel',
                    help='fuel = stock fuel-cut limiter (default); spark = skip sparks above --rpm, fuel cut as backstop')
    ap.add_argument('--fuel-margin', type=int, default=250,
                    help='--cut spark: fuel-cut backstop this many rpm above the spark-cut limit (default 250)')
    a = ap.parse_args()

    img = bytearray(open(a.inp, 'rb').read())
    if len(img) != 0x40000:
        sys.exit(f'{a.inp}: {len(img)} bytes, expected 262144')
    if img.find(b'S110140023A') < 0:
        sys.exit('software id S110140023A not found: this script is for E3 only')
    p, c = stamps(img)
    if p != word(img, PROG_STAMP) or c != word(img, CAL_DESC):
        sys.exit(f'input stamps do not verify (program {p:04X}/{word(img, PROG_STAMP):04X}, calibration '
                 f'{c:04X}/{word(img, CAL_DESC):04X}): not a consistent E3 image, refusing')
    if bytes(img[TRIGGER_AT:TRIGGER_AT + 4]) not in TRIGGER.values():
        sys.exit(f'unexpected code at prog 0x13C55E: {img[TRIGGER_AT:TRIGGER_AT + 4].hex()}')
    for o, stock, new in SPARK_CUT:
        if bytes(img[o:o + len(stock)]) not in (stock, new):
            sys.exit(f'unexpected code at prog 0x{o + 0x100000:06X} (coil ISR spark-cut block)')
    if img[CAL + 0x0137] & 0x80:
        print('note: cal 0x0137 bit 7 is already set in the input')
    fuel_rpm = a.rpm + (a.fuel_margin if a.cut == 'spark' else 0)
    if not 1000 <= a.rpm <= fuel_rpm <= word(img, CAL + 0x2C62):
        sys.exit(f'--rpm {a.rpm} / fuel limit {fuel_rpm}: must be 1000..main limit {word(img, CAL + 0x2C62)}')
    n = round(a.retard / 0.375)
    if not 0 <= n <= 40:
        sys.exit('--retard: 0..15 degrees')

    old = bytes(img)
    img[CAL + 0x0137] |= 0x80
    img[CAL + 0x2C60:CAL + 0x2C62] = fuel_rpm.to_bytes(2, 'little')
    img[CAL + 0x2233] = img[CAL + 0x2234] = 0xFE
    for src, dst, ln in COPIES:
        img[CAL + dst:CAL + dst + ln] = img[CAL + src:CAL + src + ln]
    if n:
        for o in range(CAL + 0x05B8, CAL + 0x05B8 + 180):
            img[o] = max(0, img[o] - n)
    img[TRIGGER_AT:TRIGGER_AT + 4] = TRIGGER[a.trigger]
    for o, stock, new in SPARK_CUT:
        img[o:o + len(stock)] = new if a.cut == 'spark' else stock
    img[SPARK_CUT_RPM:SPARK_CUT_RPM + 2] = (a.rpm if a.cut == 'spark' else 0).to_bytes(2, 'little')

    p, c = stamps(img)
    img[CAL_DESC:CAL_DESC + 2] = c.to_bytes(2, 'little')
    img[PROG_STAMP:PROG_STAMP + 2] = p.to_bytes(2, 'little')
    assert stamps(img) == (word(img, PROG_STAMP), word(img, CAL_DESC))

    diff = [o for o in range(len(img)) if img[o] != old[o]]
    runs = []
    for o in diff:
        if runs and o == runs[-1][1] + 1:
            runs[-1][1] = o
        else:
            runs.append([o, o])
    with open(a.out, 'wb') as f:
        f.write(img)
    cut = f'spark cut above {a.rpm} rpm, fuel cut above {fuel_rpm} rpm' if a.cut == 'spark' else f'fuel cut above {a.rpm} rpm'
    print(f'{a.out}: {cut}, trigger {a.trigger}, spark map 0x05B8 = 0x0199 - {n * 0.375:g} deg')
    print(f'stamps: program {p:04X}, calibration {c:04X}; {len(diff)} bytes changed in {len(runs)} runs:')
    for s, e in runs:
        where = f'cal 0x{s - CAL:04X}' if CAL <= s < 0x10000 else f'prog 0x{s + 0x100000:06X}'
        print(f'  file 0x{s:05X}-0x{e:05X} ({where}, {e - s + 1} B): {old[s:e + 1][:8].hex(" ")} -> '
              f'{img[s:e + 1][:8].hex(" ")}{" ..." if e - s >= 8 else ""}')


if __name__ == '__main__':
    main()
