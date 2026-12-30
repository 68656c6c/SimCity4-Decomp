"""sweep: try, without a reader, the three things that most often separate an open draft from its original.

    sweep bodies    plan|run|show [VA ...] [--limit N] [--distance HEX] [--cap N] [--plain]
    sweep stl       plan|run|show [VA ...] [--limit N]
    sweep mathclass plan|run|show [VA ...] [--limit N] [--top N]
    sweep stl census plan|run|show [SETUP] [--limit N] [--spread] [--batch N] [--jobs N]
    common: [--region game|framework|library|all] [--retry] [--json]

`plan` lists what would be tried and changes nothing. `run` writes every variant to .local/sweep/<kind>/<VA>/, grades it
the way `./sc4 check` does (sc4.grade: tools/var.py status, tools/dec.sh, the build container) and appends one row per
variant to .local/sweep/<kind>.tsv: time, VA, variant, verdict, rel before, rel after, key, detail. `show` reads that
file. Nothing outside .local/ is written, no draft is touched, nothing is submitted. A row is a suggestion: a person or a
worker reads the variant, checks it and files it with `./sc4 submit`.

An open function is one with status near, draft or rough in work/fndb.tsv; its draft is the best file recorded there.
The draft itself is graded first (variant `base`), so that `rel before` comes from the same compiler run as `rel after`.

bodies     cl 13.10 chooses other registers and stores in a caller when it has seen the callee's body earlier in the
           file. For every callee that is integrated, is not in the draft, and that the original could have seen (same
           original source file in work/gx/origfiles.tsv, or at most --distance bytes away, default 8000), the variant
           carries that callee's integrated source above the draft's own code: the source as it is, without its other
           placed functions, the callee marked __declspec(noinline) (the form the notes report; --plain adds the
           unmarked form, which cl usually expands). One body per variant first, then pairs, at most --cap per function.
           A body only acts on the caller when the caller's call names that very function. `bind` says what is known:
             name     the draft calls a function of the same class and name: the draft's own copy of a type that the
                      pasted source defines is taken out, and the variant is graded
             tagged   the draft marks a declaration with the callee's address: a person has to join the two classes
             unknown  nothing in the draft points at the callee
           Variants without a `name` body are written for a worker to start from and recorded as UNBOUND, not graded:
           a grade of them would look like "visible body tried, no effect" and mean nothing.
           After grading, every pasted body must itself come out MATCH or TAKEN (its own bytes are the original's);
           otherwise the verdict is BODY-DIFF and the row says nothing about the caller.
stl        One variant per STLport set-up that submissions use (SETUPS), for every open draft that includes an STL
           header. Which set-up the original build had is an open decision of the owner (issue 102).
           `census` is the evidence for that decision: every integrated source that includes an STL header, compared
           with itself under another set-up by the object check of `./sc4 struct check` (nothing is written to the tree).
           Each source falls in one class: no effect (the code of every function its object has under both set-ups is
           the same), EQUAL with an effect, DIFFERENT (functions that match today would break), UNDECIDED, ERROR. Only
           sources with an effect are read, and an EQUAL is never proof of the build's set-up.
mathclass  cS3DVector3, cS3DMatrix3 and cS3DTransform have no shared header; the integrated sources hold hundreds of
           private texts. For a draft that defines one of them, each variant swaps in another text: those of integrated
           functions from the same original source file first, then the --top most common ones (default 5). The
           declarations of its source that a text refers to (globals, typedefs, helpers) come along. `plan` leaves out,
           with the reason, a text that lacks a member, constructor or operator the draft uses, where names show it.
           A text that only declares what the draft's own text defines in the class is marked "changes what is
           inline: read against the assembly": its function is no longer the same code.

Verdicts: MATCH, BETTER, SAME, WORSE (against `base`), ERROR (does not compile or binds nothing; detail has the first
line), BODY-DIFF, UNBOUND. BETTER means a lower rel in one compile, nothing more: the variant may still be wrong code.
A mathclass BETTER that changes what is inline is shown with that note, never as a plain BETTER.
A MATCH or BETTER whose variant makes another function of the same file worse says so, with that function and its figures:
the variant may have reached its function through a callee that is now wrong.
"""
import argparse
import collections
import csv
import hashlib
import itertools
import json
import os
import re
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402
from structnotes import cxx  # noqa: E402

ROOT = layout.ROOT
STORE = os.path.join('.local', 'sweep')
KINDS = ('bodies', 'stl', 'mathclass')
OPEN = ('near', 'draft', 'rough')
SEG = re.compile(r'code_seg\s*\(\s*"\.text\$([0-9A-Fa-f]{8})')
STL_INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*<(?:vector|list|map|set|string|deque|hash_map|hash_set|algorithm|'
                         r'functional|utility|memory|iterator|stack|queue|slist|rope|numeric|bitset|stl/\w+\.h|\w*stream)>')
INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include\b')
PROXY = '#define _STLP_DONT_USE_NESTED_TCLASS_THROUGHT_TPARAM 1\n'
HOOKS = ('#include <stl/_new.h>\nnamespace _STL { using ::RZSTLAlloc; using ::RZSTLFree; }\n'
         '#define __stl_new RZSTLAlloc\n#define __stl_delete RZSTLFree\n')
# The set-ups found in submissions/ and in the notes (005C3140: "all four set-ups tested"). plain is what every integrated
# source has today.
SETUPS = collections.OrderedDict((('plain', ''), ('proxy', PROXY), ('hooks', HOOKS), ('proxy_hooks', PROXY + HOOKS)))
SETUP_LINE = re.compile(r'(?m)^[ \t]*(?:#[ \t]*define[ \t]+_STLP_DONT_USE_NESTED_TCLASS_THROUGHT_TPARAM\b[^\n]*'
                        r'|namespace[ \t]+_STL[ \t]*\{[ \t]*using[ \t]+::RZSTLAlloc;[ \t]*using[ \t]+::RZSTLFree;[ \t]*\}'
                        r'|#[ \t]*define[ \t]+__stl_(?:new|delete)[ \t]+RZSTL(?:Alloc|Free))[ \t]*\r?\n?')
NEW_H = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*<stl/_new\.h>[ \t]*\r?\n?')
MATH = ('cS3DVector3', 'cS3DMatrix3', 'cS3DTransform')
NOINLINE = '__declspec(noinline) '


def read(path, root=None):
    with open(os.path.join(root or ROOT, path), 'rb') as f:
        return f.read().decode('latin-1').replace('\r\n', '\n')


def fndb_rows(root=None):
    csv.field_size_limit(10 ** 9)
    with open(os.path.join(root or ROOT, 'work', 'fndb.tsv'), encoding='utf-8', errors='replace', newline='') as f:
        return collections.OrderedDict((r['va'].upper().zfill(8), r) for r in csv.DictReader(f, delimiter='\t'))


def open_rows(db, region='game', vas=(), root=None):
    """The open functions that have a draft on disk, in address order; vas narrows them."""
    want = {v.upper().replace('0X', '').zfill(8) for v in vas}
    out = []
    for va, r in db.items():
        if r.get('status') in OPEN and (not want or va in want) and (region == 'all' or want or r.get('region') == region):
            if r.get('best_file') and os.path.isfile(os.path.join(root or ROOT, r['best_file'])):
                out.append(r)
    return out


