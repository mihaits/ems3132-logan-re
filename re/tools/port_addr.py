"""Translate E2 addresses to E3 through the maps in re/e3/port/ (built by port_match.py).

  python -I re/tools/port_addr.py <kind> <addr> [...]
kinds: code (function entry or any instruction, 0x00xxxx boot or 0x11xxxx-0x13xxxx program), ram (0xC000-0xFFFF),
       cal (calibration offset), d16 (16-bit data operand: cal 0x0000-0x3FFF, program 0x4000-0x7FFF),
       file (file offset of data, found by unique byte pattern)
Prints "e2 -> e3 (method)" or "e2 -> ? (reason)". Importable: translate(kind, addr) -> (addr or None, method).
"""
import bisect, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
PORT = os.path.join(ROOT, 're', 'e3', 'port')
IMG2 = open(os.path.join(ROOT, 'firmware', 'extracted', 'logan16_S110140011A_E2_full.bin'), 'rb').read()
IMG3 = open(os.path.join(ROOT, 'firmware', 'extracted', 'logan16_S110140023A_E3_full.bin'), 'rb').read()


def _tsv(name, cols=2):
    d = {}
    for l in list(open(os.path.join(PORT, name)))[1:]:
        p = l.rstrip('\n').split('\t')
        d[int(p[0], 16)] = p[1:]
    return d


FM = {a: int(v[0], 16) for a, v in _tsv('func_map.tsv').items()}
IM = {a: int(v[0], 16) for a, v in _tsv('insn_map.tsv').items()}
AM = {a: int(v[0], 16) for a, v in _tsv('addr_map.tsv').items() if int(v[1]) / int(v[2]) >= 0.8}
IK = sorted(IM)


def is_sfr(a):
    return a >= 0xFE00 or 0xF000 <= a < 0xF200


def by_pattern(off, n=(16, 12, 8, 6)):
    """unique occurrence of the E2 bytes at file offset `off` in E3; returns E3 offset"""
    for k in n:
        pat = IMG2[off:off + k]
        if len(pat) < k or pat.count(0xFF) > k // 2 or len(set(pat)) < 3:
            continue
        i = IMG3.find(pat)
        if i != -1 and IMG3.find(pat, i + 1) == -1:
            return i
    return None


def translate(kind, a):
    if kind == 'code':
        if a in FM:
            return FM[a], 'function'
        if a in IM:
            return IM[a], 'instruction'
        i = bisect.bisect_right(IK, a) - 1
        if i >= 0 and a - IK[i] < 8 and IK[i] in IM:
            return IM[IK[i]] + (a - IK[i]), 'instruction+%d' % (a - IK[i])
        off = a - 0x100000 if a >= 0x100000 else a
        b = by_pattern(off)
        if b is not None:
            return (b + 0x100000 if a >= 0x100000 else b), 'pattern'
        return None, 'unmatched code'
    if kind == 'ram':
        if is_sfr(a):
            return a, 'sfr'
        if a in AM:
            return AM[a], 'operand'
        return None, 'no operand match'
    if kind in ('cal', 'd16'):
        a16 = a if kind == 'd16' else (a if a < 0x4000 else a - 0x4000 + 0x8000)
        if a16 in AM:
            b = AM[a16]
            if kind == 'cal':
                b = b if b < 0x4000 else b - 0x8000 + 0x4000
            return b, 'operand'
        off = (0x8000 + a) if kind == 'cal' else (0x8000 + a if a < 0x4000 else 0x10000 + a - 0x4000)
        b = by_pattern(off)
        if b is not None:
            if kind == 'cal':
                return b - 0x8000, 'pattern'
            return (b - 0x8000 if b < 0x10000 else b - 0x10000 + 0x4000), 'pattern'
        return None, 'no match'
    if kind == 'file':
        b = by_pattern(a)
        return (b, 'pattern') if b is not None else (None, 'no unique pattern')
    raise ValueError(kind)


if __name__ == '__main__':
    k = sys.argv[1]
    for s in sys.argv[2:]:
        b, how = translate(k, int(s, 16))
        print(f'{s} -> {("0x%x" % b) if b is not None else "?"} ({how})')
