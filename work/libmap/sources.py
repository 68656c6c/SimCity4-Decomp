#!/usr/bin/env python3
"""Which original directory each integrated source belongs in (docs/library-reconstruction.md, tasks LR08 to LR21).

Reads tracked files only: reconstruction/decompiled.txt (the functions of each source), work/fndb.tsv,
names/mac64_*.tsv and work/libmap/more_pairs.tsv. Writes, beside this script:

    sources.tsv        one row per source: target directory, evidence, confidence, original file where known, remark
    sources_open.tsv   the functions behind every source that needs a look before it is moved
    segments.tsv       the stretches of one directory that the pairs show, finer than libs.tsv

Run from the repository root; run it again when sources or pairs change. --check only says what would change."""
import bisect, collections, csv, os, re, sys

HERE = 'work/libmap/'
RECON = 'reconstruction/'

def table(path):
    with open(path, encoding='utf-8') as lines:
        rows = [l.rstrip('\n') for l in lines if not l.startswith('#')]
    return list(csv.DictReader(rows, delimiter='\t', quoting=csv.QUOTE_NONE))

def folder(path):
    return path.rsplit('/', 1)[0]

def library(directory):
    """SC4000/SC4Sim/source -> SC4000/SC4Sim; the parts of one library (Win32, snd/dev/cmn, ...) give one name"""
    for whole in ('GZFrame/Package/EASnd', 'GZFrame/Package/Gimex', 'GZFrame/Script/GZLua5', 'GZFrame/Graphic/GZFont'):
        if directory.startswith(whole + '/'):
            return whole
    return re.sub(r'(/Win32|/Mac|/Unix)?/source$', '', directory)

TASKS = (('LR08', 'SC4000/SC4Advisors SC4000/SC4Disasters'), ('LR09', 'SC4000/SC4Audio SC4000/SCLua SC4000/S3DLib'),
         ('LR10', 'SC4000/SC4Networks'), ('LR11', 'SC4000/SC4Automata'), ('LR12', 'SC4000/SC4Effects SC4000/SC4Res'),
         ('LR13', 'SC4000/SC4Lib'), ('LR14', 'SC4000/SC4Sim'), ('LR15', 'SC4000/SC4UI'), ('LR16', 'SC4000/SC4000App'),
         ('LR17', 'GZFrame/GZWin'), ('LR18', 'GZFrame/Rizzo GZFrame/Rizzo/RizzoUnix GZFrame/GZWWW GZFrame/Gonzo'),
         ('LR19', 'GZFrame/Graphic/'), ('LR20', 'GZFrame/Sound/ GZFrame/Package/EASnd'),
         ('LR21', 'GZFrame/Persist/ GZFrame/Net/ GZFrame/Game/ GZFrame/Tools/ GZFrame/Gimex'), ('LR23', 'GZFrame/Script/GZLua5'))

def task(lib):
    for name, libs in TASKS:
        for l in libs.split():
            if lib == l or l.endswith('/') and lib.startswith(l):
                return name
    return ''

# ---- the functions of each source
LINE = re.compile(r'([0-9A-F]{8})(?: ([0-9A-F]+) (\w+))?\s+# (.*?)\s+(src/\S+)\s*$')
sources = collections.defaultdict(dict)                 # source -> {address: name}
with open(RECON + 'decompiled.txt', encoding='utf-8') as lines:
    for line in lines:
        m = None if line.startswith('#') else LINE.match(line)
        if m and m[3] in (None, 'text'):
            sources[m[5]].setdefault(int(m[1], 16), m[4])
no_rows = []
for path, dirs, names in os.walk(RECON + 'src'):
    for n in names:
        s = (path + '/' + n).replace(os.sep, '/')[len(RECON):]
        if n.lower().endswith(('.cpp', '.c')) and s not in sources:
            no_rows.append(s)
fndb = {int(r['va'], 16): r for r in table('work/fndb.tsv')}
kind = {va: r['kind'] for va, r in fndb.items()}

def shared_code(va, name):
    """template code, and what the compiler makes by itself: the linker keeps one copy, from the first object that has it"""
    own = name.split('@@')[0]                           # its name and classes; what follows are the types of its parameters
    return '?$' in own or own.endswith('@_STL') or name.startswith(('__ehhandler', '__unwind')) or kind.get(va) in ('thunk', 'funclet', 'jmp') or name.startswith(('??_G', '??_E'))

