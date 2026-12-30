"""Tests of the start-up caches (tools/fastdb.py, tools/submodules.py), the object cache (tools/objcache.py) and the
one-process form of dec.sh (tools/decfast.py), with a compiler that only writes down what it was given.
`python tests/test_latency.py`. None of this needs the build container; docs/latency.md says what does."""
import hashlib
import json
import os
import pickle
import shutil
import subprocess
import sys
import tempfile
import time
import types
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import decfast  # noqa: E402
import fastdb  # noqa: E402
import objcache  # noqa: E402
import submodules  # noqa: E402
import timing  # noqa: E402
from shell import SH  # noqa: E402


def write(path, data, age=10):
    """write a file and date it `age` seconds back, so that it counts as settled"""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data if isinstance(data, bytes) else data.encode())
    t = time.time() - age
    os.utime(path, (t, t))


class Env:
    """set environment variables and module attributes for one test"""

    def __init__(self, case):
        self.case, self.env, self.attrs = case, {}, []
        case.addCleanup(self.undo)

    def setenv(self, k, v):
        self.env.setdefault(k, os.environ.get(k))
        if v is None:
            os.environ.pop(k, None)
        else:
            os.environ[k] = v

    def set(self, obj, name, value):
        self.attrs.append((obj, name, getattr(obj, name)))
        setattr(obj, name, value)

    def undo(self):
        for k, v in self.env.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
        for obj, name, value in reversed(self.attrs):
            setattr(obj, name, value)


class Tmp(unittest.TestCase):
    def setUp(self):
        self.t = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.t, True)
        self.e = Env(self)


# ---------------------------------------------------------------------------------------------- fastdb
def parse_tsv(path):
    parse_tsv.calls += 1
    out = {}
    with open(path, encoding='utf-8') as f:
        head = f.readline().rstrip('\n').split('\t')
        for l in f:
            w = l.rstrip('\n').split('\t')
            out[w[0]] = dict(zip(head, w))
    return out


parse_tsv.calls = 0
TSV = 'va\tname\tsize\n00401000\tA\t10\n00402000\tB\t20\n00403000\tC\t30\n'


class FastDb(Tmp):
    def setUp(self):
        super().setUp()
        self.e.set(fastdb, 'DIR', os.path.join(self.t, 'cache'))
        self.e.setenv('SC4_CACHE', None)
        self.p = os.path.join(self.t, 'fndb.tsv')
        write(self.p, TSV)
        parse_tsv.calls = 0

    def table(self):
        return fastdb.table('t', self.p, parse_tsv)

    def test_second_call_does_not_parse_and_gives_the_same(self):
        a = self.table().all()
        self.assertEqual(parse_tsv.calls, 1)
        t = self.table()
        self.assertEqual(parse_tsv.calls, 1)
        some = t.rows(['00402000', '00409999', '00401000', '00402000'])
        self.assertEqual(some, {'00402000': a['00402000'], '00401000': a['00401000']})
        self.assertIs(type(some['00402000']), dict)
        self.assertEqual(t.rows([]), {})
        b = t.all()
        self.assertIs(type(b), dict)
        self.assertEqual(b, a)
        self.assertEqual(list(b), list(a))                   # in the file's order
        self.assertEqual(t.rows(['00403000', 'x']), {'00403000': a['00403000']})      # after all(): from memory
        self.assertEqual(parse_tsv.calls, 1)

    def test_rows_without_a_cache(self):
        for off in ('0', None):
            self.e.setenv('SC4_CACHE', off)
            write(self.p, TSV, age=0)                         # too fresh to be cached
            t = self.table()
            self.assertEqual(sorted(t.rows(['00402000', 'nothing'])), ['00402000'])
            self.assertEqual(len(t.all()), 3)

    def test_a_changed_file_is_parsed_again(self):
        self.table().all(), self.table().close()
        write(self.p, TSV.replace('B\t20', 'B\t21'))                    # same size, another time
        self.assertEqual(self.table().rows(['00402000'])['00402000']['size'], '21')
        self.assertEqual(parse_tsv.calls, 2)
        self.assertEqual(self.table().all()['00402000']['size'], '21')
        self.assertEqual(parse_tsv.calls, 2)
        st = os.stat(self.p)
        write(self.p, TSV + '00404000\tD\t40\n')                        # another size, the same time
        os.utime(self.p, ns=(st.st_atime_ns, st.st_mtime_ns))
        self.assertIn('00404000', self.table().rows(['00404000']))
        self.assertEqual(parse_tsv.calls, 3)
        os.remove(self.p)
        with self.assertRaises(OSError):
            self.table()

    def test_a_file_just_written_is_not_cached(self):
        write(self.p, TSV, age=0)
        self.table(), self.table()
        self.assertEqual(parse_tsv.calls, 2)
        self.assertFalse(os.path.exists(fastdb._file('t')))

    def test_a_file_changed_while_it_was_parsed_is_not_cached(self):
        def parse(path):
            rows = parse_tsv(path)
            write(self.p, TSV.replace('A', 'Z'))
            return rows
        fastdb.table('t', self.p, parse)
        self.assertFalse(os.path.exists(fastdb._file('t')))

    def test_a_broken_cache_is_ignored(self):
        self.table()
        f = fastdb._file('t')
        whole = open(f, 'rb').read()
        for bad in (b'', whole[:20], whole[:-5], b'x' * len(whole), whole + b'more'):
            with open(f, 'wb') as h:
                h.write(bad)
            n = parse_tsv.calls
            self.assertEqual(self.table().all(), parse_tsv(self.p))
            self.assertEqual(parse_tsv.calls, n + 2, len(bad))
            self.assertEqual(open(f, 'rb').read(), whole)        # written again

    def test_another_version_or_another_file_is_ignored(self):
        self.table()
        self.e.set(fastdb, 'VERSION', fastdb.VERSION + 1)
        self.table()
        self.assertEqual(parse_tsv.calls, 2)
        other = os.path.join(self.t, 'other.tsv')
        shutil.copy2(self.p, other)
        fastdb.table('t', other, parse_tsv)                           # the same name, size and time, another path
        self.assertEqual(parse_tsv.calls, 3)

    def test_switched_off(self):
        self.e.setenv('SC4_CACHE', '0')
        self.table(), self.table()
        self.assertEqual(parse_tsv.calls, 2)
        self.assertFalse(os.path.exists(fastdb.DIR))
        self.assertEqual(self.table().all(), parse_tsv(self.p))

    def test_whole(self):
        calls = []

        def parse(path):
            calls.append(1)
            return sorted(parse_tsv(path))
        for _ in range(3):
            self.assertEqual(fastdb.whole('w', self.p, parse), ['00401000', '00402000', '00403000'])
        self.assertEqual(len(calls), 1)
        write(self.p, TSV + '00404000\tD\t40\n')
        self.assertEqual(len(fastdb.whole('w', self.p, parse)), 4)
        self.assertEqual(len(calls), 2)

    def test_the_real_tables(self):
        if not os.path.exists(os.path.join(ROOT, 'work', 'fndb.tsv')):
            self.skipTest('no work/fndb.tsv')
        import pkt
        import sc4
        got = {}
        for on in ('0', None, None):
            self.e.setenv('SC4_CACHE', on)
            pkt._DB = pkt._INTEG = pkt._NEIGH = None
            pkt.integrated_src('00401000'), pkt.neighbour_flags(0x401000)
            db = sc4.fndb()
            some = list(db)[::997] + ['0040100F', 'nothing']
            got[len(got)] = (db, sc4.integrated_map(), pkt.fndb(), pkt._INTEG, pkt._NEIGH, sc4.fndb_rows(some))
        for other in (got[1], got[2]):
            for a, b in zip(got[0], other):
                self.assertIs(type(b), type(a))
                self.assertTrue(a == b)
            self.assertEqual(list(got[0][0]), list(other[0]))
        self.assertEqual(got[2][5], {k: got[0][0][k] for k in some if k in got[0][0]})
        self.assertGreater(len(got[2][5]), 10)


