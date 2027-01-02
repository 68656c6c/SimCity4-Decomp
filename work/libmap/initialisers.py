#!/usr/bin/env python3
"""The start-up and exit code of the executable, and the variables behind it (docs/library-reconstruction.md, "Start-up code, the Intel region and the software renderer").

The compiler makes one small function for every variable with a constructor; the linker puts their addresses into one table, in link
order. Writes, beside this script, initialisers.tsv with one row per function:

    order      its number in that table; for parts and exit functions: of the start-up function it belongs to
    kind       start = in the table; stlport = in a table of its own, that of STLport; crt = in the table of C start-up functions of the
               run-time library; part = called by a start-up function; exit = destroys such a variable at the end of the program
    of         the function that calls a part or registers an exit function: start-up code, or an ordinary function with a static variable
    text       first constant that the function passes on: where it repeats in the same order, several files include the same header
    variables  the variables it touches
    users      the ordinary functions that touch the same variables

Reads work/reference.exe and work/fndb.tsv. Run from the repository root; sources.py reads the result. --check only compares."""
import bisect, collections, csv, re, struct, sys

OUT = 'work/libmap/initialisers.tsv'
START, EXIT, END = 0xA6FF10, 0xA799E1, 0xA7FA00        # start-up code; exit code
BASE, DATA, DATA_END = 0x400000, 0xB07000, 0xBC0000

with open('work/reference.exe', 'rb') as f:
    exe = f.read()
pe = struct.unpack_from('<I', exe, 0x3C)[0]
count, optional = struct.unpack_from('<H', exe, pe + 6)[0], struct.unpack_from('<H', exe, pe + 20)[0]
sections = [struct.unpack_from('<IIII', exe, pe + 24 + optional + 40 * i + 8) for i in range(count)]

def read(va, n):
    for _, rva, size, offset in sections:
        if BASE + rva <= va < BASE + rva + size:
            return exe[offset + va - BASE - rva:offset + va - BASE - rva + n]
    return b''

with open('work/fndb.tsv', encoding='utf-8') as f:
    rows = list(csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE))
size = {int(r['va'], 16): int(r['size'] or 0) for r in rows}
functions = sorted(size)

def function_at(va):
    i = bisect.bisect_right(functions, va) - 1
    return functions[i] if i >= 0 and va < functions[i] + max(size[functions[i]], 1) else None

def ours(va):
    return va is not None and (START <= va < END)

def pointers(va):
    """the addresses of functions from va on, up to the first value that is none; a zero ends each table"""
    found = []
    while (entry := struct.unpack('<I', read(va, 4))[0]) in size:
        found.append(entry)
        va += 4
    return found

table = pointers(0xB07004)
number = {va: i for i, va in enumerate(table)}
others = {va: name for name, first in (('crt', 0xB07C0C), ('stlport', 0xBBF000)) for va in pointers(first)}

# every address in the code: what each function touches and who touches a variable
text = next(s for s in sections if BASE + s[1] <= START < BASE + s[1] + s[2])
code, first = exe[text[3]:text[3] + text[2]], BASE + text[1]
touches, users, holders = collections.defaultdict(list), collections.defaultdict(set), collections.defaultdict(set)
for m in re.finditer(rb'(?s)(?=(..[\xA6-\xBB]\x00))', code):
    target = struct.unpack('<I', m[1])[0]
    f = function_at(first + m.start())
    if f is None:
        continue
    if DATA <= target < DATA_END and not ours(f):
        users[target].add(f)
    if ours(f):
        touches[f].append(target)
    if START <= target < END and target in size and code[m.start() - 1:m.start()] == b'\x68':    # push: registers an exit function
        holders[target].add(f)
for m in re.finditer(rb'(?s)[\xE8\xE9](?=(....))', code):
    target = (first + m.start() + 5 + struct.unpack('<i', m[1])[0]) & 0xFFFFFFFF
    f = function_at(first + m.start())
    if START <= target < END and target in size and f is not None and f != target:
        holders[target].add(f)

def chain(va):
    """start-up function that it belongs to, or None"""
    seen = set()
    while va not in number and va not in others:
        if va in seen or len(holders[va]) != 1:
            return None
        seen.add(va)
        va = next(iter(holders[va]))
    return va

def owns(va):
    return {t for t in touches[va] if DATA <= t < DATA_END and not START <= t < END}

family = collections.defaultdict(set)                   # start-up function -> variables of it, its parts and its exit code
for va in functions:
    if START <= va < END and chain(va):
        family[chain(va)] |= owns(va)

lines = []
for va in sorted(set(table) | set(others) | {f for f in functions if START <= f < END}):
    root, of = chain(va), sorted(holders[va])
    kind = 'start' if va in number else others[va] if va in others else 'exit' if va >= EXIT else 'part'
    mine = family[root] if root else owns(va)
    near = {u for t in mine for u in users[t]}
    constants = [t for t in touches[va] if 0xA80000 <= t < DATA]
    lines.append('%08X\t%s\t%s\t%s\t%s\t%s\t%s\n' % (
        va, number.get(root, ''), kind, '' if kind in ('start', 'crt', 'stlport') else ' '.join('%08X' % f for f in of),
        '%08X' % min(constants[:2]) if constants else '', ' '.join('%08X' % t for t in sorted(mine)), ' '.join('%08X' % u for u in sorted(near))))
text = ('# Start-up and exit code of the executable, with the variables behind it (work/libmap/initialisers.py).\n'
        '# order: place in the table of start-up functions, which is in link order; of: the function that calls or registers it; users: ordinary functions that touch the same variables.\n'
        'va\torder\tkind\tof\ttext\tvariables\tusers\n') + ''.join(lines)
try:
    old = open(OUT, encoding='utf-8').read()
except FileNotFoundError:
    old = ''
kinds = collections.Counter(l.split('\t')[2] for l in lines)
print('%d functions (%s)%s' % (len(lines), ', '.join('%s %d' % k for k in sorted(kinds.items())), '' if old == text else ', changed'))
if '--check' in sys.argv:
    sys.exit(old != text)
with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
    f.write(text)
