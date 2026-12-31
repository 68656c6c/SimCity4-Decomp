"""Virtual functions of the classes a patch touches, against the program: equal bytes do not show an error in a declaration that no
compiled code uses. For each class the vtable is laid out as cl does it (a new overload stands where the first one is declared, the last
one declared first) and compared with

    comments    `slot 12`, `slot 0x30` or `+0x30`, and the address of the function
    names       work/gx/classtables: a name or an overload that stands in another slot there
    ret n       the bytes that the functions in this slot pop: declared arguments, and the hidden pointer of a result returned by value
    bases       a function with the name of a virtual one of the base but other arguments: it overrides nothing and gets a slot of its own

These are questions to a reader. Arguments of one size (int for a pointer, bool for int) and two functions that pop the same and stand in
no table are not told apart; what could not be compared is counted."""
import collections
import csv
import functools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from structnotes import cxx  # noqa: E402

TABLES = 'work/gx/classtables/'
PURE = 0x5D4A10
BUILTIN = {'double': 8, '__int64': 8, 'int64_t': 8, 'uint64_t': 8, **dict.fromkeys(
    'bool char short int long unsigned signed float wchar_t int8_t uint8_t int16_t uint16_t int32_t uint32_t size_t HWND HDC HRESULT BOOL DWORD UINT GZIID GZCLSID GZGUID'.split(), 4)}
SAME = {'uint32_t': 'unsigned', 'size_t': 'unsigned', 'DWORD': 'unsigned', 'UINT': 'unsigned', 'GZGUID': 'unsigned', 'GZCLSID': 'unsigned', 'GZIID': 'unsigned',
        'int32_t': 'int', 'long': 'int', 'uint8_t': 'uchar', 'int8_t': 'char', 'uint16_t': 'ushort', 'int16_t': 'short', 'BOOL': 'int'}
NUMBER = re.compile(r'\bslot (0x[0-9A-Fa-f]+|\d+)\b|(?<![\w)])\+(0x[0-9A-Fa-f]+)\b')
ADDRESS = re.compile(r'\b(?:0x)?(00[4-9A-Fa-f][0-9A-Fa-f]{5})\b')
TABLE = re.compile(r'(?i)vtables?\b[^\n;]{0,60}')
V = collections.namedtuple('V', 'name args const ret note pure raw line')       # one virtual function; args are strings without the parameter names


# ---------------------------------------------------------------- the source

def split_args(s):
    out, d, cur = [], 0, ''
    for c in s:
        d += (c in '(<[') - (c in ')>]')
        if c == ',' and not d:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return [x.strip() for x in out + [cur] if x.strip() and x.strip() != 'void']


@functools.lru_cache(maxsize=100000)
def kind(arg):
    """an argument without const, parameter name and default value: 'cRZRect *', 'unsigned'"""
    arg = arg.split('=')[0]
    if '(' in arg:
        return '(*)'
    w = [cxx.bare(x.rsplit('::', 1)[-1]) for x in re.findall(r'\w+(?:::\w+)*|[*&\[]|<[^()]*>', arg) if x not in ('const', 'struct', 'class', 'enum', 'register')]
    base, rest = [], []
    for x in w:
        if x in '*&[':
            rest.append('*' if x == '[' else x)
        elif not rest and (not base or base[-1] in ('unsigned', 'signed', 'long', 'short') and x in BUILTIN or x[0] == '<'):
            base.append(x)
    t = ' '.join(x for x in base if x != 'signed')
    t = {'unsigned int': 'unsigned', 'unsigned long': 'unsigned', 'unsigned char': 'uchar', 'unsigned short': 'ushort', 'long int': 'int'}.get(t, SAME.get(t, t))
    return ' '.join([t] + rest)


def signature(v):
    return cxx.bare(v.name), tuple(map(kind, v.args)), v.const


def virtuals(src, name):
    """[V, or None for one that a macro writes] as declared in the body of class `name`"""
    if name not in src.__dict__.setdefault('virtuals', {}):
        src.virtuals[name] = _virtuals(src, name)
    return src.virtuals[name]