# ---- the pairs, strongest kind first
CONTENT, SHARED, EXTRA, POSITION = 'content pair', 'content pair of shared code', 'content pair, low limit', 'position-only pair'
pair = {}                                               # address -> (kind, file, Mac name)
for r in table('names/mac64_pairs.tsv') + table('names/mac64_pairs_2.tsv'):
    strong = set(r['clues'].split(',')) - {'file', 'slot', ''} and r.get('class') != 'candidate'
    pair[int(r['va'], 16)] = (CONTENT if strong else POSITION, r['source_file'], r['mac_name'])
for r in table(HERE + 'more_pairs.tsv'):                # found without file, neighbours and table slot
    pair[int(r['va'], 16)] = (EXTRA, r['source_file'], r['mac_name'])
several = {int(r['va'], 16) for r in table('names/mac64_several.tsv')}
for va, (k, f, name) in pair.items():                   # the Mac file of a template or of one body for several functions is only one of its users
    if k == CONTENT and (va in several or '<' in name.split('(')[0]):
        pair[va] = (SHARED, f, name)

def solid_pairs():
    """pairs that may show a directory: content clues, no shared code"""
    return sorted((va, folder(f)) for va, (k, f, name) in pair.items()
                  if k == CONTENT)

# ---- stretches of one directory: the cheapest explanation of the solid pairs
MISS, INSIDE, ACROSS = 7.5, 4.0, 11.0    # a pair from elsewhere; a change of directory in one library; a change of library

def segments(solid):
    """[directory, first, last, pairs, pairs of this directory]: a change must pay for itself, so one stray pair makes no stretch of
    another library (of another directory in the same library it can, at the end of a stretch)"""
    names = sorted({d for _, d in solid})
    libs = [library(d) for d in names]
    cost, back = [0.0] * len(names), []
    for va, d in solid:
        best = min(range(len(names)), key=cost.__getitem__)
        by_lib = {}
        for i, l in enumerate(libs):
            if l not in by_lib or cost[i] < cost[by_lib[l]]:
                by_lib[l] = i
        step, new = [], []
        for i, name in enumerate(names):
            c, origin = min((cost[i], i), (cost[by_lib[libs[i]]] + INSIDE, by_lib[libs[i]]), (cost[best] + ACROSS, best))
            new.append(c + (0 if name == d else MISS))
            step.append(origin)
        cost = new
        back.append(step)
    i, path = min(range(len(names)), key=cost.__getitem__), []
    for step in reversed(back):
        path.append(i)
        i = step[i]
    result = []
    for (va, d), i in zip(solid, reversed(path)):
        if not result or result[-1][0] != names[i]:
            result.append([names[i], va, va, 0, 0])
        result[-1][2] = va
        result[-1][3] += 1
        result[-1][4] += d == names[i]
    return result

def mac_class(name):
    """cSC4City::Init(int) -> cSC4City; None for plain functions and templates"""
    name = name.split('(')[0]
    return name.rsplit('::', 1)[0].split(' ')[-1] if '::' in name and '<' not in name else None

def windows_class(name):
    """?Init@cSC4City@@QAE_NH@Z -> cSC4City; None for plain functions, templates and placeholders"""
    m = re.match(r'\?(?:\?[0-9_A-Z]|\w+@)([A-Za-z_]\w*)@(?:([A-Za-z_]\w*)@)?@', name)
    return (m[2] + '::' + m[1] if m[2] else m[1]) if m else None