def head_end(text):
    """Where a file's opening ends: after its first run of comments, blank lines and preprocessor lines."""
    at, block = 0, False
    for line in text.splitlines(True):
        t = line.strip()
        if block:
            block = '*/' not in t
        elif t.startswith('/*'):
            block = '*/' not in t
        elif t and not t.startswith(('//', '#')):
            break
        at += len(line)
    return at


def set_of_text(text):
    return layout.set_for_flags(text.split('\n', 1)[0])


# ----------------------------------------------------------------- bodies
def placed_names(root=None):
    """{VA: (source below reconstruction/, linker name)} of the integrated functions."""
    out = {}
    with open(os.path.join(root or ROOT, 'reconstruction', 'decompiled.txt'), encoding='latin-1') as f:
        for line in f:
            m = re.match(r'([0-9A-Fa-f]{8})\b.*?#\s*(\S+).*\s(src/\S+)\s*$', line)
            if m:
                out.setdefault(m.group(1).upper(), (m.group(3), m.group(2)))
    return out


def callees(row, text, placed, units, distance=0x8000):
    """[(VA, 'unit' or 'near', source)] of the integrated callees the original could have seen and the draft does not hold:
    those of the same original source file first, then by distance."""
    va = row['va'].upper().zfill(8)
    have = {x.upper() for x in SEG.findall(text)}
    unit = units.get(va, {}).get('unit', '')
    out = []
    for k in dict.fromkeys(row.get('callees', '').upper().split()):
        if k == va or k in have or k not in placed:
            continue
        same = bool(unit) and units.get(k, {}).get('unit') == unit
        if same or abs(int(k, 16) - int(va, 16)) <= distance:
            out.append((k, 'unit' if same else 'near', placed[k][0]))
    return sorted(out, key=lambda c: (c[1] != 'unit', abs(int(c[0], 16) - int(va, 16))))


def body_text(source, vas, noinline=True):
    """(text, '') or (None, reason): an integrated source without its placed functions other than `vas`, and with those
    marked noinline. Types, declarations and inline helpers stay as they are, so the bodies compile as they do there."""
    src = cxx.Source(source)
    if src.unread:
        return None, 'not scanned: ' + src.unread
    if len(src.code) != len(source):
        return None, 'line ends the scanner does not keep in place'
    if any(v not in src.placed for v in vas):
        return None, 'not a code_seg block of its source (a template instance or a function bound by a hint)'
    edits = []
    for va, spans in src.placed.items():
        for f in spans:
            if va not in vas:
                edits.append((f['a'], f['e'], ''))
            elif noinline and 'noinline' not in src.code[f['a']:f['b']]:
                at = f['a']
                t = re.match(r'(?:template\s*<[^{};]*?>\s*)+', src.mask[at:f['b']])
                edits.append((at + (t.end() if t else 0),) * 2 + (NOINLINE,))
    out, at = [], 0
    for a, e, new in sorted(edits):
        if a < at:
            return None, 'functions overlap'
        out += [source[at:a], new]
        at = e
    return ''.join(out) + source[at:], ''


def qual_of(source, va):
    """Class::name (address suffixes removed) of the function placed at va, '' when the scanner does not find it."""
    spans = cxx.Source(source).placed.get(va) or [{}]
    return spans[0].get('qual', '')


def bind(draft, va, qual):
    """name, tagged or unknown: how the draft's call can be joined to the integrated function (see the module text)."""
    code = cxx.clean(draft)[0]
    cls, _, name = qual.rpartition('::')
    words = {cxx.bare(w) for w in re.findall(r'[A-Za-z_]\w*', code)}
    if name and re.search(r'\b%s\s*\(' % re.escape(name), code) and (not cls or cls.split('::')[-1] in words):
        return 'name'
    short = va.lstrip('0')
    if re.search(r'(?i)\b(?:0x)?0*%s\b|[A-Za-z_]\w*?0*%s\b' % (short, short), draft):
        return 'tagged'
    return 'unknown'


def without_types(draft, names):
    """The draft without its own top-level definitions of the types in names (the pasted source defines them)."""
    src = cxx.Source(draft)
    if src.unread or len(src.code) != len(draft):
        return draft
    cuts = sorted((a, e) for n, (_, _, a, e) in src.types.items() if n in names)
    out, at = [], 0
    for a, e in cuts:
        out.append(draft[at:a])
        at = max(at, e)
    return ''.join(out) + draft[at:]


def with_bodies(draft, parts):
    """The draft with the texts of `parts` ([(source path, text)]) after its opening lines."""
    at = head_end(draft)
    types = set()
    for _, text in parts:
        types |= set(cxx.Source(text).types)
    rest = without_types(draft[at:], types)
    mid = ''.join('// sweep: from %s\n%s%s#pragma code_seg()\n' % (p, t, '' if t.endswith('\n') else '\n') for p, t in parts)
    return draft[:at] + mid + rest


def bodies_variants(row, draft, placed, units, root=None, distance=0x8000, cap=12, plain=False):
    """([(name, text, info)], [(callee, reason)]): the variants of one function and the callees left out."""
    here = set_of_text(draft)
    ok, skipped = [], []
    for k, why, src in callees(row, draft, placed, units, distance):
        if layout.set_of(src) != here:
            skipped.append((k, 'compiled with other flags (%s)' % layout.set_of(src)))
            continue
        try:
            source = read(os.path.join('reconstruction', src), root)
        except OSError:
            skipped.append((k, 'source not found'))
            continue
        text, reason = body_text(source, [k], True)
        if text is None:
            skipped.append((k, reason))
            continue
        ok.append({'va': k, 'why': why, 'src': src, 'source': source, 'bind': bind(draft, k, qual_of(source, k))})
    groups = [(c,) for c in ok] + list(itertools.combinations(ok, 2))
    out = []
    for group in groups:
        for form in ('noinline', 'plain')[:2 if plain else 1]:
            if len(out) >= cap:
                break
            by_src = collections.OrderedDict()
            for c in group:
                by_src.setdefault(c['src'], []).append(c)
            parts = [(s, body_text(cs[0]['source'], [c['va'] for c in cs], form == 'noinline')[0]) for s, cs in by_src.items()]
            name = 'b_%s%s' % ('_'.join(c['va'] for c in group), '' if form == 'noinline' else '_plain')
            out.append((name, with_bodies(draft, parts), {
                'bodies': [c['va'] for c in group], 'bind': [c['bind'] for c in group], 'why': [c['why'] for c in group],
                'graded': any(c['bind'] == 'name' for c in group)}))
    return out, skipped


# ----------------------------------------------------------------- stl
def setup_of(text):
    """Name of the STLport set-up a text has (SETUPS)."""
    lines = {re.sub(r'\s+', ' ', m.group(0)).strip() for m in SETUP_LINE.finditer(text)}
    proxy = any('NESTED_TCLASS' in x for x in lines)
    hooks = any('__stl_new' in x for x in lines)
    return ('proxy_hooks' if hooks else 'proxy') if proxy else ('hooks' if hooks else 'plain')


def with_setup(text, name):
    """The text under another set-up: its own set-up lines go, the new ones stand before the first #include."""
    had = setup_of(text)
    text = SETUP_LINE.sub('', text)
    if 'hooks' in had:
        text = NEW_H.sub('', text, count=1)
    m = INCLUDE.search(cxx.clean(text)[0])
    at = m.start() if m else head_end(text)
    return text[:at] + SETUPS[name] + text[at:]


