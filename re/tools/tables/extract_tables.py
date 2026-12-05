"""Extract every map/curve the EMS3132 code reads through its lookup routines.

Input: the 256 KB flash image and the call list produced by the Ghidra script
TableRefs.java (TSV: site, function, routine, r12 source, r13 source).
Output: the JSON file named on the command line (re/<ver>/tables/tables.json), plus a summary on stdout.

Memory model (from the reset code): flash at 0x100000; DPP0=0x42, DPP1=0x44,
DPP2=0x43, DPP3=3. A 16-bit data address therefore maps to
  0x0000-0x3FFF -> flash 0x08000 + a          (calibration)
  0x4000-0x7FFF -> flash 0x10000 + a - 0x4000 (program segment)
  0x8000-0xBFFF -> flash 0x0C000 + a - 0x8000
  0xC000-0xFFFF -> RAM / SFR (system page 3)
"""
import json, re, sys

DPP = (0x42, 0x44, 0x43, 0x03)
FLASH_BASE = 0x100000
# The only row-axis state that is saved and later restored (E2 function 0x1270FA; E3 values via --restored).
RESTORED_ROW = ('w', 0x2550, '0xe43e')


def flash_off(a16):
    phys = (DPP[a16 >> 14] << 14) | (a16 & 0x3FFF)
    off = phys - FLASH_BASE
    return off if 0 <= off < 0x40000 else None


class Image:
    def __init__(self, path):
        self.d = open(path, 'rb').read()

    def b(self, a16, n):
        o = flash_off(a16)
        return list(self.d[o:o + n])

    def w(self, a16, n):
        o = flash_off(a16)
        return [int.from_bytes(self.d[o + 2 * i:o + 2 * i + 2], 'little') for i in range(n)]

    def axis(self, kind, a16):
        if kind == 'w':
            n = self.w(a16, 1)[0]
            return n, self.w(a16 + 2, n)
        n = self.b(a16, 1)[0]
        return n, self.b(a16 + 1, n)


def imm(s):
    m = re.fullmatch(r'#0x([0-9a-f]+)', s or '')
    return int(m.group(1), 16) if m else None


