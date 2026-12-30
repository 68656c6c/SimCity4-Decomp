"""Objects by the hash of everything their compile read (docs/latency.md). Off unless SC4_OBJCACHE is set.

A compile in the build container is a function of: the source text and name, the command line (batch file and
response files), every header the include folders hold, the compiler (the image the container runs) and the scripts
that drive it. `Key` hashes these, as `fingerprint` in tools/structwork/trees.py does for a whole object check; the
value is the object file and the text the compiler printed. Nothing here changes what a compile produces: a miss runs
the compile exactly as before, a hit hands back the bytes an identical compile produced earlier.

    SC4_OBJCACHE=1        use it; file hashes are remembered by size and modification time, the container's image
                          for ten minutes (as tools/cbox.sh does) or until its job server changes
    SC4_OBJCACHE=strict   use it; hash every file and ask docker for the image at every compile
    SC4_OBJCACHE_DIR      where (default .local/cache/obj)
    SC4_OBJCACHE_MAX_MB   size at which the least recently used objects go (default 2000)

    python tools/objcache.py stats      hits, misses and size
    python tools/objcache.py clear      remove every stored object
"""
import hashlib
import json
import os
import pickle
import random
import re
import shutil
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILDROOT = os.path.join(ROOT, 'buildroot')
CACHE = os.path.join(ROOT, '.local', 'cache')
MOUNT = 'c:\\simcity4'                       # buildroot/ as the container sees it
RACY = 2.0                                   # a file written less than this many seconds ago is hashed again next time
IMAGE_TTL = 600
# (the same expression as tools/structwork/trees.py INCLUDE: group 1 a quoted or bracketed name, group 2 anything else)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*(?:["<]([^">\n]+)[">]|(\S+))', re.M)
# the scripts between a tool and the compiler: a change in any of them empties the cache
TOOLS = ('objcache.py', 'decfast.py', 'dec.sh', 'cbox.sh', 'cjob.py', 'cserve.ps1', 'flagcheck.py', 'structwork/trees.py')


def mode():
    m = os.environ.get('SC4_OBJCACHE', '').strip().lower()
    return '' if m in ('', '0', 'off', 'no') else ('strict' if m == 'strict' else 'on')


def enabled():
    return bool(mode())


def store_dir():
    return os.environ.get('SC4_OBJCACHE_DIR') or os.path.join(CACHE, 'obj')


# ------------------------------------------------------------------ hashing files and folders
_memo = None
_memo_dirty = False


def _memo_file():
    return os.path.join(store_dir(), 'filehash.memo')


def _load_memo():
    global _memo
    if _memo is None:
        try:
            with open(_memo_file(), 'rb') as f:
                _memo = pickle.load(f)
            if type(_memo) is not dict:
                _memo = {}
        except Exception:
            _memo = {}
    return _memo


def save_memo():
    global _memo_dirty
    if not _memo_dirty or _memo is None:
        return
    try:
        os.makedirs(store_dir(), exist_ok=True)
        tmp = '%s.%d.tmp' % (_memo_file(), os.getpid())
        with open(tmp, 'wb') as f:
            pickle.dump(_memo, f, 4)
        os.replace(tmp, _memo_file())
        _memo_dirty = False
    except OSError:
        pass


def sha(data):
    return hashlib.sha256(data).hexdigest()


def file_digest(path):
    """sha256 of a file's bytes, 'none' when there is no such file. Unless SC4_OBJCACHE=strict, a file that has the
    size and time it had when it was last hashed, and was written more than RACY seconds before that, is not read again."""
    global _memo_dirty
    try:
        st = os.stat(path)
    except OSError:
        return 'none'
    if os.path.isdir(path):
        return 'folder'
    strict = mode() == 'strict'
    k = os.path.abspath(path)
    if not strict:
        got = _load_memo().get(k)
        if got and got[0] == st.st_size and got[1] == st.st_mtime_ns:
            return got[2]
    try:
        with open(path, 'rb') as f:
            d = sha(f.read())
    except OSError:
        return 'none'
    if not strict and time.time() - st.st_mtime > RACY:
        try:
            st2 = os.stat(path)
        except OSError:
            return d
        if (st2.st_size, st2.st_mtime_ns) == (st.st_size, st.st_mtime_ns):
            _load_memo()[k] = (st.st_size, st.st_mtime_ns, d)
            _memo_dirty = True
    return d


