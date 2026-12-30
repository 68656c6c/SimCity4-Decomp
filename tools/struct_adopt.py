"""adopt: let sources use a shared header in place of their private copies of its types, without a reader.

    adopt plan <header> [--folder game/] [--list F] [--from-include H]    what would be tried; changes nothing
    adopt run  <header> [--folder game/] [--list F] [--from-include H] [--batch 40] [--jobs 2] [--limit N] [--spread] [--retry]
               [--drop-members] [--new-names] [--rename-suffixed]         compare the objects, write the EQUAL ones
    adopt show <header>                                                  what the runs so far found; changes nothing
    adopt candidates [--min N] [--share S] [--top N] [--write DIR]       types without a shared header whose copies agree; changes nothing

<header> is a path below reconstruction/include (cRZString.h). A source qualifies when it defines a type that the header
defines itself; private copies of types from headers that header includes go too. The rewrite takes those definitions out and
puts `#include "<header>"` where the first one stood; nothing else changes. --from-include H also takes sources that include H
(an older shared header) and exchanges that line.

`run` gives the rewritten text to the object check of `./sc4 struct check` (before: HEAD) without writing it. A source is
written only when its verdict is EQUAL and the file still holds the bytes the rewrite was made from, in one step. Nothing else
in the working tree is touched at any time, so a run can be stopped or killed at any point and leaves nothing to put back.
Verdicts and the first lines of the difference go to .local/structural/adopt/<header>.tsv: that list is the work left for a
person or a model, with the reason.

EQUAL is about the object of one source. Two things it leaves open are not taken unless asked for:
  --drop-members   also rewrite sources whose private copy declares members the header lacks (the names would be lost;
                   better: add them to the header first). Without it such sources are counted as HAS OWN MEMBERS.
  --new-names      also keep rewrites that give an address a linker name it did not have. The names of everything kept in
                   one run must then agree; `./sc4 struct register` and a full build have to follow before a commit.
Comments inside a removed definition go with it either way: read the diff.

  --rename-suffixed   (plan and run) also take private copies under an address-suffixed name (cRZString_0067C510, as the
                   integrator's uniqify step writes them). Every token cRZString_0067C510 of the file becomes cRZString first:
                   in the code and in comments, and inside the linker names of `// @place` lines; there the letter
                   before the name follows the header too when the copy is a struct and the header's type a class, or
                   the like (U struct, V class, T union). Text in string and
                   character literals stays (it is bytes of the object). Then the ordinary rewrite follows. Functions that
                   take such a type get another linker name with it, so most of these come back as EQUAL, NEW NAMES and
                   are written only with --new-names; an inline member that two sources define differently under the one
                   name shows as names that do not agree, or only in the full build. Nothing here was ever compiled with
                   a rename: the object check and the full build are the judges.
                   Not renamed, with the reason in `plan`: the file also uses a bare cRZString, or declares one itself;
                   two different suffixed names of one type (cRZString_0067C510 and cRZString_00401000); the suffixed
                   name in a #define or another preprocessor line, or a macro that may paste it together; a @place line
                   where the name cannot be told from a longer one; a struct, class or union that is an enum in the
                   header (or the reverse); a @place line that needs another letter and has a back reference (U1@).
                   reconstruction/decompiled.txt holds the suffixed linker names as well: `./sc4 struct register` has
                   to follow a run that kept renamed sources.

`candidates` reads all of reconstruction/src and lists the type names that no header below reconstruction/include defines
and whose private copies mostly agree once address suffixes, comments and whitespace are taken away: name, copies, distinct
bodies, copies with the most common body, its share. --min N: at least N copies (2); --share S: the most common body holds
at least that share (0.5); --top N: lines printed (40; the totals are over all). --write DIR writes the most common body of
each listed name to DIR/<name>.h as a draft of a header; DIR may not be reconstruction/include: a draft is not compiled,
names other types it does not declare (its comment lists them: "Types that have to come from elsewhere"), and becomes a
shared header only when a person puts it there and `adopt run` agrees.

--limit takes the first N in path order; with --spread it takes N spread over all folders (the same N every time), which is
what a sample needs. A source tried before with the same text and the same header is not tried again (--retry does), unless
its result said nothing about it: a source the compiler never reached because another one of its group stopped it, an old
side that did not compile, a file that changed under the run. Those are compiled again, alone if need be. Headers must be as
in HEAD (commit a changed header first). Kept files are ordinary working-tree changes: read the diff, then
`./sc4 struct verify`. A full build stays the authority.

Not taken, with the reason in `plan`: a source the scanner cannot read, a private copy inside a namespace, a function or an
#if block, a type defined more than once, a copy under an address-suffixed name (cRZString_0067C510: the uses have to be
renamed too, which --rename-suffixed does), and a definition that also declares a variable (`struct T { ... } g;`).
"""
import argparse
import bisect
import collections
import hashlib
import json
import os
import re
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402
from structnotes import cxx  # noqa: E402

ROOT = layout.ROOT
INC = 'reconstruction/include'
SRC = 'reconstruction/src'
STORE = os.path.join('.local', 'structural', 'adopt')
SOURCES = ('.cpp', '.cc', '.c')
QUOTED = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', re.M)
PP = re.compile(r'(?m)^[ \t]*#[^\n]*')
BLANK_END = re.compile(r'(?:\A|\n)[ \t]*\r?\n\Z')
BLANK_START = re.compile(r'(?:[ \t]*\r?\n)*')


def read(path, root=None):
    with open(os.path.join(root or ROOT, path), 'rb') as f:
        return f.read()


def header_types(header, root=None):
    """({bare type name: header that defines it}, hash of all header texts) for a header and the project headers it includes."""
    root = root or ROOT
    types, seen, todo, h = {}, set(), [header], hashlib.sha1()
    while todo:
        rel = todo.pop(0)
        if rel in seen:
            continue
        seen.add(rel)
        try:
            raw = read(os.path.join(INC, rel), root)
        except OSError:
            if rel == header:
                raise SystemExit('adopt: %s/%s is not there' % (INC, header))
            continue                                           # a library header (<string> written with quotes): not ours
        h.update(rel.encode() + b'\0' + raw)
        text = raw.decode('latin-1').replace('\r\n', '\n')
        for name in cxx.Source(one_head(text)).types:
            types.setdefault(cxx.bare(name), rel)
        for inc in QUOTED.findall(text):
            here = os.path.normpath(os.path.join(os.path.dirname(rel), inc)).replace(os.sep, '/')
            todo.append(here if os.path.isfile(os.path.join(root, INC, here)) else inc)
    return types, h.hexdigest()[:12]


