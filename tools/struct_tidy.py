"""tidy: apply the three rules whose fix is mechanical, without a reader.

    tidy plan <rule> [--folder game/] [--with-named]               what would change and what stays, with the reasons; changes nothing
    tidy run  <rule> [--folder game/] [--limit N] [--spread] [--batch 40] [--jobs 2] [--retry] [--text-only]
              [--all-markers] [--trust-layout] [--with-named]      prove each rewrite, write the proven ones
    tidy show <rule>                                               what the runs so far found; changes nothing

<rule> is the id of the rule (or its short name):
  note-tool-marker  (markers)  the lines `// submitted:`, `//@@block`, `// merge-into:`, `// merge-vas:` and the banners around
                               generated vtable types are deleted.
  pad-false-offset  (pads)     a member `pad_0xad...` becomes `unknown_0xNN`, NN its offset in the type.
  decl-unused       (unused)   prototypes and types the file never uses are deleted, until the detector finds none; a type
                               with named members or slots stays and is listed.
Each pass finds its places with the detector of the rule (tools/structnotes/detectors.py) and counts what it resolved with the
same detector, so a file it rewrites in full no longer shows in `./sc4 review`.

Proof. Nothing is written that is not proven, and nothing else in the working tree is touched at any time.
  markers  When only whole comment lines go, the text the compiler sees is the same but for line numbers. That is checked with
           the project's scanner (tools/structnotes/cxx.py): the code with the comments blanked must be the old code without
           the cut lines, byte for byte; a file where it is not is refused. Such a file is written without a compile. A file
           that reads line numbers after the first cut (__LINE__, an assert, a macro made of them) goes through the object
           check instead. --text-only writes the first kind and leaves the second.
  pads     A name is not in the object, so equal objects say nothing about the offset. The check is therefore made twice:
           first with a line behind each type that does not compile unless the member is at that offset
           (`typedef char sc4_tidy_N[(unsigned)&((T *)0)->unknown_0x1c == 0x1c ? 1 : -1];`), then with the text as it will be
           written. Both must be EQUAL. --trust-layout leaves the first check out and relies on the offsets worked out here.
  unused   The object check.
The object check is the one of `./sc4 struct check` (before: HEAD), run as `./sc4 struct adopt` runs it: the rewritten text is
compared without being written, a source is written only when its verdict is EQUAL and the file still holds the bytes the
rewrite was made from, sources the compiler dropped are compiled again. Verdicts go to .local/structural/tidy/<rule>.tsv.
Written files are ordinary working-tree changes: read the diff, then `./sc4 struct verify`. A full build stays the authority.

What stays, with the reason in `plan`:
  markers  a marker that shares its line with code or is continued with a backslash; a `//@@block <address>` line that is the
           only place where the file names that address: tools/tumerge.py reads it when a function is merged into the file
           (--all-markers deletes those too).
  pads     a member whose offset is not certain: a member or base of unknown size before it, more than one base, a virtual
           base, a bit-field or a pointer to member before it, a template, a file that changes packing or alignment, a type
           where a member that carries its offset in its name is not at that offset; a name that a macro writes; a name that is
           also used and is declared in more than one type; a `pad_0xad` that is no member (a local, a global).
  unused   a type with a named member, virtual slot or enumerator: deleting it would delete what somebody found out. `plan`
           lists these types with their names; --with-named deletes them too. A filler name is not a name (pad_0xad,
           unknown_0x1c, field_0c, vfn_0x30, Slot12, Unused7, pad, vptr; the pattern is cxx.FILLER and cxx.FILLER_MEMBER,
           the first is also what tools/ifaceheaders.py takes for a filler slot), nor is the type's own name.
           Also: a declaration inside an #if block or with a preprocessor line in it, and what the scanner cannot place.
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
import struct_adopt as A  # noqa: E402
from structnotes import cxx, detectors, index  # noqa: E402

ROOT = A.ROOT
STORE = os.path.join('.local', 'structural', 'tidy')
MARK, PAD, DEAD = 'note-tool-marker', 'pad-false-offset', 'decl-unused'
SHORT = {'markers': MARK, 'pads': PAD, 'unused': DEAD}
ROUNDS = 8


def count(rule, text, header=False):
    """How many places the detector of the rule finds in a text, as the index counts them."""
    if rule == MARK:
        return sum(1 for _ in detectors.FILE_RAW['tool-marker'](text.replace('\r', '')))
    src = cxx.Source(text)
    if rule == PAD:
        return sum(1 for _ in detectors.FILE['false-pad'](src.mask))
    return 0 if header else len(detectors.unused_declarations(src))


def splice(text, edits):
    """The text with [(from, to, put)] applied. The offsets are those of the text with \\r\\n read as \\n; every other byte,
    line ends included, stays. None when two edits overlap."""
    ends = [m.start() - k for k, m in enumerate(re.finditer('\r\n', text))]
    out, at = [], 0
    for a, e, put in sorted(edits):
        a, e = a + bisect.bisect_left(ends, a), e + bisect.bisect_left(ends, e)
        if a < at:
            return None
        out += [text[at:a], put]
        at = e
    return ''.join(out) + text[at:]


def note(skip=''):
    return {'fixed': 0, 'left': collections.Counter(), 'skip': skip, 'proof': 'object', 'prove': None, 'kept': 0}


def opened(raw):
    """(text, the same with \\n line ends, why it is not read)"""
    text = raw.decode('latin-1')
    norm = text.replace('\r\n', '\n')
    return text, norm, 'a lone carriage return: the scanner does not keep such lines in place' if '\r' in norm else ''


# --- markers

BANNER_END = re.compile(r'[ \t]*// ---- end generated types ----[ \t]*\n?\Z')
BLOCK = re.compile(r'//@@block\s+([0-9A-Fa-f]{8})')
GOES_ON = ('\\', '??/')
LINE = re.compile(r'__LINE__|\w*(?:[Aa][Ss][Ss][Ee][Rr][Tt]|[Vv][Ee][Rr][Ii][Ff][Yy])\w*|\b_RPTF?\d\b')
_tumerge = []


def merge_addresses(text):
    """The addresses tools/tumerge.py takes a base file to hold, with its own function."""
    if not _tumerge:
        here = os.getcwd()
        try:
            import tumerge                                     # (it changes the working directory when it is loaded)
        finally:
            os.chdir(here)
        _tumerge.append(tumerge)
    return _tumerge[0].vas_of(text)


def line_macros(texts):
    """Names of macros whose text reads the line number, directly or through another of them."""
    defs = [(m.group(1), m.group(2)) for t in texts for m in cxx.DEFINE.finditer(cxx.clean(t)[1])]
    names, more = set(), True
    while more:
        more = {n for n, body in defs if n not in names and (LINE.search(body) or names & set(re.findall(r'\w+', body)))}
        names |= more
    return names


_headers = {}


def header_line_macros(root=None):
    root = root or ROOT
    if root not in _headers:
        texts = []
        for d, _, fs in os.walk(os.path.join(root, A.INC)):
            for f in fs:
                with open(os.path.join(d, f), 'rb') as h:
                    texts.append(h.read().decode('latin-1'))
        _headers[root] = line_macros(texts)
    return _headers[root]


def reads_lines(part, whole, root=None):
    """Does this part of a file read line numbers? Macros of the whole file and of the project's headers count."""
    if LINE.search(part):
        return True
    return bool(set(re.findall(r'[A-Za-z_]\w*', part)) & (line_macros([whole]) | header_line_macros(root)))


