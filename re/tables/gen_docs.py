"""Generate TABLES.md, csv/<addr>.csv and scalars.csv from e2_tables.json / scalars.json."""
import csv, json, os, sys

IMG = sys.argv[1]
J = json.load(open('e2_tables.json'))
T = J['tables']
SC = json.load(open('scalars.json'))
img = open(IMG, 'rb').read()

# ---- RAM variables (inputs) -------------------------------------------------
VARS = {
    '0xe43e': ('RPM x8 (word)', 'rpm = raw / 8. Written by 0x132042 from the crank period.', 'high'),
    '0xe438': ('RPM (word)', 'rpm = raw.', 'high'),
    '0xe169': ('RPM / 32 (byte)', 'rpm = raw x 32.', 'high'),
    '0xe16a': ('RPM zoom (byte)', 'clamp(2 x rpm/32 - 50): rpm = (raw + 50) x 16, about 800-4880 rpm.', 'high'),
    '0xe232': ('RPM zoom 2 (byte)', 'clamp(3 x rpm/32 - 60).', 'high'),
    '0xe26c': ('Engine load (byte)', 'High byte of the filtered A/D channel at 0xF986 (filter descriptor 0x6094). The main load signal, most likely MAP.', 'medium'),
    '0xe26b': ('Engine load, corrected (byte)', '0xE26C + offset 0xE7F8, saturated at 255.', 'medium'),
    '0xf76d': ('Load sensor raw / 4 (byte)', 'Same A/D channel as 0xE26C (0xF986), unfiltered, 10-bit >> 2.', 'medium'),
    '0xe164': ('Load for transients (byte)', 'Copy of 0xE26C in steady state, recomputed during transients (0x131BB6).', 'low'),
    '0xe163': ('Air charge (byte)', '0xE434 / cal 0x16AB, clamped (0x131BB6).', 'low'),
    '0xe225': ('Coolant temperature (byte)', 'A/D 0xF98C -> filter 0x6048 -> curve 0x2E68 -> ramp (0x138CD6). Most-read variable.', 'medium'),
    '0xe224': ('Intake air temperature (byte)', 'A/D 0xF982 -> thermistor curves 0x5FA0/0x5FF4 (0x138BF4).', 'medium'),
    '0xe1e3': ('Coolant at start (byte)', 'Latched copy of 0xE225 (0x136F84).', 'medium'),
    '0xe2bf': ('Coolant at start, rescaled (byte)', 'clamp(2 x 0xE1E3 - 64).', 'medium'),
    '0xe1ea': ('Time since start /16 (byte)', 'Counter 0xE4E2 >> 4 (0x136CE0).', 'medium'),
    '0xe1eb': ('Time since start /32 (byte)', 'Counter 0xE4E2 >> 5 (0x136CE0).', 'medium'),
    '0xe260': ('After-start timer (byte)', '0xE55A / cal 0x2016 (0x13A82C).', 'low'),
    '0xe1ce': ('Air-mass related (byte)', 'High byte of a product computed in 0x135C52.', 'low'),
    '0xe1cf': ('0xE43A scaled (byte)', '0x135C52.', 'low'),
    '0xe1bb': ('Air charge snapshot (byte)', 'Copy of 0xE163 under a condition (0x135452).', 'low'),
    '0xe078': ('Mode target (byte)', 'Chosen from cal 0x293/0x294 or 0xE07B by state flags (0x120290).', 'low'),
    '0xe566': ('Ramp-limited value (word)', '0x13B730.', 'low'),
    '0xe26e': ('Idle-related target (byte)', 'From curve 0x2271 (RPM) or 0xE26D (0x13B560).', 'low'),
    '[0xf982]': ('A/D raw 0xF982 (word)', 'Input of the air-temperature filter descriptors.', 'medium'),
    '[0xf98c]': ('A/D raw 0xF98C (10-bit)', 'Input of the coolant filter descriptor 0x6048.', 'medium'),
}

