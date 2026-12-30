"""origfiles: the original source file, header and signature of a function, from the debug map of the Mac x86 build.

    origfiles build [--symbols PATH]     work/gx/winmac.tsv + the Mac symbol table -> work/gx/origfiles.tsv
    origfiles show <VA> [VA ...]         what is known about functions
    origfiles units [--min N]            original files against our files: where one original file is spread over ours
    origfiles headers                    functions the original defined in a header (inline), by header
    origfiles params [--out F]           parameter lists of our sources against the original signatures

The Mac x86 executable carries a debug map (no types, no line numbers): for every function the translation unit it was compiled
in (N_SO), the file its code came from when that is another one, i.e. a header (N_SOL), and its mangled name, which holds the
types of its parameters. work/gx/winmac.tsv pairs Windows functions with Mac functions; this adds what the map says about the
Mac side. The pairing is the weak link, not the map: a row is as right as its winmac row (docs/name-evidence.md has the measured
rates). The Mac build is another compiler and a later code state: a function that is inline there need not be inline in the
Windows build, and a few signatures changed for the port. Everything here is evidence for people and tools, never an instruction.

Symbol table: ext/mac/artifacts/symbols/mac/x86/symbols.tsv, from the package sc4-mac-symbol-analysis of the community archive
(docs/external_sources.md). Columns of origfiles.tsv: win_va, mac_va, method (of the pairing), signature (demangled, with
parameter types), unit (original source file, relative to the build root), header (set when the code came from another file).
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
SYMBOLS = os.path.join('ext', 'mac', 'artifacts', 'symbols', 'mac', 'x86', 'symbols.tsv')
WINMAC = os.path.join('work', 'gx', 'winmac.tsv')
OUT = os.path.join('work', 'gx', 'origfiles.tsv')
DEPOT = re.compile(r'^/AspyrBuild/depot/SC4RH/')
N_SO, N_FUN, N_SOL, N_ENSYM = '64', '24', '84', '4e'


def tidy(path):
    """Path relative to the build root, without `Libraries/../`."""
    path = DEPOT.sub('', path)
    if path.startswith('/') or not path:
        return path
    return os.path.normpath(path).replace(os.sep, '/')


def debug_map(rows):
    """{mac address: (mangled, demangled, unit, header)} from the rows of symbols.tsv (index, type, section, description,
    address, name, demangled, ...). header is '' when the code is from the unit itself."""
    out, unit, cur = {}, '', None
    for x in rows:
        if len(x) < 7:
            continue
        t = x[1]
        if t == N_SO:
            unit, cur = tidy(x[5]), None
        elif t == N_FUN and x[5]:
            cur = x[4].lower()
            out[cur] = [x[5], x[6], unit, None]
        elif t == N_SOL and cur and out[cur][3] is None:
            out[cur][3] = tidy(x[5])
        elif t == N_ENSYM:
            cur = None
    for v in out.values():
        v[3] = '' if v[3] in (None, v[2]) else v[3]
    return {k: tuple(v) for k, v in out.items()}


def read_symbols(path):
    csv.field_size_limit(10 ** 9)
    with open(path, encoding='utf-8', errors='replace', newline='') as f:
        r = csv.reader(f, delimiter='\t', quoting=csv.QUOTE_NONE)
        next(r, None)
        yield from r


def build(symbols, winmac, out):
    dm = debug_map(read_symbols(symbols))
    rows, miss = [], 0
    with open(winmac, encoding='utf-8') as f:
        next(f)
        for line in f:
            c = line.rstrip('\n').split('\t')
            if len(c) < 4:
                continue
            m = dm.get(c[1].lower())
            if not m:
                miss += 1
                continue
            rows.append((c[0].upper(), c[1].lower(), c[3], m[1] if '(' in m[1] else m[0], m[2], m[3]))
    rows.sort()
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('win_va\tmac_va\tmethod\tsignature\tunit\theader\n')
        for r in rows:
            f.write('\t'.join(r) + '\n')
    return rows, miss, len(dm)


def load(path=None):
    """{win_va: {mac_va, method, signature, unit, header}}"""
    out = {}
    try:
        with open(path or os.path.join(ROOT, OUT), encoding='utf-8') as f:
            head = next(f).rstrip('\n').split('\t')
            for line in f:
                c = line.rstrip('\n').split('\t')
                out[c[0]] = dict(zip(head[1:], c[1:]))
    except OSError:
        raise SystemExit('origfiles: %s is not there; run `origfiles build` first' % OUT)
    return out


def ours(root=None):
    """{win_va: our source path (src/...)} from reconstruction/decompiled.txt"""
    out = {}
    with open(os.path.join(root or ROOT, 'reconstruction', 'decompiled.txt'), encoding='utf-8', errors='replace') as f:
        for line in f:
            if re.match(r'[0-9A-Fa-f]{8}\b', line):
                m = re.search(r'\s(src/\S+)\s*$', line)
                if m:
                    out.setdefault(line[:8].upper(), m.group(1))
    return out


OPERATOR = re.compile(r'\boperator\s*(?:\(\s*\)|\[\s*\]|[^\w\s(\[]+)')     # the name of an operator function, with its symbol
ENUM = re.compile(r'(?:[eEt][A-Z]\w*|\w+(?:Type|Mode|State|Style|Flags?))\Z')  # how the original names its enums; a name is all there is
INTEGER = r'(u32|i32|u16|i16|u8|i8|bool|char)'


def next_group(sig, start):
    """Index of the next `(` from start that is not inside template arguments, -1 when there is none."""
    depth = 0
    for k in range(start, len(sig)):
        ch = sig[k]
        if ch == '(' and depth == 0:
            return k
        depth = depth + 1 if ch == '<' else max(0, depth - 1) if ch == '>' else depth
    return sig.find('(', start) if depth else -1


def param_span(sig):
    """(i, j): the brackets of the parameter list in a demangled signature or a C++ function header, None when it has none.
    The list is the bracket group that follows the function name: not `(anonymous namespace)::`, which a `::` follows, not a
    group inside template arguments (`cA<void (*)(int)>::F(long)`), not the `()` or `<` of an operator's name and not the
    brackets of a macro in front of the declaration."""
    name = OPERATOR.search(sig)
    i = sig.find('(', name.end()) if name else next_group(sig, 0)
    while True:
        if i < 0:
            return None
        depth, j = 0, i
        for j in range(i, len(sig)):
            depth += sig[j] in '(<['
            depth -= sig[j] in ')>]'
            if depth == 0:
                break
        rest = sig[j + 1:]
        if rest.lstrip().startswith('::') and not name:        # `(anonymous namespace)::cX::Parse(...)`: a scope, not the list
            i = next_group(sig, j + 1)
            continue
        after = re.match(r'\s*(\w+)', rest)                    # `EXPORT(int) void f(...)`: a macro's brackets, not the list
        if after and after.group(1) not in ('const', 'throw', 'volatile') and '(' in rest:
            i = sig.find('(', j + 1) if name else next_group(sig, j + 1)
            continue
        return i, j


def before_params(sig):
    """The text in front of the parameter list: scope and name of a signature. All of it when there is no list."""
    span = param_span(sig)
    return sig[:span[0]] if span else sig


def split_params(sig):
    """Parameter types of a demangled signature or of a C++ function header, as a list of strings; None when it has none."""
    sig = re.sub(r'\b__declspec\s*\([^()]*\)', ' ', sig)       # not the parameter list
    span = param_span(sig)
    if not span:
        return None
    i, j = span
    inner, out, depth, cur = sig[i + 1:j], [], 0, ''
    for ch in inner:
        depth += ch in '(<['
        depth -= ch in ')>]'
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    out.append(cur)
    out = [x.strip() for x in out]
    return [] if out in ([''], ['void']) else out


SAME = [(r'\bunsigned long\b|\bunsigned int\b|\buint32_t\b|\bUINT\b|\bDWORD\b|\bulong\b|\buint\b|\bu32\b', 'u32'),
        (r'\b(?:signed )?long\b|\bint32_t\b|\bint\b|\bs32\b', 'i32'),
        (r'\bunsigned short\b|\buint16_t\b|\bu16\b', 'u16'), (r'\bshort\b|\bint16_t\b', 'i16'),
        (r'\bunsigned char\b|\buint8_t\b|\bu8\b', 'u8'), (r'\bsigned char\b|\bint8_t\b', 'i8'),
        (r'\bunsigned\b', 'u32'),                                  # plain `unsigned`
        (r'\bstruct\b|\bclass\b|\benum\b|\b__thiscall\b|\b__cdecl\b|\b__stdcall\b', '')]


def norm_type(t, named=False):
    """A parameter type in a form both spellings share: no parameter name, east const, fixed integer names, no spaces."""
    t = cxx.bare_text(t.split('=')[0])
    if named:                                                  # ours: `const cRZRect &area` -> drop the name
        t = re.sub(r'(?<=[\w*&>\]])\s*\b(?!const\b|unsigned\b|signed\b|long\b|int\b|short\b|char\b|float\b|double\b|bool\b|void\b|__int64\b|__int32\b|__int16\b|__int8\b)[A-Za-z_]\w*\s*(\[[^\]]*\])?\s*$',
                   lambda m: '*' if m.group(1) else '', t.strip()) if re.search(r'[\s*&>]\w+\s*(\[[^\]]*\])?\s*$', t.strip()) else t
    for pat, to in SAME:
        t = re.sub(pat, to, t)
    t = re.sub(r'\s+', ' ', t).strip()
    t = re.sub(r'\bconst\s+((?:(?!const\b)[\w:])+(?:<[^<>]*>)?)', r'\1 const', t)    # west const to east: const T -> T const
    t = re.sub(r'\s*\bconst\s*$', '', t)                      # of the parameter itself: no part of the signature
    t = re.sub(r'\bconst\b', '#c', t)
    return re.sub(r'\s+', '', t)


def kind(t):
    """Coarse class of a normalised type: what a wrong draft usually gets wrong."""
    while t.endswith('#c'):
        t = t[:-2]
    if t.endswith(('*', '&')):
        return 'pointer'
    if re.match(r'(float|double)', t):
        return 'float'
    if re.match(INTEGER, t):
        return 'integer'
    return 'object'


def enum(raw, t):
    """Whether a parameter type is an enum, as far as its text says: `enum X` in ours, or a by-value type named as the original
    names its enums (eNetworkType, tPathType, WealthType). The Mac symbols hold no types, so the name is the only evidence."""
    return kind(t) == 'object' and bool(re.search(r'\benum\b', raw) or ENUM.match(re.split(r'::', t)[-1]))


def passed_alike(x, y, a, b):
    """An enum against an integer: another type, passed the same way (one stack slot, by value)."""
    return {kind(x), kind(y)} == {'object', 'integer'} and (enum(a, x) if kind(x) == 'object' else enum(b, y))


def compare_params(orig_sig, our_head):
    """('same' | 'stand-in' | 'count' | 'kind' | 'type' | 'unknown', detail)"""
    if re.match(r'(?:std|__gnu_cxx|_STL)::', orig_sig):
        return 'unknown', 'library template: the Mac build uses another standard library'
    if '~' in before_params(orig_sig):
        return 'unknown', 'destructor: cl adds a hidden flag to the deleting form'
    a, b = split_params(orig_sig), split_params(our_head)
    if a is None or b is None:
        return 'unknown', ''
    if a and a[-1] == '...':
        return 'unknown', 'variadic'
    if re.search(r'\bundefined\d*\b', our_head):
        return 'unknown', 'ours has a placeholder type (undefinedN)'
    before = re.sub(r'\b__declspec\s*\([^()]*\)', ' ', our_head).split('(')[0]
    stand_in = bool(re.search(r'\b__fastcall\b', before)) and '::' not in before and '::' in before_params(orig_sig)
    if stand_in:
        # a member written as a free __fastcall function: `this` in ecx comes first, and a filler for edx behind it when the
        # member has parameters on the stack. Whether the original is a member at all (and not a static one or a function in
        # a namespace) the signature does not say, so such a pair is never called the same.
        if len(b) <= len(a):
            return 'count', '%d in the original and `this`, %d in ours' % (len(a), len(b))
        b = b[1:]
        if len(b) == len(a) + 1 and re.search(r'(?:\b_?e?dx\w*|\bunused\w*|\bdummy\w*|\b_\w*|^\s*(?:int|void\s*\*|unsigned(?: int)?)\s*)$', b[0], re.I):
            b = b[1:]
    if len(a) != len(b):
        return 'count', '%d in the original, %d in ours' % (len(a), len(b))
    na, nb = [norm_type(x) for x in a], [norm_type(x, True) for x in b]
    for i, (x, y) in enumerate(zip(na, nb)):
        if kind(x) != kind(y) and not passed_alike(x, y, a[i], b[i]):
            return 'kind', 'parameter %d: %s, ours %s' % (i + 1, a[i], b[i])
    for i, (x, y) in enumerate(zip(na, nb)):
        if x != y:
            return 'type', 'parameter %d: %s, ours %s' % (i + 1, a[i], b[i])
    if stand_in:
        return 'stand-in', 'the same if the first parameter of ours is `this`'
    return 'same', ''


def params_report(root=None, table=None, say=lambda s: None):
    """[(win_va, verdict, detail, signature, our file)] for every paired function that one of our sources places."""
    root = root or ROOT
    table = table if table is not None else load()
    place = ours(root)
    by_file = collections.defaultdict(list)
    for va, row in table.items():
        if va in place and '(' in row['signature']:
            by_file[place[va]].append(va)
    out = []
    for n, (path, vas) in enumerate(sorted(by_file.items())):
        if n % 2000 == 0:
            say('%d of %d sources' % (n, len(by_file)))
        try:
            with open(os.path.join(root, 'reconstruction', path), 'rb') as f:
                src = cxx.Source(f.read().decode('latin-1'))
        except OSError:
            continue
        for va in vas:
            spans = src.placed.get(va)
            if not spans or src.unread:
                out.append((va, 'unknown', 'not found in the source', table[va]['signature'], path))
                continue
            head = src.code[spans[0]['a']:spans[0]['b']]
            verdict, detail = compare_params(table[va]['signature'], head)
            out.append((va, verdict, detail, table[va]['signature'], path))
    return out


def main(argv):
    p = argparse.ArgumentParser(prog='origfiles', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('command', choices=('build', 'show', 'units', 'headers', 'params'))
    p.add_argument('vas', nargs='*')
    p.add_argument('--symbols', default=os.path.join(ROOT, SYMBOLS))
    p.add_argument('--out')
    p.add_argument('--min', type=int, default=8)
    a = p.parse_args(argv)
    if a.command == 'build':
        if not os.path.isfile(a.symbols):
            print('origfiles: %s is not there (docs/external_sources.md: the Mac symbol package); or give --symbols' % a.symbols)
            return 5
        rows, miss, n = build(a.symbols, os.path.join(ROOT, WINMAC), os.path.join(ROOT, OUT))
        print('%d functions of the Mac debug map; %d paired Windows functions written to %s, %d pairs without a map record' % (
            n, len(rows), OUT.replace(os.sep, '/'), miss))
        print('  %d with parameter types, %d original source files, %d from a header (%d headers)' % (
            sum('(' in r[3] for r in rows), len({r[4] for r in rows}), sum(bool(r[5]) for r in rows), len({r[5] for r in rows if r[5]})))
        return 0
    table = load()
    if a.command == 'show':
        place = ours()
        for v in a.vas:
            v = v.upper().replace('0X', '').zfill(8)
            r = table.get(v)
            print('%s  %s' % (v, 'no pairing with the Mac build' if not r else '%s\n          original file: %s%s\n          ours: %s (pairing: %s)' % (
                r['signature'], r['unit'], '\n          defined in a header there: ' + r['header'] if r['header'] else '',
                place.get(v, 'not integrated'), r['method'])))
    elif a.command == 'units':
        place = ours()
        spread = collections.defaultdict(set)
        count = collections.Counter()
        for va, r in table.items():
            if va in place and not r['header']:
                spread[r['unit']].add(place[va])
                count[r['unit']] += 1
        folders = sum(1 for u, fs in spread.items() if len({os.path.dirname(f) for f in fs}) > 1)
        print('%d original source files have integrated functions; %d of them are spread over more than one of our folders' % (len(spread), folders))
        print('%d of our sources hold these %d functions: %.1f of ours per original file' % (
            len({f for fs in spread.values() for f in fs}), sum(count.values()), sum(map(len, spread.values())) / max(1, len(spread))))
        for u, fs in sorted(spread.items(), key=lambda x: -len(x[1])):
            if len(fs) < a.min:
                break
            dirs = collections.Counter(os.path.dirname(f)[4:] for f in fs)
            print('  %-58s %4d functions in %4d of our files; folders: %s' % (u[-58:], count[u], len(fs), ', '.join('%s %d' % x for x in dirs.most_common(4))))
    elif a.command == 'headers':
        by = collections.defaultdict(list)
        for va, r in table.items():
            if r['header'] and not r['header'].startswith('/'):
                by[r['header']].append(va)
        print('%d paired functions were defined in %d headers of the original (library headers left out)' % (sum(map(len, by.values())), len(by)))
        for h, vas in sorted(by.items(), key=lambda x: -len(x[1])):
            print('  %-60s %3d  %s' % (h[-60:], len(vas), ' '.join(sorted(vas)[:6])))
    else:
        res = params_report(say=lambda s: print(s, file=sys.stderr, flush=True))
        n = collections.Counter(r[1] for r in res)
        print('%d functions compared: %s' % (len(res), ', '.join('%d %s' % (n[k], k) for k in ('same', 'stand-in', 'type', 'kind', 'count', 'unknown') if n[k])))
        print('  count: another number of parameters. kind: pointer, integer, float or object differ. type: the same kind, another type (an enum against an integer too).')
        print('  stand-in: ours is a free __fastcall function for a member; the same if its first parameter is `this`.')
        if a.out:
            with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
                f.write('win_va\tverdict\tdetail\tsignature\tsource\n')
                for r in sorted(res, key=lambda r: (('count', 'kind', 'type', 'stand-in', 'unknown', 'same').index(r[1]), r[0])):
                    f.write('\t'.join(r) + '\n')
            print('  all rows: %s' % a.out)
        else:
            for r in [r for r in res if r[1] in ('count', 'kind')][:25]:
                print('  %s %-5s %s | %s' % (r[0], r[1], r[2][:90], r[3][:70]))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
