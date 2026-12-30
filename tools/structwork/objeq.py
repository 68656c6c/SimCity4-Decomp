"""Do two objects of one source, compiled before and after an edit, give the linker the same thing?

Compared: every function placed by address, every section that is always linked (static data, initialisers), every COMDAT
the placement map uses, and everything these reach: code bytes, relocations, call targets, constants, vtables, EH tables.
A name may change only if it stays the name of the same address or of an equal section. Three answers:

    EQUAL      all of it was compared and agrees
    DIFFERENT  something was seen that differs
    UNDECIDED  nothing differs, but something could not be compared (it says what)

An error on the safe side is a wrong DIFFERENT or UNDECIDED. The full build stays the authority."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import coff  # noqa: E402
import layout  # noqa: E402

TEXT = re.compile(r'\.text\$([0-9A-Fa-f]{8})\Z')
SUFFIX = re.compile(r'(?:_[0-9A-Fa-f]{8})+(?=@|$)')

# names our generators make out of an address
GIVEN = re.compile(r'(?:^|[?_@])(?:FUN|DAT|sub|SUB|LAB|PTR(?:_\w*?)??|dword|byte|flt|dbl|off|loc)_0*([0-9A-Fa-f]{6})(?![0-9A-Fa-f])')


def bare(name):
    """a linker name without the address suffixes of our generated type names"""
    return SUFFIX.sub('', name)


def suffixed_spans(name):
    """(the name without address suffixes, the spans in it of the identifiers that carried one)"""
    out, spans, at = [], [], 0
    for m in SUFFIX.finditer(name):
        out.append(name[at:m.start()])
        end = sum(map(len, out))
        start = end
        text = ''.join(out)
        while start and (text[start - 1].isalnum() or text[start - 1] == '_'):
            start -= 1
        spans.append((start, end))
        at = m.end()
    out.append(name[at:])
    return ''.join(out), spans


def alike(x, y):
    """Are x and y one linker name apart from the address suffixes of our type names, and apart from the letter that
    says struct, class or union (U, V, T) in front of a type that carries such a suffix on either side? A private copy
    `struct cStr_00401000` and the shared `class cStr` give `UcStr_00401000@@` and `VcStr@@` for one and the same thing.
    The letter stands inside the run of characters before the suffix (`$$CBIUcStr`), with at least one character of the
    type's name after it."""
    (p, sp), (q, sq) = suffixed_spans(x), suffixed_spans(y)
    if p == q:
        return True
    if len(p) != len(q) or not (sp or sq):
        return False
    for i in range(len(p)):
        if p[i] != q[i] and not (p[i] in 'TUV' and q[i] in 'TUV' and any(a <= i < e - 1 for a, e in sp + sq)):
            return False
    return True


INPUTS = ['symbols.txt', 'place/libs/externs.txt', 'place/libs/defined.txt', 'decompiled.txt', 'place/gamecopies.txt', 'place/drops.txt', 'place/hhdrops.txt']