# ---------------------------------------------------------------------------------------------- submodules
class Submodules(Tmp):
    def setUp(self):
        super().setUp()
        self.e.set(submodules, 'ROOT', self.t)
        write(os.path.join(self.t, '.gitmodules'), '[submodule "prereq"]\n\tpath = prereq\n\turl = https://example.org/x.git\n')
        write(os.path.join(self.t, '.git', 'index'), 'index 1')
        write(os.path.join(self.t, 'prereq', '.git'), 'gitdir: ../.git/modules/prereq\n')
        self.head = os.path.join(self.t, '.git', 'modules', 'prereq', 'HEAD')
        write(self.head, 'a' * 40 + '\n')

    def test_key(self):
        k = submodules.state_key()
        self.assertIn('prereq ' + 'a' * 40, k)
        self.assertEqual(k, submodules.state_key())
        write(self.head, 'b' * 40 + '\n')
        k2 = submodules.state_key()
        self.assertNotEqual(k, k2)                                   # the submodule moved
        write(os.path.join(self.t, '.git', 'index'), 'index 2', age=20)
        k3 = submodules.state_key()
        self.assertNotEqual(k2, k3)                                  # the recorded commit may have moved
        write(os.path.join(self.t, '.gitmodules'), open(os.path.join(self.t, '.gitmodules')).read() + '\n', age=30)
        self.assertNotEqual(k3, submodules.state_key())

    def test_no_key(self):
        write(self.head, 'ref: refs/heads/main\n')                   # on a branch: its commit is not in HEAD
        self.assertIsNone(submodules.state_key())
        write(self.head, 'a' * 40 + '\n')
        write(os.path.join(self.t, '.git', 'index'), 'index 1', age=0)      # just written
        self.assertIsNone(submodules.state_key())
        write(os.path.join(self.t, '.git', 'index'), 'index 1')
        shutil.rmtree(os.path.join(self.t, 'prereq'))                # not checked out
        self.assertIsNone(submodules.state_key())

    def test_ensure_asks_git_once(self):
        calls = []
        self.e.set(submodules, 'STAMP', os.path.join(self.t, '.local', 'cache', 'submodules.stamp'))
        self.e.set(submodules, '_ensure', lambda say: calls.append('ensure') or [])
        self.e.set(submodules, 'status', lambda: calls.append('status') or [(' ', 'prereq')])
        self.e.setenv('SC4_NO_SUBMODULES', None)
        self.e.setenv('SC4_CACHE', None)
        self.assertEqual(submodules.ensure(True), [])
        self.assertEqual(calls, ['ensure', 'status'])
        self.assertEqual(submodules.ensure(True), [])
        self.assertEqual(calls, ['ensure', 'status'])                # remembered
        write(self.head, 'c' * 40 + '\n')
        submodules.ensure(True)
        self.assertEqual(calls.count('ensure'), 2)                   # the submodule moved: asked again
        self.e.setenv('SC4_CACHE', '0')
        submodules.ensure(True)
        self.assertEqual(calls.count('ensure'), 3)                   # switched off: asked every time

    def test_a_problem_is_not_remembered(self):
        calls = []
        self.e.set(submodules, 'STAMP', os.path.join(self.t, 'stamp'))
        self.e.set(submodules, '_ensure', lambda say: calls.append(1) or ['offline'])
        self.e.set(submodules, 'status', lambda: [(' ', 'prereq')])
        self.e.setenv('SC4_NO_SUBMODULES', None)
        self.e.setenv('SC4_CACHE', None)
        submodules.ensure(True), submodules.ensure(True)
        self.assertEqual(len(calls), 2)
        self.e.set(submodules, '_ensure', lambda say: calls.append(1) or [])
        self.e.set(submodules, 'status', lambda: [('-', 'prereq')])   # git does not agree that all is in place
        submodules.ensure(True), submodules.ensure(True)
        self.assertEqual(len(calls), 4)


