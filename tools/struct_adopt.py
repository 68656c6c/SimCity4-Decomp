"""adopt: let sources use a shared header in place of their private copies of its types, without a reader.

    adopt plan <header> [--folder game/] [--list F] [--from-include H]    what would be tried; changes nothing
    adopt run  <header> [--folder game/] [--list F] [--from-include H] [--batch 40] [--jobs 2] [--limit N] [--spread] [--retry]
               [--drop-members] [--new-names]                             compare the objects, write the EQUAL ones
    adopt show <header>                                                  what the runs so far found; changes nothing

<header> is a path below reconstruction/include (cRZString.h). A source qualifies when it defines a type that the header
defines itself; private copies of types from headers that header includes go too. The rewrite takes those definitions out and
puts `#include "<header>"` where the first one stood; nothing else changes. --from-include H also takes sources that include H
(an older shared header) and exchanges that line.

`run` gives the rewritten text to the object check of `./sc4 struct check` (before: HEAD) without writing it. A source is
written only when its verdict is EQUAL and the file still holds the bytes the rewrite was made from, in one step. Nothing else
in the working tree is touched at any time, so a run can be stopped or killed at any point and leaves nothing to put back.
Verdicts and the first lines of the difference go to .local/structural/adopt/<header>.tsv: that list is the work left for a
person or a model, with the reason.

EQUAL is about the object of one source. Two things it leaves open are not taken unless asked for:
  --drop-members   also rewrite sources whose private copy declares members the header lacks (the names would be lost;
                   better: add them to the header first). Without it such sources are counted as HAS OWN MEMBERS.
  --new-names      also keep rewrites that give an address a linker name it did not have. The names of everything kept in
                   one run must then agree; `./sc4 struct register` and a full build have to follow before a commit.
Comments inside a removed definition go with it either way: read the diff.

--limit takes the first N in path order; with --spread it takes N spread over all folders (the same N every time), which is
what a sample needs. A source tried before with the same text and the same header is not tried again (--retry does), unless
its result said nothing about it: a source the compiler never reached because another one of its group stopped it, an old
side that did not compile, a file that changed under the run. Those are compiled again, alone if need be. Headers must be as
in HEAD (commit a changed header first). Kept files are ordinary working-tree changes: read the diff, then
`./sc4 struct verify`. A full build stays the authority.

Not taken, with the reason in `plan`: a source the scanner cannot read, a private copy inside a namespace, a function or an
#if block, a type defined more than once, a copy under an address-suffixed name (cRZString_0067C510: the uses would have to
be renamed too), and a definition that also declares a variable (`struct T { ... } g;`).
"""
import argparse
import bisect
import collections
import hashlib
import json
import os
import re
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402
from structnotes import cxx  # noqa: E402

ROOT = layout.ROOT
INC = 'reconstruction/include'
SRC = 'reconstruction/src'
STORE = os.path.join('.local', 'structural', 'adopt')
SOURCES = ('.cpp', '.cc', '.c')
QUOTED = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', re.M)
PP = re.compile(r'(?m)^[ \t]*#[^\n]*')
BLANK_END = re.compile(r'(?:\A|\n)[ \t]*\r?\n\Z')
BLANK_START = re.compile(r'(?:[ \t]*\r?\n)*')


def read(path, root=None):
    with open(os.path.join(root or ROOT, path), 'rb') as f:
        return f.read()


def header_types(header, root=None):
    """({bare type name: header that defines it}, hash of all header texts) for a header and the project headers it includes."""
    root = root or ROOT
    types, seen, todo, h = {}, set(), [header], hashlib.sha1()
    while todo:
        rel = todo.pop(0)
        if rel in seen:
            continue
        seen.add(rel)
        try:
            raw = read(os.path.join(INC, rel), root)
        except OSError:
            if rel == header:
                raise SystemExit('adopt: %s/%s is not there' % (INC, header))
            continue                                           # a library header (<string> written with quotes): not ours
        h.update(rel.encode() + b'\0' + raw)
        text = raw.decode('latin-1').replace('\r\n', '\n')
        for name in cxx.Source(text).types:
            types.setdefault(cxx.bare(name), rel)
        for inc in QUOTED.findall(text):
            here = os.path.normpath(os.path.join(os.path.dirname(rel), inc)).replace(os.sep, '/')
            todo.append(here if os.path.isfile(os.path.join(root, INC, here)) else inc)
    return types, h.hexdigest()[:12]


