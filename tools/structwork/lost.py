"""What a patch takes away without changing a byte: members, virtual slots and bases of types that stay, pragmas, comments.

Equal objects do not show any of this. The gate refuses a patch only for members and slots that go from a type which keeps its
name (unless the shard names the type in `may_lose`); everything else is listed for the reader of the patch."""
import collections
import difflib
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from structnotes import cxx  # noqa: E402

COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//([^\n]*)|/\*(.*?)\*/', re.S)
PADDING = re.compile(r'(?:_*(?:pad|unk|unknown|unused|gap|fill|filler|reserved|field)_?|[pf])(?:0x)?[0-9a-f]*_?\Z', re.I)
PRAGMA = re.compile(r'(?m)^[ \t]*#[ \t]*pragma\b[^\n]*')
ADDRESS = re.compile(r'(?<![0-9A-Za-z_])(?:0x)?0{0,2}([4-9A-Ba-b][0-9A-Fa-f]{5})(?![0-9A-Za-z])')
IN_NAME = re.compile(r'(?<![0-9A-Fa-f])(?:00)?([4-9A-Ba-b][0-9A-Fa-f]{5})(?![0-9A-Fa-f])')
DECOMPILER = re.compile(r'Removing unreachable|\AWARNING|\A(?:Could not|Subroutine does not|globals starting|Unable to|Unknown calling|Inlined|Recovered|Type propagation)')
TOOL = re.compile(r'vtypes\.py|OpenSC4 ABI|end generated|\Aslot\b|\A@@|\A(?:submitted|merge-into|merge-vas|replaces-volatile):|\A[-+]?(?:0x)?[0-9a-fA-F]+:?\Z|\A\W*\Z')


def comments(text):
    """[(offset, text on one line)]"""
    out = []
    for m in COMMENT.finditer(text):
        if m.lastindex:
            c = ' '.join(re.sub(r'(?m)^[ \t]*\*(?!/)', ' ', m.group(m.lastindex)).split()).strip('/*!< ')
            if c:
                out.append((m.start(), c))
    return out


def addresses(text):
    return {a.upper() for a in ADDRESS.findall(text)}


def kind(comment):
    return 'tool' if DECOMPILER.search(comment) else 'address' if addresses(comment) else 'tool' if TOOL.search(comment) else 'text'


# --- types

def slots(tokens, macros, seen=()):
    """virtual functions in a list of tokens; macros that write some are counted as what they stand for"""
    n = 0
    for t in tokens:
        if t == 'virtual':
            n += 1
        elif t in macros and t not in seen and t not in cxx.KEYWORDS:
            n += slots(cxx.tokens(macros[t]), macros, tuple(seen) + (t,))
    return n


def members(body, macros):
    """([(name, tokens without the name)], virtual functions) of a class body"""
    out, n = [], 0
    for names, t in cxx.members(body):
        n += slots(t[:t.index('(')] if '(' in t and '{' in t else t, macros)
        if 'operator' in t:
            k = t.index('operator')
            names = (''.join(t[k:t.index('(', k + 2) if '(' in t[k + 2:] else k + 2]),)
        for x in names or (' '.join(t),):
            out.append((cxx.bare(x), tuple(cxx.bare(y) for y in t if y != x)))
    return out, n


def home(src, name, heads):
    """the source that defines the type: this one, or a header that it includes, directly or not"""
    todo, seen = [src], set()
    while todo:
        s = todo.pop(0)
        if name in s.types:
            return s
        for i in s.includes:
            i = i.replace('\\', '/')
            if i in heads and i not in seen:
                seen.add(i)
                todo.append(heads[i])
    return None


def inherited(src, bases, seen=(), heads={}):
    """names of the members and number of the slots that the bases have, in this file or in the headers {name in #include: Source}"""
    names, n = set(), 0
    for b in re.findall(r'\w+', bases):
        s = home(src, b, heads) if b not in seen and b not in ('public', 'private', 'protected', 'virtual', 'std') else None
        if s:
            m, k = members(s.types[b][1], s.macros)
            more, deep = inherited(s, s.types[b][0], tuple(seen) + (b,), heads)
            names |= {x for x, _ in m} | more
            n += k + deep
    return names, n