# ---------------------------------------------------------------------------------------------- objcache
class ObjCache(Tmp):
    def setUp(self):
        super().setUp()
        self.e.setenv('SC4_OBJCACHE', '1')
        self.e.setenv('SC4_OBJCACHE_DIR', os.path.join(self.t, 'store'))
        self.e.set(objcache, '_memo', None)
        self.e.set(objcache, '_memo_dirty', False)

    def test_file_digest(self):
        p = os.path.join(self.t, 'a.h')
        self.assertEqual(objcache.file_digest(p), 'none')
        write(p, 'one')
        d = objcache.file_digest(p)
        self.assertEqual(d, hashlib.sha256(b'one').hexdigest())
        self.assertIn(os.path.abspath(p), objcache._memo)
        write(p, 'two')                                              # same size, another time
        self.assertEqual(objcache.file_digest(p), hashlib.sha256(b'two').hexdigest())
        st = os.stat(p)
        write(p, 'three')                                            # same time, another size
        os.utime(p, ns=(st.st_atime_ns, st.st_mtime_ns))
        self.assertEqual(objcache.file_digest(p), hashlib.sha256(b'three').hexdigest())
        write(p, 'fresh', age=0)                                     # just written: read, and read again next time
        self.assertEqual(objcache.file_digest(p), hashlib.sha256(b'fresh').hexdigest())
        self.assertNotEqual(objcache._memo.get(os.path.abspath(p), (0, 0, ''))[2], hashlib.sha256(b'fresh').hexdigest())
        objcache.save_memo()
        objcache._memo = None
        self.assertIsInstance(objcache._load_memo(), dict)

    def test_strict_reads_every_time(self):
        p = os.path.join(self.t, 'a.h')
        write(p, 'one')
        objcache.file_digest(p)
        st = os.stat(p)
        write(p, 'ONE')                                              # same size and time: only reading it can tell
        os.utime(p, ns=(st.st_atime_ns, st.st_mtime_ns))
        self.assertEqual(objcache.file_digest(p), hashlib.sha256(b'one').hexdigest())       # what `1` accepts
        self.e.setenv('SC4_OBJCACHE', 'strict')
        self.assertEqual(objcache.file_digest(p), hashlib.sha256(b'ONE').hexdigest())

    def test_tree_digest(self):
        top = os.path.join(self.t, 'inc')
        self.assertEqual(objcache.tree_digest(top), 'none')
        write(os.path.join(top, 'a.h'), 'a')
        write(os.path.join(top, 'stl', 'b.h'), 'b')
        seen = [objcache.tree_digest(top)]
        for change in (lambda: write(os.path.join(top, 'a.h'), 'A'), lambda: write(os.path.join(top, 'c.h'), ''),
                       lambda: os.rename(os.path.join(top, 'c.h'), os.path.join(top, 'd.h')),
                       lambda: os.rename(os.path.join(top, 'stl', 'b.h'), os.path.join(top, 'b.h')),
                       lambda: os.remove(os.path.join(top, 'd.h'))):
            change()
            seen.append(objcache.tree_digest(top))
        self.assertEqual(len(set(seen)), len(seen))
        self.assertEqual(seen[-1], objcache.tree_digest(top))

    def test_command_inputs_of_the_templates(self):
        self.e.set(objcache, 'BUILDROOT', os.path.join(self.t, 'buildroot'))
        b = objcache.BUILDROOT
        ep1 = os.path.join(b, 'SC4000Projects', 'Ep1')
        write(os.path.join(ep1, 'flags.rsp'), open(os.path.join(ROOT, 'reconstruction', 'flags.rsp'), 'rb').read())
        src, obj = os.path.join(b, 'try', 'x.cpp'), os.path.join(b, 'try', 'x.obj')
        bat = decfast.job_text('dec_template.bat', 'x', 'x.cpp', 'flags.rsp', '/EHsc').decode()
        found, incs, rsps = objcache.command_inputs([bat], ep1, skip=(src, obj, ep1))
        rel = lambda p: os.path.relpath(p, b).replace(os.sep, '/')
        self.assertEqual(sorted(rel(p) for _, p in found), ['SC4000Projects/Ep1/include', 'ThirdParty/STLport-4.6.0/stlport', 'try/include'])
        self.assertEqual(sorted(rel(p) for p in incs), ['SC4000Projects/Ep1/include', 'ThirdParty/STLport-4.6.0/stlport', 'try/include'])
        self.assertEqual([n for n, _ in rsps], ['flags.rsp'])
        for tmpl, want in (('dec_template_vc6.bat', ['ThirdParty/VC6', 'try/include']),
                           ('dec_template_vc6pp.bat', ['ThirdParty/VC6', 'ThirdParty/VC6PP/BIN/C2.DLL', 'try/include']),
                           ('dec_template_vc70.bat', ['ThirdParty/VC70', 'try/include']), ('dec_template_icl.bat', ['try/include'])):
            bat = decfast.job_text(tmpl, 'x', 'x.cpp', 'flags.rsp', '/O2').decode()
            found, incs, rsps = objcache.command_inputs([bat], ep1, skip=(src, obj, ep1))
            self.assertEqual(sorted(rel(p) for _, p in found), want, tmpl)
            self.assertEqual(rsps, [])

    def test_local_includes(self):
        src, inc = os.path.join(self.t, 'try'), os.path.join(self.t, 'inc')
        write(os.path.join(inc, 'a.h'), '#include "deep.h"\n#include MACRO(x)\n')
        write(os.path.join(src, 'near.h'), '#include <far.h>\n')
        got = objcache.local_includes('#include "a.h"\n#include "near.h"\n', src, [inc], [inc])
        names = {os.path.relpath(p, self.t).replace(os.sep, '/'): d for p, d in got}
        self.assertEqual(sorted(names), ['try/a.h', 'try/deep.h', 'try/far.h', 'try/near.h'])
        self.assertEqual(names['try/a.h'], 'none')                   # a file appearing there later changes the key
        self.assertNotEqual(names['try/near.h'], 'none')
        self.assertIsNone(objcache.local_includes('#define H "a.h"\n#include H\n', src, [inc], [inc]))
        write(os.path.join(src, 'near.h'), '#include NAME\n')
        self.assertIsNone(objcache.local_includes('#include "near.h"\n', src, [inc], [inc]))

    def test_store(self):
        obj = os.path.join(self.t, 'x.obj')
        write(obj, b'\x4c\x01object bytes\x00\xff')
        key = objcache.Key().add('a', 'b').hex()
        self.assertIsNone(objcache.get(key, os.path.join(self.t, 'out.obj')))
        self.assertFalse(os.path.exists(os.path.join(self.t, 'out.obj')))
        self.assertTrue(objcache.put(key, obj, b'x.cpp\r\nwarning C4700\r\n'))
        self.assertEqual(objcache.get(key, os.path.join(self.t, 'out.obj')), b'x.cpp\r\nwarning C4700\r\n')
        self.assertEqual(open(os.path.join(self.t, 'out.obj'), 'rb').read(), open(obj, 'rb').read())
        self.assertIsNone(objcache.get(objcache.Key().add('a', 'c').hex(), os.path.join(self.t, 'out2.obj')))
        self.assertIsNone(objcache.get(None, os.path.join(self.t, 'out2.obj')))
        self.assertFalse(objcache.put(None, obj, b''))
        s = objcache.stats()
        self.assertEqual((s['hit'], s['miss'], s['store'], s['objects']), (1, 2, 1, 1))
        d, o, l, ok = objcache._paths(key)
        with open(o, 'ab') as f:                                     # a damaged entry is a miss, never a wrong object
            f.write(b'!')
        self.assertIsNone(objcache.get(key, os.path.join(self.t, 'out3.obj')))
        self.assertFalse(os.path.exists(os.path.join(self.t, 'out3.obj')))
        objcache.put(key, obj, b'log')
        os.remove(ok)                                                # the mark written last is missing: not stored
        self.assertIsNone(objcache.get(key, os.path.join(self.t, 'out3.obj')))

    def test_key(self):
        k = lambda *parts: objcache.Key().add('x', parts[0]).add('y', parts[1]).hex()
        self.assertEqual(k('a', 'b'), k('a', 'b'))
        self.assertEqual(k('a', b'b'), k('a', 'b'))
        self.assertNotEqual(k('a', 'b'), k('b', 'a'))
        self.assertNotEqual(k('ab', ''), k('a', 'b'))
        self.assertIsNone(k('a', None))

    def test_prune(self):
        obj = os.path.join(self.t, 'x.obj')
        write(obj, b'o' * 1000)
        keys = [objcache.Key().add('n', str(i)).hex() for i in range(10)]
        for i, k in enumerate(keys):
            objcache.put(k, obj, b'')
            os.utime(objcache._paths(k)[3], (1000 + i, 1000 + i))
        objcache.get(keys[0], os.path.join(self.t, 'o.obj'))         # used: it is now the newest
        self.assertEqual(objcache.prune(100), 0)
        self.assertGreater(objcache.prune(0.006), 0)
        left = [k for k in keys if objcache.get(k, os.path.join(self.t, 'o.obj')) is not None]
        self.assertIn(keys[0], left)
        self.assertNotIn(keys[1], left)
        self.assertLess(len(left), 6)

    def test_compiler_id(self):
        asked = []

        def docker(*a):
            asked.append(a[0])
            return answer[0] if a[0] == 'container' else ''
        answer = ['sha256:one']
        self.e.set(objcache, '_docker', docker)
        self.e.set(objcache, 'BUILDROOT', os.path.join(self.t, 'buildroot'))
        hb = os.path.join(objcache.BUILDROOT, 'try', 'q', 'heartbeat')
        write(hb, '100')
        self.assertEqual(objcache.compiler_id(), 'sha256:one')
        answer[0] = 'sha256:two'
        self.assertEqual(objcache.compiler_id(), 'sha256:one')       # kept for ten minutes
        self.assertEqual(len(asked), 1)
        write(hb, '200')                                             # another job server: another container, perhaps
        self.assertEqual(objcache.compiler_id(), 'sha256:two')
        answer[0] = 'sha256:three'
        self.e.set(objcache, 'IMAGE_TTL', 0)
        self.assertEqual(objcache.compiler_id(), 'sha256:three')     # too old
        self.e.set(objcache, 'IMAGE_TTL', 600)
        answer[0] = 'sha256:four'
        self.e.setenv('SC4_OBJCACHE', 'strict')
        self.assertEqual(objcache.compiler_id(), 'sha256:four')      # strict: asked every time
        answer[0] = ''
        self.assertIsNone(objcache.compiler_id())                    # docker does not answer: nothing is cached

    def test_off_by_default(self):
        self.e.setenv('SC4_OBJCACHE', None)
        self.assertFalse(objcache.enabled())
        self.assertFalse(decfast.wanted() and not os.environ.get('SC4_FASTDEC'))
        for v, want in (('0', ''), ('off', ''), ('1', 'on'), ('strict', 'strict'), ('yes', 'on')):
            self.e.setenv('SC4_OBJCACHE', v)
            self.assertEqual(objcache.mode(), want)


