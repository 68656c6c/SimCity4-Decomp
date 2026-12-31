"""A virtual function that overrode one of its base and no longer does. When a shared interface takes the place of a private base, a method of
the derived class that keeps another name (GetName_004169E0, vfn_0x0c), const or argument type is a NEW virtual function behind the interface, and the
slot of the interface stays pure. The object check does not see it in a source that emits no vtable, and `vslots` compares names without
their address suffix. Here names and types count exactly, as they do for cl (another result alone is error C2555).

    python tools/structwork/overrides.py REF [--json OUT]        everything that differs from REF

    lost    overrode something before, or has the name and the arguments of a base function but for a suffix, a const or a spelling
    grown   the first vtable is longer than before, the class adds more slots of its own, and this function is one it did not add before: a question, the
            base may have been too short"""
import json
import os
import re
import sys

if __name__ == '__main__':
    sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from structnotes import cxx  # noqa: E402
from structwork import vslots  # noqa: E402

INTS = {'uint32_t': 'unsigned int', 'int32_t': 'int', 'uint16_t': 'unsigned short', 'int16_t': 'short', 'uint8_t': 'unsigned char', 'int8_t': 'signed char',
        'size_t': 'unsigned int', 'int64_t': '__int64', 'uint64_t': 'unsigned __int64', 'DWORD': 'unsigned long', 'UINT': 'unsigned int', 'BOOL': 'int'}
WORDS = {'unsigned', 'signed', 'long', 'short', 'int', 'char', '__int64', 'double'}


def typedefs(view):
    """the names that a typedef or a #define of the file and its headers gives a type"""
    if not hasattr(view, 'typedefs'):
        view.typedefs = {}
        for s in view.files:
            for m in re.finditer(r'\btypedef\s+([^;{}()]+)\(\s*(?:__\w+\s*)?\*\s*(\w+)\s*\)\s*(\([^;{}]*\))\s*;', s.mask):
                view.typedefs.setdefault(m[2], '%s(*)%s' % (m[1].strip(), m[3]))
            for m in re.finditer(r'\btypedef\s+([^;{}()]+?)([\s*&]+)(\w+)\s*;', s.mask):
                view.typedefs.setdefault(m[3], (m[1] + m[2]).strip())
            for m in re.finditer(r'(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+(?: \w+)*)[ \t]*$', s.mask):
                view.typedefs.setdefault(m[1], m[2])
    return view.typedefs


def exact(arg, names):
    """an argument as cl sees it: typedefs resolved, without its name, its default value and a const of the argument itself"""
    arg = arg.split('=')[0].strip()
    pointer = re.match(r'(\w+)\s*\w*$', arg)
    if pointer and '(' in names.get(pointer[1], ''):                   # a pointer to a function
        arg = names[pointer[1]]
    if '(' in arg:
        return re.sub(r'\s+', '', re.sub(r'\(\s*(?:__cdecl\s*)?\*\s*\w*\s*\)', '(*)', arg))
    for _ in range(6):
        more = re.sub(r'(?<!::)\b[A-Za-z_]\w*\b', lambda m: INTS.get(m[0]) or names.get(m[0], m[0]), arg)
        if more == arg or len(more) > 500:
            break
        arg = more
    tok = [t for t in re.findall(r'\w+|::|[*&\[\]<>,]', arg) if t not in ('struct', 'class', 'enum', 'register')]
    depth, end = 0, 0
    for i, t in enumerate(tok):                                     # the type ends before a word that follows a complete type
        depth += (t == '<') - (t == '>')
        if not depth and i and re.match(r'[A-Za-z_]', t) and t != 'const' and any(re.match(r'[A-Za-z_>]', x) and x != 'const' for x in tok[:i]) \
                and tok[i - 1] != '::' and not (t in WORDS and tok[i - 1] in WORDS | {'const'}):
            break
        end = i + 1
    brackets = '*' if '[' in tok[end:] else ''
    tok = tok[:end]
    star = max([i for i, t in enumerate(tok) if t in '*&' and t], default=-1)
    base = tok[:next((i for i, t in enumerate(tok) if t in ('*', '&') and tok[:i].count('<') == tok[:i].count('>')), len(tok))]
    tail = tok[len(base):]
    const = 'const' in [t for i, t in enumerate(base) if base[:i].count('<') == base[:i].count('>')]
    words = [t for i, t in enumerate(base) if t != 'const' or base[:i].count('<') != base[:i].count('>')]
    if set(words) <= WORDS:
        words = [w for w in words if w != 'signed' or 'char' in words]
        words = [w for w in words if w != 'int'] or ['int'] if set(words) & {'unsigned', 'long', 'short'} else words
        words.sort()
    if star < 0 and not brackets:
        const = False
    while tail[-1:] == ['const']:
        tail.pop()
    return ('const ' if const else '') + ' '.join(words) + ''.join(tail) + brackets


def ancestors(view, src, name):
    out, todo, seen = [], list(view.primary(src, name)[0]), set()
    while todo:
        s, b = todo.pop(0)
        if (id(s), b) not in seen:
            seen.add((id(s), b))
            out.append((s, b))
            todo += view.primary(s, b)[0]
    return out