class Names:
    """The address of every name the build knows, from the files registration writes."""

    def __init__(self, recon=layout.RECON):
        self.recon, self.at = recon, {}
        lines = self._lines
        for f in ('symbols.txt', 'place/libs/externs.txt'):
            for w in lines(f):
                if len(w) > 2 and re.match(r'[0-9A-F]{8}\Z', w[0]) and int(w[0], 16):
                    self.at.setdefault(w[2], int(w[0], 16))
        for w in lines('place/libs/defined.txt'):
            if len(w) == 2 and re.match(r'[0-9A-F]{8}\Z', w[0]):
                self.at.setdefault(w[1], int(w[0], 16))
        self.rows = collections.defaultdict(list)            # source -> [(address, name)] of its functions
        for w in lines('decompiled.txt'):
            if len(w) > 5 and w[3] == '#' and w[2] == 'text' and re.match(r'[0-9A-F]{8}\Z', w[0]):
                self.at.setdefault(w[4], int(w[0], 16))
                self.rows[w[-1]].append((int(w[0], 16), w[4]))
            elif len(w) > 4 and w[3] == '#' and w[2] == 'text':
                self.rows[w[-1]].append((int(w[0], 16), w[4]))
        self.game = {w[0]: int(w[1], 16) for w in lines('place/gamecopies.txt') if len(w) > 1 and w[0][0] != '#'}
        self.drops = {w[0] for f in ('place/drops.txt', 'place/hhdrops.txt') for w in lines(f) if w}

    def _lines(self, rel):
        try:
            with open(os.path.join(self.recon, *rel.split('/')), encoding='latin-1') as f:
                return [l.split() for l in f]
        except OSError:
            return []

    def map(self, stem):
        """the placement map of a source: ({section label: address}, {names dropped}, {name: alias})"""
        placed, dropped, alias = {}, set(), {}
        for w in self._lines('place/src/%s.map' % stem):
            if w[0] == 'S' and len(w) > 2:
                placed[w[1]] = int(w[2].rsplit('$', 1)[1], 16)
            elif w[0] == 'R':
                dropped.add(w[1])
            elif w[0] == 'N':
                alias[w[1]] = w[2]
        return placed, dropped, alias

    def map_rows(self, stem):
        """the rows of the placement map of a source that name something the object has to have: [(letter, name)]"""
        return [(w[0], w[1]) for w in self._lines('place/src/%s.map' % stem) if len(w) > 1 and w[0] in ('S', 'R', 'K', 'L', 'U')]


def by_position(o, label):
    """the section a map row of the form `<section name>~<k>` selects, as objplace counts: the k-th section of that name,
    COMDATs included. None when the label is not of that form or the object has no such section."""
    name, _, k = label.rpartition('~')
    if not name or not k.isdigit():
        return None
    same = [s for s in o.sections if s.name == name]
    return same[int(k) - 1] if 0 < int(k) <= len(same) else None


def defines(o, name):
    """does the object have what a map row calls `name`, as objplace looks it up: a symbol defined in a section (or a
    COMMON one), or a section by position?"""
    if '~' in name[1:]:
        return by_position(o, name) is not None
    return any(q.name == name and (q.secnum > 0 or q.secnum == 0 and q.value) for q in o.symbols.values())


def as_original(section, symbols, va, resolve, read):
    """Does a section of an object, put at address va, come out as the bytes the original program has there? resolve(symbol)
    gives the address the build has for a symbol or None, read(va, n) the original's bytes. True only when every relocation
    could be worked out and every byte agrees; False says nothing was proven, not that it differs in meaning."""
    if not va or not section.size or section.data is None or len(section.data) != section.size:
        return False
    data = bytearray(section.data)
    for off, index, kind in section.relocs:
        target = resolve(symbols[index])
        if target is None or kind not in (coff.REL_DIR32, coff.REL_REL32) or off + 4 > len(data):
            return False
        value = target + int.from_bytes(data[off:off + 4], 'little')
        if kind == coff.REL_REL32:
            value -= va + off + 4
        data[off:off + 4] = (value & 0xFFFFFFFF).to_bytes(4, 'little')
    return bytes(read(va, len(data))) == bytes(data)


_EXE = {}


def original_reader(path=None):
    """read(va, n) on work/reference.exe, or None when the program is not there"""
    path = path or os.path.join(layout.WORK, 'reference.exe')
    if path not in _EXE:
        try:
            from nameproof import sources
            _EXE[path] = sources.Exe(path).read
        except (ImportError, OSError):
            _EXE[path] = None
    return _EXE[path]


