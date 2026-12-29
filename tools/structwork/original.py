"""Method names a patch gives to addresses, against the original names (tools/name_evidence.py, which weighs the class tables).

Reported is what the patch brings: a name that differs from the known one, unless the function had that name before. Shared bodies,
corrected table rows and functions that only pass a call on count as in the evidence tool. The bytes cannot show any of this."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from structnotes import cxx  # noqa: E402

DECLARED = re.compile(r'(~?\w+)[ \t]*\([^;{}\n]*\)[^;{}()\n]*(?:;|\{[^{}\n]*\})[ \t]*//[ \t]*(?:0x)?(?:00)?([4-9A-Ba-b][0-9A-Fa-f]{5})\b')
_app = None


def app():
    global _app
    if _app is None:
        import name_evidence
        _app = name_evidence.App()
    return _app


def given(text):
    """{(address, name)} a source gives: functions placed there, and methods declared with their address in a comment behind them"""
    s = cxx.Source(text)
    out = {(va, f['qual']) for va, l in s.placed.items() for f in l if f['qual']}
    if '//' in text:
        for t, (_, _, a, e) in s.types.items():
            out |= {('00' + m.group(2).upper(), '%s::%s' % (cxx.bare(t), m.group(1))) for m in DECLARED.finditer(s.raw[a:s.raw.find('\n', e) if e < len(s.raw) else e])}
    return out


def rows(old, new):
    """[(path, address, name before or '', name now)] for the names that are new; old, new: {path: bytes or None}"""
    out = []
    for p in sorted(new):
        a, b = [(t or b'').decode('latin-1').replace('\r\n', '\n') for t in (old.get(p), new[p])]
        if a != b:
            x, y = given(a), given(b)
            was = {}
            for va, n in sorted(x):
                was.setdefault(va, n)
            out += [(p, va, was.get(va, ''), n) for va, n in sorted(y - x)]
    return out


def compare(changes):
    """[(path, address, text)] for the changes [(path, address, name before, name now)] that leave the known name"""
    if not changes:
        return []
    import name_evidence as tool
    from nameproof import sources
    e, out, told = app(), [], set()
    for path, va, old, new in changes:
        now, was = tool.own(new), tool.own(old) if old else ('', '')
        if va not in e.d.size or (va, now) in told or now == was or tool.MADE.match(now[1]) or tool.HANDLER.match(new) or \
                tool.rules and tool.rules.FORWARDING.search(new):
            continue
        cs = e.candidates(va)
        state = e.m.state(va, cs)
        if state not in ('original', 'shared'):
            continue
        good = [c['name'] for c in cs if c['grade'] in tool.AVAILABLE]
        users = {m for _, _, l in e.m.users(va, good[0]) for m in l.split(', ') if m} if state == 'shared' else set()
        fits = lambda n: any(sources.same(n, g) for g in good) or n[1].lstrip('_') in users
        best = '%s (%s, %s)' % (tool.full(good[0]), cs[0]['grade'], cs[0]['situation'])
        if not fits(now):
            if was[1] and not fits(was) and (sources.same(now, was) or tool.category(new) == 'generated'):
                continue                                       # no better and no worse than before
            told.add((va, now))
            out.append((path, va, 'named %s, original %s%s' % (new, best, '; the name before was right' if was[1] and fits(was) else '')))
        elif now[0] and now[0] != was[0] and state == 'original' and good[0][0] and e.m.proves_class(va, good[0]):
            up, c = e.d.above, good[0][0]
            if c != now[0] and c not in up.get(now[0], ()) and now[0] not in up.get(c, ()) and re.match(r'c[A-Z]', now[0]):
                told.add((va, now))
                out.append((path, va, 'is in class %s, original %s' % (new.rpartition('::')[0], best)))
    return out


def from_objects(res, names):
    """the same changes as the linker names show them; res: results of trees.check, names: objeq.Names"""
    from nameproof import sources
    out = []
    for r in res:
        for a, l in r.get('ren', {}).items():
            for b in l:
                va = r.get('bind', {}).get(b) or names.at.get(a)
                if va and b[0] in '?@_':
                    out.append((r['path'], '%08X' % va, sources.undecorate(a), sources.undecorate(b)))
    return out


def show(found, limit=40):
    if not found:
        return []
    return ['LOOK, names that differ from the original ones: %d' % len(found)] + ['  %s %s: %s' % (va, p.rsplit('/', 1)[-1], w) for p, va, w in found[:limit]] + \
        ['  ... the report lists all'] * (len(found) > limit)