def tidy_markers(raw, path='', root=None, all_markers=False, **_):
    """(new bytes or None, info). Only whole lines go, and only when the scanner then sees the same code."""
    text, norm, bad = opened(raw)
    info = note(bad)
    if bad:
        return None, info
    starts = [0] + [m.end() for m in re.finditer('\n', norm)] + [len(norm)]
    code = cxx.clean(norm)[0]
    hit = sorted({bisect.bisect_right(starts, a) - 1 for a, _ in detectors.FILE_RAW['tool-marker'](norm)})

    def why_not(i):
        s, before = norm[starts[i]:starts[i + 1]], norm[starts[i - 1]:starts[i]] if i else ''
        if not s.lstrip(' \t').startswith('//') or code[starts[i]:starts[i + 1]].strip():
            return 'the marker shares its line with code'
        if s.rstrip('\n').endswith(GOES_ON) or before.rstrip('\n').endswith(GOES_ON):
            return 'the line is continued with a backslash'
        return ''
    cut = set()
    for i in hit:
        why = why_not(i)
        if why:
            info['left'][why] += 1
            continue
        cut.add(i)
        if 'generated vtable types' in norm[starts[i]:starts[i + 1]]:       # its closing banner says nothing without it
            for j in range(i + 1, len(starts) - 1):
                s = norm[starts[j]:starts[j + 1]]
                if 'generated vtable types' in s:
                    break
                if BANNER_END.match(s):
                    if not why_not(j):
                        cut.add(j)
                    break

    def without(lines):
        return [(starts[i], starts[i + 1], '') for i in sorted(lines)]
    if cut and not all_markers:
        lost = merge_addresses(norm) - merge_addresses(splice(norm, without(cut)))
        keep = {i for i in cut for m in [BLOCK.match(norm, starts[i])] if m and m.group(1).upper() in lost}
        if keep:
            info['left']['the only line that names its address: tools/tumerge.py reads it (--all-markers)'] += len(keep)
            info['kept'] = len(keep)
            cut -= keep
    if not cut:
        info['skip'] = 'nothing it may delete' if hit else 'no marker'
        return None, info
    edits = without(cut)
    new = splice(norm, edits)
    if cxx.clean(new)[0] != splice(code, edits):
        info['skip'] = 'the scanner does not see the same code after the cut'
        return None, info
    info['fixed'] = count(MARK, norm) - count(MARK, new)
    info['proof'] = 'object' if reads_lines(new[edits[0][0]:], norm, root) else 'text'
    return splice(text, edits).encode('latin-1'), info