def missing(old, new, also=()):
    """names of members that are gone and were not merely renamed, retyped or moved to a base"""
    have, left = collections.Counter(x for x, _ in new), []
    for x, _ in old:
        left.append(not have[x] and x not in also)
        have[x] -= 1 if have[x] else 0
    was = collections.Counter(x for x, _ in old)
    a, b = [x for x, _ in old], [x for x, _ in new]
    out = []
    for op, i, j, k, l in difflib.SequenceMatcher(None, a, b, False).get_opcodes():
        if op in ('delete', 'replace'):
            gone = [q for q in range(i, j) if left[q] and not PADDING.match(a[q])]
            free = [q for q in range(k, l) if not was[b[q]]]     # new names at the same place: renamed
            for q in list(gone):
                same = next((r for r in free if new[r][1] == old[q][1]), None)
                if same is not None:
                    gone.remove(q)
                    free.remove(same)
            out += [a[q] for q in gone[len(free):]]
    return out


def pairs(a, b):
    """[(type before, type after)] that are the same type: by name, by name without address, or as the class of the same function"""
    out = {n: n for n in a.types if n in b.types}
    by = collections.defaultdict(list)
    for n in b.types:
        if n not in out:
            by[cxx.bare(n)].append(n)
    for n in a.types:
        if n not in out and len(by[cxx.bare(n)]) == 1:
            out[n] = by[cxx.bare(n)][0]
    first = lambda s, va: next((t for t in s.types if s.placed.get(va) and cxx.bare(t) == s.placed[va][0]['qual'].rpartition('::')[0]), None)
    for va in a.placed:
        x, y = first(a, va), first(b, va)
        if x and y and x not in out and y not in out.values():
            out[x] = y
    return out


def allowed(src, bases, may, heads, seen=()):
    """(the bases whose loss the shard allows, number of slots that the other bases declare)"""
    names, n = set(), 0
    for b in re.findall(r'\w+', bases):
        s = home(src, b, heads) if b not in seen else None
        if s:
            more, deep = allowed(s, s.types[b][0], may, heads, tuple(seen) + (b,))
            mine = cxx.bare(b) in may
            names |= more | ({cxx.bare(b)} if mine else set())
            n += deep + (0 if mine else members(s.types[b][1], s.macros)[1])
    return names, n


def types(a, b, may=(), old={}, new={}):
    """[(refused?, what)] about types that stay; old, new: {name in #include: Source} of the headers before and after"""
    out, may = [], {z for y in may for z in (y, cxx.bare(y))}       # with the address in the name or without
    for x, y in pairs(a, b).items():
        (bases, body, _, _), (now, text, _, _) = a.types[x], b.types[y]
        if (bases, body) == (now, text):
            continue
        name = x if x == y else '%s, now %s' % (x, y)
        m, n = members(body, a.macros)
        k, l = members(text, b.macros)
        up, more = inherited(b, now, (), new)
        was, before = inherited(a, bases, (), old)
        strict = cxx.bare(x) == cxx.bare(y) and cxx.bare(x) not in may and '*' not in may
        gone = missing(m, k, up)
        if gone:
            out.append((strict, 'type %s: member%s gone: %s' % (name, 's' * (len(gone) > 1), ', '.join(gone[:12]) + (' ... %d in all' % len(gone) if len(gone) > 12 else ''))))
        less = l + more < n + before and (l < n or cxx.bare_text(bases) == cxx.bare_text(now))
        if less and may:                                       # what a base may lose, its derived classes may lose with it
            (p, i), (q, j) = allowed(b, now, may, new), allowed(a, bases, may, old)
            less = p != q or l + i < n + j
        if less:
            out.append((strict, 'type %s: %d virtual functions, before %d' % (name, l + more, n + before)))
        v, w = [[z for z, t in q if 'virtual' in t] for q in (m, k)]
        if sorted(v) == sorted(w) and v != w:
            out.append((strict, 'type %s: virtual functions in another order' % name))
        words = lambda s: collections.Counter(z for z in cxx.bare_text(s).replace(',', ' ').split() if z not in ('public', 'private', 'protected', 'virtual'))
        rest = words(bases) - words(now)
        if rest and not (x != y and sum(words(now).values()) >= sum(words(bases).values())):
            out.append((False, 'type %s: base %s, before %s' % (name, now or 'none', bases)))
    return out


# --- comments

def owners(src):
    """[(from, to, key, what)] of everything at file level, in order"""
    m = cxx.NO_CODE.sub(lambda x: ' ' * len(x.group(0)), src.mask)
    fn = {f['a']: f for f in src.funcs}
    at = {id(f): va for va, l in src.placed.items() for f in l}
    ty = {t[2]: n for n, t in src.types.items()}
    out = []
    for k, a, b, e in cxx.items(m):
        if a in fn:
            va = at.get(id(fn[a]))
            out.append((a, e, ('fn', va or fn[a]['qual']), 'function %s' % ' '.join(x for x in (va, fn[a]['qual']) if x)))
        elif a in ty:
            out.append((a, e, ('type', ty[a]), 'type %s' % ty[a]))
        else:
            n = cxx.decl_name(m[a:b if b >= 0 else e - 1])
            out.append((a, e, ('decl', n), 'declaration %s' % n))
    return out


