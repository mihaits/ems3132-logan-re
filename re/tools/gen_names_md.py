"""Regenerate re/<ver>/NAMES.md (readable symbol index) from re/<ver>/names/merged.tsv.
Run after merge_names.py: python -I re/tools/gen_names_md.py [--ver e2|e3]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ver import ROOT, VER, VDIR, IMG, QDIR  # noqa: E402  (--ver e2|e3, default e3)

ND = os.path.join(VDIR, 'names')
rows = {'func': [], 'ram': [], 'cal': []}
for l in open(os.path.join(ND, 'merged.tsv'), encoding='utf-8'):
    if l.startswith('#') or not l.strip():
        continue
    kind, addr, name, desc = (l.rstrip('\n').split('\t') + [''])[:4]
    rows[kind].append((int(addr, 16), name, desc.replace('|', '/')))
fmt = {'func': '0x%06X', 'ram': '0x%04X', 'cal': '0x%04X'}
title = {'func': 'Functions', 'ram': 'RAM variables / SFR images', 'cal': 'Calibration items (offset; file = 0x8000 + offset)'}
out = [f'# EMS3132 {VER.upper()} — symbol index', '',
       f'Generated from `re/{VER}/names/merged.tsv` (merge of `re/{VER}/names/*.json` by `re/tools/merge_names.py`) by '
       '`re/tools/gen_names_md.py`. Applied to the Ghidra project with `ApplyNames.java`. Confidence and source are in '
       f'brackets. Clashes between sources: `re/{VER}/names/conflicts.txt`. Immobilizer-only name files are quarantined and '
       'not included.', '']
for k in ('func', 'ram', 'cal'):
    out += ['## ' + title[k], '', '| Address | Name | Description |', '| --- | --- | --- |']
    out += ['| %s | `%s` | %s |' % (fmt[k] % a, n, d) for a, n, d in sorted(rows[k])]
    out.append('')
open(os.path.join(VDIR, 'NAMES.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out))
print('NAMES.md:', {k: len(v) for k, v in rows.items()})
