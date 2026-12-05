"""Query helper for the exported EMS3132 firmware (run with: python -I re/tools/q.py [--ver e2|e3] <cmd> ...; default e3).

  fn <addr> [asm]      decompiled C of the function containing/at <addr> (hex), plus callers/callees;
                       add 'asm' to print the disassembly instead
  xref <addr> [...]    which functions read (R) / write (W) a memory address (RAM like e225, cal like 108345,
                       SFR like fea0); several addresses allowed
  callers <addr>       functions calling <addr>; 'callees <addr>' likewise
  grep <regex>         search the decompiled C, print function + matching line
  cal <off> [n]        hex/dec dump of calibration offset (0x0000-0x7FFF, = flash 0x8000+off)
  flash <off> [n]      hex dump of the 256 KB image at file offset
  tree <addr> [depth]  call tree below a function
"""
import os, re, sys, bisect, collections
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ver import ROOT, VER, VDIR, IMG, QDIR  # noqa: E402  (--ver e2|e3, default e3)

EXP = os.path.join(VDIR, 'export_named')


def load_funcs():
    fs = {}
    for l in open(os.path.join(EXP, 'functions.tsv'), encoding='utf-8'):
        if l.startswith('entry'):
            continue
        p = l.rstrip('\n').split('\t')
        e = int(p[0], 16)
        fs[e] = {'name': p[1], 'size': int(p[2]), 'callers': p[4].split(), 'callees': p[5].split() if len(p) > 5 else []}
    return fs


def blocks(kind):
    d = os.path.join(EXP, kind)
    return [os.path.join(d, f) for f in sorted(os.listdir(d))]


def func_text(e, kind='decomp'):
    tag = '//////// ' if kind == 'decomp' else ';;;; '
    pat = f' @ {e:06x}'
    for path in blocks(kind):
        txt = open(path, encoding='utf-8').read()
        i = txt.find(pat)
        while i != -1:
            ls = txt.rfind('\n', 0, i) + 1
            if txt.startswith(tag, ls):
                j = txt.find('\n' + tag, i)
                return txt[ls: j if j != -1 else len(txt)]
            i = txt.find(pat, i + 1)
    return None


def containing(fs, a):
    ks = sorted(fs)
    i = bisect.bisect_right(ks, a) - 1
    if i >= 0 and ks[i] <= a < ks[i] + max(fs[ks[i]]['size'], 2) + 0x200:
        return ks[i]
    return a


def main():
    if len(sys.argv) < 2:
        print(__doc__); return
    cmd, args = sys.argv[1], sys.argv[2:]
    fs = load_funcs()
    if cmd == 'fn':
        e = int(args[0], 16)
        if e not in fs:
            e = containing(fs, e)
        f = fs.get(e, {})
        print(f"# {f.get('name')} @ {e:06x} size {f.get('size')}  callers: {' '.join(f.get('callers', []))}")
        print(f"# callees: {' '.join(f.get('callees', []))}")
        print(func_text(e, 'disasm' if 'asm' in args[1:] else 'decomp'))
    elif cmd == 'xref':
        want = {a.lower().zfill(6) for a in args}
        res = collections.defaultdict(list)
        for l in open(os.path.join(EXP, 'memrefs.tsv'), encoding='utf-8'):
            fn, rw, kind, tgt, ins = l.rstrip('\n').split('\t')
            if tgt in want:
                res[tgt].append((fn, rw, ins))
        for t in sorted(want):
            print(f'== {t}')
            agg = collections.defaultdict(list)
            for fn, rw, ins in res.get(t, []):
                agg[(fn, rw)].append(ins)
            for (fn, rw), ins in sorted(agg.items()):
                print(f'  {rw} {fn} {fs.get(int(fn,16),{}).get("name","")} at {" ".join(ins[:6])}')
    elif cmd in ('callers', 'callees'):
        e = int(args[0], 16)
        for c in fs.get(e, {}).get(cmd, []):
            print(c, fs.get(int(c, 16), {}).get('name', ''))
    elif cmd == 'grep':
        rx = re.compile(args[0])
        for path in blocks('decomp'):
            cur = None
            for line in open(path, encoding='utf-8'):
                if line.startswith('//////// '):
                    cur = line.split(' @ ')[1].split()[0]
                elif rx.search(line):
                    print(f'{cur}: {line.rstrip()}')
    elif cmd in ('cal', 'flash'):
        d = open(IMG, 'rb').read()
        off = int(args[0], 16) + (0x8000 if cmd == 'cal' else 0)
        n = int(args[1], 0) if len(args) > 1 else 64
        for i in range(0, n, 16):
            b = d[off + i: off + min(i + 16, n)]
            print(f'{off + i - (0x8000 if cmd == "cal" else 0):05x}: {b.hex(" "):48s} | {" ".join(f"{x:3d}" for x in b)}')
    elif cmd == 'tree':
        e = int(args[0], 16); depth = int(args[1]) if len(args) > 1 else 3
        seen = set()
        def walk(x, k, ind):
            print('  ' * ind + f'{x:06x} {fs.get(x,{}).get("name","")}')
            if k == 0 or x in seen: return
            seen.add(x)
            for c in fs.get(x, {}).get('callees', []):
                walk(int(c, 16), k - 1, ind + 1)
        walk(e, depth, 0)
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
