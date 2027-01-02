#!/usr/bin/env python3
"""How often is a guessed directory or file right? Hides content pairs and lets sources.py place them from the others.

Run from the repository root. An optional argument is pairs_without_position.tsv of issue #169: then only the hidden pairs
count that were also found without source file, neighbours and table slot, so the test does not rest on those clues."""
import collections, contextlib, functools, io, multiprocessing, random, re, subprocess, sys
sys.path.insert(0, 'work/libmap')
import sources as s

solid = s.solid_pairs()
truth = None
if len(sys.argv) > 1:
    truth = {int(r['va'], 16): s.folder(r['source_file']) for r in s.table(sys.argv[1])}

def show(title, rows):
    """rows: (group, library right, directory right)"""
    print(title)
    groups = collections.defaultdict(list)
    for group, lib, directory in rows:
        groups[group].append((lib, directory))
    for group in sorted(groups):
        g = groups[group]
        print('  %-44s %6d   library %5.1f%%   directory %5.1f%%' % (group, len(g), 100 * sum(a for a, _ in g) / len(g), 100 * sum(b for _, b in g) / len(g)))

def run(hide):
    """[(address, right directory, placed directory, evidence, unpaired functions to the next other library)]; hide: sets of addresses"""
    result = []
    for hidden in hide:
        rest = [(va, d) for va, d in solid if va not in hidden]
        kept = dict(s.pair)
        for va in hidden:
            del s.pair[va]
        weak = [(va, d) for va, d in s.weak_points(rest) if va not in hidden]
        s.pair.update(kept)
        places = s.Map(rest, weak)
        ends = [(a[2], b[1]) for a, b in zip(places.segs, places.segs[1:]) if s.library(a[0]) != s.library(b[0])]
        for va, d in solid:
            if va in hidden and (truth is None or va in truth):
                directory, evidence, _ = places.at(va)
                near = min(s.functions_between(va, a) if va < a else 0 if va < b else s.functions_between(b, va) for a, b in ends)
                result.append((va, d, directory, evidence, near))
    return result

names = {va: name for functions in s.sources.values() for va, name in functions.items()}

BEFORE = '4396a9d9f'                                    # 29 December 2026, before names of the Mac pairs came into the sources

def older_names():
    """names that do not come from the Mac pairs: those of BEFORE, none where it has none"""
    old = subprocess.run(['git', 'show', BEFORE + ':reconstruction/decompiled.txt'], capture_output=True, encoding='utf-8')
    if old.returncode:
        sys.exit('commit %s is needed for its names: %s' % (BEFORE, old.stderr))
    found = {int(m[1], 16): m[4] for m in map(s.LINE.match, old.stdout.splitlines()) if m and m[3] in (None, 'text')}
    return {va: found.get(va, 'FUN_%08x' % va) for va, name in names.items() if not s.shared_code(va, name)}
fixed = s.solid_files()

def place_files(job):
    """[(right file, placed file, evidence, confidence, near ones, unpaired functions between the two fixed points)] of the hidden pairs;
    job: (hidden addresses, the fixed points to use, no other pairs at all?). The directory comes from the position too"""
    hidden, points, only, older = job
    for functions in s.sources.values():
        functions.update({va: older[va] for va in functions if va in older})
    names.update(older)
    points = [(va, f) for va, f in points if va not in hidden]
    kept, shown = dict(s.pair), {va for va, _ in points}
    right = {va: kept[va][1] for va in hidden}
    for va, p in kept.items():
        if va not in shown and (only or p[0] == s.CONTENT):
            del s.pair[va]
    rest = [(va, s.folder(f)) for va, f in points if va in s.pair]
    places = s.Map(rest, s.weak_points(rest))
    files = s.FileMap(points, s.weak_files(points))
    result = []
    for va in sorted(hidden):
        if truth is None or va in truth:
            file, evidence, confidence, _ = s.place_file(va, names.get(va, s.fndb[va]['name'] if va in s.fndb else ''), places.at(va)[0], files, dict(points))
            _, near, run = files.at(va)
            result.append((right[va], file, evidence, confidence, near, run))
    s.pair.update(kept)
    return result