class Map:
    """Directory by position. solid: [(address, directory)]; weak: the same for evidence that only counts beside a stretch of
    that directory (weak_points)"""
    def __init__(self, solid, weak):
        self.segs = []                                  # directory, first, last solid, pairs, same, first, last with weak ones
        found = segments(solid)
        starts = [s[1] for s in found]
        own = collections.defaultdict(list)
        for va, d in solid:
            i = bisect.bisect_right(starts, va) - 1
            if found[i][0] == d:
                own[i].append(va)
        self.solid = [v for i in sorted(own) for v in own[i]]   # without the strays
        self.segs = [[s[0], own[i][0], own[i][-1], s[3], s[4], own[i][0], own[i][-1]] for i, s in enumerate(found)]
        weak = sorted(weak)
        for a, b in zip(self.segs, self.segs[1:]):      # move the two ends of each gap towards each other
            if a[0] == b[0]:
                continue
            gap = [(v, d) for v, d in weak if a[2] < v < b[1] and d in (a[0], b[0])]
            # the cut that leaves the fewest of them on the wrong side
            cut = min(range(len(gap) + 1), key=lambda c: sum(d != a[0] for _, d in gap[:c]) + sum(d != b[0] for _, d in gap[c:]))
            a[6] = max([a[2]] + [v for v, d in gap[:cut] if d == a[0]])
            b[5] = min([b[1]] + [v for v, d in gap[cut:] if d == b[0]])
        self.firsts = [s[5] for s in self.segs]

    def at(self, va):
        """(directory, evidence, remark) by position alone; the directory is '' where the position does not tell"""
        i = bisect.bisect_right(self.firsts, va) - 1
        before = self.segs[i] if i >= 0 else None
        after = self.segs[i + 1] if i + 1 < len(self.segs) else None
        if before and va <= before[6]:
            if va > before[2] or va < before[1]:
                return before[0], WEAK, ''
            j = bisect.bisect_left(self.solid, va)
            run = functions_between(self.solid[max(0, j - 1)], self.solid[min(j, len(self.solid) - 1)])
            return before[0], (BETWEEN if run <= LONG else LONG_RUN), ''
        if before and after:
            between = functions_between(before[6], after[5])
            left = functions_between(before[6], va)
            near = before if left <= between / 2 else after
            other = after if near is before else before
            if library(before[0]) == library(after[0]):
                return near[0], INNER_EDGE, 'directory unsure, or ' + other[0]
            if between <= SHORT:
                return near[0], EDGE, 'library unsure, or ' + other[0]
            return '', NONE, 'between %s and %s' % (library(before[0]), library(after[0]))
        return '', NONE, 'outside the stretches with pairs'

BETWEEN = 'between content pairs'
LONG_RUN = 'between distant content pairs'
WEAK = 'between weaker clues'
INNER_EDGE = 'between two directories of one library'
EDGE = 'between two libraries'
NONE = 'none'
LONG, SHORT = 30, 12                                    # unpaired functions in a row: far from the next pair; an edge worth a guess
ORDER = (CONTENT, SHARED, EXTRA, POSITION, BETWEEN, LONG_RUN, WEAK, INNER_EDGE, EDGE, NONE)
all_functions = sorted(va for va, k in kind.items() if k == 'code')

def functions_between(a, b):
    return bisect.bisect_left(all_functions, b) - bisect.bisect_right(all_functions, a)

INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
headers = {}                                            # source -> shared headers it includes
for source in sources:
    with open(RECON + source, encoding='utf-8', errors='replace') as text:
        headers[source] = set(INCLUDE.findall(text.read()))

def weak_points(solid):
    """position-only pairs and pairs of template functions; unpaired functions of a class that the pairs show in one directory only; unpaired functions of
    sources that include a header which, apart from them, only sources of one directory include"""
    places = collections.defaultdict(set)
    known = {va for va, _ in solid}
    weak = [(va, folder(f)) for va, (k, f, _) in pair.items() if va not in known and k != EXTRA and not (k == POSITION and va in several)]
    for va, d in solid + weak:
        places[mac_class(pair[va][2])].add(d)
    users = collections.defaultdict(list)
    directory = dict(weak + solid)
    for source, functions in sources.items():
        for d in {directory[va] for va in functions if va in directory}:
            for h in headers[source]:
                users[h].append(d)
    home = {h: d[0] for h, d in users.items() if len(d) >= 5 and len(set(d)) == 1}
    for source, functions in sources.items():
        homes = {home[h] for h in headers[source] if h in home}
        for va, name in functions.items():
            if len(homes) == 1 and va not in known and va not in pair and not shared_code(va, name):
                weak.append((va, next(iter(homes))))
            c = windows_class(name)
            if c and va not in known and va not in pair and not shared_code(va, name) and len(places.get(c, ())) == 1:
                weak.append((va, next(iter(places[c]))))
    return weak

