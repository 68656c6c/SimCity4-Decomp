"""Tests of the patch gate and the ledger check (tools/structwork). `python tests/test_struct_work.py`
The object check is tested by tests/struct_objects.py, which needs the build container."""
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import types
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import struct_work  # noqa: E402
from structnotes import cxx  # noqa: E402
from structwork import gate, lost, objeq, original, trees  # noqa: E402

P = 'reconstruction/src/game/cFoo/Foo.cpp'
OLD = ('// flags: o1\n#include "gzcom.h"\n#pragma intrinsic(memcpy)\nstruct T { int a; };\n#pragma code_seg(".text$00401000")\n'
       'int F(T *t)\n{\n\treturn t->a;\n}\n#pragma code_seg()\n// @place 00402000 ?G@@YAXXZ\n')


class Content(unittest.TestCase):
    def refused(self, new, word, old=OLD, shard=None):
        got = gate.content(P, old.encode(), new.encode('latin-1'), shard or {})
        self.assertTrue(any(word in g for g in got), (word, got))

    def test_good(self):
        for new in (OLD.replace('return t->a;', 'return t->a + 1;'), OLD.replace('struct T { int a; };\n', ''),
                    OLD.replace('F(', 'Get('), OLD + '// volatile and __asm in a comment\n'):
            self.assertEqual(gate.content(P, OLD.encode(), new.encode(), {}), [])
        self.assertEqual(gate.content(P, OLD.encode(), OLD.replace('gzcom.h"', 'gzcom.h"\n#include "cRZRect.h"').encode(),
                                      {'includes': ['cRZRect.h']}), [])

    def test_refused(self):
        body = lambda s: OLD.replace('\treturn', '\t%s\n\treturn' % s)
        top = lambda s: OLD.replace('struct T', '%s\nstruct T' % s)
        self.refused(OLD.replace('flags: o1', 'flags: o1 eh'), 'flags')
        self.refused(OLD[OLD.index('\n') + 1:], 'flags')
        self.refused(body('__asm nop'), 'assembly')
        self.refused(body('__as\\\nm nop'), 'assembly')
        self.refused(body('_emit 0x90'), 'assembly')
        self.refused(body('volatile int x;'), 'volatile')
        self.refused(body('vola\\\ntile int x;'), 'volatile')
        self.refused(top('#define V(a) vola##a'), 'pasting')
        self.refused(top('#pragma comment(linker, "/x")'), 'pragma')
        self.refused(top('# \\\npragma optimize("", off)'), 'pragma')
        self.refused(top('??=pragma optimize("", off)'), 'trigraph')
        self.refused(top('#include "../../../x.h"'), 'include')
        self.refused(top('#include <windows.h>'), 'include')
        self.refused(top('#import "x.tlb"'), '#import')
        self.refused(top('#define _STLP_NO_EXCEPTIONS'), 'STLport')
        self.refused(top('#undef SC4_SUPPORTS_MMX'), 'reserved')
        self.refused(top('#define private public'), 'reserved')
        self.refused(top('#define H <x.h>\n#include H'), 'macro in #include')
        self.refused(body('__declspec(noinline) int g();'), '__declspec')
        self.refused(OLD.replace('00401000', '00401010'), 'code_seg')
        self.refused(OLD.replace('#pragma code_seg()\n', ''), 'code_seg')
        self.refused(OLD.replace('// @place', '//'), '@place')
        self.refused(OLD + '// @place 00403000 ?H@@YAXXZ\n', '@place')
        self.refused(OLD.replace('\n', '\r\n'), 'line endings')
        self.refused(OLD.replace('return', 'return\r', 1), 'line endings')
        self.refused(OLD.replace('\n', '\r\n').replace('return t->a;\r\n', 'return t->a;\n'), 'line endings', OLD.replace('\n', '\r\n'))
        self.refused(body('// \xe9'), 'ASCII')
        self.assertEqual(gate.content('docs/a.md', b'a\n', b'## b volatile __asm\n', {}), [])
        self.assertTrue(gate.content('docs/a.md', b'a\n', b'b\r\n', {}))
        self.refused(OLD, 'origin', '// origin: zlib 1.1.3\n' + OLD)


