"""Tests of tools/sweep.py (which variants are made, how a graded one is judged, the census report). `python tests/test_sweep.py`
Compiling and grading need the build container; here stand-ins give the grades and the object verdicts."""
import os
import shutil
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import sweep as S  # noqa: E402

VEC = 'struct cS3DVector3\n{\n\tfloat x, y, z;\n\tvoid Set(float a, float b, float c) { x = a; y = b; z = c; }\n};\n'
VEC2 = 'struct cS3DVector3_00500000\n{\n\tfloat x, y, z;\n\tcS3DVector3_00500000 &operator+=(const cS3DVector3_00500000 &o) { x += o.x; return *this; }\n};\n'
CALLEE = ('// The lot helpers.\n#include <vector>\nstruct cLot\n{\n\tint n;\n\tint Count();\n\tint Twice();\n};\n'
          '#pragma code_seg(".text$00500000")\nint cLot::Count()\n{\n\treturn n;\n}\n#pragma code_seg()\n'
          '#pragma code_seg(".text$00500020")\nint cLot::Twice()\n{\n\treturn n * 2;\n}\n#pragma code_seg()\n')
OTHER = ('struct G1_00500100\n{\n\tint a;\n\tvoid F();\n};\n#pragma code_seg(".text$00500100")\nvoid G1_00500100::F()\n{\n\ta = 0;\n}\n#pragma code_seg()\n')
DRAFT = ('// A draft.\n#include <vector>\nstruct cLot\n{\n\tint n;\n\tint Count();\n};\nstruct cTool\n{\n\tcLot *lot;\n\tvoid Clear();   // 0x00500100\n\tint Use();\n};\n'
         + VEC + '#pragma code_seg(".text$00501000")\nint cTool::Use()\n{\n\tClear();\n\treturn lot->Count();\n}\n#pragma code_seg()\n')
FNDB = 'va\tname\tsize\tstatus\trel\tbest_file\tcallees\tregion\n'


class Tree(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.root)
        self.put('reconstruction/src/game/cLot/Lot.cpp', CALLEE)
        self.put('reconstruction/src/game/_unsorted/G1.cpp', OTHER)
        self.put('reconstruction/src/o1/_unsorted/Far.cpp', '// flags: o1\n' + OTHER.replace('00500100', '00500200'))
        self.put('reconstruction/src/game/_unsorted/V.cpp', VEC2 + OTHER.replace('00500100', '00500300'))
        self.put('reconstruction/decompiled.txt', ''.join('%s 10 text  # ?f@@YAXXZ  %s\n' % x for x in (
            ('00500000', 'src/game/cLot/Lot.cpp'), ('00500020', 'src/game/cLot/Lot.cpp'), ('00500100', 'src/game/_unsorted/G1.cpp'),
            ('00500200', 'src/o1/_unsorted/Far.cpp'), ('00500300', 'src/game/_unsorted/V.cpp'))))
        self.put('work/gx/origfiles.tsv', 'win_va\tmac_va\tmethod\tsignature\tunit\theader\n' + ''.join(
            '%s\t0\tcalls1\tf()\t%s\t\n' % x for x in (('00501000', 'SC4/Tool.cpp'), ('00700000', 'SC4/Tool.cpp'), ('00500300', 'SC4/Tool.cpp'))))
        self.put('dec/d_00501000_nm.cpp', DRAFT)
        self.put('work/fndb.tsv', FNDB + '00501000\tUse\t40\tnear\t0.100\tdec/d_00501000_nm.cpp\t00500000 00500100 00500200 00700000 00900000\tgame\n'
                 '00500000\tCount\t4\tcovered\t\t\t\tgame\n')
        self.rows = S.open_rows(S.fndb_rows(self.root), root=self.root)

    def put(self, path, text):
        p = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(text.encode('latin-1'))
        return path

    def variants(self, kind, **opt):
        ctx = S.context(kind, self.root)
        return S.variants_of(kind, self.rows[0], DRAFT, ctx, opt)