def assign(va, places):
    """(directory, evidence, remark, contradicting pair or None) of one function: its pair where the surroundings agree, else the position.
    A pair that contradicts its surroundings does not decide: it is a wrong pair, or inline or template code that the linker took from
    another library, and then the position is where the object was"""
    directory, evidence, remark = places.at(va)
    p = pair.get(va)
    if p:
        if folder(p[1]) == directory:                   # a weak pair is itself one of the weaker clues: it can't confirm itself
            return directory, evidence if p[0] in (SHARED, POSITION) and evidence == WEAK else p[0], '', None
        if directory and library(folder(p[1])) == library(directory) and p[0] in (CONTENT, SHARED):
            return folder(p[1]), p[0], 'the position says ' + directory, None   # the same library: the pair knows better
        if evidence in (INNER_EDGE, EDGE) and folder(p[1]) in remark:
            return folder(p[1]), p[0], 'at an edge, only the pair decides', None
        return directory, evidence, remark, p
    return directory, evidence, remark, None

# ---- main
GUESS = {CONTENT: 'high', SHARED: 'medium', EXTRA: 'medium', POSITION: 'medium', BETWEEN: 'medium', LONG_RUN: 'low', WEAK: 'low', INNER_EDGE: 'low', EDGE: 'low', NONE: 'none'}

def name_address(source):
    m = re.search(r'(?<![0-9A-Fa-f])00([0-9A-Fa-f]{6})(?![0-9A-Fa-f])', os.path.basename(source))
    return int(m[1], 16) if m else None

