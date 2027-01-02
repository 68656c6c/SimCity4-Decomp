#!/usr/bin/env python3
"""Which original directory and file each integrated source belongs in (docs/library-reconstruction.md, tasks LR01 to LR24).

Reads tracked files only: reconstruction/decompiled.txt (the functions of each source), reconstruction/place/libs/ranges.txt (the placed
objects), work/fndb.tsv, names/mac64_*.tsv, and in work/libmap/ more_pairs.tsv, filetree_mac.tsv, initialisers.tsv (start-up and exit
code) and modules.tsv (the Intel region and what is linked after it). Writes, beside this script:

    sources.tsv        one row per source: target directory and file, each with evidence and confidence, remark
    sources_open.tsv   the functions behind every source that needs a look before it is moved
    segments.tsv       the stretches of one directory that the pairs show, finer than libs.tsv
    placed.tsv         the objects that the build places from public libraries, each with its original file (LR05 to LR07)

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
    if directory.startswith('['):                       # [gimex]/png: from a compile record or a placed object, no path of the Mac tree
        return directory.split('/')[0]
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

OUTSIDE = {'[gimex]/png': 'LR01', '[gimex]/jpeg': 'LR02', '[gimex]/cmn': 'LR03', '[codex]/cmn': 'LR04', '[libcmt]': 'LR07', '[stlport453]': 'LR07'}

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

def segments(solid, library=library):
    """[directory, first, last, pairs, pairs of this directory]: a change must pay for itself, so one stray pair makes no stretch of
    another library (of another directory in the same library it can, at the end of a stretch). FileMap calls it with files for
    directories and directories for libraries"""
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
    group = staticmethod(library)                       # what the places are parts of

    def __init__(self, solid, weak):
        self.segs = []                                  # directory, first, last solid, pairs, same, first, last with weak ones
        found = segments(solid, self.group)
        starts = [s[1] for s in found]
        own = collections.defaultdict(list)
        self.strays = []                                # pairs from elsewhere, each inside a stretch
        for va, d in solid:
            i = bisect.bisect_right(starts, va) - 1
            if found[i][0] == d:
                own[i].append(va)
            else:
                self.strays.append((va, d))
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
MODULE = 'compile record or function table'
USE = 'what the functions do or who calls them'
ORDER = (CONTENT, MODULE, SHARED, USE, EXTRA, POSITION, BETWEEN, LONG_RUN, WEAK, INNER_EDGE, EDGE, NONE)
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

# ---- the original file
INSIDE_FILE = 'between content pairs of one file'
CLASS, CLASS_MOST = 'class of one file', 'class mostly of one file'
CALLERS = 'callers of one file'
TWO_FILES = 'between two files'
NO_FILE = 'no file of its own'
FILE_ORDER = (CONTENT, MODULE, USE, EXTRA, INSIDE_FILE, CLASS, CLASS_MOST, POSITION, WEAK, CALLERS, TWO_FILES, NO_FILE, NONE)
# high: read from the Mac program through a content pair. medium: a guess of a kind that measure_sources.py finds right in at least
# 95 of 100 cases; for exit code and the Intel region, which could not be measured, one with a stated reason (the function
# that registers it; the clue in modules.tsv).
# low: a guess that is right less often, or that could not be measured.
FILE_GUESS = {CONTENT: 'high', EXTRA: 'low', INSIDE_FILE: 'medium', CLASS: 'medium', CLASS_MOST: 'low', WEAK: 'medium', POSITION: 'low', CALLERS: 'low'}
NEAR = 30                                               # unpaired functions between two files: in a longer run they are no answer

def read_mac_classes():
    """class -> (file, all its functions there?): the Mac classes with all or at least four fifths of their functions in one file"""
    count, path = collections.defaultdict(collections.Counter), None
    with open(HERE + 'filetree_mac.tsv', encoding='utf-8') as lines:
        for line in lines:
            if line.startswith('@'):
                path = line[3:].rstrip('\n') if line.startswith('@F') else None
            elif path and not line.startswith('#'):
                c = mac_class(line.split('\t')[0].rstrip('\n').replace('(anonymous namespace)::', ''))
                if c:
                    count[c][path] += 1
    result = {}
    for c, files in count.items():
        f, n = files.most_common(1)[0]
        if n >= .8 * sum(files.values()):
            result[c] = f, len(files) == 1
    return result

mac_classes = read_mac_classes()

def file_class(name):
    """the Mac classes' entry for a Windows name; an address at the end of a class name is ours"""
    return mac_classes.get(re.sub(r'_00[0-9A-F]{6}$', '', windows_class(name) or ''))