def depth(mask, at):
    part = PP.sub('', mask[:at])
    return part.count('{') - part.count('}')


def rewrite(raw, header, types, from_include=None, root=None):
    """(new bytes or None, info). info: removed [type names], extra {type: [members the header does not declare]}, skip (reason)."""
    text = raw.decode('latin-1')
    crlf = '\r\n' in text
    norm = text.replace('\r\n', '\n')
    src = cxx.Source(norm)
    info = {'removed': [], 'extra': {}, 'skip': ''}
    if src.unread:
        info['skip'] = 'not scanned: ' + src.unread
        return None, info
    if '\r' in norm or len(src.code) != len(norm) or len(src.mask) != len(norm):
        info['skip'] = 'line ends the scanner does not keep in place (a lone or doubled carriage return)'
        return None, info
    hits = sorted((a, e, name) for name, (_, _, a, e) in src.types.items() if cxx.bare(name) in types)
    swap = None
    if from_include:
        swap = re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*"%s"[^\n]*\n?' % re.escape(from_include), src.code)
    if not hits and not swap:
        info['skip'] = 'defines none of its types'
        return None, info
    if hits and not swap and not any(types[cxx.bare(name)] == header for _, _, name in hits):
        info['skip'] = 'defines no type of this header itself, only of ' + ', '.join(sorted({types[cxx.bare(n)] for _, _, n in hits}))
        return None, info
    for a, e, name in hits:                                    # the scanner knows one definition per name: is it the only one?
        if len(re.findall(r'\b(?:class|struct|union|enum)\s+(?:__declspec\s*\([^()]*\)\s*)?%s\b[^;{}()]*\{' % re.escape(name), src.code)) > 1:
            info['skip'] = '%s is defined more than once (in the branches of an #if, most likely)' % name
            return None, info
    for a, e, name in hits:
        if name != cxx.bare(name):
            info['skip'] = '%s carries an address suffix: its uses would need renaming' % name
        elif depth(src.mask, a) > 0:
            info['skip'] = '%s is defined inside a namespace or a block' % name
        else:
            tail = src.mask[cxx.close(src.mask, src.mask.find('{', a)):e - 1].strip()
            if tail and not src.mask[a:a + 7].startswith('typedef'):
                info['skip'] = '%s also declares `%s`' % (name, tail[:40])
        if info['skip']:
            return None, info
    for a, e, name in hits:
        info['removed'].append(name)
    own = declared(header, types, root)
    for a, e, name in hits:
        mine = {n for names, _ in cxx.members(src.types[name][1]) for n in names}
        more = sorted(mine - own.get(name, mine))
        if more:
            info['extra'][name] = more
    cuts = [(a, end_of_line(src.code, e, norm)) for a, e, _ in hits] + ([(swap.start(), swap.end())] if swap else [])
    cuts.sort()
    for a, e in cuts:
        if split_conditional(norm[a:e]):
            info['skip'] = 'a definition reaches across an #if/#else/#endif line'
        elif conditional_depth(norm[:a]):
            info['skip'] = 'a definition stands inside an #if block: the check compiles one branch only'
        elif norm[norm.rfind('\n', 0, a) + 1:a].lstrip().startswith('#') or norm[:a].endswith('\\\n'):
            info['skip'] = 'a definition starts in a preprocessor line'
        if info['skip']:
            return None, info
    if header in src.includes:
        m = re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*"%s"' % re.escape(header), norm)
        if not m or conditional_depth(norm[:m.start()]):
            info['skip'] = 'the header is included inside an #if block'
            return None, info
    if any(nxt[0] < cur[1] for cur, nxt in zip(cuts, cuts[1:])):
        info['skip'] = 'definitions overlap'
        return None, info
    # The cuts are made in the text as it is on disk, so that every other line keeps its bytes and its own line ending.
    ends = [m.start() - k for k, m in enumerate(re.finditer('\r\n', text))]     # where those line ends are in norm

    def back(n):
        return n + bisect.bisect_left(ends, n)
    first = text.find('\n', back(cuts[0][0]))
    nl = '\r\n' if (first > 0 and text[first - 1] == '\r') or (first < 0 and crlf) else '\n'
    line = '' if header in src.includes else '#include "%s"%s' % (header, nl)    # where the first thing goes, the header comes
    out, at = [], 0
    for i, (a, e) in enumerate(cuts):
        a, e = back(a), back(e)
        out.append(text[at:a])
        put = line if i == 0 else ''
        out.append(put)
        kept = ''.join(out)[-200:]
        if not put and (not kept or BLANK_END.search(kept)):  # a blank line (or nothing) before the gap: those after it are not needed
            e += len(BLANK_START.match(text, e).group(0))
        at = e
    new = ''.join(out) + text[at:]
    if new == text:
        info['skip'] = 'nothing to change'
        return None, info
    return new.encode('latin-1'), info