def main():
    solid = solid_pairs()
    places = Map(solid, weak_points(solid))
    region = {va: r['region'] for va, r in fndb.items()}
    lib_of = {va: library(d) for va, d in solid}
    class_home = collections.defaultdict(set)
    for va, d in solid:
        class_home[mac_class(pair[va][2])].add(d)
    class_home = {c: d for c, d in class_home.items() if c and len(d) == 1}
    rows, open_rows = [], []
    for source in sorted(list(sources) + no_rows, key=str.lower):
        functions = dict(sources.get(source, {}))
        notes, look = [], []
        named = name_address(source)
        if not functions:
            notes.append('no function in decompiled.txt' + (', address from the file name' if named else ''))
            functions = {named: ''} if named else {}
        found = {va: assign(va, places) for va in functions}
        near = [va for va in functions if region.get(va) != 'library' and va <= LAST] or list(functions)
        own = [va for va in near if not shared_code(va, functions[va])] or near
        if functions and shared_code(own[0], functions[own[0]]):
            notes.append('template or compiler-made code only')
        if own and all(region.get(va) == 'library' or va > LAST for va in own):
            rows.append((source, '', 'third-party or Intel region, LR01 to LR07', '', '', '', len(functions), 0, '; '.join(notes)))
            continue
        votes = collections.Counter(library(found[va][0]) for va in own if found[va][0])
        nowhere = sum(not found[va][0] for va in own)
        if not votes or nowhere > max(votes.values()):
            target, evidence = '', NONE
            if votes:
                notes.append('%d of %d own functions without a library, others in %s' % (nowhere, len(own), ', '.join(l for l, _ in votes.most_common())))
            notes.append(collections.Counter(found[va][2] for va in own if not found[va][0]).most_common(1)[0][0] if own else '')
            look.append('unassigned')
            votes.clear()
        else:
            top = max(votes.values())
            first = named if named in own else min(own)
            lib = library(found[first][0]) if votes[library(found[first][0])] == top else next(l for l, n in votes.most_common() if n == top)
            inside = [va for va in own if library(found[va][0]) == lib]
            dirs = collections.Counter(found[va][0] for va in inside)
            target = max(dirs, key=lambda d: (dirs[d], d == found[first][0]))
            here = [va for va in inside if found[va][0] == target]
            evidence = min((found[va][1] for va in here), key=ORDER.index)
            notes += sorted({found[va][2] for va in here if found[va][1] == evidence and found[va][2]})
            if len(votes) > 1:
                notes.append('own functions also in ' + ', '.join(l for l, _ in votes.most_common() if l != lib))
                look.append('several libraries')
            elif len(dirs) > 1:
                notes.append('own functions also in ' + ', '.join(d for d, _ in dirs.most_common() if d != target))
                look.append('several directories')
            if nowhere:
                notes.append('%d of %d own functions without a library' % (nowhere, len(own)))
                look.append('partly unassigned')
            if evidence in (INNER_EDGE, EDGE):
                look.append('edge')
            elsewhere = sorted({library(d) for va in inside if va not in pair for d in class_home.get(windows_class(functions[va]), ()) if library(d) != lib})
            if elsewhere:
                notes.append('class known only from ' + ', '.join(elsewhere))
                look.append('class of another library')
        if votes and evidence != CONTENT:
            callers = {lib_of[int(c, 16)] for va in own for c in fndb.get(va, {}).get('callers', '').split() if int(c, 16) in lib_of}
            if callers and lib not in callers:
                notes.append('known callers only in other libraries')
        alone = [va for va in own if found[va][3] and not found[va][0]]
        if alone:
            notes.append('has a pair in ' + ', '.join(sorted({folder(pair[va][1]) for va in alone})) + ', not confirmed by the position')
            look.append('unconfirmed pair')
        against = [va for va in own if found[va][3] and found[va][0]]
        if against:
            notes.append('%d pair%s against the position' % (len(against), 's' * (len(against) > 1)))
            look.append('contradicting pair')
        confidence = 'low' if evidence != NONE and source not in sources else GUESS[evidence]
        if votes and max(votes.values()) < len(own):
            confidence = 'low'
        files = collections.Counter(pair[va][1] for va in own if va in pair and pair[va][0] == CONTENT and found[va][:2] == (target, CONTENT))
        lib = library(target) if target else ''
        rows.append((source, target, task(lib) if lib else '', evidence, confidence, ';'.join(f for f, _ in files.most_common()),
                     len(functions), sum(library(found[va][0]) == lib for va in functions) if lib else 0, '; '.join(filter(None, notes))))
        if look and not functions:
            open_rows.append((', '.join(look), source, '', '', '', '', NONE, 'no function and no address known'))
        if look:
            for va in sorted(functions):
                d, e, remark, p = found[va]
                open_rows.append((', '.join(look), source, '%08X' % va, functions[va], 'yes' if va in own else 'no', d, e,
                                  '%s: %s in %s' % (p[0], p[2], p[1]) if p else remark))
    head = '# %s (work/libmap/sources.py). Directories and files are those of the 64-bit Mac edition, a candidate for the original ones.\n'
    out = {}
    out['sources.tsv'] = head % 'Where each integrated source belongs' + (
        '# evidence: of the strongest function in that directory. Only "content pair" is evidence for the source itself; every other kind is a guess.\n'
        '# file: only where a content pair names it (for LR22 to LR24). functions: in decompiled.txt; here: how many of them lie in this library.\n'
        'source\tdirectory\ttask\tevidence\tconfidence\tfile\tfunctions\there\tremark\n') + ''.join('\t'.join(map(str, r)) + '\n' for r in rows)
    out['sources_open.tsv'] = head % 'The functions of each source that needs a look before it is moved' + (
        '# own: no = template code or code that the compiler makes, of which the linker keeps one copy from the first object that has it.\n'
        'why\tsource\tva\tname\town\tdirectory\tevidence\tremark\n') + ''.join('\t'.join(r) + '\n' for r in open_rows)
    out['segments.tsv'] = head % 'Stretches of one directory, in link order' + (
        '# first, last: content pairs; wide_first, wide_last: with position-only pairs and class names at the ends.\n'
        'directory\tfirst\tlast\tpairs\tsame_dir\twide_first\twide_last\n') + ''.join(
        '%s\t%06X\t%06X\t%d\t%d\t%06X\t%06X\n' % tuple(s) for s in places.segs)
    changed = False
    for name, text in out.items():
        old = open(HERE + name, encoding='utf-8').read() if os.path.exists(HERE + name) else ''
        changed |= old != text
        print('%-17s %6d rows%s' % (name, sum(not l.startswith('#') for l in text.splitlines()) - 1, '' if old == text else ', changed'))
        if '--check' not in sys.argv:
            with open(HERE + name, 'w', encoding='utf-8', newline='\n') as f:
                f.write(text)
    count = collections.defaultdict(collections.Counter)
    for r in rows:
        count[r[2] or 'unassigned'][r[4] or '-'] += 1
    for name in sorted(count):
        print('  %-44s %6d  %s' % (name, sum(count[name].values()), ', '.join('%s %d' % (k, count[name][k]) for k in ('high', 'medium', 'low', 'none', '-') if count[name][k])))
    return changed

LAST = max(va for va, _ in solid_pairs())

if __name__ == '__main__':
    sys.exit(main() if '--check' in sys.argv else main() and 0)