def read_lua():
    """functions of the placed Lua objects: a fact, and a fixed point for their neighbours"""
    with open(RECON + 'place/libs/ranges.txt', encoding='utf-8') as lines:
        found = [re.match(r'([0-9A-F]{8}) \w+ text\s+# lua (\w+):', line) for line in lines]
    return [(int(m[1], 16), 'GZFrame/Script/GZLua5/Lib/lua/%s.c' % m[2]) for m in found if m]

lua = read_lua()

def solid_files():
    """pairs that may show a file, the placed Lua functions and the ends of the blocks of the software renderer"""
    blocks = collections.defaultdict(list)
    for va, w in sorted(module_code().items()):
        if w[2] == MODULE and w[1].startswith('GZ'):
            blocks[w[1]].append(va)
    renderer = [(va, f) for f, block in blocks.items() for va in block[:3] + block[-3:]]
    return sorted(dict(lua + renderer + [(va, f) for va, (k, f, _) in pair.items() if k == CONTENT]).items())

def weak_files(solid):
    """unpaired functions whose class is in one file"""
    known, weak = {va for va, _ in solid}, []
    for functions in sources.values():
        for va, name in functions.items():
            c = file_class(name)
            if c and c[1] and va not in known and va not in pair and not shared_code(va, name):
                weak.append((va, c[0]))
    return weak

class FileMap(Map):
    """The same for files: a file is a stretch, its directory what the files are parts of"""
    group = staticmethod(folder)
    between = staticmethod(functions_between)

    def alone(self, va):
        """the files before and after a pair that is the only one of its file here, where the names of the three do not ascend: perhaps
        an inline function"""
        i = bisect.bisect_right(self.firsts, va) - 1
        if 0 < i < len(self.segs) - 1 and self.segs[i][1] == self.segs[i][2] == va:
            a, f, b = (s[0] for s in self.segs[i - 1:i + 2])
            if folder(a) == folder(f) == folder(b) and '/lua/' not in f and not a.lower() < f.lower() < b.lower():
                return [a, b]
        return []

    def at(self, va):
        """(evidence, the one or two files that the position allows, unpaired functions between the two fixed points)"""
        i = bisect.bisect_right(self.firsts, va) - 1
        before = self.segs[i] if i >= 0 else None
        after = self.segs[i + 1] if i + 1 < len(self.segs) else None
        if before and va <= before[6]:
            if va > before[2] or va < before[1]:
                return WEAK, [before[0]], 0
            j = bisect.bisect_left(self.solid, va)
            a, b = self.solid[max(0, j - 1)], self.solid[min(j, len(self.solid) - 1)]
            stray = [f for v, f in self.strays if a < v < b]
            return TWO_FILES if stray else INSIDE_FILE, [before[0]] + stray[:1], self.between(a, b)
        ends = [s for s in (before, after) if s]
        run = self.between(before[6], after[5]) if before and after else NEAR + 1
        if before and after and self.between(before[6], va) > run / 2:
            ends.reverse()                              # the nearer one first
        return TWO_FILES, [s[0] for s in ends], run

