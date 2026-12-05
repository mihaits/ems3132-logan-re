"""Move immobilizer sections out of the default docs/export into quarantine/immobilizer/ (idempotent).

Markdown (re/<ver>/fn_docs, re/<ver>/gaps): a section whose heading contains 'immo' is moved; a one-line stub stays.
Export (re/<ver>/export_named/decomp/*.c, disasm/*.s): a function block whose name contains 'immo' is moved; stub stays.
Run from the project root: python -I re/tools/quarantine_split.py [--ver e2|e3]
"""
import os, re, glob
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ver import ROOT, VER, VDIR, IMG, QDIR  # noqa: E402  (--ver e2|e3, default e3)
Q = QDIR
PAT = re.compile(r'immo', re.I)


def save(sub, fname, moved):
    if not moved:
        return
    d = os.path.join(Q, sub)
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, fname)
    old = open(p, encoding='utf-8', errors='surrogateescape', newline='').read() if os.path.exists(p) else ''
    open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(old + ''.join(moved))


def split_md(path, sub):
    lines = open(path, encoding='utf-8', errors='surrogateescape', newline='').read().split('\n')
    out, moved, i, n = [], [], 0, 0
    while i < len(lines):
        m = re.match(r'^(#{2,6})\s+(.*)', lines[i])
        if m and PAT.search(m.group(2)) and 'quarantined' not in m.group(2):
            lvl = len(m.group(1)); j = i + 1
            while j < len(lines):
                m2 = re.match(r'^(#{1,6})\s', lines[j])
                if m2 and len(m2.group(1)) <= lvl:
                    break
                j += 1
            moved.append('\n'.join(lines[i:j]) + '\n')
            out.append('%s %s — quarantined (`quarantine/immobilizer/%s/%s/%s`)' % (m.group(1), m.group(2), VER, sub, os.path.basename(path)))
            out.append('')
            i, n = j, n + 1
        else:
            out.append(lines[i]); i += 1
    if n:
        open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='').write('\n'.join(out))
        save(sub, os.path.basename(path), moved)
    return n


def split_export(path, sub, marker):
    txt = open(path, encoding='utf-8', errors='surrogateescape', newline='').read()
    parts = re.split('(?m)^(?=%s)' % re.escape(marker), txt)
    out, moved, n = [], [], 0
    for p in parts:
        head = p.split('\n', 1)[0]
        name = head[len(marker):].split(' @ ')[0] if head.startswith(marker) else ''
        if name and PAT.search(name) and 'quarantined' not in p[:300]:
            moved.append(p)
            out.append(head + '\n' + ('//' if marker.startswith('//') else ';') +
                       ' body quarantined: quarantine/immobilizer/%s/%s/%s\n\n' % (VER, sub, os.path.basename(path)))
            n += 1
        else:
            out.append(p)
    if n:
        open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(''.join(out))
        save(sub, os.path.basename(path), moved)
    return n


tot = 0
for f in sorted(glob.glob(os.path.join(VDIR, 'fn_docs', '*.md'))):
    tot += split_md(f, 'fn_docs')
for f in sorted(glob.glob(os.path.join(VDIR, 'gaps', '*.md'))):
    tot += split_md(f, 'gaps')
for f in sorted(glob.glob(os.path.join(VDIR, 'export_named', 'decomp', '*.c'))):
    tot += split_export(f, 'export_named/decomp', '//////// ')
for f in sorted(glob.glob(os.path.join(VDIR, 'export_named', 'disasm', '*.s'))):
    tot += split_export(f, 'export_named/disasm', ';;;; ')
print('quarantined sections:', tot)