SWITCH = re.compile(r'(?m)^[ \t]*#[ \t]*ifdef[ \t]+(\w+)[ \t]*\n[ \t]*(?:class|struct)[ \t]+__declspec[ \t]*\([ \t]*novtable[ \t]*\)[ \t]*(\w+)[^\n;{}#]*\n'
                    r'[ \t]*#[ \t]*else\b[^\n]*\n[ \t]*(?:class|struct)[ \t]+(\w+)[^\n;{}#]*\n[ \t]*#[ \t]*endif\b')
NOVTABLE = r'\b(?:class|struct)\s+__declspec\s*\(\s*novtable\s*\)\s*%s\b'


def novtable_switches(header, root=None):
    """{type: macro} for the types of a header and of the project headers it includes whose head is written twice, with
    __declspec(novtable) when the macro is defined and without it otherwise (gzcom.h does it for cIGZUnknown). A source
    whose private copy was novtable defines the macro before the include, and its type stays what it was: without that
    the constructor of the type gets a vtable store the copy did not have, which shows as changed code of a copy the
    build does not use (UNDECIDED), or as other bytes in a function (DIFFERENT)."""
    root = root or ROOT
    out, seen, todo = {}, set(), [header]
    while todo:
        rel = todo.pop(0)
        if rel in seen:
            continue
        seen.add(rel)
        try:
            text = read(os.path.join(INC, rel), root).decode('latin-1').replace('\r\n', '\n')
        except OSError:
            continue
        for m in SWITCH.finditer(text):
            if m.group(2) == m.group(3):
                out.setdefault(m.group(2), m.group(1))
        for inc in QUOTED.findall(text):
            here = os.path.normpath(os.path.join(os.path.dirname(rel), inc)).replace(os.sep, '/')
            todo.append(here if os.path.isfile(os.path.join(root, INC, here)) else inc)
    return out


HEAD_ONLY = re.compile(r'\s*(?:class|struct|union)\s+(?:__declspec\s*\([^()]*\)\s*)?(\w+)\b[^;{}()#]*\Z')


def one_head(text):
    """A header's text with one head for a type whose head is written once per branch of a conditional:

        #ifdef GZ_UNKNOWN_NOVTABLE
        class __declspec(novtable) cIGZUnknown
        #else
        class cIGZUnknown
        #endif
        {

    The scanner blanks the directives and then reads two heads before one body, which is no type to it: the type was missing
    from the header's types, and a private copy of it stayed in the source next to the header's definition (C2011). Here the
    branches after the first are blanked, as long as the text. Only where every branch holds nothing but the head of a class,
    struct or union of one and the same name; anything else stays as it is."""
    mask = cxx.clean(text)[1]
    if len(mask) != len(text):
        return text
    out, stack = None, []
    for m in COND.finditer(mask):
        w = m.group(1)
        if w.startswith('if'):
            stack.append([m.start()])
        elif stack:
            stack[-1].append(m.start())
            if w != 'endif':
                continue
            marks = stack.pop()
            if len(marks) < 3:
                continue
            parts = [((mask.find('\n', a) + 1) or len(mask), b) for a, b in zip(marks, marks[1:])]
            heads = [HEAD_ONLY.match(mask[a:b]) if a <= b else None for a, b in parts]
            if all(heads) and len({h.group(1) for h in heads}) == 1:
                out = out or list(text)
                for a, b in parts[1:]:
                    out[a:b] = re.sub(r'[^\n]', ' ', text[a:b])
    return ''.join(out) if out else text


def depth(mask, at):
    part = PP.sub('', mask[:at])
    return part.count('{') - part.count('}')


CLASS_KEY = r'\b(?:class|struct|union|enum)\s+(?:__declspec\s*\([^()]*\)\s*)?'
SUFFIXED = re.compile(r'(\w+?)_00[0-9A-Fa-f]{6}\Z')
PLACE = re.compile(r'(?m)^[ \t]*//[ \t]*@place[^\n]*')
NO_RENAME = 'no rename, '
LETTER = {'struct': 'U', 'class': 'V', 'union': 'T'}          # what a linker name of MSVC has before the name of a type


def suffix_rename(norm, src, types, kinds=None):
    """What renaming the address-suffixed names of header types to their bare names would change in one file.
    ({suffixed name: bare name}, [(start, end, bare name)] in the text, occurrences left in strings, reason not to do it).

    A name counts when the file defines it as a type (`class cStr_00401000 { ... };`) and the header has `cStr`; one it
    only declares (`class cIBase_00401000;`) goes along when it carries the suffix of one that counts, and is left as it
    is otherwise.
    Renamed: every such token in the code and in comments, and the name inside the linker names of `// @place` lines
    (`VcStr_00401000@@`). Left: string and character literals, which are bytes of the object.

    kinds: {bare name: class, struct, union or enum in the header}. A linker name says which of these a type is, with a
    letter before its name (LETTER). Where the file has another keyword than the header, the letter before the renamed name
    becomes the header's, in @place lines and only before that name: `UcStr_00401000@@` becomes `VcStr@@` when the copy is a
    struct and the header's cStr a class. A keyword on either side that has no such letter (enum) stops the rename, and so
    does a line that would need the change and also names a type by a back reference (`U1@`): which name that number
    means is not worked out here."""
    names, defined, mine = {}, set(), {}
    for name in src.types:
        mine[name] = kind_at(src.mask, src.types[name][2])
    for m in re.finditer(r'\b(class|struct|union|enum)\s+(?:__declspec\s*\([^()]*\)\s*)?(\w+)', src.mask):
        mine.setdefault(m.group(2), m.group(1))
    for name in mine:
        m = SUFFIXED.match(name)
        if m and cxx.bare(name) == m.group(1) and m.group(1) in types:
            names[name] = m.group(1)
            defined |= {name[-8:].upper()} if name in src.types else set()
    names = {old: new for old, new in names.items() if old[-8:].upper() in defined}
    if not names:
        return {}, [], 0, ''
    letters = {}                                               # suffixed name -> (letter it has, letter it gets)
    for old, new in sorted(names.items()):
        here, there = mine[old], (kinds or {}).get(new, '')
        if here and there and here != there:
            if here not in LETTER or there not in LETTER:
                return names, [], 0, NO_RENAME + 'the header has another kind of type, and linker names have no letter to exchange: %s is %s here and %s there' % (
                    old, a_kind(here), a_kind(there))
            letters[old] = (LETTER[here], LETTER[there])
    idents = set(re.findall(r'[A-Za-z_]\w*', src.mask))
    declares = set(src.types) | set(src.decls) | set(src.macros) | set(src.helpers) | {f['qual'] for f in src.funcs}
    lines = [m.group(0) for m in PP.finditer(src.mask)]
    for old, new in sorted(names.items()):
        other = sorted(i for i in idents if i != old and SUFFIXED.match(i) and cxx.bare(i) == new and SUFFIXED.match(i).group(1) == new)
        if other:
            return names, [], 0, NO_RENAME + 'two suffixed names of one type: %s and %s' % (old, other[0])
        word = re.compile(r'\b%s\b' % re.escape(old))
        for line in lines:
            if word.search(line):
                kind = '#define' if re.match(r'[ \t]*#[ \t]*define\b', line) else 'preprocessor line'
                return names, [], 0, NO_RENAME + 'the suffixed name stands in a %s: %s' % (kind, old)
            if '##' in line and any(len(w) > 2 and w != old and (old.startswith(w) or old.endswith(w)) for w in re.findall(r'\w+', line)):
                return names, [], 0, NO_RENAME + 'a macro may paste the suffixed name together: %s' % old
        if new in declares:
            return names, [], 0, NO_RENAME + 'the bare name would collide with what the file declares itself: %s next to %s' % (new, old)
        if new in idents:
            return names, [], 0, NO_RENAME + 'the file also uses the bare name, which may mean something else: %s next to %s' % (new, old)
    spans, strings = {}, 0
    for old, new in names.items():
        for m in re.finditer(r'\b%s\b' % re.escape(old), norm):
            a, e = m.span()
            if src.code[a:e] == norm[a:e] and src.mask[a:e] != norm[a:e]:
                strings += 1                                   # in a string: stays
            else:
                spans[a] = (a, e, new)
    for line in PLACE.finditer(norm):                          # ?F@@YAHPAVcStr_00401000@@@Z: a letter of the type stands before the name
        for old, new in names.items():
            for m in re.finditer(r'%s(?=@)' % re.escape(old), line.group(0)):
                a = line.start() + m.start()
                run = re.search(r'\w*\Z', norm[:a]).group(0) + old
                longer = sorted(i for i in idents if i != old and len(i) > len(old) and run.endswith(i))
                if longer:
                    return names, [], 0, NO_RENAME + 'a @place line where the name cannot be told from a longer one: %s in %s' % (old, longer[0])
                was, now = letters.get(old, ('', ''))
                before = norm[line.start():a]
                # not the letter of the type: ??U and ??_U are operators of the class, PT and its like a pointer to a member
                if was and before.endswith(was) and not re.search(r'\?\?_?\Z|[PQRS]\Z', before[:-1]):
                    again = re.search(r'%s\d+@' % was, line.group(0)[line.group(0).find('?'):])
                    if again:                                  # U1@: the struct whose name stood before, by its number
                        return names, [], 0, NO_RENAME + ('a @place line needs another letter and names a type by a back reference: '
                                                          '%s may be %s') % (again.group(0), old)
                    spans[a - 1] = (a - 1, a + len(old), now + new)
                else:
                    spans[a] = (a, a + len(old), new)
    return names, sorted(spans.values()), strings, ''


