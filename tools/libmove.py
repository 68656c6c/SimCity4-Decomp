"""Move integrated sources into their library tree (layout A, docs/library-reconstruction.md, LR00).

    python tools/libmove.py <list.tsv>|libraries [--apply]

libraries: every source that work/libmap/sources.tsv puts into a library of reconstruction/archives.txt (run work/libmap/sources.py first) and that is not there yet.

list.tsv: one line per source, "<source> TAB <directory>", for example
    src/o1/cGZLog/GZLog.cpp <TAB> GZFrame/Tools/GZLog/source
Other columns are ignored, lines starting with # too.
Without --apply it only checks and prints. File names stay: objects, place/src/*.map and the link order go by file name.
It moves the files and rewrites their paths in decompiled.txt, symbols_src.txt, work/credits.tsv, names/from_removed_declarations.tsv and
the first line of their place/src/*.map. Comments in headers and old reports that name a path are left alone.
Then run sync and build: the result must be byte-identical (rule 3: a move is its own commit).
work/libmap/sources.tsv and the name tables are not rewritten: run their scripts again afterwards.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402
import mklibs  # noqa: E402

DIR = re.compile(r'[A-Za-z0-9_][A-Za-z0-9_.-]*(?:/[A-Za-z0-9_][A-Za-z0-9_.-]*)*\Z')     # (no brackets: [gimex] is not a path)


def library_rows(lines, folders):
    """"<source> TAB <directory>" for the rows of sources.tsv whose directory belongs to a library. folders: of mklibs.table()"""
    out, unknown = [], set()
    for line in lines:
        w = line.rstrip('\r\n').split('\t')
        if line.startswith('#') or len(w) < 2:
            continue
        d = re.sub(r'^\[(gimex|codex)\]/', lambda m: m.group(1).capitalize() + '/', w[1])       # (the compile records give no more than gimex\cmn)
        if d in folders:
            out.append('%s\t%s' % (w[0], d))
        elif d.startswith(('GZFrame/', 'Gimex/', 'Codex/')):
            unknown.add(d)
    if unknown:
        sys.exit('no library for %s: add a line to reconstruction/archives.txt' % ', '.join(sorted(unknown)))
    return out


def plan(path):
    """{old rel: new rel}; exits on anything unclear"""
    moves, bad = {}, []
    if path == 'libraries':
        with open(os.path.join(layout.WORK, 'libmap', 'sources.tsv'), encoding='utf-8') as f:
            lines = library_rows(f, mklibs.table()[0])
    else:
        with open(path, encoding='utf-8') as f:
            lines = f.readlines()
    for n, line in enumerate(lines, 1):
        w = line.rstrip('\r\n').split('\t')
        if line.startswith('#') or len(w) < 2 or w[0] == 'source':
            continue
        src, d = w[0], w[1].strip('/')
        if not os.path.isfile(os.path.join(layout.RECON, *src.split('/'))) or not src.startswith('src/'):
            bad.append('line %d: no source %s' % (n, src))
        elif not DIR.match(d) or d.split('/')[0] in layout.SETS:
            bad.append('line %d: %r is not the directory of a library' % (n, d))
        elif layout.set_of(src) != layout.set_for_file(os.path.join(layout.RECON, *src.split('/'))):
            bad.append('line %d: %s: its first line does not give the flags of its folder' % (n, src))
        elif src in moves:
            bad.append('line %d: %s is listed twice' % (n, src))
        else:
            new = 'src/%s/%s' % (d, src.rsplit('/', 1)[1])
            if new != src:
                moves[src] = new
    if bad:
        sys.exit('\n'.join(bad[:20]) + '\n%d problem(s), nothing moved' % len(bad))
    return moves


def rewrite(path, moves, pat):
    """replace whole paths only; keeps line ends and encoding"""
    with open(path, encoding='latin-1', newline='') as f:
        old = f.read()
    n = [0]

    def sub(m):
        if m.group(0) in moves:
            n[0] += 1
        return moves.get(m.group(0), m.group(0))
    new = pat.sub(sub, old)
    if new != old:
        with open(path, 'w', encoding='latin-1', newline='') as f:
            f.write(new)
    return n[0]


def main(a):
    if not a or a[0].startswith('-'):
        sys.exit(__doc__)
    moves = plan(a[0])
    print('%d sources to move into %d directories' % (len(moves), len({m.rsplit('/', 1)[0] for m in moves.values()})))
    if '--apply' not in a:
        for o, n in list(moves.items())[:10]:
            print('  %s -> %s' % (o, n))
        return
    for o, n in moves.items():
        dst = os.path.join(layout.RECON, *n.split('/'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        os.rename(os.path.join(layout.RECON, *o.split('/')), dst)
        d = os.path.dirname(os.path.join(layout.RECON, *o.split('/')))
        if not os.listdir(d):
            os.rmdir(d)
    pat = re.compile(r'src/[^\s]+\.(?:cpp|c)\b', re.I)
    for f in ('reconstruction/decompiled.txt', 'reconstruction/symbols_src.txt', 'work/credits.tsv', 'names/from_removed_declarations.tsv'):
        f = os.path.join(layout.ROOT, *f.split('/'))
        if os.path.exists(f):
            print('%s: %d paths' % (os.path.basename(f), rewrite(f, moves, pat)))
    stems = {os.path.splitext(os.path.basename(o))[0].lower() for o in moves}
    d = os.path.join(layout.RECON, 'place', 'src')
    print('place/src: %d paths' % sum(rewrite(os.path.join(d, f), moves, pat) for f in os.listdir(d) if f[:-4].lower() in stems))


if __name__ == '__main__':
    main(sys.argv[1:])