def report_files(title, found):
    print('\n== files, %s: %d hidden pairs, %d with a file' % (title, len(found), sum(bool(f[1]) for f in found)))
    def table(group, rows):
        count = collections.defaultdict(list)
        for r in rows:
            count[group(r)].append(r[0] == r[1])
        for g in sorted(count):
            print('  %-44s %6d   right file %5.1f%%' % (g, len(count[g]), 100 * sum(count[g]) / len(count[g])))
    placed = [r for r in found if r[1]]
    table(lambda r: r[2] + ', ' + r[3], placed)
    table(lambda r: 'inside, %s unpaired between the two' % ('0 to 10' if r[5] <= 10 else '11 to 30' if r[5] <= 30 else 'more than 30'), [r for r in placed if r[2] == s.INSIDE_FILE])
    two = [r for r in found if r[2] == s.TWO_FILES]
    print('  %-44s %6d   one of those named %5.1f%%, the first %5.1f%%' % (s.TWO_FILES, len(two), 100 * sum(r[0] in r[4] for r in two) / len(two), 100 * sum(r[0] == r[4][0] for r in two) / len(two)))
    return lambda: table(lambda r: '%-36s %s' % (s.library(s.folder(r[0])), r[3]), placed)

def fifths(addresses):
    """five sets at random, and five of whole stretches of 20"""
    mixed = random.sample(addresses, len(addresses))
    return [set(mixed[i::5]) for i in range(5)], [{va for i, va in enumerate(addresses) if i // 20 % 5 == k} for k in range(5)]

def report(title, found):
    print('\n== %s: %d hidden pairs, %d placed' % (title, len(found), sum(bool(f[2]) for f in found)))
    placed = [(d, got, evidence, near) for _, d, got, evidence, near in found if got]
    right = lambda d, got: (s.library(d) == s.library(got), d == got)
    show('all', [('all',) + right(d, got) for d, got, _, _ in placed])
    show('by evidence', [(e,) + right(d, got) for d, got, e, _ in placed])
    show('by distance from another library', [('within 10 functions' if n <= 10 else 'further away',) + right(d, got) for d, got, _, n in placed])
    return placed, right

def text_of(report):
    """what a report prints, for the pool"""
    text = io.StringIO()
    with contextlib.redirect_stdout(text):
        report()
    return text.getvalue()

def report_start_up():
    """start-up code: known functions hidden and placed from the others; two kinds of evidence against each other"""
    random.seed(1)                                      # here too: this runs in a process of its own
    known = dict(fixed)
    places = s.Map(solid, s.weak_points(solid))
    files = s.FileMap(fixed, s.weak_files(fixed))
    @functools.lru_cache(None)
    def ordinary(va):
        directory = places.at(va)[0] if va not in s.pair else s.assign(va, places)[0]
        return (directory,) + (s.place_file(va, names.get(va, ''), directory, files, known) if directory else ('', s.NONE, '', ''))
    found = s.start_files(known, ordinary)
    own = sorted(i for i, (_, e) in found.items() if e != s.HEADER)
    print('\n== start-up code: %d functions, %d with a file of their own' % (sum(r['kind'] == 'start' for r in s.start_rows), len(own)))
    for title, sets in (('one in five hidden', fifths(own)[0]), ('stretches of 10 hidden', [{i for n, i in enumerate(own) if n // 10 % 5 == k} for k in range(5)])):
        rows = []
        for hidden in sets:
            rest = s.start_files(known, ordinary, hidden)
            by_place = s.StartMap(sorted((i, f) for i, (f, _) in rest.items()), [])
            for i in hidden:
                right, (evidence, near, _) = found[i][0], by_place.at(i)
                if i in rest:
                    rows.append((s.HEADER, rest[i][0] == right, True))
                elif evidence == s.INSIDE_FILE:
                    rows.append((s.INSIDE_START, near[0] == right, True))
                elif len(near) == 2 and s.folder(near[0]) == s.folder(near[1]):
                    rows.append(('between two files of one directory', right in near, s.folder(right) == s.folder(near[0])))
                else:
                    rows.append(('between two directories', right in near, s.folder(right) in map(s.folder, near)))
        print(' ' + title)
        for e in sorted({r[0] for r in rows}):
            g = [r for r in rows if r[0] == e]
            print('  %-44s %6d   file%s %5.1f%%%s' % (e, len(g), ' one of the two' if 'two' in e else '', 100 * sum(r[1] for r in g) / len(g),
                                                     '   directory %5.1f%%' % (100 * sum(r[2] for r in g) / len(g)) if 'two' in e else ''))
    pairs = [r for r in s.table('names/mac64_variables.tsv') if r['class'] in ('sure', 'likely')]
    variables = {int(r['va'], 16): r['source_file'] for r in pairs}
    by_content = {int(r['va'], 16) for r in pairs if {'text', 'table', 'value'} & set(r['clues'].split(','))}  # the others were found through their users or place
    count = collections.Counter()
    for r in s.start_rows:
        if r['kind'] == 'start':
            users = [int(u, 16) for u in r['users'].split()]
            named = {variables[int(v, 16)] for v in r['variables'].split() if int(v, 16) in variables}
            used = {known[u] for u in users if u in known}
            guessed = {a[1] for a in (ordinary(u) for u in users if u not in known) if a[1] and a[3] in ('high', 'medium')}
            if len(named) == len(used) == 1:
                own_clue = any(int(v, 16) in by_content for v in r['variables'].split())
                count['the one file that uses it, against the pair of the variable' + (', found by content' if own_clue else ', found by its users or place'), named == used] += 1
            if len(guessed) == 1 and (len(named) == 1 or len(used) == 1):
                count['the one file by position, against the pair or the user', guessed == (named if len(named) == 1 else used)] += 1
    for title in sorted({k for k, _ in count}):
        print('  %-88s %4d of %d agree' % (title, count[title, True], count[title, True] + count[title, False]))

def report_modules():
    """the Intel region: are the placed objects in the order of the compile records, and who reaches the functions of modules.tsv?"""
    sys.path.insert(0, 'tools')
    import gimex_modules as g
    index = {g.stem(m[0]): i for i, m in enumerate(g.MODULES) if m[0].startswith(('png', 'jpeg')) or m[1] == 'libircmt'}
    placed = {}
    with open(s.RECON + 'place/libs/ranges.txt', encoding='utf-8') as lines:
        for line in lines:
            m = re.match(r'([0-9A-F]{8}) \w+ text\s+# (\S+) ([^:\s]+):', line)
            if m and m[2] in g.PLACED_LIBS and g.REGION[0] <= int(m[1], 16) < g.REGION[1]:
                name = g.ALIAS.get(m[3], m[3])
                if name in index:
                    placed[int(m[1], 16)] = index[name]
    order = [placed[va] for va in sorted(placed)]
    wrong = sum(a > b and sorted(order)[i] != a for i, (a, b) in enumerate(zip(order, order[1:])))
    print('\n== Intel region: %d functions of %d placed objects, %d out of the order of the records' % (len(order), len(set(order)), wrong))
    callees = collections.defaultdict(set)
    for va, r in s.fndb.items():
        for caller in r['callers'].split():
            callees[int(caller, 16)].add(va)
    def reach(roots):
        seen, todo = set(roots), list(roots)
        while todo:
            for va in callees[todo.pop()]:
                if g.REGION[0] <= va < 0xA640C0 and va not in seen and va not in placed:
                    seen.add(va)
                    todo.append(va)
        return seen
    write, read = reach((0xA10840, 0xA108E0, 0xA10920)), reach((0xA10970, 0xA10AC0, 0xA10B30, 0xA10BC0, 0xA120F0, 0xA12130))
    for r in s.table(s.HERE + 'modules.tsv'):
        here = [va for va in s.all_functions if int(r['first'], 16) <= va <= int(r['last'], 16) and (va in write or va in read)]
        if r['file'].startswith('[') and here and int(r['first'], 16) > 0xA1D000:
            print('  %-48s reached only from .fsh write %3d, only from read %3d, from both %3d' % (
                r['file'], sum(va not in read for va in here), sum(va not in write for va in here), sum(va in read and va in write for va in here)))
    renderer = s.module_code()
    agree = collections.Counter((p[0], p[1] == renderer[va][1]) for va, p in s.pair.items() if va in renderer and 'SoftRender' in renderer[va][1])
    print('== software renderer against the pairs there: ' + ', '.join('%s %d of %d' % (k, agree[k, True], agree[k, True] + agree[k, False]) for k in sorted({k for k, _ in agree})))

if __name__ == '__main__':
    random.seed(1)
    addresses = [va for va, _ in solid]
    at_random, in_stretches = fifths(addresses)
    tests = [('one pair in five hidden, at random', at_random, fixed), ('stretches of 20 pairs hidden', in_stretches, fixed)]
    if truth:                                               # nothing but the independent pairs is known at all
        independent = [(va, f) for va, f in fixed if va in truth and va in s.pair]
        tests.append(('only independent pairs known, one in five hidden', fifths([va for va, _ in independent])[0], independent))
    older = older_names()
    with multiprocessing.get_context('spawn' if sys.platform == 'win32' else 'fork').Pool(5) as pool:
        last = pool.apply_async(text_of, (report_start_up,)), pool.apply_async(text_of, (report_modules,))
        found = pool.map(run, [[hidden] for hidden in at_random + in_stretches], chunksize=1)
        placed, right = report('one pair in five hidden, at random', sum(found[:5], []))
        show('by library', [(s.library(d),) + right(d, got) for d, got, _, _ in placed])
        report('stretches of 20 pairs hidden', sum(found[5:], []))
        last = [text.get() for text in last]
        # after the others, because it changes the names in its processes
        results = pool.map(place_files, [(hidden, points, i == 2, older) for i, (_, sets, points) in enumerate(tests) for hidden in sets], chunksize=1)
    for i, (title, _, _) in enumerate(tests):
        by_library = report_files(title, sum(results[5 * i:5 * i + 5], []))
        if i == 0:
            by_library()

    # a check that needs no pair of the function itself: its class name against the directories of that class's paired methods
    places = s.Map(solid, s.weak_points(solid))
    classes = collections.defaultdict(set)
    for va, d in solid:
        classes[s.mac_class(s.pair[va][2])].add(d)
    rows = []
    for functions in s.sources.values():
        for va, name in functions.items():
            known = classes.get(s.windows_class(name) or '-', ())
            directory, evidence, _ = places.at(va)
            if va not in s.pair and not s.shared_code(va, name) and len(known) == 1 and directory and evidence != s.WEAK:
                rows.append((evidence, s.library(directory) == s.library(next(iter(known))), directory in known))
    print('\n== unpaired functions with a class name')
    show('agree with the class', rows)

    # the same for files: small functions without a pair, which the hidden pairs above may not stand for
    files, rows = s.FileMap(fixed, s.weak_files(fixed)), collections.Counter()
    for functions in s.sources.values():
        for va, name in functions.items():
            c = s.file_class(name)
            evidence, near, _ = files.at(va)
            if va not in s.pair and not s.shared_code(va, name) and c and c[1] and evidence == s.INSIDE_FILE:
                rows[c[0] == near[0]] += 1
    print('  %-44s %6d   same file %5.1f%%' % (s.INSIDE_FILE, sum(rows.values()), 100 * rows[True] / sum(rows.values())))

    # the order of the files, which the placing does not use: names ascend inside most directories
    segs = files.segs
    steps = [(a[0].lower() < b[0].lower(), min(a[3], b[3]) == 1) for a, b in zip(segs, segs[1:]) if s.folder(a[0]) == s.folder(b[0]) and '/lua/' not in a[0]]
    print('\n== names of the files ascend from one stretch to the next of the same directory')
    for title, rows in (('all', steps), ('one of the two has a single fixed point', [x for x in steps if x[1]])):
        print('  %-44s %6d   ascending %5.1f%%' % (title, len(rows), 100 * sum(up for up, _ in rows) / len(rows)))
    print(''.join(last), end='')