# ---------------------------------------------------------------------------------------------- decfast
class Tree(Tmp):
    """a checkout with a buildroot, headers and the real templates, and a compiler that hashes what it would read"""

    def setUp(self):
        super().setUp()
        d = self.d = os.path.join(self.t, 'repo')
        r = os.path.join(d, 'buildroot')
        for obj, name, value in ((decfast, 'D', d), (decfast, 'R', r), (decfast, 'TRY', os.path.join(r, 'try')),
                                 (decfast, 'EP1', os.path.join(r, 'SC4000Projects', 'Ep1')), (objcache, 'BUILDROOT', r),
                                 (objcache, 'ROOT', d), (objcache, '_memo', None), (objcache, '_memo_dirty', False)):
            self.e.set(obj, name, value)
        self.e.setenv('SC4_OBJCACHE_DIR', os.path.join(self.t, 'store'))
        self.e.setenv('SC4_OBJCACHE', '1')
        self.e.setenv('SC4_FASTDEC', None)
        os.makedirs(os.path.join(d, 'tools', 'structwork'))
        for f in list(objcache.TOOLS) + [f for f in os.listdir(os.path.join(ROOT, 'tools')) if f.startswith('dec_template')]:
            shutil.copy(os.path.join(ROOT, 'tools', f), os.path.join(d, 'tools', f))
        write(os.path.join(d, 'reconstruction', 'include', 'gzcom.h'), 'struct G { int a; };\n')
        write(os.path.join(d, 'reconstruction', 'include', 'models', 'm.h'), '// model\n')
        for f in ('flags.rsp', 'flags_o1.rsp', 'flags_od.rsp'):
            write(os.path.join(decfast.EP1, f), open(os.path.join(ROOT, 'reconstruction', f), 'rb').read())
        write(os.path.join(decfast.EP1, 'include', 'gzcom.h'), 'struct G { int a; };\n')
        write(os.path.join(r, 'ThirdParty', 'STLport-4.6.0', 'stlport', 'vector'), '// vector\n')
        write(os.path.join(r, 'ThirdParty', 'VC6', 'BIN', 'CL.EXE'), 'cl 12')
        self.image = ['sha256:image1']
        self.e.set(objcache, 'compiler_id', lambda: self.image[0])
        self.compiles, self.fail = [], False
        self.e.set(decfast, 'compile_job', self.compile)
        self.e.set(decfast, 'subprocess', types.SimpleNamespace(run=self.check, PIPE=subprocess.PIPE, STDOUT=subprocess.STDOUT))
        self.src = os.path.join(self.t, '00401000.cpp')
        write(self.src, '// flags: o1\n#include "gzcom.h"\nint F(G *g) { return g->a; }\n')

    def compile(self, jobw, timeout):
        """what cl would do, as far as the cache can tell: an object that is a function of everything on the mount the
        batch file can reach, and a line of output"""
        job = os.path.join(decfast.TRY, jobw.rsplit('\\', 1)[1])
        bat = open(job, 'rb').read()
        self.compiles.append(bat)
        if self.fail:
            return '00401000.cpp(3) : error C2065: undeclared identifier\r\n'
        h = hashlib.sha256(bat + self.image[0].encode())
        for top in (decfast.TRY, decfast.EP1, os.path.join(decfast.R, 'ThirdParty')):
            for d, dirs, files in os.walk(top):
                dirs.sort()
                for f in sorted(files):
                    if not f.endswith(('.obj', '.bat', '.tmp')):
                        h.update(f.encode() + open(os.path.join(d, f), 'rb').read())
        stem = bat.split(b'\\try\\')[-1].split(b'.')[0].decode()
        with open(os.path.join(decfast.TRY, stem + '.obj'), 'wb') as f:
            f.write(b'OBJ' + h.digest())
        return 'warning C4700 in %s: %s\r\n' % (stem, h.hexdigest()[:8])

    def check(self, cmd, **kw):
        obj = cmd[2]
        text = 'MATCH 00401000 12 ?F@@YAHPAUG@@@Z %s\nplatform independent\n' % hashlib.sha256(open(obj, 'rb').read()).hexdigest()[:8]
        return types.SimpleNamespace(stdout=text.encode(), returncode=0)

    def run_(self):
        text, rc = decfast.run(self.src)
        obj = open(os.path.join(self.d, 'work', '00401000.obj'), 'rb').read() if rc == 0 else None
        return text, obj


