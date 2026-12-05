"""Match the functions of one image to another (E2 -> E3) and carry addresses across.

Inputs: two Ghidra exports (ExportAll.java output dirs: functions.tsv, disasm/*.s).
Steps
  1. Each function becomes a list of instructions (mnemonic, operands). Three normal forms:
       L0  operands verbatim, branch targets relative to the entry, call targets masked
       L1  every number >= 0x100 masked (addresses move between builds), small immediates kept
       L2  mnemonics only
  2. Unique-on-both-sides hash matches at L0, then L1, then L2.
  3. Propagation until nothing changes: call sequences of matched pairs with equal L1 shape pair their callees;
     neighbours in address order (functions are linked in module order) pair when their L2 similarity >= 0.6.
  4. Leftovers: best L2 similarity >= 0.75 within unmatched functions, one-to-one, highest first.
  5. For every matched pair, aligned equal-L1 instructions pair their address operands -> votes for
     RAM (0xC000-0xFFFF), calibration (16-bit 0x0000-0x3FFF = cal offset) and program/boot (far) addresses.
Outputs (to the directory given): func_map.tsv, addr_map.tsv, bit_map.tsv (word.bit operands), insn_map.tsv (aligned instruction addresses),
unmatched_<a|b>.tsv, summary.txt
Run: python -I re/tools/port_match.py <exportA> <exportB> <outdir>
"""
import collections, difflib, glob, hashlib, os, re, sys

NUM = re.compile(r'0x[0-9a-fA-F]+|\b\d+\b')
BIT = re.compile(r'(0x[0-9a-fA-F]+)\.(0x[0-9a-fA-F]+)')
CALL = ('calls', 'calla', 'callr', 'callr', 'pcall', 'calli')


def load(d):
    fs = collections.OrderedDict()
    cur = None
    for p in sorted(glob.glob(os.path.join(d, 'disasm', '*.s'))):
        for l in open(p, encoding='utf-8', errors='replace'):
            if l.startswith(';;;; '):
                e = int(l.split(' @ ')[1].split()[0], 16)
                cur = fs.setdefault(e, [])
            elif cur is not None and ':  ' in l:
                a, ins = l.rstrip('\n').split(':  ', 1)
                m, _, ops = ins.partition(' ')
                cur.append((int(a, 16), m.lower(), ops.strip()))
    return dict(sorted(fs.items()))


def norm(e, ins, lvl):
    out = []
    for a, m, ops in ins:
        if lvl == 2:
            out.append(m); continue
        if m.startswith(CALL):
            out.append(m + ' C'); continue
        if m.startswith('j') and lvl == 0:
            ops = NUM.sub(lambda x: ('R%x' % (int(x.group(), 0) - e)) if int(x.group(), 0) >= 0x10000 else x.group(), ops)
        if lvl == 1:
            ops = BIT.sub('B', ops)
            ops = NUM.sub(lambda x: 'N' if int(x.group(), 0) >= 0x100 else x.group(), ops)
            if m.startswith('j'):
                ops = re.sub(r'N', 'T', ops)
        out.append(m + ' ' + ops)
    return out


def h(seq):
    return hashlib.sha1('\n'.join(seq).encode()).hexdigest()


def calls(ins):
    r = []
    for a, m, ops in ins:
        if m.startswith(CALL):
            ns = [int(x, 0) for x in NUM.findall(ops)]
            if ns:
                t = ns[-1] if len(ns) == 1 else (ns[0] << 16 | ns[1]) if ns[0] < 0x100 and m == 'calls' else ns[-1]
                r.append(t)
    return r


