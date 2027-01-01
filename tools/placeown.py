"""Second pass of tools/place.py: a library the original compiled apart from the rest.

STLport 4.5.3 in the original was built with cl 13.00, while the game code and the other
libraries (cl 13.10) hold copies of the same templates. So the original has several copies of
some functions, all with one linker name. Here every object of such a library is placed on its
own: what one symbol of one object refers to is read from the original's relocations, and a
name only has to be consistent inside that object. A name keeps its spelling at one address
(the one the rest of the build binds it to, if any); every further address gets a name of its
own, <name>__pl<VA>, in the definition and in all references of this library (objplace "D").

  * code is placed only in the library's address range, EH handlers (.text$x) and data where
    placed code refers to them, always with matching bytes; a function
    that looks like others can have its address in place/hints.txt
  * addresses a decompiled source supplies are left to it (references bind to them)
  * each address has one supplier: when several objects (or two folded functions, such as the
    char and wchar_t variants) have the bytes, one is placed and the names of the others are
    bound to its address
  * placed sections become ordinary sections (objplace "P"): the original has these copies, so
    neither /OPT:ICF nor /OPT:REF may take them away
"""
import bisect
import os
import re
from collections import Counter, defaultdict

import coff
from place import Placer, data_matches, pattern


class Spans:
    """Address intervals; hit(va, size) returns one that overlaps, or None."""
    def __init__(self, items):
        self.items = sorted(items)
        self.starts = [a for a, _ in self.items]
        self.longest = max([n for _, n in self.items] or [0])

    def hit(self, va, size):
        i = bisect.bisect_left(self.starts, va + size) - 1
        while i >= 0 and self.starts[i] > va - self.longest:
            if self.items[i][0] + self.items[i][1] > va:
                return self.items[i]
            i -= 1
        return None


def source_ranges(rec):
    """[(va, size)] of everything decompiled sources supply."""
    out = []
    for line in open(os.path.join(rec, 'decompiled.txt')):
        w = line.split('#')[0].split()
        if len(w) > 1:
            out.append((int(w[0], 16), int(w[1], 16)))
    return out


def bound_names(rec):
    """name -> VA for names the sources place (decompiled.txt) or bind (symbols.txt)."""
    out, local = {}, set()
    maps = os.path.join(rec, 'place', 'src')
    for f in os.listdir(maps):          # (names a source keeps to itself)
        if f.endswith('.map'):
            local.update(l.split()[1] for l in open(os.path.join(maps, f)) if l.startswith('L '))
    for line in open(os.path.join(rec, 'decompiled.txt'), encoding='latin-1'):
        m = re.match(r'([0-9A-F]{8}) +[0-9A-F]+ +\w+ +# (\S+)', line)
        if m and m.group(2) not in local:
            out.setdefault(m.group(2), int(m.group(1), 16))
    for line in open(os.path.join(rec, 'symbols.txt'), encoding='latin-1'):
        w = line.split()
        if len(w) > 2 and not w[0].startswith('#') and int(w[0], 16):
            out.setdefault(w[2], int(w[0], 16))
    return out


def alias(name, va):
    # (not starting with ??_E: tools/mkalias.py leaves vector deleting destructors alone)
    return '%s%s__pl%08X' % ('pl' if name.startswith('??_E') else '', name, va)


