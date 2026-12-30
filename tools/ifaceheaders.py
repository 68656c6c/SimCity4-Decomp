"""ifaceheaders: one candidate header per interface, from the class tables, checked against every private copy.

    ifaces plan [NAME ...] [--min 0.8] [--out F.tsv]     per interface: copies, copies that fit the candidate, kinds of conflict
    ifaces show NAME [--pure]                            the candidate and what each copy says against it
    ifaces write DIR [NAME ...] [--min 0.8] [--pure]     candidates of interfaces whose copies fit, into DIR (never reconstruction/)
                 [--self-contained]                      only those whose outside types are all settled
    all three: [--strict] no guessed declaration beyond the prefixes of rule 3; [--forward-shared] rule 1 declares where it can

A pure interface (cIGZWin, cISC4City) is declared again in every source that calls it, with the slots that source uses and
fillers for the rest, so the copies differ as text although they describe one vtable. work/gx/classtables/interfaces.tsv has
that vtable: slot, method, argument types and return type, from the public gzcom-dll headers in the slot order of the program.

The candidate has the slots in table order (cl lays a group of overloads out in reverse, so a group is written in reverse),
the names and types of the table, and parameter names from the copies where a copy has the same types. A slot the table lacks
gets the declaration of the copies when they all agree, else a place holder named after its offset (`vfn_0x30`). No `= 0`
unless --pure: AGENTS.md has a class avoid pure virtuals, which reference __purecall; `plan` counts what the copies do.

Every candidate is read back with the project's scanner (tools/structnotes/cxx.py, tools/structwork/vslots.py) and must lay
out as the table says; one that does not is `unsound` and never written. Every private copy is laid out the same way and
compared slot by slot:

    longer     the copy has more slots than the table
    shift+1    its names stand N slots further (or earlier) than in the table, all by the same N
    moved      a name of the table stands in another slot, without one common distance
    overload   the overloads of a name stand in another order
    bytes      same name, but the arguments take another number of bytes on the stack (what `ret N` pops)
    invented   a name the table does not have: the layout may fit, a source that uses the name needs it changed
    args, ret, const, pure     same name and bytes, another type; counted, not held against the copy
    ret-table  not a finding of one copy but of the table: at least two thirds of the copies that declare a slot under the
               table's name (at least 3 copies) give it one return type that is not the table's. `plan` and `show` list the
               slot; the candidate is written with the type of the copies, and the line names the table's type and the counts.
               `void Name()` where the table has arguments only holds the slot and is no vote.
    unnamed    the copy names a slot for which the candidate has only a place holder; counted, not held against it
    unread     a base class is not known, or the scanner cannot follow the file

The bytes compared are those the two declarations take. interfaces.tsv was itself checked against what the functions of the
program pop (93 slots that did not fit were left out of it, work/gx/classtables/README.md); `plan --program` repeats that for
the candidates where work/reference.exe is there.

A copy is `consistent` when it has none of the first five, `ready` when it has no invented name either. `write` takes an
interface when at least --min of its readable copies are consistent, it has no shared header yet and the candidate is sound.

A candidate names types it does not define: classes, enums, typedefs, templates. Each such outside name is settled by the
first rule that applies, and `show` lists the rule and its evidence per name; every guess is a comment in the header:

    1   a shared header of reconstruction/include defines it at file level: `#include "<header>"`. A header in a folder
        (models/) is the class of one group of sources: the name is declared with its keyword, not included.
    2   another candidate that is written defines it: `class X;`, or `#include "X.h"` where the table passes it by value
    3   used by pointer or reference only: `class X;` or `struct X;` with the keyword that most declarations and definitions
        below reconstruction/src and reconstruction/include have (the counts are written when they are not all one)
    3v  by value, and the sources with a copy of the interface know it as a class or struct but agree on no body: declared only.
        A function may be declared with an incomplete class by value; a source that calls or implements the slot needs more.
    3g  nothing declares it: `class` for a name that starts cI, cGZ, cRZ, cSC4 or cS3D; for other names used by pointer or
        reference `struct`, and `class` for a template. A guess, said on the line. --strict keeps only the prefixes.
    4   an enum, typedef or struct by value: its definitions at file level in the sources that hold a copy of an interface
        using it; when the most common one (address suffixes, comments and whitespace aside) is at least half of at least
        2 (the rule of `struct adopt candidates`), it is written as types/<name>.h and included. What that body names has
        to be settled too, else there is no type header.
    4b  no definition: where at least 3 private copies declare the slot with as many arguments and two thirds of them write
        one plain type in that place (an integer of at most 4 bytes for a type by value, a pointer or reference for one),
        the argument is written with that type and the line names the table's. Every place of the name, or none.
    5   Outer::Inner: the outer type has to be complete, by rule 1 or 4, and has to have the inner name
    6   size_t, intptr_t, HWND, std::vector ...: the header of the compiler or library, as the shared headers include them
    7   none of these: the header is written as before and says NOT SELF-CONTAINED with the names

`self-contained` is the tool's reckoning: every name settled, in the header and in every candidate it includes. `names
resolve in order` is a second reading of what was written: each header with everything it includes, file by file, every
type name of a slot looked up among the names declared above it. Neither is a compile.

Nothing here is compiled. A candidate is a proposal for a reader: review it against the copies and the program, place it
in reconstruction/include yourself, then let `./sc4 struct adopt run <header>` try it source by source; its object check and
the full build decide. The slot order and types are those of gzcom-dll (LGPL-2.1, https://github.com/nsgomez/gzcom-dll).
"""
import argparse
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402
import struct_adopt as adopt  # noqa: E402
from structnotes import cxx  # noqa: E402
from structwork import vslots  # noqa: E402

ROOT = layout.ROOT
TABLE = 'work/gx/classtables/interfaces.tsv'
INC, SRC = 'reconstruction/include', 'reconstruction/src'
SOURCES = ('.cpp', '.cc', '.c')
UNKNOWN = ('QueryInterface', 'AddRef', 'Release')
LAYOUT = ('longer', 'shift', 'moved', 'overload', 'bytes')
FILLER = cxx.FILLER                                           # the filler names of slots: one definition, shared with tools/struct_tidy.py
WORDS = frozenset('''const unsigned signed int char short long float double void bool struct class enum wchar_t __int64 volatile
uint32_t int32_t uint16_t uint8_t int16_t int8_t int64_t uint64_t std'''.split())
CLASSY = re.compile(r'c[A-Z]\w*\Z')
Slot = collections.namedtuple('Slot', 'method args const ret origin')          # origin: table, copies or filler
Ret = collections.namedtuple('Ret', 'type count of table')                    # the return type most copies give a slot, against the table's
RET_LEAST, RET_SHARE = 3, (2, 3)                                             # the rule of returns(): copies that must name the slot, share of them
Copy = collections.namedtuple('Copy', 'path cls table own whole view shared')          # own: the slots declared in the class itself


def tidy(t):
    """A type of the table as our headers write it: `SC4Rect < int >&` -> `SC4Rect<int> &`"""
    t = re.sub(r'\s*(::|<|>|,|\(|\))\s*', r'\1', ' '.join(t.split()))
    t = re.sub(r'\s*([*&]+)\s*', r' \1', t).replace(',', ', ')
    return re.sub(r' ([*&]+)(?=[,)>]|\Z)', r' \1', re.sub(r'\( ', '(', t)).strip()


def read_table(root=None):
    """{interface: {slot: Slot}} of the cI... rows"""
    out = collections.defaultdict(dict)
    with open(os.path.join(root or ROOT, TABLE), encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE):
            if re.match(r'cI[A-Z]', r['interface']):
                args, _, tail = r['args'].partition(';')
                out[r['interface']][int(r['slot'])] = Slot(r['method'], tuple(tidy(a) for a in vslots.split_args(args)), 'const' in tail, tidy(r['ret'] or ''), 'table')
    return out


filler = cxx.filler


def method(v):
    """the name of a declared virtual function as the table would have it"""
    return '~' if v.name[0] == '~' else cxx.bare(v.name)


def kinds(args):
    return tuple(vslots.kind(a) for a in args)


def param(arg):
    """(type, name) of a declared parameter; the name is '' when there is none"""
    arg = arg.split('=')[0].strip()
    m = re.match(r'(.*?[\w>*&\]])\s*\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)$', arg, re.S)
    if not m or '(' in arg or m.group(2) in WORDS:
        return arg, ''
    left = [w for w in re.findall(r'[A-Za-z_]\w*', m.group(1)) if w not in ('const', 'struct', 'class', 'enum', 'volatile')]
    return (m.group(1).strip() + m.group(3), m.group(2)) if left else (arg, '')


# ---------------------------------------------------------------- the private copies

def read_file(path, root=None):
    try:
        with open(os.path.join(root or ROOT, path), encoding='latin-1', newline='') as f:
            return f.read()
    except OSError:
        return None