class Patch(unittest.TestCase):
    def setUp(self):
        self.root, self.was = tempfile.mkdtemp(prefix='struct_'), trees.ROOT
        trees.ROOT = self.root
        self.git('init', '-q')
        for k, v in (('user.name', 'x'), ('user.email', 'x@localhost'), ('core.autocrlf', 'false')):
            self.git('config', k, v)
        self.write(P, OLD)
        self.write('reconstruction/symbols.txt', 'x\n')
        self.base = self.commit()

    def tearDown(self):
        trees.ROOT = self.was
        shutil.rmtree(self.root, ignore_errors=True)

    def git(self, *a):
        return subprocess.run(['git', '-C', self.root] + list(a), capture_output=True, check=True).stdout.decode().strip()

    def write(self, p, t):
        os.makedirs(os.path.dirname(os.path.join(self.root, p)), exist_ok=True)
        with open(os.path.join(self.root, p), 'w', newline='') as f:
            f.write(t)

    def commit(self):
        self.git('add', '-A')
        self.git('commit', '-qm', 'x')
        return self.git('rev-parse', 'HEAD')

    def test_paths(self):
        shard = {'files': [P]}
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        self.assertEqual(gate.gate(self.base, None, shard), ([P], []))
        self.assertEqual(gate.gate(self.base, self.commit(), shard), ([P], []))
        self.assertEqual(gate.gate(self.base, None, {'files': []})[1], [(P, 'not in the shard')])
        self.write('reconstruction/symbols.txt', 'y\n')
        self.write('reconstruction/src/game/cFoo/New.cpp', 'int x;\n')
        for head in (None, self.commit()):
            self.assertEqual({w for _, w in gate.gate(self.base, head, shard)[1]},
                             {'not in the shard', 'new file, not allowed by the shard'})
        os.remove(os.path.join(self.root, P))
        self.assertIn((P, 'removed'), gate.gate(self.base, self.commit(), shard)[1])

    def test_new_header_may_change_later(self):
        h = 'reconstruction/include/cBar.h'
        shard = {'files': [], 'new': [h]}
        self.write(h, 'struct cBar { int a; };\n')
        self.assertEqual(gate.gate(self.base, None, shard), ([h], []))
        self.base = self.commit()
        self.write(h, 'struct cBar { int b; };\n')
        self.assertEqual(gate.gate(self.base, None, shard), ([h], []))

    def test_files_of_an_earlier_commit(self):
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        new, p = self.commit(), os.path.join(self.root, P)
        with self.assertRaisesRegex(trees.Fail, '--base'):
            trees.scope(new, [p])
        other = P.replace('Foo.cpp', 'Other.cpp')
        self.write(other, 'int x;\n')
        self.assertEqual(trees.scope(new, [p, os.path.join(self.root, other)])[1], [other])
        with self.assertRaisesRegex(trees.Fail, 'no such file'):
            trees.scope(new, [os.path.join(self.root, 'x.cpp')])

    def test_result_is_used_again_only_for_the_same_inputs(self):
        self.write('reconstruction/include/a.h', 'int a;\n')
        self.base = self.commit()
        self.write(P, OLD.replace('->a;', '->a + 1;'))
        runs, real = [], (trees.compare, trees.subprocess.run, trees.layout.BUILDROOT)
        image = [b'sha256:1']

        def run(cmd, **k):
            return subprocess.CompletedProcess(cmd, 0 if image[0] else 1, image[0], b'') if cmd[0] == 'docker' else real[1](cmd, **k)
        trees.compare = lambda *a: runs.append(1) or ([('M', P)], [{'path': P, 'verdict': 'EQUAL'}])
        trees.subprocess = types.SimpleNamespace(run=run)
        trees.layout.BUILDROOT = os.path.join(self.root, 'buildroot')
        try:
            def again():
                n = len(runs)
                self.assertEqual(trees.check(self.base, proof='use')[1], [{'path': P, 'verdict': 'EQUAL'}])
                return len(runs) == n
            trees.check(self.base, proof='keep')
            self.assertTrue(again())
            for p in ('reconstruction/include/a.h', 'reconstruction/symbols.txt', 'reconstruction/place/src/Foo.map', 'reconstruction/flags.rsp',
                      'buildroot/ThirdParty/VC/cl.exe', 'buildroot/ThirdParty/VC6PP/BIN/C2.DLL', 'tools/coff.py', P):
                self.write(p, 'changed\n')
                self.assertFalse(again(), p)
                trees.check(self.base, proof='keep')
                self.assertTrue(again(), p)
            image[0] = b'sha256:2'
            self.assertFalse(again())
            image[0] = b''                                     # cannot be told: never used again
            trees.check(self.base, proof='keep')
            self.assertFalse(again())
        finally:
            trees.compare, trees.layout.BUILDROOT, trees.subprocess = real[0], real[2], subprocess

    def test_rise_accepted_with_a_reason(self):
        self.write('reconstruction/decompiled.txt', '00401000 10 text  # ?f@@YAXPAH@Z  src/game/cFoo/Foo.cpp\n')
        f = '#pragma code_seg(".text$00401000")\nvoid f(int *a) { %s = &PTR_FUN_00abcb60; }\n'
        self.write(P, f % '*a')
        self.base = self.commit()
        self.write(P, f % 'vtable')
        rise = {'file': P, 'rule': 'obj-vtable-store', 'to': 1, 'reason': 'the store was there before'}
        for shard, refused, why in (({}, True, None), ({'accepted_rises': [rise]}, False, rise['reason']), ({'accepted_rises': [dict(rise, reason=' ')]}, True, None),
                                    ({'accepted_rises': [dict(rise, to=0)]}, True, None), ({'accepted_rises': [dict(rise, rule='cast')]}, True, None)):
            w, = [w for w in gate.ratchet(self.base, [P], shard)[0] if w[1] == 'obj-vtable-store']
            self.assertEqual(w[2:6], (0, 1, refused, why))
            self.assertEqual(w[6], [('vtable = &PTR_FUN_00abcb60', '*a = &PTR_FUN_00abcb60')])

    def test_mode(self):
        self.git('update-index', '--chmod=+x', P)
        self.git('commit', '-qm', 'x')
        self.assertIn('file mode', gate.gate(self.base, 'HEAD', {'files': [P]})[1][0][1])