# --- pads

PADNAME = re.compile(r'pad_0xad[0-9a-fA-F]*\Z')                 # the detector's names, and those it misses: a letter in the digits
PADS = re.compile(r'\bpad_0xad[0-9a-fA-F]*\b')
PACKING = re.compile(r'#[ \t]*pragma[ \t]+pack\b|\b__declspec\s*\(\s*align\b')
OFFSET_NAME = re.compile(r'(?:pad|unk|unknown|field|gap|fill|filler|reserved|unused|[fm])_?0x([0-9a-fA-F]+)\Z')
ACCESS = ('public', 'private', 'protected')
_laid = []


def laid_class():
    """semnames' reader of one file (its preprocessor, class parser and layout), which also keeps where each class stands."""
    if not _laid:
        from semnames import scan

        class Laid(scan.File):
            def run(self):
                self.laid = []
                super().run()

            def type(self, c):
                n = len(self.r['types'])
                super().type(c)
                if len(self.r['types']) > n:
                    self.laid.append((c, self.p.where[id(c)], self.r['types'][-1][3]))
        _laid.append(Laid)
    return _laid[0]


def new_name(offset):
    return 'unknown_0x%02x' % offset


def tidy_pads(raw, path='', root=None, trust_layout=False, **_):
    """(new bytes or None, info). info['prove'] is the new text with a line behind each type that compiles only when every
    renamed member is at the offset its name says; None with trust_layout."""
    root = root or ROOT
    text, norm, bad = opened(raw)
    info = note(bad)
    if bad:
        return None, info
    mask = cxx.clean(norm)[1]
    every = [m.start() for m in PADS.finditer(mask)]
    if not every:
        info['skip'] = 'no such name'
        return None, info
    full = os.path.join(root, path)
    try:
        f = laid_class()(full, (os.path.join(root, A.INC),), norm)
    except (RecursionError, IndexError, KeyError, ValueError, TypeError, AttributeError) as e:
        info['skip'] = 'the layout reader failed: %s' % type(e).__name__
        return None, info
    t = f.t
    live = {x[2] for x in t if x[1] == full and not x[3]}      # offsets of tokens that are compiled as written
    packed = bool(PACKING.search(mask))
    decls = []                                                 # [offset, old name, new name or None, why not, class, token of the ; ]
    for c, (a, e), members in f.laid:
        nested = sorted((i, x[0]) for i, x in f.bodies.items() if a < i < e)
        mine, k, depth, odd = [], a + 1, 0, ''
        while k < e:
            if nested and nested[0][0] == k:
                k = nested.pop(0)[1]
                continue
            w = t[k][0]
            if w in '{([':
                depth += 1
            elif w in '})]':
                depth -= 1
            elif depth == 0 and PADNAME.match(w):
                mine.append((k, odd))
            elif depth == 0 and (w == ':' and t[k - 1][0] not in ACCESS + (')',) or w == '*' and t[k - 1][0] == '::'):
                odd = 'a bit-field or a pointer to member before it'
            k += 1
        named = [m for m in members if PADNAME.match(m[0])]
        if not mine and not named:
            continue
        head = a
        while head > 0 and t[head][0] not in ('class', 'struct'):
            head -= 1
        why = ('the file changes packing or alignment' if packed else 'in a template' if c.tmpl or head and t[head - 1][0] == '>' else
               'more than one base' if len(c.bases) > 1 else 'a virtual base' if any(x[0] == 'virtual' for x in t[head:a]) else
               'in an unnamed struct or union' if [m[0] for m in named] != [t[k][0] for k, _ in mine] else '')
        if not why:
            for m in members:
                x = OFFSET_NAME.match(m[0])
                if x and not PADNAME.match(m[0]) and isinstance(m[1], int) and int(x.group(1), 16) != m[1]:
                    why = 'a member named after its offset is not at that offset here'
                    break
        end = e
        while end < len(t) and t[end][0] != ';':
            end += 1
        taken = {m[0] for m in members}
        for (k, odd), m in zip(mine, named if len(named) == len(mine) else [None] * len(mine)):
            w = why or odd
            if not w and not isinstance(m[1], int):
                w = 'a member or base of unknown size before it'
            if not w and (t[k][1] != full or t[k][3]):
                w = 'a macro writes the name'
            new = None if w else new_name(m[1])
            if new and (new in taken or new in f.src.text and re.search(r'#[ \t]*define[ \t]+%s\b' % new, f.src.text)):
                new, w = None, 'unknown_0xNN is taken in the type'
            if new:
                taken.add(new)
            decls.append([t[k][2], t[k][0], new, w, c.name, t[end] if end < len(t) else None])
    by = collections.defaultdict(list)
    for d in decls:
        by[d[1]].append(d)
    at = {d[0] for d in decls}
    uses = collections.defaultdict(list)
    for o in every:
        if o not in at:
            uses[PADS.match(mask, o).group(0)].append(o)
    edits = []
    for name, where in uses.items():
        ds = by.get(name, [])
        if not ds:
            info['left']['no member the reader sees (a local, a global, an unnamed struct or union, a type in a macro or an #if)'] += len(where)
        elif len(ds) == 1 and ds[0][2] and all(o in live for o in where):
            edits += [(o, o + len(name), ds[0][2]) for o in where]
        else:
            for d in ds:
                if d[2]:
                    d[2], d[3] = None, 'the name is also used, and is declared in more than one type or used in a macro'
            info['left']['a use of a name that stays'] += len(where)
    proofs = collections.defaultdict(list)
    for o, name, new, why, cls, semi in decls:
        if not new:
            info['left'][why] += 1
            continue
        edits.append((o, o + len(name), new))
        proofs[cls, semi].append(new)
    if not edits:
        info['skip'] = 'no member whose offset is certain'
        return None, info
    out = splice(text, edits)
    info['fixed'] = count(PAD, norm) - count(PAD, out)
    if not trust_layout:
        lines, n = [], 0
        for (cls, semi), names in proofs.items():
            if semi is None or semi[1] != full or semi[3] or not re.match(r'[A-Za-z_]\w*\Z', cls):
                info['prove'] = b''                            # no place for the line: this file cannot be proven
                break
            for new in names:
                lines.append((semi[2] + 1, semi[2] + 1, ' typedef char sc4_tidy_%d[(unsigned)&((%s *)0)->%s == 0x%s ? 1 : -1];' % (
                    n, cls, new, new.rsplit('x', 1)[1])))
                n += 1
        else:
            info['prove'] = splice(text, edits + lines).encode('latin-1')
        if not info['prove']:
            info['left'] = collections.Counter({'no place for the line that proves the offsets (--trust-layout)': len(edits)})
            info['fixed'], info['skip'] = 0, 'no place for the line that proves the offsets'
            return None, info
    return out.encode('latin-1'), info