def place_file(va, name, directory, places, known):
    """(file or '', evidence, confidence, remark) of one function in this directory. known: the files of the solid pairs"""
    kind, f, mac_name = pair.get(va, (None, '', ''))
    # a template in our source whose Mac function is an ordinary one: the template is ours
    ours = kind in (CONTENT, EXTRA) and '?$' in name.split('@@')[0] and not name.split('@@')[0].endswith('@_STL')
    if shared_code(va, name) and not ours:
        return '', NO_FILE, '', ''
    short = lambda f: f.rsplit('/', 1)[1]
    evidence, near, run = places.at(va)
    here = [f for f in near if folder(f) == directory]
    alone = here[0] if evidence in (INSIDE_FILE, WEAK) and here else None
    c = file_class(name)
    elsewhere = c if c and c[1] and folder(c[0]) != directory else None
    c = c if c and folder(c[0]) == directory else None
    if kind in (CONTENT, EXTRA) and folder(f) == directory:
        remark = ''
        note = 'no template in the Mac program' if ours else ''
        home = mac_classes.get(mac_class(mac_name))
        if home and home[0] != f:
            remark = 'perhaps inline: its class is %s in %s' % ('only' if home[1] else 'mostly', short(home[0]))
        elif [f] != near[:1] and evidence == INSIDE_FILE or any(v == va for v, _ in places.strays):
            remark = 'the functions around it are in ' + short(near[0])
        elif kind == EXTRA and f not in near:
            remark = 'the functions around it are in ' + ' and '.join(map(short, near))
        elif places.alone(va):
            remark = 'the only pair of its file here, between ' + ' and '.join(map(short, places.alone(va)))
        if kind == EXTRA:
            return f, kind, FILE_GUESS[EXTRA], remark or note
        return f, kind, 'medium' if remark else FILE_GUESS[CONTENT], remark or note
    if evidence == INSIDE_FILE and alone:
        other = elsewhere or c
        if other and other[1] and other[0] != alone:
            return alone, evidence, 'low', 'its class is in ' + short(other[0])
        if kind and kind != SHARED and f != alone:
            return alone, evidence, 'low', 'its pair names ' + short(f)
        return alone, evidence, FILE_GUESS[evidence], ''
    if c and c[0] in here:
        return c[0], CLASS if c[1] else CLASS_MOST, FILE_GUESS[CLASS if c[1] else CLASS_MOST], ''
    if c and c[1]:
        return c[0], CLASS, 'low', 'the functions around it are in ' + ' and '.join(map(short, near))
    if kind == POSITION and folder(f) == directory and va not in several:
        return f, kind, FILE_GUESS[POSITION], '' if f in near else 'the functions around it are in ' + ' and '.join(map(short, near))
    if alone:
        return alone, WEAK, FILE_GUESS[WEAK], ''
    callers = {known[int(v, 16)] for v in fndb.get(va, {}).get('callers', '').split() if int(v, 16) in known}
    if len(callers) == 1 and next(iter(callers)) in here:
        return next(iter(callers)), CALLERS, FILE_GUESS[CALLERS], ''
    if not here or run > NEAR:
        return '', NONE, '', 'file unknown'
    return '', TWO_FILES, '', 'file unsure: ' + ' or '.join(map(short, here)) + ('' if len(here) > 1 else ' or another one')

# ---- start-up and exit code
VARIABLE = 'pair of its variable'
ONE_USER = 'its variable is used in one file'
GUESSED_USER = 'its variable is used in one file, by position'
HEADER = 'constants of one header'
INSIDE_START = 'between start-up code of one file'
NEAR_START = 'between start-up code of two files'
EXIT_OF = 'exit code of a function'
OBJECT = 'its variable belongs to a placed object'
START_CODE = 0xA6FF10
START_GUESS = {VARIABLE: 'medium', ONE_USER: 'medium', GUESSED_USER: 'medium', HEADER: 'medium', INSIDE_START: 'medium'}

class StartMap(FileMap):
    """The same for the table of start-up functions: a position is a number in that table"""
    between = staticmethod(lambda a, b: max(0, b - a - 1))

def start_files(known, place=None, hidden=()):
    """start-up function -> (file, evidence) by its own variables. known: the files of the solid pairs; place: the answer for an ordinary
    function; hidden: numbers to leave out"""
    variables = {int(r['va'], 16): r['source_file'] for r in table('names/mac64_variables.tsv') if r['class'] in ('sure', 'likely')}
    starts = sorted((r for r in start_rows if r['kind'] == 'start'), key=lambda r: int(r['order']))
    after, before = collections.defaultdict(list), collections.defaultdict(list)
    for a, b in zip(starts, starts[1:]):
        after[a['text']].append(b['text'])
        before[b['text']].append(a['text'])
    found, block = {}, []
    def close():
        files = {found[i][0] for i in block if i in found}
        if len(files) == 1:
            for i in block:
                found.setdefault(i, (next(iter(files)), HEADER))
    for i, r in enumerate(starts):
        if i not in hidden:
            named = {variables[int(v, 16)] for v in r['variables'].split() if int(v, 16) in variables}
            used = {known[int(u, 16)] for u in r['users'].split() if int(u, 16) in known}
            if len(named) == 1:
                found[i] = next(iter(named)), VARIABLE
            elif len(used) == 1:
                found[i] = next(iter(used)), ONE_USER
            elif place and not named and not used:      # no pair touches it: ask where the other functions lie
                guessed = {a[1] for a in (place(int(u, 16)) for u in r['users'].split()) if a[1] and a[3] in ('high', 'medium')}
                if len(guessed) == 1:
                    found[i] = next(iter(guessed)), GUESSED_USER
        x, y = starts[i - 1]['text'] if i else '', r['text']
        # the same two constants follow each other in three files or more, and never anything else: one header defines both
        if not (x and y and len(after[x]) >= 3 and set(after[x]) == {y} and set(before[y]) == {x}):
            close()
            block = []
        block.append(i)
    close()
    return found