class Lost(unittest.TestCase):
    def types(self, a, b, may=()):
        return lost.types(cxx.Source(a), cxx.Source(b), may)

    def test_members_slots_and_bases(self):
        for a, b, words in (
                ('struct T { int a; bool Check(int x); };', 'struct T { int a; };', ['Check']),
                ('struct T { bool operator==(const T &o) const { return a == o.a; } int a; };', 'struct T { int a; };', ['operator==']),
                ('struct T { virtual int a(); virtual int b(); };', 'struct T { virtual int a(); };', ['b', '1 virtual functions, before 2']),
                ('struct T { virtual int a(); virtual int b(); };', 'struct T { virtual int b(); virtual int a(); };', ['another order']),
                ('#define V virtual int v();\nstruct T { V V int c; };', '#define V virtual int v();\nstruct T { V int c; };', ['before 2']),
                ('struct T_00401000 { int a; bool Check(); };', 'struct T { int a; };', ['Check'])):
            got = self.types(a, b)
            self.assertEqual([x for x, _ in got], [True] * len(words), got)
            for w, (_, g) in zip(words, got):
                self.assertIn(w, g)
        self.assertEqual([x for x, _ in self.types('struct T { int a; int b; };', 'struct T { int a; };', ['T'])], [False])
        self.assertEqual(self.types('struct T : A { int a; };', 'struct T { int a; };'), [(False, 'type T: base none, before A')])

    def test_edits_that_lose_nothing(self):
        for a, b in (('struct T { int f1; char pad_0x04[4]; };', 'struct T { int count; };'), ('struct T { int a, b; };', 'struct T { int b; int a; };'),
                     ('struct T { int arg; int *b; };', 'struct T { int count; int *next; };'), ('struct T { int a; };', 'struct U { int a; };'),
                     ('struct T { virtual int a(); int c; };', 'struct A { virtual int a(); };\nstruct T : A { int c; };')):
            self.assertEqual(self.types(a, b), [], (a, b))

    def test_comments_and_pragmas(self):
        a = ('// two lines about f\n// go on here\n#pragma warning(disable: 4000)\n#pragma code_seg(".text$00401000")\nint f(int a)\n{\n'
             '\treturn a; // the answer\n}\nstruct Gone { int a; }; // seen at 0x00812344\nint x(); // WARNING: Removing unreachable block (ram,0x00812000)\n// same\nint y();\n// same\nint z();\n')
        b = '// two lines about f go on here\n#pragma code_seg(".text$00401000")\nint f(int a)\n{\n\treturn a;\n}\nint x();\n// same\nint z();\n'
        d = lost.scan({P: a.encode()}, {P: b.encode()}, everything=lambda: (set(), {'812000'}, set()))
        self.assertEqual([w for _, w in d['pragmas']], ['#pragma warning(disable: 4000)'])
        self.assertEqual([(r['comment'], r['kind']) for r in d['comments']], [('the answer', 'text'), ('WARNING: Removing unreachable block (ram,0x00812000)', 'tool')])
        self.assertEqual([(r['of'], r['address_gone']) for r in d['project'] if r['kind'] == 'address'], [('type Gone', ['812344'])])
        d = lost.scan({P: a.encode()}, {P: b.encode()}, everything=lambda: ({'the answer', 'seen at 0x00812344'}, {'812344'}, set()))
        self.assertEqual({r['kind'] for r in d['project']} & {'address'}, set())
        self.assertTrue(lost.show(d))

    def test_type_from_a_header(self):
        a, b = 'struct R { int l; bool Meet(int); };\nR *f();\n', '#include "R.h"\nR *f();\n'
        d = lost.scan({P: a.encode()}, {P: b.encode()}, heads={'R.h': 'struct R { int l; };'})
        self.assertEqual(d['shared'], [{'type': 'R', 'header': 'R.h', 'files': 1, 'lacks': {'Meet': 1}}])