def end_of_line(code, e, text):
    """After a definition: the rest of its line too when only blanks follow in the code (comments blanked, so that a comment
    behind the closing `};` goes with it). A block comment that goes on in the next line stays whole."""
    q = code.find('\n', e)
    q = len(code) if q < 0 else q + 1
    rest = re.sub(r'/\*.*?\*/', '', text[e:q])
    return q if not code[e:q].strip() and '/*' not in rest else e


COND = re.compile(r'(?m)^[ \t]*#[ \t]*(if|ifdef|ifndef|else|elif|endif)\b')


def conditional_depth(part):
    """How many #if blocks are open at the end of this text."""
    depth = 0
    for m in COND.finditer(part):
        depth += 1 if m.group(1).startswith('if') else -1 if m.group(1) == 'endif' else 0
    return max(depth, 0)


def split_conditional(part):
    """True when taking this text out would break a preprocessor conditional: it holds an #else/#elif/#endif of a block that
    starts before it, or an #if whose #endif comes after it."""
    depth = 0
    for m in COND.finditer(part):
        w = m.group(1)
        if w.startswith('if'):
            depth += 1
        elif depth == 0:
            return True
        elif w == 'endif':
            depth -= 1
    return depth != 0


_declared = {}


def declared(header, types, root=None):
    """{type: names its definition in the headers declares}"""
    key = (root or ROOT, header)
    if key not in _declared:
        got = {}
        for rel in set(types.values()):
            s = cxx.Source(read(os.path.join(INC, rel), root).decode('latin-1').replace('\r\n', '\n'))
            for name, (_, body, _, _) in s.types.items():
                if types.get(cxx.bare(name)) == rel:
                    got[cxx.bare(name)] = {n for names, _ in cxx.members(body) for n in names}
        _declared[key] = got
    return _declared[key]


