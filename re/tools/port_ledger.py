"""Port the E2 byte-ledger explanations (re/e2/ledger/explained_*.tsv) to E3 file offsets.

  python -I re/tools/port_ledger.py [--with-quarantine]

Each E2 range is located in E3 by its own bytes (unique occurrence, whole range or a 16/12/8-byte head), else by the
translated start address (port_addr.py, file kind) when the range length fits. Notes are passed through port_doc.py.
Writes re/e3/ledger/explained_port_<area>.tsv ("[E2 start-end]" prefix in the note) and
re/e3/port/ledger_not_ported.tsv. Ranges that land on bytes that differ from E2 are skipped (listed as 'bytes differ').
"""
import glob, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from port_addr import IMG2, IMG3, ROOT, by_pattern  # noqa: E402
from port_doc import port_text  # noqa: E402


def locate(s, e):
    blob = IMG2[s:e + 1]
    n = len(blob)
    if n >= 6 and len(set(blob)) > 2:
        i = IMG3.find(blob)
        if i != -1 and IMG3.find(blob, i + 1) == -1:
            return i, 'whole'
    b = by_pattern(s)
    if b is not None and IMG3[b:b + n] == blob:
        return b, 'head'
    # tail anchored
    if n > 16:
        t = by_pattern(e - 15)
        if t is not None:
            b = t - (n - 16)
            if IMG3[b:b + n] == blob:
                return b, 'tail'
    # same region, same bytes, same offset (all-zero / repetitive data at unchanged places)
    if IMG3[s:e + 1] == blob:
        return s, 'same offset'
    return None, 'no unique match'


def main():
    srcs = sorted(glob.glob(os.path.join(ROOT, 're', 'e2', 'ledger', 'explained_*.tsv')))
    dst = os.path.join(ROOT, 're', 'e3', 'ledger')
    if '--with-quarantine' in sys.argv:
        srcs = sorted(glob.glob(os.path.join(ROOT, 'quarantine', 'immobilizer', 'e2', 'ledger', 'explained*.tsv')))
        dst = os.path.join(ROOT, 'quarantine', 'immobilizer', 'e3', 'ledger')
    os.makedirs(dst, exist_ok=True)
    miss = []
    tot = ok = 0
    for p in srcs:
        area = os.path.basename(p)[len('explained_'):-4] if os.path.basename(p).startswith('explained_') else 'misc'
        rows = []
        for l in open(p, encoding='utf-8'):
            if l.startswith('#') or not l.strip():
                continue
            c = l.rstrip('\n').split('\t')
            s, e = int(c[0], 16), int(c[1], 16)
            tot += 1
            b, how = locate(s, e)
            if b is None:
                miss.append((area, c[0], c[1], c[2], how, c[3] if len(c) > 3 else ''))
                continue
            ok += 1
            note = port_text(c[3] if len(c) > 3 else '')
            rows.append(f'{b:05x}\t{b + e - s:05x}\t{c[2]}\t[E2 {c[0]}-{c[1]}, {how}] {note}')
        if rows:
            open(os.path.join(dst, f'explained_port_{area}.tsv'), 'w', encoding='utf-8').write('\n'.join(rows) + '\n')
    mp = os.path.join(dst if '--with-quarantine' in sys.argv else os.path.join(ROOT, 're', 'e3', 'port'),
                      'ledger_not_ported.tsv')
    with open(mp, 'w', encoding='utf-8') as f:
        f.write('area\te2_start\te2_end\tcategory\treason\tnote\n')
        for r in miss:
            f.write('\t'.join(r) + '\n')
    print(f'ranges {tot}, ported {ok}, not ported {len(miss)}', file=sys.stderr)


if __name__ == '__main__':
    main()