class DecFast(Tree):
    def test_a_second_compile_of_the_same_is_a_hit_with_the_same_bytes(self):
        a = self.run_()
        self.assertEqual(len(self.compiles), 1)
        self.assertIn('MATCH 00401000', a[0])
        self.assertIn('warning C4700', a[0])
        self.assertNotIn('platform independent', a[0])
        os.remove(os.path.join(decfast.TRY, '00401000.obj'))
        b = self.run_()
        self.assertEqual(len(self.compiles), 1)                      # not compiled again
        self.assertEqual(a, b)                                       # the same object bytes, the same output text
        s = objcache.stats()
        self.assertEqual((s['hit'], s['miss'], s['store']), (1, 1, 1))

    def changed(self, change, hits_after=True):
        """after `change`, the compile runs again, gives what a compile without any cache gives, and is then a hit"""
        self.run_()
        n = len(self.compiles)
        change()
        got = self.run_()
        self.assertEqual(len(self.compiles), n + 1, 'a stale object was used')
        self.e.setenv('SC4_OBJCACHE', None)
        self.e.setenv('SC4_FASTDEC', '1')
        self.assertEqual(self.run_(), got)                           # the cache changes nothing in the result
        self.assertEqual(len(self.compiles), n + 2)
        self.e.setenv('SC4_OBJCACHE', '1')
        self.run_()
        self.assertEqual(len(self.compiles), n + 2 if hits_after else n + 3)

    def test_source(self):
        self.changed(lambda: write(self.src, open(self.src).read().replace('g->a', 'g->a + 1')))

    def test_source_same_size_and_time(self):
        def change():
            st = os.stat(self.src)
            write(self.src, open(self.src).read().replace('g->a', 'g->b'))
            os.utime(self.src, ns=(st.st_atime_ns, st.st_mtime_ns))
        self.changed(change)

    def test_flags_line(self):
        self.changed(lambda: write(self.src, open(self.src).read().replace('flags: o1', 'flags: o1 eh')))

    def test_flags_line_other_response_file(self):
        self.changed(lambda: write(self.src, open(self.src).read().replace('flags: o1', 'flags: od')))

    def test_project_header(self):
        self.changed(lambda: write(os.path.join(self.d, 'reconstruction', 'include', 'gzcom.h'), 'struct G { int b, a; };\n'))

    def test_new_project_header(self):
        self.changed(lambda: write(os.path.join(self.d, 'reconstruction', 'include', 'new.h'), '// new\n'))

    def test_model_header(self):
        self.changed(lambda: write(os.path.join(self.d, 'reconstruction', 'include', 'models', 'm.h'), '// other\n'))

    def test_header_of_the_build_tree(self):
        self.changed(lambda: write(os.path.join(decfast.EP1, 'include', 'gzcom.h'), 'struct G { int a, b; };\n'))

    def test_stlport_header(self):
        self.changed(lambda: write(os.path.join(decfast.R, 'ThirdParty', 'STLport-4.6.0', 'stlport', 'vector'), '// Vector\n'))

    def test_response_file(self):
        self.changed(lambda: write(os.path.join(decfast.EP1, 'flags_o1.rsp'), '/Og /Os /Oy /Ob1 /Iinclude\n'))

    def test_response_file_not_used_here(self):
        self.run_()
        write(os.path.join(decfast.EP1, 'flags_od.rsp'), '/Od\n')
        self.run_()
        self.assertEqual(len(self.compiles), 1)

    def test_template(self):
        p = os.path.join(self.d, 'tools', 'dec_template.bat')
        self.changed(lambda: write(p, open(p, 'rb').read().replace(b'/Gy', b'/Gy /W4')))

    def test_driver_script(self):
        p = os.path.join(self.d, 'tools', 'cjob.py')
        self.changed(lambda: write(p, open(p, 'rb').read() + b'# changed\n'))

    def test_compiler(self):
        self.changed(lambda: self.image.__setitem__(0, 'sha256:image2'))

    def test_header_beside_the_source(self):
        write(self.src, '// flags: o1\n#include "gzcom.h"\n#include "mine.h"\nint F(G *g) { return g->a; }\n')
        self.changed(lambda: write(os.path.join(decfast.TRY, 'mine.h'), '#define X 1\n'))

    def test_header_beside_the_source_shadows_a_project_header(self):
        self.changed(lambda: write(os.path.join(decfast.TRY, 'gzcom.h'), 'struct G { int a; char c; };\n'))

    def test_another_compilers_tree(self):
        write(self.src, '// flags: vc6 /O2\nint F() { return 1; }\n')
        self.changed(lambda: write(os.path.join(decfast.R, 'ThirdParty', 'VC6', 'BIN', 'CL.EXE'), 'cl 12 sp6'))

    def test_another_file_name(self):
        self.run_()
        other = os.path.join(self.t, '00401000_b.cpp')
        shutil.copy2(self.src, other)
        decfast.run(other)
        self.assertEqual(len(self.compiles), 2)                      # __FILE__ and the messages carry the name

    def test_include_named_by_a_macro_is_never_cached(self):
        write(self.src, '// flags: o1\n#define H "gzcom.h"\n#include H\nint F(G *g) { return g->a; }\n')
        self.run_(), self.run_()
        self.assertEqual(len(self.compiles), 2)
        self.assertEqual(objcache.stats().get('uncacheable'), 2)

    def test_a_failed_compile_is_not_stored(self):
        self.fail = True
        for _ in range(2):
            text, rc = decfast.run(self.src)
            self.assertEqual(rc, 1)
            self.assertIn('error C2065', text)
            self.assertIn('cannot stat', text)
        self.assertEqual(len(self.compiles), 2)
        self.assertEqual(objcache.stats()['objects'], 0)

    def test_no_compiler_identity_no_cache(self):
        self.image[0] = None
        self.e.set(self, 'compile', None)
        self.e.set(decfast, 'compile_job', lambda j, t: self.compiles.append(j) or Tree.compile.__get__(self)(j, t) if False else self._plain(j))
        self.run_(), self.run_()
        self.assertEqual(len(self.compiles), 2)
        self.assertEqual(objcache.stats()['objects'], 0)

    def _plain(self, jobw):
        self.compiles.append(jobw)
        with open(os.path.join(decfast.TRY, '00401000.obj'), 'wb') as f:
            f.write(b'OBJ')
        return ''

    def test_headers_changed_during_the_compile_are_not_stored(self):
        real = self.compile

        def compile(jobw, timeout):
            out = real(jobw, timeout)
            write(os.path.join(decfast.TRY, 'include', 'gzcom.h'), 'struct G { int z; };\n')    # another run's copy
            return out
        self.e.set(decfast, 'compile_job', compile)
        self.run_()
        self.assertEqual(objcache.stats()['objects'], 0)

    def test_without_the_cache_every_run_compiles(self):
        self.e.setenv('SC4_OBJCACHE', None)
        self.e.setenv('SC4_FASTDEC', '1')
        a, b = self.run_(), self.run_()
        self.assertEqual(len(self.compiles), 2)
        self.assertEqual(a, b)
        self.assertFalse(os.path.exists(os.path.join(self.t, 'store')))

    def test_headers_are_copied_only_when_they_differ(self):
        write(os.path.join(self.d, 'work', '.dec_inc_stamp'), 'x')
        self.assertEqual(decfast.sync_headers(), 2)
        self.assertFalse(os.path.exists(os.path.join(self.d, 'work', '.dec_inc_stamp')))     # dec.sh must copy again itself
        write(os.path.join(self.d, 'work', '.dec_inc_stamp'), 'x')
        t = os.path.getmtime(os.path.join(decfast.TRY, 'include', 'gzcom.h'))
        self.assertEqual(decfast.sync_headers(), 0)
        self.assertEqual(os.path.getmtime(os.path.join(decfast.TRY, 'include', 'gzcom.h')), t)
        self.assertTrue(os.path.exists(os.path.join(self.d, 'work', '.dec_inc_stamp')))
        write(os.path.join(self.d, 'reconstruction', 'include', 'gzcom.h'), 'struct G { int q; };\n')
        self.assertEqual(decfast.sync_headers(), 1)
        self.assertEqual(open(os.path.join(decfast.TRY, 'include', 'gzcom.h')).read(), 'struct G { int q; };\n')

    def test_refused_and_missing(self):
        bad = os.path.join(self.t, 'a b.cpp')
        write(bad, 'int x;\n')
        text, rc = decfast.run(bad)
        self.assertEqual(rc, 1)
        self.assertIn('error: refused', text)
        text, rc = decfast.run(os.path.join(self.t, 'nothing.cpp'))
        self.assertEqual(rc, 1)
        self.assertIn('No such file', text)
        self.assertEqual(self.compiles, [])


FIRST_LINES = ['// flags: o1', '// flags: o1 eh', '// flags: eh', '// flags: od', '// flags: o1 od eh', '// flags: game', 'int x;',
               '// flags:  o1', '// flags: o1x', '// flags: eh od', '// flags: o1\teh', '// flags: icl', '// flags: icl /O1 /G6',
               '// flags: vc6', '// flags: vc6 /O2 /MT', '// flags: vc6pp', '// flags: vc6pp /O1 /Zl', '// flags: vc70',
               '// flags: vc70 /O2 /G6 /MT', '// flags: o1 // eh in a comment', '// flags: ehx od2', '//flags: o1', '', '// flags: od\r',
               '// flags: o1 eh\r']