class Bodies(Tree):
    def test_open_rows(self):
        self.assertEqual([r['va'] for r in self.rows], ['00501000'])

    def test_callees(self):
        ctx = S.context('bodies', self.root)
        got = S.callees(self.rows[0], DRAFT, ctx['placed'], ctx['units'])
        self.assertEqual([(k, why) for k, why, _ in got], [('00500200', 'near'), ('00500100', 'near'), ('00500000', 'near')])   # the nearest first
        self.assertEqual(S.callees(self.rows[0], DRAFT, ctx['placed'], ctx['units'], distance=0), [])

    def test_same_unit_beyond_distance(self):
        row = dict(self.rows[0], callees='00500300')
        ctx = S.context('bodies', self.root)
        self.assertEqual(S.callees(row, DRAFT, ctx['placed'], ctx['units'], distance=0)[0][:2], ('00500300', 'unit'))

    def test_callee_in_draft_is_left(self):
        ctx = S.context('bodies', self.root)
        draft = DRAFT + '#pragma code_seg(".text$00500000")\nint cLot::Count() { return n; }\n#pragma code_seg()\n'
        self.assertNotIn('00500000', [c[0] for c in S.callees(self.rows[0], draft, ctx['placed'], ctx['units'])])

    def test_body_text(self):
        text, why = S.body_text(CALLEE, ['00500000'])
        self.assertEqual(why, '')
        self.assertIn('__declspec(noinline) int cLot::Count()\n{\n\treturn n;\n}', text)
        self.assertNotIn('return n * 2', text)                 # the other placed function goes, its declaration stays
        self.assertIn('int Twice();', text)
        plain, _ = S.body_text(CALLEE, ['00500000', '00500020'], noinline=False)
        self.assertEqual(plain, CALLEE)                        # nothing of the bodies is rewritten

    def test_body_text_refuses(self):
        self.assertIsNone(S.body_text(CALLEE, ['00999999'])[0])
        self.assertIsNone(S.body_text(CALLEE.replace('return n;\n}', 'return n;\n', 1), ['00500000'])[0])

    def test_noinline_after_template_head_and_only_once(self):
        t = '#pragma code_seg(".text$00500000")\ntemplate <> __declspec(noinline) int F<int>()\n{\n\treturn 1;\n}\n#pragma code_seg()\n'
        self.assertEqual(S.body_text(t, ['00500000'])[0], t)
        t = t.replace('__declspec(noinline) ', '')
        self.assertIn('template <> __declspec(noinline) int F<int>()', S.body_text(t, ['00500000'])[0])

    def test_bind(self):
        self.assertEqual(S.bind(DRAFT, '00500000', 'cLot::Count'), 'name')
        self.assertEqual(S.bind(DRAFT, '00500100', 'G1::F'), 'tagged')
        self.assertEqual(S.bind(DRAFT, '00500200', 'G1::F'), 'unknown')
        self.assertEqual(S.bind(DRAFT, '00500200', 'cOther::Count'), 'unknown')    # the name alone, in another class

    def test_variants(self):
        v, skipped = self.variants('bodies')
        self.assertEqual(skipped, [('00500200', 'compiled with other flags (o1)')])
        self.assertEqual([n for n, _, _ in v], ['b_00500100', 'b_00500000', 'b_00500100_00500000'])
        info = {n: i for n, _, i in v}
        self.assertEqual([info[n]['graded'] for n in ('b_00500100', 'b_00500000', 'b_00500100_00500000')], [False, True, True])
        text = dict((n, t) for n, t, _ in v)['b_00500000']
        self.assertTrue(text.startswith('// A draft.\n#include <vector>\n// sweep: from src/game/cLot/Lot.cpp\n'))
        self.assertEqual(text.count('struct cLot\n'), 1)        # the draft's own copy went, the source's stands
        self.assertLess(text.index('__declspec(noinline) int cLot::Count()'), text.index('int cTool::Use()'))
        self.assertIn('struct cTool', text)
        for banned in ('volatile', '__asm', '_emit', 'static '):
            self.assertNotIn(banned, text)

    def test_cap_and_plain(self):
        self.assertEqual(len(self.variants('bodies', cap=2)[0]), 2)
        names = [n for n, _, _ in self.variants('bodies', plain=True)[0]]
        self.assertEqual(names[:2], ['b_00500100', 'b_00500100_plain'])


