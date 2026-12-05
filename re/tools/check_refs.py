"""List path-like references in the repo's text files that do not resolve to an existing file or folder.
Run from the project root: python -I re/tools/check_refs.py [--with-quarantine]   (no output = clean)
quarantine/ is skipped unless --with-quarantine is given.
"""
import os, re, sys
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
EXT = ('.md', '.py', '.json', '.ps1', '.java', '.tsv', '.txt')
SKIP = ('export_named', '.git', 'csv') + (() if '--with-quarantine' in sys.argv else ('quarantine',))
pat = re.compile(r'(?<![\w/.-])((?:\.\./|\./)*(?:[\w.-]+/)*[\w.!-]+\.(?:md|py|json|tsv|bin|java|ps1|c|s|csv|rar|txt))\b')
dirpat = re.compile(r'`((?:\.\./)*(?:[\w-]+/)+)`')
BAD = []
allfiles = set()
for d, ds, fs in os.walk(ROOT):
    ds[:] = [x for x in ds if x != '.git']
    for f in fs:
        allfiles.add(os.path.relpath(os.path.join(d, f), ROOT).replace(chr(92), '/'))
base = {p.rsplit('/', 1)[-1] for p in allfiles}
def ok(ref, here):
    ref = ref.rstrip('.')
    cands = [os.path.normpath(os.path.join(here, ref)), os.path.normpath(os.path.join(ROOT, ref)),
             os.path.normpath(os.path.join(ROOT, 're', ref))] + \
            [os.path.normpath(os.path.join(ROOT, 're', v, ref)) for v in ('e2', 'e3')]
    if any(os.path.exists(c) for c in cands): return True
    if '/' not in ref and ref in base: return True
    if '<' in ref or '*' in ref: return True
    return False
for d, ds, fs in os.walk(ROOT):
    ds[:] = [x for x in ds if x not in SKIP]
    for f in fs:
        if not f.endswith(EXT) or f in ('merged.tsv', 'conflicts.txt', 'unexplained.tsv'): continue
        p = os.path.join(d, f)
        for i, l in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
            for m in pat.finditer(l):
                r = m.group(1)
                if 'ghidra-projects' in l or 'ghidra_12' in l:
                    continue  # Ghidra install / project paths and program names, not repo files
                if l[max(0, m.start()-1):m.start()] == '%' or '..b' in r or re.match(r'^[\d.]+$', r) or r.startswith('http') or 'www.' in l[max(0,m.start()-30):m.start()]: continue
                if not ok(r, d):
                    print('%s:%d: %s' % (os.path.relpath(p, ROOT), i, r)); BAD.append(1)
            for m in dirpat.finditer(l):
                r = m.group(1)
                if 'ghidra-projects' in l or 'ghidra_12' in l:
                    continue
                if not (os.path.isdir(os.path.join(d, r)) or os.path.isdir(os.path.join(ROOT, r)) or os.path.isdir(os.path.join(ROOT,'re',r)) or os.path.isdir(os.path.join(ROOT,'re','tools',r)) or os.path.isdir(os.path.join(ROOT,'projects',r))):
                    print('%s:%d: DIR %s' % (os.path.relpath(p, ROOT), i, r)); BAD.append(1)
sys.exit(1 if BAD else 0)
