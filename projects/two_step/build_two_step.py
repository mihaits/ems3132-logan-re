"""Build a two-step launch limiter image for the owner's car (E2 code S110140011A + calibration 8200483739).
For bench testing only. Nothing is flashed.

The stock E2 code already has a second rev limit (cal word 0x2742, 5500 rpm) selected by flag FD50.0, which
`vss_pulse_monitor` 0x13B95C (4 ms task) sets when option cal 0x033A bit 7 = 1, the trigger bit FD6C.1 = 1
(copied from the debounced input P2.5, FDB6.5) and the car is stopped (N/V ratio E282 > cal 0x22ED, or VSS fault
FD90.7). This script switches that path on and recalibrates it (README.md §2-§3):

  cal 0x033A |= 0x80            option bit on
  cal 0x2742  = launch rpm      second limit (word, rpm), read by fuel_cut_logic 0x129A26 at 0x129CAC
  cal 0x22ED/0x22EE = 0xFE      set and keep only while E282 = 0xFF (stopped / no VSS pulses)
  cal 0x07BB <- cal 0x039C      base spark map used under FD50.0 (stock: 1..42 raw = 7..22 deg ATDC) = the car's
                                normal base map - --retard
  cal 0x0B8E <- cal 0x0B7A      full-load threshold curve under FD50.0 (stock: all 0) = the normal one
  cal 0x15C2 <- cal 0x15AE      full-load lambda curve under FD50.0 (stock: all 0) = the normal one
  --trigger wot: prog 0x13BA1C  bmov FD6C.1,FDB6.5 (input P2.5) -> bmov FD6C.1,FD6C.6 (wide-open throttle)
  --cut spark: the factory spark-cut test block in both coil ISRs (0x114EF0, 0x11549C, 88 bytes each) becomes
               "skip this coil cycle if FD50.0 and RPM E438 > cal word 0x23E2"; cal 0x23E2 = launch rpm and the
               fuel limit cal 0x2742 = launch rpm + --fuel-margin as a backstop (README.md §5)

then recomputes the calibration CRC stamp (descriptor cal 0x7FE0). The program CRC stamp (0x110010) keeps its value:
a 2-byte CRC fill word in the patched program sector (image_tools.keep_program_stamp: 0x13FFFA for --trigger wot)
absorbs the change, so the flasher erases only that sector. --restamp-program recomputes the stamp instead (sector
0x10000 then changes too).

Safety checks:
  * the CRC layout (pointer table 0x11043A.., program segment table 0x110012.., calibration descriptor cal 0x7FE0)
    must be exactly E2's;
  * every byte the script changes (except the two stamp words), and every byte it copies from, must have been read
    in the car's K-line dump (--dump, .map next to it) and be equal there; otherwise it refuses;
  * a complete, stamp-consistent read (both stamps verify) builds normally;
  * the default input is the car's level-1 read (projects/dumper_flasher/l1_read.py): calibration and program complete,
    both stamps verify; its boot block and EEPROM emulation (file 0x0000-0x7FFF) are blank, so the output may only
    be written to cal + program (the JSON's write_regions), never as a whole-chip image;
  * an input whose calibration stamp does not verify (the reconstructed stand-in image) is refused unless
    --reconstructed is given; the output then gets the suffix _NOT_FLASHABLE and a banner, because its calibration
    tail cal 0x2E00-0x7FFF is E2's, not the car's.

Run: python3 -I projects/two_step/build_two_step.py --out <image> [--in <full read>] [--reconstructed]
     [--rpm 3500] [--trigger p25|wot] [--retard DEG] [--cut fuel|spark] [--fuel-margin RPM] [--dump <car dump>]
"""
import argparse, json, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DUMPS = os.path.join(ROOT, 'projects', 'dumper_flasher', 'dumps')
DEFAULT_IN = os.path.join(DUMPS, 'car_8200483739_l1full.bin')   # level-1 read: cal + program complete, no boot/EEPROM
DEFAULT_DUMP = os.path.join(DUMPS, 'car_8200483739.bin')
CAL = 0x8000                     # file offset of cal 0x0000
SW_ID, CAL_ID, CAL_ID_AT = b'S110140011A', b'8200483739', CAL + 0x237C
E2_PROG_STAMP = 0x2FBA           # program CRC stamp of the E2 code (identity when the boot block is absent)