# --- unused declarations

DIRECTIVE = re.compile(r'(?m)^[ \t]*#')


POINTER_MEMBER = re.compile(r'[^()]*\(\s*(?:__\w+\s*)?(?:\w+\s*::\s*)?\*+\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*\)\s*\(')
NAMED = 'named members or slots: only listed, --with-named deletes it too'


def named(src, name):
    """The names an unused type would take with it: its members, virtual slots and enumerators that are not filler names
    (cxx.filler_member) and not the type's own name (a constructor, the destructor). Nested types count with their own name."""
    _, body, a, _ = src.types[name]
    if re.search(r'\benum\b', src.mask[a:src.mask.index('{', a)]):
        names = re.findall(r'(?:^|,)\s*([A-Za-z_]\w*)', cxx.clean(body)[1])
    else:
        names = []
        for found, toks in cxx.members(body):                  # `int (__thiscall *GetGroup)(void *self)`: the name is in the brackets
            ptr = POINTER_MEMBER.match(' '.join(toks))
            names += [ptr.group(1)] if ptr else found
    own = cxx.bare(name)
    return list(dict.fromkeys(x for x in names if cxx.bare(x) != own and not cxx.filler_member(x)))


def tidy_unused(raw, path='', root=None, with_named=False, **_):
    """(new bytes or None, info). What the detector names is cut, and again what is unused after that, until it names nothing.
    An unused type with named members or slots stays and is listed in info['named'] as (type, names), unless with_named."""
    text, norm, bad = opened(raw)
    info = note(bad)
    info['named'] = []
    if bad:
        return None, info
    first, cur, stay, kept = None, text, {}, {}
    for _ in range(ROUNDS):
        norm = cur.replace('\r\n', '\n')
        src = cxx.Source(norm)
        if src.unread or len(src.code) != len(norm):
            info['skip'] = info['skip'] or 'not scanned: ' + (src.unread or 'line ends')
            break
        dead = detectors.unused_declarations(src)
        first = len(dead) if first is None else first
        nopp = cxx.NO_CODE.sub(lambda m: ' ' * len(m.group(0)), src.mask)
        spliced = any(b.count('{') > b.count('}') for b in src.macros.values())      # the scanner moved text: offsets of items differ
        protos = {}
        for kind, a, b, e in () if spliced else cxx.items(nopp):
            if kind == 'decl':
                protos.setdefault(cxx.decl_name(nopp[a:e - 1]), (a, e))
        edits, stay, kept = [], {}, {}
        for name in dead:
            a, e = src.types[name][2:] if name in src.types else protos.get(name, (None, None))
            names = named(src, name) if name in src.types and not with_named else []
            if names:
                stay[name], kept[name] = NAMED, names
            elif a is None or name not in src.types and src.code[a:e] != src.decls.get(name):
                stay[name] = 'the scanner does not say where the declaration stands'
            elif DIRECTIVE.search(norm, a, e):
                stay[name] = 'a preprocessor line inside the declaration'
            elif A.conditional_depth(norm[:a]):
                stay[name] = 'inside an #if block: the check compiles one branch only'
            elif norm[norm.rfind('\n', 0, a) + 1:a].lstrip().startswith('#') or norm[:a].endswith('\\\n'):
                stay[name] = 'starts in a preprocessor line'
            else:
                e = A.end_of_line(src.code, e, norm)
                start = norm.rfind('\n', 0, a) + 1
                lead = norm[start:a].strip()                   # a comment in front of it on its line is its own
                if not src.code[start:a].strip() and (not lead or lead.startswith('/*') and lead.endswith('*/')) and norm[e - 1:e] == '\n':
                    a = start                                  # alone on its lines: they go whole
                    if A.BLANK_END.search(norm[max(0, a - 200):a]) or not a:
                        e += len(A.BLANK_START.match(norm, e).group(0))
                elif norm[e - 1:e] == '\n':                    # something else stands before it: the line keeps its end
                    e -= 1
                    a -= len(norm[start:a]) - len(norm[start:a].rstrip(' \t'))
                edits.append((a, e, ''))
        new = splice(cur, edits) if edits else None
        if new is None:
            break
        cur = new
    else:
        stay = dict.fromkeys(detectors.unused_declarations(cxx.Source(cur.replace('\r\n', '\n'))), 'more unused after %d rounds' % ROUNDS)
    for why in stay.values():
        info['left'][why] += 1
    info['named'] = [(n, kept[n]) for n in stay if stay[n] == NAMED and n in kept]
    if cur == text:
        info['skip'] = info['skip'] or ('nothing it may delete' if first else 'nothing unused')
        return None, info
    info['fixed'] = first - count(DEAD, cur)
    return cur.encode('latin-1'), info