def stl_variants(draft):
    if not STL_INCLUDE.search(cxx.clean(draft)[0]):
        return []
    had = setup_of(draft)
    return [('s_' + n, with_setup(draft, n), {'from': had}) for n in SETUPS if n != had]


def setups_in_use(root=None):
    """{set-up: [files]} over submissions/, with the form of the hook lines (the `using` line is not in all of them)."""
    out = collections.defaultdict(list)
    top = os.path.join(root or ROOT, 'submissions')
    for d, _, files in sorted(os.walk(top)):
        for f in sorted(files):
            if f.endswith(('.cpp', '.c')):
                p = os.path.relpath(os.path.join(d, f), root or ROOT).replace(os.sep, '/')
                text = read(p, root)
                s = setup_of(text)
                if s != 'plain':
                    out[s + ('' if 'hooks' not in s or 'using ::RZSTLAlloc' in text else ' (no using line)')].append(p)
    return out


def stl_sources(root=None):
    """Integrated sources that include an STL header, as paths from the repository root."""
    top = os.path.join(root or ROOT, 'reconstruction', 'src')
    out = []
    for d, _, files in os.walk(top):
        for f in files:
            if layout.is_source(f):
                p = os.path.relpath(os.path.join(d, f), root or ROOT).replace(os.sep, '/')
                if STL_INCLUDE.search(cxx.clean(read(p, root))[0]):
                    out.append(p)
    return sorted(out)