def a_kind(kind):
    return ('an ' if kind[0] in 'aeiou' else 'a ') + kind


def rewrite(raw, header, types, from_include=None, root=None, rename=False):
    """(new bytes or None, info). info: removed [type names], extra {type: [members the header does not declare]}, skip (reason);
    with rename also renamed {suffixed name: bare name} and strings (occurrences of those names left in string literals)."""
    text = raw.decode('latin-1')
    crlf = '\r\n' in text
    norm = text.replace('\r\n', '\n')
    src = cxx.Source(norm)
    info = {'removed': [], 'extra': {}, 'skip': '', 'defines': [], 'novtable': []}
    if src.unread:
        info['skip'] = 'not scanned: ' + src.unread
        return None, info
    if '\r' in norm or len(src.code) != len(norm) or len(src.mask) != len(norm):
        info['skip'] = 'line ends the scanner does not keep in place (a lone or doubled carriage return)'
        return None, info
    if rename:
        names, spans, strings, why = suffix_rename(norm, src, types, header_kinds(header, types, root))
        if why:
            info.update(skip=why, renamed=names)
            return None, info
        if spans:
            ends = [m.start() - k for k, m in enumerate(re.finditer('\r\n', text))]
            out, at = [], 0
            for a, e, new in spans:
                a, e = a + bisect.bisect_left(ends, a), e + bisect.bisect_left(ends, e)
                out += [text[at:a], new]
                at = e
            new, info = rewrite((''.join(out) + text[at:]).encode('latin-1'), header, types, from_include, root)
            info.update(renamed=names, strings=strings)
            return new, info
    hits = sorted((a, e, name) for name, (_, _, a, e) in src.types.items() if cxx.bare(name) in types)
    swap = None
    if from_include:
        swap = re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*"%s"[^\n]*\n?' % re.escape(from_include), src.code)
    if not hits and not swap:
        info['skip'] = 'defines none of its types'
        return None, info
    if hits and not swap and not any(types[cxx.bare(name)] == header for _, _, name in hits):
        info['skip'] = 'defines no type of this header itself, only of ' + ', '.join(sorted({types[cxx.bare(n)] for _, _, n in hits}))
        return None, info
    for a, e, name in hits:                                    # the scanner knows one definition per name: is it the only one?
        if len(re.findall(r'\b(?:class|struct|union|enum)\s+(?:__declspec\s*\([^()]*\)\s*)?%s\b[^;{}()]*\{' % re.escape(name), src.code)) > 1:
            info['skip'] = '%s is defined more than once (in the branches of an #if, most likely)' % name
            return None, info
    for a, e, name in hits:
        if name != cxx.bare(name):
            info['skip'] = '%s carries an address suffix: its uses would need renaming (--rename-suffixed)' % name
        elif depth(src.mask, a) > 0:
            info['skip'] = '%s is defined inside a namespace or a block' % name
        else:
            tail = src.mask[cxx.close(src.mask, src.mask.find('{', a)):e - 1].strip()
            if tail and not src.mask[a:a + 7].startswith('typedef'):
                info['skip'] = '%s also declares `%s`' % (name, tail[:40])
        if info['skip']:
            return None, info
    for a, e, name in hits:
        info['removed'].append(name)
    switches = novtable_switches(header, root)
    for a, e, name in hits:                                    # a copy without a vtable keeps that where the header has a switch
        if re.match(NOVTABLE % re.escape(name), src.code[a:e]):
            macro = switches.get(cxx.bare(name))
            if not macro:
                info['novtable'].append(name)
            elif not re.search(r'(?m)^[ \t]*#[ \t]*define[ \t]+%s\b' % macro, src.code) and macro not in info['defines']:
                info['defines'].append(macro)
    own = declared(header, types, root)
    for a, e, name in hits:
        mine = {n for names, _ in cxx.members(src.types[name][1]) for n in names}
        more = sorted(mine - own.get(name, mine))
        if more:
            info['extra'][name] = more
    cuts = [(a, end_of_line(src.code, e, norm)) for a, e, _ in hits] + ([(swap.start(), swap.end())] if swap else [])
    cuts.sort()
    for a, e in cuts:
        if split_conditional(norm[a:e]):
            info['skip'] = 'a definition reaches across an #if/#else/#endif line'
        elif conditional_depth(norm[:a]):
            info['skip'] = 'a definition stands inside an #if block: the check compiles one branch only'
        elif norm[norm.rfind('\n', 0, a) + 1:a].lstrip().startswith('#') or norm[:a].endswith('\\\n'):
            info['skip'] = 'a definition starts in a preprocessor line'
        if info['skip']:
            return None, info
    if header in src.includes:
        m = re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*"%s"' % re.escape(header), norm)
        if not m or conditional_depth(norm[:m.start()]):
            info['skip'] = 'the header is included inside an #if block'
            return None, info
    if any(nxt[0] < cur[1] for cur, nxt in zip(cuts, cuts[1:])):
        info['skip'] = 'definitions overlap'
        return None, info
    # The cuts are made in the text as it is on disk, so that every other line keeps its bytes and its own line ending.
    ends = [m.start() - k for k, m in enumerate(re.finditer('\r\n', text))]     # where those line ends are in norm

    def back(n):
        return n + bisect.bisect_left(ends, n)
    first = text.find('\n', back(cuts[0][0]))
    nl = '\r\n' if (first > 0 and text[first - 1] == '\r') or (first < 0 and crlf) else '\n'
    line = '' if header in src.includes else '#include "%s"%s' % (header, nl)    # where the first thing goes, the header comes
    if info['defines'] and header in src.includes:
        info['skip'] = 'its copy of a type is novtable and the header is already included: %s would have to be defined above that line' % ', '.join(info['defines'])
        return None, info
    line = ''.join('#define %s%s' % (m, nl) for m in info['defines']) + line
    out, at = [], 0
    for i, (a, e) in enumerate(cuts):
        a, e = back(a), back(e)
        out.append(text[at:a])
        put = line if i == 0 else ''
        out.append(put)
        kept = ''.join(out)[-200:]
        if not put and (not kept or BLANK_END.search(kept)):  # a blank line (or nothing) before the gap: those after it are not needed
            e += len(BLANK_START.match(text, e).group(0))
        at = e
    new = ''.join(out) + text[at:]
    if new == text:
        info['skip'] = 'nothing to change'
        return None, info
    return new.encode('latin-1'), info