PASS = {MARK: tidy_markers, PAD: tidy_pads, DEAD: tidy_unused}
FIRST = {MARK: re.compile(rb'//@@|// submitted:|// merge-|generated vtable types'), PAD: re.compile(rb'pad_0xad'), DEAD: None}


# --- the three commands

def sources(folder='', root=None):
    root = root or ROOT
    base = A.SRC + '/' + folder
    return sorted(p for p in index.walk(root) if p.startswith(base) and p.lower().endswith(A.SOURCES))


def plan(rule, folder='', root=None, **opts):
    """[(path, old bytes, new bytes or None, info)] for every source the detector has something to say about."""
    out = []
    for p in sources(folder, root):
        try:
            raw = A.read(p, root)
        except OSError:
            continue
        if FIRST[rule] and not FIRST[rule].search(raw) or index.THIRD.search(raw.decode('latin-1')):
            continue
        new, info = PASS[rule](raw, path=p, root=root, **opts)
        if new is not None or info['left'] or info['skip'] not in ('no marker', 'no such name', 'nothing unused'):
            out.append((p, raw, new, info))
    return out


def log_path(rule, root=None):
    return os.path.join(root or ROOT, STORE, rule + '.tsv')


def load_log(rule, root=None):
    """{path: last row} of the log; a row is (time, path, key, verdict, places resolved, detail)."""
    rows = {}
    try:
        with open(log_path(rule, root), encoding='utf-8') as f:
            for line in f:
                r = line.rstrip('\n').split('\t')
                if len(r) >= 6:
                    rows[r[1]] = r
    except OSError:
        pass
    return rows


