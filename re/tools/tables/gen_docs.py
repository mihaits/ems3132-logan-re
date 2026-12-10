"""Generate TABLES.md, csv/<addr>.csv and scalars.csv from tables.json / scalars.json / doc_notes.json.
Run inside re/<ver>/tables/: python -I ../../tools/tables/gen_docs.py <image>
doc_notes.json holds the version-specific text: input-variable meanings (vars), function groups (groups),
per-table notes (special), the shared-RPM-axis table (rpm_axis_table), the RPM x8 inputs shown in rpm
(rpm_x8_inputs), the raw-file rows of the Files table (files_rows) and the Markdown header/body text.
"""
import csv, json, os, sys

IMG = sys.argv[1]
NOTES = json.load(open('doc_notes.json', encoding='utf-8'))
J = json.load(open('tables.json'))
T = J['tables']
SC = json.load(open('scalars.json'))
# units.json (optional): value scaling and computed axis inputs traced from the reading code
UNITS = json.load(open('units.json', encoding='utf-8'))['tables'] if os.path.exists('units.json') else {}

def rule(u):
    """'raw × 0.375 − 23 deg BTDC' style text of a units.json scaling"""
    if not u:
        return ''
    x = {'u': 'raw', 's8': 'signed raw', 's128': '(raw − 128)'}.get(u.get('kind', 'u'), 'raw')
    sc, of = u.get('scale', 1), u.get('offset', 0)
    t = x if sc == 1 else f'{x} × {sc:.6g}'
    if of:
        t += f" {'+' if of > 0 else '−'} {abs(of):.6g}"
    return f"{t} {u.get('unit', '')}".strip()
img = open(IMG, 'rb').read()

# ---- RAM variables (inputs) -------------------------------------------------
VARS = NOTES['vars']

def vdesc(v):
    if v in VARS:
        return f'{VARS[v][0]} `{v}`'
    if v.startswith('RL') or v.startswith('('):
        return f'computed in function (`{v}`)'
    return f'`{v}` (unidentified)'

# ---- Groups by function ------------------------------------------------------
GROUPS = NOTES['groups']

SPECIAL = NOTES['special']

def dims(t):
    if t['type'] == '2D':
        return f"{len(t['data'])}x{len(t['data'][0])}"
    return str(len(t['data']))

def flat(t):
    return [v for r in t['data'] for v in r] if t['type'] == '2D' else t['data']

def axis_text(a):
    if not a:
        return ''
    kind = a.get('kind', 'b')
    loc = f"cal 0x{a['addr16']:04X}" if a['addr16'] < 0x4000 else f"prog 0x{a['addr16']:04X}"
    return f"{vdesc(a['input'])}; axis {loc} ({kind}, {len(a['points'])} pts)"

def fmt_axis_points(a):
    if a['input'] in NOTES.get('rpm_x8_inputs', ['0xe43e']):
        return [f"{p/8:.0f}" for p in a['points']]
    return [str(p) for p in a['points']]

os.makedirs('csv', exist_ok=True)
rows_sorted = sorted(T.items(), key=lambda kv: kv[1]['addr16'])

RE_NAMES = {}
for _l in open(os.path.join('..', 'names', 'merged.tsv'), encoding='utf-8'):
    _p = _l.rstrip(chr(10)).split(chr(9))
    if _p[0] == 'cal':
        RE_NAMES[int(_p[1], 16)] = (_p[2], _p[3])

def group_of(t):
    if t['addr16'] in RE_NAMES:
        n, d = RE_NAMES[t['addr16']]
        conf = d[1:d.index('/')] if d.startswith('[') else '-'
        return (f"`{n}`", conf, d)
    for f in t['functions']:
        if f in GROUPS:
            return GROUPS[f]
    return ('Unidentified', '-', '')

# CSV per table
for k, t in rows_sorted:
    with open(f'csv/{k}.csv', 'w', newline='') as fh:
        w = csv.writer(fh)
        ra = t['row_axis']
        if t['type'] == '2D':
            w.writerow([f"{ra['input']} \\ {t['col_axis']['input']}"] + fmt_axis_points(t['col_axis']))
            for p, r in zip(fmt_axis_points(ra), t['data']):
                w.writerow([p] + r)
        else:
            w.writerow([ra['input'], 'value'])
            for p, v in zip(fmt_axis_points(ra), t['data']):
                w.writerow([p, v])

with open('scalars.csv', 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['cal_offset', 'flash_offset', 'width', 'value', 'functions', 'first_use'])
    for s in sorted(SC, key=lambda s: s['cal']):
        w.writerow([f"0x{s['cal']:04X}", f"0x{0x8000 + s['cal']:05X}", s['width'], s['value'],
                    ' '.join(s['functions']), s['uses'][0]])