def copies(names, root=None):
    """{interface: [Copy]}: every definition in a source, and in a shared header, of a class with one of the names"""
    root, out, cache = root or ROOT, collections.defaultdict(list), {}
    read = lambda p: read_file(p, root)
    quick = re.compile(r'\b(?:class|struct)\s+(?:__declspec\s*\([^)]*\)\s*)?cI[A-Z]')
    paths = []
    for top, shared in ((SRC, False), (INC, True)):
        for d, sub, files in os.walk(os.path.join(root, top)):
            sub.sort()
            if shared:
                sub[:] = []                                    # models/ and stl/ are not shared headers
            paths += [(os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/'), shared) for f in sorted(files) if f.endswith('.h' if shared else SOURCES)]
    for path, shared in paths:
        if not quick.search(read(path) or ''):
            continue
        view = vslots.View(path, read, cache)
        src = view.files[0]
        for cls in src.types:
            if cxx.bare(cls) in names and not src.types[cls][1].lstrip().startswith(('}', ';')):
                try:
                    table, own, _, whole = view.layout(src, cls)
                except (RecursionError, IndexError, KeyError):
                    table, own, whole = [], set(), False
                if table or not whole:
                    out[cxx.bare(cls)].append(Copy(path, cls, table, own, whole and not src.unread, view, shared))
    return out


# ---------------------------------------------------------------- the candidate

def fill(rows, found):
    """[Slot by slot] of an interface: the rows of the table, and for a slot it lacks what the copies declare when they agree"""
    out = []
    for i in range(max(rows) + 1):
        if i in rows:
            out.append(rows[i])
            continue
        said = collections.Counter()
        for c in found:
            v = c.table[i] if c.whole and not c.shared and i < len(c.table) else None
            if v and not filler(method(v)):
                said[method(v), kinds(v.args), v.const] += 1
        one = next(iter(said)) if len(said) == 1 else None
        v = one and next(c.table[i] for c in found if c.whole and i < len(c.table) and c.table[i] and (method(c.table[i]), kinds(c.table[i].args), c.table[i].const) == one)
        if v and one[0] not in [s.method for s in rows.values()]:
            ret = re.sub(r'\b(?:virtual|inline|__\w+call)\b', ' ', cxx.bare_text(v.ret))
            out.append(Slot(one[0], tuple(tidy(cxx.bare_text(param(a)[0])) for a in v.args), v.const, tidy(ret), 'copies'))
        else:
            out.append(Slot('vfn_0x%02X' % (4 * i), (), False, 'void', 'filler'))
    return out


def names_of(slots, found):
    """{slot: parameter names}, from the copies that declare the slot with the same name and types"""
    out = {}
    for i, s in enumerate(slots):
        said = collections.Counter()
        for c in found:
            v = c.table[i] if i < len(c.table) else None
            if v and method(v) == s.method and kinds(v.args) == kinds(s.args):
                n = tuple(param(a)[1] for a in v.args)
                if all(n) and len(set(n)) == len(n):
                    said[n] += 1
        if said:
            out[i] = max(sorted(said), key=lambda n: said[n])
    return out


def plain_ret(ret):
    return re.sub(r'\b(?:virtual|inline|__\w+call)\b', ' ', ret)


def ret_kind(ret):
    """a return type as overriding compares it: its kind, and whether the pointer or reference itself is const"""
    return vslots.kind(ret), bool(re.search(r'[*&]\s*const\s*\Z', ret.strip()))


def returns(slots, found):
    """{slot: Ret} for the slots where the private copies give another return type than the table. The rule: at least RET_LEAST
    copies declare the slot under the table's name, and at least RET_SHARE of those give one and the same type that is not
    the table's (types are compared as vslots.kind reads them, so int and int32_t are one; a `const` after the last * or &
    counts as well, since cl 13.10 takes `const char *const` for another return type than `const char *` and refuses the
    override with C2555). `void Name()` where the table has
    arguments only holds the slot and is no vote; void against another type counts only when every copy says it; nor is a filler, another name, a destructor or a slot the table lacks."""
    out = {}
    for i, s in enumerate(slots):
        if s.origin != 'table' or s.method == '~':
            continue
        said, spelt = collections.Counter(), collections.defaultdict(collections.Counter)
        for c in found:
            v = c.table[i] if c.whole and not c.shared and i < len(c.table) else None
            if not v or method(v) != s.method:
                continue
            ret = plain_ret(v.ret)
            if s.args and not v.args and ret.split() == ['void']:
                continue
            said[ret_kind(ret)] += 1
            spelt[ret_kind(ret)][tidy(cxx.bare_text(ret))] += 1
        n = sum(said.values())
        k, most = max(sorted(said.items()), key=lambda x: x[1], default=(('', False), 0))
        if k == ret_kind('void') and most != n:     # a copy that drops the result can say void for any type: only when all do
            continue
        if n >= RET_LEAST and most * RET_SHARE[1] >= n * RET_SHARE[0] and k != ret_kind(s.ret or ''):
            out[i] = Ret(max(sorted(spelt[k]), key=lambda t: spelt[k][t]), most, n, s.ret)
    return out


def findings(row):
    """The return types of an interface's table that most copies contradict, one line each."""
    slots = row['candidate'].slots
    return ['slot %d %s: %s in %d of %d private copies, the table has %s' % (i, slots[i].method, r.type, r.count, r.of, r.table or 'none')
            for i, r in sorted(row['returns'].items())]


def needs(name, slots):
    """(classes to declare first, templates to declare first as (name, arguments), [types that have to come from elsewhere])"""
    ref, val, tpl = set(), set(), {}
    for s in slots:
        for t in s.args + (s.ret,):
            by_ref = t.rstrip().endswith(('*', '&')) or '(*' in t
            for m in re.finditer(r'[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*', t):
                w = m.group(0)
                if w in WORDS or w == name:
                    continue
                (ref if by_ref else val).add(w)
                if t[m.end():m.end() + 1] == '<':
                    depth, n = 0, 1
                    for ch in t[m.end():]:
                        depth += (ch == '<') - (ch == '>')
                        n += ch == ',' and depth == 1
                        if not depth:
                            break
                    tpl[w] = n
    simple = lambda w: CLASSY.match(w) and w not in val
    return (sorted(w for w in ref if simple(w) and w not in tpl and w != 'cIGZUnknown'), sorted((w, n) for w, n in tpl.items() if simple(w)),
            sorted('%s%s' % (w, ' (by value)' if w in val else '') for w in ref | val if not simple(w)))


def spaced(text):
    """`>>` closing two template argument lists as cl 13.10 needs it: `> >` (it reads `>>` as a shift: C2143, C2947)"""
    n = 1
    while n:
        text, n = re.subn(r'(?<!operator)>>(?!=)', '> >', text)
    return text


def declaration(name, s, params=(), pure=False):
    if s.method == '~':
        return 'virtual ~%s()%s;' % (name, ' = 0' if pure else '')
    args = ', '.join(a if not n else a + ('' if a.endswith(('*', '&')) else ' ') + n for a, n in zip(s.args, tuple(params) or ('',) * len(s.args)))
    return 'virtual %s%s%s(%s)%s%s;' % (s.ret, '' if s.ret.endswith(('*', '&')) else ' ', s.method, args, ' const' if s.const else '', ' = 0' if pure else '')


def starts_like(table):
    """{interface: the longest other interface whose whole table is the start of its own}: probably its base class"""
    key = {n: [(t[i].method, kinds(t[i].args)) if i in t else None for i in range(max(t) + 1)] for n, t in table.items()}
    out = {}
    for n, k in key.items():
        best = max((m for m, q in key.items() if 3 < len(q) < len(k) and None not in q and k[:len(q)] == q), key=lambda m: (len(key[m]), m), default=None)
        if best:
            out[n] = best
    return out


def render(name, slots, params=None, pure=False, note='', rets=None):
    """The text of the candidate header. A slot in rets (returns()) is written with the return type of the copies, and its line
    names the type of the table and the counts."""
    params, rets = params or {}, rets or {}
    slots = [s._replace(ret=rets[i].type) if i in rets else s for i, s in enumerate(slots)]
    base = name != 'cIGZUnknown' and all(i < len(slots) and slots[i].method == m for i, m in enumerate(UNKNOWN))
    first = 3 if base else 0
    cls, tpl, other = needs(name, slots[first:])
    out = ['#pragma once',
           '// %s: candidate written by tools/ifaceheaders.py from work/gx/classtables/interfaces.tsv; not compiled, not reviewed.' % name,
           '// Slot order and types as in gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll); cl lays out each group of overloads in reverse.']
    out += ['// ' + x for x in note.split('\n') if x]
    out += ['// Types that have to come from elsewhere: ' + ', '.join(other)] * bool(other)
    out += ['#include "gzcom.h"', '']
    out += ['class %s;' % c for c in cls] + ['template <%s> class %s;' % (', '.join('class T%d' % (k + 1) for k in range(n)), c) for c, n in tpl]
    out += [''] * bool(cls or tpl) + ['class %s%s' % (name, ' : public cIGZUnknown' if base else ''), '{', 'public:']
    out += body(name, slots, params, pure, rets, first=first)
    return '\n'.join(out + ['};', ''])


def body(name, slots, params, pure=False, rets=None, args=None, first=0):
    """The lines of the slots from `first` on, each group of overloads in reverse. rets {slot: Ret} and args {(slot, argument): Ret}
    are the types written as the private copies have them: the line says so."""
    out, rets, args, i = [], rets or {}, args or {}, first
    while i < len(slots):
        j = i
        while j + 1 < len(slots) and slots[j + 1].method == slots[i].method:
            j += 1
        for k in range(j, i - 1, -1):
            why = {'copies': '; not in the table, as the private copies declare it', 'filler': '; not in the table'}.get(slots[k].origin, '')
            if k in rets:
                why += '; %s in %d of %d private copies, the table has %s' % (rets[k].type, rets[k].count, rets[k].of, rets[k].table or 'none')
            for (_, n), r in sorted(x for x in args.items() if x[0][0] == k):
                why += '; argument %d %s in %d of %d private copies, the table has %s' % (n + 1, r.type, r.count, r.of, r.table)
            out.append('\t%s\t// slot %d%s' % (spaced(declaration(name, slots[k], params.get(k, ()), pure)), k, why))
        i = j + 1
    return out


class Candidate:
    """An interface as it would be written, read back by the scanner."""

    def __init__(self, name, rows, found, pure=False, root=None, like=''):
        self.name, self.slots = name, fill(rows, found)
        self.path = '%s/%s.h' % (INC, name)
        mine = [c for c in found if not c.shared]
        self.note = '%d slots; %d private copies when written.' % (len(self.slots), len(mine))
        more = '\nIts first slots are the table of %s, which may be its base class; written flat here.' % like if like else ''
        self.returns = returns(self.slots, mine)
        if self.returns:
            more += '\n%d return type%s as most private copies declare, not as the table has: see the lines of slot %s.' % (
                len(self.returns), 's' * (len(self.returns) > 1), ', '.join(map(str, sorted(self.returns))))
        self.notes = self.note + more
        self.text = render(name, self.slots, names_of(self.slots, mine), pure, self.notes, self.returns)
        self.view = vslots.View(self.path, lambda p: self.text if p == self.path else read_file(p, root), {})
        src = self.view.files[0]
        back = self.view.layout(src, name)[0] if name in src.types else []
        self.wrong = [i for i, s in enumerate(self.slots) if i >= len(back) or not back[i] or method(back[i]) != s.method or kinds(back[i].args) != kinds(tuple(map(spaced, s.args)))]
        self.wrong += list(range(len(self.slots), len(back)))
        self.pops = [self.view.pops(v) if v else None for v in back] + [None] * len(self.slots)

    @property
    def sound(self):
        return not self.wrong


# ---------------------------------------------------------------- the comparison

def compare(cand, copy):
    """([(kind, slot, what)], named slots that agree, named slots that differ) of one copy against the candidate"""
    slots, out, moved, agree = cand.slots, [], [], 0
    if len(copy.table) > len(slots):
        out.append(('longer', len(slots), '%d slots, the table has %d' % (len(copy.table), len(slots))))
    for i, v in enumerate(copy.table[:len(slots)]):
        if v is None or filler(method(v)):
            continue
        s, nm = slots[i], method(v)
        if s.origin == 'filler':                               # the candidate knows nothing about this slot
            out.append(('unnamed', i, '%s, not in the table' % nm))
            continue
        if nm != s.method:
            there = [j for j, x in enumerate(slots) if x.method == nm]
            if there:
                moved.append((i, nm, there))
            else:
                out.append(('invented', i, '%s where the table has %s' % (nm, s.method)))
            continue
        agree += 1
        if kinds(v.args) != kinds(s.args):
            other = [j for j, x in enumerate(slots) if j != i and x.method == nm and kinds(x.args) == kinds(v.args)]
            a, b = copy.view.pops(v), cand.pops[i]
            if other:
                agree -= 1
                out.append(('overload', i, '%s(%s) is slot %d in the table' % (nm, ', '.join(kinds(v.args)), other[0])))
            elif a is not None and b is not None and a != b and (v.args or v.ret.split()[-1:] != ['void']):     # `void Name()` only holds the slot
                agree -= 1
                out.append(('bytes', i, '%s takes %d bytes here and %d in the table' % (nm, a, b)))
            else:
                out.append(('args', i, '%s(%s), the table has (%s)' % (nm, ', '.join(kinds(v.args)), ', '.join(kinds(s.args)))))
        if s.method != '~' and vslots.kind(plain_ret(v.ret)) != vslots.kind(s.ret):
            out.append(('ret', i, '%s returns %s, the table has %s' % (nm, ' '.join(v.ret.split()) or 'nothing', s.ret)))
        if v.const != s.const:
            out.append(('const', i, nm))
        if v.pure and i in copy.own:
            out.append(('pure', i, nm))
    by = set.intersection(*[{j - i for j in there} for i, _, there in moved]) if moved else set()
    d = min(by, key=abs) if by else None
    for i, nm, there in moved:
        out.append(('shift' if by else 'moved', i, '%s is slot %d in the table%s' % (nm, i + d if by else there[0], ' (%+d)' % d if by else '')))
    bad = sum(1 for k, _, _ in out if k in LAYOUT + ('invented',) and k != 'longer')
    return sorted(out, key=lambda r: r[1]), agree, bad


def verdict(found):
    """'unread', 'conflict', 'invented' or 'ready' from the findings of one copy"""
    k = {r[0] for r in found}
    return 'conflict' if k & set(LAYOUT) else 'invented' if 'invented' in k else 'ready'


def survey(names=None, pure=False, root=None):
    """[row dict per interface, with the Candidate under 'candidate' and (Copy, findings, verdict) under 'copies']"""
    table = read_table(root)
    want = sorted(n for n in table if not names or n in names)
    found, like = copies(set(want), root), starts_like(table)
    out = []
    for name in want:
        cand = Candidate(name, table[name], found.get(name, []), pure, root, like.get(name, ''))
        row = dict(name=name, slots=len(cand.slots), missing=sum(s.origin != 'table' for s in cand.slots), candidate=cand, copies=[], shared='',
                   sound=cand.sound, returns=cand.returns, kinds=collections.Counter(), agree=0, differ=0, pure=0, needs=len(needs(name, cand.slots)[2]))
        for c in found.get(name, []):
            res, agree, bad = compare(cand, c) if c.whole else ([], 0, 0)
            v = verdict(res) if c.whole else 'unread'
            if c.shared:
                row['shared'] = '%s %s' % (c.path.rsplit('/', 1)[-1], 'fits' if v == 'ready' else v)
                row['shared_findings'] = res
                continue
            row['copies'].append((c, res, v))
            row['agree'], row['differ'] = row['agree'] + agree, row['differ'] + bad
            row['pure'] += any(k == 'pure' for k, _, _ in res)
            row['kinds'].update({'%s%s' % (k, w[-4:-1].strip('( ') if k == 'shift' else '') for k, _, w in res})
            row['kinds'].update(['unread'] * (not c.whole))
        n = collections.Counter(v for _, _, v in row['copies'])
        row.update(n=len(row['copies']), readable=len(row['copies']) - n['unread'], consistent=n['ready'] + n['invented'], ready=n['ready'])
        row['share'] = row['consistent'] / row['readable'] if row['readable'] else 0.0
        out.append(row)
    return out


def program(cand, prog):
    """What the program says about a candidate: (vtables found for it, slots whose popped bytes were compared, slots that differ as
    [(slot, declared, popped)]). The vtables are those that vslots.Program.of finds for the name; (0, 0, []) when it finds none."""
    want = {i: cand.pops[i] for i in range(len(cand.slots)) if cand.slots[i].origin != 'filler'}
    tables = prog.of(cand.name, '', len(cand.slots), set(), want)
    seen, bad = set(), []
    for t in tables:
        for i, n in sorted(want.items()):
            a = prog.at(t, i)
            got = prog.pops(a) if a and a != vslots.PURE else None
            if n is None or got is None:
                continue
            seen.add(i)
            if got != n and (i, n, got) not in bad:
                bad.append((i, n, got))
    return len(tables), len(seen), bad


def taken(row, least, least_copies=1):
    """'' when `write` takes the interface, else why not"""
    if not row['sound']:
        return 'unsound: the scanner reads the candidate back with another layout (slots %s)' % ' '.join(map(str, row['candidate'].wrong[:6]))
    if row['shared']:
        return 'has a shared header (%s)' % row['shared']
    if row['readable'] < least_copies:
        return 'no private copy to check it against' if not row['readable'] else 'fewer than %d copies' % least_copies
    return '' if row['share'] >= least else '%d of %d copies fit, below %d%%' % (row['consistent'], row['readable'], round(least * 100))


def totals(rows, least):
    have = [r for r in rows if r['n']]
    full = [r for r in have if not r['missing']]
    yield '%d interfaces in the table, %d with private copies (%d copies); every slot named for %d of those (%d copies)' % (
        len(rows), len(have), sum(r['n'] for r in have), len(full), sum(r['n'] for r in full))
    yield 'named slots of the copies: %d agree with the table, %d differ; %d copies could not be read' % (
        sum(r['agree'] for r in rows), sum(r['differ'] for r in rows), sum(r['n'] - r['readable'] for r in rows))
    clean = [r for r in have if r['readable'] and r['consistent'] == r['readable']]
    near = [r for r in have if r['readable'] and r['consistent'] < r['readable'] and r['share'] >= least]
    yield 'layout: %d interfaces without a conflict in any copy, %d more with at least %d%% of the copies consistent, %d below' % (
        len(clean), len(near), round(least * 100), len([r for r in have if r['readable']]) - len(clean) - len(near))
    yield 'copies: %d consistent of %d readable, %d of them without an invented name; %d declare pure virtuals' % (
        sum(r['consistent'] for r in rows), sum(r['readable'] for r in rows), sum(r['ready'] for r in rows), sum(r['pure'] for r in rows))
    k = collections.Counter()
    for r in rows:
        for kind, n in r['kinds'].items():
            k[re.sub(r'[-+]\d+$', '', kind)] += n
    yield 'copies by finding: ' + ', '.join('%s %d' % x for x in k.most_common())
    odd = [r for r in rows if r['returns']]
    n = sum(len(r['returns']) for r in odd)
    void = sum(x.type == 'void' for r in odd for x in r['returns'].values())
    yield 'return types: %d slot%s in %d interface%s where at least %d of %d copies that name the slot (and at least %d copies) give another type than the table%s' % (
        n, 's' * (n != 1), len(odd), 's' * (len(odd) != 1), RET_SHARE[0], RET_SHARE[1], RET_LEAST,
        '; in %d the copies have void, which a caller that drops the result can write for any type' % void if void else '')
    go = [r for r in rows if not taken(r, least)]
    yield 'candidates: %d would be written (%d of them name types that have to come from elsewhere, %d have slots the table lacks), %d have a shared header, %d are unsound, %d have no copy' % (
        len(go), sum(bool(r['needs']) for r in go), sum(bool(r['missing']) for r in go), sum(bool(r['shared']) for r in rows), sum(not r['sound'] for r in rows),
        sum(not r['readable'] for r in rows))


def line(r, least):
    kinds = ' '.join('%s:%d' % x for x in sorted(r['kinds'].items(), key=lambda x: (-x[1], x[0])) if x[0] not in ('args', 'ret', 'const', 'pure', 'unnamed'))
    kinds = ' '.join(filter(None, [kinds, 'ret-table:%d' % len(r['returns']) if r['returns'] else '']))
    return '%-36s %3d slots %4d copies %4d readable %4d consistent %4d ready  %s%s' % (
        r['name'][:36], r['slots'], r['n'], r['readable'], r['consistent'], r['ready'], kinds, '  [%s]' % taken(r, least) if taken(r, least) else '')


# ---------------------------------------------------------------- the outside types

SCOPED = re.compile(r'[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*')
GZTYPES = frozenset('uint32_t int32_t uint16_t uint8_t int16_t int8_t int64_t uint64_t'.split())               # the typedefs of gzcom.h
BUILTIN = WORDS - GZTYPES - {'std'}
PREFIXED = re.compile(r'c(?:I|GZ|RZ|SC4|S3D)[A-Z0-9]')           # names for which `class` is the guess when nothing declares them
# What a header of the compiler or of the library brings: only the names the tables and the copies use. <stddef.h> of cl 13.10
# has intptr_t; the shared headers include these the same way (cGZWin.h: <stddef.h>, <list>, <map>).
PROVIDES = {'stddef.h': 'size_t intptr_t uintptr_t ptrdiff_t', 'windows.h': 'HWND HDC HINSTANCE HMODULE HANDLE HRESULT WPARAM LPARAM LRESULT UINT DWORD BOOL',
            'vector': 'std::vector', 'list': 'std::list', 'map': 'std::map std::multimap', 'set': 'std::set std::multiset', 'deque': 'std::deque',
            'string': 'std::string std::basic_string', 'utility': 'std::pair', 'hash_map': 'std::hash_map std::hash_multimap', 'hash_set': 'std::hash_set'}
SYSTEM = {n: h for h, names in sorted(PROVIDES.items()) for n in names.split()}
# With the flags of the build cl 13.10 has no built-in wchar_t: it is a typedef of these headers (the library's include <stddef.h>)
WCHAR_T = frozenset(PROVIDES) | {'wchar.h', 'stdlib.h', 'stdio.h', 'string.h', 'ctype.h', 'cstddef', 'cwchar', 'cstdlib'}
KEYED = re.compile(r'(?:\btemplate\s*<([^<>{};]*)>\s*)?\b(class|struct|union|enum)\s+(?:__declspec\s*\([^()]*\)\s*)?(\w+)\s*([;{:])')
TYPEDEF = re.compile(r'\btypedef\b[^;{}]*;')
ANY_INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*(["<])([^">\n]+)[">]')
TYPE_MIN, TYPE_SHARE = 2, 0.5                                    # the rule of `struct adopt candidates` (struct_adopt.identical_copies): at least half of at least 2
RULES = ('1', '2', '3', '3v', '3g', '4', '4b', '5', '6')
RULE_TEXT = {'1': 'a shared header defines it: included', '2': 'another candidate of this set defines it: declared, or included where it must be complete',
             '3': 'used through a pointer or reference only: declared with the keyword the sources and headers use',
             '3v': 'passed or returned by value, and the sources know it as a class or struct: declared only, which is enough to declare the slot',
             '3g': 'nothing in the repository declares it: declared with a guessed keyword',
             '4': 'the definition most sources agree on, written as a type header next to the candidates',
             '4b': 'no definition anywhere: written with the type the private copies use in that place',
             '5': 'a nested name: its outer type is included', '6': 'a name of the compiler or the library: its header is included'}
Use = collections.namedtuple('Use', 'value params places')       # places: [(slot, argument or -1 for the result)]
Res = collections.namedtuple('Res', 'name rule kind line evidence guess')       # kind: include, forward, replace or none


def type_uses(t):
    """[(name, by value?, number of template arguments)] of one type of a slot. A name is by value when its type has no * or &
    of its own; the arguments of a template are by value only when the template is; every type of a pointer to function may be
    incomplete."""
    t = t.strip()
    m = re.search(r'\(\s*(?:__\w+\s*)?(?:\w+\s*::\s*)?[*&]+\s*\w*\s*\)\s*\(', t)
    if m:
        d, j = 1, m.end()
        while j < len(t) and d:
            d += (t[j] == '(') - (t[j] == ')')
            j += 1
        return [(n, False, k) for p in [t[:m.start()]] + vslots.split_args(t[m.end():j - 1]) for n, _, k in type_uses(p)]
    flat, n = t, 1
    while n:
        flat, n = re.subn(r'<[^<>]*>', '', flat)
    ref = bool(re.search(r'[*&\[]', flat))
    out, skip = [], 0
    for m in SCOPED.finditer(t):
        if m.start() < skip:
            continue
        w, n, j = m.group(0), 0, m.end()
        if t[j:j + 1] == '<':
            d = 0
            while j < len(t):
                d += (t[j] == '<') - (t[j] == '>')
                j += 1
                if not d:
                    break
            inner = vslots.split_args(t[m.end() + 1:j - 1])
            n, skip = len(inner), j
            out += [(x, v and not ref, k) for a in inner for x, v, k in type_uses(a)]
        if w not in WORDS and not w[0].isdigit():
            out.append((w, not ref, n))
    return out


def uses(name, slots, first=0):
    """{outside name: Use} of the slots from `first` on"""
    out = {}
    for i, s in enumerate(slots):
        for k, t in enumerate(s.args + (s.ret,)) if i >= first else ():
            for w, value, n in type_uses(t):
                if w != name:
                    u = out.setdefault(w, Use(False, 0, []))
                    out[w] = Use(u.value or value, max(u.params, n), u.places + [(i, k if k < len(s.args) else -1)] * ((i, k if k < len(s.args) else -1) not in u.places))
    return out


def arguments(slots, found):
    """{(slot, argument): Ret}: the type most private copies give an argument where it is not the table's, by the rule of returns():
    at least RET_LEAST copies declare the slot under the table's name with as many arguments, and RET_SHARE of them give one type."""
    out = {}
    for i, s in enumerate(slots):
        if s.origin != 'table' or not s.args:
            continue
        mine = [c.table[i] for c in found if c.whole and not c.shared and i < len(c.table) and c.table[i] and method(c.table[i]) == s.method and len(c.table[i].args) == len(s.args)]
        for k, t in enumerate(s.args):
            said, spelt = collections.Counter(), collections.defaultdict(collections.Counter)
            for v in mine:
                a = param(v.args[k])[0]
                said[vslots.kind(a)] += 1
                spelt[vslots.kind(a)][tidy(cxx.bare_text(a))] += 1
            n = sum(said.values())
            kd, most = max(sorted(said.items()), key=lambda x: x[1], default=('', 0))
            if n >= RET_LEAST and most * RET_SHARE[1] >= n * RET_SHARE[0] and kd != vslots.kind(t):
                out[i, k] = Ret(max(sorted(spelt[kd]), key=lambda x: spelt[kd][x]), most, n, t)
    return out


def plain_for(table_type, copy_type, also=lambda w: False):
    """Whether rule 4b may write copy_type where the table has table_type: only words of the language and of gzcom.h (and names
    that `also` accepts: a typedef with a type header), an integer of at most 4 bytes for a type by value (what an enum is to
    a caller), a pointer or reference for a pointer or reference."""
    if any((w not in WORDS or w == 'std') and not also(w) for w in SCOPED.findall(copy_type)) or '(' in copy_type or '<' in copy_type:
        return False
    ref = lambda t: bool(re.search(r'[*&\[]', re.sub(r'<.*>', '', t)))
    if ref(table_type) != ref(copy_type):
        return False
    return ref(copy_type) or not set(copy_type.split()) & {'float', 'double', '__int64', 'int64_t', 'uint64_t', 'void'}


def marks(mask):
    """[(offset, 1 for a typedef or 0 for a class key with a name, match, open braces in front)] of a text without comments and directives"""
    out, last, depth = [], 0, 0
    for at, what, m in sorted([(m.start(), 0, m) for m in KEYED.finditer(mask)] + [(m.start(), 1, m) for m in TYPEDEF.finditer(mask)], key=lambda x: x[:2]):
        depth += mask.count('{', last, at) - mask.count('}', last, at)
        last = at
        out.append((at, what, m, depth))
    return out


class Tree:
    """What the sources and the shared headers declare, read once: per bare name the keywords of its declarations and
    definitions, its definitions at file level as text (for rule 4), and the shared header that defines it (rule 1)."""

    def __init__(self, root=None):
        self.root = root = root or ROOT
        self.decl = collections.defaultdict(list)              # name -> [(path, keyword or 'typedef', defined?, template parameters)]
        self.bodies = collections.defaultdict(list)            # name -> [(path, normal form, start, end)], file level only
        self.shared = {}                                       # name -> (header as it is included, keyword, template parameters, nested names)
        self.system = collections.Counter()                    # <headers> the shared headers include
        self.texts = {}
        for top, shared in ((SRC, False), (INC, True)):
            for d, sub, files in os.walk(os.path.join(root, top)):
                sub.sort()
                if shared and 'stl' in sub:
                    sub.remove('stl')                          # the library, not ours
                for f in sorted(files):
                    if f.lower().endswith('.h' if shared else SOURCES):
                        self.read(os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/'), shared)

    def read(self, path, shared):
        raw = read_file(path, self.root)
        if raw is None:
            return
        code, mask = cxx.clean(raw)
        mask = adopt.PP.sub(lambda m: ' ' * len(m.group(0)), mask)
        for at, what, m, depth in marks(mask):
            if what:
                name = cxx.decl_name(mask[m.start():m.end() - 1])
                if name:
                    self.decl[cxx.bare(name)].append((path, 'typedef', True, 0))
                    if not depth:
                        self.bodies[cxx.bare(name)].append((path, adopt.normal_form(code[m.start():m.end()]), m.start(), m.end()))
                continue
            params, key, name, end = m.groups()
            n = 0 if params is None else len(vslots.split_args(params))
            if end == ';':
                if not re.search(r'\bfriend\s*$', mask[max(0, at - 12):at]):
                    self.decl[cxx.bare(name)].append((path, key, False, n))
                continue
            o = mask.find('{', m.end() - 1)
            if o < 0 or ';' in mask[m.end() - 1:o]:
                continue
            self.decl[cxx.bare(name)].append((path, key, True, n))
            if not depth and not shared:
                q = mask.find(';', cxx.close(mask, o))
                e = q + 1 if q >= 0 and not mask[cxx.close(mask, o):q].strip() else cxx.close(mask, o)
                self.bodies[cxx.bare(name)].append((path, adopt.normal_form(code[at:e]), at, e))
        if not shared:
            return
        inc = path[len(INC) + 1:]
        src = cxx.Source(adopt.one_head(raw.replace('\r\n', '\n')))
        self.system.update(h for q, h in ANY_INCLUDE.findall(src.code) if q == '<')
        for name, (_, text, a, e) in src.types.items():
            if adopt.depth(src.mask, a):
                continue                                       # in a namespace: an include does not bring the bare name
            head = KEYED.search(src.mask, a)
            nested = {cxx.bare(x.group(3)) for x in KEYED.finditer(cxx.clean(text)[1])} | {cxx.decl_name(x.group(0)[:-1]) for x in TYPEDEF.finditer(cxx.clean(text)[1])}
            self.offer(cxx.bare(name), inc, head.group(2) if head and head.start() < e else 'class', len(vslots.split_args(head.group(1))) if head and head.group(1) else 0, nested)
        for name, text in src.decls.items():
            if text.lstrip().startswith('typedef'):
                self.offer(name, inc, 'typedef', 0, set())

    def offer(self, name, inc, key, params, nested):
        """the shared header of a name: one directly in reconstruction/include before one in a folder, the one named after it first"""
        rank = lambda h: (h.count('/'), h.rsplit('/', 1)[-1] != name + '.h', h)
        if name not in self.shared or rank(inc) < rank(self.shared[name][0]):
            self.shared[name] = (inc, key, params, nested)

    def keywords(self, name, paths=None):
        """Counter of class, struct, union, enum and typedef over the declarations and definitions of a name; over `paths` only if given"""
        return collections.Counter(k for p, k, _, _ in self.decl.get(name, ()) if paths is None or p in paths)

    def text(self, path, a, e):
        if path not in self.texts:
            self.texts[path] = (read_file(path, self.root) or '').replace('\r\n', '\n').replace('\r', '\n').replace('\\\n', '  ')
        return self.texts[path][a:e]


def counts(c, words=('class', 'struct', 'union', 'enum', 'typedef')):
    return ', '.join('%s %d' % (w, c[w]) for w in words if c[w])


class Outside:
    """The outside names of the candidates that `write` takes, each settled by one rule (the module text has them), or not."""

    def __init__(self, rows, written, tree, strict=False, forward_shared=False):
        self.rows = {r['name']: r for r in rows}
        self.written, self.tree, self.strict, self.forward_shared = set(written), tree, strict, forward_shared
        self.types = {}                                        # name -> (text of types/<name>.h or None, evidence or why not)
        self.paths = collections.defaultdict(set)              # outside name -> sources with a private copy of an interface that uses it
        self.slots, self.args = {}, {}
        for n in sorted(self.written):
            c = self.rows[n]['candidate']
            mine = [x for x in self.rows[n]['copies']]
            self.slots[n] = [s._replace(ret=c.returns[i].type) if i in c.returns else s for i, s in enumerate(c.slots)]
            self.args[n] = arguments(self.slots[n], [x[0] for x in mine])
            for w in uses(n, self.slots[n], first_slot(n, self.slots[n])):
                self.paths[w.split('::')[0]] |= {x[0].path for x in mine}

    # ---- one name

    def keyword(self, name, params=0):
        """(keyword, evidence, guess?) for a forward declaration, from every declaration and definition in the sources and headers"""
        if name in self.tree.shared and self.tree.shared[name][1] != 'typedef':
            return self.tree.shared[name][1], 'as %s defines it' % self.tree.shared[name][0], False
        c = self.tree.keywords(name)
        cls = {k: c[k] for k in ('class', 'struct', 'union') if c[k]}
        if cls:
            best = max(sorted(cls), key=lambda k: cls[k])
            tie = sorted(cls.values())[-2:] == [cls[best]] * 2 and len(cls) > 1
            return best, ('%s over the sources and headers%s' % (counts(c), ': a tie, class written' * tie) if len(cls) > 1 else 'every declaration says %s (%d)' % (best, cls[best])), tie
        best = 'class' if params or PREFIXED.match(name) else 'struct'
        return best, 'nothing declares it; `%s` is a guess%s' % (best, ' from its prefix' if PREFIXED.match(name) else ''), True

    def scope(self, name, anywhere=True):
        """(Counter of keywords, where counted): in the sources that hold a copy of an interface using the name; for a name used
        by pointer or reference only (anywhere), over all sources and headers when those have none. A name by value has to be
        known where the interface is: `Style` or `Type` is something else in every corner of the tree."""
        near = self.tree.keywords(name, self.paths.get(name, set()))
        return (near, 'in the sources with a copy of the interface') if near or not anywhere else (self.tree.keywords(name), 'over all sources and headers')

    def forward(self, name, params, key):
        return '%s%s %s;' % ('template <%s> ' % ', '.join('class T%d' % (k + 1) for k in range(params)) if params else '', key, name)

    def near(self, name, paths):
        self.paths[name] |= paths
        return True

    def type_header(self, name, seen=()):
        """(text of a type header for the name, evidence) by rule 4, or (None, why not)"""
        if name not in self.types:
            self.types[name] = self._type_header(name, seen)
        return self.types[name]

    def _type_header(self, name, seen):
        near = self.paths.get(name, set())
        found = [b for b in self.tree.bodies.get(name, ()) if b[0] in near]
        by = collections.Counter(b[1] for b in found)
        if not found:
            return None, 'no definition at file level in the sources with a copy of the interface'
        form, most = max(sorted(by.items()), key=lambda x: x[1])
        if len(found) < TYPE_MIN or most < TYPE_SHARE * len(found):
            return None, 'the most common of %d different definitions has %d of %d (needed: at least half of at least %d)' % (len(by), most, len(found), TYPE_MIN)
        path, _, a, e = min(b for b in found if b[1] == form)
        text = cxx.bare_text(self.tree.text(path, a, e)).rstrip()
        mask = cxx.clean(text)[1]
        lines, needs = [], []
        for u in adopt.undefined_names(text, name):
            first = u.split('::')[0]
            if u in GZTYPES:
                lines.append('#include "gzcom.h"')
            elif u in SYSTEM or 'std::' + u in SYSTEM and re.search(r'\busing\s+namespace\s+std\b', mask):
                lines.append('#include <%s>' % SYSTEM.get(u, SYSTEM.get('std::' + u)))
            elif first in self.tree.shared:
                lines.append('#include "%s"' % self.tree.shared[first][0])
            elif '::' not in u and not re.search(r'\b%s\b(?!\s*(?:const\s*)?[*&])' % re.escape(u), mask) and set(self.tree.keywords(u)) & {'class', 'struct', 'union'} \
                    and not set(self.tree.keywords(u)) & {'enum', 'typedef'}:
                lines.append('%s %s;\t// %s' % (self.keyword(u)[0], u, self.keyword(u)[1]))
            elif '::' not in u and u not in seen and self.near(u, near) and self.type_header(u, tuple(seen) + (name,))[0]:
                lines.append('#include "%s.h"' % u)
            else:
                needs.append(u)
        if needs:
            return None, 'its most common definition (%d of %d) uses %s, which nothing here settles' % (most, len(found), ', '.join(needs))
        why = '%d of its %d definitions in the sources with a copy of the interface agree (%d different texts; address suffixes, comments and whitespace aside)' % (most, len(found), len(by))
        head = ['#pragma once', '// %s: candidate type header written by tools/ifaceheaders.py for the candidate interface headers that use the type.' % name,
                '// %s.' % (why[0].upper() + why[1:]), '// Taken from %s. The rule: the most common definition in at least half of at least %d (that of `struct adopt candidates`).' % (path, TYPE_MIN),
                '// Never compiled, not reviewed. It goes where the interface headers go, in a folder types/ next to them.']
        inc = sorted({x for x in lines if x.startswith('#include')}, key=lambda x: (x != '#include "gzcom.h"' and '"' in x, x != '#include "gzcom.h"', x))
        fwd = sorted({x for x in lines if not x.startswith('#include')})
        return '\n'.join(head + inc + [''] + fwd + [''] * bool(fwd) + [text, '']), why

    def typedef(self, iface, name):
        """whether the name is a typedef of an integer that rule 4 writes a type header for"""
        self.paths[name] |= {x[0].path for x in self.rows[iface]['copies']}
        text = self.type_header(name)[0]
        return bool(text and re.search(r'^typedef\s+(?:(?:unsigned|signed|int|long|short|char)\s+)+%s\s*;\s*\Z' % re.escape(name), text, re.M))

    def one(self, iface, name, use):
        """Res of one outside name of one candidate; a text where only rule 4b is left to try: what is known of the name, or ''"""
        tree, first = self.tree, name.split('::')[0]
        ref = not use.value
        if name in SYSTEM:
            h = SYSTEM[name]
            n = tree.system[h]
            return Res(name, '6', 'include', '#include <%s>' % h, '<%s> of the compiler or the library has it (taken as known, not looked up)%s' % (h, '; %d shared header%s include%s <%s>' % (n, 's' * (n != 1), 's' * (n == 1), h) if n else '; no shared header includes it yet'), False)
        if first == 'std':
            return Res(name, '7', 'none', '', 'a name of the library this tool has no header for', False)
        if '::' in name:                                       # rule 5: the outer type has to be complete
            inner = name.split('::')[1]
            if first in tree.shared and inner in tree.shared[first][3]:
                return Res(name, '5', 'include', '#include "%s"' % tree.shared[first][0], 'nested in %s, which %s defines (rule 1)' % (first, tree.shared[first][0]), False)
            text, why = self.type_header(first) if first not in tree.shared and first not in self.written else (None, '')
            if text and re.search(r'\b%s\b' % re.escape(inner), cxx.clean(text)[1]):
                return Res(name, '5', 'include', '#include "types/%s.h"' % first, 'nested in %s: %s (rule 4)' % (first, why), False)
            where = '%s defines %s without it' % (tree.shared[first][0], first) if first in tree.shared else \
                'the candidate %s.h declares no nested type' % first if first in self.written else 'no definition of %s has it: %s' % (first, why)
            return where
        if re.match(r'[A-Z]\d?\Z', name):
            return Res(name, '7', 'none', '', 'the parameter of a template: the table has the interface from a template, and the candidate is written as a class', False)
        if name in tree.shared and not ('/' in tree.shared[name][0] and name in self.written):
            inc, key, params, _ = tree.shared[name]
            plain = key not in ('typedef', 'enum') and not params and not use.params
            if '/' in inc and plain:                           # models/: the class of one lineage of sources, which others define differently
                return Res(name, '1', 'forward', self.forward(name, 0, key), '%s defines it as %s; that header is the model of one group of sources, so it is declared and not included' % (inc, key), False)
            if self.forward_shared and ref and plain:
                return Res(name, '1', 'forward', self.forward(name, 0, key), '%s defines it as %s; declared only, as --forward-shared asks' % (inc, key), False)
            return Res(name, '1', 'include', '#include "%s"' % inc, '%s defines it' % inc, False)
        if name in self.written:
            if use.params:
                return Res(name, '3g', 'forward', self.forward(name, use.params, 'class'),
                           'the table uses it as a template, but %s.h of this set writes a class that is none: the two headers cannot be included together' % name, True)
            if ref:
                return Res(name, '2', 'forward', 'class %s;' % name, '%s.h of this set defines it' % name, False)
            return Res(name, '2', 'include', '#include "%s.h"' % name, '%s.h of this set defines it; by value, so it is included' % name, False)
        near, where = self.scope(name, ref)
        classes, values = near['class'] + near['struct'] + near['union'], near['enum'] + near['typedef']
        if use.params or (ref and classes and classes >= values):
            key, why, guess = self.keyword(name, use.params)
            if guess and not classes and (use.params or not PREFIXED.match(name)) and self.strict:
                return Res(name, '7', 'none', '', 'nothing declares it (and --strict asks for no guess)', False)
            if guess and not classes and not use.params and not PREFIXED.match(name):
                return ''                                      # rule 4b first, then the guess
            if use.params and classes and not any(n for p, k, d, n in tree.decl[name]):
                why += '; never as a template there, the table uses it as one'
            return Res(name, '3g' if guess and not classes else '3', 'forward', self.forward(name, use.params, key), why, guess)
        if not ref or values:
            text, why = self.type_header(name)
            if text:
                return Res(name, '4', 'include', '#include "types/%s.h"' % name, why, False)
            if classes and classes >= values:
                key, kw, guess = self.keyword(name)
                return Res(name, '3v', 'forward', self.forward(name, 0, key), '%s; by value, and no definition to take (%s): a source that calls or implements the slot needs the definition' % (kw, why), guess)
            return '%s %s, and %s' % (counts(near), where, why) if values else ''
        if PREFIXED.match(name):
            key, why, _ = self.keyword(name)
            return Res(name, '3g', 'forward', self.forward(name, 0, key), why, True)
        return ''

    # ---- one candidate

    def solve(self, iface, pure=False):
        """dict of a candidate: slots as written, res [Res by name], args {(slot, argument): Ret} of rule 4b, unresolved names"""
        slots, first = list(self.slots[iface]), first_slot(iface, self.slots[iface])
        res, args, took = {}, {}, {}
        for name, use in sorted(uses(iface, slots, first).items()):
            r = self.one(iface, name, use)
            if isinstance(r, str):                             # rule 4b: every place of the name, or none
                known = r
                votes = {p: self.args[iface].get(p) for p in use.places}
                fits = lambda v: plain_for(v.table, v.type, lambda w: w in SYSTEM or self.typedef(iface, w))
                ok = all(k >= 0 and v and fits(v) for (i, k), v in votes.items())
                if ok:
                    took[name] = votes
                    said = sorted({v.type for v in votes.values()})
                    r = Res(name, '4b', 'replace', '', (known or 'no definition') + '; the private copies write %s there (%s)' % (
                        ' or '.join(said), ', '.join('slot %d argument %d: %d of %d' % (i, k + 1, v.count, v.of) for (i, k), v in sorted(votes.items()))), False)
                elif any(k >= 0 and v and not fits(v) for (i, k), v in votes.items()):
                    # the copies agree on a type there that is no plain one (a pointer to function, a template): a class of
                    # that name, declared on a guess, would give a slot that no implementing class overrides
                    r = Res(name, '7', 'none', '', (known or 'nothing declares it') + '; the private copies write %s there, which a guessed declaration would not fit (%s)' % (
                        ' or '.join(sorted({v.type for (i, k), v in votes.items() if k >= 0 and v and not fits(v)})),
                        ', '.join('slot %d argument %d: %d of %d' % (i, k + 1, v.count, v.of) for (i, k), v in sorted(votes.items()) if k >= 0 and v and not fits(v))), False)
                elif not use.value and not self.strict and not known:
                    key, why, _ = self.keyword(name)
                    r = Res(name, '3g', 'forward', self.forward(name, 0, key), why, True)
                else:
                    lack = ['slot %d %s' % (i, 'result' if k < 0 else 'argument %d' % (k + 1)) for (i, k), v in sorted(votes.items()) if not (k >= 0 and v and fits(v))]
                    r = Res(name, '7', 'none', '', (known or 'nothing declares it') + '%s, and fewer than %d private copies, or less than %d in %d of them, give a plain type for %s' % (
                        ' (by value: it cannot be declared only)' if use.value else '', RET_LEAST, RET_SHARE[0], RET_SHARE[1], ', '.join(lack[:4]) + (' ...' if len(lack) > 4 else '')), False)
            res[name] = r
        for name in sorted(took):                              # a place two names share is written only when both are settled so
            for p, v in took[name].items():
                args[p] = v
        new = list(slots)
        for (i, k), v in args.items():
            new[i] = new[i]._replace(args=new[i].args[:k] + (v.type,) + new[i].args[k + 1:])
        left = uses(iface, new, first)
        for name in sorted(set(left) - set(res)):              # a typedef the copies write: settled like any other name
            res[name] = self.one(iface, name, left[name])
        clash = {i for i, s in enumerate(new) for j, t in enumerate(new) if i != j and s.method == t.method and kinds(s.args) == kinds(t.args) and s.const == t.const}
        for name in sorted(took):
            bad = name in left or any(i in clash for i, _ in took[name])
            if bad:
                for p in took[name]:
                    args.pop(p, None)
                res[name] = Res(name, '7', 'none', '', 'the type of the copies would make two overloads one' if name not in left else 'it stands in a place together with a name that is not settled', False)
        for (i, k), v in args.items():
            slots[i] = slots[i]._replace(args=slots[i].args[:k] + (v.type,) + slots[i].args[k + 1:])
        return dict(slots=slots, res=[res[n] for n in sorted(res)], args=args, unresolved=[n for n in sorted(res) if res[n].kind == 'none'])


def first_slot(name, slots):
    return 3 if name != 'cIGZUnknown' and all(i < len(slots) and slots[i].method == m for i, m in enumerate(UNKNOWN)) else 0


def prelude(res):
    """the lines between `#include "gzcom.h"` and the class: includes, then declarations, each with its rule and evidence"""
    by = collections.defaultdict(list)
    for r in res:
        if r.kind in ('include', 'forward'):
            by[r.kind, r.line].append(r)
    order = lambda x: (x[0] != 'include', '<' not in x[1], 'types/' in x[1], x[1])
    out, last = [], 'include'
    for kind, text in sorted(by, key=order):
        rs = by[kind, text]
        if last == 'include' and kind == 'forward':
            out.append('')
        last = kind
        if text == '#include "gzcom.h"':
            continue
        if len({(r.rule, r.evidence.replace(r.name, '')) for r in rs}) == 1:
            out.append('%s\t// %srule %s%s: %s' % (text, '%s, ' % ', '.join(r.name for r in rs) if kind == 'include' else '', rs[0].rule, ', a guess' * rs[0].guess,
                                                  rs[0].evidence if len(rs) == 1 else re.sub(r'\b%s\b' % re.escape(rs[0].name), 'each', rs[0].evidence)))
        else:
            out.append('%s\t// %s' % (text, '; '.join('%s, rule %s%s: %s' % (r.name, r.rule, ', a guess' * r.guess, r.evidence) for r in rs)))
    return out


def render_final(cand, sol, pure=False, found=()):
    """The candidate with its outside types settled as far as they are. Every guess is a comment on its line."""
    name, slots = cand.name, sol['slots']
    first = first_slot(name, slots)
    n = collections.Counter(r.rule for r in sol['res'] if r.kind != 'none')
    out = ['#pragma once',
           '// %s: candidate written by tools/ifaceheaders.py from work/gx/classtables/interfaces.tsv; not compiled, not reviewed.' % name,
           '// Slot order and types as in gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll); cl lays out each group of overloads in reverse.']
    out += ['// ' + x for x in cand.notes.split('\n') if x]
    if sol['res']:
        how = ', '.join('rule %s: %d' % (k, n[k]) for k in RULES if n[k])
        if sol['unresolved']:
            out.append('// NOT SELF-CONTAINED: nothing in the repository settles %s.' % ', '.join(sol['unresolved']))
            out += ['//   %s: %s' % (r.name, r.evidence) for r in sol['res'] if r.kind == 'none']
            out += ['// The other outside types are declared or included below (%s).' % how] * bool(how)
        else:
            out.append('// Outside types: %d, each declared or included below (%s). The names resolve in order by the tool\'s own reading; that is no compile.' % (len(sol['res']), how))
        guesses = [r.name for r in sol['res'] if r.guess]
        out += ['// Guessed keywords (nothing declares the name, or the declarations are split): %s.' % ', '.join(guesses)] * bool(guesses)
    out += ['#include "gzcom.h"'] + prelude(sol['res'])
    out += [''] + ['class %s%s' % (name, ' : public cIGZUnknown' if first else ''), '{', 'public:']
    out += body(name, slots, names_of(slots, found), pure, cand.returns, sol['args'], first)
    return '\n'.join(out + ['};', ''])


def solve(rows, least=0.8, least_copies=1, root=None, pure=False, strict=False, forward_shared=False, tree=None):
    """Settle the outside types of every candidate that `write` takes: row['out'] gets text (the header as written), res, args,
    unresolved, own (self-contained by the tool's reckoning: every name settled, and so is every candidate and type header it
    includes) and types {name: text of types/<name>.h}. A final text that the scanner does not lay out as the slots say is
    given up for the candidate as it was (out['fallback'])."""
    go = [r for r in rows if not taken(r, least, least_copies)]
    o = Outside(rows, [r['name'] for r in go], tree or Tree(root), strict, forward_shared)
    for r in go:
        c, sol = r['candidate'], o.solve(r['name'], pure)
        mine = [x[0] for x in r['copies']]
        text = render_final(c, sol, pure, mine)
        view = vslots.View(c.path, lambda p: text if p == c.path else read_file(p, root), {})
        src = view.files[0]
        back = view.layout(src, c.name)[0] if c.name in src.types else []
        want = sol['slots']
        sol['fallback'] = len(back) != len(want) or any(not v or method(v) != s.method or kinds(v.args) != kinds(tuple(map(spaced, s.args))) for v, s in zip(back, want))
        if sol['fallback']:
            sol.update(res=[Res(x.name, '7', 'none', '', 'given up: the scanner did not lay the settled header out as the table says', False) for x in sol['res']], args={})
            sol['unresolved'] = [x.name for x in sol['res']]
            text = c.text
        sol['text'] = text
        sol['types'] = {}
        r['out'] = sol
    for r in go:                                               # the type headers each one includes, and those include
        todo = [x.line for x in r['out']['res'] if x.kind == 'include']
        while todo:
            m = re.match(r'#include "(?:types/)?(\w+)\.h"', todo.pop())
            t = m and m.group(1) not in r['out']['types'] and o.types.get(m.group(1), (None,))[0]
            if t:
                r['out']['types'][m.group(1)] = t
                todo += re.findall(r'(?m)^#include "\w+\.h"', t)
    by = {r['name']: r['out'] for r in go}

    def own(name, seen=()):
        sol = by[name]
        if sol['unresolved'] or name in seen:
            return not sol['unresolved']
        return all(own(m.group(1), seen + (name,)) for x in sol['res'] if x.kind == 'include' for m in [re.match(r'#include "(\w+)\.h"', x.line)] if m and m.group(1) in by)
    for r in go:
        r['out']['own'] = own(r['name'])
    # the reading in order has the last word: a header whose names do not resolve is not self-contained, and says why
    said = "The names resolve in order by the tool's own reading; that is no compile."
    ready = [r for r in go if 'candidate' in r and 'consistent' in r]
    checked = check_written([r['name'] for r in ready if r['out']['own']], files(ready).get, root)
    for r in ready:
        bad = checked.get(r['name'])
        if bad:
            why = 'NOT SELF-CONTAINED: ' + '; '.join(sorted({'%s(%d): %s' % x for x in bad}))
            sol = r['out']
            sol.update(own=False, order=bad)
            sol['text'] = sol['text'].replace(said, why, 1) if said in sol['text'] else sol['text'].replace('#include "gzcom.h"', '// %s\n#include "gzcom.h"' % why, 1)
    return o


# ---------------------------------------------------------------- names resolve in order

def in_order(start, read, shared):
    """Whether every type name a written header uses is declared before its use, the files it includes read in order:
    [(file, line, what is wrong)], empty when the names resolve. This is no compile. read(path) gives a file of the written
    set (path relative to its folder), shared(path) one of reconstruction/include. A shared header is trusted: all its names
    count, unchecked, except that it may not use wchar_t before a header that declares it. A header of the compiler or library counts for the names of PROVIDES. In the written files each slot's
    types and each type header's names are looked up at their place; by value a class may be declared only (that is the
    language), a template has to be used as one, and a name cannot be a typedef here and a class there."""
    known, seen, bad = {}, set(), []

    def declare(name, kind, params, where):
        old = known.get(name)
        if old and ((old[0] == 'typedef') != (kind == 'typedef') or (old[0] == 'enum') != (kind == 'enum') or old[1] != params) and '::' not in name:
            bad.append(where + ('%s is %s here and %s in %s' % (name, describe(kind, params), describe(*old[:2]), old[2]),))
        known.setdefault(name, (kind, params, where[0]))

    def describe(kind, params):
        return ('a template %s' % kind if params else 'a typedef' if kind == 'typedef' else 'a%s %s' % ('n' * (kind == 'enum'), kind))

    def trusted(path):
        if ('s', path) in seen:
            return
        seen.add(('s', path))
        text = shared(path)
        if text is None:
            return
        src = cxx.Source(adopt.one_head(text.replace('\r\n', '\n')))
        for q, inc in ANY_INCLUDE.findall(src.code):
            if q == '<':
                for n in PROVIDES.get(inc, '').split():
                    declare(n, 'typedef', 0, (path, 0))
                if inc in WCHAR_T:
                    known.setdefault('wchar_t', ('typedef', 0, path))
            else:
                here = os.path.normpath(os.path.join(os.path.dirname(path), inc)).replace(os.sep, '/')
                trusted(here if shared(here) is not None else inc)
        mask = adopt.PP.sub(lambda m: ' ' * len(m.group(0)), src.mask)
        for at, what, m, depth in marks(mask):
            if depth:
                continue
            if what:
                if cxx.decl_name(m.group(0)[:-1]):
                    declare(cxx.decl_name(m.group(0)[:-1]), 'typedef', 0, (path, 0))
            else:
                declare(cxx.bare(m.group(3)), m.group(2), len(vslots.split_args(m.group(1))) if m.group(1) else 0, (path, 0))
        for name, (_, body_, a, e) in src.types.items():
            inner = cxx.clean(body_)[1]
            for n in {cxx.bare(x.group(3)) for x in KEYED.finditer(inner)} | {cxx.decl_name(x.group(0)[:-1]) for x in TYPEDEF.finditer(inner)}:
                declare('%s::%s' % (cxx.bare(name), n), 'typedef', 0, (path, 0))

        # the one thing a trusted header is asked: wchar_t, which reads like a keyword and is none for this compiler
        m = re.search(r'\bwchar_t\b', mask)
        if m and 'wchar_t' not in known:
            bad.append((path, mask.count('\n', 0, m.start()) + 1, 'the shared header uses wchar_t, and nothing read before it declares it (<stddef.h> does)'))
            known['wchar_t'] = ('typedef', 0, path)

    def look(name, params, where, own=''):
        if name in BUILTIN or name == own:
            return
        k = known.get(name)
        if not k:
            bad.append(where + ('%s is not declared before it is used' % name,))
        elif bool(k[1]) != bool(params) and '::' not in name and k[0] != 'typedef':
            bad.append(where + ('%s is %s and is used %s' % (name, describe(*k[:2]), 'as a template' if params else 'without arguments'),))

    def written(path):
        if ('w', path) in seen:
            return
        seen.add(('w', path))
        text = read(path)
        src = cxx.Source(text)
        line = lambda at: src.raw.count('\n', 0, at) + 1
        nopp = adopt.PP.sub(lambda m: ' ' * len(m.group(0)), src.mask)
        events = [(m.start(), 'include', m) for m in ANY_INCLUDE.finditer(src.code)]
        events += [(a, kind, (a, b, e)) for kind, a, b, e in cxx.items(nopp) if kind in ('type', 'decl')]
        for at, kind, x in sorted(events, key=lambda v: v[0]):
            where = (path, line(at))
            if kind == 'include':
                q, inc = x.groups()
                here = os.path.normpath(os.path.join(os.path.dirname(path), inc)).replace(os.sep, '/')
                if q == '<':
                    for n in PROVIDES.get(inc, '').split():
                        declare(n, 'typedef', 0, where)
                    if inc in WCHAR_T:
                        known.setdefault('wchar_t', ('typedef', 0, path))
                elif read(here) is not None:
                    written(here)
                elif read(inc) is not None:
                    written(inc)
                elif shared(inc) is not None:
                    trusted(inc)
                else:
                    bad.append(where + ('"%s" is neither in the written set nor in %s' % (inc, INC),))
                continue
            a, b, e = x
            head = KEYED.match(nopp, a)
            if kind == 'decl' and head and head.group(4) == ';':
                declare(head.group(3), head.group(2), len(vslots.split_args(head.group(1))) if head.group(1) else 0, where)
            elif kind == 'decl':
                name = cxx.decl_name(nopp[a:e - 1])
                for u in adopt.undefined_names(src.code[a:e], name):
                    look(u, 0, where)
                declare(name, 'typedef', 0, where)
            else:
                name = head.group(3) if head else ''
                if not name:
                    bad.append(where + ('a definition this check cannot read',))
                    continue
                params = len(vslots.split_args(head.group(1))) if head.group(1) else 0
                declare(name, head.group(2), params, where)
                if name in src.types and 'virtual' in src.types[name][1]:
                    for base in re.findall(r'\w+', re.sub(r'\b(?:public|private|protected|virtual)\b', ' ', src.types[name][0])):
                        look(base, 0, where)
                    slots = vslots.virtuals(src, name)
                    at = [line(a + m.start()) for m in re.finditer(r'\bvirtual\b', src.mask[a:e])]
                    for k, v in enumerate(slots):
                        v = v._replace(line=at[k]) if len(at) == len(slots) else v
                        for t in ([plain_ret(v.ret)] if v.name[0] != '~' else []) + [param(arg)[0] for arg in v.args]:
                            for u, _, n in type_uses(tidy(t)):
                                look(u, n, (path, v.line), name)
                else:
                    for u in adopt.undefined_names(src.code[a:e], name):
                        look(u, 0, where)
                    for m in KEYED.finditer(cxx.clean(src.types.get(name, ('', ''))[1])[1]):
                        declare('%s::%s' % (name, m.group(3)), 'typedef', 0, where)
    if read(start) is None:
        return [(start, 0, 'not written')]
    written(start)
    return bad


def check_written(names, read, root=None):
    """{name: problems of in_order} for the headers <name>.h of a written set"""
    memo = {}

    def shared(path):
        if path not in memo:
            memo[path] = read_file('%s/%s' % (INC, path), root)
        return memo[path]
    return {n: in_order(n + '.h', read, shared) for n in names}


def files(rows, only_own=False):
    """{path in the folder: text} of everything `write` puts there: the candidates and the type headers they include. With only_own,
    those that are self-contained by the tool's reckoning."""
    out = {}
    for r in rows:
        sol = r.get('out')
        if sol and (sol['own'] or not only_own):
            c = r['candidate']
            out[r['name'] + '.h'] = sol['text'].replace(c.note, '%s %d of %d readable copies are consistent with it, %d also in every name.' % (c.note, r['consistent'], r['readable'], r['ready']))
            for n, t in sol['types'].items():
                out['types/%s.h' % n] = t
    return out


def outside_totals(rows, checked):
    go = [r for r in rows if r.get('out')]
    own = [r for r in go if r['out']['own']]
    n = collections.Counter(x.rule for r in go for x in r['out']['res'] if x.kind != 'none')
    yield 'outside types: %d of %d candidates are self-contained by the tool\'s reckoning (%d name no outside type at all); %d are not' % (
        len(own), len(go), sum(not r['out']['res'] for r in go), len(go) - len(own))
    yield 'names resolve in order (the tool\'s own reading of each header and what it includes, no compile): %d of %d' % (sum(not checked[r['name']] for r in go), len(go))
    yield 'names settled, by rule: ' + (', '.join('%s: %d' % (k, n[k]) for k in RULES if n[k]) or 'none')
    for k in RULES:
        if n[k]:
            yield '    rule %-2s %s' % (k, RULE_TEXT[k])
    guess = [r for r in own if any(x.guess for x in r['out']['res'])]
    yield 'guesses: %d of the %d self-contained candidates declare a name with a guessed keyword (rule 3g, or split declarations); each says so on the line' % (len(guess), len(own))
    yield 'type headers (rule 4): %d' % len({t for r in go for t in r['out']['types']})
    left = collections.Counter(x for r in go for x in r['out']['unresolved'])
    if left:
        yield 'not settled, by the number of candidates a name keeps from being self-contained: ' + ', '.join('%s %d' % x for x in sorted(left.items(), key=lambda x: (-x[1], x[0]))[:30]) + (
            ' ... %d names in all' % len(left) if len(left) > 30 else '')


def inside(path, folder):
    path, folder = os.path.normcase(os.path.realpath(path)), os.path.normcase(os.path.realpath(folder))
    return path == folder or path.startswith(folder + os.sep)


def write(folder, rows, least, least_copies=1, root=None, only_own=False, **how):
    """[names written]: the candidates with their outside types settled (solve), and the type headers they include under types/.
    With only_own, only the candidates that are self-contained by the tool's reckoning."""
    if inside(folder, os.path.join(root or ROOT, 'reconstruction')):
        raise SystemExit('ifaces: %s is inside reconstruction/. Candidates are not reviewed: write them elsewhere (.local/ifaces) and place a header yourself' % folder)
    go = [r for r in rows if not taken(r, least, least_copies)]
    if any('out' not in r for r in go):
        solve(rows, least, least_copies, root, **how)
    out = files(go, only_own)
    os.makedirs(folder, exist_ok=True)
    for path, text in sorted(out.items()):
        os.makedirs(os.path.dirname(os.path.join(folder, path)), exist_ok=True)
        with open(os.path.join(folder, path), 'w', encoding='utf-8', newline='\n') as f:
            f.write(text)
    return [r['name'] for r in go if r['name'] + '.h' in out]


def read_in(folder):
    def read(path):
        try:
            with open(os.path.join(folder, path), encoding='utf-8', newline='') as f:
                return f.read()
        except OSError:
            return None
    return read


def outside_line(r):
    """what `plan` says about the outside types of a candidate that would be written"""
    sol = r['out']
    n = collections.Counter(x.rule for x in sol['res'] if x.kind != 'none')
    how = ' '.join('%s:%d' % (k, n[k]) for k in RULES if n[k])
    return '    outside types: %s%s%s' % ('self-contained' if sol['own'] else 'NOT self-contained', ', by rule %s' % how if how else ', none used' if not sol['res'] else '',
                                        '; not settled: %s' % ', '.join(sol['unresolved']) if sol['unresolved'] else
                                        '; ' + '; '.join(sorted({'%s(%d): %s' % x for x in sol['order']})) if sol.get('order') else '; includes a candidate that is not' if not sol['own'] else '')


def main(argv):
    ap = argparse.ArgumentParser(prog='ifaces', description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='command', required=True)
    for name in ('plan', 'show', 'write'):
        p = sub.add_parser(name)
        if name == 'write':
            p.add_argument('folder')
            p.add_argument('--self-contained', action='store_true', help='only the candidates whose outside types are all settled')
        p.add_argument('--min-copies', type=int, default=1)
        p.add_argument('names', nargs='+' if name == 'show' else '*')
        p.add_argument('--min', type=float, default=0.8, help='share of the readable copies that must be consistent')
        p.add_argument('--pure', action='store_true', help='write `= 0`')
        p.add_argument('--strict', action='store_true', help='no guessed declaration for a name that nothing declares, unless it starts cI, cGZ, cRZ, cSC4 or cS3D')
        p.add_argument('--forward-shared', action='store_true', help='declare a class of a shared header that is used by pointer or reference only, in place of including the header')
        p.add_argument('--out', help='plan: all rows as a table')
        p.add_argument('--program', action='store_true', help='plan: also compare the bytes each slot pops in work/reference.exe (needs capstone)')
    a = ap.parse_args(argv)
    every = survey(None, a.pure)                               # all of them: a candidate may declare or include another
    solve(every, a.min, a.min_copies, pure=a.pure, strict=a.strict, forward_shared=a.forward_shared)
    rows = [r for r in every if not a.names or r['name'] in a.names]
    missing = sorted(set(a.names) - {r['name'] for r in rows})
    if missing:
        print('not an interface of %s: %s' % (TABLE, ' '.join(missing)))
    go = [r for r in rows if 'out' in r]
    if a.command == 'plan':
        memory = files([r for r in every if 'out' in r])
        checked = check_written([r['name'] for r in go], memory.get)
        for r in sorted(rows, key=lambda r: (-r['n'], r['name'])):
            if r['n'] or a.names:
                print(line(r, a.min))
                for t in findings(r):
                    print('    return type, ' + t)
                if 'out' in r:
                    print(outside_line(r))
        print('\n'.join(totals(rows, a.min)))
        print('\n'.join(outside_totals(rows, checked)))
        if a.program:
            prog = vslots.Program(ROOT)
            if not prog.md:
                print('program: work/reference.exe or capstone is missing, nothing compared')
            for r in rows if prog.md else ():
                n, seen, bad = program(r['candidate'], prog)
                if bad or a.names:
                    print('program: %-36s %d vtables, %d slots compared%s' % (r['name'], n, seen, ''.join('; slot %d declares %d bytes, pops %d' % b for b in bad[:6])))
        if a.out:
            with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
                f.write('interface\tslots\tnot_in_table\tneeds_types\tcopies\treadable\tconsistent\tready\tpure\tagree\tdiffer\tfindings\tshared\tnot_written\treturn_types'
                        '\tself_contained\tnames_resolve_in_order\toutside_by_rule\tnot_settled\n')
                for r in rows:
                    sol = r.get('out')
                    n = collections.Counter(x.rule for x in sol['res'] if x.kind != 'none') if sol else {}
                    f.write('\t'.join(map(str, [r['name'], r['slots'], r['missing'], r['needs'], r['n'], r['readable'], r['consistent'], r['ready'], r['pure'], r['agree'], r['differ'],
                                                ' '.join('%s:%d' % x for x in sorted(r['kinds'].items())), r['shared'], taken(r, a.min, a.min_copies), '; '.join(findings(r)),
                                                ('yes' if sol['own'] else 'no') if sol else '', ('yes' if not checked[r['name']] else 'no') if sol else '',
                                                ' '.join('%s:%d' % (k, n[k]) for k in RULES if n.get(k)), ' '.join(sol['unresolved']) if sol else ''])) + '\n')
            print('all rows: %s' % a.out)
        print('Nothing was compiled. Next: `ifaces write .local/ifaces`, review a header, place it in %s, then `./sc4 struct adopt run <header>`.' % INC)
    elif a.command == 'show':
        memory = files([r for r in every if 'out' in r])
        for r in rows:
            sol = r.get('out')
            print(memory[r['name'] + '.h'] if sol else r['candidate'].text)
            print(line(r, a.min))
            if sol:
                print(outside_line(r).strip())
                for x in sol['res']:
                    print('  %-40s %-18s %s' % (x.name, 'not settled' if x.kind == 'none' else 'rule %s%s' % (x.rule, ', guess' * x.guess), x.evidence))
                    if x.kind in ('include', 'forward'):
                        print('  %-40s     %s' % ('', x.line))
                for n in sorted(sol['types']):
                    print('  type header types/%s.h:' % n)
                    print(''.join('      %s\n' % t for t in sol['types'][n].split('\n')).rstrip('\n'))
                for f, l, w in check_written([r['name']], memory.get)[r['name']]:
                    print('  names do not resolve in order: %s line %d: %s' % (f, l, w))
            for t in findings(r):
                print('  return type, %s: written as the copies have it' % t)
            for k, i, w in [x for x in r.get('shared_findings', ()) if x[0] in LAYOUT + ('invented',)]:
                print('  %s  %-8s slot %d: %s' % (r['shared'].split()[0], k, i, w))
            for c, res, v in r['copies']:
                hard = [x for x in res if x[0] in LAYOUT + ('invented',)]
                if v != 'ready':
                    print('  %s %s: %s' % (c.path, c.cls, v))
                for k, i, w in hard[:8]:
                    print('      %-8s slot %d: %s' % (k, i, w))
                if len(hard) > 8:
                    print('      ... %d in all' % len(hard))
    else:
        done = write(a.folder, rows, a.min, a.min_copies, only_own=a.self_contained)
        types = sorted({t for r in rows if r['name'] in done for t in r['out']['types']})
        print('%d candidates written to %s%s, %d type headers to %s, %d left out:' % (
            len(done), a.folder, ' (only the self-contained ones)' if a.self_contained else '', len(types), os.path.join(a.folder, 'types'), len(rows) - len(done)))
        why = collections.Counter(re.sub(r'\(.*|\d+ of \d+.*', '', taken(r, a.min, a.min_copies)).strip() or 'below the share' for r in rows if taken(r, a.min, a.min_copies))
        why['not self-contained'] = len(go) - len(done)
        for w, n in why.most_common():
            if n:
                print('  %4d %s' % (n, w))
        checked = check_written(done, read_in(a.folder))
        print('self-contained by the tool\'s reckoning: %d of the %d written. Names resolve in order, read back from %s: %d of %d.' % (
            sum(r['out']['own'] for r in go if r['name'] in done), len(done), a.folder, sum(not checked[n] for n in done), len(done)))
        for n in done:
            own = next(r['out']['own'] for r in go if r['name'] == n)
            if own and checked[n]:
                print('  %s: reckoned self-contained, but %s line %d: %s' % ((n,) + checked[n][0]))
        other = sorted(f for f in os.listdir(a.folder) if f.endswith('.h') and f[:-2] not in done)
        if other:
            print('%s holds %d other headers from an earlier run (%s%s): they are not part of this set' % (a.folder, len(other), ', '.join(other[:4]), ' ...' if len(other) > 4 else ''))
        print('Nothing was compiled. Review a header, place it in %s yourself (with types/ if it includes one), then `./sc4 struct adopt run <header>`.' % INC)
    return 0 if rows else 6


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