def write_log(rule, rows, root=None):
    p = log_path(rule, root)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'a', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write('\t'.join(re.sub(r'[\t\r\n]+', ' ', str(x)) for x in r) + '\n')


def run(rule, folder='', batch=40, jobs=2, limit=0, retry=False, check=None, root=None, say=lambda s: None, stop_on=(),
        spread=False, text_only=False, **opts):
    """Prove every rewrite of the plan and write the proven ones. Returns a Counter of verdicts.

    A rewrite whose proof is the text is written at once. The others go to the object check in batches, the way
    struct_adopt.run does it: nothing is written before a verdict is in, only EQUAL is written and only over the bytes the
    rewrite was made from, sources without a result of their own are compiled again without the others, then in halves.
    A rewrite with a text to prove (pads) is checked with that text first and with its own text after it."""
    root = root or ROOT
    check = check or A.real_check
    seen = load_log(rule, root)
    count_, work = collections.Counter(), []
    for p, raw, new, info in plan(rule, folder, root, **opts):
        if new is None:
            count_['SKIPPED'] += 1
            continue
        k = A.key_of(raw + b'\0' + new, rule, None)
        if info['proof'] != 'text' and not retry and p in seen and seen[p][2] == k and seen[p][3] != 'EQUAL' \
                and not A.unsettled(seen[p][3], seen[p][5]):
            count_['TRIED BEFORE'] += 1
            continue
        work.append({'path': p, 'raw': raw, 'new': new, 'info': info, 'key': k, 'prove': info['prove']})
    if spread:
        work.sort(key=lambda w: hashlib.sha1(w['path'].encode()).hexdigest())
    if limit:
        work = work[:limit]

    def keep(w):
        """Write one proven source; (verdict, detail) when that cannot be done."""
        try:
            if A.read(w['path'], root) != w['raw']:
                return 'CHANGED MEANWHILE', 'the file is no longer what the rewrite was made from: left as it is'
            A.put(w['path'], w['new'], root)
        except OSError as e:
            return 'NOT COMPARED', 'proven, but the file could not be written: %s' % e
        return None

    def row(w, verdict, detail):
        count_[verdict] += 1
        return (time.strftime('%Y-%m-%d %H:%M:%S'), w['path'], w['key'], verdict, w['info']['fixed'], detail)
    rows, compiled = [], []
    for w in work:
        if w['info']['proof'] != 'text':
            if text_only:
                count_['NEEDS THE OBJECT CHECK'] += 1
            else:
                compiled.append(w)
            continue
        rows.append(row(w, *(keep(w) or ('SAME CODE', 'only comment lines went: no compile needed'))))
    write_log(rule, rows, root)
    for i in range(0, len(compiled), batch):
        queue = [compiled[i:i + batch]]
        say('batch %d: %d sources' % (i // batch + 1, len(queue[0])))
        while queue:
            part = queue.pop(0)
            try:
                got = check({w['path']: w['prove'] or w['new'] for w in part}, jobs, say)
            except stop_on as e:
                if not A.splittable(e):
                    raise
                got = {w['path']: ('NOT COMPARED', str(e)) for w in part}
            got = {w['path']: got.get(w['path'], ('NOT COMPARED', 'the check returned nothing for it')) for w in part}
            if len(part) > 1 and all(g[0] == 'ERROR' and g[1].startswith(A.OLD_SIDE) for g in got.values()):
                raise A.Environment('not one of %d unchanged sources compiles (%s): the build does not work' % (
                    len(part), got[part[0]['path']][1][:120]))
            again = [w for w in part if A.unsettled(*got[w['path']][:2])] if len(part) > 1 else []
            rows, proven = [], []
            for w in part:
                if any(w is x for x in again):
                    continue
                g = got[w['path']]
                verdict, detail = g[:2]
                if verdict == 'ERROR' and detail == 'no object':
                    detail = 'no object when compiled alone, and the compiler gave no error line'
                if verdict == 'EQUAL' and (len(g) > 2 and g[2] or len(g) > 3 and g[3]):
                    verdict, detail = 'EQUAL, NEW NAMES', 'names are new for their address: not written (%s)' % ' '.join(sorted(g[2]))[:200]
                if w['prove']:
                    if verdict == 'EQUAL':
                        w['prove'] = None                      # the offsets hold: now the text that will be written
                        proven.append(w)
                        continue
                    if verdict == 'ERROR' and not A.unsettled(verdict, detail):
                        verdict = 'OFFSET NOT PROVEN'
                    detail = 'with the lines that prove the offsets: ' + detail
                elif verdict == 'EQUAL':
                    verdict, detail = keep(w) or (verdict, detail)
                rows.append(row(w, verdict, detail))
            write_log(rule, rows, root)
            if proven:
                queue.insert(0, proven)
            if again and len(again) < len(part):
                say('  %d sources without a result of their own: again without the other %d' % (len(again), len(part) - len(again)))
                queue.insert(0, again)
            elif again:
                say('  %d sources without a result: in halves' % len(again))
                queue[:0] = [again[:len(again) // 2], again[len(again) // 2:]]
    return count_


def summary(rows):
    """The figures of a plan: places found, places a run would resolve by kind of proof, what stays and why."""
    ready = [r for r in rows if r[2] is not None]
    left = collections.Counter()
    for r in rows:
        left.update(r[3]['left'])
    refused = collections.Counter(r[3]['skip'] for r in rows if r[2] is None and r[3]['skip'] and not r[3]['left'])
    return {'files': len(rows), 'ready': len(ready),
            'text': sum(r[3]['fixed'] for r in ready if r[3]['proof'] == 'text'), 'text_files': sum(r[3]['proof'] == 'text' for r in ready),
            'object': sum(r[3]['fixed'] for r in ready if r[3]['proof'] != 'text'), 'object_files': sum(r[3]['proof'] != 'text' for r in ready),
            'left': dict(left), 'refused': dict(refused)}


def main(argv):
    p = argparse.ArgumentParser(prog='tidy', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('command', choices=('plan', 'run', 'show'))
    p.add_argument('rule', choices=sorted(PASS) + sorted(SHORT))
    p.add_argument('--folder', default='')
    for o, d in (('--batch', 40), ('--jobs', 2), ('--limit', 0)):
        p.add_argument(o, type=int, default=d)
    for o in ('--retry', '--json', '--spread', '--text-only', '--all-markers', '--trust-layout', '--with-named'):
        p.add_argument(o, action='store_true')
    a = p.parse_args(argv)
    rule = SHORT.get(a.rule, a.rule)
    opts = {'all_markers': a.all_markers, 'trust_layout': a.trust_layout, 'with_named': a.with_named}
    d, out = {'command': a.command, 'rule': rule}, []
    if a.command == 'plan':
        rows = plan(rule, a.folder, **opts)
        s = summary(rows)
        d.update(s, files_ready=[r[0] for r in rows if r[2] is not None])
        out.append('%s: %d sources with something to say' % (rule, s['files']))
        out.append('  %d places in %d sources would go when the proof holds' % (s['text'] + s['object'], s['ready']))
        if rule == MARK:
            out.append('    %d places in %d sources by the text alone, no compile' % (s['text'], s['text_files']))
        out.append('    %d places in %d sources through the object check%s' % (
            s['object'], s['object_files'], ', twice: first with the lines that prove the offsets' if rule == PAD and not a.trust_layout else ''))
        out += ['  stays, %d: %s' % (n, w) for w, n in sorted(s['left'].items(), key=lambda x: -x[1])]
        out += ['  source not taken, %d: %s' % (n, w) for w, n in sorted(s['refused'].items(), key=lambda x: -x[1])]
        kept = [(r[0], r[3]['named']) for r in rows if r[3].get('named')]
        if kept:
            d['named'] = {p: dict(types) for p, types in kept}
            out.append('  unused types that stay for their names, %d in %d sources:' % (sum(len(t) for _, t in kept), len(kept)))
            out += ['    %s: %s' % (p[len(A.SRC) + 1:], '; '.join('%s (%s%s)' % (t, ', '.join(names[:4]), ', +%d' % (len(names) - 4) if len(names) > 4 else '')
                                                            for t, names in types)) for p, types in kept]
    elif a.command == 'run':
        t0 = time.time()
        from structwork import trees
        try:
            n = run(rule, a.folder, a.batch, a.jobs, a.limit, a.retry, say=lambda s: print(s, file=sys.stderr, flush=True),
                    stop_on=(trees.Fail,), spread=a.spread, text_only=a.text_only, **opts)
        except (trees.Fail, A.Environment) as e:
            print('error: %s' % e)
            if str(e).startswith('headers changed'):
                print('The check compares with HEAD: commit changed headers first, then run again.')
            return 1
        except KeyboardInterrupt:
            print('stopped: the working tree holds the sources proven so far and nothing else of this run')
            return 130
        d.update(verdicts=dict(n), seconds=round(time.time() - t0, 1))
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'nothing to do')
        out.append('written: SAME CODE and EQUAL, as working-tree changes. No other file was touched; reasons in %s' % os.path.relpath(log_path(rule), ROOT))
        if n.get('NEEDS THE OBJECT CHECK'):
            out.append('%d sources read line numbers after a cut line: run again without --text-only' % n['NEEDS THE OBJECT CHECK'])
        if n.get('OFFSET NOT PROVEN'):
            out.append('%d sources did not compile with the lines that prove the offsets (a private member, or an offset that is not so): see the log' % n['OFFSET NOT PROVEN'])
    else:
        rows = load_log(rule)
        n = collections.Counter(r[3] for r in rows.values())
        done = ('EQUAL', 'SAME CODE')
        d.update(verdicts=dict(n), resolved=sum(int(r[4] or 0) for r in rows.values() if r[3] in done),
                 rows=[r[1:] for r in rows.values() if r[3] not in done])
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'no run yet')
        out += ['  %-12s %s  %s' % (r[3], r[1][len(A.SRC) + 1:], r[5][:140]) for r in sorted(rows.values(), key=lambda r: (r[3], r[1])) if r[3] not in done]
    print(json.dumps(d) if a.json else '\n'.join(out))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