class Stl(Tree):
    def test_setup_of(self):
        self.assertEqual(S.setup_of(DRAFT), 'plain')
        for name in S.SETUPS:
            self.assertEqual(S.setup_of(S.with_setup(DRAFT, name)), name)

    def test_with_setup_stands_before_the_first_include(self):
        t = S.with_setup('// flags: o1\n// #include <no>\n#include <vector>\nint x;\n', 'proxy')
        self.assertEqual(t, '// flags: o1\n// #include <no>\n' + S.PROXY + '#include <vector>\nint x;\n')

    def test_round_trip(self):
        for a in S.SETUPS:
            for b in S.SETUPS:
                self.assertEqual(S.with_setup(S.with_setup(DRAFT, a), b), S.with_setup(DRAFT, b), (a, b))
        self.assertEqual(S.with_setup(S.with_setup(DRAFT, 'proxy_hooks'), 'plain'), DRAFT)

    def test_hooks_without_using_line(self):
        t = '#define _STLP_DONT_USE_NESTED_TCLASS_THROUGHT_TPARAM 1\n#include <stl/_new.h>\n#define __stl_new RZSTLAlloc\n#define __stl_delete RZSTLFree\n#include <map>\n'
        self.assertEqual(S.setup_of(t), 'proxy_hooks')
        self.assertEqual(S.with_setup(t, 'plain'), '#include <map>\n')

    def test_variants(self):
        self.assertEqual([n for n, _, _ in S.stl_variants(DRAFT)], ['s_proxy', 's_hooks', 's_proxy_hooks'])
        self.assertEqual([n for n, _, _ in S.stl_variants(S.with_setup(DRAFT, 'proxy'))], ['s_plain', 's_hooks', 's_proxy_hooks'])
        self.assertEqual(S.stl_variants(DRAFT.replace('#include <vector>\n', '')), [])

    def test_sources_and_in_use(self):
        self.assertEqual(S.stl_sources(self.root), ['reconstruction/src/game/cLot/Lot.cpp'])
        self.put('submissions/match/00501000.cpp', S.with_setup(DRAFT, 'proxy') + '// merge-into: src/game/cLot/Lot.cpp\n')
        self.assertEqual(dict(S.setups_in_use(self.root)), {'proxy': ['submissions/match/00501000.cpp']})
        self.assertEqual(S.census_wants(self.root), {'proxy': ['reconstruction/src/game/cLot/Lot.cpp']})