def vdesc(v):
    if v in VARS:
        return f'{VARS[v][0]} `{v}`'
    if v.startswith('RL') or v.startswith('('):
        return f'computed in function (`{v}`)'
    return f'`{v}` (unidentified)'

# ---- Groups by function ------------------------------------------------------
GROUPS = {
    '126f76': ('Ignition advance', 'high', 'Computes final advance 0xE0BF; see "Ignition logic".'),
    '13062a': ('RPM curves selected by FD50.0', 'low', '0x15AE normally, 0x15C2 when FD50.0 (never set in this calibration).'),
    '1263aa': ('Air-flow model (RPM x load)', 'medium', 'Word map rising steeply with RPM and load.'),
    '1365e6': ('Load / air-mass conversion', 'low', '17x13 word maps over 0xE1CE x load-sensor raw.'),
    '136f84': ('Start / cranking', 'medium', 'Index-only word curves over coolant-at-start.'),
    '130e64': ('Start / cranking', 'medium', 'Index-only word curves over coolant-at-start.'),
    '136ce0': ('Start / cranking', 'medium', ''),
    '13a2b8': ('Warm-up (coolant-banded maps)', 'medium', 'Two families of 5x5 maps (RPM x 0xE164), picked and blended by coolant band; outputs 0xE25B-0xE25E.'),
    '13a586': ('After-start', 'low', 'Curves over the after-start timer 0xE260 and coolant.'),
    '138cd6': ('Coolant sensor', 'high', 'Thermistor linearisation.'),
    '138bf4': ('Intake air temperature sensor', 'medium', ''),
    'desc6048': ('Coolant sensor', 'high', 'Thermistor linearisation, A/D counts -> temperature word.'),
    'desc5fe2': ('Intake air temperature sensor', 'medium', 'Thermistor linearisation (program flash, not calibration).'),
    'desc6036': ('Intake air temperature sensor', 'medium', 'Thermistor linearisation, second variant (program flash).'),
    '13c03e': ('Knock detection (probable)', 'low', 'Sets FD50.8/FD50.9 from 0xE290 vs thresholds 0x22F5/0x22F6.'),
    '12d574': ('Coolant/mode-based curves', 'low', 'Curves over coolant and 0xE078 chosen by state.'),
}

SPECIAL = {
    '039c': 'Base spark advance, flags FD50.8=0 / FD26.6=0 (the normal case).',
    '0504': 'Base spark advance, FD50.8=0 / FD26.6=1.',
    '05b8': 'Base spark advance, FD50.8=1 (knock flagged) / FD26.6=1.',
    '0450': 'Base spark advance, FD50.8=1 / FD26.6=0. Constant 63 everywhere (placeholder).',
    '07bb': 'Base spark advance used only when FD50.0 is set. FD50.0 needs option bit 0x33A.7, which is 0 here: dormant. Values 1-42, not in the same range as the live maps.',
    '066c': 'Additive spark correction over RPM, when FD6C.6 && FD2E.B && !FD50.0.',
    '0680': 'Signed spark correction (value-128), RPM-zoom 0xE16A x scaled load; used when coolant-at-start > cal 0x345 (0 here, so practically always).',
    '06d1': 'Same as 0x0680, used when coolant-at-start <= cal 0x345.',
    '0722': 'Signed spark correction (value-128) over coolant x load; blended with 0x0680 by 0xE1E5; forced 0 when FD50.0.',
    '086f': 'Second ignition-function output 0xE0BE (RPM x load), when FD50.9=0. Purpose not yet known (dwell or knock-safe limit candidate).',
    '0923': 'As 0x086F, used when FD50.9=1.',
    '2582': 'Word map RPM x load, 1470-63109, rising with both: air-flow / charge model candidate.',
    '2e68': 'Coolant thermistor curve: A/D counts (axis 0x2E24) -> 16-bit temperature value.',
    '5fa0': 'Air-temperature thermistor curve (program flash 0x11FA0, not in the calibration).',
    '5ff4': 'Air-temperature thermistor curve, variant (program flash 0x11FF4).',
    '15c2': 'Dormant (FD50.0 branch).',
    '22fb': 'All zeros in this calibration. Used by the probable knock function.',
}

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
    if a['input'] in ('0xe43e',):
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
P('# EMS3132 K7M (S110140011A, 8200488276) calibration tables')
P('')
P('Extracted 4 Dec 2026 from the free stock full flash `firmware/extracted/logan16_S110140011A_E2_full.bin` '
  '(Logan 1.6 8V, E2, with A/C). Every table here was found by following the code that reads it, not by pattern guessing. '
  f'**{len(T)} tables** ({sum(1 for t in T.values() if t["type"]=="2D")} maps, '
  f'{sum(1 for t in T.values() if t["type"]=="1D")} curves) and **{len(SC)} scalar constants**.')
