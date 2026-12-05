"""Show how an E3 function differs from its E2 counterpart.

  python -I re/tools/fdiff.py <e3_addr> [--all]

Prints the match (re/e3/port/func_map.tsv) and a diff of the two disassemblies with E2 operands translated to E3
(port_addr.py), so only real changes remain: changed logic, different constants, added or removed code.
Lines: '  ' same, '- ' E2 only, '+ ' E3 only. --all prints the whole function, not just the changed hunks.
"""
import difflib, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from port_addr import translate, PORT, ROOT  # noqa: E402

NUM = re.compile(r'0x[0-9a-fA-F]+')
BITS = {}
for _l in list(open(os.path.join(PORT, 'bit_map.tsv')))[1:]:
    a, b, n, t = _l.rstrip('\n').split('\t')
    BITS[a] = b


def body(ver, e):
    blk = os.path.join(ROOT, 're', ver, 'export_named', 'disasm', f'{e & ~0x3fff:06x}.s')
    out, on = [], False
    for l in open(blk, encoding='utf-8', errors='replace'):
        if l.startswith(';;;; '):
            on = l.split(' @ ')[1].split()[0] == f'{e:06x}'
            if on:
                out.append(l.rstrip('\n'))
            continue
        if on and ':  ' in l:
            out.append(l.rstrip('\n'))
    return out


def norm(line, ver, entry):
    if line.startswith(';;;;'):
        return None
    a, ins = line.split(':  ', 1)
    def tr(m):
        v = int(m.group(0), 16)
        if ver == 'e3':
            return m.group(0)
        if v >= 0x10000:
            t, _ = translate('code', v)
        elif v >= 0xC000:
            t, _ = translate('ram', v)
        elif 0x100 <= v < 0x8000:
            t, _ = translate('d16', v)
        else:
            return m.group(0)
        return hex(t) if t is not None else m.group(0) + '?'
    def bits(m):
        if ver == 'e3':
            return m.group(0)
        k = f'{int(m.group(1), 16):04x}.{int(m.group(2), 16)}'
        if k in BITS:
            w, b = BITS[k].split('.')
            return f'0x{int(w, 16):x}.{hex(int(b))}'
        return m.group(0)
    s = re.sub(r'(0x[0-9a-fA-F]+)\.(0x[0-9a-fA-F]+)', lambda m: '§' + bits(m) + '§', ins)
    parts = s.split('§')
    for i in range(0, len(parts), 2):
        parts[i] = NUM.sub(tr, parts[i])
    s = ''.join(parts)
    return s


def main():
    e3 = int(sys.argv[1], 16)
    rev = {}
    for l in list(open(os.path.join(PORT, 'func_map.tsv')))[1:]:
        p = l.rstrip('\n').split('\t')
        rev[int(p[1], 16)] = p
    if e3 not in rev:
        print(f'0x{e3:06x}: no E2 counterpart (E3-only function)')
        return
    p = rev[e3]
    e2 = int(p[0], 16)
    print(f'E3 0x{e3:06x} <- E2 0x{e2:06x}  match={p[2]} L2-similarity={p[3]} insns E2={p[4]} E3={p[5]}')
    a, b = body('e2', e2), body('e3', e3)
    na = [norm(x, 'e2', e2) for x in a if not x.startswith(';;;;')]
    nb = [norm(x, 'e3', e3) for x in b if not x.startswith(';;;;')]
    la = [x for x in a if not x.startswith(';;;;')]
    lb = [x for x in b if not x.startswith(';;;;')]
    sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
    changed = False
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            if '--all' in sys.argv:
                for k in range(i2 - i1):
                    print('  ' + lb[j1 + k])
            continue
        changed = True
        print(f'@@ E2 {la[i1].split(":")[0] if i1 < len(la) else "end"} / E3 {lb[j1].split(":")[0] if j1 < len(lb) else "end"}')
        for k in range(i1, i2):
            print('- ' + la[k] + '   => ' + na[k])
        for k in range(j1, j2):
            print('+ ' + lb[k])
    if not changed:
        print('identical after address translation')


if __name__ == '__main__':
    main()


def status_table(out):
    """re/e3/port/fn_status.tsv: every E3 function with its E2 match and how much changed"""
    fm = {}
    for l in list(open(os.path.join(PORT, 'func_map.tsv')))[1:]:
        p = l.rstrip('\n').split('\t')
        fm[int(p[1], 16)] = p
    names = {}
    for ver in ('e2', 'e3'):
        for l in list(open(os.path.join(ROOT, 're', ver, 'export_named', 'functions.tsv'), encoding='utf-8'))[1:]:
            p = l.split('\t')
            names[(ver, int(p[0], 16))] = p[1]
    with open(out, 'w', encoding='utf-8') as f:
        f.write('e3\te3_name\te2\tmatch\tstatus\tchanged_e2_insns\tadded_e3_insns\tinsns_e3\n')
        for (ver, e3), nm in sorted(names.items()):
            if ver != 'e3':
                continue
            nb = len([x for x in body('e3', e3) if not x.startswith(';;;;')])
            if e3 not in fm:
                f.write(f'{e3:06x}\t{nm}\t-\t-\tnew\t0\t{nb}\t{nb}\n')
                continue
            p = fm[e3]
            e2 = int(p[0], 16)
            a = [norm(x, 'e2', e2) for x in body('e2', e2) if not x.startswith(';;;;')]
            b = [norm(x, 'e3', e3) for x in body('e3', e3) if not x.startswith(';;;;')]
            dl = ad = 0
            for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
                if tag != 'equal':
                    dl += i2 - i1
                    ad += j2 - j1
            st = 'identical' if dl == ad == 0 else 'changed'
            f.write(f'{e3:06x}\t{nm}\t{e2:06x}\t{p[2]}\t{st}\t{dl}\t{ad}\t{nb}\n')