def tree_digest(top):
    """one hash for the names and contents of all files under a folder ('none': no such folder)"""
    if not os.path.isdir(top):
        return file_digest(top)
    h = hashlib.sha256()
    for d, dirs, files in os.walk(top):
        dirs.sort()
        rel = os.path.relpath(d, top).replace(os.sep, '/')
        for f in sorted(files):
            h.update(('%s/%s %s\n' % (rel, f, file_digest(os.path.join(d, f)))).encode('utf-8', 'surrogateescape'))
    return h.hexdigest()


def tools_digest():
    h = hashlib.sha256()
    for f in TOOLS:
        try:
            with open(os.path.join(ROOT, 'tools', f), 'rb') as fh:      # always read: seven small files
                h.update(('%s %s\n' % (f, sha(fh.read()))).encode())
        except OSError:
            h.update(('%s none\n' % f).encode())
    return h.hexdigest()


# ------------------------------------------------------------------ the compiler
def _box():
    if os.environ.get('SC4_BOX'):
        return os.environ['SC4_BOX']
    key = os.path.abspath(BUILDROOT).replace(os.sep, '/').lower()          # tools/layout.py box_name
    return 'sc4b-' + hashlib.sha1(key.encode()).hexdigest()[:8]


def _docker(*args):
    try:
        r = subprocess.run(['docker'] + list(args), capture_output=True, timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return ''
    return r.stdout.decode(errors='replace').strip() if r.returncode == 0 else ''


def _server():
    """what tells one start of the container's job server from the next (its process id, tools/cserve.ps1)"""
    try:
        with open(os.path.join(BUILDROOT, 'try', 'q', 'heartbeat'), errors='replace') as f:
            return f.read().strip()
    except OSError:
        return ''


def compiler_id():
    """The image the build container runs (it holds the compilers), or None when docker cannot say: then nothing is
    cached. Asking docker costs about a second on Windows, so unless SC4_OBJCACHE=strict the answer is kept for
    IMAGE_TTL seconds, the time tools/cbox.sh also trusts a container without looking, and only for the same job server."""
    box, memo = _box(), os.path.join(store_dir(), 'compiler.json')
    if mode() != 'strict':
        try:
            with open(memo, encoding='utf-8') as f:
                m = json.load(f)
            if m['box'] == box and m['server'] == _server() and 0 <= time.time() - m['time'] < IMAGE_TTL and m['id']:
                return m['id']
        except Exception:
            pass
    server = _server()
    got = _docker('container', 'inspect', '-f', '{{.Image}}', box) or \
        _docker('image', 'inspect', '-f', '{{.Id}}', os.environ.get('SC4_IMG', 'icl-vs2003:latest'))
    if not got:
        return None
    try:
        os.makedirs(store_dir(), exist_ok=True)
        with open(memo + '.tmp%d' % os.getpid(), 'w', encoding='utf-8') as f:
            json.dump({'box': box, 'server': server, 'time': time.time(), 'id': got}, f)
        os.replace(memo + '.tmp%d' % os.getpid(), memo)
    except OSError:
        pass
    return got


# ------------------------------------------------------------------ what a command line reaches
def host_path(win, cwd):
    """the host path of a container path (absolute under C:\\SimCity4, or relative to the compile's folder), or None for
    a path outside the mount: that is part of the image"""
    w = win.strip().strip('"').replace('/', '\\')
    if w.lower().startswith(MOUNT + '\\') or w.lower() == MOUNT:
        return os.path.normpath(os.path.join(BUILDROOT, *[x for x in w[len(MOUNT):].split('\\') if x]))
    if re.match(r'[A-Za-z]:|\\|%', w):
        return None
    return os.path.normpath(os.path.join(cwd, *[x for x in w.split('\\') if x]))


def command_inputs(texts, cwd, skip=()):
    """What the text of a compile command (batch file lines, response files) names on the mount: every C:\\SimCity4 path
    and every /I folder, as [(container spelling, host path)], and the folders among them that are searched for headers.
    Response files (@name) are read and followed. skip: host paths that are the compile's own source and output."""
    skip = {os.path.normcase(os.path.abspath(s)) for s in skip}
    found, incs, todo, rsps = {}, [], list(texts), {}
    while todo:
        t = todo.pop()
        for m in re.finditer(r'(?<![\w%\\/])@("[^"\n]+"|[^\s"@|<>&]+)', t):
            p = host_path(m.group(1), cwd)
            if p and os.path.normcase(p) not in rsps and os.path.isfile(p):
                with open(p, 'rb') as f:
                    rsps[os.path.normcase(p)] = (m.group(1).strip('"').lower(), f.read())
                todo.append(rsps[os.path.normcase(p)][1].decode('latin-1'))
        names = [m.group(0) for m in re.finditer(r'(?i)c:[\\/]simcity4(?:[\\/][^\s;"%|<>&]*)?', t)]
        dirs = [m.group(1) for m in re.finditer(r'(?<![\w\\])[/-]I[ \t]*("[^"\n]+"|[^\s"]+)', t)]
        for w in names + dirs:
            p = host_path(w, cwd)
            if p and os.path.normcase(os.path.abspath(p)) not in skip:
                found[os.path.normcase(p)] = (w.strip('"').replace('/', '\\').lower(), p)
        incs += [p for p in (host_path(w, cwd) for w in dirs) if p]
    return sorted(found.values()), incs, sorted(rsps.values())


def inside(path, tops):
    p = os.path.normcase(os.path.abspath(path))
    return any(p == t or p.startswith(t + os.sep) for t in (os.path.normcase(os.path.abspath(x)) for x in tops))


def local_includes(text, src_dir, inc_dirs, hashed):
    """Headers a source can reach that the hashes of whole folders (`hashed`) do not cover: every name an #include in
    the source, or in a file found for such a name, gives, looked up in the source's folder and in every include folder.
    [(path, digest)] also for names that are in no such place now (a file appearing there later must miss the cache), or
    None when an #include of the source or of a file beside it takes its name from a macro: then the compile is not cached."""
    out, seen, todo = {}, set(), [(text, True)]
    bases = [src_dir] + list(inc_dirs)
    while todo:
        t, near = todo.pop()
        for name, computed in INCLUDE.findall(t):
            if computed and near:
                return None
            name = name.strip().replace('\\', '/')
            if not name or name in seen:
                continue
            seen.add(name)
            for base in bases:
                p = os.path.normpath(os.path.join(base, *name.split('/')))
                is_file = os.path.isfile(p)
                if not inside(p, hashed):
                    out[os.path.normcase(p)] = file_digest(p)
                if is_file:
                    try:
                        with open(p, encoding='latin-1') as f:
                            todo.append((f.read(), base == src_dir))
                    except OSError:
                        pass
    return sorted(out.items())


class Key:
    """sha256 over named parts; a part that is None makes the key None (not cacheable)"""

    def __init__(self):
        self.h, self.ok, self.parts = hashlib.sha256(), True, []

    def add(self, name, value):
        if value is None:
            self.ok = False
            return self
        if isinstance(value, str):
            value = value.encode('utf-8', 'surrogateescape')
        self.h.update(('%s %d %s\n' % (name, len(value), sha(value))).encode('utf-8', 'surrogateescape'))
        self.parts.append(name)
        return self

    def hex(self):
        return self.h.hexdigest() if self.ok else None


def command_key(k, texts, cwd, skip=()):
    """add to Key k everything the command text reaches on the mount; returns (folders searched for headers, hashed folders)"""
    found, incs, rsps = command_inputs(texts, cwd, skip)
    for name, data in rsps:
        k.add('response file ' + name, data)
    for spelled, p in found:
        k.add('mounted ' + spelled, tree_digest(p))
    return incs, [p for _, p in found if os.path.isdir(p)]


# ------------------------------------------------------------------ the store
def _paths(key):
    d = os.path.join(store_dir(), key[:2])
    return d, os.path.join(d, key + '.obj'), os.path.join(d, key + '.log'), os.path.join(d, key + '.ok')


def _note(what, key, about=''):
    try:
        os.makedirs(store_dir(), exist_ok=True)
        with open(os.path.join(store_dir(), 'stats.log'), 'a', encoding='utf-8', newline='\n') as f:
            f.write('%d\t%s\t%s\t%s\n' % (time.time(), what, key or '-', about))
    except OSError:
        pass


def get(key, obj_dst, about=''):
    """On a hit: write the stored object to obj_dst and return the stored compiler output (bytes). On a miss: None."""
    if not key:
        _note('uncacheable', key, about)
        return None
    d, obj, log, ok = _paths(key)
    try:
        with open(ok, encoding='utf-8') as f:
            want = json.load(f)
        with open(obj, 'rb') as f:
            data = f.read()
        with open(log, 'rb') as f:
            text = f.read()
        if sha(data) != want['obj'] or sha(text) != want['log']:
            raise ValueError
    except Exception:
        _note('miss', key, about)
        return None
    tmp = '%s.%d.tmp' % (obj_dst, os.getpid())
    try:
        os.makedirs(os.path.dirname(os.path.abspath(obj_dst)), exist_ok=True)
        with open(tmp, 'wb') as f:
            f.write(data)
        os.replace(tmp, obj_dst)
    except OSError:
        try:
            os.remove(tmp)
        except OSError:
            pass
        _note('miss', key, about)
        return None
    try:
        os.utime(ok)                      # least recently used goes first
    except OSError:
        pass
    _note('hit', key, about)
    return text


def put(key, obj_src, log, about=''):
    """store an object and the compiler's output (bytes) under key; the .ok file, written last, makes it visible"""
    if not key:
        return False
    d, obj, logp, ok = _paths(key)
    try:
        with open(obj_src, 'rb') as f:
            data = f.read()
        os.makedirs(d, exist_ok=True)
        for p, b in ((obj, data), (logp, log), (ok, json.dumps({'obj': sha(data), 'log': sha(log), 'about': about}).encode())):
            tmp = '%s.%d.tmp' % (p, os.getpid())
            with open(tmp, 'wb') as f:
                f.write(b)
            os.replace(tmp, p)
    except OSError:
        return False
    _note('store', key, about)
    if random.random() < 0.01:
        prune()
    return True


def _entries():
    for d, _, files in os.walk(store_dir()):
        for f in files:
            if f.endswith('.ok'):
                base = os.path.join(d, f[:-3])
                try:
                    yield os.path.getmtime(base + '.ok'), sum(os.path.getsize(base + e) for e in ('.obj', '.log', '.ok')), base
                except OSError:
                    pass


def prune(limit_mb=None):
    limit = (limit_mb if limit_mb is not None else float(os.environ.get('SC4_OBJCACHE_MAX_MB', '2000'))) * 1e6
    es = sorted(_entries())
    total = sum(e[1] for e in es)
    gone = 0
    for _, size, base in es:
        if total <= limit * 0.8 or total <= limit and not gone:
            break
        for e in ('.ok', '.obj', '.log'):
            try:
                os.remove(base + e)
            except OSError:
                pass
        total -= size
        gone += 1
    return gone


def stats():
    n = {}
    try:
        with open(os.path.join(store_dir(), 'stats.log'), encoding='utf-8', errors='replace') as f:
            for l in f:
                w = l.split('\t')
                if len(w) > 1:
                    n[w[1]] = n.get(w[1], 0) + 1
    except OSError:
        pass
    es = list(_entries())
    return dict(n, objects=len(es), megabytes=round(sum(e[1] for e in es) / 1e6, 1))


if __name__ == '__main__':
    if sys.argv[1:] == ['stats']:
        print(' '.join('%s %s' % kv for kv in sorted(stats().items())) + '  (%s, SC4_OBJCACHE=%s)' % (
            os.path.relpath(store_dir(), ROOT), os.environ.get('SC4_OBJCACHE', '') or 'not set: off'))
    elif sys.argv[1:] == ['clear']:
        shutil.rmtree(store_dir(), ignore_errors=True)
        print('removed ' + store_dir())
    else:
        print(__doc__)
        sys.exit(2)
