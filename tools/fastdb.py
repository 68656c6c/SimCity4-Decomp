"""Parse-once caches for the tables every ./sc4 call reads (docs/latency.md).

work/fndb.tsv (15 MB) and reconstruction/decompiled.txt (5 MB) were parsed in full by every command,
also by the ones that look up one function (status-of, note, check, packet). Here the parsed form is kept
under .local/cache/, and a single-row lookup reads only that row.

    t = fastdb.table('fndb', path, parse_rows)        # t.all(): the whole dict; t.rows(keys): only those rows, read singly
    m = fastdb.whole('integrated', path, parse)       # any picklable value, loaded whole

Never stale:
  * a cache is used only when the source file has the size and modification time (ns) it had when it was
    parsed, both taken before and after the read that was parsed;
  * a source modified less than RACY seconds before it was parsed is not cached at all: a second write in
    the same clock tick with the same size could not be told apart (the same rule git has for its index);
  * a cache that cannot be read, is cut off or was written by another version of this file is ignored;
  * the cache file is replaced atomically, so a reader sees the old one or the new one.
SC4_CACHE=0 turns all of it off: every call then parses the source as before.
"""
import os
import pickle
import struct
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIR = os.path.join(ROOT, '.local', 'cache')
VERSION = 3                 # change when the layout of a cache file or of the parsed values changes
RACY = 2.0                  # seconds
MAGIC = b'SC4CACHE'


def enabled():
    return os.environ.get('SC4_CACHE', '1') not in ('0', 'off', 'no')


def stamp(path):
    """(size, mtime in ns) of a file, or None"""
    try:
        st = os.stat(path)
    except OSError:
        return None
    return (st.st_size, st.st_mtime_ns)


def _settled(key, now=None):
    """the file was last written long enough ago that its stamp identifies its content"""
    return key is not None and (now if now is not None else time.time()) - key[1] / 1e9 > RACY


def _file(name):
    return os.path.join(DIR, name + '.cache')


def _write(name, head, blobs):
    """the cache file: magic, length of the pickled head, head, blobs. Failing to write is not an error."""
    try:
        os.makedirs(DIR, exist_ok=True)
        tmp = '%s.%d.tmp' % (_file(name), os.getpid())
        h = pickle.dumps(head, 4)
        with open(tmp, 'wb') as f:
            f.write(MAGIC + struct.pack('<Q', len(h)) + h)
            for b in blobs:
                f.write(b)
        os.replace(tmp, _file(name))
    except OSError:
        try:
            os.remove(tmp)
        except (OSError, UnboundLocalError):
            pass


def _open(name, path, key):
    """(open file, head, offset of the blobs) of a cache that is valid for `path` as it is now, or None"""
    try:
        f = open(_file(name), 'rb')
    except OSError:
        return None
    try:
        first = f.read(16)
        if first[:8] != MAGIC or len(first) != 16:
            raise ValueError
        n = struct.unpack('<Q', first[8:])[0]
        raw = f.read(n)
        if len(raw) != n:
            raise ValueError
        head = pickle.loads(raw)
        if (head.get('version') != (VERSION, sys.version_info[:2]) or head.get('key') != key
                or head.get('path') != os.path.abspath(path) or os.fstat(f.fileno()).st_size != 16 + n + head['size']):
            raise ValueError
        return f, head, 16 + n
    except Exception:
        f.close()
        return None


def _head(path, key, **more):
    return dict(version=(VERSION, sys.version_info[:2]), key=key, path=os.path.abspath(path), **more)


def whole(name, path, parse):
    """parse(path), kept as one pickle while the file does not change"""
    if not enabled():
        return parse(path)
    key = stamp(path)
    got = _open(name, path, key) if key else None
    if got:
        f, head, at = got
        try:
            with f:
                return pickle.loads(f.read(head['size']))
        except Exception:
            pass
    value = parse(path)
    if key and key == stamp(path) and _settled(key):
        blob = pickle.dumps(value, 4)
        _write(name, _head(path, key, size=len(blob)), [blob])
    return value


class Table:
    """A {key: row} table: all() gives the whole dict, rows(keys) only the rows of those keys, read one by one from the
    cache file when there is one. Both give what parse() gave: plain dicts, the rows in the file's order."""

    def __init__(self, rows=None, f=None, index=None, at=0, everything=None):
        self._rows, self._f, self._index, self._at, self._all = rows, f, index, at, everything

    def all(self):
        if self._rows is None:
            off, n = self._all
            self._f.seek(self._at + off)
            self._rows = pickle.loads(self._f.read(n))
            self.close()
        return self._rows

    def rows(self, keys):
        """{key: row} for the keys that have one"""
        if self._rows is not None:
            return {k: self._rows[k] for k in keys if k in self._rows}
        out = {}
        for k in keys:
            if k in self._index and k not in out:
                off, n = self._index[k]
                self._f.seek(self._at + off)
                out[k] = pickle.loads(self._f.read(n))
        return out

    def close(self):
        if self._f is not None:
            self._f.close()
            self._f = None


def table(name, path, parse):
    """parse(path) -> {key: row} as a Table, kept in a cache file while the source file does not change"""
    if not enabled():
        return Table(parse(path))
    key = stamp(path)
    got = _open(name, path, key) if key else None
    if got:
        f, head, at = got
        try:
            f.seek(at)
            index = pickle.loads(f.read(head['index']))
            return Table(None, f, index, at + head['index'], head['all'])
        except Exception:
            f.close()
    rows = parse(path)
    if key and key == stamp(path) and _settled(key) and type(rows) is dict:
        blobs, index, off = [], {}, 0
        for k, r in rows.items():
            b = pickle.dumps(r, 4)
            index[k] = (off, len(b))
            blobs.append(b)
            off += len(b)
        everything = pickle.dumps(rows, 4)
        ix = pickle.dumps(index, 4)
        _write(name, _head(path, key, size=len(ix) + off + len(everything), index=len(ix), all=(off, len(everything))),
               [ix] + blobs + [everything])
    return Table(rows)