# ---- Markdown ----------------------------------------------------------------
out = []
P = out.append
P(NOTES['header_md'].format(N_TABLES=len(T), N_MAPS=sum(1 for t in T.values() if t['type'] == '2D'),
                            N_CURVES=sum(1 for t in T.values() if t['type'] == '1D'), N_SCALARS=len(SC)))
P('## Files')
P('')
P('| File | Content |')
P('| --- | --- |')
P('| `TABLES.md` | This document |')
P('| `csv/<addr>.csv` | One table per file, axes in the first row/column (RPM axes converted to rpm) |')
P('| `scalars.csv` | Every scalar constant the code reads directly, with value and the functions using it |')
P('| `tables.json` | Machine-readable: all tables, axes, inputs, call sites |')
for _row in NOTES.get('files_rows', ['| `e2_calls.tsv`, `e2_indirect.tsv`, `e2_calrefs.tsv` | Raw call/reference lists from Ghidra |',
                                     '| `extract_tables.py`, `coverage.py`, `gen_docs.py` | Re-run on another image to regenerate everything |']):
    P(_row)
P('')
_rpm = T[NOTES['rpm_axis_table']]['row_axis']['points']
_vt = '\n'.join(f'| `{v}` | {n} | {d} | {c} |' for v, (n, d, c) in VARS.items())
P(NOTES['body_md'].replace('{RPM_POINTS}', ', '.join(f'{p/8:.0f}' for p in _rpm)).replace('{VARS_TABLE}', _vt))
P('')
P('## Table index')
P('')
P('| Cal addr | File offset | Type | Size | Cell | Rows (input) | Columns (input) | Group | Notes | Values |')
P('| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |')
for k, t in rows_sorted:
    g = group_of(t)
    vals = flat(t)
    note = SPECIAL.get(k, '')
    if not note and len(set(vals)) == 1:
        note = f'Constant {vals[0]} (placeholder or unused feature).'
    loc = f"0x{t['addr16']:04X}" if t['addr16'] < 0x4000 else f"prog 0x{t['addr16']:04X}"
    P(f"| [{loc}](#t{k}) | 0x{t['flash']:05X} | {t['type']} | {dims(t)} | {t['cell']} | "
      f"{vdesc(t['row_axis']['input'])} | {vdesc(t['col_axis']['input']) if t['col_axis'] else ''} | "
      f"{g[0]}{' ('+g[1]+')' if g[1] not in ('-',) else ''} | {note} | {rule((UNITS.get(k) or {}).get('value'))} |")
P('')
P('## Table data')
P('')
for k, t in rows_sorted:
    g = group_of(t)
    loc = f"0x{t['addr16']:04X}" if t['addr16'] < 0x4000 else f"prog 0x{t['addr16']:04X}"
    P(f'<a id="t{k}"></a>')
    P(f"### {loc} · {t['type']} {dims(t)} {t['cell']} · {g[0]}")
    P('')
    P(f"- File offset 0x{t['flash']:05X}; read by function(s) {', '.join('0x'+f.upper() if not f.startswith('desc') else f for f in t['functions'])} "
      f"at {', '.join('0x'+s.upper() for s in t['sites'][:6])}{' …' if len(t['sites']) > 6 else ''}")
    P(f"- Rows: {axis_text(t['row_axis'])}")
    if t['col_axis']:
        P(f"- Columns: {axis_text(t['col_axis'])}")
    if k in SPECIAL:
        P(f"- {SPECIAL[k]}")
    u = UNITS.get(k)
    if u:
        if u.get('desc'):
            P(f"- What it is: {u['desc']}")
        P(f"- Values ({u.get('conf', '-')}): {rule(u.get('value')) or 'no physical unit established'}. {u.get('value_note', '')}")
        for ax, nm in (('row_input', 'Row'), ('col_input', 'Column')):
            if u.get(ax):
                a = u[ax]
                P(f"- {nm} input: {a.get('desc', '')}{' (' + a['ram'] + ')' if a.get('ram') else ''}; {rule(a)}")
        P(f"- Evidence: {u.get('evidence', '')}")
    P('')
    ra = fmt_axis_points(t['row_axis'])
    if t['type'] == '2D':
        ca = fmt_axis_points(t['col_axis'])
        P('| ↓ / → | ' + ' | '.join(ca) + ' |')
        P('|' + ' --- |' * (len(ca) + 1))
        for p, r in zip(ra, t['data']):
            P(f'| **{p}** | ' + ' | '.join(str(v) for v in r) + ' |')
    else:
        P('| ' + ' | '.join(ra) + ' |')
        P('|' + ' --- |' * len(ra))
        P('| ' + ' | '.join(str(v) for v in t['data']) + ' |')
    P('')

open('TABLES.md', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print('TABLES.md', len('\n'.join(out)) // 1024, 'KB;', len(os.listdir('csv')), 'csv files;', len(SC), 'scalars')