@unittest.skipIf(os.name == 'nt', 'runs tools/dec.sh with stand-ins for cbox.sh and the project Python')
class SameAsDecSh(Tmp):
    """for every kind of flags line, tools/dec.sh and tools/decfast.py write the same batch file and print the same"""

    def setUp(self):
        super().setUp()
        d = self.d = os.path.join(self.t, 'repo')
        os.makedirs(os.path.join(d, 'tools'))
        for f in os.listdir(os.path.join(ROOT, 'tools')):
            if f.startswith('dec') or f in ('flagcheck.py', 'objcache.py', 'cjob.py', 'timing.py', 'shell.py'):
                shutil.copy(os.path.join(ROOT, 'tools', f), os.path.join(d, 'tools', f))
        write(os.path.join(d, 'tools', 'cbox.sh'), '#!/bin/sh\n# stands in for the container: keeps the batch file, makes an object\n'
              'D=$(cd "$(dirname "$0")/.." && pwd)\nj=${4##*\\\\}\ncp "$D/buildroot/try/$j" "$D/seen.bat"\n'
              'stem=$(cat "$D/stem")\n[ -e "$D/fail" ] || echo obj > "$D/buildroot/try/$stem.obj"\necho "compiled $stem"\n')
        write(os.path.join(d, 'tools', 'check.py'), 'import sys\nprint("MATCH 00401000 12 F", *sys.argv[2:])\nprint("platform independent")\n')
        write(os.path.join(d, 'venv', 'Scripts', 'python.exe'), '#!/bin/sh\nexec "%s" "$@"\n' % sys.executable)
        for p in ('tools/cbox.sh', 'venv/Scripts/python.exe', 'tools/dec.sh'):
            os.chmod(os.path.join(d, p), 0o755)
        write(os.path.join(d, 'reconstruction', 'include', 'a.h'), '// a\n')
        write(os.path.join(d, 'reconstruction', 'include', 'models', 'm.h'), '// m\n')
        for sub in ('VC6/BIN/CL.EXE', 'VC6PP/BIN/C2.DLL', 'VC70/Vc7/bin/cl.exe'):
            write(os.path.join(d, 'buildroot', 'ThirdParty', sub), '')
        os.makedirs(os.path.join(d, 'work'))
        os.makedirs(os.path.join(d, 'buildroot', 'try'))
        self.env = {k: v for k, v in os.environ.items() if k not in ('SC4_FASTDEC', 'SC4_OBJCACHE', 'SC4_TIMING')}

    def sh(self, src, *more, **env):
        r = subprocess.run([SH, os.path.join(self.d, 'tools', 'dec.sh'), src] + list(more), cwd=self.d, capture_output=True,
                           env=dict(self.env, **env))
        bat = open(os.path.join(self.d, 'seen.bat'), 'rb').read() if os.path.exists(os.path.join(self.d, 'seen.bat')) else None
        if bat is not None:
            os.remove(os.path.join(self.d, 'seen.bat'))
        return (r.stdout + r.stderr).decode(), r.returncode, bat

    def fast(self, src, *more):
        """decfast in this process, on the same tree, with the same stand-in for the container"""
        e = Env(self)
        try:
            for obj, name, value in ((decfast, 'D', self.d), (decfast, 'R', os.path.join(self.d, 'buildroot')),
                                     (decfast, 'TRY', os.path.join(self.d, 'buildroot', 'try')),
                                     (decfast, 'EP1', os.path.join(self.d, 'buildroot', 'SC4000Projects', 'Ep1'))):
                e.set(obj, name, value)
            seen = []

            def compile_job(jobw, timeout):
                r = subprocess.run([SH, os.path.join(self.d, 'tools', 'cbox.sh'), 'run', 'cmd', '/c', jobw], capture_output=True)
                seen.append(open(os.path.join(self.d, 'seen.bat'), 'rb').read())
                os.remove(os.path.join(self.d, 'seen.bat'))
                return r.stdout.decode()
            e.set(decfast, 'compile_job', compile_job)
            e.setenv('SC4_OBJCACHE', None)
            cwd = os.getcwd()
            os.chdir(self.d)
            try:
                text, rc = decfast.run(src, more)
            finally:
                os.chdir(cwd)
            return text, rc, seen[0] if seen else None
        finally:
            e.undo()

    def test_every_flags_line(self):
        for k, first in enumerate(FIRST_LINES):
            stem = 'f%d_00401000' % k
            src = os.path.join(self.d, stem + '.cpp')
            write(src, first + '\nint F() { return 1; }\n')
            write(os.path.join(self.d, 'stem'), stem)
            a, b = self.sh(src, '--src', 'src/x.cpp'), self.fast(src, '--src', 'src/x.cpp')
            self.assertEqual(a[2], b[2], first)                     # the batch file, byte for byte
            self.assertEqual((a[0], a[1]), (b[0], b[1]), first)     # what is printed, and the exit code
            self.assertEqual('error: refused' in a[0], a[2] is None, first)
            if a[2] is not None:
                self.assertIn(b'\\try\\' + stem.encode() + b'.cpp', a[2])
                self.assertNotIn(b'@STEM@', a[2])
                self.assertIn('MATCH 00401000 12 F', a[0])

    def test_missing_compilers(self):
        shutil.rmtree(os.path.join(self.d, 'buildroot', 'ThirdParty'))
        for first in ('// flags: vc6pp', '// flags: vc70 /O2'):
            src = os.path.join(self.d, 'm_00401000.cpp')
            write(src, first + '\nint F() { return 1; }\n')
            write(os.path.join(self.d, 'stem'), 'm_00401000')
            a, b = self.sh(src), self.fast(src)
            self.assertEqual(a, b, first)
            self.assertIn('is missing: run ./sc4 setup', a[0])

    def test_failed_compile(self):
        src = os.path.join(self.d, 'e_00401000.cpp')
        write(src, '// flags: o1\nint F() { return 1; }\n')
        write(os.path.join(self.d, 'stem'), 'e_00401000')
        write(os.path.join(self.d, 'fail'), '')
        a, b = self.sh(src), self.fast(src)
        self.assertEqual((a[1], a[2]), (b[1], b[2]))
        self.assertEqual(a[1], 1)
        for text in (a[0], b[0]):
            self.assertIn('compiled e_00401000', text)
            self.assertRegex(text, r'cannot stat .*e_00401000\.obj')

    def test_dec_sh_hands_over(self):
        src = os.path.join(self.d, 'h_00401000.cpp')
        write(src, '// flags: o1\nint F() { return 1; }\n')
        write(os.path.join(self.d, 'stem'), 'h_00401000')
        plain = self.sh(src)
        write(os.path.join(self.d, 'tools', 'decfast.py'), 'import sys\nprint("decfast", *sys.argv[1:])\n')
        for env in ({'SC4_FASTDEC': '1'}, {'SC4_OBJCACHE': '1'}, {'SC4_OBJCACHE': 'strict', 'SC4_FASTDEC': '0'}):
            self.assertEqual(self.sh(src, '--x', **env)[0], 'decfast %s --x\n' % src, env)
        for env in ({}, {'SC4_FASTDEC': '0'}, {'SC4_OBJCACHE': '0'}, {'SC4_OBJCACHE': 'off', 'SC4_FASTDEC': ''}):
            self.assertEqual(self.sh(src, **env), plain, env)       # off: exactly as before

    def test_timing_marks(self):
        src = os.path.join(self.d, 't_00401000.cpp')
        write(src, '// flags: o1\nint F() { return 1; }\n')
        write(os.path.join(self.d, 'stem'), 't_00401000')
        plain = self.sh(src)
        self.assertFalse(os.path.exists(os.path.join(self.d, '.local', 'timing.log')))
        self.assertEqual(self.sh(src, SC4_TIMING='1'), plain)
        marks = [l.split(' ', 2)[2].strip() for l in open(os.path.join(self.d, '.local', 'timing.log'))]
        self.assertEqual(marks, ['dec.sh start', 'dec.sh prepared', 'dec.sh compiled', 'dec.sh checked'])