class Report(unittest.TestCase):
    def test_accepted_with_its_reason(self):
        r = {'path': P, 'verdict': 'UNDECIDED', 'diff': [], 'unsure': ['x'], 'functions': 1, 'accepted': 'an unused inline copy'}
        text = '\n'.join(struct_work.show_check([r]))
        self.assertIn('1 ACCEPTED', text)
        self.assertIn('an unused inline copy', text)
        self.assertNotIn('UNDECIDED', text)

    def test_undecided_is_shown(self):
        r = {'path': P, 'verdict': 'UNDECIDED', 'diff': [], 'unsure': ['x'], 'functions': 1}
        self.assertIn('1 UNDECIDED', struct_work.show_check([r])[0])

    def test_statement_before(self):
        old = b'extern int PTR_FUN_00abcb60;\nvoid f(int *a) { a[1] = 0; *a = (int)&PTR_FUN_00abcb60; }'
        self.assertEqual(gate.before('vtable = &PTR_FUN_00abcb60', old), '*a = (int)&PTR_FUN_00abcb60')
        self.assertEqual(gate.before('vtable = &PTR_FUN_00abcb60', b'int a;'), '')

    def test_occurrences_and_issues(self):
        a = b'int f();\nint g();\nint h();\nint x = 0;\n'
        c, n, _ = gate.issue_table({P: a}, {}, set(), {})
        self.assertEqual((c[P]['decl-unused'], n), (3, 1))


class SameWord(unittest.TestCase):
    """a new name for an address whose word is in the file already: harmless only if it cannot have meant this function before"""
    N, F = '?Write@cFoo@@QAE_NPAX@Z', '?Write@@YAXH@Z'

    def test_harmless(self):
        for n, old in ((self.N, 'struct V { virtual void Write(); };\nvoid Run(V *v) { v->Write(); }'), (self.N, 'void Write(int);  // cFoo::Write'),
                       (self.N, 'class cFoo { int a; bool Init(); };\nvoid Write(int);'), (self.N, 'class cFoo;\nstruct cBar { void Write(); };'),
                       (self.F, 'struct V { virtual void Write(); };\nvoid Run(V *v) { v->Write(); v->V::Write(); }'), (self.F, '// Write\nvoid Run();'), (self.N, '#define VC0(o,n) ((V0*)(o))->s##n()\nstruct cBar { void Write(); };')):
            self.assertFalse(trees.meant_before(n, old, ''), old)

    def test_not_proven(self):
        for n, old, heads in ((self.N, 'class cFoo { bool Write(void *); };', ''), (self.N, 'class cFoo { bool Init(); };', 'class cFoo { bool Write(void *); };'),
                              (self.N, 'struct A { void Write(); };\ntypedef A cFoo;', ''), (self.N, 'bool cFoo::Write(void *p) { return true; }', ''),
                              (self.F, 'void Write(int);', ''), (self.F, 'struct V { friend void Write(int); };', ''), (self.F, 'void f() { ::Write(1); }', ''),
                              (self.F, 'int a;', 'void Write(int);'), (self.F, '#define W Write(1)\nint a;', ''), (self.N, '#define D(a) W##a\nclass cFoo;', ''),
                              (self.N, 'class cFoo { struct { int a; } b; bool Write(void *); };', ''), ('?Write@?$X@H@@QAEXXZ', 'int a;', '')):
            self.assertTrue(trees.meant_before(n, old, heads), old)