class Side:
    def __init__(self, path, names, stem, game):
        self.o, self.n, self.game = coff.Obj(path), names, game
        self.placed, self.dropped, self.alias = names.map(stem)
        self.rows = names.map_rows(stem)
        self.positional = {}                                 # section number -> address, for the rows that count sections
        for label, va in self.placed.items():
            s = by_position(self.o, label)
            if s is not None:
                self.positional[s.index] = va

    def section(self, sym):
        return self.o.sections[sym.secnum - 1] if sym.secnum > 0 else None

    def by_name(self, name):
        name = self.alias.get(name, name)
        if self.game and name in self.n.game:
            return self.n.game[name]
        return self.n.at.get(name)

    def address(self, sym):
        """the address the build gives a symbol, or None"""
        s = self.section(sym)
        if s is None:
            return self.by_name(sym.name)
        m = TEXT.match(s.name)
        if m and s.comdat_sel != 2:
            return int(m.group(1), 16) + sym.value
        if s.label() in self.placed:
            return self.placed[s.label()] + sym.value
        if s.index in self.positional:
            return self.positional[s.index] + sym.value
        if sym.name in self.dropped or sym.name in self.n.drops:
            return self.by_name(sym.name)
        return None


class Compare:
    def __init__(self, a, b, names, stem, game):
        self.a, self.b = Side(a, names, stem, game), Side(b, names, stem, game)
        self.diff, self.unsure, self.extra, self.ren = [], [], [], collections.defaultdict(set)
        self.note = []                                       # differences that change nothing
        self.bind, self.kind = {}, {}                        # new name -> address; name -> F (called) or D
        self.ab, self.ba, self.todo = {}, {}, []
        self.functions, self.told, self.unplaced = 0, set(), False
        self.names, self.stem = names, stem
        self.now = {s.name for s in self.b.o.symbols.values()}
        self.run()

    @property
    def verdict(self):
        return 'DIFFERENT' if self.diff else 'UNDECIDED' if self.unsure else 'EQUAL'

    def pair(self, s, t, where):
        """s and t have to be the same section"""
        if s.index in self.ab or t.index in self.ba:
            if self.ab.get(s.index) != t.index:
                self.diff.append('%s: %s and %s are used as one and as two' % (where, s.label()[:60], t.label()[:60]))
            return
        self.ab[s.index], self.ba[t.index] = t.index, s.index
        self.todo.append((s, t, where))

    def compare(self, s, t, where):
        w = '%s (%s)' % (where, s.label()[:70]) if s.label() not in where else where
        if (s.kind, s.is_comdat, s.comdat_sel) != (t.kind, t.is_comdat, t.comdat_sel) or \
                not (s.comdat_sel == 2 or s.name == t.name):
            self.diff.append('%s: another kind of section, %s and %s' % (w, s.name, t.name))
            return
        if s.size != t.size:
            self.diff.append('%s: size %X, was %X' % (w, t.size, s.size))
            return
        if s.data != t.data:
            k = next((i for i, (x, y) in enumerate(zip(s.data, t.data)) if x != y), 0)
            self.diff.append('%s: other bytes from +%X' % (w, k))
            return
        if [(r[0], r[2]) for r in s.relocs] != [(r[0], r[2]) for r in t.relocs]:
            self.diff.append('%s: other relocations' % w)
            return
        x, y = [[(q.value, q.external, q.name) for q in z.symbols if q.external or z.is_code and q.type == 0x20] for z in (s, t)]
        if [q[:2] for q in x] != [q[:2] for q in y]:
            self.unsure.append('%s: defines %s, before %s' % (w, [q[2][:50] for q in y], [q[2][:50] for q in x]))
        else:
            for p, q in zip(x, y):
                if p[2] != q[2]:
                    self.rename(p[2], q[2])
                    va = self.a.address(next(z for z in s.symbols if z.name == p[2] and z.value == p[0]))
                    if p[1] and va:
                        self.name(q[2], va, w)
        # static data and handlers: their names hold the name of the function, and rows and maps know them by it
        x, y = [sorted((q for q in z.symbols if q.cls == 3 and not (z.is_code and q.type == 0x20)), key=lambda q: q.value) for z in (s, t)]
        if [q.value for q in x] != [q.value for q in y]:
            self.unsure.append('%s: static %s, before %s' % (w, [q.name[:50] for q in y], [q.name[:50] for q in x]))
        else:
            for p, q in zip(x, y):
                self.rename(p.name, q.name)
        for r, q in zip(s.relocs, t.relocs):
            y = self.b.o.symbols[q[1]]
            if y.external:
                self.kind[y.name] = 'F' if r[2] == coff.REL_REL32 else self.kind.get(y.name, 'D')
            self.target(self.a.o.symbols[r[1]], self.b.o.symbols[q[1]], '%s+%X' % (where.split('+')[0], r[0]))

    def rename(self, old, new):
        if old != new:
            self.ren[old].add(new)

    def name(self, new, va, where):
        """a name this file did not use before stands for address va: does everything else agree?"""
        at = self.names.at.get(new)
        m = GIVEN.search(new)
        if at and at != va or m and int(m.group(1), 16) != va:
            self.diff.append('%s: %s now names %08X, but it is %08X' % (where, new[:60], va, at or int(m.group(1), 16)))
        elif self.bind.setdefault(new, va) != va:
            self.diff.append('%s: %s stands for %08X and %08X' % (where, new[:60], self.bind[new], va))

    def same_callee(self, x, y):
        """in code that is not linked: does symbol y of the new object stand for what x stood for?"""
        if x.name == y.name or alike(x.name, y.name) and x.name not in self.now or y.name in self.ren.get(x.name, ()):
            return True
        p, q = self.a.address(x), self.b.address(y) or self.bind.get(y.name)
        return bool(p) and p == q

    def slots(self, s, t):
        """what stands where in two vtables"""
        x, y = [{r[0] // 4: o.o.symbols[r[1]] for r in z.relocs} for z, o in ((s, self.a), (t, self.b))]
        far = sorted(i for i in set(x) | set(y) if i not in x or i not in y or not self.same_callee(x[i], y[i]))
        out = ['slot %d %s, before %s' % (i, y[i].name[:80] if i in y else 'nothing', x[i].name[:80] if i in x else 'nothing') for i in far[:12]]
        size = ['%d slots, before %d' % (len(y), len(x))] * (len(x) != len(y))
        return '; '.join(size + out) + (' ... %d slots in all' % len(far) if len(far) > 12 else '')

    def target(self, x, y, where):
        s, t = self.a.section(x), self.b.section(y)
        if x.weak_default is not None or y.weak_default is not None:
            if x.weak_default is None or y.weak_default is None:
                self.unsure.append('%s: weak reference %s, before %s' % (where, y.name[:60], x.name[:60]))
                return
            self.rename(x.name, y.name)
            self.target(self.a.o.symbols[x.weak_default], self.b.o.symbols[y.weak_default], where)
            return
        if s and t:
            if s.is_meta or t.is_meta:
                self.unsure.append('%s: refers to %s' % (where, t.name))
                return
            # a copy the build throws away: only the address behind the name counts
            if x.name in self.a.dropped | self.names.drops and y.name in self.b.dropped | self.names.drops:
                p, q = self.a.by_name(x.name), self.b.by_name(y.name)
                if p and p == q and x.value == y.value == 0:
                    self.rename(x.name, y.name)
                    return
            if x.value != y.value:
                self.diff.append('%s: %s+%X, before %s+%X' % (where, t.label()[:50], y.value, s.label()[:50], x.value))
                return
            self.pair(s, t, where)
            return
        if x.name == y.name and not s and not t:
            return
        p, q = self.a.address(x), self.b.address(y)
        if p and q:
            if p != q:
                self.diff.append('%s: %s at %08X, before %s at %08X' % (where, y.name[:60], q, x.name[:60], p))
            else:
                self.rename(x.name, y.name)
        elif p and not t:                                    # a name nobody has bound yet
            self.name(y.name, p - x.value, where)
            self.rename(x.name, y.name)
        else:
            self.unsure.append('%s: %s%s, before %s%s, no address known' % (
                where, y.name[:60], ' (defined here)' if t else '', x.name[:60], ' (defined there)' if s else ''))

    def whole(self, side):
        """everything of an object except debug information, in no order and without the numbers of the compiler's labels"""
        o = side.o

        def to(q):
            s = side.section(q)
            return (s.label(), q.value) if s else (q.name, q.value)
        names = lambda s: sorted((q.name, q.value, q.cls) for q in s.symbols)
        return (sorted((s.name, s.label(), s.chars, s.size, s.data, s.comdat_sel or 0, names(s), [(r[0], r[2]) + to(o.symbols[r[1]]) for r in s.relocs])
                       for s in o.sections if not s.is_meta), sorted((q.name, q.value, q.cls) for q in o.symbols.values() if q.secnum <= 0 and q.name[:1] != '@' and q.cls != 103))

    def drain(self):
        while True:
            while self.todo:
                self.compare(*self.todo.pop())
            # what is linked because the section it belongs to is (initialisers, EH tables)
            A, B = [collections.defaultdict(list) for _ in 'ab']
            for o, d, m in ((self.a.o, A, None), (self.b.o, B, self.ba)):
                for s in o.sections:
                    if s.comdat_sel == 5 and s.assoc and not s.is_meta and not s.name.startswith('.debug'):
                        if s.assoc in (self.ab if m is None else self.ba):
                            d[s.assoc if m is None else m[s.assoc], s.name].append(s)
            for k in set(A) | set(B):
                x, y = A.get(k, []), B.get(k, [])
                if len(x) != len(y):
                    if k not in self.told:
                        self.told.add(k)
                        self.diff.append('%s: %d %s sections, before %d' % (self.a.o.sections[k[0] - 1].label()[:60], len(y), k[1], len(x)))
                    continue
                for s, t in zip(x, y):
                    if s.index not in self.ab and t.index not in self.ba:
                        self.pair(s, t, k[1])
            if not self.todo:
                return

    def fits_map(self):
        """The placement map was made for the old object. Does it still say the same of the new one? A row that counts
        sections (`.rdata~2`) has to select the section that was compared with the one it selected before, and what a row
        names has to be there: objplace stops the build at a row that names nothing."""
        a, b = self.a.o, self.b.o
        for label in sorted(self.a.placed):
            s, t = by_position(a, label), by_position(b, label)
            if s is None:
                continue
            if t is None:
                self.diff.append('the map row S %s selects no section now' % label)
            elif s.index in self.ab or t.index in self.ba:
                if self.ab.get(s.index) != t.index:
                    was = self.ab.get(s.index)
                    self.diff.append('the map row S %s selects another section now: %s (size %X), before %s (size %X)%s' % (
                        label, t.label()[:60], t.size, s.label()[:60], s.size,
                        ', which is now section %d' % was if was else ''))
            elif (s.is_comdat, s.label() if s.label() != s.name else '') != (t.is_comdat, t.label() if t.label() != t.name else ''):
                self.diff.append('the map row S %s selects another section now: %s (size %X), before %s (size %X)' % (
                    label, t.label()[:60], t.size, s.label()[:60], s.size))
            else:
                self.pair(s, t, label)
                self.drain()
        for letter, name in self.a.rows:
            if defines(a, name) and not defines(b, name) and not any(defines(b, n) for n in self.ren.get(name, ())):
                if letter == 'S' and '~' in name[1:] and name.rpartition('~')[2] not in ('', '1'):
                    continue                                 # told above; objplace passes over such a row
                self.diff.append('the map row %s %s names nothing in the new object; objplace stops the build there' % (letter, name[:90]))

    def run(self):
        a, b = self.a.o, self.b.o

        def fixed(o):
            d = collections.defaultdict(list)
            for s in o.sections:
                if not s.is_meta and s.size and not s.is_comdat:
                    d[s.name].append(s)
            return d
        A, B = fixed(a), fixed(b)
        for n in A:
            m = TEXT.match(n)
            self.functions += bool(m)
            if len(A[n]) != len(B.get(n, ())):
                self.diff.append('%s %s' % ('LOST function' if m else 'LOST section', n) if n not in B else
                                 '%s: %d sections, before %d' % (n, len(B[n]), len(A[n])))
                continue
            for s, t in zip(A[n], B[n]):
                self.pair(s, t, m.group(1) if m else n)
        for n in B:
            if n not in A:
                self.diff.append('EXTRA %s' % n)
        self.drain()
        # COMDATs the map places that nothing above reached, then those that are not select-any
        path = next((p for p in self.names.rows if os.path.splitext(p.rsplit('/', 1)[-1])[0] == self.stem), None)
        own = {n for _, n in self.names.rows.get(path, ())}
        labels = collections.defaultdict(list)
        for t in b.sections:
            if t.is_comdat and not t.is_meta:
                labels[t.label()].append(t)
        for s in a.sections:
            if s.is_comdat and not s.is_meta and s.index not in self.ab and s.size and \
                    (s.label() in self.a.placed or s.comdat_sel not in (2, 5) or TEXT.match(s.name) and s.label() in own):
                free = [t for t in labels.get(s.label(), ()) if t.index not in self.ba]
                if not free:
                    free = [t for n in labels if alike(n, s.label()) for t in labels[n] if t.index not in self.ba]
                if len(free) != 1 and s.label() != s.name:
                    self.diff.append('LOST placed %s' % s.label()[:90])
                elif free:
                    self.functions += s.is_code                # (a file of templates or inline functions has only such)
                    self.pair(s, free[0], s.label()[:60])
                    self.drain()
        self.fits_map()
        have, names = {int(TEXT.match(n).group(1), 16) for n in A if TEXT.match(n)}, set()
        for s in a.sections:
            if s.index in self.ab and s.is_code:
                have.add(self.a.placed.get(s.label()))
                names |= {q.name for q in s.symbols}
        for va, n in self.names.rows.get(path, ()):
            if va not in have and n not in names:
                self.unsure.append('%08X %s is in decompiled.txt but was not found in the old object' % (va, n[:60]))
        # nothing that is always linked, no function in decompiled.txt, nothing in the map: other sources supply what it has
        self.unplaced = not (self.functions or self.ab or self.names.rows.get(path) or self.a.placed)
        if not self.functions and not self.names.rows.get(path):
            if self.whole(self.a) == self.whole(self.b):
                self.note.append('no function of it is linked; the whole object is the same')
            else:
                self.unsure.append('no function to compare')
        x, y = [sorted(w for s in o.sections if s.name == '.drectve' for w in s.data.decode('latin-1').split()) for o in (a, b)]
        lib = set(x) ^ set(y)
        x, y = [[w for w in z if not re.match(r'(?i)[-/]defaultlib:', w)] for z in (x, y)]
        if x == y and lib:                                   # build.bat links with /NODEFAULTLIB
            self.note.append('other /DEFAULTLIB directives, which the link ignores: %s' % ' '.join(sorted(lib))[:120])
        if x != y:
            self.diff.append('other linker directives: %s' % ' '.join(sorted(set(x) ^ set(y)))[:120])
        # what is left is not linked, or the build drops it for the original's copy: a change there shows in no byte
        def text(s):
            return s.size, s.data, [(r[0], r[2]) for r in s.relocs]
        rest = lambda o, done: [s for s in o.sections if s.is_comdat and not s.is_meta and s.size and s.comdat_sel == 2 and s.index not in done]
        left, some = rest(a, self.ab), rest(b, self.ba)
        now, was = {t.label() for t in some}, {s.label(): s for s in left}
        free = collections.defaultdict(list)                 # by the name without address: instances of one template can share it
        for s in left:
            if s.label() not in now:
                free[bare(s.label())].append(s)
        same = lambda s, t: text(s) == text(t) and all(self.same_callee(a.symbols[r[1]], b.symbols[q[1]]) for r, q in zip(s.relocs, t.relocs))
        for t in some:
            s, l = was.get(t.label()), free[bare(t.label())]
            if s is None and not l:                          # struct here, class there: the letter before the type differs
                l = next((free[k] for k in list(free) if free[k] and alike(free[k][0].label(), t.label())), l)
            if s is None and l:
                s = next((x for x in l if same(x, t)), l[0])
                l.remove(s)
            if s is None:
                self.extra.append(t.label())
            elif text(s) != text(t) or not all(self.same_callee(a.symbols[r[1]], b.symbols[q[1]]) for r, q in zip(s.relocs, t.relocs)):
                va, read = self.b.by_name(t.label()), original_reader()
                if va and read and as_original(t, b.symbols, va, lambda y: self.b.address(y) or self.bind.get(y.name), read):
                    # the copy is not linked, but the original has this function or table at the address of its name, and the
                    # new text gives exactly those bytes: it is now what the original has, which the old text was not shown to be
                    self.note.append('%s changed; the build does not use this copy, and it is now byte for byte the original at %08X' % (t.label()[:70], va))
                elif t.label().startswith('??_7'):
                    self.unsure.append('vtable %s has other slots than before; nothing linked uses this copy: %s' % (t.label()[4:60], self.slots(s, t)))
                else:
                    self.unsure.append('the code of %s changed; the build does not use this copy, so nothing proves it' % t.label()[:70])
        had = {s.name for s in a.symbols.values() if s.external}
        self.had = sorted(n for n in self.bind if n in had)     # names that are new for an address, but not new in this file
        self.undefined = sorted({s.name for s in b.symbols.values() if s.external and s.secnum == 0 and not s.value})
        # names the linker has to find that the old object did not ask for
        was = {s.name for s in a.symbols.values() if s.external and s.secnum == 0 and not s.value}
        self.unbound = {}                                    # name no file knows -> the address it has to have
        for n in self.undefined:
            if n not in was and not self.b.by_name(n):
                if n in self.bind:
                    self.unbound[n] = self.bind[n]
                else:
                    self.unsure.append('asks the linker for %s, which no name file knows and nothing linked uses' % n[:90])
        self.static = sorted({q.name for t in b.sections for q in t.symbols if not q.external})
        self.weak = sorted({q.name for q in b.symbols.values() if q.weak_default is not None})
        self.defined = sorted({s.name for t in b.sections for s in t.symbols if s.external})
        self.was_defined = sorted({s.name for t in a.sections for s in t.symbols if s.external})


def code_effect(a, b):
    """(functions on both sides, [those whose code differs]) of two Sides: every code section that both objects have, linked
    or not, by its COMDAT name (or its section name), compared in size, bytes and relocations with what they point at. A
    function only one side has is not counted. Names are compared, not addresses: a call that goes to another name is a
    difference here even when both names stand for one address."""
    def table(side):
        o, d = side.o, collections.defaultdict(list)

        def to(q):
            s = side.section(q)
            if s is None:
                return q.name, q.value
            return (s.label(), q.value) if s.is_comdat or s.is_code else (s.name, 0)     # where in plain data: not code
        for s in o.sections:
            if s.is_code and not s.is_meta and s.size:
                d[s.label() if s.is_comdat else s.name].append((s.size, s.data, [(r[0], r[2]) + to(o.symbols[r[1]]) for r in s.relocs]))
        return d
    x, y = table(a), table(b)
    both = sorted(set(x) & set(y))
    return len(both), [n for n in both if sorted(x[n], key=repr) != sorted(y[n], key=repr)]


_names = None


def job(args):
    """(for a pool) one source: (path, old object, new object, game code?) -> plain dict"""
    global _names
    if _names is None:
        _names = Names()
    path, a, b, game = args
    try:
        c = Compare(a, b, _names, os.path.splitext(os.path.basename(path))[0], game)
    except Exception as e:                                   # never let a reading error pass as equal
        return dict(path=path, verdict='UNDECIDED', diff=[], unsure=['cannot read the objects: %r' % e], extra=[], ren={},
                    bind={}, kind={}, static=[], weak=[], functions=0, unbound={}, undefined=[], defined=[], was_defined=[])
    try:
        both, changed = code_effect(c.a, c.b)
    except Exception:                                        # not known: never "no effect"
        both, changed = 0, None
    return dict(path=path, both=both, effect=changed, verdict=c.verdict, diff=c.diff, unsure=c.unsure, note=c.note, extra=c.extra, functions=c.functions, unplaced=c.unplaced,
                ren={k: sorted(v) for k, v in c.ren.items()}, bind=c.bind, kind=c.kind, static=c.static, weak=c.weak, undefined=c.undefined, defined=c.defined, had=c.had, unbound=c.unbound,
                was_defined=c.was_defined)