class OwnPlacer(Placer):
    SEED = 16      # smallest function placed by its bytes alone

    def __init__(self, img, objs, lo, hi, sources, owners, starts, hints=None):
        Placer.__init__(self, img, objs, hints=hints)
        self.lo, self.hi = lo, hi
        self.taken = Spans(sources)
        self.owners = owners        # name -> VA in the rest of the build
        self.starts = starts        # known function starts: names there work for code and data
        self.live = {}              # what is placed: (obj index, secnum) -> VA
        self.bind = {}              # (obj index, symbol index) -> VA of a reference left to others
        self.names = {}             # (obj index, symbol index) -> new name
        self.weak = {}              # (obj index, symbol index) of weak references to placed defaults -> VA
        self.externs = {}           # name -> (VA, 'F' or 'D')
        self.unused = set()

    def named(self, key):
        return any(s.external for s in self.key_sec(key).symbols)

    def default_of(self, oi, sym):
        """The default symbol of a weak external. cl lists the scalar deleting destructor twice, first
        undefined (the one ??_E points to), then with its section: the defined one of that name counts."""
        d = self.objs[oi].symbols[sym.weak_default]
        if d.defined:
            return d
        return next((s for s in self.objs[oi].symbols.values() if s.defined and s.external and s.name == d.name), d)

    def fits(self, key, va):
        sec = self.key_sec(key)
        if not sec.is_code:
            return data_matches(self.img, sec, va)
        if not sec.name.startswith('.text$x') and not self.lo <= va < self.hi:
            return False
        data = self.img.bytes_at(va, len(sec.data))
        return data is not None and pattern(sec).fullmatch(data) is not None

    # -------------------------------------------------------------- where the bytes are
    def locate(self):
        seeds, defs = {}, defaultdict(list)
        for oi, obj in enumerate(self.objs):
            for sec in obj.sections:
                key = (oi, sec.index)
                if sec.is_meta or not sec.size:
                    continue
                for s in sec.symbols:
                    if s.external:
                        defs[s.name].append((key, s.value))
                if sec.is_code and not sec.name.startswith('.text$x') and sec.size >= self.SEED and self.named(key):
                    hint = self.hints.get(sec.label())
                    if hint is not None and self.fits(key, hint):
                        seeds[key] = hint
                        continue
                    hits = [h for h in self.img.search('.text', pattern(sec), 1000) if self.lo <= h < self.hi]
                    if len(hits) == 1:
                        seeds[key] = hits[0]
        banned = set()
        while True:
            self.va = {k: v for k, v in seeds.items() if (k, v) not in banned}
            bad = self.spread(defs, banned)
            if not bad:
                return
            banned |= bad

    def spread(self, defs, banned):
        """Follow references until nothing new is found; the (section, VA) pairs to ban if a
        section turns out to be elsewhere (the larger function is believed)."""
        todo = list(self.va)
        while todo:
            key = todo.pop()
            va = self.va[key]
            for sym, target, _typ in self.targets(key, va):
                if sym.defined:
                    dests = [((key[0], sym.secnum), sym.value)]
                elif sym.weak_default is not None:
                    d = self.default_of(key[0], sym)
                    dests = [((key[0], d.secnum), d.value)] if d.defined else []
                else:       # another object of the library defines it
                    dests = [d for d in defs.get(sym.name, ()) if d[0] not in self.va]
                for tkey, value in dests:
                    tva = target - value
                    if self.key_sec(tkey).is_meta:
                        continue
                    if tkey not in self.va:
                        if (tkey, tva) not in banned and self.fits(tkey, tva):
                            self.va[tkey] = tva
                            todo.append(tkey)
                    elif self.va[tkey] != tva and self.fits(tkey, tva) and sym.defined:
                        if self.key_sec(key).size >= self.key_sec(tkey).size:
                            return {(tkey, self.va[tkey])}
                        return {(key, va)}
        return set()

    # -------------------------------------------------------------- who supplies what
    def choose(self):
        """self.live: one supplier per address, with the unnamed sections (EH tables and
        handlers) its code uses."""
        weight = Counter()
        for k in self.va:
            weight[k[0]] += self.key_sec(k).size
        dropped = {}
        while True:
            best = {}
            for k in self.va:
                if not self.named(k) or k in dropped:
                    continue
                sec, va = self.key_sec(k), self.va[k]
                if self.taken.hit(va, sec.size):
                    continue
                own = any(s.external and self.owners.get(s.name) == va + s.value for s in sec.symbols)
                rank = (own, weight[k[0]], -k[0], -k[1])
                if va not in best or rank > best[va][0]:
                    best[va] = (rank, k)
            live = {k: self.va[k] for _r, k in best.values()}
            todo = list(live)
            used = {}       # VA -> key of unnamed sections
            while todo:
                k = todo.pop()
                for sym, _t, _typ in self.targets(k, live[k]):
                    tk = (k[0], sym.secnum)
                    if not sym.defined or tk in live or tk not in self.va or self.named(tk) or tk in dropped:
                        continue
                    va = self.va[tk]
                    if self.taken.hit(va, self.key_sec(tk).size) or va in used:
                        continue
                    live[tk] = used[va] = va
                    todo.append(tk)
            bad = self.check(live)
            if not bad:
                self.live = live
                return
            for k, why in bad.items():
                dropped[k] = self.reasons[k] = why

    def check(self, live):
        """Sections that cannot be linked as placed: {key: reason}. Fills self.bind."""
        spans = sorted((va, self.key_sec(k).size, k) for k, va in live.items())
        for (a, asz, ak), (b, bsz, bk) in zip(spans, spans[1:]):
            if a + asz > b:
                return {(ak if asz < bsz else bk): 'overlaps another placement'}
        self.bind, self.weak = {}, {}
        kinds, users = defaultdict(set), defaultdict(list)
        for k, va in live.items():
            obj = self.objs[k[0]]
            for sym, target, typ in self.targets(k, va):
                tk = (k[0], sym.secnum)
                if sym.defined and self.key_sec(tk).is_meta:
                    continue
                if tk in live and live[tk] + sym.value == target:
                    continue
                if tk in live:
                    return {k: 'references %s at a different address' % sym.name}
                if sym.weak_default is not None:
                    d = self.default_of(k[0], sym)
                    if d.defined and live.get((k[0], d.secnum), -1) + d.value == target:
                        self.weak[(k[0], sym.index)] = target
                        continue
                if sum(s.name == sym.name for s in obj.symbols.values()) > 1:
                    return {k: 'references %s, which is not placed' % sym.name}
                bk = (k[0], sym.index)
                users[bk].append(k)
                if self.bind.setdefault(bk, target) != target:
                    return {min(users[bk], key=lambda u: self.key_sec(u).size): 'uses %s at two addresses' % sym.name}
                kinds[bk].add(typ)
        spans = Spans([(va, self.key_sec(k).size) for k, va in live.items()])
        for bk, typs in kinds.items():
            t = self.bind[bk]
            if len(typs) > 1 and t not in self.starts and not self.taken.hit(t, 1) and not spans.hit(t, 1):
                return {users[bk][0]: 'uses %s as both code and data' % self.objs[bk[0]].symbols[bk[1]].name}
        self.kind = {bk: 'F' if coff.REL_REL32 in typs else 'D' for bk, typs in kinds.items()}
        return {}

    # -------------------------------------------------------------- names
    def name(self):
        """Give every external symbol of the placed objects the name of its address."""
        home = {}                                        # name -> VA that keeps the plain name
        votes = defaultdict(Counter)
        at = [(oi, s, self.live[(oi, s.secnum)] + s.value) for oi, obj in enumerate(self.objs)
              for s in obj.symbols.values() if s.external and (oi, s.secnum) in self.live]
        for oi, s, va in at:
            votes[s.name][va] += 1000000
        for (oi, i), va in self.bind.items():
            s = self.objs[oi].symbols[i]
            if s.external or s.weak_default is not None:
                votes[s.name][va] += 1
        for n, c in votes.items():
            home[n] = self.owners.get(n) or max(c, key=lambda v: (c[v], -v))
        self.defined = {}
        for oi, s, va in at:
            n = s.name if home[s.name] == va else alias(s.name, va)
            if n != s.name:
                self.names[(oi, s.index)] = n
            self.defined[n] = va
        for (oi, i), va in self.bind.items():
            s = self.objs[oi].symbols[i]
            plain = s.external and home[s.name] == va
            n = s.name if plain else alias(s.name, va) if s.external or s.weak_default is not None \
                else alias('_' + re.sub(r'\W', '_', self.obj_name(oi) + s.name), va)
            if n != s.name:
                self.names[(oi, i)] = n
            self.externs[n] = (va, self.kind[(oi, i)])
        for (oi, i), va in self.weak.items():      # (an absolute symbol of that name would win over the default)
            n = self.objs[oi].symbols[i].name
            if self.owners.get(n, va) != va:
                self.names[(oi, i)] = alias(n, va)
        for n in self.defined:
            self.externs.pop(n, None)

    def obj_name(self, oi):
        return os.path.splitext(os.path.basename(self.objs[oi].path))[0]

    def map_lines(self, oi):
        """The objplace directives that name this object's symbols."""
        obj, out = self.objs[oi], []
        for s in obj.symbols.values():
            new = self.names.get((oi, s.index))
            if s.external and s.defined and (oi, s.secnum) in self.live:
                if new:
                    out.append('D %s %s\n' % (s.name, new))
            elif (oi, s.index) in self.bind:
                if s.defined or s.weak_default is not None:
                    out.append('E %s %s\n' % (s.name, new or s.name))
                elif new:
                    out.append('D %s %s\n' % (s.name, new))
            elif (oi, s.index) in self.weak:
                if new:
                    out.append('D %s %s\n' % (s.name, new))
            elif s.external and not s.defined:
                twin = next((t for t in obj.symbols.values() if t.name == s.name and t.external and t.defined
                             and (oi, t.secnum) in self.live), None)
                if twin is None:
                    # only removed code uses it, but the linker wants every name of the symbol table
                    out.append('D %s __pl_unused\n' % s.name)
                elif (oi, twin.index) in self.names:
                    out.append('D %s %s\n' % (s.name, self.names[(oi, twin.index)]))
                # (else it is the default of a weak external, see default_of, and finds its twin by name)
        return out
