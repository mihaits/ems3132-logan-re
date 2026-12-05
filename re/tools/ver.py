"""Shared version selection for the re/tools scripts.

Every tool takes `--ver e2|e3` (default e3, the owner's car). The flag is removed from sys.argv on import, so the
scripts' own argument handling is unchanged.
  ROOT  project root          VER  'e2' / 'e3'
  VDIR  re/<ver>/             IMG  path of the full 256 KB image analysed for that version
"""
import os, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
IMAGES = {
    'e2': 'logan16_S110140011A_E2_full.bin',
    'e3': 'logan16_S110140023A_E3_full.bin',
}
VER = 'e3'
for _i, _a in enumerate(sys.argv):
    if _a == '--ver' and _i + 1 < len(sys.argv):
        VER = sys.argv[_i + 1].lower()
        del sys.argv[_i:_i + 2]
        break
    if _a.startswith('--ver='):
        VER = _a.split('=', 1)[1].lower()
        del sys.argv[_i]
        break
if VER not in IMAGES:
    sys.exit(f'unknown --ver {VER!r}; use one of {", ".join(IMAGES)}')
VDIR = os.path.join(ROOT, 're', VER)
IMG = os.path.join(ROOT, 'firmware', 'extracted', IMAGES[VER])
QDIR = os.path.join(ROOT, 'quarantine', 'immobilizer', VER)