# ---------------------------------------------------------------------------------------------- struct check
class Sides(Tmp):
    """tools/structwork/trees.py compile_side with a compiler that writes down what it was asked to compile"""
    P = ['reconstruction/src/game/cFoo/Foo.cpp', 'reconstruction/src/game/cFoo/Bar.cpp', 'reconstruction/src/o1/cBaz/Baz.cpp',
         'reconstruction/src/vc6/snd/Snd.cpp']

    def setUp(self):
        super().setUp()
        from structwork import trees
        self.trees = trees
        self.e.setenv('SC4_OBJCACHE_DIR', os.path.join(self.t, 'store'))
        self.e.setenv('SC4_OBJCACHE', '1')
        self.e.set(objcache, '_memo', None)
        self.e.set(objcache, 'BUILDROOT', os.path.join(self.t, 'buildroot'))
        self.e.set(trees.layout, 'BUILDROOT', os.path.join(self.t, 'buildroot'))
        self.image = ['sha256:image1']
        self.e.set(objcache, 'compiler_id', lambda: self.image[0])
        self.compiled = []
        self.e.set(trees, 'subprocess', types.SimpleNamespace(run=self.cl))
        write(os.path.join(objcache.BUILDROOT, 'ThirdParty', 'STLport-4.6.0', 'stlport', 'vector'), '// vector\n')
        self.n = 0

    def side(self, texts=None, header='struct G { int a; };\n'):
        self.n += 1
        top = os.path.join(objcache.BUILDROOT, 'try', 'struct', str(self.n), 'a')
        for f in ('flags.rsp', 'flags_o1.rsp', 'flags_od.rsp'):
            write(os.path.join(top, f), open(os.path.join(ROOT, 'reconstruction', f), 'rb').read(), age=0)
        write(os.path.join(top, 'include', 'gzcom.h'), header, age=0)
        os.makedirs(os.path.join(top, 'srcraw'))
        for p in self.P:
            write(os.path.join(top, *p.split('/')[1:]), (texts or {}).get(p, '#include "gzcom.h"\nint %s;\n' % os.path.basename(p)[:3]), age=0)
        return top

    def cl(self, cmd, **kw):
        bat = cmd[-1].replace('C:\\SimCity4\\', '').replace('\\', '/')
        top = os.path.dirname(os.path.join(objcache.BUILDROOT, bat))
        k = os.path.basename(bat)[1:-4]
        log = []
        lst = os.path.join(top, 'l%s.rsp' % k)
        names = open(lst).read().split('\n') if os.path.exists(lst) else \
            [l.split()[4] for l in open(os.path.join(top, 'j%s.bat' % k)) if l.startswith('call build.bat')]
        for q in names:
            self.compiled.append(q.replace('\\', '/'))
            src = open(os.path.join(top, *q.split('\\')), 'rb').read()
            log.append(q.rsplit('\\', 1)[-1])
            if b'#error' in src:
                log.append('%s(1) : fatal error C1189: #error' % q)
                break                                                # cl drops the rest of the list
            h = hashlib.sha256(src + open(os.path.join(top, 'include', 'gzcom.h'), 'rb').read() + str(self.image[0]).encode() +
                               (open(os.path.join(top, 'j%s.bat' % k), 'rb').read().split(b'cl /nologo')[-1].split(b'@l')[0] if os.path.exists(lst) else b''))
            with open(os.path.join(top, 'srcraw', os.path.splitext(q.rsplit('\\', 1)[-1])[0] + '.obj'), 'wb') as f:
                f.write(b'OBJ' + h.digest())
        with open(os.path.join(top, 'o%s.txt' % k), 'a') as f:
            f.write('\n'.join(log) + '\n')
        return types.SimpleNamespace(returncode=0, stdout=b'', stderr=b'')

    def objs(self, top):
        return {f: open(os.path.join(top, 'srcraw', f), 'rb').read() for f in sorted(os.listdir(os.path.join(top, 'srcraw')))}

    def test_the_unchanged_side_is_not_compiled_again(self):
        a = self.side()
        self.assertEqual(self.trees.compile_side(a, self.P, 2), {})
        self.assertEqual(len(self.compiled), 4)
        b = self.side()                                              # another run: another folder, the same content
        self.compiled.clear()
        self.assertEqual(self.trees.compile_side(b, self.P, 2), {})
        self.assertEqual(self.compiled, ['src/vc6/snd/Snd.cpp'])     # build.bat's compilers are never cached
        self.assertEqual(self.objs(a), self.objs(b))                 # byte for byte what the compile gave
        self.e.setenv('SC4_OBJCACHE', None)
        c = self.side()
        self.compiled.clear()
        self.trees.compile_side(c, self.P, 2)
        self.assertEqual(len(self.compiled), 4)                      # off: everything is compiled
        self.assertEqual(self.objs(a), self.objs(c))

    def again(self, **kw):
        self.trees.compile_side(self.side(), self.P, 1)
        self.compiled.clear()
        top = self.side(**kw)
        self.trees.compile_side(top, self.P, 1)
        got = self.objs(top)
        self.e.setenv('SC4_OBJCACHE', None)
        plain = self.side(**kw)
        done = list(self.compiled)
        self.trees.compile_side(plain, self.P, 1)
        self.assertEqual(got, self.objs(plain))                      # the same objects as without the cache
        return sorted(done)

    def test_changed_source(self):
        self.assertEqual(self.again(texts={self.P[0]: '#include "gzcom.h"\nint Foo2;\n'}),
                         ['src/game/cFoo/Foo.cpp', 'src/vc6/snd/Snd.cpp'])

    def test_changed_header(self):
        self.assertEqual(len(self.again(header='struct G { int a, b; };\n')), 4)

    def test_changed_compiler(self):
        self.image[0] = None
        self.trees.compile_side(self.side(), self.P, 1)
        self.assertFalse(os.path.exists(os.path.join(self.t, 'store', 'stats.log')))     # docker does not say: no cache
        self.image[0] = 'sha256:image1'
        self.trees.compile_side(self.side(), self.P, 1)
        self.image[0] = 'sha256:image2'
        self.compiled.clear()
        self.trees.compile_side(self.side(), self.P, 1)
        self.assertEqual(len(self.compiled), 4)

    def test_changed_flags(self):
        self.trees.compile_side(self.side(), self.P, 1)
        top = self.side()
        write(os.path.join(top, 'flags.rsp'), '/Og /Ob1 /Iinclude\n', age=0)
        self.compiled.clear()
        self.trees.compile_side(top, self.P, 1)
        self.assertEqual(sorted(self.compiled), ['src/game/cFoo/Bar.cpp', 'src/game/cFoo/Foo.cpp', 'src/vc6/snd/Snd.cpp'])

    def test_changed_stlport(self):
        self.trees.compile_side(self.side(), self.P, 1)
        write(os.path.join(objcache.BUILDROOT, 'ThirdParty', 'STLport-4.6.0', 'stlport', 'vector'), '// other\n')
        self.compiled.clear()
        self.trees.compile_side(self.side(), self.P, 1)
        self.assertEqual(len(self.compiled), 4)

    def test_same_text_under_another_path_or_flag_set(self):
        k = self.trees.side_keys(self.side(texts={p: 'int same;\n' for p in self.P}), self.P)
        self.assertEqual(sorted(k), sorted(self.P[:3]))
        self.assertEqual(len(set(k.values())), 3)

    def test_a_fatal_error_stores_only_what_was_compiled(self):
        texts = {self.P[0]: '#error no\n'}
        top = self.side(texts=texts)
        bad = self.trees.compile_side(top, self.P, 1)
        self.assertEqual(sorted(bad), ['reconstruction/src/game/cFoo/Bar.cpp', 'reconstruction/src/game/cFoo/Foo.cpp'])
        self.compiled.clear()
        top = self.side(texts=texts)
        bad2 = self.trees.compile_side(top, self.P, 1)
        self.assertEqual(sorted(bad2), sorted(bad))                  # the same answer, compiled again each time
        self.assertEqual(sorted(self.compiled), ['src/game/cFoo/Foo.cpp', 'src/vc6/snd/Snd.cpp'])