def end_of_line(code, e, text):
    """After a definition: the rest of its line too when only blanks follow in the code (comments blanked, so that a comment
    behind the closing `};` goes with it). A block comment that goes on in the next line stays whole."""
    q = code.find('\n', e)
    q = len(code) if q < 0 else q + 1
    rest = re.sub(r'/\*.*?\*/', '', text[e:q])
    return q if not code[e:q].strip() and '/*' not in rest else e


COND = re.compile(r'(?m)^[ \t]*#[ \t]*(if|ifdef|ifndef|else|elif|endif)\b')


def conditional_depth(part):
    """How many #if blocks are open at the end of this text."""
    depth = 0
    for m in COND.finditer(part):
        depth += 1 if m.group(1).startswith('if') else -1 if m.group(1) == 'endif' else 0
    return max(depth, 0)


def split_conditional(part):
    """True when taking this text out would break a preprocessor conditional: it holds an #else/#elif/#endif of a block that
    starts before it, or an #if whose #endif comes after it."""
    depth = 0
    for m in COND.finditer(part):
        w = m.group(1)
        if w.startswith('if'):
            depth += 1
        elif depth == 0:
            return True
        elif w == 'endif':
            depth -= 1
    return depth != 0


_declared = {}


def declared(header, types, root=None):
    """{type: names its definition in the headers declares}"""
    key = (root or ROOT, header)
    if key not in _declared:
        got, kinds = {}, {}
        for rel in set(types.values()):
            s = cxx.Source(one_head(read(os.path.join(INC, rel), root).decode('latin-1').replace('\r\n', '\n')))
            for name, (_, body, a, _) in s.types.items():
                if types.get(cxx.bare(name)) == rel:
                    got[cxx.bare(name)] = {n for names, _ in cxx.members(body) for n in names}
                    kinds[cxx.bare(name)] = kind_at(s.mask, a)
        _declared[key] = got, kinds
    return _declared[key][0]


def header_kinds(header, types, root=None):
    """{type: class, struct, union or enum, as its definition in the headers says}"""
    declared(header, types, root)
    return _declared[(root or ROOT, header)][1]


def kind_at(mask, a):
    """The keyword of the type definition that starts at a."""
    m = re.compile(r'\b(class|struct|union|enum)\b').search(mask, a, max(mask.find('{', a), a))
    return m.group(1) if m else ''