def read_placed():
    """function -> (library, object, name, size), for the code that the build takes from public libraries"""
    with open(RECON + 'place/libs/ranges.txt', encoding='utf-8') as lines:
        found = (re.match(r'([0-9A-F]{8}) (\w+) text\s+# (\S+) ([^:\s]+):(\S*)', line) for line in lines)
        return {int(m[1], 16): (m[3], m[4], m[5], int(m[2], 16)) for m in found if m}

def object_file(lib, name):
    return '[%s]/%s.obj' % (lib.split('_')[0] if lib.startswith('stlport') else lib, re.sub(r'^m\d+_', '', name))

def start_code(known, place):
    """start-up or exit function -> (directory, file, evidence, confidence, remark). place: the answer for an ordinary function"""
    found, placed = start_files(known, place), read_placed()
    begins = sorted(placed)
    def object_of(va):
        begin = begins[max(bisect.bisect_right(begins, va) - 1, 0)]
        return placed[begin][:2] if begin <= va < begin + placed[begin][3] else None
    places = StartMap(sorted((i, f) for i, (f, _) in found.items()), [])
    result = {}
    for r in start_rows:
        va, of = int(r['va'], 16), [int(v, 16) for v in r['of'].split()]
        if r['order']:
            i = int(r['order'])
            evidence, near, _ = places.at(i)
            if i in found:
                file, own = found[i]
                fits = file in near
                result[va] = folder(file), file, own, START_GUESS[own] if fits else 'low', '' if fits else 'the start-up code around it is in ' + ' and '.join(f.rsplit('/', 1)[1] for f in near)
            elif evidence == INSIDE_FILE:
                result[va] = folder(near[0]), near[0], INSIDE_START, START_GUESS[INSIDE_START], ''
            else:
                same = len(near) == 2 and folder(near[0]) == folder(near[1])
                result[va] = folder(near[0]) if same else '', '', NEAR_START, '', 'file unsure: ' + ' or '.join(f.rsplit('/', 1)[1] if same else f for f in near) + ('' if len(near) > 1 else ' or another one')
        elif r['kind'] == 'exit' and len(of) == 1 and place(of[0])[0]:
            directory, file, _, confidence, remark = place(of[0])
            result[va] = directory, file, EXIT_OF, 'medium' if confidence == 'high' else confidence, '; '.join(filter(None, ['registered by %08X' % of[0], remark]))
        elif r['kind'] == 'exit' and len(of) == 1 and not START_CODE <= of[0]:
            result[va] = '', '', NONE, '', 'exit code registered by %08X, whose library is not known' % of[0]
        else:
            objects = {object_of(int(u, 16)) for u in r['users'].split()}
            if len(objects) == 1 and None not in objects:
                file = object_file(*next(iter(objects)))
                result[va] = folder(file), file, OBJECT, 'medium', ''
            else:
                result[va] = '', '', NONE, '', 'start-up or exit code, its variable is not known'
    return result

start_rows = table(HERE + 'initialisers.tsv')

# ---- the Intel region, what is linked after it, and the software renderer
THUNK = 'import thunk'

def module_code():
    """function -> (directory, file, evidence, confidence, remark), from modules.tsv"""
    result = {}
    for r in table(HERE + 'modules.tsv'):
        files = r['file'].split('|') if r['file'] else []
        for va in all_functions[bisect.bisect_left(all_functions, int(r['first'], 16)):bisect.bisect_right(all_functions, int(r['last'], 16))] + [
                va for va in kind if kind[va] != 'code' and int(r['first'], 16) <= va <= int(r['last'], 16)]:
            if len(files) == 1:
                result[va] = folder(files[0]), files[0], USE if r['evidence'] == 'use' else MODULE, r['confidence'], r['clue']
            elif files:
                result[va] = folder(files[0]), '', TWO_FILES, '', 'file unsure: ' + ' or '.join(f.rsplit('/', 1)[1] for f in files)
            else:
                result[va] = '', '', THUNK if r['clue'].startswith(THUNK) else NONE, '', r['clue']
    return result

