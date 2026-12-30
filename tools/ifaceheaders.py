"""ifaceheaders: one candidate header per interface, from the class tables, checked against every private copy.

    ifaces plan [NAME ...] [--min 0.8] [--out F.tsv]     per interface: copies, copies that fit the candidate, kinds of conflict
    ifaces show NAME [--pure]                            the candidate and what each copy says against it
    ifaces write DIR [NAME ...] [--min 0.8] [--pure]     candidates of interfaces whose copies fit, into DIR (never reconstruction/)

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


def returns(slots, found):
    """{slot: Ret} for the slots where the private copies give another return type than the table. The rule: at least RET_LEAST
    copies declare the slot under the table's name, and at least RET_SHARE of those give one and the same type that is not
    the table's (types are compared as vslots.kind reads them, so int and int32_t are one). `void Name()` where the table has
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
            said[vslots.kind(ret)] += 1
            spelt[vslots.kind(ret)][tidy(cxx.bare_text(ret))] += 1
        n = sum(said.values())
        k, most = max(sorted(said.items()), key=lambda x: x[1], default=('', 0))
        if k == vslots.kind('void') and most != n:     # a copy that drops the result can say void for any type: only when all do
            continue
        if n >= RET_LEAST and most * RET_SHARE[1] >= n * RET_SHARE[0] and k != vslots.kind(s.ret):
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
    i = first
    while i < len(slots):
        j = i
        while j + 1 < len(slots) and slots[j + 1].method == slots[i].method:
            j += 1
        for k in range(j, i - 1, -1):
            why = {'copies': '; not in the table, as the private copies declare it', 'filler': '; not in the table'}.get(slots[k].origin, '')
            if k in rets:
                why += '; %s in %d of %d private copies, the table has %s' % (rets[k].type, rets[k].count, rets[k].of, rets[k].table or 'none')
            out.append('\t%s\t// slot %d%s' % (declaration(name, slots[k], params.get(k, ()), pure), k, why))
        i = j + 1
    return '\n'.join(out + ['};', ''])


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
        self.text = render(name, self.slots, names_of(self.slots, mine), pure, self.note + more, self.returns)
        self.view = vslots.View(self.path, lambda p: self.text if p == self.path else read_file(p, root), {})
        src = self.view.files[0]
        back = self.view.layout(src, name)[0] if name in src.types else []
        self.wrong = [i for i, s in enumerate(self.slots) if i >= len(back) or not back[i] or method(back[i]) != s.method or kinds(back[i].args) != kinds(s.args)]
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


def inside(path, folder):
    path, folder = os.path.normcase(os.path.realpath(path)), os.path.normcase(os.path.realpath(folder))
    return path == folder or path.startswith(folder + os.sep)


def write(folder, rows, least, least_copies=1, root=None):
    """[names written]"""
    if inside(folder, os.path.join(root or ROOT, 'reconstruction')):
        raise SystemExit('ifaces: %s is inside reconstruction/. Candidates are not reviewed: write them elsewhere (.local/ifaces) and place a header yourself' % folder)
    done = []
    os.makedirs(folder, exist_ok=True)
    for r in rows:
        if not taken(r, least, least_copies):
            c = r['candidate']
            text = c.text.replace(c.note, '%s %d of %d readable copies are consistent with it, %d also in every name.' % (c.note, r['consistent'], r['readable'], r['ready']))
            with open(os.path.join(folder, r['name'] + '.h'), 'w', encoding='utf-8', newline='\n') as f:
                f.write(text)
            done.append(r['name'])
    return done


def main(argv):
    ap = argparse.ArgumentParser(prog='ifaces', description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='command', required=True)
    for name in ('plan', 'show', 'write'):
        p = sub.add_parser(name)
        if name == 'write':
            p.add_argument('folder')
            p.add_argument('--min-copies', type=int, default=1)
        p.add_argument('names', nargs='+' if name == 'show' else '*')
        p.add_argument('--min', type=float, default=0.8, help='share of the readable copies that must be consistent')
        p.add_argument('--pure', action='store_true', help='write `= 0`')
        p.add_argument('--out', help='plan: all rows as a table')
        p.add_argument('--program', action='store_true', help='plan: also compare the bytes each slot pops in work/reference.exe (needs capstone)')
    a = ap.parse_args(argv)
    rows = survey(set(a.names), a.pure)
    missing = sorted(set(a.names) - {r['name'] for r in rows})
    if missing:
        print('not an interface of %s: %s' % (TABLE, ' '.join(missing)))
    if a.command == 'plan':
        for r in sorted(rows, key=lambda r: (-r['n'], r['name'])):
            if r['n'] or a.names:
                print(line(r, a.min))
                for t in findings(r):
                    print('    return type, ' + t)
        print('\n'.join(totals(rows, a.min)))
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
                f.write('interface\tslots\tnot_in_table\tneeds_types\tcopies\treadable\tconsistent\tready\tpure\tagree\tdiffer\tfindings\tshared\tnot_written\treturn_types\n')
                for r in rows:
                    f.write('\t'.join(map(str, [r['name'], r['slots'], r['missing'], r['needs'], r['n'], r['readable'], r['consistent'], r['ready'], r['pure'], r['agree'], r['differ'],
                                                ' '.join('%s:%d' % x for x in sorted(r['kinds'].items())), r['shared'], taken(r, a.min), '; '.join(findings(r))])) + '\n')
            print('all rows: %s' % a.out)
        print('Nothing was compiled. Next: `ifaces write .local/ifaces`, review a header, place it in %s, then `./sc4 struct adopt run <header>`.' % INC)
    elif a.command == 'show':
        for r in rows:
            print(r['candidate'].text)
            print(line(r, a.min))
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
        done = write(a.folder, rows, a.min, a.min_copies)
        print('%d candidates written to %s, %d left out:' % (len(done), a.folder, len(rows) - len(done)))
        why = collections.Counter(re.sub(r'\(.*|\d+ of \d+.*', '', taken(r, a.min, a.min_copies)).strip() or 'below the share' for r in rows if taken(r, a.min, a.min_copies))
        for w, n in why.most_common():
            print('  %4d %s' % (n, w))
        print('Nothing was compiled. Review a header, place it in %s yourself, then `./sc4 struct adopt run <header>`.' % INC)
    return 0 if rows else 6


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