def gone_comments(old, new):
    """[(comment, what it belonged to, does that stay?, what it became or '')] of one file; old and new are texts with \\n"""
    a, have = comments(old), comments(new)
    b, joined = collections.Counter(c for _, c in have), ' '.join(c for _, c in have)
    left = collections.Counter(c for _, c in a) - b
    left = {c: n for c, n in left.items() if b[c] or not (len(c) > 8 and c in joined)}
    if not left:
        return []
    x, y = cxx.Source(old), cxx.Source(new) if new else None
    same = pairs(x, y) if y else {}
    keys = {k for _, _, k, _ in owners(y)} if y else set()
    rows, fresh, found = owners(x), list(b - collections.Counter(c for _, c in a)), []
    for at, c in a:
        if c in left:
            line = x.raw.rfind('\n', 0, at) + 1
            o = next((r for r in rows if r[0] <= at < r[1] or line < r[1] <= at), None) or next((r for r in rows if r[0] >= at), None)
            found.append((bool(y) if o is None else o[2] in keys or o[2][0] == 'type' and o[2][1] in same, c, o[3] if o else 'the file'))
    out = []
    for stays, c, of in sorted(found, key=lambda r: r[0]):       # of equal comments, those of what is gone went with it
        if left[c]:
            left[c] -= 1
            near = difflib.get_close_matches(c, fresh, 1, .6)
            out.append((c, of, stays, near[0] if near else ''))
    return out


def words(t):
    """(comments, addresses) of one text"""
    return {' '.join(c.split()).strip('/*!< ') for p in re.findall(r'//([^\n]*)|/\*(.*?)\*/', t, re.S) for c in p if c}, {a.upper() for a in IN_NAME.findall(t)}


def _seen(path):
    try:
        with open(path, encoding='latin-1') as f:
            return words(f.read())
    except OSError:
        return set(), set()


def project(files, jobs=2):
    """(comments, addresses) of all these files"""
    c, a = set(), set()
    if len(files) > 300:
        with ProcessPoolExecutor(jobs) as ex:
            rows = ex.map(_seen, files, chunksize=300)
            for x, y in rows:
                c |= x
                a |= y
    else:
        for x, y in map(_seen, files):
            c |= x
            a |= y
    return c, a


# --- a patch

_heads, _before = {}, {}


def _start(heads, before=None):
    global _heads, _before
    from structwork import vslots
    _heads = {n: cxx.Source(vslots.one_branch(t)) for n, t in heads.items()}
    _before = _heads if before is None else {n: _heads[n] if heads.get(n) == t else cxx.Source(vslots.one_branch(t)) for n, t in before.items()}


def grouped(rows):
    """lines for [(path, what)], each different message once, with the number of its files"""
    by = collections.OrderedDict()
    for p, w in rows:
        by.setdefault(w, []).append(p)
    return ['%s: %s' % (fs[0], w) if len(fs) == 1 else '%d files, %s ...: %s' % (len(fs), fs[0], w) for w, fs in by.items()]


def _one(job):
    """What one file loses: (types, pragmas, comments, [(type, header, members it lacks)])"""
    a, b, stays, may = job
    kinds, pragmas, gone, moved = [], [], [], []
    if stays:
        x, y = cxx.Source(a), cxx.Source(b)
        kinds = types(x, y, may, _before, _heads)
        for h in set(y.includes) - set(x.includes):
            s = _heads.get(h)
            for n, (_, body, _, _) in x.types.items() if s else ():
                t = s.types.get(cxx.bare(n))
                if t and not any(cxx.bare(n) == cxx.bare(k) for k in y.types):        # which of its members does the shared type not have?
                    moved.append((cxx.bare(n), h, set(missing(members(body, x.macros)[0], members(t[1], s.macros)[0], inherited(s, t[0], (), _heads)[0]))))
        x, y = [collections.Counter(' '.join(q.split()) for q in PRAGMA.findall(cxx.clean(t)[0])) for t in (a, b)]
        pragmas = ['%s%s' % (q, ' (%d times)' % n if n > 1 else '') for q, n in (x - y).items() if 'code_seg' not in q]
    return kinds, pragmas, gone_comments(a, b), moved