P('')
P('Addresses are E2-specific. The E3/E4 calibrations are laid out differently, and the car\'s own read must be re-extracted '
  'with the same scripts before anything is changed.')
P('')
P('## Files')
P('')
P('| File | Content |')
P('| --- | --- |')
P('| `TABLES.md` | This document |')
P('| `csv/<addr>.csv` | One table per file, axes in the first row/column (RPM axes converted to rpm) |')
P('| `scalars.csv` | Every scalar constant the code reads directly, with value and the functions using it |')
P('| `e2_tables.json` | Machine-readable: all tables, axes, inputs, call sites |')
P('| `e2_calls.tsv`, `e2_indirect.tsv`, `e2_calrefs.tsv` | Raw call/reference lists from Ghidra |')
P('| `extract_tables.py`, `coverage.py`, `gen_docs.py` | Re-run on another image to regenerate everything |')
P('')
P('## How the code reads tables')
P('')
P('- **Addresses.** Code addresses calibration data through DPP0 = page 0x42 (physical 0x108000), so a 16-bit address '
  '0x0000-0x3FFF is the calibration offset; in the 256 KB file add 0x8000. Addresses 0x4000-0x7FFF are program flash (DPP1, file offset 0x10000 + addr - 0x4000).')
P('- **Breakpoint axes.** `0x13E372` (byte row axis), `0x13E416` (word row axis), `0x13E576` (byte, index only) and `0x13E3C2` '
  '(byte column axis) search an axis stored as `[N][v0..vN-1]` and leave index and fraction in RAM (0xF686-0xF688, 0xF78E-0xF794). '
  'Data lookups `0x13E464`/`0x13E480` (1D byte/word), `0x13E49A`/`0x13E4E8` (2D byte/word) and `0x13E59C` (1D word, no interpolation) then take only the data pointer. '
  'Maps are row-major, rows x columns, no header.')
P('- **Shared RPM axis.** Function `0x1270FA` searches the 20-point word axis at 0x2550 with RPM x8 and saves the result; '
  'every `row_restore` (0x13DB24) reuses it. Points: ' + ', '.join(f"{p/8:.0f}" for p in T['039c']['row_axis']['points']) + ' rpm.')
P('- **Equidistant axes.** `0x13DA38` (1D) and `0x13DA78` (2D) use a step byte instead of breakpoints '
  '(steps at prog 0x5AC2 = 32, 0x5AC3 = 16, 0x5AC7/0x5ACB/0x5ACD = row/col pairs). Points = 255/step + 2, 0..255.')
P('- **Indirect tables.** 0x13A2B8 picks 5x5 maps through pointer arrays at prog 0x605A/0x6068 by coolant band; '
  '0x13062A picks 0x15AE/0x15C2; 0x13AA00 indexes 0x2089 by the saved RPM row; 0x12D574 picks 0x1178/0x1181/0x118A/0x1193 by state; '
  'filter descriptors 0x5FE2/0x6036/0x6048 carry curve pointers. All are included.')