def candidates(types, folder='', listed=None, from_include=None, root=None, suffixed=False):
    """Sources below reconstruction/src whose text names one of the types (or the old include), sorted.
    suffixed: also those that name one with an address suffix (class cStr_00401000)."""
    root = root or ROOT
    if not types and not from_include:
        return []
    word = re.compile(rb'\b(?:class|struct|union|enum)\s+(?:__declspec\s*\([^)]*\)\s*)?(?:%s)%s\b' % (b'|'.join(
        re.escape(t).encode() for t in sorted(types) or ['\0']), b'(?:_00[0-9A-Fa-f]{6})?' if suffixed else b''))
    old = ('"%s"' % from_include).encode() if from_include else None
    if listed is not None:
        paths = [p.replace(os.sep, '/') for p in listed]
    else:
        paths = []
        for d, _, files in os.walk(os.path.join(root, SRC, folder)):
            paths += [os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/') for f in files if f.lower().endswith(SOURCES)]
    out = []
    for p in sorted(paths):
        try:
            raw = read(p, root)
        except OSError:
            continue
        if word.search(raw) or (old and old in raw):
            out.append((p, raw))
    return out


def key_of(raw, stamp, from_include, renamed=False):
    return hashlib.sha1(raw + stamp.encode() + (from_include or '').encode() + (b'\0renamed' if renamed else b'')).hexdigest()[:12]


def log_path(header, root=None):
    return os.path.join(root or ROOT, STORE, re.sub(r'[^\w.]', '_', header) + '.tsv')


def load_log(header, root=None):
    """{path: last row} of the log; a row is (time, path, key, verdict, removed, detail)."""
    rows = {}
    try:
        with open(log_path(header, root), encoding='utf-8') as f:
            for line in f:
                r = line.rstrip('\n').split('\t')
                if len(r) >= 6:
                    rows[r[1]] = r
    except OSError:
        pass
    return rows


def write_log(header, rows, root=None):
    p = log_path(header, root)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'a', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write('\t'.join(re.sub(r'[\t\r\n]+', ' ', str(x)) for x in r) + '\n')


UNSETTLED = ('NOT COMPARED', 'CHANGED MEANWHILE')
NEIGHBOUR = re.compile(r' is [0-9A-F]{8} here and [0-9A-F]{8} in ')


def unsettled(verdict, detail):
    """A result that says nothing about the rewrite itself: the compiler never got to the source (another file of its group
    stopped the compiler), the old side did not compile (the build environment), the check did not run for it, the file
    changed under the run, or its only difference is a name that another source of the same group binds elsewhere. Such a
    source is tried again, alone if need be, and never counts as tried."""
    parts = [x for x in detail.split('; ') if x]
    return (verdict in UNSETTLED or (verdict == 'ERROR' and (detail.strip() in ('', 'no object') or detail.startswith(OLD_SIDE)))
            or (verdict == 'DIFFERENT' and bool(parts) and all(NEIGHBOUR.search(x) for x in parts)))


OLD_SIDE = 'the old source does not compile'


class Environment(Exception):
    """The build does not work at all: nothing can be said about any source."""


def real_check(texts, jobs, say):
    """{path: (verdict, detail, {new linker name: address}, [names no name file knows])} from the object check of
    `struct check`: HEAD against the given texts, which are not in the working tree."""
    from structwork import trees
    _, res = trees.compare('HEAD', None, jobs, False, say, only=([], sorted(texts)), texts=texts)
    return {r['path']: (r['verdict'], '; '.join((r.get('diff') or []) + (r.get('unsure') or []))[:400],
                        dict(r.get('bind') or {}), sorted(r.get('unbound') or {})) for r in res}


def plan(header, folder='', listed=None, from_include=None, root=None, rename=False):
    """[(path, old bytes, new bytes or None, info)] and the stamp of the header. rename: suffixed copies too (suffix_rename)."""
    types, stamp = header_types(header, root)
    out = []
    for p, raw in candidates(types, folder, listed, from_include, root, suffixed=rename):
        new, info = rewrite(raw, header, types, from_include, root, rename)
        out.append((p, raw, new, info))
    return out, stamp


def put(path, data, root=None):
    """Write a file in one step: the old bytes or the new ones, never a part."""
    full = os.path.join(root or ROOT, path)
    tmp = full + '.adopt-tmp'
    with open(tmp, 'wb') as f:
        f.write(data)
    os.replace(tmp, full)


def run(header, folder='', listed=None, from_include=None, batch=40, jobs=2, limit=0, retry=False, check=None, root=None,
        say=lambda s: None, stop_on=(), spread=False, new_names=False, drop_members=False, rename=False):
    """Try the header on every source that qualifies. Returns a Counter of verdicts.

    The working tree is not touched until a source's verdict is in: the check compiles the rewritten text from a copy, and
    only an EQUAL one is written, in one step, and only when the file still holds the bytes the rewrite was made from.
    Stopping a run at any point therefore leaves nothing to put back.

    Not kept although EQUAL, unless asked for: a rewrite that takes away members the header does not declare
    (drop_members), and one that gives an address a linker name it did not have (new_names; then the names of everything
    kept in this run must agree, and `struct register` and a full build have to follow).
    rename: also sources whose copy stands under an address-suffixed name (suffix_rename). Their functions get other linker
    names with the rename, so without new_names nearly all of them end as EQUAL, NEW NAMES and stay unwritten.

    A fatal error in one source makes the compiler drop the sources after it in the same call. Those come back without a
    reason of their own; they are compiled again without the ones that had one, in halves when none had, down to one source.
    stop_on: exception types of the check that are one source's failure (tried in halves, then noted as NOT COMPARED)
    unless they are about the whole run (changed headers, no build container): those end it."""
    root = root or ROOT
    check = check or real_check
    todo, stamp = plan(header, folder, listed, from_include, root, rename)
    seen = load_log(header, root)
    count = collections.Counter()
    work = []
    for p, raw, new, info in todo:
        if new is None:
            count['SKIPPED'] += 1
            continue
        if info['extra'] and not drop_members:
            count['HAS OWN MEMBERS'] += 1
            continue
        k = key_of(raw, stamp, from_include, bool(info.get('renamed')))
        if not retry and p in seen and seen[p][2] == k and seen[p][3] != 'EQUAL' and not unsettled(seen[p][3], seen[p][5]):
            count['TRIED BEFORE'] += 1                         # (an EQUAL row with the old text back on disk: it was undone, again)
            continue
        work.append((p, raw, new, info, k))
    if spread:                                                 # a fixed order that mixes the folders: a fair sample with --limit
        work.sort(key=lambda w: hashlib.sha1(w[0].encode()).hexdigest())
    if limit:
        work = work[:limit]
    names = {}                                                 # new linker name -> (address, the kept source that binds it)

    def settle(p, raw, new, got):
        """The verdict to log for one source, after the conditions the object check leaves open; writes it when it is kept."""
        verdict, detail = got[:2]
        bind, unbound = (got[2] if len(got) > 2 else {}), (got[3] if len(got) > 3 else [])
        if verdict != 'EQUAL':
            return verdict, detail
        if (bind or unbound) and not new_names:
            return 'EQUAL, NEW NAMES', '%d names are new for their address, %d of them in no name file (kept only with --new-names): %s' % (
                len(bind), len(unbound), ' '.join(sorted(bind))[:200])
        for n, va in bind.items():
            if names.get(n, (va,))[0] != va:
                return 'DIFFERENT', '%s is %08X here and %08X in %s, kept earlier in this run' % (n[:70], va, names[n][0], names[n][1])
        try:
            if read(p, root) != raw:
                return 'CHANGED MEANWHILE', 'the file is no longer what the rewrite was made from: left as it is'
            put(p, new, root)
        except OSError as e:
            return 'NOT COMPARED', 'equal, but the file could not be written: %s' % e
        for n, va in bind.items():
            names[n] = (va, p)
        return 'EQUAL', detail + (' (%d new names: `struct register`)' % len(bind) if bind else '')

    for i in range(0, len(work), batch):
        queue = [work[i:i + batch]]
        say('batch %d: %d sources' % (i // batch + 1, len(queue[0])))
        while queue:
            part = queue.pop(0)
            try:
                got = check({p: new for p, raw, new, info, k in part}, jobs, say)
            except stop_on as e:
                if not splittable(e):
                    raise
                got = {p: ('NOT COMPARED', str(e)) for p, *_ in part}
            got = {p: got.get(p, ('NOT COMPARED', 'the check returned nothing for it')) for p, *_ in part}
            if len(part) > 1 and all(g[0] == 'ERROR' and g[1].startswith(OLD_SIDE) for g in got.values()):
                raise Environment('not one of %d unchanged sources compiles (%s): the build does not work' % (len(part), got[part[0][0]][1][:120]))
            again = [x for x in part if unsettled(*got[x[0]][:2])] if len(part) > 1 else []
            rows = []
            for x in part:
                p, raw, new, info, k = x
                if x in again:
                    continue
                verdict, detail = got[p][:2]
                if verdict == 'ERROR' and detail == 'no object':   # alone, and the old side has its object: the error is its own
                    got[p] = ('ERROR', 'no object when compiled alone, and the compiler gave no error line')
                verdict, detail = settle(p, raw, new, got[p])
                count[verdict] += 1
                was = {new: old for old, new in info.get('renamed', {}).items()}
                rows.append((time.strftime('%Y-%m-%d %H:%M:%S'), p, k, verdict,
                             ' '.join(n + ('(was %s)' % was[n] if n in was else '') for n in info['removed']),
                             detail + ('; own members dropped: ' + '; '.join('%s %s' % (t, ','.join(m)) for t, m in info['extra'].items())
                                       if info['extra'] and verdict == 'EQUAL' else '')))
            write_log(header, rows, root)
            if again and len(again) < len(part):               # some had a result of their own: the rest without them
                say('  %d sources without a result of their own: again without the other %d' % (len(again), len(part) - len(again)))
                queue.insert(0, again)
            elif again:                                        # nobody to blame: halves
                say('  %d sources without a result: in halves' % len(again))
                queue[:0] = [again[:len(again) // 2], again[len(again) // 2:]]
    return count


def splittable(e):
    """A failure of the check that may be one source's (its flags line, say), not the whole run's."""
    return not re.match(r'headers changed|the build container did not run|git ', str(e))


def header_index(root=None):
    """{bare type name: header} over the headers directly in reconstruction/include; a type that two of them define is left out."""
    root = root or ROOT
    seen, twice = {}, set()
    for f in sorted(os.listdir(os.path.join(root, INC))):
        if not f.lower().endswith('.h'):
            continue
        text = read(os.path.join(INC, f), root).decode('latin-1').replace('\r\n', '\n')
        for name in cxx.Source(text).types:
            n = cxx.bare(name)
            if seen.setdefault(n, f) != f:
                twice.add(n)
    return {n: f for n, f in seen.items() if n not in twice}


def for_submission(raw, still_matches, root=None):
    """Shared headers in place of the private copies of a new source, as far as it keeps matching.

    still_matches(bytes) compiles and grades a text: True when every function that matched still does. Returns (bytes, taken,
    kept): the text to file, the headers it now includes, and {type: (header, why its private copy stays)}. First all headers
    at once; if that fails, one after the other, keeping what holds."""
    root = root or ROOT
    index = header_index(root)
    src = cxx.Source(raw.decode('latin-1').replace('\r\n', '\n'))
    mine = {cxx.bare(n) for n in src.types if cxx.bare(n) == n}
    heads = sorted({index[t] for t in mine if t in index}, key=lambda h: (-len(header_types(h, root)[0]), h))
    if not heads or src.unread:
        return raw, [], {}
    why = {}

    def apply(text, hs):
        done = []
        for h in hs:
            new, info = rewrite(text, h, header_types(h, root)[0], root=root)
            if new is not None and info['removed']:
                text = new
                done.append(h)
            elif info['skip']:
                why.setdefault(h, 'not tried: ' + info['skip'])
        return text, done
    text, taken = apply(raw, heads)
    if taken and not still_matches(text):
        first, text, taken = taken, raw, []
        if len(first) == 1:
            why[first[0]] = 'with the shared header the match is lost'
        for h in heads if len(first) > 1 else ():
            new, done = apply(text, [h])
            if done and still_matches(new):
                text, taken = new, taken + done
            elif done:
                why[h] = 'with the shared header the match is lost'
    left = {cxx.bare(n) for n in cxx.Source(text.decode('latin-1').replace('\r\n', '\n')).types}
    return text, taken, {t: (index[t], why.get(index[t], 'not tried')) for t in sorted(mine & left) if t in index}


def all_header_types(root=None):
    """Bare names of the types that any header below reconstruction/include defines."""
    root = root or ROOT
    names = set()
    for d, _, files in os.walk(os.path.join(root, INC)):
        for f in files:
            if f.lower().endswith(('.h', '.hpp', '.inl')):
                with open(os.path.join(d, f), 'rb') as h:
                    names |= {cxx.bare(n) for n in cxx.Source(h.read().decode('latin-1').replace('\r\n', '\n')).types}
    return names


def normal_form(code):
    """A definition without what differs between copies for no reason: comments (blanked in `code` already), whitespace
    and the address suffixes of all names in it."""
    return '\x1f'.join(cxx.bare(t) for t in cxx.tokens(code))


def identical_copies(folder='', minimum=2, share=0.5, root=None):
    """Types without a shared header whose private copies mostly agree.
    ([row], totals): a row is {name, copies, bodies, modal, share, source, uses}; source is the first file, in path order,
    that holds the most common body; uses are the other listed or header types that body names. Rows: most common body
    in at least `share` of at least `minimum` copies, sorted by the number of agreeing copies. totals counts all names
    without a header: definitions, names, those with two copies or more, and the copies equal to the most common body of
    their name where at least two agree."""
    root = root or ROOT
    known = all_header_types(root)
    by = collections.defaultdict(dict)                         # name -> digest -> [copies, first path]
    total = collections.Counter()
    for d, dirs, files in os.walk(os.path.join(root, SRC, folder)):
        dirs.sort()
        for f in sorted(files):
            if not f.lower().endswith(SOURCES):
                continue
            p = os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/')
            src = cxx.Source(read(p, root).decode('latin-1'))
            total['sources'] += 1
            if src.unread:                                     # its items cannot be trusted
                total['unread'] += 1
                continue
            for name, (_, _, a, e) in src.types.items():
                n = cxx.bare(name)
                total['definitions'] += 1
                total['suffixed'] += n != name
                if n in known:
                    total['with a header'] += 1
                    continue
                slot = by[n].setdefault(hashlib.sha1(normal_form(src.code[a:e]).encode('latin-1', 'replace')).hexdigest(), [0, p])
                slot[0] += 1
    rows = []
    for n, bodies in by.items():
        copies = sum(c for c, _ in bodies.values())
        modal, path = max(bodies.values(), key=lambda v: (v[0], v[1]))
        total['names'] += 1
        total['without a header'] += copies
        if copies >= 2:
            total['names with copies'] += 1
            total['copies'] += copies
            total['equal to the most common'] += modal if modal >= 2 else 0
        if copies >= minimum and modal >= share * copies:
            rows.append({'name': n, 'copies': copies, 'bodies': len(bodies), 'modal': modal, 'share': round(modal / copies, 3), 'source': path})
    rows.sort(key=lambda r: (-r['modal'], r['name']))
    listed = {r['name'] for r in rows}
    return rows, dict(total), listed, known


TYPE_WORDS = frozenset('unsigned signed int char short long float double void bool __int64 wchar_t __int8 __int16 __int32 '
                       '__cdecl __stdcall __fastcall __thiscall'.split())
PLAIN_WORDS = cxx.KEYWORDS | TYPE_WORDS | frozenset('__inline __w64 __unaligned'.split())
CLASS_KEYS = ('class', 'struct', 'union', 'enum', 'typename')
NAME = re.compile(r'[A-Za-z_]\w*\Z')


def undefined_names(text, name):
    """Names the definition of `name` uses and does not declare itself, sorted: what a header made of this text alone lacks.
    Found by reading the tokens, not by parsing: a name counts as declared when it follows a class key, stands where a
    declarator's name stands (after a type, `*`, `&`, `>` or `}` and before `; , ( ) [ = : {`; after a comma too, outside
    parentheses and template arguments: `int a, b;`), or is an enumerator. A
    qualified name is one name (std::vector). The type's own name is listed when the text is a specialisation of it
    (`template <> struct Fill<0>`): the template itself is not in it."""
    mask = PP.sub('', cxx.clean(text)[1])
    toks = [''] + cxx.tokens(re.sub(r'\b__declspec\s*\([^()]*\)|\bthrow\s*\([^()]*\)', ' ', mask)) + ['']
    declared, used, special = {name}, set(), set()
    enum = [0]                                                 # per open brace: is it the body of an enum
    round_, angle = 0, 0                                       # open ( and < of the statement so far
    for i in range(1, len(toks) - 1):
        t, prev, nxt = toks[i], toks[i - 1], toks[i + 1]
        if t in (';', '{', '}'):
            round_ = angle = 0
        round_ += (t == '(') - (t == ')')
        angle = max(angle + (t == '<' and bool(NAME.match(prev))) - (t == '>') - 2 * (t == '>>'), 0)
        if t == '{':
            k = i - 2 if NAME.match(prev) and prev != 'enum' else i - 1
            enum.append(toks[k] == 'enum')
        elif t == '}' and len(enum) > 1:
            enum.pop()
        if not NAME.match(t) or t in PLAIN_WORDS or prev in ('->', '.', '::'):
            continue
        if prev in ('const', 'volatile') and toks[i - 2] not in (',', '(', '<', ';', '{', '}', ''):
            prev = toks[i - 2]                                 # Key const k, T *const p
        if enum[-1] and prev in ('{', ','):
            declared.add(t)
        elif prev in CLASS_KEYS and not (NAME.match(nxt) and nxt not in PLAIN_WORDS) and nxt != '::':
            declared.add(t)
            if nxt == '<' and t == name:
                special.add(t)
        elif nxt in (';', ',', '(', ')', '[', '=', ':', '{', '>') and (
                prev in ('*', '&', '>', '}', '~') or (NAME.match(prev) and (prev not in PLAIN_WORDS or prev in TYPE_WORDS))):
            declared.add(t)
        elif prev == ',' and nxt in (';', ',', '[', '=', ':') and not round_ and not angle:
            declared.add(t)
        else:
            k = i
            while toks[k + 1] == '::' and NAME.match(toks[k + 2]):
                k += 2
            used.add('::'.join(toks[i:k + 1:2]))
    return sorted({u for u in used if u.split('::')[0] not in declared} | special)


def draft_header(row, listed, known, root=None):
    """The text of a draft header for one row of identical_copies: the most common body as it stands in its first source,
    comments kept, address suffixes of all names taken away. Not compiled; the types it names are not declared in it."""
    src = cxx.Source(read(row['source'], root).decode('latin-1'))
    name = next(n for n in src.types if cxx.bare(n) == row['name'])
    _, _, a, e = src.types[name]
    uses = sorted({cxx.bare(t) for t in cxx.tokens(src.mask[a:e])} & (listed | known) - {row['name']})
    head = ['// Draft of a shared header for %s: the body that %d of its %d private copies below reconstruction/src have' % (row['name'], row['modal'], row['copies']),
            '// (%d different bodies; address suffixes, comments and whitespace aside). Taken from %s.' % (row['bodies'], row['source']),
            '// Never compiled. To try it: put it into reconstruction/include, declare or include what it uses, commit,',
            '// then `./sc4 struct adopt run %s.h --rename-suffixed`: the object check decides, source by source.' % row['name']]
    if uses:
        head.append('// uses: ' + ', '.join('%s%s' % (u, '' if u in known else ' (no header yet)') for u in uses))
    body = cxx.bare_text(src.raw[a:e]).rstrip()
    other = undefined_names(body, row['name'])
    if other:
        head.append('// Types that have to come from elsewhere: ' + ', '.join(other))
    return '\n'.join(head) + '\n#pragma once\n\n' + body + '\n'


def write_drafts(rows, listed, known, folder, root=None):
    """Write DIR/<name>.h for every row; returns the paths. Never below reconstruction/include."""
    root = root or ROOT
    full = os.path.realpath(os.path.join(root, folder))
    inc = os.path.normcase(os.path.realpath(os.path.join(root, INC)))
    if os.path.normcase(full) == inc or os.path.normcase(full).startswith(inc + os.sep):
        raise SystemExit('adopt: drafts are not written below %s: a header there is used by the build' % INC)
    os.makedirs(full, exist_ok=True)
    out = []
    for r in rows:
        p = os.path.join(full, re.sub(r'\W', '_', r['name']) + '.h')
        with open(p, 'w', encoding='latin-1', newline='\n') as f:
            f.write(draft_header(r, listed, known, root))
        out.append(p)
    return out


def main(argv):
    p = argparse.ArgumentParser(prog='adopt', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('command', choices=('plan', 'run', 'show', 'candidates'))
    p.add_argument('header', nargs='?')
    p.add_argument('--folder', default='')
    p.add_argument('--list')
    p.add_argument('--from-include')
    p.add_argument('--write')
    p.add_argument('--share', type=float, default=0.5)
    for o, d in (('--batch', 40), ('--jobs', 2), ('--limit', 0), ('--min', 2), ('--top', 40)):
        p.add_argument(o, type=int, default=d)
    for o in ('--retry', '--json', '--spread', '--drop-members', '--new-names', '--rename-suffixed'):
        p.add_argument(o, action='store_true')
    a = p.parse_args(argv)
    if (a.command == 'candidates') == bool(a.header):
        p.error('candidates takes no header' if a.header else 'a header is needed: adopt %s <header>' % a.command)
    listed = None
    if a.list:
        with open(a.list) as f:
            listed = [x.strip() for x in f if x.strip()]
    d = {'command': a.command, 'header': a.header}
    out = []
    if a.command == 'candidates':
        rows, total, names, known = identical_copies(a.folder, a.min, a.share)
        top = rows[:a.top] if a.top else rows
        d.pop('header')
        d.update(totals=total, listed=len(rows), agreeing=sum(r['modal'] for r in rows), rows=rows)
        out.append('%d sources read (%d more the scanner cannot read), %d type definitions, %d of them under a suffixed name' % (
            total.get('sources', 0) - total.get('unread', 0), total.get('unread', 0), total.get('definitions', 0), total.get('suffixed', 0)))
        out.append('%d definitions of %d names have no shared header; %d names have two copies or more (%d definitions),' % (
            total.get('without a header', 0), total.get('names', 0), total.get('names with copies', 0), total.get('copies', 0)))
        out.append('  and %d of those equal the most common body of their name' % total.get('equal to the most common', 0))
        out.append('%d names with at least %d copies and at least %d%% of them the same: %d copies in all, %d with the most common body' % (
            len(rows), a.min, round(a.share * 100), sum(r['copies'] for r in rows), d['agreeing']))
        for n in (50, 200, 1000):
            if len(rows) > n:
                out.append('  the first %d names: %d copies with the most common body' % (n, sum(r['modal'] for r in rows[:n])))
        out.append('%-44s %6s %6s %6s %6s' % ('name', 'copies', 'bodies', 'same', 'share'))
        out += ['%-44s %6d %6d %6d %5d%%' % (r['name'][:44], r['copies'], r['bodies'], r['modal'], round(r['share'] * 100)) for r in top]
        if a.write:
            done = write_drafts(top, names, known, a.write)
            d.update(written=len(done), folder=a.write)
            out.append('%d drafts written to %s: not compiled, not headers of the build' % (len(done), a.write))
    elif a.command == 'plan':
        rows, _ = plan(a.header, a.folder, listed, a.from_include, rename=a.rename_suffixed)
        ready = [r for r in rows if r[2] is not None]
        why = collections.Counter(r[3]['skip'].split(': ')[0] if r[3]['skip'].startswith(NO_RENAME) else
                                  re.sub(r'^\w+ (carries|is defined|also declares).*', r'a type \1 ...', r[3]['skip'])
                                  for r in rows if r[2] is None)
        renamed = [r for r in ready if r[3].get('renamed')]
        lines = sum(r[1].count(b'\n') - r[2].count(b'\n') for r in ready)
        plain = [r for r in ready if not r[3]['extra']]
        d.update(ready=len(ready), plain=len(plain), lines=lines, skipped=dict(why), rename=len(renamed),
                 files=[{'path': r[0], 'removed': r[3]['removed'], 'extra': r[3]['extra'], 'renamed': r[3].get('renamed', {})} for r in ready])
        out.append('%d sources can be tried, %d lines of private definitions would go' % (len(ready), lines))
        defs = collections.Counter(m for r in ready for m in r[3].get('defines', ()))
        nov = collections.Counter(n for r in ready for n in r[3].get('novtable', ()))
        d.update(defines=dict(defs), novtable=dict(nov))
        for m, n in sorted(defs.items()):
            out.append('  %d of them had a copy without a vtable and get `#define %s` above the include, so the type stays as it was' % (n, m))
        for t, n in sorted(nov.items(), key=lambda x: -x[1]):
            out.append('  %d of them have %s as __declspec(novtable), and its header has no switch for that: the constructor of the type '
                       'changes, expect UNDECIDED or DIFFERENT (the switch: see gzcom.h)' % (n, t))
        if a.rename_suffixed:
            d.update(rename_plain=sum(1 for r in renamed if not r[3]['extra']), in_strings=sum(1 for r in renamed if r[3].get('strings')))
            out.append('  %d of them need a rename of suffixed names first (%d of those have no members of their own); expect new '
                       'linker names: --new-names' % (len(renamed), d['rename_plain']))
            if d['in_strings']:
                out.append('  %d of those also have the suffixed name in a string, which stays as it is' % d['in_strings'])
        else:
            seen = {r[0] for r in rows}
            more = sum(1 for q, _ in candidates(header_types(a.header)[0], a.folder, listed, suffixed=True) if q not in seen)
            d.update(suffixed_only=more)
        out.append('  %d of them declare nothing that the headers lack; %d have members of their own (listed first below)' % (
            len(plain), len(ready) - len(plain)))
        for r in sorted(ready, key=lambda r: -len(r[3]['extra']))[:15]:
            if r[3]['extra']:
                out.append('    %s: %s' % (r[0][len(SRC) + 1:], '; '.join('%s has %s' % (t, ', '.join(m[:6])) for t, m in r[3]['extra'].items())[:160]))
        out += ['not taken, %d: %s' % (n, w) for w, n in why.most_common()]
        if d.get('suffixed_only'):
            out.append('not looked at, %d: sources that name its types only with an address suffix (--rename-suffixed)' % d['suffixed_only'])
    elif a.command == 'run':
        t0 = time.time()
        from structwork import trees
        try:
            n = run(a.header, a.folder, listed, a.from_include, a.batch, a.jobs, a.limit, a.retry,
                    say=lambda s: print(s, file=sys.stderr, flush=True), stop_on=(trees.Fail,), spread=a.spread, new_names=a.new_names, drop_members=a.drop_members,
                    rename=a.rename_suffixed)
        except (trees.Fail, Environment) as e:
            print('error: %s' % e)
            if str(e).startswith('headers changed'):
                print('The check compares with HEAD: commit changed headers first, then run again.')
            return 1
        except KeyboardInterrupt:
            print('stopped: the working tree holds the sources kept so far and nothing else of this run')
            return 130
        d.update(verdicts=dict(n), seconds=round(time.time() - t0, 1))
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'nothing to try')
        out.append('written: the EQUAL ones, as working-tree changes. No other file was touched; reasons in %s' % os.path.relpath(log_path(a.header), ROOT))
        if n.get('HAS OWN MEMBERS'):
            out.append('%d sources declare members the header lacks and were not tried: `adopt plan` lists them; add the members to the header, or --drop-members' % n['HAS OWN MEMBERS'])
        if n.get('EQUAL, NEW NAMES'):
            out.append('%d sources are EQUAL but would give addresses new linker names and were not written: --new-names keeps them (then `struct register` and a full build)' % n['EQUAL, NEW NAMES'])
    else:
        rows = load_log(a.header)
        n = collections.Counter(r[3] for r in rows.values())
        d.update(verdicts=dict(n), rows=[r[1:] for r in rows.values() if r[3] != 'EQUAL'])
        out.append(', '.join('%d %s' % (v, k) for k, v in n.most_common()) or 'no run yet')
        out += ['  %-12s %s  %s' % (r[3], r[1][len(SRC) + 1:], r[5][:140]) for r in sorted(rows.values(), key=lambda r: (r[3], r[1])) if r[3] != 'EQUAL']
    print(json.dumps(d) if a.json else '\n'.join(out))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