def scan(old, new, may=(), everything=None, heads={}, jobs=2, before=None):
    """old, new: {path: bytes or None}. everything() -> (comments, addresses) of the project after the patch and the addresses in its
    tables; heads, before: {name in #include: text} of the project headers after and before. Returns a dict: refused, types (reports about types that stay),
    pragmas, shared (private types that went for one in a header), comments (of things that stay), project (comments that are nowhere
    any more), reworded."""
    d = dict(refused=[], types=[], pragmas=[], comments=[], project=[], reworded=0)
    lost, moved = [], collections.defaultdict(collections.Counter)
    text = lambda t: (t or b'').decode('latin-1').replace('\r\n', '\n')
    todo = [p for p in sorted(old) if old[p] is not None and old[p] != new.get(p)]
    work = [(text(old[p]), text(new.get(p)), new.get(p) is not None, may) for p in todo]
    if len(work) > 300 and jobs > 1:
        with ProcessPoolExecutor(jobs, initializer=_start, initargs=(heads, before)) as ex:
            rows = list(ex.map(_one, work, chunksize=20))
    else:
        _start(heads, before)
        rows = list(map(_one, work))
    for p, (kinds, pragmas, gone, kin) in zip(todo, rows):
        for bad, w in kinds:
            d['refused' if bad else 'types'].append((p, w))
        d['pragmas'] += [(p, q) for q in pragmas]
        for t, h, lacks in kin:
            moved[t, h].update({''} | lacks)
        for c, o, stays, became in gone:
            if became and addresses(c) <= addresses(became):
                d['reworded'] += 1
            else:
                lost.append((p, c, o, stays))
    d['shared'] = [dict(type=t, header=h, files=n[''], lacks={k: v for k, v in n.most_common() if k}) for (t, h), n in sorted(moved.items())]
    texts = {c for _, c, _, _ in lost}
    have, known, tables = everything() if texts and everything else (set(), set(), set())
    nowhere = texts - have
    for p, c, o, stays in lost:
        row = dict(path=p, of=o, comment=c, kind=kind(c), nowhere=c in nowhere, address_gone=sorted(addresses(c) - known), unknown=sorted(addresses(c) - known - tables))
        if stays:
            d['comments'].append(row)
        if row['nowhere']:
            d['project'].append(row)
    return d


def show(d, limit=25):
    """lines for people"""
    out = []

    def block(title, rows):
        if rows:
            out.append('%s: %d' % (title, len(rows)))
            out.extend(['  ' + r for r in rows[:limit]] + ['  ... the report lists all'] * (len(rows) > limit))
    short = lambda p: p.replace('reconstruction/', '')
    line = lambda r: '%s, %s: %s%s' % (short(r['path']), r['of'][:60], r['comment'][:110], '  [%s]' % ' '.join(r['address_gone']) if r['address_gone'] else '')
    block('LOOK, taken from types that stay', ['%s: %s' % (short(p), w[:170]) for p, w in d['types']])
    block('LOOK, private types replaced by one that lacks some of their members', [
        'type %s by that of %s in %d files: without %s' % (r['type'], r['header'], r['files'], ', '.join('%s (%d)' % x for x in list(r['lacks'].items())[:15])) for r in d['shared'] if r['lacks']])
    block('LOOK, pragmas that are gone', ['%s: %s' % (short(p), w[:120]) for p, w in d['pragmas']])
    real = [r for r in d['comments'] if r['kind'] != 'tool' or 'OpenSC4' in r['comment']]
    block('LOOK, comments gone from what stays', [line(r) for r in real])
    seen = {id(r) for r in real}
    nowhere = {}
    for r in d['project']:
        nowhere.setdefault(r['comment'], r)
    rest = [r for r in nowhere.values() if id(r) not in seen]
    here = [r for r in nowhere.values() if r['kind'] == 'address']
    block('WARNING, a comment is gone that was the only mention of an address, no source and no table has it now', [line(r) for r in here if r['unknown']])
    block('comments that were the only mention of an address in the source; a table still has it', [line(r) for r in here if r['address_gone'] and not r['unknown']])
    block('other comments with an address that are nowhere any more', [line(r) for r in rest if r['kind'] == 'address' and not r['address_gone']])
    block('other comments that are nowhere any more', [line(r) for r in rest if r['kind'] == 'text'])
    n = sum(r['kind'] == 'tool' for r in rest)
    if n or d['reworded']:
        out.append('comments by tools (decompiler warnings, slot numbers) that are nowhere any more: %d; comments reworded: %d' % (n, d['reworded']))
    return out
