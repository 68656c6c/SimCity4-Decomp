"""What the compiler could see of each function a function calls: lines for the packet.

    python tools/callees.py <VA> [VA ...]

From work/gx/origfiles.tsv (tools/origfiles.py: the original source file and header of each function, from
the Mac debug map) and the direct callees of the function: the `callees` column of work/fndb.tsv, plus the
`call 0x...` targets of the original assembly when the caller has it. Per callee one line:

  same file, above     the same original source file and a lower address: its body stood above the caller
                       and was visible to the compiler, which still made a call. Keep the body in the file.
  same file, below     the same file and a higher address: only its declaration was visible.
  header               the original wrote it inline in a header: its body is visible wherever the header is
                       included, here as well.
  other file           compiled in another source file: it could not be expanded here. Declare it without a
                       body.

cl 13.10 lays the functions of one source file out in source order, which is what "lower address = above"
rests on. A line is as right as the pairing of the Windows and the Mac function (docs/original-files.md):
evidence, never an instruction. Callees without a pairing are counted, not guessed.
"""
import os
import re
import sys

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_OF = None


def table(path=None):
    """origfiles.load(), or {} when the table is not there."""
    global _OF
    if path is None and _OF is not None:
        return _OF
    import origfiles
    try:
        t = origfiles.load(path)
    except (SystemExit, OSError, StopIteration):
        t = {}
    if path is None:
        _OF = t
    return t


def targets(row, asm=None):
    """Direct callees of the fndb row, in address order: column `callees` and, when given, the assembly's calls."""
    va = row['va'].upper().zfill(8)
    vas = {x.upper().zfill(8) for x in (row.get('callees') or '').split() if re.fullmatch(r'[0-9A-Fa-f]{6,8}', x)}
    vas |= {'%08X' % int(m, 16) for m in re.findall(r'\bcall 0x([0-9a-fA-F]+)', asm or '')}
    return sorted(vas - {va})


def base(path):
    return path.replace('\\', '/').rsplit('/', 1)[-1]


def lines(row, asm=None, of=None, names=None, limit=24):
    """Packet lines for one fndb row; [] when no callee has a pairing. names: {VA: our name} for the callees."""
    of = table() if of is None else of
    va = row['va'].upper().zfill(8)
    me = of.get(va)
    out, unknown = [], 0
    for t in targets(row, asm):
        o = of.get(t)
        if not o or not (o.get('unit') or o.get('header')):
            unknown += 1
            continue
        if (o.get('header') or '').startswith('/'):
            how = 'library template (Mac system header %s; another standard library there: says little)' % base(o['header'])
        elif o.get('header'):
            how = 'header: inline in %s (body visible wherever it is included)' % o['header']
        elif not me or not me.get('unit'):
            how = 'in %s (the file of this function is not known)' % base(o['unit'])
        elif o['unit'] != me['unit']:
            how = 'other file: %s (could not be expanded here: declare it without a body)' % base(o['unit'])
        elif t < va:
            how = 'same file, above: its body was visible to the compiler, which still called it (keep the body in the file)'
        else:
            how = 'same file, below: only its declaration was visible'
        sig = o.get('signature') or (names or {}).get(t, '')
        out.append('  %s %s: %s' % (t, sig[:70], how))
    if not out:
        return []
    head = '## callee visibility (original files, work/gx/origfiles.tsv; evidence, not an instruction: docs/original-files.md)'
    here = 'this function: %s%s' % (me['unit'] if me and me.get('unit') else 'original file not known',
                                   ', written inline in %s' % me['header'] if me and me.get('header') else '')
    more = ['  ... and %d more' % (len(out) - limit)] if len(out) > limit else []
    tail = ['  (%d callees without a pairing: nothing known)' % unknown] if unknown else []
    return [head, here] + out[:limit] + more + tail


def main(a=None):
    a = sys.argv[1:] if a is None else a
    if not a:
        print(__doc__.split('\n\n')[1])
        return 2
    sys.path.insert(0, os.path.join(D, 'tools'))
    import tried
    db = tried.load()
    for x in a:
        va = x.upper().replace('0X', '').zfill(8)
        if va not in db:
            print('%s: not a function start in work/fndb.tsv' % va)
            continue
        print('\n'.join(lines(db[va], names={k: r.get('name', '') for k, r in db.items()})
                        or ['%s: no callee with a pairing' % va]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
