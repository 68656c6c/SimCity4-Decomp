"""The libraries of the program: link the library trees of src/ as real .lib files.

reconstruction/archives.txt says which folders under src/ (layout A, tools/layout.py) and which single objects (of sources elsewhere, or of
the placed public libraries, place/libs) go into which archive. The game's own code (SC4000) was no library
in the original and stays objects, and so does what has no known library yet. sync.py calls write(), which puts into the build tree, folder archives/:

    libs.bat        one lib.exe call per archive
    link.rsp        the archives
    names.bat       sets what build.bat links: ARCHIVES, LIBOBJ, SRCOBJ
    member<n>.rsp   /INCLUDE:<member symbol> for every member: link 7.10 has no /WHOLEARCHIVE and leaves out a member nothing refers to
    src<n>.rsp, placed<n>.rsp   the objects that stay objects

Every object that can be a member carries a symbol of its own, `__member_<object>`, added when it is placed (objplace -member), so a member
needs no name that is unique in the program, and no list depends on what an object defines.
"""
import glob
import os
import re
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402

TABLE = 'archives.txt'
LIMIT = 90000           # (link 7.10 misreads a response file much over 150 KB)
OBJ = 'out\\ReleaseSRT\\obj\\'


def table(path=None):
    """({folder below src/: archive}, {object, lower case: archive}) of archives.txt"""
    folders, objects, archives = {}, {}, {}
    path = path or os.path.join(layout.RECON, TABLE)
    if not os.path.exists(path):
        sys.exit('%s is missing: it says what belongs to which library' % path)
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        w = line.split('#')[0].split()
        if not w:
            continue
        if len(w) < 3 or w[1] not in ('folder', 'objects') or not re.match(r'[A-Za-z]\w*\Z', w[0]):
            sys.exit('%s line %d: want "<archive> folder <folder> ..." or "<archive> objects <object> ..."' % (TABLE, n))
        if archives.setdefault(w[0].lower(), w[0]) != w[0]:      # (one file on Windows)
            sys.exit('%s line %d: %s and %s are the same file name' % (TABLE, n, w[0], archives[w[0].lower()]))
        for x in w[2:]:
            into, key = (folders, x.strip('/')) if w[1] == 'folder' else (objects, x.lower())
            if into.setdefault(key, w[0]) != w[0]:
                sys.exit('%s line %d: %s is in two archives' % (TABLE, n, x))
    return folders, objects


def archive_of(path, folders, objects):
    """the archive of a source, or None: by its name, else the longest folder of the table that holds it"""
    a = objects.get(os.path.splitext(os.path.basename(path))[0].lower())
    d = os.path.dirname(layout.rel_src(path))[len('src/'):]
    while d and not a:
        a = folders.get(d)
        d = d.rpartition('/')[0]
    return a


def symbol(stem, kind='src'):
    return '__member_%s%s' % ('' if kind == 'src' else kind + '_', stem)


def member_args(path, tab):
    """objplace arguments for a source. tab: table()"""
    return ['-member', symbol(os.path.splitext(os.path.basename(path))[0])] if archive_of(path, *tab) else []


def placed_args(stem, tab):
    """objplace arguments for an object of place/libs"""
    return ['-member', symbol(stem, 'libs')] if stem.lower() in tab[1] else []


def parts(lines):
    out, size = [[]], 0
    for x in lines:
        if size and size + len(x) + 2 > LIMIT:
            out.append([])
            size = 0
        out[-1].append(x)
        size += len(x) + 2
    return out


def plan(sources, placed, folders, objects):
    """({archive: [(kind, stem)]}, [(kind, stem)] left as objects), in order of the object names"""
    libs, left = {}, []
    for p in sources:
        stem, a = os.path.splitext(os.path.basename(p))[0], archive_of(p, folders, objects)
        (libs.setdefault(a, []) if a else left).append(('src', stem))
    for stem in placed:
        a = objects.get(stem.lower())
        (libs.setdefault(a, []) if a else left).append(('libs', stem))
    key = lambda m: (m[0], m[1].lower() + '.obj')
    return {a: sorted(libs[a], key=key) for a in sorted(libs, key=str.lower)}, sorted(left, key=key)


def without_library(sources, folders, objects):
    """sources of a library tree that no line of the table names. The game's own tree (SC4000) was no library"""
    return [p for p in sources if layout.in_lib_tree(layout.rel_src(p)) and not layout.rel_src(p).startswith('src/SC4000/') and not archive_of(p, folders, objects)]


def files(libs, left):
    """{file name: lines} of the folder archives/"""
    out, bat, link = {}, [], []

    def rsp(name, lines):
        names = []
        for i, part in enumerate(parts(lines)):
            names.append('%s%d.rsp' % (name, i))
            out[names[-1]] = part
        return ['@archives\\' + n for n in names]
    for a, ms in libs.items():
        bat.append('lib /nologo /out:archives\\%s.lib %s || exit /b 1' % (a, ' '.join(rsp(a + '_', [OBJ + '%s\\%s.obj' % m for m in ms]))))
        link.append('archives\\%s.lib' % a)
    out['libs.bat'] = bat
    out['link.rsp'] = link
    keep = rsp('member', ['/INCLUDE:' + symbol(s, k) for ms in libs.values() for k, s in ms])
    src = rsp('src', [OBJ + 'src\\%s.obj' % s for k, s in left if k == 'src'])
    lib = rsp('placed', [OBJ + 'libs\\%s.obj' % s for k, s in left if k == 'libs'])
    out['names.bat'] = ['set SRCOBJ=%s' % ' '.join(src), 'set LIBOBJ=%s' % ' '.join(lib), 'set ARCHIVES=%s @archives\\link.rsp' % ' '.join(keep)]
    return out


def write(dest):
    """write archives/ in the build tree; returns a line for the log"""
    top = os.path.join(dest, 'archives')
    if os.path.isdir(top):
        shutil.rmtree(top)
    folders, objects = table()
    placed = [os.path.splitext(os.path.basename(p))[0] for p in glob.glob(os.path.join(layout.RECON, 'place', 'libs', '*.map'))]
    sources = list(layout.iter_sources())
    have = [s.lower() for s in placed] + [os.path.splitext(os.path.basename(p))[0].lower() for p in sources]
    wrong = sorted(x for x in objects if have.count(x) != 1)
    if wrong:
        sys.exit('%s: no single object is called %s: renamed or merged? Correct its "objects" line' % (TABLE, ', '.join(wrong[:5])))
    lost = sorted({os.path.dirname(layout.rel_src(p)) for p in without_library(sources, folders, objects)})
    if lost:
        sys.exit('%s: %s is in no library: add the folder' % (TABLE, ', '.join(lost[:5])))
    libs, left = plan(sources, placed, folders, objects)
    if not libs:
        sys.exit('%s names no source and no object: no library to link' % TABLE)
    os.makedirs(top)
    for name, lines in files(libs, left).items():
        with open(os.path.join(top, name), 'w', newline='\r\n') as f:
            f.write(''.join(x + '\n' for x in lines))
    return 'archives: %d libraries with %d members, %d objects stay objects' % (len(libs), sum(map(len, libs.values())), len(left))