P('')
P('Coverage of the calibration: table data and axes 8.8 KB, scalars 1.6 KB. About 1.5 KB of non-filler bytes '
  'are not yet explained (ID block at 0x0000, zero blocks 0x0060-0x02B0, and short runs at 0x12DA, 0x142A, 0x16F2, 0x1788, 0x1905, 0x235C, 0x2912). '
  'Those are reached through descriptors not yet traced.')
P('')
P('## Input variables')
P('')
P('| RAM | Meaning | How it is derived | Confidence |')
P('| --- | --- | --- | --- |')
for v, (n, d, c) in VARS.items():
    P(f'| `{v}` | {n} | {d} | {c} |')
P('')
P('Inputs shown as `RLx` or `(…)` are computed inside the calling function and are not yet named.')
P('')
P('## Ignition logic (function 0x126F76, output 0xE0BF)')
P('')
P('```')
P('rows = RPM (axis 0x2550), columns = load 0xE26C (axis prog 0x5ADB: 0,32,…,255)')
P('E0BE = FD50.9 ? MAP_0923 : MAP_086F')
P('base = FD50.0 ? MAP_07BB                       (dormant: option 0x33A.7 = 0)')
P('     : FD50.8 ? (FD26.6 ? MAP_05B8 : MAP_0450)  (FD50.8 set by the probable knock logic)')
P('     :          (FD26.6 ? MAP_0504 : MAP_039C)  (normal: MAP_039C)')
P('base += CURVE_066C(RPM)          if FD6C.6 && FD2E.B && !FD50.0')
P('a = EQ2D_0680 or EQ2D_06D1 (coolant-at-start > cal 0x345) - 128   (RPM zoom x scaled load)')
P('b = EQ2D_0722(coolant, load) - 128                                (0 if FD50.0)')
P('E0BF = clamp(base + ((255-E1E5)*b + E1E5*a)/255, 0, 255)')
P('```')
P('')
P('Raw units are not yet confirmed. The live maps span 58-170, which fits about 0.375-0.5 deg/bit with an offset; '
  'check against a timing light or live data before changing anything. **Correction to the earlier notes:** the 32 KB analysis '
  'took 0x05B8 (E3) = 0x07BB (E2) for the main spark map. It is the dormant FD50.0 map; the live base map is 0x039C (E2).')
P('')
P('**Superseded (see re/subsys/ignition.md):** 0x126F76 only computes the *base* advance. The final per-cylinder advance is built in 0x12B8B4/0x12BAA0, and 0x12B954-0x12B969 is a dead fixed-advance override. 0xE0BE / maps 0x086F, 0x0923 are the VE (fuel) factor, not ignition. FD50.8/.9 are a staged alternate-map switch (disabled), not knock. FD50.0 is a gear-dependent map switch driven by P2.5 and the RPM/speed ratio 0xE282.')
P('')
P('## Table index')
P('')
P('| Cal addr | File offset | Type | Size | Cell | Rows (input) | Columns (input) | Group | Notes |')
P('| --- | --- | --- | --- | --- | --- | --- | --- | --- |')
for k, t in rows_sorted:
    g = group_of(t)
    vals = flat(t)
    note = SPECIAL.get(k, '')
    if not note and len(set(vals)) == 1:
        note = f'Constant {vals[0]} (placeholder or unused feature).'
    loc = f"0x{t['addr16']:04X}" if t['addr16'] < 0x4000 else f"prog 0x{t['addr16']:04X}"
    P(f"| [{loc}](#t{k}) | 0x{t['flash']:05X} | {t['type']} | {dims(t)} | {t['cell']} | "
      f"{vdesc(t['row_axis']['input'])} | {vdesc(t['col_axis']['input']) if t['col_axis'] else ''} | "
      f"{g[0]}{' ('+g[1]+')' if g[1] not in ('-',) else ''} | {note} |")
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