def placed_objects():
    """rows of placed.tsv: what the build takes from public libraries, object by object"""
    sys.path.insert(0, 'tools')
    import gimex_modules
    records = {gimex_modules.stem(m[0]): m for m in gimex_modules.MODULES if m[0].startswith(('png', 'jpeg')) or m[1] == 'libircmt'}
    objects = collections.defaultdict(list)
    for va, (lib, name, function, _) in read_placed().items():
        objects[lib, name].append((va, function))
    rows = []
    for (lib, name), functions in sorted(objects.items(), key=lambda o: (o[0][0], o[1][0])):
        file, evidence = object_file(lib, name), 'placed object'
        confidence = 'high'
        record = records.get(gimex_modules.ALIAS.get(name, name))
        if lib == 'lua':
            file, evidence = 'GZFrame/Script/GZLua5/Lib/lua/%s.c' % name, 'placed object, and a file of the Mac tree'
        elif record and lib in gimex_modules.PLACED_LIBS and gimex_modules.REGION[0] <= functions[0][0] < gimex_modules.REGION[1]:
            file, evidence = '[%s]/%s' % (record[1], record[0].replace('\\', '/')), 'placed object and compile record'
        elif lib.startswith('scion'):                   # its object names are its own
            files = collections.Counter()
            for va, n in functions:                     # one vote each: the file of its class, else of its pair
                c, p = file_class(n), pair.get(va)
                if c or p and p[0] == CONTENT:
                    files[c[0] if c else p[1]] += 1
            file, votes = files.most_common(1)[0] if files else ('', 0)
            evidence = '%d of %d functions, by class or content pair' % (votes, len(functions)) if votes else ''
            confidence = '' if not votes else 'medium' if 2 * votes >= len(functions) > 1 else 'low'
        rows.append((lib, name, len(functions), '%08X' % functions[0][0], '%08X' % functions[-1][0], file, evidence, confidence))
    return rows

def outside(source, functions, own, late, notes, rows, open_rows):
    """the row of a source that lies wholly in start-up code, in the Intel region or after it"""
    look = []
    where = {va: late.get(va, ('', '', NONE, '', 'no library known')) for va in functions}
    if all(va not in late and shared_code(va, functions[va]) for va in own):
        where = {va: ('', '', NO_FILE, '', '') for va in functions}
    votes = collections.Counter(library(where[va][0]) for va in own if where[va][0])
    lost = len(own) - sum(votes.values())
    if votes and lost > max(votes.values()):
        notes.append('%d of %d own functions without a library, others in %s' % (lost, len(own), ', '.join(l for l, _ in votes.most_common())))
        votes.clear()
    target, file, evidence, confidence, file_confidence = '', '', NONE, 'none', ''
    file_evidence = min((where[va][2] for va in own if not where[va][0]), key=(NEAR_START, NO_FILE, THUNK, NONE).index) if not votes else ''
    if votes:
        lib = votes.most_common(1)[0][0]
        dirs = collections.Counter(where[va][0] for va in own if where[va][0] and library(where[va][0]) == lib)
        target = dirs.most_common(1)[0][0]
        here = [where[va] for va in own if where[va][0] == target]
        rank = ('high', 'medium', 'low', '').index
        best = min(here, key=lambda w: rank(w[3]))
        evidence, confidence = best[2], best[3] or ('medium' if best[2] == NEAR_START else 'low')
        inside = {va: (w[1], w[2], w[3], w[4]) for va, w in where.items() if va in own and w[0] and library(w[0]) == lib}
        files = collections.Counter(w[0] for w in inside.values() if w[0])
        mine = collections.Counter({f: n for f, n in files.items() if folder(f) == target})
        if mine:
            file = mine.most_common(1)[0][0]
            _, file_evidence, file_confidence, remark = min((w for w in inside.values() if w[0] == file), key=lambda w: rank(w[2]))
            notes.append(remark)
            lost = sum(not w[0] for w in inside.values())
            if lost:
                notes += sorted({w[3] for w in inside.values() if not w[0] and w[1] == TWO_FILES})
                notes.append('%d of %d own functions without a file' % (lost, len(inside)))
                if lost >= mine[file]:
                    file_confidence = 'low'
            if len(files) > 1:
                notes.append('own functions also in ' + ', '.join(f for f, _ in files.most_common() if f != file))
                look.append('several files')
                file_confidence = 'low'
        else:
            file_evidence = best[2]
            notes.append(best[4])
        if len(votes) > 1:
            notes.append('own functions also in ' + ', '.join(l for l, _ in votes.most_common() if l != lib))
            look.append('several libraries')
        elif len(dirs) > 1:
            notes.append('own functions also in ' + ', '.join(d for d in dirs if d != target))
            look.append('several directories')
        nowhere = len(own) - sum(votes.values())
        if nowhere:
            notes.append('%d of %d own functions without a library' % (nowhere, len(own)))
            look.append('partly unassigned')
        if len(votes) > 1 or nowhere:
            confidence, file_confidence = 'low', 'low' if file else ''
    else:
        notes += sorted({where[va][4] for va in own if where[va][4] and not where[va][0]})[:1]
        if file_evidence in (NEAR_START, NONE):
            look.append('unassigned')
    number = OUTSIDE.get(target) or (task(library(target)) if target else '')
    rows.append((source, target, number, evidence, confidence, file, file_evidence, file_confidence, len(functions),
                 sum(bool(w[0]) and library(w[0]) == library(target) for w in where.values()) if target else 0, '; '.join(filter(None, notes))))
    if look:
        for va in sorted(functions):
            d, f, e, _, remark = where[va]
            open_rows.append((', '.join(sorted(look, key=('several directories', 'several libraries', 'partly unassigned', 'unassigned', 'several files').index)), source, '%08X' % va, functions[va], 'yes' if va in own else 'no', d, e, f, e, remark))

