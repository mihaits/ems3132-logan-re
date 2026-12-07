"""Build a nitrous ignition-retard image for the owner's car (E2 code S110140011A + calibration 8200483739).
For bench testing only. Nothing is flashed.

`ign_final_advance` 0x12B8B4 builds each cylinder's advance in r9 (base/mode sum E380 minus the knock retard E12C)
and clamps it to 0..255 at 0x12B96A before storing E0FB..E0FE. The 22 bytes 0x12B954-0x12B969 just before the clamp
implement the fixed-advance override of cal 0x0353 bits 0+1 (r9 = MAP byte E26F), dead in this calibration
(cal 0x0353 = 0). This script replaces them with "if armed: r9 -= cal byte 0x0D1F" (PATCH_RETARD.md §1-§2):

  --arm pin18|adc14|adc15   variant B: r4 = ADC word & 0x3FF (pin 18 = ch10 0xF984; spare ch14 0xF97C, ch15 0xF97A),
                            armed while r4 >= --volts (default 4.10 V)
  --arm p27                 variant A: jnb FDB6.7 (debounced, inverted P2.7): armed while the pin is pulled low
  --arm p27raw              variant A: jnb P2.7 (0xFFC0.7, raw): armed while the pin is high
  cal 0x0D1F = N            retard in 0.375 deg steps (--retard DEG, default 6.0 = N 16). cal 0x0D1F..0x0D22 are
                            per-cylinder offsets read only when cal 0x0350 bits 4, 3, 2 are set; cal 0x0350 = 0.

then recomputes the program CRC stamp (0x110010) and the calibration CRC stamp (descriptor cal 0x7FE0).

Safety checks (same rules as projects/two_step/build_two_step.py):
  * the CRC layout (pointer table 0x11043A.., program segment table 0x110012.., calibration descriptor cal 0x7FE0)
    must be exactly E2's; the program stamp must verify;
  * only a stock input is accepted: the 22 bytes at 0x12B954 must be E2's, cal 0x0D1F..0x0D22 = 0, cal 0x0350 = 0,
    cal 0x0353 = 0;
  * every byte the script changes (except the two stamp words) and every precondition byte must have been read in
    the car's K-line dump (--dump, .map next to it) and be equal there; otherwise it refuses;
  * the default input is the car's level-1 read (projects/dumper_flasher/l1_read.py): calibration and program complete,
    both stamps verify; its boot block and EEPROM emulation (file 0x0000-0x7FFF) are blank, so the output may only
    be written to cal + program (the JSON's write_regions), never as a whole-chip image;
  * an input whose calibration stamp does not verify (the reconstructed stand-in image) is refused unless
    --reconstructed is given; the output then gets the suffix _NOT_FLASHABLE and a banner, because its calibration
    tail cal 0x2E00-0x7FFF is E2's, not the car's.

Run: python3 -I projects/nitrous/build_nitrous.py --out <image> [--in <full read>] [--reconstructed]
     [--arm pin18|adc14|adc15|p27|p27raw] [--volts 4.10] [--retard DEG] [--dump <car dump>]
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

PATCH_AT = 0x2B954               # prog 0x12B954..0x12B969 in ign_final_advance 0x12B8B4
CLAMP = 0x12B96A                 # cmp r9,#0xff (start of the 0..255 clamp)
STOCK = bytes.fromhex('c2f45303 6841 2d07 c2f45303 6842 2d03 f3f86fe2 c089'.replace(' ', ''))
# stock: movbz r4,0x353; and r4,#1; jmpr cc_Z,+7; movbz r4,0x353; and r4,#2; jmpr cc_Z,+3; movb RL4,0xe26f; movbz r9,RL4
N_AT = CAL + 0x0D1F              # ign_spare_cyl_offsets[0]
PRECOND = ((CAL + 0x0D1F, b'\0\0\0\0', 'cal 0x0D1F..0x0D22 per-cylinder offsets = 0 (spare)'),
           (CAL + 0x0350, b'\0', 'cal 0x0350 = 0: ign_final_advance never reads cal 0x0D1F..0x0D22'),
           (CAL + 0x0353, b'\0', 'cal 0x0353 = 0: fixed-advance override dead; bit 0 also gates 4 other functions'))
MOVBZ_N = bytes.fromhex('c2f41f0d')    # movbz r4, 0x0D1F   (DPP0 = calibration page, as `movbz r4,0x353`)
SUB = bytes.fromhex('2094')            # sub r9, r4         (as 0x12B952)
NOP = bytes.fromhex('cc00')
ADC = {'pin18': (0xF984, 'ADC ch10 = pin 18 (A/C pressure)'),     # ch n at 0xF998 - 2n (sensors_idle_ac.md §1.1)
       'adc14': (0xF97C, 'ADC ch14 (no reader in the code; connector pin unknown)'),
       'adc15': (0xF97A, 'ADC ch15 (no reader in the code; connector pin unknown)')}
BITS = {'p27': (0x5B, 7, 'FDB6.7 (debounced P2.7, inverted): armed while the pin is pulled low'),
        'p27raw': (0xE0, 7, 'P2.7 raw (0xFFC0.7): armed while the pin is high')}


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


def rel(at, target):
    """jmpr/jnb displacement byte: words from the end of the instruction at `at` (prog address, 2- or 4-byte insn)"""
    d = (target - at) // 2
    assert (target - at) % 2 == 0 and -128 <= d <= 127
    return d & 0xFF


def code(arm, volts):
    """22 replacement bytes for prog 0x12B954 and a listing"""
    a = PATCH_AT + 0x100000
    if arm in ADC:
        ram, _ = ADC[arm]
        t = round(volts / 5.0 * 1023)
        cmp_end = a + 14                                             # after mov(4) and(4) cmp(4) jmpr(2)
        ins = [(bytes.fromhex('f2f4') + ram.to_bytes(2, 'little'), f'mov  r4, 0x{ram:04X}'),
               (bytes.fromhex('66f4ff03'), 'and  r4, #0x03FF'),
               (bytes.fromhex('46f4') + t.to_bytes(2, 'little'), f'cmp  r4, #0x{t:04X}       ; {volts:.2f} V'),
               (bytes([0x8D, rel(cmp_end, CLAMP)]), f'jmpr cc_ULT, 0x{CLAMP:06X}  ; below: no retard'),
               (MOVBZ_N, 'movbz r4, 0x0D1F         ; N'),
               (SUB, 'sub  r9, r4'),
               (NOP, 'nop')]
    else:
        bit_off, bit, _ = BITS[arm]
        ins = [(bytes([0x9A, bit_off, rel(a + 4, CLAMP), bit << 4]),
                f'jnb  0x{(0xFD00 + 2 * bit_off) if bit_off < 0x80 else (0xFF00 + 2 * (bit_off - 0x80)):04X}.{bit}, '
                f'0x{CLAMP:06X}'),
               (MOVBZ_N, 'movbz r4, 0x0D1F         ; N'),
               (SUB, 'sub  r9, r4'),
               (bytes([0x0D, rel(a + 12, CLAMP)]), f'jmpr cc_UC, 0x{CLAMP:06X}')]
        ins += [(NOP, 'nop')] * 5
    out, lst, pc = b'', [], a
    for b, txt in ins:
        lst.append(f'{pc:06x}: {b.hex(" "):<12} {txt}')
        out += b
        pc += len(b)
    assert len(out) == len(STOCK) and pc == CLAMP, (len(out), hex(pc))
    return out, lst


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--in', dest='inp', default=DEFAULT_IN,
                    help='256 KB image of the car (default: the level-1 boot read, cal + program complete and stamp-verified)')
    ap.add_argument('--out', required=True, help='output image; the patch list is written next to it (<out>_patches, JSON)')
    ap.add_argument('--reconstructed', action='store_true',
                    help='accept an input whose calibration stamp does not verify (the reconstructed stand-in); '
                         'the output is marked NOT FLASHABLE')
    ap.add_argument('--dump', default=DEFAULT_DUMP, help='K-line dump of the car (.bin, with .map next to it)')
    ap.add_argument('--arm', choices=list(ADC) + list(BITS), default='pin18',
                    help='arming input (default pin18: ADC ch10 read in the patch, relay to 4.3-4.5 V)')
    ap.add_argument('--volts', type=float, default=4.10,
                    help='ADC arms: threshold in volts (default 4.10; pin 18 must stay inside 0.15-4.75 V)')
    ap.add_argument('--retard', type=float, default=6.0,
                    help='retard while armed, degrees, 0.375 deg steps (default 6.0 = N 16; PATCH_RETARD.md §5)')
    a = ap.parse_args()

    # ---- input identity and CRC layout
    img = bytearray(open(a.inp, 'rb').read())
    if len(img) != 0x40000:
        sys.exit(f'{a.inp}: {len(img)} bytes, expected 262144')
    if img.find(SW_ID) < 0 and word(img, PROG_STAMP) != E2_PROG_STAMP:   # the id string sits in the boot block
        sys.exit('software id S110140011A not found and program stamp is not E2\'s 0x2FBA: E2 code only')
    boot_blank = bytes(img[:CAL]) == b'\xff' * CAL     # level-1 read: boot block + EEPROM emulation not readable
    if img[CAL_ID_AT:CAL_ID_AT + len(CAL_ID)] != CAL_ID:
        sys.exit('calibration id 8200483739 not found at cal 0x237C: this script is for the owner\'s car only')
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
                  'E2\'s tail. Read the whole ECU (flashing tool or bench) and rebuild from that read.')

    # ---- options
    n = round(a.retard / 0.375)
    if not 1 <= n <= 40:
        sys.exit('--retard: 0.375..15 degrees')
    if a.arm in ADC and not 0.5 <= a.volts <= 4.7:
        sys.exit('--volts: 0.5..4.7 V (pin 18 fault limits are 0.15 / 4.75 V)')
    if a.arm == 'pin18' and a.volts < 3.9:
        print('note: with pin 18 below the stock compressor cut (3.86 V) the A/C logic may see normal pressures')

    # ---- stock check (only stock is accepted: build from an unmodified read)
    if bytes(img[PATCH_AT:PATCH_AT + len(STOCK)]) != STOCK:
        sys.exit(f'unexpected code at prog 0x12B954: {img[PATCH_AT:PATCH_AT + len(STOCK)].hex()} (not stock E2)')
    for o, val, meaning in PRECOND:
        if bytes(img[o:o + len(val)]) != val:
            sys.exit(f'precondition failed: {meaning} (input {img[o:o + len(val)].hex()})')

    # ---- patch plan: (file offset, new bytes, meaning)
    new_code, listing = code(a.arm, a.volts)
    arm_txt = ADC[a.arm][1] + f' >= {a.volts:.2f} V' if a.arm in ADC else BITS[a.arm][2]
    plan = [(PATCH_AT, new_code, f'ign_final_advance: r9 -= cal 0x0D1F while armed ({arm_txt}); replaces the dead '
                                 'cal 0x0353 fixed-advance override'),
            (N_AT, bytes([n]), f'N = {n} = {n * 0.375:g} deg retard (cal 0x0D1F, spare per-cylinder offset [0])')]

    # ---- check every changed byte and every precondition byte against the car dump
    dump = open(a.dump, 'rb').read()
    rmap = open(os.path.splitext(a.dump)[0] + '.map', 'rb').read()
    if len(dump) != 0x40000 or len(rmap) != 0x20000:
        sys.exit(f'{a.dump}: unexpected dump/map size')
    check = set(range(PATCH_AT, PATCH_AT + len(STOCK)))
    for o, val, _ in PRECOND:
        check.update(range(o, o + len(val)))
    bad_unread = sorted(o for o in check if not rmap[o // 2])
    bad_diff = sorted(o for o in check if rmap[o // 2] and dump[o] != img[o])
    if bad_unread or bad_diff:
        for o in bad_unread[:10]:
            print(f'  not read in the car dump: file 0x{o:05X} ({where(o)})')
        for o in bad_diff[:10]:
            print(f'  differs from the car dump: file 0x{o:05X} ({where(o)}) input {img[o]:02X}, car {dump[o]:02X}')
        sys.exit(f'{len(bad_unread)} patched/precondition bytes not read, {len(bad_diff)} different from the car: '
                 'refusing')

    # ---- apply, restamp
    old = bytes(img)
    for o, new, _ in plan:
        img[o:o + len(new)] = new
    p2, c2 = stamps(img)
    img[PROG_STAMP:PROG_STAMP + 2] = p2.to_bytes(2, 'little')
    img[CAL_DESC:CAL_DESC + 2] = c2.to_bytes(2, 'little')
    assert stamps(img) == (word(img, PROG_STAMP), word(img, CAL_DESC))
    plan += [(PROG_STAMP, img[PROG_STAMP:PROG_STAMP + 2], 'program CRC stamp (CRC-16/A001, init word 0x110070, '
              '0x110210-0x13FFFF), recomputed'),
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
        json.dump({'tool': 'projects/nitrous/build_nitrous.py', 'target': 'E2 code S110140011A + cal 8200483739',
                   'input': os.path.abspath(a.inp), 'output': os.path.abspath(out), 'flashable': not not_flashable,
                   'not_flashable_reason': reason, 'write_regions': regions,
                   'options': {'arm': a.arm, 'volts': a.volts if a.arm in ADC else None, 'n': n,
                               'retard_deg': n * 0.375},
                   'code_listing': listing,
                   'input_stamps': {'program': f'{p:04X}', 'program_ok': p_ok, 'calibration': f'{c:04X}',
                                    'calibration_ok': c_ok},
                   'output_stamps': {'program': f'{p2:04X}', 'calibration': f'{c2:04X}'},
                   'checked_against_dump': os.path.abspath(a.dump), 'patches': patches}, f, indent=1)

    if regions:
        print(f'write: {regions}')
    if not_flashable:
        bar = '!' * 100
        print(f'{bar}\n!!  NOT FLASHABLE: {reason}\n{bar}')
    print(f'{out}: retard {n * 0.375:g} deg (N {n}) while armed by {arm_txt}')
    print(f'input stamps: program {p:04X} ok, calibration {c:04X} {"ok" if c_ok else "DOES NOT VERIFY"}; '
          f'output stamps: program {p2:04X}, calibration {c2:04X}')
    print(f'{len(check)} patched/precondition bytes checked against {os.path.basename(a.dump)}: all read, all equal')
    print('code at 0x12B954 (verify on the patched image: python3 -I re/tools/q.py --ver e2 fn 12b8b4 asm):')
    for line in listing:
        print('  ' + line)
    print(f'patch list ({len(patches)} entries, {sum(x["bytes"] for x in patches)} bytes) -> {js}')
    for x in patches:
        o, nw = x['old'], x['new']
        cut8 = lambda h: ' '.join(h[i:i + 2] for i in range(0, min(len(h), 16), 2)) + (' ...' if len(h) > 16 else '')
        print(f'  {x["address"]:<16} {x["bytes"]:>3} B  {cut8(o):<28} -> {cut8(nw):<28} {x["meaning"]}')


if __name__ == '__main__':
    main()
