"""Merge re/<ver>/names/*.json into re/<ver>/names/merged.tsv (for ApplyNames.java) and report conflicts.

Priority on conflict: conf 'final' (adjudicated override, e.g. zz_resolved.json) first; then a verified name (entry
without a "port" field, e.g. re/e3/names/e3_*.json) beats a mechanically ported one; then higher confidence; on a
tie the first file alphabetically wins. Every clash is reported.
Names are made unique (a numeric suffix is added) and restricted to [A-Za-z0-9_].
Run: python -I re/tools/merge_names.py [--ver e2|e3] [--with-quarantine]
(--with-quarantine also merges quarantine/immobilizer/<ver>/names/*.json; default leaves them out)
"""
import glob, json, os, re, sys
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ver import ROOT, VER, VDIR, IMG, QDIR  # noqa: E402  (--ver e2|e3, default e3)

ND = os.path.join(VDIR, 'names')
RANK = {'final': 9, 'high': 3, 'med': 2, 'medium': 2, 'low': 1}
KINDS = {'functions': 'func', 'ram': 'ram', 'cal': 'cal'}


def norm_addr(kind, a):
    v = int(str(a), 16)
    if kind == 'func' and v < 0x100000 and v >= 0x10000:
        v += 0x100000  # file offset given instead of address
    if kind == 'cal' and v >= 0x108000:
        v -= 0x108000
    if kind == 'cal' and 0x8000 <= v < 0x10000:
        v -= 0x8000
    return v


def prio(e):
    """'final' first, then verified over ported, then confidence"""
    return (e['conf'] == 'final', not e['ported'], RANK.get(e['conf'], 1))


def main():
    best, clashes = {}, []
    paths = glob.glob(os.path.join(ND, '*.json'))
    if '--with-quarantine' in sys.argv:
        paths += glob.glob(os.path.join(QDIR, 'names', '*.json'))
    for path in sorted(paths, key=os.path.basename):
        src = os.path.basename(path)[:-5]
        try:
            d = json.load(open(path, encoding='utf-8'))
        except Exception as e:
            print('BAD JSON', path, e); continue
        for sect, kind in KINDS.items():
            for a, v in (d.get(sect) or {}).items():
                if isinstance(v, str):
                    v = {'name': v}
                try:
                    key = (kind, norm_addr(kind, a))
                except ValueError:
                    print('bad address', src, a); continue
                name = re.sub(r'\W', '_', v.get('name', '')).strip('_')
                if not name:
                    continue
                ent = {'name': name, 'desc': (v.get('desc') or '').replace('\t', ' ').replace('\n', ' '),
                       'conf': v.get('conf', 'low'), 'src': src, 'ported': 'port' in v}
                old = best.get(key)
                if old is None:
                    best[key] = ent
                elif old['name'] != name:
                    if prio(ent) > prio(old):
                        best[key] = ent
                    clashes.append((key, old, ent))
    used, rows = {}, []
    for (kind, a), e in sorted(best.items()):
        n = e['name']
        if (kind, n) in used:
            k = 2
            while (kind, f'{n}_{k}') in used:
                k += 1
            n = f'{n}_{k}'
        used[(kind, n)] = a
        rows.append((kind, a, n, f"[{e['conf']}/{e['src']}] {e['desc']}"))
    with open(os.path.join(ND, 'merged.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('#kind\taddr\tname\tdesc\n')
        for kind, a, n, desc in rows:
            f.write(f'{kind}\t{a:06x}\t{n}\t{desc}\n')
    with open(os.path.join(ND, 'conflicts.txt'), 'w', encoding='utf-8') as f:
        for (kind, a), o, n in clashes:
            f.write(f"{kind} {a:06x}: {o['name']} ({o['conf']}, {o['src']}) vs {n['name']} ({n['conf']}, {n['src']})\n")
    cnt = {}
    for r in rows:
        cnt[r[0]] = cnt.get(r[0], 0) + 1
    print('merged', cnt, 'conflicts', len(clashes))


if __name__ == '__main__':
    main()