# ---- main
GUESS = {CONTENT: 'high', MODULE: 'high', USE: 'medium', SHARED: 'medium', EXTRA: 'medium', POSITION: 'medium', BETWEEN: 'medium', LONG_RUN: 'low', WEAK: 'low', INNER_EDGE: 'low', EDGE: 'low', NONE: 'none'}

def name_address(source):
    m = re.search(r'(?<![0-9A-Fa-f])00([0-9A-Fa-f]{6})(?![0-9A-Fa-f])', os.path.basename(source))
    return int(m[1], 16) if m else None

def file_of_source(filed, directory, named, look):
    """(file, evidence, confidence, remarks) of a source from its functions in the library; the file is one of the target directory"""
    everywhere = collections.Counter(f for f, _, _, _ in filed.values() if f)
    votes = collections.Counter({f: n for f, n in everywhere.items() if folder(f) == directory})
    if not votes:
        best = min((e for f, e, _, _ in filed.values() if not f), key=FILE_ORDER.index, default=NONE)
        return '', best, '', sorted({r for _, e, _, r in filed.values() if e == best and r})[:1]
    top = max(votes.values())
    file = filed[named][0] if named in filed and votes[filed[named][0]] == top else next(f for f, n in votes.most_common() if n == top)
    here = [r for r in filed.values() if r[0] == file]
    best = min(here, key=lambda r: (('high', 'medium', 'low').index(r[2]), FILE_ORDER.index(r[1])))
    confidence, remarks = best[2], [best[3]] if best[3] else []
    nowhere = sum(not f for f, _, _, _ in filed.values())
    if nowhere:
        remarks.append('%d of %d own functions without a file' % (nowhere, len(filed)))
        confidence = 'low' if confidence == 'low' else 'medium'
    if len(everywhere) > 1:
        remarks.append('own functions also in ' + ', '.join(f for f in everywhere if f != file))
        look.append('several files')
        confidence = 'low'
    return file, best[1], confidence, remarks

