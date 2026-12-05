"""Byte ledger for the whole 256 KB image of one version (--ver e2|e3, default e3): every byte gets an explanation or is listed as unexplained.

Layers (first match wins, in this order):
  explicit  re/<ver>/ledger/explained_*.tsv   start end category note   (hand/agent-written explanations, file offsets)
  code      re/<ver>/coverage_ghidra.tsv    instruction bytes (function entry)
  table     re/<ver>/tables/tables.json table data + axis bytes
  scalar    re/<ver>/tables/scalars.json calibration scalars read by code
  dataref   re/<ver>/export_named/memrefs.tsv bytes the code reads directly (2 bytes per reference, size unknown)
  erased    runs of 0xFF of length >= 4 (unprogrammed flash)
Everything else is "unexplained".

Outputs re/<ver>/ledger/summary.md (per region + per category) and re/<ver>/ledger/unexplained.tsv (runs, with hex preview).
Run: python -I re/tools/ledger.py [--ver e2|e3] [--with-quarantine]
(--with-quarantine also reads quarantine/immobilizer/<ver>/ledger/explained*.tsv)
"""
import json, os, sys, collections
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ver import ROOT, VER, VDIR, IMG, QDIR  # noqa: E402  (--ver e2|e3, default e3)

IMG = open(IMG, 'rb').read()
N = len(IMG)
OUT = os.path.join(VDIR, 'ledger')
os.makedirs(OUT, exist_ok=True)
cat = [None] * N
note = [None] * N


def mark(s, e, c, n=''):
    """mark file offsets s..e inclusive if not yet explained"""
    for i in range(max(0, s), min(N - 1, e) + 1):
        if cat[i] is None:
            cat[i] = c
            note[i] = n


def region(o):
    if o < 0x4000: return 'boot'
    if o < 0x8000: return 'nvm'
    if o < 0x10000: return 'cal'
    return 'prog'


def addr16_to_file(a):
    if a < 0x4000: return 0x8000 + a
    if a < 0x8000: return 0x10000 + a - 0x4000
    return None


# explicit explanations
import glob
_exp = glob.glob(os.path.join(OUT, 'explained*.tsv'))
if '--with-quarantine' in sys.argv:
    _exp += glob.glob(os.path.join(QDIR, 'ledger', 'explained*.tsv'))
for exp in sorted(_exp):
    for l in open(exp, encoding='utf-8'):
        if l.startswith('#') or not l.strip():
            continue
        p = l.rstrip('\n').split('\t')
        mark(int(p[0], 16), int(p[1], 16), p[2], p[3] if len(p) > 3 else '')

# code
for l in list(open(os.path.join(VDIR, 'coverage_ghidra.tsv'), encoding='utf-8'))[1:]:
    s, e, k, info = l.rstrip('\n').split('\t')
    if k == 'code':
        mark(int(s, 16) - 0x100000, int(e, 16) - 0x100000, 'code', info)

# tables
T = json.load(open(os.path.join(VDIR, 'tables', 'tables.json')))['tables']
cell = {'byte': 1, 'word': 2}
for k, t in T.items():
    cs = cell.get(t['cell'], 1)
    d = t['data']
    n = sum(len(r) for r in d) if d and isinstance(d[0], list) else len(d)
    if t.get('flash') is not None:
        mark(t['flash'], t['flash'] + n * cs - 1, 'table', k)
    for ax in (t.get('row_axis'), t.get('col_axis')):
        if not ax or ax.get('flash') is None:
            continue
        # kinds from extract_tables.py: 'w' / 'w (index only)' (word breakpoints), 'b' or none (byte breakpoints,
        # column axes carry no kind), 'equidistant step N' (one step byte per axis; 2-D: row step, then column step)
        kind = ax.get('kind', 'b')
        npts = len(ax.get('points', []))
        if kind.startswith('w'):
            ln = 2 + 2 * npts
        elif kind.startswith('equidistant'):
            ln = 1
        else:
            ln = 1 + npts
        mark(ax['flash'], ax['flash'] + ln - 1, 'table_axis', k)

# scalars
for s in json.load(open(os.path.join(VDIR, 'tables', 'scalars.json'))):
    o = 0x8000 + s['cal']
    mark(o, o + s['width'] - 1, 'scalar', f"cal 0x{s['cal']:04X}")

# direct data references from code
for l in open(os.path.join(VDIR, 'export_named', 'memrefs.tsv'), encoding='utf-8'):
    fn, rw, kind, tgt, ins = l.rstrip('\n').split('\t')
    a = int(tgt, 16)
    if kind in ('CAL', 'PROG'):
        o = a - 0x100000
    elif kind == 'BOOT':
        o = a - 0x100000 if a >= 0x100000 else a
    else:
        continue
    if 0 <= o < N and not (kind == 'PROG' and cat[o] == 'code'):
        mark(o, o + 1, 'dataref', f'{fn}@{ins}')

# erased flash
i = 0
while i < N:
    if IMG[i] == 0xFF:
        j = i
        while j < N and IMG[j] == 0xFF:
            j += 1
        if j - i >= 4:
            mark(i, j - 1, 'erased')
        i = j
    else:
        i += 1

# report
per = collections.Counter()
for o in range(N):
    per[(region(o), cat[o] or 'UNEXPLAINED')] += 1
runs = []
i = 0
while i < N:
    if cat[i] is None:
        j = i
        while j < N and cat[j] is None:
            j += 1
        runs.append((i, j - 1))
        i = j
    else:
        i += 1
with open(os.path.join(OUT, 'unexplained.tsv'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('start\tend\tlen\tregion\tpreview\n')
    for s, e in runs:
        f.write(f'{s:05x}\t{e:05x}\t{e - s + 1}\t{region(s)}\t{IMG[s:min(e + 1, s + 24)].hex(" ")}\n')
tot = collections.Counter()
for (r, c), n in per.items():
    tot[r] += n
lines = [f'# Byte ledger summary ({VER.upper()})', '', '| Region | Category | Bytes | % of region |', '| --- | --- | --- | --- |']
for (r, c), n in sorted(per.items()):
    lines.append(f'| {r} | {c} | {n} | {100 * n / tot[r]:.1f} |')
un = sum(n for (r, c), n in per.items() if c == 'UNEXPLAINED')
lines += ['', f'Unexplained bytes: {un} in {len(runs)} runs (see unexplained.tsv).']
open(os.path.join(OUT, 'summary.md'), 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
print('\n'.join(lines))
