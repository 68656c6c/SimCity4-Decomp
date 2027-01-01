#!/usr/bin/env python3
"""How often does the position alone give the right directory? Hides content pairs and lets sources.py place them from the others.

Run from the repository root. An optional argument is pairs_without_position.tsv of issue #169: then only the hidden pairs
count that were also found without source file, neighbours and table slot, so the test does not rest on those clues."""
import collections, csv, random, sys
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
    """[(address, right directory, placed directory, evidence, unpaired functions to the next other library)]; hide: list of sets of addresses"""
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

def report(title, found):
    print('\n== %s: %d hidden pairs, %d placed' % (title, len(found), sum(bool(f[2]) for f in found)))
    placed = [(d, got, evidence, near) for _, d, got, evidence, near in found if got]
    right = lambda d, got: (s.library(d) == s.library(got), d == got)
    show('all', [('all',) + right(d, got) for d, got, _, _ in placed])
    show('by evidence', [(e,) + right(d, got) for d, got, e, _ in placed])
    show('by distance from another library', [('within 10 functions' if n <= 10 else 'further away',) + right(d, got) for d, got, _, n in placed])
    return placed, right

random.seed(1)
addresses = [va for va, _ in solid]
mixed = random.sample(addresses, len(addresses))
placed, right = report('one pair in five hidden, at random', run([set(mixed[i::5]) for i in range(5)]))
show('by library', [(s.library(d),) + right(d, got) for d, got, _, _ in placed])
report('stretches of 20 pairs hidden', run([{va for i, va in enumerate(addresses) if i // 20 % 5 == k} for k in range(5)]))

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
