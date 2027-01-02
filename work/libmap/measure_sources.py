#!/usr/bin/env python3
"""How often is a guessed directory or file right? Hides content pairs and lets sources.py place them from the others.

Run from the repository root. An optional argument is pairs_without_position.tsv of issue #169: then only the hidden pairs
count that were also found without source file, neighbours and table slot, so the test does not rest on those clues."""
import collections, multiprocessing, random, re, subprocess, sys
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
        found = pool.map(run, [[hidden] for hidden in at_random + in_stretches], chunksize=1)
        placed, right = report('one pair in five hidden, at random', sum(found[:5], []))
        show('by library', [(s.library(d),) + right(d, got) for d, got, _, _ in placed])
        report('stretches of 20 pairs hidden', sum(found[5:], []))
        # last, because it changes the names in its processes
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