def obj(path, callee, more=()):
    """an object with one function at 00401000 that calls `callee`; `more`: names it asks for without using them"""
    names = ['?f@@YAXXZ', callee, *more]
    strings, at = b'', []
    for n in names:
        at.append(4 + len(strings))
        strings += n.encode() + b'\0'
    seg, code = b'.text$00401000\0', b'\xe8\0\0\0\0\xc3'
    strings += seg
    raw = 60
    sec = b'/%-7d' % (4 + len(strings) - len(seg)) + struct.pack('<IIIIIIHHI', 0, 0, len(code), raw, raw + len(code), 0, 1, 0, 0x60000020)
    body = code + struct.pack('<IIH', 1, 1, 20)
    syms = b''.join(struct.pack('<IIIhHBB', 0, a, 0, int(i == 0), 0x20, 2, 0) for i, a in enumerate(at))
    with open(path, 'wb') as f:
        f.write(struct.pack('<HHIIIHH', 0x14C, 1, 0, raw + len(body), len(names), 0, 0) + sec + body + syms + struct.pack('<I', 4 + len(strings)) + strings)


class Undefined(unittest.TestCase):
    """a name the linker has to find: same bytes, but the program links only if a name file knows it"""
    def compare(self, new, more=()):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, 'symbols.txt'), 'w') as f:
                f.write('00524970 F ?g@@YAXH@Z\n00524970 F ?g2@@YAXH@Z\n00524980 F ?other@@YAXXZ\n00B18B80 D __fltused\n')
            with open(os.path.join(d, 'decompiled.txt'), 'w') as f:
                f.write('00401000 6 text  # ?f@@YAXXZ  src/game/cFoo/Foo.cpp\n')
            a, b = os.path.join(d, 'a.obj'), os.path.join(d, 'b.obj')
            obj(a, '?g@@YAXH@Z')
            obj(b, new, more)
            c = objeq.Compare(a, b, objeq.Names(d), 'Foo', True)
            return c.verdict, c.unbound

    def test_names(self):
        self.assertEqual(self.compare('?g@@YAXH@Z'), ('EQUAL', {}))
        self.assertEqual(self.compare('?g2@@YAXH@Z', ['__fltused']), ('EQUAL', {}))
        self.assertEqual(self.compare('?other@@YAXXZ')[0], 'DIFFERENT')
        self.assertEqual(self.compare('?g@@YAXPAM@Z'), ('EQUAL', {'?g@@YAXPAM@Z': 0x524970}))
        self.assertEqual(self.compare('?g@@YAXH@Z', ['?nobody@@YAXXZ']), ('UNDECIDED', {}))
        r = {'path': P, 'verdict': 'EQUAL', 'diff': [], 'unsure': [], 'unbound': {'?g@@YAXPAM@Z': 0x524970}}
        self.assertIn('00524970 ?g@@YAXPAM@Z', '\n'.join(struct_work.show_check([r])))


class Names(unittest.TestCase):
    def changes(self, a, b):
        f = '#pragma code_seg(".text$0068D1E0")\nint cSC4AuraSimulator::%s() { return 1; }\n#pragma code_seg(".text$0068D200")\nint cSC4AuraSimulator::%s() { return 2; }\n'
        return original.compare(original.rows({P: (f % a).encode()}, {P: (f % b).encode()}))

    def test_swapped_names(self):
        good, bad = ('GetMaxMayorRating', 'GetMinMayorRating'), ('GetMinMayorRating', 'GetMaxMayorRating')
        self.assertEqual([va for _, va, _ in self.changes(good, bad)], ['0068D1E0', '0068D200'])
        self.assertEqual([va for _, va, _ in self.changes(('FUN_0068d1e0', 'FUN_0068d200'), bad)], ['0068D1E0', '0068D200'])
        self.assertEqual(self.changes(bad, good), [])
        self.assertEqual(self.changes(('FUN_0068d1e0', 'FUN_0068d200'), good), [])
        self.assertEqual(self.changes(bad, tuple(x + '_0068D1E0' for x in bad)), [])         # was so before

    def test_declared_with_its_address(self):
        b = b'struct cSC4AuraSimulator { int GetMinMayorRating(); // 0x0068D1E0\n};'
        self.assertEqual([va for _, va, _ in original.compare(original.rows({P: None}, {P: b}))], ['0068D1E0'])


class Ledger(unittest.TestCase):
    def test_rows(self):
        a = gate.ledger_rows('00401000 10 text  # ?F  src/a.cpp\n00401000 10 text  # ?F  src/b.cpp\n00402000 4 rdata  # x  src/a.cpp\n# c\n')
        self.assertEqual((a['text'], a['data']), ({('00401000', '10')}, {('00402000', '4')}))
        self.assertNotEqual(a['text'], gate.ledger_rows('00401000 11 text  # ?F  src/a.cpp\n')['text'])


if __name__ == '__main__':
    unittest.main()