def _virtuals(src, name):
    _, _, a, e = src.types[name]
    # (a #define inside the class body has `;` and braces of its own: its lines go before anything is split)
    mask = cxx.NO_CODE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), src.mask)
    b = mask.find('{', a)
    end, i, out = cxx.close(mask, b) - 1, b + 1, []
    while i < end:
        m = re.compile(r'[;{]').search(mask, i, end)
        if not m:
            break
        head, stop = mask[i:m.start()], m.end()
        if m.group(0) == '{':
            stop = cxx.close(mask, m.start())
        clean = head
        for t in re.findall(r'\w+', clean.split('(')[0] if m.group(0) == '{' else clean):
            if t in src.macros:
                from structwork import lost
                out += [None] * lost.slots([t], src.macros)
        q = re.search(r'\bvirtual\s+(.*)', clean, re.S)
        p = q and re.search(r'(~\s*\w+|\boperator\s*(?:\(\s*\)|[^\s\w(]+|[\w *]+)|\b\w+)\s*\(', re.sub(r'__declspec\s*\([^)]*\)', lambda x: ' ' * len(x.group(0)), q.group(1)))
        if q and p:
            text = ' '.join(q.group(1).split())
            j, d = p.end(), 1
            while j < len(q.group(1)) and d:
                d += {'(': 1, ')': -1}.get(q.group(1)[j], 0)
                j += 1
            tail = src.raw[stop:].split('\n', 1)[0]
            note = tail if re.match(r'\s*[;}]?\s*/[/*]', tail) else ''
            after = q.group(1)[j:]
            out.append(V(re.sub(r'\s+', '', p.group(1)), split_args(q.group(1)[p.end():j - 1]), 'const' in after, q.group(1)[:p.start()].strip(), note.strip(),
                         bool(re.search(r'=\s*0', after)), text, src.raw.count('\n', 0, i + len(head) - len(head.lstrip())) + 1))
        i = stop
    return out


def one_branch(text):
    """the text with the #else and #elif parts blanked: a class head may stand in both"""
    out, stack = [], []
    for l in text.replace('\r\n', '\n').split('\n'):
        m = re.match(r'[ \t]*#[ \t]*(if|elif|else|endif)', l)
        w = m and m.group(1)
        if w == 'if':
            stack.append(False)
        elif w == 'endif':
            stack[-1:] = []
        elif w and stack:
            stack[-1] = True
        out.append(' ' * len(l) if any(stack) and not w else l)
    return '\n'.join(out)


