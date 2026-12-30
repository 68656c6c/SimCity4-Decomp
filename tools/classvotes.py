"""classvotes: which real class a private class is, from the addresses of its methods.

    classvotes build [--out F]           reconstruction/symbols.txt + work/gx/winmac.tsv -> work/gx/classvotes.tsv
    classvotes show <name> [name ...]    rows of a private class, or all private classes that vote for a real one

reconstruction/symbols.txt binds the linker names of our sources to addresses, and one address is declared as a method of
differently named classes in different sources (`AStr::AStr`, `G225T::G225T`, `cRZString_0046AEC0::cRZString_0046AEC0`).
work/gx/winmac.tsv pairs addresses with the `Class::method` of the Mac build. Every paired address at which a private class
declares a method is one vote: this class is used as that real class.

Three things a vote does not say, and what is done about each:

  folded bodies   The linker kept one copy of equal code, so one address serves unrelated classes. Not counted: QueryInterface,
                  AddRef and Release (every class has its own, mostly with the same few bytes), operator new and delete, and
                  every address that the class tables (fnslots.tsv) show in the vtables of two classes that are not base and
                  descendant of each other. That is read from the program, not guessed from how many classes share an address:
                  a constructor of cRZString is declared in 81 private classes, and they are all strings.
  base classes    A method of the base called on a derived object votes for the base. Votes for a class and for its bases
                  (class tables) are added up for the most derived one. A private class that carries the name of a real class
                  is never given another one: it is `base` when everything it votes for is a base of its name, else `other`.
                  For a class with a made-up name the limit stays: "is X" means "is X, or derives from X and none of its own
                  methods is paired".
  wrong pairings  A row is as right as its winmac rows (rates in docs/name-evidence.md). One vote is one pairing.

Confidence: same (carries the name), copy (the name with an address suffix), clear (another name; at least 2 votes for the
class itself and at least 80% of all votes for it and its bases), chain (as clear, but the class itself has one vote and the
rest are votes for its bases), single (one vote), mixed (the rest), base and other (see above).

Columns of classvotes.tsv: private, real, confidence, votes (for real and its bases), own (for real itself), total (all counted
votes), agree (votes where our method name is the Mac one), dropped (addresses not counted), rivals (other classes voted for),
addresses (those that voted for real or a base). Evidence for people and tools, never an instruction: nothing here was compiled.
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

ROOT = layout.ROOT
SYMBOLS = os.path.join('reconstruction', 'symbols.txt')
WINMAC = os.path.join('work', 'gx', 'winmac.tsv')
TABLES = os.path.join('work', 'gx', 'classtables')
OUT = os.path.join('work', 'gx', 'classvotes.tsv')
HEAD = 'private real confidence votes own total agree dropped rivals addresses'.split()
# ?name@Class@@Q...  ??0Class@@Q...  ??_GClass@@U...: a member of a class without template arguments. A to V are the access codes of members.
MEMBER = re.compile(r'\?(?:\?(_?[0-9A-Z])|([A-Za-z_]\w*)@)((?:[A-Za-z_]\w*@)+)@([A-V])')
EVERY_CLASS = frozenset(('QueryInterface', 'AddRef', 'Release'))
ALLOC = frozenset(('?2', '?3', '?_U', '?_V', 'operator.new', 'operator.delete', 'operator.new[]', 'operator.delete[]'))
NAMESPACES = frozenset(('std', '__gnu_cxx'))                 # std::swap is no member
CLEAR_VOTES, CLEAR_SHARE = 2, 0.8


def member(mangled):
    """(class as our source spells it, method) of a linker name; a constructor is '?0', a destructor '?1'. None for anything else."""
    m = MEMBER.match(mangled)
    if not m:
        return None
    return '::'.join(reversed(m.group(3)[:-1].split('@'))), '?' + m.group(1) if m.group(1) else m.group(2)


def mac_member(name):
    """(class, method) of a Mac name, None for a free function or a template."""
    name = re.sub(r'^(?:\(anonymous_namespace\)::)+', '', name)
    if '::' not in name or '<' in name or '(' in name:
        return None
    cls, method = name.rsplit('::', 1)
    return None if cls in NAMESPACES else (cls, method)


def plain(cls):
    """A class name without address suffixes."""
    return '::'.join(cxx.bare(x) for x in cls.split('::'))


def same_class(ours, real):
    """Our name (without suffixes) names the real class; a nested class may be written without its outer one."""
    return ours == real or '::' not in ours and ours == real.rsplit('::', 1)[-1]


def same_method(ours, mac, real):
    last = real.rsplit('::', 1)[-1]
    return {'?0': last, '?1': '~' + last}.get(ours, cxx.bare(ours)) == mac


def rows(path):
    try:
        with open(path, encoding='utf-8', errors='replace', newline='') as f:
            yield from csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE)
    except OSError:
        return


def read_symbols(path):
    """{address: {(class, method)}} of the member functions in symbols.txt"""
    out = collections.defaultdict(set)
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            p = line.split()
            if len(p) >= 3 and p[1] == 'F':
                m = member(p[2])
                if m:
                    out[p[0].upper()].add(m)
    return out


def read_winmac(path):
    """{address: (class, method)}"""
    out = {}
    for r in rows(path):
        m = mac_member(r.get('mac_name') or '')
        if m:
            out[r['win_va'].upper()] = m
    return out


class Tables:
    """What the class tables say: bases of a class, and the addresses that stand in vtables of unrelated classes."""

    def __init__(self, folder):
        vt = {r['va']: r for r in rows(os.path.join(folder, 'vtables.tsv'))}
        self.parents = collections.defaultdict(set)
        for r in vt.values():
            b = vt.get(r.get('base_vftable') or '')
            if b and b['class'] != r['class']:
                self.parents[r['class']].add(b['class'])
        for r in rows(os.path.join(folder, 'archive', 'inheritance.tsv')):
            if r.get('base_class') and r['base_class'] != r['class']:
                self.parents[r['class']].add(r['base_class'])
        self.named = {r['class'] for r in vt.values() if not r['class'].startswith('Class_')}
        self.above = {}
        uses = collections.defaultdict(set)
        for r in rows(os.path.join(folder, 'fnslots.tsv')):
            uses[r['function'].upper()].add(r['class'])
        self.folded = {va for va, cs in uses.items() if self.unrelated(cs)}

    def bases(self, c):
        """every class above c"""
        if c not in self.above:
            seen, todo = set(), [c]
            while todo:
                for p in self.parents.get(todo.pop(), ()):
                    if p not in seen and p != c:
                        seen.add(p)
                        todo.append(p)
            self.above[c] = seen
        return self.above[c]

    def related(self, a, b):
        return a == b or a in self.bases(b) or b in self.bases(a)

    def unrelated(self, classes):
        cs = sorted(classes)
        return any(not self.related(a, b) for i, a in enumerate(cs) for b in cs[i + 1:])


def dropped(va, ours, mac, tables):
    """Why the methods at this address say nothing about the class, '' when they do."""
    if mac[1] in EVERY_CLASS or any(m in EVERY_CLASS for _, m in ours):
        return 'every class has one'
    if mac[1] in ALLOC or any(m in ALLOC for _, m in ours):
        return 'allocation'
    if va in tables.folded:
        return 'folded'
    return ''


def blind(votes, tables):
    """(real, confidence, votes, own) from the votes alone, as for a class whose name says nothing."""
    total = sum(votes.values())
    line = lambda c: votes[c] + sum(n for b, n in votes.items() if b in tables.bases(c))
    top = max(sorted(votes), key=lambda c: (line(c), votes[c], -len(tables.bases(c))))
    n, own = line(top), votes[top]
    if total == 1:
        kind = 'single'
    elif n >= CLEAR_VOTES and n >= CLEAR_SHARE * total:
        kind = 'clear' if own >= CLEAR_VOTES else 'chain'
    else:
        kind = 'mixed'
    return top, kind, n, own


def judge(name, votes, tables, real_names):
    """(real, confidence, votes, own) for a private class with the plain name `name` and a Counter of votes."""
    line = lambda c: votes[c] + sum(n for b, n in votes.items() if b in tables.bases(c))
    mine = next((c for c in votes if same_class(name, c)), None) or next((c for c in sorted(real_names) if same_class(name, c)), None)
    if not mine:
        return blind(votes, tables)
    if votes[mine]:
        return mine, 'same', line(mine), votes[mine]
    top = max(sorted(votes), key=lambda c: votes[c])
    return top, 'base' if all(c in tables.bases(mine) for c in votes) else 'other', votes[top], votes[top]


def build(symbols, winmac, tables):
    """([row dicts], counts)"""
    syms, mac = read_symbols(symbols), read_winmac(winmac)
    real_names = {c for c, _ in mac.values()} | tables.named
    votes, agree, drops, where = collections.defaultdict(collections.Counter), collections.Counter(), collections.Counter(), collections.defaultdict(list)
    count = collections.Counter(paired=sum(1 for va in syms if va in mac))
    for va, ours in sorted(syms.items()):
        if va not in mac:
            continue
        why = dropped(va, ours, mac[va], tables)
        count['dropped: ' + why] += bool(why)
        for cls in sorted({c for c, _ in ours}):
            if why:
                drops[cls] += 1
                continue
            votes[cls][mac[va][0]] += 1
            where[cls].append((va, mac[va][0]))
            agree[cls] += any(same_method(m, mac[va][1], mac[va][0]) for c, m in ours if c == cls)
    out = []
    for cls in sorted(set(votes) | set(drops)):
        if cls not in votes:
            count['only dropped addresses'] += 1
            continue
        real, kind, n, own = judge(plain(cls), votes[cls], tables, real_names)
        if kind in ('same', 'base', 'other'):                  # the test: would the votes alone have found the name?
            guess, how = blind(votes[cls], tables)[:2]
            if how in ('clear', 'chain', 'single'):
                count['test %s %s' % (how, 'right' if same_class(plain(cls), guess) else 'base' if kind == 'base' or guess in tables.bases(real) else 'wrong')] += 1
        kind = 'copy' if kind == 'same' and plain(cls) != cls else kind
        side = {real} | tables.bases(real)
        out.append(dict(private=cls, real=real, confidence=kind, votes=n, own=own, total=sum(votes[cls].values()), agree=agree[cls], dropped=drops[cls],
                        rivals=' '.join('%s:%d' % x for x in votes[cls].most_common() if x[0] not in side or kind in ('base', 'other') and x[0] != real),
                        addresses=' '.join(va for va, c in where[cls] if c in side)))
        count[kind] += 1
    count['classes'] = len(out)
    return out, count


def write(table, path):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(HEAD) + '\n')
        for r in table:
            f.write('\t'.join(str(r[k]) for k in HEAD) + '\n')


def load(path=None):
    table = list(rows(path or os.path.join(ROOT, OUT)))
    if not table:
        raise SystemExit('classvotes: %s is not there; run `classvotes build` first' % OUT)
    return table


def aliases(table, kinds=('copy', 'clear')):
    """{real class: [private names]} of the rows that say the private class is the real one under another name."""
    out = collections.defaultdict(list)
    for r in table:
        if r['confidence'] in kinds:
            out[r['real']].append(r['private'])
    return out


def summary(count):
    yield '%d private classes have a method at a paired address that counts (%d paired addresses with a member of ours)' % (count['classes'], count['paired'])
    for k, what in (('same', 'carry the name of the class they vote for'), ('copy', 'carry it with an address suffix'),
                    ('clear', 'have another name and a clear vote (at least %d votes for the class, %d%% with its bases)' % (CLEAR_VOTES, CLEAR_SHARE * 100)),
                    ('chain', 'have another name; one vote for the class, the others for its bases'),
                    ('single', 'have another name and one vote'), ('mixed', 'have another name and no clear vote'),
                    ('base', 'carry the name of a real class and vote only for its bases'),
                    ('other', 'carry the name of a real class and vote for another one: a base the tables do not know, or a wrong pairing')):
        yield '  %5d %-6s %s' % (count[k], k, what)
    for k in ('clear', 'chain', 'single'):
        n = [count['test %s %s' % (k, x)] for x in ('right', 'base', 'wrong')]
        yield '  test, classes that carry a real name judged by their votes alone, %-6s: %d get their name, %d a base of it, %d another class' % ((k,) + tuple(n))
    yield '  not counted: %d addresses of QueryInterface, AddRef or Release, %d of operator new or delete, %d folded bodies; %d classes had nothing else' % (
        count['dropped: every class has one'], count['dropped: allocation'], count['dropped: folded'], count['only dropped addresses'])


def main(argv):
    ap = argparse.ArgumentParser(prog='classvotes', description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='command', required=True)
    b = sub.add_parser('build')
    b.add_argument('--out', default=os.path.join(ROOT, OUT))
    s = sub.add_parser('show')
    s.add_argument('names', nargs='+')
    a = ap.parse_args(argv)
    if a.command == 'build':
        table, count = build(os.path.join(ROOT, SYMBOLS), os.path.join(ROOT, WINMAC), Tables(os.path.join(ROOT, TABLES)))
        write(table, a.out)
        print('\n'.join(summary(count)))
        print('wrote %s' % os.path.relpath(a.out, ROOT).replace(os.sep, '/'))
        return 0
    table, found = load(), 0
    for name in a.names:
        hit = [r for r in table if r['private'] == name or plain(r['private']) == name] or [r for r in table if r['real'] == name]
        found += bool(hit)
        if not hit:
            print('%s: no private class and no real class of that name has a vote' % name)
        for r in hit:
            print('%-40s %-6s %s  %s of %s votes, %s with our method name%s%s' % (
                r['private'], r['confidence'], r['real'], r['votes'], r['total'], r['agree'],
                '; also ' + r['rivals'] if r['rivals'] else '', '; %s addresses not counted' % r['dropped'] if r['dropped'] != '0' else ''))
            if len(hit) < 4:
                print('    ' + r['addresses'])
    return 0 if found else 6


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