def extract(image_path, calls_path, extra=()):
    img = Image(image_path)
    rows = [l.rstrip('\n').split('\t') for l in open(calls_path, encoding='utf-8') if l.strip()]
    rows += [list(x) for x in extra]
    rows.sort(key=lambda r: int(r[0], 16))  # stable: extras keep file order
    tables, unresolved = {}, []
    state = {}
    for row_ in rows:
        site, func, routine, r12, r13 = row_[:5]
        r14 = row_[5] if len(row_) > 5 else '?'
        r15 = row_[6] if len(row_) > 6 else '?'
        st = state.setdefault(func, {'row': None, 'col': None})
        a = imm(r12)
        if routine == 'rowidx2d_b':
            # rows = saved RPM-axis index (no row interpolation), columns = equidistant byte axis
            cs = img.b(imm(r13), 1)[0]
            nr = img.axis(RESTORED_ROW[0], RESTORED_ROW[1])[0]
            nc = 255 // cs + 2
            data = img.b(a, nr * nc)
            t = tables.setdefault(f'{a:04x}', {
                'addr16': a, 'flash': flash_off(a), 'type': '2D', 'cell': 'byte', 'interpolated': True,
                'row_axis': {'addr16': RESTORED_ROW[1], 'flash': flash_off(RESTORED_ROW[1]), 'kind': 'w (index only)',
                             'input': RESTORED_ROW[2], 'points': img.axis('w', RESTORED_ROW[1])[1]},
                'col_axis': {'addr16': imm(r13), 'flash': flash_off(imm(r13)), 'kind': f'equidistant step {cs}',
                             'input': r14, 'points': [min(255, i * cs) for i in range(nc)]},
                'data': [data[i * nc:(i + 1) * nc] for i in range(nr)], 'sites': [site], 'functions': [func]})
            continue
        if routine in ('eq1d_b', 'eq2d_b'):
            sp = imm(r13)
            if a is None or sp is None:
                unresolved.append((site, func, routine, r12, r13, r14, r15))
                continue
            if routine == 'eq1d_b':
                step = img.b(sp, 1)[0]
                n = 255 // step + 2
                rv = [min(255, i * step) for i in range(n)]
                t = tables.setdefault(f'{a:04x}', {
                    'addr16': a, 'flash': flash_off(a), 'type': '1D', 'cell': 'byte', 'interpolated': True,
                    'row_axis': {'addr16': sp, 'flash': flash_off(sp), 'kind': f'equidistant step {step}',
                                 'input': r14, 'points': rv},
                    'col_axis': None, 'data': img.b(a, n), 'sites': [], 'functions': []})
            else:
                rs, cs = img.b(sp, 2)
                nr, nc = 255 // rs + 2, 256 // cs + 1
                data = img.b(a, nr * nc)
                t = tables.setdefault(f'{a:04x}', {
                    'addr16': a, 'flash': flash_off(a), 'type': '2D', 'cell': 'byte', 'interpolated': True,
                    'row_axis': {'addr16': sp, 'flash': flash_off(sp), 'kind': f'equidistant step {rs}',
                                 'input': r14, 'points': [min(255, i * rs) for i in range(nr)]},
                    'col_axis': {'addr16': sp + 1, 'flash': flash_off(sp + 1), 'kind': f'equidistant step {cs}',
                                 'input': r15, 'points': [min(255, i * cs) for i in range(nc)]},
                    'data': [data[i * nc:(i + 1) * nc] for i in range(nr)], 'sites': [], 'functions': []})
            t['sites'].append(site)
            if func not in t['functions']:
                t['functions'].append(func)
            continue
        if routine == 'row_restore':
            st['row'] = RESTORED_ROW
            continue
        if routine == 'row_save':
            continue
        if routine.startswith('rowaxis') or routine == 'colaxis_b':
            if a is None:
                unresolved.append((site, func, routine, r12, r13))
                st['row' if routine.startswith('rowaxis') else 'col'] = None
                continue
            kind = 'w' if routine == 'rowaxis_w' else 'b'
            if routine.startswith('rowaxis'):
                st['row'] = (kind, a, r13)
            else:
                st['col'] = ('b', a, r13)
            continue
        # data lookups
        if a is None:
            unresolved.append((site, func, routine, r12, r13))
            continue
        word = routine in ('map1d_w', 'map2d_w', 'map1d_w_noint')
        two_d = routine.startswith('map2d')
        row = st['row']
        col = st['col'] if two_d else None
        if row is None or (two_d and col is None):
            unresolved.append((site, func, routine, r12, 'axis unknown'))
            continue
        nr, rv = img.axis(row[0], row[1])
        if two_d:
            nc, cv = img.axis('b', col[1])
            data = (img.w if word else img.b)(a, nr * nc)
            grid = [data[i * nc:(i + 1) * nc] for i in range(nr)]
        else:
            data = (img.w if word else img.b)(a, nr)
            grid = data
        key = f'{a:04x}'
        t = tables.setdefault(key, {
            'addr16': a, 'flash': flash_off(a), 'type': ('2D' if two_d else '1D'),
            'cell': 'word' if word else 'byte',
            'interpolated': routine != 'map1d_w_noint',
            'row_axis': {'addr16': row[1], 'flash': flash_off(row[1]), 'kind': row[0],
                         'input': row[2], 'points': rv},
            'col_axis': ({'addr16': col[1], 'flash': flash_off(col[1]), 'input': col[2], 'points': cv}
                         if two_d else None),
            'data': grid, 'sites': [], 'functions': []})
        t['sites'].append(site)
        if func not in t['functions']:
            t['functions'].append(func)
    return tables, unresolved


if __name__ == '__main__':
    # optional: --restored w,0x2550,0xe43e  (saved RPM row axis: kind, axis address, input) for another version
    if '--restored' in sys.argv:
        i = sys.argv.index('--restored')
        k, ax, inp = sys.argv[i + 1].split(',')
        RESTORED_ROW = (k, int(ax, 16), inp)
        del sys.argv[i:i + 2]
    image, calls, out = sys.argv[1:4]
    extra = []
    if len(sys.argv) > 4:
        extra = [l.rstrip('\n').split('\t') for l in open(sys.argv[4], encoding='utf-8') if l.strip()]
    tables, unresolved = extract(image, calls, extra)
    json.dump({'tables': tables, 'unresolved': unresolved}, open(out, 'w'), indent=1)
    for k, t in sorted(tables.items(), key=lambda kv: kv[1]['addr16']):
        dims = (f"{len(t['row_axis']['points'])}x{len(t['col_axis']['points'])}" if t['type'] == '2D'
                else f"{len(t['row_axis']['points'])}")
        col = (f" col@{t['col_axis']['addr16']:04x}({t['col_axis']['input']})" if t['col_axis'] else '')
        print(f"{k} flash {t['flash']:05x} {t['type']} {dims:5s} {t['cell']:4s} "
              f"row@{t['row_axis']['addr16']:04x}({t['row_axis']['input']}){col} fn {','.join(t['functions'])}")
    print('unresolved:')
    for u in unresolved:
        print('  ', *u)
