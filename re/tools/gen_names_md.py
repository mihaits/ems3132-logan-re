"""Regenerate re/NAMES.md (readable symbol index) from re/names/merged.tsv.
Run after merge_names.py: python -I re/tools/gen_names_md.py
"""
import os

HERE = os.path.dirname(os.path.abspath(__file__))
ND = os.path.join(HERE, '..', 'names')
rows = {'func': [], 'ram': [], 'cal': []}
for l in open(os.path.join(ND, 'merged.tsv'), encoding='utf-8'):
    if l.startswith('#') or not l.strip():
        continue
    kind, addr, name, desc = (l.rstrip('\n').split('\t') + [''])[:4]
    rows[kind].append((int(addr, 16), name, desc.replace('|', '/')))
fmt = {'func': '0x%06X', 'ram': '0x%04X', 'cal': '0x%04X'}
title = {'func': 'Functions', 'ram': 'RAM variables / SFR images', 'cal': 'Calibration items (offset; file = 0x8000 + offset)'}
out = ['# EMS3132 E2 — symbol index', '',
       'Generated from `re/names/merged.tsv` (merge of `re/names/*.json` by `re/tools/merge_names.py`) by '
       '`re/tools/gen_names_md.py`. Applied to the Ghidra project with `ApplyNames.java`. Confidence and source are in '
       'brackets. Clashes between sources: `re/names/conflicts.txt`. Immobilizer-only name files are quarantined and '
       'not included.', '']
for k in ('func', 'ram', 'cal'):
    out += ['## ' + title[k], '', '| Address | Name | Description |', '| --- | --- | --- |']
    out += ['| %s | `%s` | %s |' % (fmt[k] % a, n, d) for a, n, d in sorted(rows[k])]
    out.append('')
open(os.path.join(HERE, '..', 'NAMES.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out))
print('NAMES.md:', {k: len(v) for k, v in rows.items()})