# ---------------------------------------------------------------------------------------------- var.py, timing
class Var(Tmp):
    def setUp(self):
        super().setUp()
        cwd = os.getcwd()
        self.addCleanup(os.chdir, cwd)
        before = set(sys.modules)
        try:
            import capstone  # noqa: F401
        except ImportError:                                          # only var.py's import of it is needed here
            from unittest import mock
            sys.modules['capstone'] = mock.MagicMock()
            self.addCleanup(lambda: [sys.modules.pop(m) for m in set(sys.modules) - before])
        import var
        self.var = var

    def test_status_text_and_back(self):
        recs = [{'status': 'MATCH', 'va': '00401000', 'size': 12, 'name': '?F@@YAHXZ', 'diffs': 0},
                {'status': 'DIFF', 'va': '00402000', 'size': 1234, 'name': 'public: int __thiscall C::f(void)', 'diffs': 17}]
        errs = ['x.cpp(3) : error C2065: undeclared', 'x.cpp(9) : fatal error C1004: eof']
        text = self.var.status_text(recs, errs, '== 1 matched, 1 different\n')
        got = self.var.parse_status(text)
        self.assertEqual((got[0], got[1]), (recs, errs))
        self.assertEqual(self.var.parse_status('x.cpp(3) : error C2065: undeclared\n')[:2], ([], errs[:1]))

    def test_batch_run(self):
        seen = []

        def run(todo, jobs):
            seen.append(jobs)
            print('  scan: 1 files')                                 # must not reach the output of `var.py run`
            for k, (p, o) in enumerate(todo):
                if k != 1:                                           # the second one: nothing written, falls back
                    with open(o, 'w') as f:
                        f.write('DIFF      00401000    12  diffs %-4d F\n' % k)
        had = sys.modules.get('scanb')
        sys.modules['scanb'] = types.SimpleNamespace(run=run)
        self.addCleanup(lambda: sys.modules.__setitem__('scanb', had) if had else sys.modules.pop('scanb', None))
        got = self.var.batch_run(['dec/a.cpp', 'dec/b.cpp', 'dec/c.cpp'], 3)
        self.assertEqual(sorted(got), ['dec/a.cpp', 'dec/c.cpp'])
        self.assertEqual(got['dec/c.cpp'][0][0]['diffs'], 2)
        self.assertEqual(seen, [3])
        self.e.setenv('SC4_VAR_BATCH', None)
        self.assertFalse(self.var.batch_wanted())
        self.e.setenv('SC4_VAR_BATCH', '1')
        self.assertTrue(self.var.batch_wanted())


class Timing(unittest.TestCase):
    def test_report(self):
        out = timing.report(['5.000 1 old\n', '10.000 1 sc4 start check\n', '10.250 2 var.py status start\n', 'junk\n',
                             '12.750 3 dec.sh compiled\n'])
        self.assertEqual(len(out), 3)
        self.assertIn('+  0.250', out[1])
        self.assertIn('2.750 s  +  2.500', out[2])


# ---------------------------------------------------------------------------------------------- the second compile of a check
SRC2 = ('// flags: o1\n#include "gzcom.h"\n#pragma code_seg(".text$00401000")\nint F(G *g) { return g->a; }\n'
        '#pragma code_seg(".text$00402000")\nint H(G *g)\n{\n    return g->a + 1;\n}\n#pragma code_seg()\n')


class PrecheckName(Tree):
    """./sc4 check compiles a match-only copy of the file as well (tools/keep.py). Its name is part of the cache key,
    so with the object cache on it must be the same from run to run."""

    def setUp(self):
        super().setUp()
        import sc4
        self.sc4 = sc4
        self.local = os.path.join(self.t, 'local')
        os.makedirs(self.local)
        self.e.set(sc4, 'LOCAL', self.local)
        self.two = os.path.join(self.t, 'two.cpp')
        write(self.two, SRC2)
        self.pid = os.path.join(self.local, 'precheck_%d.cpp' % os.getpid())

    def test_without_the_cache_the_name_is_the_old_one_and_nothing_is_written(self):
        for off in (None, '0', ''):
            self.e.setenv('SC4_OBJCACHE', off)
            self.assertEqual(self.sc4.precheck_file(self.two, ['00401000']), self.pid)
            self.assertEqual(os.listdir(self.local), [])

    def test_with_the_cache_the_name_comes_from_the_text(self):
        import keep
        a = self.sc4.precheck_file(self.two, ['00401000'])
        text = keep.match_only(SRC2, {'00401000'})
        self.assertNotIn('int H', text)
        self.assertEqual(os.path.basename(a), 'precheck_%s.cpp' % hashlib.sha256(text.encode('utf-8')).hexdigest()[:16])
        self.assertTrue(os.path.exists(a))                                     # held until the check removes it
        os.remove(a)
        self.assertEqual(self.sc4.precheck_file(self.two, ['00401000']), a)    # the next run: the same name
        os.remove(a)
        b = self.sc4.precheck_file(self.two, ['00401000', '00402000'])         # another text, another name
        self.assertNotEqual(a, b)
        os.remove(b)
        write(self.two, SRC2.replace('g->a;', 'g->a ;'))
        c = self.sc4.precheck_file(self.two, ['00401000'])
        self.assertNotIn(c, (a, b, self.pid))

    def test_two_checks_of_the_same_text_at_once_do_not_share_a_name(self):
        a = self.sc4.precheck_file(self.two, ['00401000'])
        b = self.sc4.precheck_file(self.two, ['00401000'])                     # the first one is still running
        self.assertEqual(b, self.pid)
        self.assertTrue(os.path.exists(a))
        self.assertFalse(os.path.exists(b))
        os.remove(a)
        self.assertEqual(self.sc4.precheck_file(self.two, ['00401000']), a)

    def test_a_name_left_by_a_check_that_died_is_taken_over_after_an_hour(self):
        a = self.sc4.precheck_file(self.two, ['00401000'])
        old = time.time() - self.sc4.PRECHECK_STALE - 60
        os.utime(a, (old, old))
        self.assertEqual(self.sc4.precheck_file(self.two, ['00401000']), a)
        self.assertGreater(os.path.getmtime(a), old + 60)

    def test_an_unreadable_source_falls_back_to_the_old_name(self):
        self.assertEqual(self.sc4.precheck_file(os.path.join(self.t, 'none.cpp'), ['00401000']), self.pid)

    def test_the_second_compile_hits_under_the_stable_name_only(self):
        import keep
        for run in range(2):
            p = self.sc4.precheck_file(self.two, ['00401000'])
            write(p, keep.match_only(SRC2, {'00401000'}), age=0)
            decfast.run(p)
            os.remove(p)
        self.assertEqual(len(self.compiles), 1)                                # the second run took the stored object
        for name in ('precheck_1.cpp', 'precheck_2.cpp'):                      # as it was: a name per process never hits
            p = os.path.join(self.local, name)
            write(p, keep.match_only(SRC2, {'00401000'}), age=0)
            decfast.run(p)
        self.assertEqual(len(self.compiles), 3)


if __name__ == '__main__':
    unittest.main(warnings='ignore')
