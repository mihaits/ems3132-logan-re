"""Calibration coverage: which bytes of the 32 KB calibration are explained by
tables (data + axes), by scalar reads, and which are left over.
Writes scalars.json (one entry per scalar with value, width and users)."""
import json, re, sys, collections

img = open(sys.argv[1], 'rb').read()
tables = json.load(open(sys.argv[2]))['tables']
refs = [l.rstrip('\n').split('\t') for l in open(sys.argv[3], encoding='utf-8') if l.strip()]
CAL = 0x8000
end = len(img[CAL:CAL + 0x8000].rstrip(b'\xff'))

owner = [None] * 0x8000
def mark(lo, n, tag):
    for i in range(lo, min(lo + n, 0x8000)):
        if owner[i] is None:
            owner[i] = tag

for k, t in tables.items():
    a = t['addr16']
    if a >= 0x4000:
        continue
    cell = 2 if t['cell'] == 'word' else 1
    n = (len(t['data']) * len(t['data'][0]) if t['type'] == '2D' else len(t['data'])) * cell
    mark(a, n, 'T' + k)
    for ax in (t['row_axis'], t['col_axis']):
        if ax and ax['addr16'] < 0x4000 and not ax.get('kind', 'b').startswith('equidistant'):
            w = 2 if ax.get('kind', 'b').startswith('w') else 1
            mark(ax['addr16'], (len(ax['points']) + 1) * w, 'A%04x' % ax['addr16'])

scal = collections.OrderedDict()
pointer_like = re.compile(r'^mov r1[2-5],#')
for off, frm, fn, ins in refs:
    o = int(off, 16)
    if '#' in ins and pointer_like.match(ins):
        continue                     # table/axis pointer load, not a scalar read
    if re.search(r'\[r\d+[+\]]', ins):
        continue                     # indexed access through a register: part of an array
    m = ins.split()[0].lower()
    width = 1 if m.endswith('b') or m.endswith('bz') or m.endswith('bs') or m in ('jb', 'jnb', 'bset', 'bclr') else 2
    if m in ('jb', 'jnb', 'jbc', 'jnbs', 'bset', 'bclr', 'bmov'):
        width = 2
    e = scal.setdefault(o, {'cal': o, 'width': width, 'uses': [], 'functions': []})
    e['width'] = max(e['width'], width) if width == 2 and m.startswith('mov') and not m.startswith('movb') else e['width']
    e['uses'].append(f'{frm}: {ins}')
    if fn not in e['functions']:
        e['functions'].append(fn)

for o, e in scal.items():
    raw = img[CAL + o:CAL + o + e['width']]
    e['value'] = int.from_bytes(raw, 'little')
    if owner[o] is None:
        mark(o, e['width'], 'S')

json.dump(list(scal.values()), open('scalars.json', 'w'), indent=1)

cnt = collections.Counter('T' if (x or '').startswith('T') else 'A' if (x or '').startswith('A') else 'S' if x == 'S' else '-'
                          for x in owner[:end])
print(f'calibration used bytes 0x0000-0x{end:04x}: {end}')
print(f'  table data {cnt["T"]}, axes {cnt["A"]}, scalars {cnt["S"]} ({len(scal)} scalars), unexplained {cnt["-"]}')
# unexplained runs, ignoring 0xFF filler
runs, i = [], 0
while i < end:
    if owner[i] is None and img[CAL + i] != 0xff:
        j = i
        while j < end and owner[j] is None:
            j += 1
        runs.append((i, j - i))
        i = j
    else:
        i += 1
big = [r for r in runs if r[1] >= 8]
print(f'unexplained runs >= 8 bytes: {len(big)}; total bytes in them {sum(r[1] for r in big)}')
for o, n in big[:60]:
    print(f'  {o:04x} len {n:4d}: {img[CAL+o:CAL+o+min(n, 24)].hex(" ")}')