def main():
    A, B, out = sys.argv[1], sys.argv[2], sys.argv[3]
    os.makedirs(out, exist_ok=True)
    fa, fb = load(A), load(B)
    N = {}
    for tag, fs in (('a', fa), ('b', fb)):
        for e, ins in fs.items():
            N[(tag, e)] = [norm(e, ins, l) for l in (0, 1, 2)]
    m, why = {}, {}
    rev = {}

    def pair(x, y, how):
        if x in m or y in rev or x not in fa or y not in fb:
            return False
        m[x] = y; rev[y] = x; why[x] = how
        return True

    for lvl in (0, 1, 2):
        ha, hb = collections.defaultdict(list), collections.defaultdict(list)
        for e in fa:
            if e not in m and len(fa[e]) >= (1 if lvl < 2 else 4):
                ha[h(N[('a', e)][lvl])].append(e)
        for e in fb:
            if e not in rev and len(fb[e]) >= (1 if lvl < 2 else 4):
                hb[h(N[('b', e)][lvl])].append(e)
        for k, xs in ha.items():
            ys = hb.get(k, [])
            if len(xs) == 1 and len(ys) == 1:
                pair(xs[0], ys[0], f'hash_L{lvl}')
    ka, kb = sorted(fa), sorted(fb)
    ia = {e: i for i, e in enumerate(ka)}
    ib = {e: i for i, e in enumerate(kb)}

    def sim(x, y):
        return difflib.SequenceMatcher(None, N[('a', x)][2], N[('b', y)][2], autojunk=False).ratio()

    changed = True
    while changed:
        changed = False
        for x, y in list(m.items()):
            ca, cb = calls(fa[x]), calls(fb[y])
            if len(ca) == len(cb) and N[('a', x)][1] == N[('b', y)][1]:
                for p, q in zip(ca, cb):
                    if p in fa and q in fb and p not in m and q not in rev and sim(p, q) >= 0.5:
                        changed |= pair(p, q, 'callseq')
            for d in (-1, 1):
                i, j = ia[x] + d, ib[y] + d
                if 0 <= i < len(ka) and 0 <= j < len(kb):
                    p, q = ka[i], kb[j]
                    if p not in m and q not in rev and sim(p, q) >= 0.6:
                        changed |= pair(p, q, 'neighbour')
    # leftovers
    la = [e for e in ka if e not in m and len(fa[e]) >= 3]
    lb = [e for e in kb if e not in rev and len(fb[e]) >= 3]
    cand = []
    for x in la:
        for y in lb:
            if abs(len(fa[x]) - len(fb[y])) <= max(4, len(fa[x]) // 3):
                s = sim(x, y)
                if s >= 0.75:
                    cand.append((s, x, y))
    for s, x, y in sorted(cand, reverse=True):
        pair(x, y, 'similar')
    # gaps between consecutive in-order anchors: equal counts pair in order, otherwise best similarity >= 0.4
    for _ in range(3):
        anchors = sorted((x, y) for x, y in m.items())
        for (x0, y0), (x1, y1) in zip(anchors, anchors[1:]):
            if y1 <= y0:
                continue
            ga = [e for e in ka[ia[x0] + 1: ia[x1]] if e not in m]
            gb = [e for e in kb[ib[y0] + 1: ib[y1]] if e not in rev]
            if not ga or not gb:
                continue
            if len(ga) == len(gb):
                for p, q in zip(ga, gb):
                    if sim(p, q) >= 0.3:
                        pair(p, q, 'gap')
            else:
                cs = sorted(((sim(p, q), p, q) for p in ga for q in gb), reverse=True)
                for s, p, q in cs:
                    if s >= 0.4:
                        pair(p, q, 'gap_sim')
        # relaxed call-sequence alignment through already-mapped callees
        for x, y in list(m.items()):
            ca, cb = calls(fa[x]), calls(fb[y])
            ma = [m.get(c, -1) for c in ca]
            for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, ma, cb, autojunk=False).get_opcodes():
                if tag == 'replace' and i2 - i1 == j2 - j1:
                    for p, q in zip(ca[i1:i2], cb[j1:j2]):
                        if p in fa and q in fb and sim(p, q) >= 0.4:
                            pair(p, q, 'callseq2')
    # address votes
    votes = collections.defaultdict(collections.Counter)
    bvotes = collections.defaultdict(collections.Counter)
    imap = {}
    for x, y in m.items():
        ia_, ib_ = fa[x], fb[y]
        sa, sb = N[('a', x)][1], N[('b', y)][1]
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, sa, sb, autojunk=False).get_opcodes():
            if tag != 'equal':
                continue
            for k in range(i2 - i1):
                (pa, mm, oa), (pb, _, ob) = ia_[i1 + k], ib_[j1 + k]
                imap[pa] = pb
                for (wa, ba), (wb, bb) in zip(BIT.findall(oa), BIT.findall(ob)):
                    bvotes[(int(wa, 16), int(ba, 16))][(int(wb, 16), int(bb, 16))] += 1
                if mm.startswith('j') or mm.startswith(CALL):
                    continue
                oa, ob = BIT.sub(r'\1', oa), BIT.sub(r'\1', ob)
                na = [int(v, 0) for v in NUM.findall(oa)]
                nb = [int(v, 0) for v in NUM.findall(ob)]
                for p, q in zip(na, nb):
                    if p < 0x100 and q < 0x100:
                        continue
                    if '#' in oa and '#' in ob and p < 0xC000 and not (0x100 <= p < 0x4000):
                        continue
                    votes[p][q] += 1
    with open(os.path.join(out, 'func_map.tsv'), 'w') as f:
        f.write('a\tb\thow\tsim_L2\tlen_a\tlen_b\n')
        for x in ka:
            if x in m:
                y = m[x]
                f.write(f'{x:06x}\t{y:06x}\t{why[x]}\t{sim(x, y):.3f}\t{len(fa[x])}\t{len(fb[y])}\n')
    for tag, ks, done, fs in (('a', ka, m, fa), ('b', kb, rev, fb)):
        with open(os.path.join(out, f'unmatched_{tag}.tsv'), 'w') as f:
            f.write('entry\tninsn\n')
            for e in ks:
                if e not in done:
                    f.write(f'{e:06x}\t{len(fs[e])}\n')
    with open(os.path.join(out, 'addr_map.tsv'), 'w') as f:
        f.write('a\tb\tvotes\ttotal\talternatives\n')
        for p in sorted(votes):
            c = votes[p]
            (q, n), tot = c.most_common(1)[0], sum(c.values())
            alt = ' '.join(f'{k:x}:{v}' for k, v in c.most_common()[1:4])
            f.write(f'{p:06x}\t{q:06x}\t{n}\t{tot}\t{alt}\n')
    with open(os.path.join(out, 'bit_map.tsv'), 'w') as f:
        f.write('a\tb\tvotes\ttotal\n')
        for p in sorted(bvotes):
            (q, n), tot = bvotes[p].most_common(1)[0], sum(bvotes[p].values())
            f.write(f'{p[0]:04x}.{p[1]}\t{q[0]:04x}.{q[1]}\t{n}\t{tot}\n')
    with open(os.path.join(out, 'insn_map.tsv'), 'w') as f:
        f.write('a\tb\n')
        for p in sorted(imap):
            f.write(f'{p:06x}\t{imap[p]:06x}\n')
    hows = collections.Counter(why.values())
    s = (f'functions a={len(fa)} b={len(fb)} matched={len(m)} unmatched a={len(fa) - len(m)} b={len(fb) - len(rev)}\n'
         f'by method: {dict(hows)}\naddresses mapped: {len(votes)}\n')
    open(os.path.join(out, 'summary.txt'), 'w').write(s)
    print(s)


if __name__ == '__main__':
    main()