class View:
    """a file with everything it includes; read(path) -> text or None"""

    def __init__(self, path, read, cache, sign=None):
        self.sign = sign or signature                              # what makes two functions the same: `overrides` counts more exactly
        self.path, self.files, self.sizes, todo = path, [], {}, [path]
        while todo:
            p = todo.pop(0)
            if p not in cache:
                t = read(p)
                cache[p] = cxx.Source(one_branch(t)) if t is not None else None
            if cache[p] and cache[p] not in self.files:
                self.files.append(cache[p])
                todo += [q for i in cache[p].includes for q in (os.path.normpath(os.path.join(os.path.dirname(p), i)).replace(os.sep, '/'),
                                                              'reconstruction/include/' + i) if not i.startswith('stl')]

    def find(self, name):
        s = next((s for s in self.files if name in s.types), None)
        return s and (s, name)

    def primary(self, src, name):
        """([(source, class)] of the bases, False when one is not known)"""
        out, whole = [], True
        for b in split_args(src.types[name][0]):
            if re.search(r'\bstd\s*::\s*(?!\w*stream|\w*error|\w*exception|locale)', b):
                continue                                       # a container or a string has no virtual functions
            w = [x for x in re.findall(r'\w+', re.sub(r'<.*', '', b)) if x not in ('public', 'private', 'protected', 'virtual')]
            f = self.find(w[-1]) if w and '<' not in b else None
            out += [f] * bool(f)
            whole &= bool(f)
        return out, whole

    def tables(self, src, name, seen=()):
        """([[V or None by slot] for each vtable], [(V, [(table, slot)]) of what is declared here], [(V, V of the base) that only look like an override], whole?)"""
        bases, whole = self.primary(src, name)
        out = []
        for s, b in bases:
            if (id(s), b) not in seen:
                t, _, _, w = self.tables(s, b, tuple(seen) + ((id(s), b),))
                whole &= w
                out += [list(q) for q in t]
        own, groups, hides, up = [], collections.OrderedDict(), [], [v for t in out for v in t if v]
        for k, v in enumerate(virtuals(src, name)):
            hit = [(i, j) for i, t in enumerate(out) for j, u in enumerate(t) if v and u and (self.sign(u) == self.sign(v) or u.name[0] == v.name[0] == '~')]
            if v is None:
                groups[k] = [None]
            elif hit:
                for i, j in hit:
                    out[i][j] = v
                own.append((v, hit))
            else:
                hides += [(v, u) for u in up if cxx.bare(u.name) == cxx.bare(v.name)][:1]
                groups.setdefault(v.name, []).append(v)
        if groups and not out:
            out.append([])
        for g in groups.values():
            for v in reversed(g):
                own.append((v, [(0, len(out[0]))]))
                out[0].append(v)
        return out, own, hides, whole

    def layout(self, src, name):
        """the same for the first vtable: ([V or None by slot], {slots declared here}, hides, whole?)"""
        out, own, hides, whole = self.tables(src, name)
        return out[0] if out else [], {j for _, at in own for i, j in at if i == 0}, hides, whole

    def by_value(self, t):
        """(bytes, returned through a hidden pointer?) of a type by value, None when not known"""
        t = kind(t)
        if t not in self.sizes:
            self.sizes[t] = self._by_value(t)
        return self.sizes[t]

    def _by_value(self, t):
        if t[-1:] in ('*', '&', ')'):
            return 4, False
        w = t.split()
        if t in ('', 'void'):
            return 0, False
        if all(x in BUILTIN or x in ('uchar', 'ushort') for x in w):
            return max(BUILTIN.get(x, 4) for x in w), False
        for s in self.files:
            if re.search(r'\benum\s+(?:class\s+)?%s\b' % re.escape(w[0]), s.mask):
                return 4, False
            d = re.search(r'\btypedef\s+([^;{}()]*?)\b%s\s*;' % re.escape(w[0]), s.mask)
            if d and w[0] not in d.group(1).split():
                return self.by_value(d.group(1))
        f = next((x for x in ((s, n) for s in self.files for n in s.types) if cxx.bare(x[1]) == w[0]), None)
        if not f or len(w) > 1:
            return None
        s, n = f
        body, size = s.types[n][1], 0
        special = bool(s.types[n][0]) or bool(re.search(r'\bvirtual\b|\b(?:private|protected)\s*:|\boperator\s*=\s*\(|~?\b%s\s*\(' % n, body))
        if s.types[n][0] or 'virtual' in body or '#' in body:
            return None
        size = self.size(body)
        if size is None:
            return None
        return (size + 3) // 4 * 4, special or size not in (1, 2, 4, 8)

    def size(self, body, union=False):
        """bytes of the data members, without padding, or None"""
        sizes = []
        for names, t in cxx.members(body):
            if t[0] == 'union' and '{' in t and t[-2:-1] == ('}',):
                one = self.size(' '.join(t[t.index('{') + 1:-2]), True)
                if one is None:
                    return None
                sizes.append(one)
                continue
            if '(' in t or t[0] in ('typedef', 'enum', 'friend', 'static'):
                continue
            if not names or '{' in t:
                return None
            head = kind(' '.join(t[:t.index(names[0])]))
            one = 4 if '*' in t else {'bool': 1, 'char': 1, 'uchar': 1, 'short': 2, 'ushort': 2}.get(head) or (self.by_value(head) or (None,))[0]
            many = t[t.index('[') + 1] if '[' in t else '1'
            if not one or not many.isdigit() or t.count('[') > 1:
                return None
            sizes.append(one * int(many) * len(names))
        return max(sizes, default=0) if union else sum(sizes)

    def pops(self, v):
        """bytes the function has to pop, None when that is not known"""
        if v.name[0] == '~':
            return 4
        if '__cdecl' in v.ret or '...' in v.args:
            return None
        r = self.by_value(re.sub(r'\b(?:__\w+call|inline|virtual)\b', ' ', v.ret))
        n = [self.by_value(a) for a in v.args]
        if r is None or None in n:
            return None
        return sum((x[0] + 3) // 4 * 4 for x in n) + 4 * r[1] + 4 * ('__stdcall' in v.ret)


# ---------------------------------------------------------------- the program

class Program:
    def __init__(self, root, exe=None):
        def rows(f):
            try:
                with open(os.path.join(root, TABLES + f), encoding='utf-8', newline='') as h:
                    return [r for r in csv.reader(h, delimiter='\t', quoting=csv.QUOTE_NONE) if r and r[0][0] != '#'][1:]
            except OSError:
                return []
        self.tables = {int(r[0], 16): (int(r[1]), r[2], int(r[3] or 0)) for r in rows('vtables.tsv')}
        self.entry, self.names, self.faces = {}, collections.defaultdict(dict), collections.defaultdict(dict)
        for r in rows('fnslots.tsv'):
            t, s = int(r[1], 16), int(r[2])
            self.entry[t, s] = int(r[0], 16)
            sig = r[6] or r[5]
            m = re.match(r'(?:.*::)?(~?\w+?)(?:_\d+)?(?:\((.*)\)( const)?)?$', sig)
            if m:
                self.names[t][s] = (m.group(1), None if m.group(2) is None else tuple(map(kind, split_args(m.group(2)))))
        for r in rows('interfaces.tsv'):
            self.faces[r[0]][int(r[1])] = (r[2], tuple(map(kind, split_args(r[3].split(';')[0]))))
        self.uses = collections.defaultdict(set)
        for (t, _), va in self.entry.items():
            self.uses[va].add(t)
        self.exe, self.md, self.known = None, None, {}
        exe = exe or os.path.join(root, 'work', 'reference.exe')
        try:
            import capstone
            from nameproof import sources
            self.exe, self.md = sources.Exe(exe), capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        except (ImportError, OSError):
            pass

    def at(self, table, slot):
        b = self.exe.read(table + 4 * slot, 4) if self.exe else b''
        return int.from_bytes(b, 'little') if len(b) == 4 else self.entry.get((table, slot))

    def pops(self, va):
        """bytes popped by a function; None: it ends in a jump through a table, or cannot be read"""
        if va not in self.known:
            todo, seen, end = [va] if self.exe and va and va != PURE else [], set(), set()
            while todo and len(seen) < 20000:
                a = todo.pop()
                while a not in seen:
                    seen.add(a)
                    i = next(self.md.disasm_lite(self.exe.read(a, 16), a), None)
                    if i is None or i[2] == 'int3':
                        break
                    _, size, op, arg = i
                    if op.startswith('ret'):
                        end.add(int(arg, 0) if arg else 0)
                        break
                    if op[0] == 'j':
                        if re.fullmatch(r'0x[0-9a-f]+', arg):
                            todo.append(int(arg, 16))
                        if op == 'jmp':
                            break
                    a += size
            self.known[va] = end.pop() if len(end) == 1 else None
        return self.known[va]

    def fit(self, table, want):
        """(share of the functions whose popped bytes agree with `want` {slot: bytes or None}, how many, how many different values)"""
        both = [(p, n) for p, n in ((self.pops(self.at(table, i)), n) for i, n in want.items() if n is not None) if p is not None]
        return sum(p == n for p, n in both) / max(len(both), 1), len(both), len({p for p, _ in both})

    def of(self, name, text, count, notes, want):
        """vtables that a class, or the classes that implement it, have: named in its text, by the class tables, by the functions that its comments
        name, and else those with as many slots that pop the same, a guess. One that says something else about most functions belongs to something else.
        (vtables, guessed?)"""
        by = collections.Counter(t for va in notes for t in self.uses.get(va, ()))
        said = {int(a, 16) for t in TABLE.findall(text) for a in ADDRESS.findall(t)}
        stem = re.sub(r'^cIGZ', 'c[GR]Z', re.sub(r'^cISC4', 'cSC4', name))
        found = {t for t, (n, c, o) in self.tables.items() if (c == name and o == 0) or n >= count and stem != name and re.match(stem + r'(?:W32|Base|\d)?$', c)}
        found |= {t for t, n in by.items() if n > 2 and n >= 0.6 * len(notes)}
        out = []
        for t in sorted(t for t in said | found if self.tables.get(t, (count,))[0] >= count):
            share, n, _ = self.fit(t, want)
            if n < 3 or share >= 0.7:
                out.append(t)
        guess = not out
        if guess and self.exe and count > 9:
            count = max([count] + [i + 1 for i in self.faces.get(name, ())])      # a declaration may stop before the last slot of the interface
            rank = {t: self.fit(t, want) for t, (n, _, _) in self.tables.items() if count <= n < count + 3}
            rank = {t: s for t, (s, n, k) in rank.items() if s >= 0.85 and n > 7 and k > 2}
            out = sorted(t for t, s in rank.items() if s == max(rank.values()))[:5]
        return out[:12], guess


def judge(view, src, name, prog):
    """([(kind, function, what)], slots, slots with bytes compared, [why others were not])"""
    table, own, hides, whole = view.layout(src, name)
    out, short = [], cxx.bare(name)
    if not own:
        return out, 0, 0, []
    for v, u in hides:
        out.append(('base', v.name, '%s has the name of a virtual function of the base but not its arguments, it overrides nothing: %s' % (v.raw[:110], u.raw[:110])))
    if not whole:
        return out, len(own), 0, ['%s: a base is not known' % short]
    head = src.raw[max(0, src.types[name][2] - 600):src.types[name][2]].rpartition('};')[2] + src.raw[src.types[name][2]:src.types[name][3]].split('{')[0] + \
        src.raw[src.types[name][2]:src.types[name][3]].split('{', 1)[1].split('\n')[0]
    want = {i: view.pops(table[i]) for i in range(len(table)) if table[i]}
    why, notes = [], {int(x, 16) for i in own if table[i] for x in ADDRESS.findall(table[i].note.split(';')[0])}
    fit, guess = prog.of(short, head, len(table), notes, want)
    sig = {i: (cxx.bare(table[i].name), tuple(map(kind, table[i].args))) for i in range(len(table)) if table[i]}
    known = [prog.faces[short]] if short in prog.faces else []
    known += [prog.names[t] for t in fit if t in prog.names]
    up = view.primary(src, name)[0][:1]
    while up and len(known) < 20:
        known += [prog.faces[cxx.bare(up[0][1])]] if cxx.bare(up[0][1]) in prog.faces else []
        up = view.primary(*up[0])[0][:1]
    done, blind = 0, []
    for i in sorted(own):
        v = table[i]
        if v is None:
            blind.append(i)
            continue
        for m in NUMBER.finditer(v.note.split(';')[0]):
            n = int(m.group(1), 0) if m.group(1) else int(m.group(2), 16) // 4
            n = n // 4 if (m.group(1) or '').startswith('0x') else n
            if n != i:
                out.append(('slot', v.name, '%s is in slot %d (+0x%X), its comment says %s' % (v.raw[:110], i, 4 * i, m.group(0))))
        here = {prog.at(t, i) for t in fit} - {None, PURE}
        said = {int(x, 16) for x in ADDRESS.findall(v.note.split(';')[0])}
        if here and said and not here & said and any(prog.at(t, j) in said for t in fit for j in range(len(table))):
            j = next(j for t in fit for j in range(len(table)) if prog.at(t, j) in said)
            out.append(('address', v.name, '%s is in slot %d, its comment names the function of slot %d' % (v.raw[:110], i, j)))
        # one source that has this very signature here is enough; one with the name only counts where none knows the arguments
        rows = [k[i] for k in known if k.get(i) and k[i][0]]
        full = [q for q in rows if q[1] is not None]
        fine = sig[i] in full or not full and any(q[0] == sig[i][0] for q in rows)
        for k in known if not fine else ():
            q = k.get(i)
            if not q or v.name[0] == '~' or not q[0]:
                continue
            swapped = [j for j, z in k.items() if j != i and z[0] == sig[i][0] != q[0]] or [j for j, z in sig.items() if j != i and z[0] == q[0] != sig[i][0]] \
                or [j for j, z in k.items() if j != i and z[1] is not None and z == sig[i]]
            if swapped:
                out.append(('name', v.name, '%s is in slot %d; the class tables have %s(%s) there and put this one in slot %d' % (
                    v.raw[:110], i, q[0], ', '.join(q[1] or ()), swapped[0]) if any(j == swapped[0] and z[0] == sig[i][0] for j, z in k.items()) else
                    '%s is in slot %d; the class tables have %s there, which stands in slot %d here' % (v.raw[:110], i, q[0], swapped[0])))
                break
        got = {p for p in (prog.pops(a) for a in here) if p is not None}
        empty = re.fullmatch(r'void \w+\(\)(?: const)?(?: = 0)?|.*\b(?:Slot|vfn|Unk|Unknown|Unused|v)_?(?:0x)?[0-9A-Fa-f]+\w*\(\).*', v.raw) and re.search(r'\d', v.name)
        doubt = guess and got != {want[i]} and sig[i] in full                  # a guessed vtable against the class tables: it is another class
        if want[i] is None or not got or len(got) > 1 or empty and not want[i] or doubt:      # (a place holder says nothing about arguments)
            blind.append(i)
        else:
            done += 1
            if got != {want[i]}:
                hint = ', a result by value takes 4 more for the hidden pointer' if got == {want[i] + 4} and v.ret not in ('void', 'bool') else ''
                out.append(('ret', v.name, '%s, slot %d: the declaration takes %d bytes, the program pops %s (%s)%s' % (
                    v.raw[:110], i, want[i], ' or '.join(map(str, sorted(got))), ' '.join('%08X' % a for a in sorted(here)[:3]), hint)))
    if blind:
        why.append('%s: %s' % (short, 'no vtable known' if not fit else 'slots ' + ' '.join(map(str, blind))))
    return out, len(own), done, why


def changes(a, b):
    """The classes of a file before (a) and after (b), without any table: ([(function or class, what)], classes that could not be compared).
    A function counts as the same by its signature, then by its arguments and the order of declaration, so a new name does not hide a new slot."""
    from structwork import lost
    x, out, blind = a.files[0], [], []
    pair = {n: (b.files[0], m) for n, m in lost.pairs(x, b.files[0]).items()}
    for n in x.types:
        if n not in pair:                                      # a private copy that went for the shared type
            f = next(((s, m) for s in b.files[1:] for m in s.types if cxx.bare(m) == cxx.bare(n)), None)
            pair.update({n: f} if f else {})
    where = lambda at: ' and '.join('%d%s' % (j, ' of vtable %d' % (i + 1) if i else '') for i, j in at)
    for n, (s, m) in pair.items():
        ta, pa, _, wa = a.tables(x, n)
        tb, pb, _, wb = b.tables(s, m)
        if not pa:
            continue
        short, shared = cxx.bare(m), s is not b.files[0]
        if not wa or not wb:
            blind.append(short)
            continue
        left, right, same = [q for q in pa if q[0]], [q for q in pb if q[0]], []
        keys = [lambda v: signature(v)] + ([lambda v: v.name if not shared else ''] if shared else [lambda v: signature(v)[1:], lambda v: 0])
        for key in keys:
            for q in list(left):
                r = [w for w in right if key(w[0]) == key(q[0])]
                if r and (not shared or len(r) == 1):
                    same.append((q, r[0]))
                    left.remove(q)
                    right.remove(r[0])
        moved = [(q, r) for q, r in same if q[1] != r[1]]
        text = ['%s(%s) in slot %s, before %s' % (r[0].name, ', '.join(map(kind, r[0].args)), where(r[1]), where(q[1]) + (' as ' + q[0].name if q[0].name != r[0].name else ''))
                for q, r in sorted(moved, key=lambda z: z[0][1])]
        if text:
            out.append((short, '%s: %s%s' % (short, '; '.join(text[:6]), ' ... %d functions in all' % len(text) if len(text) > 6 else '')))
        size = lambda t: [len(q) for q in t]
        if len(tb) < len(ta) or any(j < i for i, j in zip(size(ta), size(tb))):
            out.append((short, '%s: %s slots, before %s' % (short, ' + '.join(map(str, size(tb))) or 'no', ' + '.join(map(str, size(ta))))))
    return out, blind


def scan(old, new, read_old, read_new, prog):
    """old, new: {path: bytes or None} of the changed files; prog() -> Program. What is wrong now and was not before, in classes that the patch changes:
    dict(found=[(path, line, kind, what)], before=how many stood there already, slots, compared, open=[why the rest was not],
    layout=[(path, class, what changed its slot)], blind=[classes whose layout before and after could not be compared])"""
    d = dict(found=[], before=0, slots=0, compared=0, open=[], layout=[], blind=[])
    ca, cb = {}, {}
    heads = {p for p in new if p.startswith('reconstruction/include/')}
    for p in sorted(new):
        if new[p] is None or not re.search(rb'\bvirtual\b', new[p] + (old.get(p) or b'')):
            continue
        b = View(p, read_new, cb)
        a = View(p, read_old, ca) if old.get(p) is not None else None
        rows, blind = changes(a, b) if a else ([], [])
        d['layout'] += [(p,) + r for r in rows]
        d['blind'] += [(p, n) for n in blind]
        for name, (bases, body, at, _) in b.files[0].types.items():
            if 'virtual' not in body and not any(m in b.files[0].macros for m in re.findall(r'\w+', body)):
                continue
            was = a and a.files[0].types.get(name)
            if was and was[:2] == (bases, body) and a.files[0].raw[was[2]:was[3]] == b.files[0].raw[at:_] and not (heads and bases):
                continue
            prog = prog() if callable(prog) else prog
            rows, n, done, why = judge(b, b.files[0], name, prog)
            had = {(k, f, w) for k, f, w in judge(a, a.files[0], name, prog)[0]} if was else set()
            d['before'] += sum(r in had for r in rows)
            line = {v.name: v.line for v in reversed(virtuals(b.files[0], name)) if v}
            d['found'] += [(p, line.get(f, 0), k, w) for k, f, w in rows if (k, f, w) not in had]
            d['slots'], d['compared'], d['open'] = d['slots'] + n, d['compared'] + done, d['open'] + why
    if d['slots'] and not prog.md:
        d['open'].insert(0, 'work/reference.exe or capstone is missing: no bytes compared')
    return d


def show(d, limit=40):
    out = []
    if d['layout'] or d['blind']:
        out.append('LOOK, virtual functions that are not in the slot they had: %d classes%s' % (
            len({r[:2] for r in d['layout']}), '; %d classes could not be compared, a base is not known' % len(d['blind']) if d['blind'] else ''))
        by = collections.defaultdict(list)
        for p, _, w in d['layout']:
            by[w].append(p.rsplit('/', 1)[-1])
        rows = ['  %s: %s' % (fs[0] if len(fs) < 2 else '%d files, %s ...' % (len(fs), fs[0]), w) for w, fs in sorted(by.items(), key=lambda x: len(x[1]))]
        out += rows[:limit] + ['  ... the report lists all'] * (len(rows) > limit)
    if not d['slots']:
        return out
    out += ['virtual functions of changed classes: %d slots; arguments compared with the program: %d, not compared: %d%s' % (
        d['slots'], d['compared'], d['slots'] - d['compared'], '; %d findings stood there before' % d['before'] if d['before'] else '')]
    if d['found']:
        out.append('LOOK, declarations that the program contradicts: %d' % len(d['found']))
        out += ['  %s:%d %s: %s' % (p.rsplit('/', 1)[-1], n, k, w) for p, n, k, w in d['found'][:limit]] + ['  ... the report lists all'] * (len(d['found']) > limit)
    return out + ['  not compared, ' + x for x in d['open'][:8]] + ['  ... %d in all' % len(d['open'])] * (len(d['open']) > 8)