# CRC layout, E2 (re/e2/ERRATA.md rows 17, 18, 143; recomputed on the E2 image: program 0x2FBA, calibration 0xF5FF)
CRC_PTRS = {0x1043A: 0x110010, 0x1043E: 0x110070, 0x1045E: 0x10FFE0, 0x10462: 0x10805A}   # file offset: pointer
PROG_STAMP, PROG_INIT = 0x10010, 0x10070
PROG_TABLE = bytes.fromhex('0300' '10021100ffff1100' '00001200ffff1200' '00001300ffff1300')   # at 0x110012
CAL_DESC, CAL_INIT = CAL + 0x7FE0, CAL + 0x005A
CAL_DESC_TAIL = bytes.fromhex('0100' '5e801000' 'cfff1000')   # {CRC, 1, 0x10805E, 0x10FFCF}

MAIN_LIMIT = CAL + 0x2744        # word, rpm: normal limit (6000 in the car)
OPTION, ALT_LIMIT = CAL + 0x033A, CAL + 0x2742
RATIO_SET, RATIO_KEEP = CAL + 0x22ED, CAL + 0x22EE
COPIES = (  # (from, to, bytes, meaning)
    (0x039C, 0x07BB, 180, 'base spark map under FD50.0 = normal base map 0x039C'),
    (0x0B7A, 0x0B8E, 20, 'full-load threshold curve under FD50.0 = normal curve 0x0B7A'),
    (0x15AE, 0x15C2, 20, 'full-load lambda curve under FD50.0 = normal curve 0x15AE'),
)
TRIGGER_AT = 0x3BA1C             # prog 0x13BA1C in vss_pulse_monitor
TRIGGER = {'p25': bytes.fromhex('4a5b3651'),   # bmov 0xfd6c.1, 0xfdb6.5  (debounced P2.5, stock)
           'wot': bytes.fromhex('4a363661')}   # bmov 0xfd6c.1, 0xfd6c.6  (wide-open-throttle flag)
SPARK_CUT_RPM = CAL + 0x23E2     # cal word, read only by the two coil-ISR test blocks
# Coil ISR test blocks: (file offset, stock 88 bytes, replacement). Replacement, coil A (coil B: CC2 0xFE84 / 0xF93E,
# r8 / 0x4628, FD62.14, skip state 0x115908; same relative jumps):
#   jnb   0xfd50.0x0, done        9A 28 2A 00   launch flag FD50.0 off -> normal spark
#   exts  #0x10, #1               D7 00 10 00
#   mov   r0, 0xa3e2              F2 F0 E2 A3   r0 = cal word 0x23E2 (spark-cut rpm)
#   cmp   r0, 0xe438              42 F0 38 E4   RPM
#   jmpr  cc_NC, done             9D 23         RPM <= limit -> normal spark
#   cmp   CC1, 0xf930 / jmpr cc_NE, done          (stock: only at the anchor-tooth event ...)
#   cmp   r7, 0x461a  / jmpr cc_NE, done          (... and in state 0)
#   bset  0xfd62.0xd ; jmpa cc_UC, 0x11535c       (stock skip path: no dwell, no spark this cycle)
#   nop x 26                                      (dead)
#   done = 0x114F48 (stock: bclr 0xfd62.0xd, normal spark)
_NOPS = 'cc00' * 26
SPARK_CUT = (
    (0x14EF0, 'A',
     'd7001000f3f0e2a32d27424130f93d2442f71a463d21d7001000f3f0e3a32d10258f5af7d7001000f3f0e4a343f05af7ed06e100f7f05af7'
     'df31ea005c530d0cc2f05bf7258f5bf7d7101000f400e5a33d03df31ea005c53',
     '9a282a00d7001000f2f0e2a342f038e49d23424130f93d2042f71a463d1ddf31ea005c53' + _NOPS),
    (0x1549C, 'B',
     'd7001000f3f0e2a32d2742423ef93d2442f828463d21d7001000f3f0e3a32d10258f5af7d7001000f3f0e4a343f05af7ed06e100f7f05af7'
     'ef31ea0008590d0cc2f05bf7258f5bf7d7101000f400e5a33d03ef31ea000859',
     '9a282a00d7001000f2f0e2a342f038e49d2342423ef93d2042f828463d1def31ea000859' + _NOPS),
)
SPARK_CUT = tuple((o, c, bytes.fromhex(a), bytes.fromhex(b)) for o, c, a, b in SPARK_CUT)
assert all(len(a) == len(b) == 88 for _, _, a, b in SPARK_CUT)


