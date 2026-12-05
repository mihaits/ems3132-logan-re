"""Port name files from one version to another through the port_match.py maps.

  python -I re/tools/port_names.py <match_dir> <src_names_dir> <dst_names_dir>

For every <src>/*.json a <dst>/*.json with the same name is written:
  functions  through func_map.tsv; conf kept for hash/call-sequence matches, and for neighbour/gap/similar
             matches with L2 similarity >= 0.9; one step lower otherwise
  ram        0xC000-0xFFFF through addr_map.tsv (top candidate needs >= 80 % of the votes); SFRs/ESFRs unchanged
  cal        offsets through addr_map.tsv (16-bit data addresses: 0x0000-0x3FFF = cal 0x0000-0x3FFF,
             0x8000-0xBFFF = cal 0x4000-0x7FFF)
Each ported entry gets "e2" (source address) and "port" (match method) fields; the description is unchanged.
Entries that could not be ported are listed in <dst>/../port/not_ported_<file>.tsv.
"""
import collections, json, os, sys

DOWN = {'final': 'high', 'high': 'med', 'med': 'low', 'medium': 'low', 'low': 'low'}
STRONG = ('hash_L0', 'hash_L1', 'hash_L2', 'callseq')


def main():
    md, src, dst = sys.argv[1:4]
    fm = {}
    for l in list(open(os.path.join(md, 'func_map.tsv')))[1:]:
        a, b, how, s = l.split('\t')[:4]
        fm[int(a, 16)] = (int(b, 16), how, float(s))
    am = {}
    for l in list(open(os.path.join(md, 'addr_map.tsv')))[1:]:
        a, b, n, t = l.split('\t')[:4]
        if int(n) / int(t) >= 0.8:
            am[int(a, 16)] = int(b, 16)

    def is_sfr(a):
        return a >= 0xFE00 or 0xF000 <= a < 0xF200

    def cal16(off):
        return off if off < 0x4000 else off - 0x4000 + 0x8000

    def from16(a):
        if a < 0x4000:
            return a
        if 0x8000 <= a < 0xC000:
            return a - 0x8000 + 0x4000
        return None

    os.makedirs(dst, exist_ok=True)
    pdir = os.path.join(dst, '..', 'port')
    os.makedirs(pdir, exist_ok=True)
    stats = collections.Counter()
    for fn in sorted(os.listdir(src)):
        if not fn.endswith('.json'):
            continue
        d = json.load(open(os.path.join(src, fn), encoding='utf-8'))
        out, miss = {}, []
        for sect, ents in d.items():
            if not isinstance(ents, dict):
                out[sect] = ents
                continue
            o = out.setdefault(sect, {})
            for k, v in ents.items():
                if isinstance(v, str):
                    v = {'name': v}
                v = dict(v)
                try:
                    a = int(str(k), 16)
                except ValueError:
                    miss.append((sect, k, v.get('name', ''), 'bad address')); continue
                nb, how = None, None
                if sect == 'functions':
                    if 0x10000 <= a < 0x100000:
                        a += 0x100000
                    if a in fm:
                        nb, how, s = fm[a]
                        if how not in STRONG and s < 0.9:
                            v['conf'] = DOWN.get(v.get('conf', 'low'), 'low')
                    key = f'0x{nb:06x}' if nb is not None else None
                elif sect == 'ram':
                    if is_sfr(a):
                        nb, how = a, 'sfr'
                    elif a in am:
                        nb, how = am[a], 'operand'
                    key = f'0x{nb:04x}' if nb is not None else None
                elif sect == 'cal':
                    if a >= 0x108000:
                        a -= 0x108000
                    elif 0x8000 <= a < 0x10000:
                        a -= 0x8000
                    b16 = am.get(cal16(a))
                    if b16 is not None and from16(b16) is not None:
                        nb, how = from16(b16), 'operand'
                    key = f'0x{nb:04x}' if nb is not None else None
                else:
                    key = None
                if key is None:
                    miss.append((sect, k, v.get('name', ''), 'no match'))
                    stats[(sect, 'missed')] += 1
                    continue
                v['e2'] = str(k)
                v['port'] = how
                o[key] = v
                stats[(sect, 'ported')] += 1
        json.dump(out, open(os.path.join(dst, fn), 'w', encoding='utf-8'), indent=1, ensure_ascii=False)
        if miss:
            with open(os.path.join(pdir, f'not_ported_{fn[:-5]}.tsv'), 'w', encoding='utf-8') as f:
                f.write('section\te2_addr\tname\treason\n')
                for r in miss:
                    f.write('\t'.join(map(str, r)) + '\n')
    print(dict(sorted(stats.items())))


if __name__ == '__main__':
    main()