def classes(view):
    """{class without suffix: ({function without suffix: [V]} that override, the same for those with a slot of their own, vtable places, has it bases?, places by function, slots of the first vtable)} of a file"""
    out = {}
    if not view.files:
        return out
    src, names, keys = view.files[0], typedefs(view), {}

    def key(v):
        if id(v) not in keys:
            keys[id(v)] = v.name, tuple(exact(a, names) for a in v.args), v.const
        return keys[id(v)]
    view.sign = key
    for n in src.types:
        up = [(b, u) for s, b in ancestors(view, src, n) for u in vslots.virtuals(s, b) if u]
        have, over, new = {key(u) for _, u in up}, [], []
        for v in vslots.virtuals(src, n):
            if v and v.name[0] != '~':
                if key(v) in have:
                    over.append((v, None))
                else:
                    new.append((v, next(('%s::%s' % (b, u.raw) for b, u in up if vslots.signature(u) == vslots.signature(v)), None)
                                or next(('%s::%s' % (b, u.raw) for b, u in up if cxx.bare(u.name) == cxx.bare(v.name)), None)))
        if over or new:
            at = {id(v): where for v, where in view.tables(src, n)[1] if v}
            out[cxx.bare(n)] = n, over, new, {(cxx.bare(v.name), where) for v, _ in over + new for where in at.get(id(v), ())}, bool(up), at, len((view.tables(src, n)[0] or [[]])[0])
    return out


def compare(path, old, new):
    """[(kind, path, line, class, function, the function of the base that it looks like or None)]; old and new are Views, old None for a new file"""
    now, was, out = classes(new), classes(old) if old else {}, []
    for c, (n, over, own, _, based, at, size) in now.items():
        if not based:
            continue
        _, over0, own0, place, based0, _, size0 = was.get(c, (c, [], [], set(), False, {}, 0))
        did = {cxx.bare(v.name) for v, _ in over0}
        loose0 = {cxx.bare(v.name) for v, u in own0 if u}
        added = {cxx.bare(v.name) for v, _ in own0}
        for v, u in own:
            b = cxx.bare(v.name)
            if based0 and all((b, where) in place for where in at[id(v)]):
                continue                                            # in the slot it had: only the base ends earlier or later now
            args = u and re.search(r'\((.*)\)', u)
            like = u and len(vslots.split_args(args[1] if args else '')) == len(v.args)
            if b in did and b not in {cxx.bare(x.name) for x, _ in over} or like and b not in loose0:
                out.append(('lost', path, v.line, n, v.raw, u))
            elif based0 and size > size0 and len(own) > len(own0) and b not in added:
                out.append(('grown', path, v.line, n, v.raw, u))
    return out


def reach(paths, includers, before, after):
    """the changed files, and of the files that include a changed header (`includers`) those that derive from a class of one"""
    names = set()
    for p in paths:
        if p.startswith('reconstruction/include/'):
            for t in (before(p), after(p)):
                names |= set(re.findall(r'\b(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^;{}()]*)?\{', t or ''))
    more = [p for p in includers if p not in paths and names & {n for h in re.findall(r'\b(?:class|struct)\s[^;{}()]*:([^;{}()]*)\{', after(p) or '') for n in re.findall(r'\w+', h)}]
    return sorted(set(paths) | set(more))


def scan(paths, before, after):
    """before(path) and after(path) -> text or None"""
    a, b, out = {}, {}, []
    for p in paths:
        t = after(p)
        if t is not None and 'virtual' in t:
            out += compare(p, vslots.View(p, before, a) if before(p) is not None else None, vslots.View(p, after, b))
    return out


def show(rows):
    out = ['  %s %s:%d %s: %s%s' % (k, p, l, c, f[:140], '   (base: %s)' % u[:140] if u else '') for k, p, l, c, f, u in rows]
    if out:
        out.append('  A function above gets a slot of its own, the one of the base stays pure. Give it the name, the arguments and the const of the base; if the program says otherwise, the base is wrong.')
    return out


def main(argv):
    from structwork import trees
    ref = argv[0]
    paths = [p for p in trees.git('diff', '--name-only', ref, '--', 'reconstruction/src', 'reconstruction/include').decode().split() if p]
    old, new = trees.old_texts(ref, paths), {p: trees.new_text(p) for p in paths}

    def reader(texts):
        def read(p):
            if p in texts:
                return None if texts[p] is None else texts[p].decode('latin-1')
            try:
                with open(os.path.join(trees.ROOT, p), encoding='latin-1', newline='') as h:
                    return h.read()
            except OSError:
                return None
        return read
    old_, new_ = reader(old), reader(new)
    heads = [p for p in paths if p.startswith('reconstruction/include/')]
    rows = scan(reach(paths, trees.includers(heads) if heads else [], old_, new_), old_, new_)
    if '--json' in argv:
        with open(argv[argv.index('--json') + 1], 'w') as h:
            json.dump(rows, h, indent=0)
    print('\n'.join(show(rows)))
    print('%d functions in %d classes' % (len(rows), len({r[1::2][:2] for r in rows})))
    return 1 if rows else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]) if sys.argv[1:] else (print(__doc__), 2)[1])