class Census(Tree):
    def test_run_gives_the_other_setup_and_records(self):
        seen = {}

        def check(texts):
            seen.update(texts)
            return {p: ('EQUAL', '', {}, []) for p in texts}
        n = S.census_run('proxy', check=check, root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 1})
        self.assertEqual(S.setup_of(seen['reconstruction/src/game/cLot/Lot.cpp'].decode()), 'proxy')
        self.assertEqual(S.read('reconstruction/src/game/cLot/Lot.cpp', self.root), CALLEE)     # the tree is not touched
        self.assertEqual(S.census_log(self.root)['proxy'], {'reconstruction/src/game/cLot/Lot.cpp': ('EQUAL', '')})
        self.assertEqual(dict(S.census_run('proxy', check=check, root=self.root)), {})          # done: not again

    def test_spread(self):
        self.assertEqual(S.spread(list(range(10)), 5), [0, 2, 4, 6, 8])
        self.assertEqual(S.spread([1, 2], 5), [1, 2])

    def test_clashes(self):
        emits = {'a.cpp': {'?f@?$vector@H@_STL@@', '?g@?$list@H@_STL@@'}, 'b.cpp': {'?f@?$vector@H@_STL@@'}, 'c.cpp': {'?g@?$list@H@_STL@@'}}
        self.assertEqual(S.clashes(emits, {'a.cpp': 'plain', 'b.cpp': 'proxy'}), {'?f@?$vector@H@_STL@@': {'plain': ['a.cpp'], 'proxy': ['b.cpp']}})
        self.assertEqual(S.clashes(emits, {'a.cpp': 'plain', 'c.cpp': 'plain'}), {})

    def test_emitted(self):
        self.put('reconstruction/place/src/Lot.map', '# x\nS ?f@?$vector@H@_STL@@QAEXXZ .text$00500000\nR ?g@?$list@H@_STL@@QAEXXZ\nR ?h@cLot@@QAEXXZ\nN a b\n')
        self.assertEqual(S.emitted('reconstruction/src/game/cLot/Lot.cpp', self.root), {'?f@?$vector@H@_STL@@QAEXXZ', '?g@?$list@H@_STL@@QAEXXZ'})

    def test_source_units(self):
        self.assertEqual(S.source_units(self.root), {'reconstruction/src/game/_unsorted/V.cpp': 'SC4/Tool.cpp'})

    def test_report(self):
        g = 'reconstruction/src/game/'
        res = {'proxy': {g + 'cA/a1.cpp': ('DIFFERENT', 'x'), g + 'cA/a2.cpp': ('DIFFERENT', 'x'), g + 'cB/b1.cpp': ('EQUAL', ''),
                         g + 'cB/b2.cpp': ('DIFFERENT', ''), g + 'cC/c1.cpp': ('EQUAL', ''), 'reconstruction/src/o1/cD/d1.cpp': ('ERROR', 'e'),
                         g + 'cC/c2.cpp': ('UNDECIDED', '')}}
        units = {g + 'cA/a1.cpp': 'A.cpp', g + 'cA/a2.cpp': 'A.cpp', g + 'cB/b1.cpp': 'B.cpp', g + 'cB/b2.cpp': 'B.cpp', g + 'cC/c1.cpp': 'C.cpp'}
        emits = {g + 'cA/a1.cpp': {'?f@?$vector@H@_STL@@'}, g + 'cC/c1.cpp': {'?f@?$vector@H@_STL@@'}}
        out = '\n'.join(S.census_report(res, units, emits, {'proxy': [g + 'cC/c1.cpp', g + 'cA/a2.cpp']}))
        self.assertIn('proxy against plain: 7 sources compared; 2 EQUAL, 3 DIFFERENT, 1 UNDECIDED, 1 ERROR', out)
        self.assertIn('DIFFERENT by set: game 3 of 6', out)
        self.assertIn('game/cA 2 of 2, game/cB 1 of 2', out)
        self.assertIn('1 files only DIFFERENT, 1 only EQUAL, 1 with both; 0 DIFFERENT sources have no known original file', out)
        self.assertIn('only DIFFERENT  A.cpp', out)
        self.assertIn('both            B.cpp', out)
        self.assertIn('cA/a2.cpp is wanted under proxy by a pending file and is DIFFERENT under it itself', out)
        self.assertIn('would both emit: 1', out)
        self.assertIn('plain: %scA/a1.cpp' % g, out)
        self.assertIn('proxy: %scC/c1.cpp' % g, out)
        self.assertEqual(out.split('reading guide:')[1].count('\n'), 3)

    def test_report_all_equal(self):
        out = S.census_report({'hooks': {'reconstruction/src/game/cA/a.cpp': ('EQUAL', '')}})
        self.assertEqual(out[0], 'hooks against plain: 1 sources compared; 1 EQUAL, 0 DIFFERENT, 0 UNDECIDED, 0 ERROR')
        self.assertEqual(out[1], 'reading guide:')