def spread(items, n):
    """n of the items, evenly over the list (the same n every time)."""
    if not n or n >= len(items):
        return list(items)
    return [items[i * len(items) // n] for i in range(n)]


CENSUS = os.path.join(STORE, 'stl_census.tsv')
NO_EFFECT, WITH_EFFECT, NOT_RECORDED = 'NO EFFECT', 'EQUAL with an effect', 'EQUAL, effect not recorded'
CENSUS_ORDER = (NO_EFFECT, WITH_EFFECT, 'DIFFERENT', 'UNDECIDED', 'ERROR')


def census_class(verdict, effect=''):
    """The class of one compared source. effect: 'none' when the code of every function that the object has under both
    set-ups is the same (bytes, relocations and the names they point at), 'code: <functions>' when some differs, '' when
    that was not recorded. An EQUAL without an effect says nothing about the set-up; every other verdict stands."""
    if verdict != 'EQUAL':
        return verdict
    return NO_EFFECT if effect == 'none' else WITH_EFFECT if effect else NOT_RECORDED


def census_check(texts, jobs=2, say=lambda s: None):
    """{path: (verdict, detail, effect)} from the object check of `struct check` (HEAD against the given texts, which are
    not in the working tree). The effect comes from structwork.objeq.code_effect, which reads the two objects' code
    sections function by function before the check removes them."""
    from structwork import trees
    _, res = trees.compare('HEAD', None, jobs, False, say, only=([], sorted(texts)), texts=texts)
    out = {}
    for r in res:
        changed = r.get('effect')
        effect = '' if changed is None else 'none' if not changed else 'code: ' + ' '.join(n[:80] for n in changed[:6]) + (
            ' ... %d functions' % len(changed) if len(changed) > 6 else '')
        out[r['path']] = (r['verdict'], '; '.join((r.get('diff') or []) + (r.get('unsure') or []))[:400], effect)
    return out


def census_log(root=None):
    """{set-up: {source: (verdict, detail, effect)}}: the last row of every source. Rows written before the effect was
    recorded have five fields; their effect is ''."""
    out = collections.defaultdict(dict)
    try:
        with open(os.path.join(root or ROOT, CENSUS), encoding='utf-8') as f:
            for line in f:
                r = line.rstrip('\n').split('\t')
                if len(r) >= 5:
                    out[r[1]][r[2]] = (r[3], r[4], r[5] if len(r) > 5 else '')
    except OSError:
        pass
    return out


def census_run(setup, limit=0, even=False, batch=40, jobs=2, retry=False, check=None, root=None, say=lambda s: None):
    """Compare integrated STL sources with themselves under `setup`; one row per source in stl_census.tsv (time, set-up,
    source, verdict, detail, effect). Returns a Counter of classes (census_class)."""
    if check is None:
        check = lambda texts: census_check(texts, jobs, say)   # noqa: E731
    done = {} if retry else census_log(root).get(setup, {})
    todo = [p for p in stl_sources(root) if p not in done]
    todo = spread(todo, limit) if even else todo[:limit or None]
    count = collections.Counter()
    for i in range(0, len(todo), batch):
        texts = {}
        for p in todo[i:i + batch]:
            with open(os.path.join(root or ROOT, p), 'rb') as f:
                raw = f.read()
            nl = '\r\n' if b'\r\n' in raw else '\n'
            texts[p] = with_setup(raw.decode('latin-1').replace('\r\n', '\n'), setup).replace('\n', nl).encode('latin-1')
        res = check(texts)
        rows = []
        for p in texts:
            v = tuple(res.get(p, ('ERROR', 'no result'))) + ('',)
            effect = v[2] if isinstance(v[2], str) else ''
            rows.append((time.strftime('%Y-%m-%d %H:%M'), setup, p, v[0], v[1], effect))
            count[census_class(v[0], effect)] += 1
        append(CENSUS, rows, root)
        say('%s: %d of %d compared' % (setup, min(i + batch, len(todo)), len(todo)))
    return count


def source_units(root=None, units=None):
    """{source path from the root: original source file of most of its functions, '' when none is known}."""
    units = units if units is not None else load_units(root)
    votes = collections.defaultdict(collections.Counter)
    for va, (src, _) in placed_names(root).items():
        u = units.get(va, {}).get('unit')
        if u:
            votes['reconstruction/' + src][u] += 1
    return {p: c.most_common(1)[0][0] for p, c in votes.items()}


def emitted(path, root=None):
    """Linker names of the STL template instances a source emits (reconstruction/place/src/<stem>.map, rows S, K and R)."""
    out = set()
    stem = os.path.splitext(os.path.basename(path))[0]
    try:
        with open(os.path.join(root or ROOT, 'reconstruction', 'place', 'src', stem + '.map'), encoding='latin-1') as f:
            for line in f:
                w = line.split()
                if len(w) > 1 and w[0] in 'SKR' and '@_STL@@' in w[1] and ('?$' in w[1]):
                    out.add(w[1])
    except OSError:
        pass
    return out


def clashes(emits, side):
    """{name: {set-up: [sources]}} for the template instances that sources of more than one set-up emit. side: {source:
    set-up}; a source that is not in it fits every set-up and is left out."""
    by = collections.defaultdict(lambda: collections.defaultdict(list))
    for p, names in emits.items():
        if p in side:
            for n in names:
                by[n][side[p]].append(p)
    return {n: {s: sorted(v) for s, v in d.items()} for n, d in by.items() if len(d) > 1}


def census_report(results, units=None, emits=None, wants=None):
    """Lines for the owner. results: {set-up: {source: (verdict, detail[, effect])}}; units: {source: original file}; emits:
    {source: instance names}; wants: {set-up: [integrated sources a pending file needs under it]}. Everything that is
    read from the numbers comes from the sources where the set-up has an effect (census_class)."""
    units, emits, wants = units or {}, emits or {}, wants or {}
    out = []
    for setup in [s for s in SETUPS if s in results] + sorted(set(results) - set(SETUPS)):
        res = results[setup]
        cls = {p: census_class(v[0], v[2] if len(v) > 2 else '') for p, v in res.items()}
        n = collections.Counter(cls.values())
        order = CENSUS_ORDER + (NOT_RECORDED,) * bool(n[NOT_RECORDED]) + tuple(sorted(set(n) - set(CENSUS_ORDER) - {NOT_RECORDED}))
        out.append('%s against plain: %d sources compared; %s' % (
            setup, len(res), ', '.join('%d %s' % (n[v], 'no effect' if v == NO_EFFECT else v) for v in order)))
        acts = n[WITH_EFFECT] + n['DIFFERENT']
        if acts:
            out.append('  reading, from the %d sources where %s has an effect: %d keep every linked byte, %d are DIFFERENT. An EQUAL does '
                       'not show which set-up the build had: plain gives the same bytes.' % (acts, setup, n[WITH_EFFECT], n['DIFFERENT']))
        else:
            out.append('  no source where %s has an effect: nothing can be read from this about the set-up.' % setup)
        if n['DIFFERENT']:
            out.append('  the %d DIFFERENT sources hold functions that match today and would break under %s.' % (n['DIFFERENT'], setup))
        if n[NO_EFFECT]:
            out.append('  the %d sources with no effect say nothing: the code of every function they have under both set-ups is the same.' % n[NO_EFFECT])
        if n[NOT_RECORDED]:
            out.append('  %d EQUAL rows are from before the effect was recorded (effect not recorded): they are left out of the reading; '
                       '`census run %s --retry` compares them again.' % (n[NOT_RECORDED], setup))
        diff = sorted(p for p, c in cls.items() if c == 'DIFFERENT')
        if not diff:
            continue
        sets = collections.Counter(tuple(p.split('/')[2:4]) for p in diff)
        allsets = collections.Counter(tuple(p.split('/')[2:4]) for p in res)
        top = collections.Counter(k[0] for k in sets.elements())
        out.append('  DIFFERENT by set: ' + ', '.join('%s %d of %d' % (s, c, sum(v for k, v in allsets.items() if k[0] == s)) for s, c in top.most_common()))
        out.append('  DIFFERENT by folder (first 15): ' + ', '.join('%s %d of %d' % ('/'.join(k), c, allsets[k]) for k, c in sets.most_common(15)))
        per = collections.defaultdict(collections.Counter)
        for p, c in cls.items():
            if c in (WITH_EFFECT, 'DIFFERENT') and units.get(p):
                per[units[p]][c] += 1
        only_d = sorted(u for u, c in per.items() if c['DIFFERENT'] and not c[WITH_EFFECT])
        only_e = sorted(u for u, c in per.items() if c[WITH_EFFECT] and not c['DIFFERENT'])
        mixed = sorted((u for u, c in per.items() if c[WITH_EFFECT] and c['DIFFERENT']), key=lambda u: -sum(per[u].values()))
        unknown = sum(1 for p in diff if not units.get(p))
        out.append('  by original source file: %d files only DIFFERENT, %d only EQUAL with an effect, %d with both; %d DIFFERENT sources have no known original file'
                   % (len(only_d), len(only_e), len(mixed), unknown))
        out += ['    only DIFFERENT  %-60s %d' % (u, per[u]['DIFFERENT']) for u in only_d[:20]]
        out += ['    both            %-60s %d DIFFERENT, %d EQUAL with an effect' % (u, per[u]['DIFFERENT'], per[u][WITH_EFFECT]) for u in mixed[:20]]
        side = {p: 'plain' for p in diff}
        side.update({p: setup for p in wants.get(setup, ()) if p not in side})
        both = sorted(p for p in wants.get(setup, ()) if p in diff)
        out += ['  %s is wanted under %s by a pending file and is DIFFERENT under it itself' % (p, setup) for p in both]
        hit = clashes(emits, side)
        out.append('  template instances that a source staying plain and a source wanted under %s would both emit: %d' % (setup, len(hit)))
        out += ['    %s\n      plain: %s\n      %s: %s' % (n[:150], ' '.join(d['plain'][:4]), setup, ' '.join(d[setup][:4])) for n, d in sorted(hit.items())[:30]]
        sens = collections.Counter(n for p in diff for n in emits.get(p, ()))
        out.append('  instances emitted by DIFFERENT sources (any new file under %s that emits one would clash): %d names' % (setup, len(sens)))
        out += ['    %4d sources  %s' % (c, n[:150]) for n, c in sens.most_common(10)]
    out += ['reading guide:',
            '  EQUAL is never proof that the build had the set-up: the plain source gives the same linked bytes, so EQUAL only says the set-up does no harm there.',
            '  no effect: the set-up changes no code of any function the object has under both set-ups (at most which out-of-line instances it emits); such a source says nothing and is not read.',
            '  EQUAL with an effect: the set-up reaches code of this source and every linked byte stays; the set-up could be applied here, no more than that.',
            '  DIFFERENT: functions that match today and would break under the set-up. For these the build did not have it; they are the only sources that decide anything.',
            '  DIFFERENT split by original source file: a rule per file is possible only for files without a DIFFERENT source, and the instances listed above are its link risk.',
            '  UNDECIDED, ERROR and rows whose effect was not recorded count for nothing either way.']
    return out


def census_wants(root=None):
    """{set-up: [integrated sources]} that files in submissions/ under that set-up are to be merged into."""
    out = collections.defaultdict(set)
    for name, files in setups_in_use(root).items():
        for p in files:
            for m in re.finditer(r'(?m)^// (?:merge-into|needs-merge-with): (.*)$', read(p, root)):
                out[name.split(' ')[0]] |= {'reconstruction/' + s for s in m.group(1).split()}
    return {k: sorted(v) for k, v in out.items()}


# ----------------------------------------------------------------- mathclass
def norm(text):
    """A class text for counting: no comments, no address suffixes, one blank between tokens."""
    return ' '.join(cxx.tokens(cxx.bare_text(cxx.clean(text)[0])))


WORD = re.compile(r'[A-Za-z_]\w*')
INLINE_NOTE = 'changes what is inline: read against the assembly'
OPERATOR = re.compile(r'\boperator\s*(\(\s*\)|\[\s*\]|[^\s\w(]+|\s[\w \t*&:<>]+?)\s*\(')
OP_CHARS = '=+*/<>&|!^%-'


def declared_above(src, raw, upto):
    """{name: (position, text)} of what a source declares at file level above `upto`: declarations (globals, typedefs,
    prototypes), types, #defines, and free functions (an inline one whole, another one as a prototype)."""
    out = {}

    def line(a, e):                                           # with a comment that ends the line (addresses stand there)
        m = re.compile(r'[ \t]*//[^\n]*').match(raw, e)
        return raw[a:m.end() if m else e].strip('\n') + '\n'
    for name, text in src.decls.items():
        at = src.code.find(text)
        if 0 <= at < upto:
            lead = len(text) - len(text.lstrip())
            out.setdefault(name, (at + lead, line(at + lead, at + len(text))))
    for name, (_, _, a, e) in src.types.items():
        if e <= upto:
            out[name] = (a, line(a, e))
    for m in cxx.DEFINE.finditer(src.mask):
        if m.start() < upto:
            out.setdefault(m.group(1), (m.start(), raw[m.start():m.end()] + '\n'))
    placed = {id(f) for v in src.placed.values() for f in v}
    for f in src.funcs:
        if f['e'] <= upto and f['qual'] and '::' not in f['qual'] and WORD.fullmatch(f['qual']):
            whole = f['inline'] and id(f) not in placed
            out.setdefault(func_name(src, f), (f['a'], line(f['a'], f['e']) if whole else raw[f['a']:f['b']].strip() + ';\n'))
    return out


def func_name(src, f):
    """The name of a file-level function as written (its `qual` has no address suffix)."""
    return cxx.decl_name(src.mask[f['a']:f['b']]) or f['qual']


def outer_words(text):
    """The identifiers of a class text that can mean something outside it: not the names of its own members, which hide
    a global of the same name, unless the text writes ::name."""
    mask = cxx.clean(text)[1]
    inner = {x for names, _ in cxx.members(class_body(text)[1]) for x in names}
    return {w for w in set(WORD.findall(mask)) if w not in inner or re.search(r'(?<![\w>])::\s*%s\b' % re.escape(w), mask)}


def needs_of(src, raw, a, e):
    """{name: (position, text)}: what the class text raw[a:e] uses of the declarations above it in its source, and what
    those use in turn. The type itself is not among them."""
    table = declared_above(src, raw, a)
    own = {n for n, (_, _, x, _) in src.types.items() if x == a}
    out, todo = {}, [outer_words(raw[a:e])]
    while todo:
        for w in todo.pop():
            if w in table and w not in out and w not in own:
                out[w] = table[w]
                todo.append(set(WORD.findall(cxx.clean(table[w][1])[1])))
    return out


def math_texts(root=None, types=MATH):
    """{type: {normalised text: [count, a text as written, {sources}, the source of that text, what it needs]}} over the
    integrated sources. What it needs: needs_of, the declarations of its source that the text as written refers to."""
    out = {t: {} for t in types}
    top = os.path.join(root or ROOT, 'reconstruction', 'src')
    for d, _, files in sorted(os.walk(top)):
        for f in sorted(files):
            if not layout.is_source(f):
                continue
            p = os.path.relpath(os.path.join(d, f), root or ROOT).replace(os.sep, '/')
            text = read(p, root)
            if not any(t in text for t in types):
                continue
            src = cxx.Source(text)
            for name, (_, _, a, e) in src.types.items():
                if cxx.bare(name) in out:
                    key = norm(text[a:e])
                    slot = out[cxx.bare(name)].get(key)
                    if slot is None:
                        slot = out[cxx.bare(name)][key] = [0, text[a:e], set(), p, needs_of(src, text, a, e) if len(src.code) == len(text) else {}]
                    slot[0] += 1
                    slot[2].add(p)
    return out


def renamed(text, names):
    """A class text with every identifier that is one of the math types under another suffix given the draft's name."""
    return re.sub(r'[A-Za-z_]\w*', lambda m: names.get(cxx.bare(m.group(0)), m.group(0)) if cxx.bare(m.group(0)) in MATH else m.group(0), text)


def class_body(text):
    """(bases, body) of one class text; body '' when it has none."""
    mask = cxx.clean(text)[1]
    b = mask.find('{')
    if b < 0:
        return '', ''
    return mask[:b].partition(':')[2].strip(), text[b + 1:cxx.close(mask, b) - 1]


def arity(tokens):
    """(least, most) arguments of a parameter list given as the tokens between its brackets."""
    if not tokens or tokens == ['void']:
        return 0, 0
    depth, most, defaults = 0, 1, 0
    for t in tokens:
        depth += (t in '([{') - (t in ')]}')
        if depth == 0 and t == ',':
            most += 1
        if depth == 0 and t == '=':
            defaults += 1
    return most - defaults, most


def methods(name, body):
    """{(method, most arguments): (least arguments, defined in the class text?)} of a class body; a constructor is called
    by the class's name, an operator `operator+=`. What is not read as a function is left out."""
    out = {}
    for _, toks in cxx.members(body):
        toks = list(toks)
        if '(' not in toks or toks[0] in ('class', 'struct', 'union', 'enum', 'typedef', 'friend'):
            continue
        i = toks.index('(')
        if 'operator' in toks[:i + 1]:
            k = toks.index('operator')
            if toks[k + 1:k + 3] == ['(', ')']:
                i = k + 3
            if i >= len(toks) or toks[i] != '(':
                continue
            what = 'operator' + ' '.join(toks[k + 1:i]).replace(' ', '') if not WORD.fullmatch(toks[k + 1]) else 'operator ' + ' '.join(toks[k + 1:i])
        elif i and WORD.fullmatch(toks[i - 1]):
            what = ('~' if i > 1 and toks[i - 2] == '~' else '') + toks[i - 1]
        else:
            continue
        depth, j = 0, i
        for j in range(i, len(toks)):
            depth += (toks[j] == '(') - (toks[j] == ')')
            if depth == 0:
                break
        least, most = arity(toks[i + 1:j])
        out[what, most] = (least, '{' in toks[j:])
    return out


def args_at(mask, at):
    """Number of arguments of the bracket that opens at mask[at], None when it does not close."""
    depth, n, some = 0, 1, False
    for i in range(at, len(mask)):
        c = mask[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                return n if some else 0
        elif depth == 1 and c == ',':
            n += 1
        elif not c.isspace():
            some = True
        if depth > 1:
            some = True
    return None


def lacks(name, own, new, rest, scopes):
    """'' or why a draft cannot compile with the class text `new` in place of its own text `own` of the type it calls
    `name`, as far as names show it. rest: the draft without `own`, masked; scopes: [(text, body)] of its file-level
    functions and types, each whole and from its opening brace (a variable is looked for where it is declared).
    Only what names show counts: a member reached through a variable declared with the type, or a member of the own text
    that the draft writes only after . or -> (so no other type of the file declares it; a type from a header could); a
    constructor call with a number of arguments no constructor takes; an operator of the own text applied to a variable
    declared with the type."""
    bases, body = class_body(new)
    if not body or bases:                                     # a base class may hold anything
        return ''
    n = re.escape(name)
    words = set(WORD.findall(cxx.clean(new)[1]))
    own_members = {x for names, _ in cxx.members(class_body(own)[1]) for x in names}
    used = set(re.findall(r'\b%s\s*::\s*(\w+)' % n, rest)) - {name, 'operator'}
    values = []                                               # per scope: the variables declared with the type, by value or reference, arrays apart
    for text, _ in scopes:
        value = set(re.findall(r'\b%s\b(?:\s+const\b)?\s*&?\s*(\w+)\s*(?=[;,)=\[])' % n, text))
        pointer = set(re.findall(r'\b%s\b(?:\s+const\b)?\s*\*\s*(?:const\s+)?(\w+)\s*(?=[;,)=\[])' % n, text))
        used |= {m for v, m in re.findall(r'\b(\w+)\s*\.\s*(\w+)', text) if v in value}
        used |= {m for v, m in re.findall(r'\b(\w+)\s*->\s*(\w+)', text) if v in pointer}
        values.append(value - set(re.findall(r'\b%s\b(?:\s+const\b)?\s*&?\s*(\w+)\s*\[' % n, text)))
    gone = sorted(m for m in used if m not in words)
    if gone:
        return 'lacks a member the draft uses: ' + ' '.join(gone)
    # a member of the own text that the draft only ever writes after . or ->, so that no other type of the file declares it
    lone = sorted(m for m in set(re.findall(r'(?:\.|->)\s*(\w+)', rest)) if m in own_members and m not in words and
                  len(re.findall(r'\b%s\b' % re.escape(m), rest)) == len(re.findall(r'(?:\.|->)\s*%s\b' % re.escape(m), rest)))
    if lone:
        return 'lacks a member the draft reaches and no other type of its file declares: ' + ' '.join(lone)
    have = methods(name, body)
    ctors = [(least, most) for (what, most), (least, _) in have.items() if what == name]
    want = set()
    for m in re.finditer(r'(?<![\w~:])(?<!::\s)%s\s*\(' % n, rest):
        if not re.search(r'(?:::|~|\boperator|\bstruct|\bclass)\s*$', rest[:m.start()]):
            k = args_at(rest, m.end() - 1)
            if k is not None:
                want.add(k)
    for _, text in scopes:
        if re.search(r'(?:^|[;{}])\s*%s\s+\w+\s*(?:\[[^\]]*\]\s*)*;' % n, text):
            want.add(0)
        for m in re.finditer(r'(?:^|[;{}])\s*%s\s+\w+\s*\(' % n, text):
            k = args_at(text, m.end() - 1)
            if k:
                want.add(k)
    bad = sorted(k for k in want if k != 1 and not ((k == 0 and not ctors) or any(a <= k <= b for a, b in ctors)))
    if bad:
        return 'lacks a constructor the draft uses: ' + ', '.join('%d arguments' % k if k else 'no arguments' for k in bad)
    if any(what.startswith('operator ') for what, _ in have):      # a conversion may stand in for an operator
        return ''
    mine = {what[8:] for what, _ in methods(name, class_body(own)[1]) if what.startswith('operator') and not what.startswith('operator ')}
    theirs = {what[8:] for what, _ in have if what.startswith('operator')}
    free = {re.sub(r'\s', '', x) for x in OPERATOR.findall(rest)}
    gone = []
    for op in sorted(mine - theirs - free - {'='}):
        if op in ('[]', '()'):
            pat = r'\b(\w+)\s*' + re.escape(op[0])
        else:
            pat = r'\b(\w+)\s*%s(?![%s])' % (re.escape(op), re.escape(OP_CHARS))
        hit = [m for (text, _), value in zip(scopes, values) for m in re.finditer(pat, text)
               if m.group(1) in value and (op != '()' or not re.search(r'\b%s\b[\s&]*$' % n, text[:m.start()]))
               and (op[0] not in OP_CHARS or text[m.end(1):m.end()].strip() == op)]
        if hit:
            gone.append(op)
    return 'lacks an operator the draft uses: ' + ' '.join(gone) if gone else ''


def declared_only(name, own, new):
    """['Class()', 'Set(3)', ...]: constructors and methods that the draft's own text defines in the class and the new
    text only declares. Such a variant does not compile the same function any more."""
    old, now = methods(name, class_body(own)[1]), methods(name, class_body(new)[1])
    return sorted('%s(%s)' % (what, most or '') for (what, most), (_, inline) in old.items() if inline and (what, most) in now and not now[what, most][1])


MATH_CALL = re.compile(r'\b(?:sqrtf?|fabsf?|sinf?|cosf?|tanf?|atan2f?|atanf?|acosf?|asinf?|floorf?|ceilf?|powf?|fmodf?)\s*\(')


def math_variants(draft, texts, near=(), top=5, cap=12):
    """([(name, text, info)], [(name, reason)]): for each math type the draft defines, the draft with another text of that
    type, and the texts left out because the draft cannot compile with them (lacks). near: sources of integrated
    functions from the same original file, whose texts come first (at most cap per type). The declarations of its source
    that a text refers to and the draft does not have stand right above it (info `with`); a text that only declares what
    the draft's own text has inline carries INLINE_NOTE (info `note`, `declared_only`)."""
    src = cxx.Source(draft)
    if src.unread or len(src.code) != len(draft):
        return [], []
    mine = {cxx.bare(n): (n, a, e) for n, (_, _, a, e) in src.types.items() if cxx.bare(n) in texts}
    names = {b: n for b, (n, _, _) in mine.items()}
    known = set(src.types) | set(src.decls) | set(src.macros) | {f['qual'] for f in src.funcs} | {func_name(src, f) for f in src.funcs}
    out, skipped = [], []
    for t in [t for t in MATH if t in mine]:
        name, a, e = mine[t]
        ranked = sorted(texts[t].items(), key=lambda kv: (-kv[1][0], kv[0]))
        first = [kv for kv in ranked if kv[1][2] & set(near)]
        picks = first[:cap] + [kv for kv in ranked[:top] if kv not in first[:cap]]
        own = norm(draft[a:e])
        rest = src.mask[:a] + ' ' * (e - a) + src.mask[e:]
        scopes = [(rest[f['a']:f['e']], rest[f['b']:f['e']]) for f in src.funcs] + [(rest[x:y], '') for n, (_, _, x, y) in src.types.items() if n != name]
        for key, (count, text, srcs, home, needs) in (k for k in picks if k[0] != own):
            tag = 'm_%s_%s' % (t[4:], hashlib.sha1(key.encode()).hexdigest()[:6])
            new = renamed(text, names)
            why = lacks(name, draft[a:e], new, rest, scopes)
            if why:
                skipped.append((tag, why))
                continue
            take, todo = {}, [outer_words(text)]
            while todo:                                       # only what is reached without passing through a name the draft has
                for w in todo.pop():
                    if w in needs and w not in take and w not in known and names.get(cxx.bare(w), w) not in known:
                        take[w] = needs[w]
                        todo.append(set(WORD.findall(cxx.clean(needs[w][1])[1])))
            above = ''.join(renamed(x, names) for _, x in sorted(take.values()))
            if re.search(r'\b%s\b' % re.escape(name), cxx.clean(above)[1]):       # a global of the type itself: announce the type
                key_word = re.match(r'\s*(class|struct|union)\b', new)
                above = '%s %s;\n' % (key_word.group(1), name) * bool(key_word) + above
            if MATH_CALL.search(cxx.clean(above + new)[1]) and not re.search(r'#\s*include\s*<c?math(?:\.h)?>', draft):
                above = '#include <math.h>\n' + above            # sqrt, fabs and the like, used by the text and not declared by the draft
            info = {'type': t, 'count': count, 'near': bool(srcs & set(near)), 'from': home}
            if take:
                info['with'] = sorted(take, key=str.lower)
            only = declared_only(name, draft[a:e], new)
            if only:
                info.update(note=INLINE_NOTE, declared_only=only)
            out.append((tag, draft[:a] + above + new + draft[e:], info))
    return out, skipped


def near_sources(va, units, placed):
    """Integrated sources that hold functions of the original source file of va."""
    unit = units.get(va, {}).get('unit')
    return sorted({src for k, (src, _) in placed.items() if unit and units.get(k, {}).get('unit') == unit and k != va}) if unit else []


# ----------------------------------------------------------------- run
def load_units(root=None):
    import origfiles
    try:
        return origfiles.load(os.path.join(root or ROOT, origfiles.OUT))
    except SystemExit:
        return {}


def append(path, rows, root=None):
    p = os.path.join(root or ROOT, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'a', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write('\t'.join(re.sub(r'[\t\r\n]+', ' ', str(x)) for x in r) + '\n')


def log_rows(kind, root=None):
    out = []
    try:
        with open(os.path.join(root or ROOT, STORE, kind + '.tsv'), encoding='utf-8') as f:
            out = [r for r in (line.rstrip('\n').split('\t') for line in f) if len(r) >= 8]
    except OSError:
        pass
    return out


def key_of(text):
    return hashlib.sha1(text.encode('latin-1', 'replace')).hexdigest()[:12]


def real_grade(path):
    """What `./sc4 check` does with a file: (functions, errors). The object it leaves in work/ is removed again."""
    import sc4
    obj = os.path.join(ROOT, 'work', os.path.splitext(os.path.basename(path))[0] + '.obj')
    had = os.path.exists(obj)
    res, errors, _ = sc4.grade(path)
    if not had and os.path.exists(obj):
        os.remove(obj)
    return res, errors


def judge(va, res, errors, base, bodies=()):
    """(verdict, rel or '', detail) of one graded variant. base: the draft's rel from the same grader, or None."""
    by = {d['va']: d for d in res}
    me = by.get(va)
    if me is None:
        return 'ERROR', '', (errors or ['the function is not in the object'])[0][:300]
    off = [b for b in bodies if by.get(b, {}).get('verdict') not in ('MATCH', 'TAKEN')]
    if off:
        return 'BODY-DIFF', '', 'not the original bytes or not there: ' + ' '.join('%s %s' % (b, by.get(b, {}).get('verdict', 'missing')) for b in off)
    if me['verdict'] == 'MATCH':
        return 'MATCH', 0.0, ''
    if 'rel' not in me:
        return 'ERROR', '', '%s without a measure' % me['verdict']
    rel = me['rel']
    if base is None:
        return 'SAME', rel, 'the draft itself did not grade: nothing to compare with'
    return ('BETTER' if rel < base else 'WORSE' if rel > base else 'SAME'), rel, me['verdict']


WORSE_NOTE = 'makes another function of the file worse'


def side_effects(va, before, after):
    """What a variant does to the other functions of its file, against the draft graded the same way: the ones that
    matched and no longer do, or whose rel rose. A variant can reach its own function by changing a callee that stands in
    the same file into wrong code; the verdict of its own function does not show that."""
    was, out = {d['va']: d for d in before or ()}, []
    for d in after:
        o = was.get(d['va'])
        if d['va'] == va or o is None:
            continue
        a = 0.0 if o.get('verdict') == 'MATCH' else o.get('rel')
        b = 0.0 if d.get('verdict') == 'MATCH' else d.get('rel')
        if a is not None and b is not None and b > a:
            out.append('%s %.3f to %.3f' % (d['va'], a, b))
    return '%s: %s' % (WORSE_NOTE, ', '.join(out)) if out else ''


def variants_of(kind, row, draft, ctx, opt):
    va = row['va'].upper().zfill(8)
    if kind == 'bodies':
        return bodies_variants(row, draft, ctx['placed'], ctx['units'], ctx.get('root'), opt.get('distance', 0x8000), opt.get('cap', 12), opt.get('plain', False))
    if kind == 'stl':
        return stl_variants(draft), []
    near = ['reconstruction/' + s for s in near_sources(va, ctx['units'], ctx['placed'])]
    return math_variants(draft, ctx['texts'], near, opt.get('top', 5), opt.get('cap', 12))


def context(kind, root=None):
    ctx = {'root': root}
    if kind in ('bodies', 'mathclass'):
        ctx.update(placed=placed_names(root), units=load_units(root))
    if kind == 'mathclass':
        ctx['texts'] = math_texts(root)
    return ctx


def plan(kind, rows, ctx, opt, root=None):
    """[(row, [(name, text, info)], [(callee, reason)])] for the functions that have at least one variant or a callee left out."""
    out = []
    for r in rows:
        v, skipped = variants_of(kind, r, read(r['best_file'], root), ctx, opt)
        if v or skipped:
            out.append((r, v, skipped))
    return out


def run(kind, rows, ctx, opt, grade=None, root=None, retry=False, say=lambda s: None):
    """Write and grade the variants of the given functions. Returns a Counter of verdicts."""
    grade = grade or real_grade
    seen = set() if retry else {(r[1], r[2], r[6]) for r in log_rows(kind, root)}
    count = collections.Counter()
    for r, variants, _ in plan(kind, rows, ctx, opt, root):
        va = r['va'].upper().zfill(8)
        draft = read(r['best_file'], root)
        todo = [v for v in variants if (va, v[0], key_of(v[1])) not in seen]
        if not todo:
            continue
        folder = os.path.join(STORE, kind, va)
        os.makedirs(os.path.join(root or ROOT, folder), exist_ok=True)
        base, before = None, None
        if any(v[2].get('graded', True) for v in todo):
            res, errors = grade(put(folder, '%s_%s_base.cpp' % (va, kind), draft, root))
            verdict, base, detail = judge(va, res, errors, None)
            base = base if verdict in ('MATCH', 'SAME') else None
            before = res
        for name, text, info in todo:
            path = put(folder, '%s_%s.cpp' % (va, name), text, root)
            if not info.get('graded', True):
                verdict, rel, detail = 'UNBOUND', '', 'bodies %s; bind %s' % (' '.join(info['bodies']), ' '.join(info['bind']))
            else:
                res, errors = grade(path)
                verdict, rel, detail = judge(va, res, errors, base, info.get('bodies', ()))
                detail = '; '.join(x for x in (info.get('note'), side_effects(va, before, res), detail, ' '.join('%s=%s' % (k, v) for k, v in sorted(info.items()) if k not in ('graded', 'note'))) if x)
            append(os.path.join(STORE, kind + '.tsv'), [(time.strftime('%Y-%m-%d %H:%M'), va, name, verdict,
                                                         '' if base is None else base, rel, key_of(text), detail)], root)
            count[verdict] += 1
        say('%s: %d variants' % (va, len(todo)))
    return count


def put(folder, name, text, root=None):
    """Write one generated file below .local/sweep/ and return its path from the root."""
    path = os.path.join(folder, name)
    full = os.path.abspath(os.path.join(root or ROOT, path))
    if not full.startswith(os.path.abspath(os.path.join(root or ROOT, STORE)) + os.sep):
        raise ValueError('sweep writes below %s only: %s' % (STORE, path))
    with open(full, 'wb') as f:
        f.write(text.encode('latin-1', 'replace'))
    return path.replace(os.sep, '/')


def show(kind, root=None):
    """Lines: the verdict counts, and per function its best graded variant when that beats the draft."""
    rows = log_rows(kind, root)
    last = collections.OrderedDict(((r[1], r[2]), r) for r in rows)
    n = collections.Counter(r[3] for r in last.values())
    out = ['%s: %d variants of %d functions; %s' % (kind, len(last), len({k[0] for k in last}), ', '.join('%d %s' % (c, v) for v, c in n.most_common()) or 'nothing run yet')]
    noted = sum(1 for r in last.values() if r[3] == 'BETTER' and INLINE_NOTE in r[7])
    if noted:
        out[0] += ' (%d of them %s)' % (noted, INLINE_NOTE.replace('changes', 'change'))
    best = {}
    for (va, name), r in last.items():
        if r[3] in ('MATCH', 'BETTER') and (va not in best or float(r[5]) < float(best[va][5])):
            best[va] = r
    for va, r in sorted(best.items()):
        verdict = '%s (%s)' % (r[3], INLINE_NOTE) if r[3] == 'BETTER' and INLINE_NOTE in r[7] else r[3]
        if r[3] in ('MATCH', 'BETTER') and WORSE_NOTE in r[7]:
            verdict += ' (%s)' % r[7][r[7].index(WORSE_NOTE):].split(';')[0]
        out.append('  %s %-6s rel %s -> %s  %s/%s/%s/%s_%s.cpp' % (va, verdict, r[4], r[5], STORE.replace(os.sep, '/'), kind, va, va, r[2]))
    if best:
        out.append('each line is one compile of a generated file: read it, `./sc4 check` it, and file it with `./sc4 submit` if it holds')
    return out


def plan_lines(kind, planned, limit=40):
    nv = sum(len(v) for _, v, _ in planned)
    out = ['%s: %d variants for %d functions' % (kind, nv, sum(1 for _, v, _ in planned if v))]
    if kind == 'bodies':
        seen = {}
        for r, v, _ in planned:
            for _, _, info in v:
                for b, how in zip(info['bodies'], info['bind']):
                    seen[r['va'], b] = how
        c = collections.Counter(seen.values())
        out.append('  %d bodies; bind: %s; %d variants would be graded, %d are written only (UNBOUND)' % (
            len(seen), ', '.join('%d %s' % (c[k], k) for k in ('name', 'tagged', 'unknown')),
            sum(1 for _, v, _ in planned for x in v if x[2]['graded']), sum(1 for _, v, _ in planned for x in v if not x[2]['graded'])))
        left = collections.Counter(re.sub(r'\(.*\)|:.*', '', why).strip() for _, _, s in planned for _, why in s)
        out += ['  left out: %d %s' % (n, why) for why, n in left.most_common()]
    if kind == 'mathclass':
        c = collections.Counter(info['type'] for _, v, _ in planned for _, _, info in v)
        out.append('  ' + ', '.join('%s %d' % (t, c[t]) for t in MATH) + '; %d from the same original file' % sum(
            1 for _, v, _ in planned for _, _, info in v if info['near']))
        left = collections.Counter(re.sub(r':.*', '', why).strip() for _, _, s in planned for _, why in s)
        out += ['  left out: %d %s' % (n, why) for why, n in left.most_common()]
        marked = sum(1 for _, v, _ in planned for x in v if x[2].get('note'))
        out += ['  %d variants %s (marked *)' % (marked, INLINE_NOTE.replace('changes', 'change'))] * bool(marked)
    for r, v, skipped in planned[:limit]:
        out.append('  %s %-5s rel %-5s %d variants%s' % (r['va'], r['status'], r.get('rel', ''), len(v), ''.join(
            [': ' + ' '.join(x[0] + '*' * bool(x[2].get('note')) for x in v[:6]) + (' ...' if len(v) > 6 else '')] * bool(v))))
    if len(planned) > limit:
        out.append('  ... (%d more; --json lists all)' % (len(planned) - limit))
    return out


def main(argv):
    p = argparse.ArgumentParser(prog='sweep', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('kind', choices=KINDS)
    p.add_argument('command', choices=('plan', 'run', 'show', 'census'))
    p.add_argument('rest', nargs='*')
    p.add_argument('--region', default='game')
    p.add_argument('--distance', type=lambda s: int(s, 16), default=0x8000)
    for o, d in (('--limit', 0), ('--cap', 12), ('--top', 5), ('--batch', 40), ('--jobs', 2)):
        p.add_argument(o, type=int, default=d)
    for o in ('--plain', '--retry', '--json', '--spread'):
        p.add_argument(o, action='store_true')
    a = p.parse_args(argv)
    say = lambda s: print(s, file=sys.stderr, flush=True)   # noqa: E731
    if a.command == 'census':
        return census_main(a, p, say)
    if a.command == 'show':
        print('\n'.join(show(a.kind)))
        return 0
    opt = {'distance': a.distance, 'cap': a.cap, 'plain': a.plain, 'top': a.top}
    rows = open_rows(fndb_rows(), a.region, a.rest)
    ctx = context(a.kind)
    if a.command == 'plan':
        planned = plan(a.kind, rows, ctx, opt)[:a.limit or None]
        if a.json:
            print(json.dumps({'kind': a.kind, 'open': len(rows), 'functions': [
                {'va': r['va'], 'status': r['status'], 'rel': r.get('rel'), 'draft': r['best_file'],
                 'variants': [dict(info, name=n) for n, _, info in v], 'left_out': s} for r, v, s in planned]}, indent=1))
        else:
            print('%d open functions with a draft (%s)' % (len(rows), a.region))
            if a.kind == 'stl':
                use = setups_in_use()
                print('set-ups in submissions/: ' + (', '.join('%s %d' % (k, len(v)) for k, v in sorted(use.items())) or 'none'))
            print('\n'.join(plan_lines(a.kind, planned)))
        return 0
    todo = [r for r, v, _ in plan(a.kind, rows, ctx, opt) if v][:a.limit or None]
    try:
        count = run(a.kind, todo, ctx, opt, retry=a.retry, say=say)
    except ImportError as e:        # the grader's own modules are missing: the machine is not set up
        print('sweep: the grader cannot start here (%s): run ./sc4 doctor' % e)
        return 5
    print(', '.join('%d %s' % (c, v) for v, c in count.most_common()) or 'nothing new to try (--retry tries again)')
    print('\n'.join(show(a.kind)))
    return 0


def census_main(a, p, say):
    if a.kind != 'stl':
        p.error('census belongs to stl')
    what = a.rest[0] if a.rest else 'plan'
    if what == 'plan':
        src = stl_sources()
        path = os.path.join(STORE, 'stl', 'census.txt')
        os.makedirs(os.path.join(ROOT, os.path.dirname(path)), exist_ok=True)
        with open(os.path.join(ROOT, path), 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(src) + '\n')
        done = census_log()
        print('%d integrated sources include an STL header; the list is in %s' % (len(src), path.replace(os.sep, '/')))
        for s in list(SETUPS)[1:]:
            print('  plain against %-12s %d to compare, %d done: ./sc4 sweep stl census run %s [--limit N --spread]' % (
                s, len(src) - len(done.get(s, {})), len(done.get(s, {})), s))
        return 0
    if what == 'run':
        setup = a.rest[1] if len(a.rest) > 1 else ''
        if setup not in SETUPS or setup == 'plain':
            p.error('census run <%s>' % '|'.join(list(SETUPS)[1:]))
        try:
            count = census_run(setup, a.limit, a.spread, a.batch, a.jobs, a.retry, say=say)
        except Exception as e:      # the build container is not there, or the object check stopped
            print('census: the object check did not run: %s' % e)
            return 1
        print(', '.join('%d %s' % (c, 'no effect' if v == NO_EFFECT else v) for v, c in count.most_common()) or 'nothing left to compare')
    if what not in ('run', 'show'):
        p.error('census plan|run|show')
    results = census_log()
    if not results:
        print('no census result yet: ./sc4 sweep stl census run <set-up>')
        return 0
    paths = {q for res in results.values() for q in res} | {q for v in census_wants().values() for q in v}
    print('\n'.join(census_report(results, source_units(), {q: emitted(q) for q in paths}, census_wants())))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