def crc16_a001(data, c):
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def word(img, o):
    return int.from_bytes(img[o:o + 2], 'little')


def dword(img, o):
    return int.from_bytes(img[o:o + 4], 'little')


def stamps(img):
    """(computed program CRC, computed calibration CRC) of an image, from its own E2 tables"""
    n = word(img, PROG_STAMP + 2)
    rng = [(dword(img, PROG_STAMP + 4 + 8 * i) - 0x100000, dword(img, PROG_STAMP + 8 + 8 * i) - 0x100000)
           for i in range(n)]
    p = crc16_a001(b''.join(img[s:e + 1] for s, e in rng), word(img, PROG_INIT))
    lo, hi = (dword(img, CAL_DESC + o) - 0x100000 for o in (4, 8))
    c = crc16_a001(img[lo:hi + 1], word(img, CAL_INIT))
    return p, c


def where(o):
    return f'cal 0x{o - CAL:04X}' if CAL <= o < 0x10000 else f'prog 0x{o + 0x100000:06X}'


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--in', dest='inp', default=DEFAULT_IN,
                    help='256 KB image of the car (default: the level-1 boot read, cal + program complete and stamp-verified)')
    ap.add_argument('--out', required=True, help='output image; the patch list is written next to it (<out>_patches, JSON)')
    ap.add_argument('--reconstructed', action='store_true',
                    help='accept an input whose calibration stamp does not verify (the reconstructed stand-in); '
                         'the output is marked NOT FLASHABLE')
    ap.add_argument('--dump', default=DEFAULT_DUMP, help='K-line dump of the car (.bin, with .map next to it)')
    ap.add_argument('--rpm', type=int, default=3500, help='launch limit, rpm (default 3500)')
    ap.add_argument('--trigger', choices=TRIGGER, default='p25',
                    help='p25 = switch on input P2.5 (calibration only); wot = wide-open throttle, no wiring (code patch)')
    ap.add_argument('--retard', type=float, default=0.0,
                    help='degrees taken off the copied spark map while the launch limit is active (default 0)')
    ap.add_argument('--cut', choices=('fuel', 'spark'), default='fuel',
                    help='fuel = stock fuel-cut limiter (default); spark = skip sparks above --rpm, fuel cut as backstop')
    ap.add_argument('--fuel-margin', type=int, default=250,
                    help='--cut spark: fuel-cut backstop this many rpm above the spark-cut limit (default 250)')
    ap.add_argument('--fill-like', metavar='IMAGE',
                    help='the image now on the car: a program sector that ends up identical to it keeps its CRC fill '
                         'word, so the flasher does not rewrite that sector')
    ap.add_argument('--restamp-program', action='store_true',
                    help='recompute the program CRC stamp instead of keeping it with a CRC fill word (sector 0x10000 '
                         'then changes as well)')
    a = ap.parse_args()

    # ---- input identity and CRC layout
    img = bytearray(open(a.inp, 'rb').read())
    if len(img) != 0x40000:
        sys.exit(f'{a.inp}: {len(img)} bytes, expected 262144')
    if img.find(SW_ID) < 0 and word(img, PROG_STAMP) != E2_PROG_STAMP:   # the id string sits in the boot block
        sys.exit('software id S110140011A not found and program stamp is not E2\'s 0x2FBA: E2 code only')
    boot_blank = bytes(img[:CAL]) == b'\xff' * CAL     # level-1 read: boot block + EEPROM emulation not readable
    if img[CAL_ID_AT:CAL_ID_AT + len(CAL_ID)] != CAL_ID:
        sys.exit(f'calibration id 8200483739 not found at cal 0x237C: this script is for the owner\'s car only')
    for o, ptr in CRC_PTRS.items():
        if dword(img, o) != ptr:
            sys.exit(f'CRC pointer at prog 0x{o + 0x100000:06X} = 0x{dword(img, o):06X}, E2 has 0x{ptr:06X}: refusing')
    if bytes(img[PROG_STAMP + 2:PROG_STAMP + 2 + len(PROG_TABLE)]) != PROG_TABLE:
        sys.exit('program CRC segment table at 0x110012 differs from E2: refusing')
    if bytes(img[CAL_DESC + 2:CAL_DESC + 12]) != CAL_DESC_TAIL:
        sys.exit('calibration CRC descriptor at cal 0x7FE0 differs from E2: refusing')
    p, c = stamps(img)
    p_ok, c_ok = p == word(img, PROG_STAMP), c == word(img, CAL_DESC)
    if not p_ok:
        sys.exit(f'program stamp does not verify (computed {p:04X}, stored {word(img, PROG_STAMP):04X}): '
                 'incomplete or modified image, refusing')
    if not c_ok and not a.reconstructed:
        sys.exit(f'calibration stamp does not verify (computed {c:04X}, stored {word(img, CAL_DESC):04X}). '
                 'This is not a complete, consistent read. For the reconstructed stand-in image, pass --reconstructed '
                 '(the output is then marked NOT FLASHABLE).')
    not_flashable = a.reconstructed
    regions = ('cal 0x108000-0x10FFFF + program 0x110000-0x13FFFF only (boot-loader write path); file 0x0000-0x7FFF '
               '(boot block, EEPROM emulation) is blank in the input and must not be written' if boot_blank else None)
    reason = None
    if not_flashable:
        reason = ('built from the reconstructed stand-in image: calibration cal 0x2E00-0x7FFF, the boot block and the '
                  'program header 0x11000E-0x1104EF are E2\'s, not read from the car; the calibration stamp covers '
                  'E2\'s tail. Use the car\'s full read instead (the default --in).')

    # ---- options
    fuel_rpm = a.rpm + (a.fuel_margin if a.cut == 'spark' else 0)
    main_limit = word(img, MAIN_LIMIT)
    if not 1000 <= a.rpm <= fuel_rpm <= main_limit:
        sys.exit(f'--rpm {a.rpm} / fuel limit {fuel_rpm}: must be 1000..main limit {main_limit} (cal 0x2744)')
    n = round(a.retard / 0.375)
    if not 0 <= n <= 40:
        sys.exit('--retard: 0..15 degrees')

    # ---- stock code check (only stock is accepted: build from an unmodified read)
    if bytes(img[TRIGGER_AT:TRIGGER_AT + 4]) != TRIGGER['p25']:
        sys.exit(f'unexpected code at prog 0x13BA1C: {img[TRIGGER_AT:TRIGGER_AT + 4].hex()} (stock 4a5b3651)')
    for o, coil, stock, _ in SPARK_CUT:
        if bytes(img[o:o + len(stock)]) != stock:
            sys.exit(f'unexpected code at prog 0x{o + 0x100000:06X} (coil {coil} ISR spark-cut test block)')

    # ---- patch plan: (file offset, new bytes, meaning)
    plan = [(OPTION, bytes([img[OPTION] | 0x80]), 'option cal 0x033A bit 7 = 1: vss_pulse_monitor drives FD50.0'),
            (ALT_LIMIT, fuel_rpm.to_bytes(2, 'little'),
             f'second rev limit under FD50.0 = {fuel_rpm} rpm (fuel cut' + (', backstop above spark cut)' if a.cut == 'spark' else ')')),
            (RATIO_SET, b'\xfe', 'set FD50.0 only while N/V ratio E282 > 0xFE (= 0xFF, stopped)'),
            (RATIO_KEEP, b'\xfe', 'clear FD50.0 as soon as E282 <= 0xFE (first valid speed reading)')]
    for src, dst, ln, meaning in COPIES:
        new = bytes(img[CAL + src:CAL + src + ln])
        if dst == 0x07BB and n:
            new = bytes(max(0, b - n) for b in new)
            meaning += f' - {n * 0.375:g} deg ({n} raw)'
        plan.append((CAL + dst, new, meaning))
    plan.append((TRIGGER_AT, TRIGGER[a.trigger],
                 'trigger FD6C.1 <- FD6C.6 (wide-open throttle) instead of FDB6.5 (P2.5)' if a.trigger == 'wot'
                 else 'trigger FD6C.1 <- FDB6.5 (P2.5), stock'))
    for o, coil, stock, new in SPARK_CUT:
        plan.append((o, new if a.cut == 'spark' else stock,
                     f'coil {coil} ISR: skip coil cycle while FD50.0 and RPM E438 > cal word 0x23E2 (launch spark cut)'))
    plan.append((SPARK_CUT_RPM, (a.rpm if a.cut == 'spark' else 0).to_bytes(2, 'little'),
                 f'spark-cut rpm = {a.rpm}' if a.cut == 'spark' else 'spark-cut rpm word = 0 (stock)'))

    # ---- check every changed byte and every copy source against the car dump
    dump = open(a.dump, 'rb').read()
    rmap = open(os.path.splitext(a.dump)[0] + '.map', 'rb').read()
    if len(dump) != 0x40000 or len(rmap) != 0x20000:
        sys.exit(f'{a.dump}: unexpected dump/map size')
    check = set()
    for o, new, _ in plan:
        check.update(o + i for i in range(len(new)) if img[o + i] != new[i])
    for src, _, ln, _ in COPIES:
        check.update(range(CAL + src, CAL + src + ln))
    bad_unread = sorted(o for o in check if not rmap[o // 2])
    bad_diff = sorted(o for o in check if rmap[o // 2] and dump[o] != img[o])
    if bad_unread or bad_diff:
        for o in bad_unread[:10]:
            print(f'  not read in the car dump: file 0x{o:05X} ({where(o)})')
        for o in bad_diff[:10]:
            print(f'  differs from the car dump: file 0x{o:05X} ({where(o)}) input {img[o]:02X}, car {dump[o]:02X}')
        sys.exit(f'{len(bad_unread)} patched/source bytes not read, {len(bad_diff)} different from the car: refusing')

    # ---- apply, restamp
    old = bytes(img)
    for o, new, _ in plan:
        img[o:o + len(new)] = new
    fill = None
    if a.restamp_program:
        p2 = stamps(img)[0]
        img[PROG_STAMP:PROG_STAMP + 2] = p2.to_bytes(2, 'little')
    else:                       # keep the stamp: a CRC fill word in the patched sector absorbs the change
        sys.path.insert(0, os.path.join(ROOT, 'projects', 'dumper_flasher'))
        import image_tools
        like = bytearray(open(a.fill_like, 'rb').read()) if a.fill_like else None
        fill = image_tools.keep_program_stamp(img, old, like)
    p2, c2 = stamps(img)
    img[CAL_DESC:CAL_DESC + 2] = c2.to_bytes(2, 'little')
    assert stamps(img) == (word(img, PROG_STAMP), word(img, CAL_DESC))
    if fill is not None:
        plan.append((fill, img[fill:fill + 2], 'program CRC fill word (erased flash nothing reads), set so the '
                     'program CRC stamp keeps its value: only the patched sector changes'))
    plan += [(PROG_STAMP, img[PROG_STAMP:PROG_STAMP + 2], 'program CRC stamp (CRC-16/A001, init word 0x110070, '
              '0x110210-0x13FFFF), ' + ('recomputed' if a.restamp_program else 'unchanged')),
             (CAL_DESC, img[CAL_DESC:CAL_DESC + 2], 'calibration CRC stamp (CRC-16/A001, init cal word 0x005A, '
              'cal 0x005E-0x7FCF), recomputed' + (' over E2\'s cal tail: not valid for the car' if not_flashable else ''))]

    patches = [{'file': f'0x{o:05X}', 'address': where(o), 'bytes': len(new), 'old': old[o:o + len(new)].hex(),
                'new': bytes(new).hex(), 'meaning': m} for o, new, m in plan if old[o:o + len(new)] != bytes(new)]
    out = a.out
    if not_flashable:
        base, ext = os.path.splitext(out)
        if not base.endswith('_NOT_FLASHABLE'):
            out = base + '_NOT_FLASHABLE' + (ext or '.bin')
    with open(out, 'wb') as f:
        f.write(img)
    js = os.path.splitext(out)[0] + '_patches' + '.json'
    with open(js, 'w') as f:
        json.dump({'tool': 'projects/two_step/build_two_step.py', 'target': 'E2 code S110140011A + cal 8200483739',
                   'input': os.path.abspath(a.inp), 'output': os.path.abspath(out), 'flashable': not not_flashable,
                   'not_flashable_reason': reason, 'write_regions': regions,
                   'options': {'rpm': a.rpm, 'fuel_limit_rpm': fuel_rpm, 'trigger': a.trigger, 'cut': a.cut,
                               'retard_deg': n * 0.375, 'fuel_margin': a.fuel_margin if a.cut == 'spark' else None},
                   'input_stamps': {'program': f'{p:04X}', 'program_ok': p_ok, 'calibration': f'{c:04X}',
                                    'calibration_ok': c_ok},
                   'output_stamps': {'program': f'{p2:04X}', 'calibration': f'{c2:04X}'},
                   'checked_against_dump': os.path.abspath(a.dump), 'patches': patches}, f, indent=1)

    if regions:
        print(f'write: {regions}')
    if not_flashable:
        bar = '!' * 100
        print(f'{bar}\n!!  NOT FLASHABLE: {reason}\n{bar}')
    cut = (f'spark cut above {a.rpm} rpm, fuel cut above {fuel_rpm} rpm' if a.cut == 'spark'
           else f'fuel cut above {a.rpm} rpm')
    print(f'{out}: {cut}, trigger {a.trigger}, spark map 0x07BB = 0x039C - {n * 0.375:g} deg')
    print(f'input stamps: program {p:04X} ok, calibration {c:04X} {"ok" if c_ok else "DOES NOT VERIFY"}; '
          f'output stamps: program {p2:04X}, calibration {c2:04X}')
    print(f'{len(check)} patched/source bytes checked against {os.path.basename(a.dump)}: all read, all equal')
    print(f'patch list ({len(patches)} entries, {sum(x["bytes"] for x in patches)} bytes) -> {js}')
    for x in patches:
        o, nw = x['old'], x['new']
        cut8 = lambda h: ' '.join(h[i:i + 2] for i in range(0, min(len(h), 16), 2)) + (' ...' if len(h) > 16 else '')
        print(f'  {x["address"]:<16} {x["bytes"]:>3} B  {cut8(o):<28} -> {cut8(nw):<28} {x["meaning"]}')


if __name__ == '__main__':
    main()
