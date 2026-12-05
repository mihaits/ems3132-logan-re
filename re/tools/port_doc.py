"""Rewrite the addresses in an E2 document to their E3 counterparts (re/e3/port/ maps, see port_addr.py).

  python -I re/tools/port_doc.py <e2_document> <e3_document>      (also works on .json/.tsv text)

Recognised forms                                   translated as
  0x11xxxx-0x13xxxx, 0x00xxxx (6 digits)           code address (function, instruction), else data by byte pattern
  0xFD6C.5, FD6C.5, 0xFD6C.B (word.bit)            bit flag (bit_map.tsv), else RAM word with the bit kept
  0xC000-0xFFFF (4 digits, with or without 0x)     RAM / SFR; bare 4-hex only when it is a known mapped RAM address
  cal 0xNNNN / 0xNNNN below 0x8000                 calibration offset (< 0x4000) or program data (0x4000-0x7FFF)
  0xNNNNN (5 digits)                               file offset, by unique byte pattern
Untranslatable addresses are left as they are and marked "⟨E2⟩". A summary goes to stderr.
"""
import os, re, sys, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from port_addr import translate, AM, PORT, is_sfr  # noqa: E402

BITS = {}
for _l in list(open(os.path.join(PORT, 'bit_map.tsv')))[1:]:
    a, b, n, t = _l.rstrip('\n').split('\t')
    if int(n) / int(t) >= 0.8:
        BITS[a] = b
MARK = '⟨E2⟩'
LAST = []
st = collections.Counter()

TOKEN = re.compile(r'(?<![\w.])(cal\s+)?(0x)?([0-9A-Fa-f]{4,6})(?:\.([0-9A-Fa-f]{1,2}|0x[0-9a-fA-F]+))?(?![\w])')


def fmt(v, digits, upper, prefix):
    s = f'{v:0{digits}x}'
    return prefix + (s.upper() if upper else s)


def sub(m):
    calw, px, hx, bit = m.group(1) or '', m.group(2) or '', m.group(3), m.group(4)
    upper = not any(c in 'abcdef' for c in hx)
    v, n = int(hx, 16), len(hx)
    # bare tokens (no 0x) are only RAM words / bits
    if not px and not calw:
        if n != 4 or not (0xC000 <= v <= 0xFFFF) or hx.isdigit():
            return m.group(0)
    # end of a range "A..B" / "A-B": keep the distance to the translated start when B itself has no match
    pre = m.string[max(0, m.start() - 2):m.start()]
    if (pre == '..' or pre[-1:] == '-') and LAST and 0 < v - LAST[0] < 0x40 and bit is None:
        t0 = LAST[1]
        r = sub_plain(calw, px, hx, v, n)
        if r is not None:
            return r
        st['range'] += 1
        return calw + fmt(t0 + v - LAST[0], n, upper, px)
    r = sub_one(m, calw, px, hx, bit, upper, v, n)
    return r


def sub_plain(calw, px, hx, v, n):
    """translation of a plain (non-bit) token, or None"""
    if calw:
        t, _ = translate('cal', v)
    elif n == 6:
        t, _ = translate('code', v)
    elif n == 5:
        t, _ = translate('file', v)
    elif v >= 0xC000:
        t, _ = translate('ram', v)
    else:
        t, _ = translate('d16', v)
    if t is None:
        return None
    LAST[:] = [v, t]
    st['ok'] += 1
    return calw + fmt(t, n, not any(c in 'abcdef' for c in hx), px)


def sub_one(m, calw, px, hx, bit, upper, v, n):
    if bit is not None:
        b = int(bit, 16) if bit.startswith('0x') else int(bit, 16) if len(bit) == 1 else int(bit)
        key = f'{v:04x}.{b}'
        if key in BITS:
            w, bb = BITS[key].split('.')
            st['bit'] += 1
            bs = bit if not bit.startswith('0x') else hex(int(bb))
            if not bit.startswith('0x'):
                bs = f'{int(bb):X}' if (len(bit) == 1 and int(bb) < 16) else bb
            return calw + fmt(int(w, 16), 4, upper or not px, px) + '.' + bs
        t, how = translate('ram', v)
        if t is None:
            st['miss'] += 1
            return m.group(0) + MARK
        st['bitword'] += 1
        return calw + fmt(t, 4, upper or not px, px) + '.' + bit + ('' if t == v else MARK)
    if calw:
        t, how = translate('cal', v)
    elif n == 6:
        t, how = translate('code', v)
        if t is None and v >= 0x100000:
            t2, how = translate('file', v - 0x100000)
            t = t2 + 0x100000 if t2 is not None else None
    elif n == 5:
        t, how = translate('file', v)
    elif v >= 0xC000:
        t, how = translate('ram', v)
    else:
        t, how = translate('d16', v)
    if t is None:
        st['miss'] += 1
        return m.group(0) + MARK
    st['ok'] += 1
    LAST[:] = [v, t]
    return calw + fmt(t, n, upper, px)


def port_text(txt):
    return TOKEN.sub(sub, txt)


if __name__ == '__main__':
    src, dst = sys.argv[1:3]
    txt = open(src, encoding='utf-8').read()
    os.makedirs(os.path.dirname(os.path.abspath(dst)), exist_ok=True)
    open(dst, 'w', encoding='utf-8').write(port_text(txt))
    print(f'{os.path.basename(src)}: {dict(st)}', file=sys.stderr)
