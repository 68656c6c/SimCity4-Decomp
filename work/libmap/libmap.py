#!/usr/bin/env python3
"""Which original library and source file each function comes from (docs/library-reconstruction.md).

Reads tracked files only: work/fndb.tsv, names/mac64_*.tsv, reconstruction/place/libs/ranges.txt.
Writes work/libmap/files.tsv and libs.tsv (addresses and file names only) and prints the coverage.
Run from the repository root; --tree PATH also writes one line per function."""
import collections, csv, re, statistics, sys

def table(path):
    lines = [l.rstrip('\n') for l in open(path, encoding='utf-8') if not l.startswith('#')]
    return list(csv.DictReader(lines, delimiter='\t', quoting=csv.QUOTE_NONE))

def folder(path):
    return path.rsplit('/', 1)[0]

funcs = sorted(table('work/fndb.tsv'), key=lambda f: int(f['va'], 16))
pairs = {r['va']: r for r in table('names/mac64_pairs.tsv')}
pairs2 = {r['va']: r for r in table('names/mac64_pairs_2.tsv')}
several = collections.defaultdict(set)
for r in table('names/mac64_several.tsv'):
    several[r['va']].add(r['source_file'])
placed = set()
for line in open('reconstruction/place/libs/ranges.txt', encoding='utf-8'):
    m = re.match(r'([0-9A-F]{8}) \w+ text\s+# \S+ [^:]+:', line)
    if m:
        placed.add(int(m[1], 16))

for f in funcs:
    f['addr'], f['bytes'] = int(f['va'], 16), int(f['size'] or 0)
    f['file'] = f['evidence'] = f['between_file'] = f['between_dir'] = None
    f['shared'] = len(several.get(f['va'], ())) > 1
    if f['va'] in pairs:
        f['file'] = pairs[f['va']]['source_file']
        clues = set(pairs[f['va']]['clues'].split(','))
        f['evidence'] = 'content' if clues - {'file', 'slot', ''} else 'position'
    elif f['va'] in pairs2:
        f['file'] = pairs2[f['va']]['source_file']
        f['evidence'] = 'content' if pairs2[f['va']]['class'] in ('sure', 'likely') else 'position'

# a pair that rests on more than the file and the table slot, at an address with one Mac file
solid = [f for f in funcs if f['file'] and f['evidence'] == 'content' and not f['shared']]
index = [i for i, f in enumerate(funcs)
         if f['kind'] == 'code' and f['file'] and f['evidence'] == 'content' and not f['shared']]
for i, j in zip(index, index[1:]):
    for f in funcs[i + 1:j]:
        if funcs[i]['file'] == funcs[j]['file']:
            f['between_file'] = funcs[i]['file']
        elif folder(funcs[i]['file']) == folder(funcs[j]['file']):
            f['between_dir'] = folder(funcs[i]['file'])

# library blocks: the majority directory of 31 neighbouring solid pairs
blocks = []
for i, f in enumerate(solid):
    window = [folder(g['file']) for g in solid[max(0, i - 15):i + 16]]
    label = collections.Counter(window).most_common(1)[0][0]
    if blocks and blocks[-1][0] == label:
        blocks[-1][2] = f['addr']
        blocks[-1][3] += 1
        blocks[-1][4] += folder(f['file']) == label
    else:
        blocks.append([label, f['addr'], f['addr'], 1, int(folder(f['file']) == label)])
with open('work/libmap/libs.tsv', 'w', encoding='utf-8', newline='\n') as out:
    out.write('# library blocks in link order; edges are approximate (work/libmap/libmap.py)\n')
    out.write('dir\tfirst\tlast\tpairs\tsame_dir\n')
    for b in blocks:
        if b[3] >= 8:
            out.write('%s\t%06X\t%06X\t%d\t%d\n' % tuple(b))

by_file = collections.defaultdict(list)
for f in solid:
    by_file[f['file']].append(f)
with open('work/libmap/files.tsv', 'w', encoding='utf-8', newline='\n') as out:
    out.write('# source files of the Mac pairs, in link order; first and last leave out far strays (work/libmap/libmap.py)\n')
    out.write('file\tfirst\tlast\tfuncs\tbytes\n')
    median = lambda members: statistics.median(f['addr'] for f in members)
    for name, members in sorted(by_file.items(), key=lambda item: median(item[1])):
        middle = median(members)
        core = [f['addr'] for f in members if abs(f['addr'] - middle) < 0x8000] or [f['addr'] for f in members]
        out.write('%s\t%06X\t%06X\t%d\t%d\n' % (name, min(core), max(core), len(members), sum(f['bytes'] for f in members)))

def tier(f):
    if f['file'] and f['evidence'] == 'content' and not f['shared']:
        return '1 file: pair with a content clue'
    if f['file'] and f['between_file'] == f['file']:
        return '2 file: position pair, neighbours agree'
    if f['file'] and not f['shared']:
        return '3 file: position pair alone'
    if f['between_file']:
        return '4 file: interpolated'
    if f['between_dir']:
        return '5 directory only (interpolated)'
    if f['file']:
        return '6 several files (folded bodies)'
    if f['addr'] in placed:
        return '7 placed library object'
    return '8 none'

code = [f for f in funcs if f['kind'] == 'code']
for region in ('game', 'framework'):
    members = [f for f in code if f['region'] == region]
    count, size = collections.Counter(), collections.Counter()
    for f in members:
        count[tier(f)] += 1
        size[tier(f)] += f['bytes']
    print('%s: %d functions, %d bytes' % (region, len(members), sum(f['bytes'] for f in members)))
    for key in sorted(count):
        print('  %-42s %6d %9d' % (key, count[key], size[key]))

if '--tree' in sys.argv:
    with open(sys.argv[sys.argv.index('--tree') + 1], 'w', encoding='utf-8', newline='\n') as out:
        out.write('va\tsize\tregion\tfile\tevidence\n')
        for f in code:
            if f['file']:
                row = (f['file'], f['evidence'] + ('-shared' if f['shared'] else ''))
            elif f['between_file']:
                row = (f['between_file'], 'interpolated')
            else:
                continue
            out.write('\t'.join((f['va'], str(f['bytes']), f['region']) + row) + '\n')