def candidates(types, folder='', listed=None, from_include=None, root=None):
    """Sources below reconstruction/src whose text names one of the types (or the old include), sorted."""
    root = root or ROOT
    if not types and not from_include:
        return []
    word = re.compile(rb'\b(?:class|struct|union|enum)\s+(?:__declspec\s*\([^)]*\)\s*)?(?:%s)\b' % b'|'.join(
        re.escape(t).encode() for t in sorted(types) or ['\0']))
    old = ('"%s"' % from_include).encode() if from_include else None
    if listed is not None:
        paths = [p.replace(os.sep, '/') for p in listed]
    else:
        paths = []
        for d, _, files in os.walk(os.path.join(root, SRC, folder)):
            paths += [os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/') for f in files if f.lower().endswith(SOURCES)]
    out = []
    for p in sorted(paths):
        try:
            raw = read(p, root)
        except OSError:
            continue
        if word.search(raw) or (old and old in raw):
            out.append((p, raw))
    return out


def key_of(raw, stamp, from_include):
    return hashlib.sha1(raw + stamp.encode() + (from_include or '').encode()).hexdigest()[:12]


def log_path(header, root=None):
    return os.path.join(root or ROOT, STORE, re.sub(r'[^\w.]', '_', header) + '.tsv')


def load_log(header, root=None):
    """{path: last row} of the log; a row is (time, path, key, verdict, removed, detail)."""
    rows = {}
    try:
        with open(log_path(header, root), encoding='utf-8') as f:
            for line in f:
                r = line.rstrip('\n').split('\t')
                if len(r) >= 6:
                    rows[r[1]] = r
    except OSError:
        pass
    return rows


def write_log(header, rows, root=None):
    p = log_path(header, root)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'a', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write('\t'.join(re.sub(r'[\t\r\n]+', ' ', str(x)) for x in r) + '\n')


UNSETTLED = ('NOT COMPARED', 'CHANGED MEANWHILE')
NEIGHBOUR = re.compile(r' is [0-9A-F]{8} here and [0-9A-F]{8} in ')


def unsettled(verdict, detail):
    """A result that says nothing about the rewrite itself: the compiler never got to the source (another file of its group
    stopped the compiler), the old side did not compile (the build environment), the check did not run for it, the file
    changed under the run, or its only difference is a name that another source of the same group binds elsewhere. Such a
    source is tried again, alone if need be, and never counts as tried."""
    parts = [x for x in detail.split('; ') if x]
    return (verdict in UNSETTLED or (verdict == 'ERROR' and (detail.strip() in ('', 'no object') or detail.startswith(OLD_SIDE)))
            or (verdict == 'DIFFERENT' and bool(parts) and all(NEIGHBOUR.search(x) for x in parts)))


OLD_SIDE = 'the old source does not compile'


class Environment(Exception):
    """The build does not work at all: nothing can be said about any source."""


def real_check(texts, jobs, say):
    """{path: (verdict, detail, {new linker name: address}, [names no name file knows])} from the object check of
    `struct check`: HEAD against the given texts, which are not in the working tree."""
    from structwork import trees
    _, res = trees.compare('HEAD', None, jobs, False, say, only=([], sorted(texts)), texts=texts)
    return {r['path']: (r['verdict'], '; '.join((r.get('diff') or []) + (r.get('unsure') or []))[:400],
                        dict(r.get('bind') or {}), sorted(r.get('unbound') or {})) for r in res}


def plan(header, folder='', listed=None, from_include=None, root=None):
    """[(path, old bytes, new bytes or None, info)] and the stamp of the header."""
    types, stamp = header_types(header, root)
    out = []
    for p, raw in candidates(types, folder, listed, from_include, root):
        new, info = rewrite(raw, header, types, from_include, root)
        out.append((p, raw, new, info))
    return out, stamp


def put(path, data, root=None):
    """Write a file in one step: the old bytes or the new ones, never a part."""
    full = os.path.join(root or ROOT, path)
    tmp = full + '.adopt-tmp'
    with open(tmp, 'wb') as f:
        f.write(data)
    os.replace(tmp, full)


def run(header, folder='', listed=None, from_include=None, batch=40, jobs=2, limit=0, retry=False, check=None, root=None,
        say=lambda s: None, stop_on=(), spread=False, new_names=False, drop_members=False):
    """Try the header on every source that qualifies. Returns a Counter of verdicts.

    The working tree is not touched until a source's verdict is in: the check compiles the rewritten text from a copy, and
    only an EQUAL one is written, in one step, and only when the file still holds the bytes the rewrite was made from.
    Stopping a run at any point therefore leaves nothing to put back.

    Not kept although EQUAL, unless asked for: a rewrite that takes away members the header does not declare
    (drop_members), and one that gives an address a linker name it did not have (new_names; then the names of everything
    kept in this run must agree, and `struct register` and a full build have to follow).

    A fatal error in one source makes the compiler drop the sources after it in the same call. Those come back without a
    reason of their own; they are compiled again without the ones that had one, in halves when none had, down to one source.
    stop_on: exception types of the check that are one source's failure (tried in halves, then noted as NOT COMPARED)
    unless they are about the whole run (changed headers, no build container): those end it."""
    root = root or ROOT
    check = check or real_check
    todo, stamp = plan(header, folder, listed, from_include, root)
    seen = load_log(header, root)
    count = collections.Counter()
    work = []
    for p, raw, new, info in todo:
        if new is None:
            count['SKIPPED'] += 1
            continue
        if info['extra'] and not drop_members:
            count['HAS OWN MEMBERS'] += 1
            continue
        k = key_of(raw, stamp, from_include)
        if not retry and p in seen and seen[p][2] == k and seen[p][3] != 'EQUAL' and not unsettled(seen[p][3], seen[p][5]):
            count['TRIED BEFORE'] += 1                         # (an EQUAL row with the old text back on disk: it was undone, again)
            continue
        work.append((p, raw, new, info, k))
    if spread:                                                 # a fixed order that mixes the folders: a fair sample with --limit
        work.sort(key=lambda w: hashlib.sha1(w[0].encode()).hexdigest())
    if limit:
        work = work[:limit]
    names = {}                                                 # new linker name -> (address, the kept source that binds it)

    def settle(p, raw, new, got):
        """The verdict to log for one source, after the conditions the object check leaves open; writes it when it is kept."""
        verdict, detail = got[:2]
        bind, unbound = (got[2] if len(got) > 2 else {}), (got[3] if len(got) > 3 else [])
        if verdict != 'EQUAL':
            return verdict, detail
        if (bind or unbound) and not new_names:
            return 'EQUAL, NEW NAMES', '%d names are new for their address, %d of them in no name file (kept only with --new-names): %s' % (
                len(bind), len(unbound), ' '.join(sorted(bind))[:200])
        for n, va in bind.items():
            if names.get(n, (va,))[0] != va:
                return 'DIFFERENT', '%s is %08X here and %08X in %s, kept earlier in this run' % (n[:70], va, names[n][0], names[n][1])
        try:
            if read(p, root) != raw:
                return 'CHANGED MEANWHILE', 'the file is no longer what the rewrite was made from: left as it is'
            put(p, new, root)
        except OSError as e:
            return 'NOT COMPARED', 'equal, but the file could not be written: %s' % e
        for n, va in bind.items():
            names[n] = (va, p)
        return 'EQUAL', detail + (' (%d new names: `struct register`)' % len(bind) if bind else '')

    for i in range(0, len(work), batch):
        queue = [work[i:i + batch]]
        say('batch %d: %d sources' % (i // batch + 1, len(queue[0])))
        while queue:
            part = queue.pop(0)
            try:
                got = check({p: new for p, raw, new, info, k in part}, jobs, say)
            except stop_on as e:
                if not splittable(e):
                    raise
                got = {p: ('NOT COMPARED', str(e)) for p, *_ in part}
            got = {p: got.get(p, ('NOT COMPARED', 'the check returned nothing for it')) for p, *_ in part}
            if len(part) > 1 and all(g[0] == 'ERROR' and g[1].startswith(OLD_SIDE) for g in got.values()):
                raise Environment('not one of %d unchanged sources compiles (%s): the build does not work' % (len(part), got[part[0][0]][1][:120]))
            again = [x for x in part if unsettled(*got[x[0]][:2])] if len(part) > 1 else []
            rows = []
            for x in part:
                p, raw, new, info, k = x
                if x in again:
                    continue
                verdict, detail = got[p][:2]
                if verdict == 'ERROR' and detail == 'no object':   # alone, and the old side has its object: the error is its own
                    got[p] = ('ERROR', 'no object when compiled alone, and the compiler gave no error line')
                verdict, detail = settle(p, raw, new, got[p])
                count[verdict] += 1
                rows.append((time.strftime('%Y-%m-%d %H:%M:%S'), p, k, verdict, ' '.join(info['removed']),
                             detail + ('; own members dropped: ' + '; '.join('%s %s' % (t, ','.join(m)) for t, m in info['extra'].items())
                                       if info['extra'] and verdict == 'EQUAL' else '')))
            write_log(header, rows, root)
            if again and len(again) < len(part):               # some had a result of their own: the rest without them
                say('  %d sources without a result of their own: again without the other %d' % (len(again), len(part) - len(again)))
                queue.insert(0, again)
            elif again:                                        # nobody to blame: halves
                say('  %d sources without a result: in halves' % len(again))
                queue[:0] = [again[:len(again) // 2], again[len(again) // 2:]]
    return count


def splittable(e):
    """A failure of the check that may be one source's (its flags line, say), not the whole run's."""
    return not re.match(r'headers changed|the build container did not run|git ', str(e))


def header_index(root=None):
    """{bare type name: header} over the headers directly in reconstruction/include; a type that two of them define is left out."""
    root = root or ROOT
    seen, twice = {}, set()
    for f in sorted(os.listdir(os.path.join(root, INC))):
        if not f.lower().endswith('.h'):
            continue
        text = read(os.path.join(INC, f), root).decode('latin-1').replace('\r\n', '\n')
        for name in cxx.Source(text).types:
            n = cxx.bare(name)
            if seen.setdefault(n, f) != f:
                twice.add(n)
    return {n: f for n, f in seen.items() if n not in twice}


def for_submission(raw, still_matches, root=None):
    """Shared headers in place of the private copies of a new source, as far as it keeps matching.

    still_matches(bytes) compiles and grades a text: True when every function that matched still does. Returns (bytes, taken,
    kept): the text to file, the headers it now includes, and {type: (header, why its private copy stays)}. First all headers
    at once; if that fails, one after the other, keeping what holds."""
    root = root or ROOT
    index = header_index(root)
    src = cxx.Source(raw.decode('latin-1').replace('\r\n', '\n'))
    mine = {cxx.bare(n) for n in src.types if cxx.bare(n) == n}
    heads = sorted({index[t] for t in mine if t in index}, key=lambda h: (-len(header_types(h, root)[0]), h))
    if not heads or src.unread:
        return raw, [], {}
    why = {}

    def apply(text, hs):
        done = []
        for h in hs:
            new, info = rewrite(text, h, header_types(h, root)[0], root=root)
            if new is not None and info['removed']:
                text = new
                done.append(h)
            elif info['skip']:
                why.setdefault(h, 'not tried: ' + info['skip'])
        return text, done
    text, taken = apply(raw, heads)
    if taken and not still_matches(text):
        first, text, taken = taken, raw, []
        if len(first) == 1:
            why[first[0]] = 'with the shared header the match is lost'
        for h in heads if len(first) > 1 else ():
            new, done = apply(text, [h])
            if done and still_matches(new):
                text, taken = new, taken + done
            elif done:
                why[h] = 'with the shared header the match is lost'
    left = {cxx.bare(n) for n in cxx.Source(text.decode('latin-1').replace('\r\n', '\n')).types}
    return text, taken, {t: (index[t], why.get(index[t], 'not tried')) for t in sorted(mine & left) if t in index}


def main(argv):
    p = argparse.ArgumentParser(prog='adopt', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('command', choices=('plan', 'run', 'show'))
    p.add_argument('header')
    p.add_argument('--folder', default='')
    p.add_argument('--list')
    p.add_argument('--from-include')
    for o, d in (('--batch', 40), ('--jobs', 2), ('--limit', 0)):
        p.add_argument(o, type=int, default=d)
    for o in ('--retry', '--json', '--spread', '--drop-members', '--new-names'):
        p.add_argument(o, action='store_true')
    a = p.parse_args(argv)
    listed = None
    if a.list:
        with open(a.list) as f:
            listed = [x.strip() for x in f if x.strip()]
    d = {'command': a.command, 'header': a.header}
    out = []
    if a.command == 'plan':
        rows, _ = plan(a.header, a.folder, listed, a.from_include)
        ready = [r for r in rows if r[2] is not None]
        why = collections.Counter(re.sub(r'^\w+ (carries|is defined|also declares).*', r'a type \1 ...', r[3]['skip'])
                                  for r in rows if r[2] is None)
        lines = sum(r[1].count(b'\n') - r[2].count(b'\n') for r in ready)
        plain = [r for r in ready if not r[3]['extra']]
        d.update(ready=len(ready), plain=len(plain), lines=lines, skipped=dict(why),
                 files=[{'path': r[0], 'removed': r[3]['removed'], 'extra': r[3]['extra']} for r in ready])
        out.append('%d sources can be tried, %d lines of private definitions would go' % (len(ready), lines))
        out.append('  %d of them declare nothing that the headers lack; %d have members of their own (listed first below)' % (
            len(plain), len(ready) - len(plain)))
        for r in sorted(ready, key=lambda r: -len(r[3]['extra']))[:15]:
            if r[3]['extra']:
                out.append('    %s: %s' % (r[0][len(SRC) + 1:], '; '.join('%s has %s' % (t, ', '.join(m[:6])) for t, m in r[3]['extra'].items())[:160]))
        out += ['not taken, %d: %s' % (n, w) for w, n in why.most_common()]
    elif a.command == 'run':
        t0 = time.time()
        from structwork import trees
        try:
            n = run(a.header, a.folder, listed, a.from_include, a.batch, a.jobs, a.limit, a.retry,
                    say=lambda s: print(s, file=sys.stderr, flush=True), stop_on=(trees.Fail,), spread=a.spread, new_names=a.new_names, drop_members=a.drop_members)
        except (trees.Fail, Environment) as e:
            print('error: %s' % e)
            if str(e).startswith('headers changed'):
                print('The check compares with HEAD: commit changed headers first, then run again.')
            return 1
        except KeyboardInterrupt:
            print('stopped: the working tree holds the sources kept so far and nothing else of this run')
            return 130
        d.update(verdicts=dict(n), seconds=round(time.time() - t0, 1))
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'nothing to try')
        out.append('written: the EQUAL ones, as working-tree changes. No other file was touched; reasons in %s' % os.path.relpath(log_path(a.header), ROOT))
        if n.get('HAS OWN MEMBERS'):
            out.append('%d sources declare members the header lacks and were not tried: `adopt plan` lists them; add the members to the header, or --drop-members' % n['HAS OWN MEMBERS'])
        if n.get('EQUAL, NEW NAMES'):
            out.append('%d sources are EQUAL but would give addresses new linker names and were not written: --new-names keeps them (then `struct register` and a full build)' % n['EQUAL, NEW NAMES'])
    else:
        rows = load_log(a.header)
        n = collections.Counter(r[3] for r in rows.values())
        d.update(verdicts=dict(n), rows=[r[1:] for r in rows.values() if r[3] != 'EQUAL'])
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'no run yet')
        out += ['  %-12s %s  %s' % (r[3], r[1][len(SRC) + 1:], r[5][:140]) for r in sorted(rows.values(), key=lambda r: (r[3], r[1])) if r[3] != 'EQUAL']
    print(json.dumps(d) if a.json else '\n'.join(out))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