def main():
    solid = solid_pairs()
    places = Map(solid, weak_points(solid))
    fixed = solid_files()
    file_places, known_files = FileMap(fixed, weak_files(fixed)), dict(fixed)
    region = {va: r['region'] for va, r in fndb.items()}
    lib_of = {va: library(d) for va, d in solid}
    class_home = collections.defaultdict(set)
    for va, d in solid:
        class_home[mac_class(pair[va][2])].add(d)
    class_home = {c: d for c, d in class_home.items() if c and len(d) == 1}
    def ordinary(va):
        name = names.get(va, '')
        directory = assign(va, places)[0]
        return (directory,) + (place_file(va, name, directory, file_places, known_files) if directory else ('', NONE, '', ''))
    names = {va: n for functions in sources.values() for va, n in functions.items()}
    modules = module_code()
    late = dict(modules)
    late.update(start_code(known_files, ordinary))
    rows, open_rows = [], []
    for source in sorted(list(sources) + no_rows, key=str.lower):
        functions = dict(sources.get(source, {}))
        notes, look = [], []
        named = name_address(source)
        if not functions:
            notes.append('no function in decompiled.txt' + (', address from the file name' if named else ''))
            functions = {named: ''} if named else {}
        found = {va: (modules[va][0], modules[va][2], '', None) if va in modules else assign(va, places) for va in functions}
        near = [va for va in functions if region.get(va) != 'library' and va <= LAST] or list(functions)
        ordinary_code = [va for va in near if va in modules or not shared_code(va, functions[va])]
        own = ordinary_code or near
        if functions and not ordinary_code:
            notes.append('template or compiler-made code only')
        if own and all(va in late or region.get(va) == 'library' or va > LAST for va in own):
            outside(source, functions, own, late, notes, rows, open_rows)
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
        lib = library(target) if target else ''
        filed = {va: modules[va][1:] if va in modules else place_file(va, functions[va], found[va][0], file_places, known_files) if found[va][0] else ('', NONE, '', '') for va in functions}
        file, file_evidence, file_confidence, more = file_of_source({va: filed[va] for va in own if found[va][0] and library(found[va][0]) == lib} if lib else {}, target, named, look)
        if file and (len(votes) > 1 or confidence == 'low' and file_evidence != INSIDE_FILE):
            file_confidence = 'low'                     # a guess in a doubtful directory; two fixed points of one file settle the directory too
        notes += more
        rows.append((source, target, task(lib) if lib else '', evidence, confidence, file, file_evidence, file_confidence,
                     len(functions), sum(library(found[va][0]) == lib for va in functions) if lib else 0, '; '.join(filter(None, notes))))
        if look and not functions:
            open_rows.append((', '.join(look), source, '', '', '', '', NONE, '', NONE, 'no function and no address known'))
        if look:
            for va in sorted(functions):
                d, e, remark, p = found[va]
                open_rows.append((', '.join(look), source, '%08X' % va, functions[va], 'yes' if va in own else 'no', d, e, filed[va][0], filed[va][1],
                                  '%s: %s in %s' % (p[0], p[2], p[1]) if p else remark))
    head = '# %s (work/libmap/sources.py). Directories and files are those of the 64-bit Mac edition, a candidate for the original ones.\n'
    out = {}
    out['sources.tsv'] = head % 'Where each integrated source belongs' + (
        '# evidence: of the strongest function in that directory. Only "content pair" and "compile record or function table" are evidence for the source itself; every other kind is a guess.\n'
        '# file: the original file, with its own evidence and confidence: high = a content pair, a compile record between two placed objects or a table of the software renderer names it; medium and low = a guess; empty = not known, see the remark.\n'
        '# "no file of its own": template code or code that the compiler makes. functions: in decompiled.txt; here: how many of them lie in this library.\n'
        'source\tdirectory\ttask\tevidence\tconfidence\tfile\tfile_evidence\tfile_confidence\tfunctions\there\tremark\n') + ''.join('\t'.join(map(str, r)) + '\n' for r in rows)
    out['sources_open.tsv'] = head % 'The functions of each source that needs a look before it is moved' + (
        '# own: no = template code or code that the compiler makes, of which the linker keeps one copy from the first object that has it.\n'
        'why\tsource\tva\tname\town\tdirectory\tevidence\tfile\tfile_evidence\tremark\n') + ''.join('\t'.join(r) + '\n' for r in open_rows)
    out['segments.tsv'] = head % 'Stretches of one directory, in link order' + (
        '# first, last: content pairs; wide_first, wide_last: with position-only pairs and class names at the ends.\n'
        'directory\tfirst\tlast\tpairs\tsame_dir\twide_first\twide_last\n') + ''.join(
        '%s\t%06X\t%06X\t%d\t%d\t%06X\t%06X\n' % tuple(s) for s in places.segs)
    out['placed.tsv'] = head % 'The objects that the build places from public libraries' + (
        '# file: [gimex] and [libircmt] are paths of the compile records; other names in brackets are object names, not original paths. For scion, whose object names are its own, the Mac file, a guess.\n'
        'library\tobject\tfunctions\tfirst\tlast\tfile\tevidence\tconfidence\n') + ''.join('\t'.join(map(str, r)) + '\n' for r in placed_objects())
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