class MathClass(Tree):
    def test_texts(self):
        texts = S.math_texts(self.root)
        self.assertEqual([v[0] for v in texts['cS3DVector3'].values()], [1])
        self.assertEqual(texts['cS3DMatrix3'], {})
        self.put('reconstruction/src/game/_unsorted/V2.cpp', '// c\n' + VEC2.replace('00500000', '00600000').replace('\t', '    '))
        self.assertEqual([v[0] for v in S.math_texts(self.root)['cS3DVector3'].values()], [2])   # one text: suffix and blanks apart

    def test_variants(self):
        v, _ = self.variants('mathclass')
        self.assertEqual(len(v), 1)
        name, text, info = v[0]
        self.assertTrue(name.startswith('m_Vector3_'))
        self.assertEqual((info['type'], info['near'], info['count']), ('cS3DVector3', True, 1))
        self.assertIn('cS3DVector3 &operator+=(const cS3DVector3 &o)', text)    # under the draft's name for the type
        self.assertNotIn('Set(float a', text)
        self.assertNotIn('_00500000', text)
        self.assertEqual(text.count('struct cS3DVector3'), 1)

    def test_own_text_is_not_a_variant(self):
        self.put('reconstruction/src/game/_unsorted/V.cpp', VEC)
        self.assertEqual(self.variants('mathclass')[0], [])

    def test_top(self):
        for i in range(8):
            self.put('reconstruction/src/game/cX/x%d.cpp' % i, VEC.replace('Set', 'Set%d' % (i // 2)))
        self.assertEqual(len(self.variants('mathclass', top=2)[0]), 3)     # the one from the same original file and two more


class Run(Tree):
    def grader(self, rels, callee='TAKEN'):
        calls = []

        def grade(path):
            calls.append(path)
            name = os.path.basename(path)[len('00501000_'):-len('.cpp')]
            if name not in rels:
                return [], ['error C2011: redefinition']
            me = {'va': '00501000', 'verdict': 'MATCH' if rels[name] == 0 else 'DIFF', 'size': 40}
            if rels[name]:
                me['rel'] = rels[name]
            return [me] + [{'va': v, 'verdict': callee, 'size': 4} for v in ('00500000', '00500100')], []
        return grade, calls

    def test_bodies(self):
        grade, calls = self.grader({'bodies_base': 0.1, 'b_00500000': 0.05, 'b_00500100_00500000': 0.1})
        n = S.run('bodies', self.rows, S.context('bodies', self.root), {}, grade, self.root)
        self.assertEqual(dict(n), {'UNBOUND': 1, 'BETTER': 1, 'SAME': 1})
        self.assertEqual(len(calls), 3)                          # the draft and the two bound variants
        self.assertTrue(all(c.startswith('.local/sweep/bodies/00501000/00501000_') for c in calls))
        self.assertEqual(S.read('dec/d_00501000_nm.cpp', self.root), DRAFT)
        rows = S.log_rows('bodies', self.root)
        self.assertEqual([(r[1], r[2], r[3], r[4], r[5]) for r in rows], [
            ('00501000', 'b_00500100', 'UNBOUND', '0.1', ''), ('00501000', 'b_00500000', 'BETTER', '0.1', '0.05'),
            ('00501000', 'b_00500100_00500000', 'SAME', '0.1', '0.1')])
        self.assertEqual(dict(S.run('bodies', self.rows, S.context('bodies', self.root), {}, grade, self.root)), {})
        out = S.show('bodies', self.root)
        self.assertIn('3 variants of 1 functions', out[0])
        self.assertIn('00501000 BETTER rel 0.1 -> 0.05  .local/sweep/bodies/00501000/00501000_b_00500000.cpp', out[1])

    def test_body_that_is_not_the_original(self):
        grade, _ = self.grader({'bodies_base': 0.1, 'b_00500000': 0.0, 'b_00500100_00500000': 0.02}, callee='DIFF')
        n = S.run('bodies', self.rows, S.context('bodies', self.root), {}, grade, self.root)
        self.assertEqual(dict(n), {'UNBOUND': 1, 'BODY-DIFF': 2})

    def test_stl_error_match_worse(self):
        grade, _ = self.grader({'stl_base': 0.1, 's_proxy': 0, 's_hooks': 0.2})
        n = S.run('stl', self.rows, S.context('stl', self.root), {}, grade, self.root)
        self.assertEqual(dict(n), {'MATCH': 1, 'WORSE': 1, 'ERROR': 1})
        self.assertIn('C2011', [r for r in S.log_rows('stl', self.root) if r[3] == 'ERROR'][0][7])

    def test_judge(self):
        d = [{'va': 'A', 'verdict': 'DIFF', 'rel': 0.2}]
        self.assertEqual(S.judge('A', d, [], 0.3)[:2], ('BETTER', 0.2))
        self.assertEqual(S.judge('A', d, [], None)[0], 'SAME')
        self.assertEqual(S.judge('B', d, ['x'], 0.3), ('ERROR', '', 'x'))
        self.assertEqual(S.judge('A', [{'va': 'A', 'verdict': 'UNPLACED'}], [], 0.3)[0], 'ERROR')
        self.assertEqual(S.judge('A', d, [], 0.3, ['C'])[0], 'BODY-DIFF')

    def test_put_stays_below_the_store(self):
        with self.assertRaises(ValueError):
            S.put('dec', 'x.cpp', '', self.root)
        with self.assertRaises(ValueError):
            S.put(os.path.join(S.STORE, '..', '..', 'dec'), 'x.cpp', '', self.root)


class Head(unittest.TestCase):
    def test_head_end(self):
        t = '// flags: o1\n/* a\n b */\n\n#define X 1\n#include <map>\nint x;\n#include <set>\n'
        self.assertEqual(t[S.head_end(t):], 'int x;\n#include <set>\n')
        self.assertEqual(S.head_end('int x;\n'), 0)


if __name__ == '__main__':
    unittest.main()
