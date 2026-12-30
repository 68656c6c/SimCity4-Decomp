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
            return {p: ('EQUAL', '', 'none') for p in texts}
        n = S.census_run('proxy', check=check, root=self.root)
        self.assertEqual(dict(n), {'NO EFFECT': 1})
        self.assertEqual(S.setup_of(seen['reconstruction/src/game/cLot/Lot.cpp'].decode()), 'proxy')
        self.assertEqual(S.read('reconstruction/src/game/cLot/Lot.cpp', self.root), CALLEE)     # the tree is not touched
        self.assertEqual(S.census_log(self.root)['proxy'], {'reconstruction/src/game/cLot/Lot.cpp': ('EQUAL', '', 'none')})
        self.assertEqual(dict(S.census_run('proxy', check=check, root=self.root)), {})          # done: not again

    def test_run_records_an_effect(self):
        check = lambda texts: {p: ('EQUAL', '', 'code: ?f@@YAXXZ') for p in texts}   # noqa: E731
        self.assertEqual(dict(S.census_run('hooks', check=check, root=self.root)), {'EQUAL with an effect': 1})
        self.assertEqual(S.census_log(self.root)['hooks']['reconstruction/src/game/cLot/Lot.cpp'][2], 'code: ?f@@YAXXZ')

    def test_old_rows_stay_readable(self):
        self.put('.local/sweep/stl_census.tsv', '2026-12-30 10:00\thooks\treconstruction/src/game/cA/a.cpp\tEQUAL\t\n2026-12-30 10:00\thooks\treconstruction/src/game/cA/b.cpp\tDIFFERENT\tsize 4F, was 94\n')
        log = S.census_log(self.root)
        self.assertEqual(log['hooks'], {'reconstruction/src/game/cA/a.cpp': ('EQUAL', '', ''), 'reconstruction/src/game/cA/b.cpp': ('DIFFERENT', 'size 4F, was 94', '')})
        out = S.census_report(log)
        self.assertEqual(out[0], 'hooks against plain: 2 sources compared; 0 no effect, 0 EQUAL with an effect, 1 DIFFERENT, 0 UNDECIDED, 0 ERROR, '
                                 '1 EQUAL, effect not recorded')
        self.assertTrue(any('effect not recorded' in x and '--retry' in x for x in out[1:]), out)

    def test_class(self):
        self.assertEqual(S.census_class('EQUAL', 'none'), 'NO EFFECT')
        self.assertEqual(S.census_class('EQUAL', 'code: x'), 'EQUAL with an effect')
        self.assertEqual(S.census_class('EQUAL', ''), 'EQUAL, effect not recorded')
        for v in ('DIFFERENT', 'ERROR', 'UNDECIDED'):
            self.assertEqual(S.census_class(v, 'none'), v)

    def test_code_effect(self):
        """What tells "no effect": the code sections of the two objects, function by function (structwork.objeq.code_effect)."""
        from structwork import objeq
        from test_struct_work import coff_object

        def effect(code=b'\x90\xc3', callee='?A@@YAXXZ', more=False):
            with tempfile.TemporaryDirectory() as d:
                for n, c, t, m in (('a', b'\x90\xc3', '?A@@YAXXZ', False), ('b', code, callee, more)):
                    coff_object(os.path.join(d, n), [('.text$00401000', 0x60000020, b'\xe8\0\0\0\0\xc3', [(1, 2, 20)], 0), ('.text', 0x60001020, c, [], 2)]
                                + [('.text', 0x60001020, b'\xcc\xc3', [], 2)] * m,
                                [('?f@@YAXXZ', 0, 1, 0x20, 2), ('?g@@YAXXZ', 0, 2, 0x20, 2), (t, 0, 0, 0x20, 2)] + [('?h@@YAXXZ', 0, 3, 0x20, 2)] * m)
                names = objeq.Names(d)
                return objeq.code_effect(objeq.Side(os.path.join(d, 'a'), names, 'Foo', True), objeq.Side(os.path.join(d, 'b'), names, 'Foo', True))
        self.assertEqual(effect(), (2, []))
        self.assertEqual(effect(more=True), (2, []))                       # another out-of-line instance: no function on both sides changed
        self.assertEqual(effect(code=b'\x40\xc3'), (2, ['?g@@YAXXZ']))
        self.assertEqual(effect(callee='?B@@YAXXZ'), (2, ['.text$00401000']))    # the same bytes, another callee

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
        res = {'proxy': {g + 'cA/a1.cpp': ('DIFFERENT', 'x', 'code: f'), g + 'cA/a2.cpp': ('DIFFERENT', 'x', 'code: f'), g + 'cB/b1.cpp': ('EQUAL', '', 'code: f'),
                         g + 'cB/b2.cpp': ('DIFFERENT', '', 'none'), g + 'cC/c1.cpp': ('EQUAL', '', 'code: f'), 'reconstruction/src/o1/cD/d1.cpp': ('ERROR', 'e', ''),
                         g + 'cC/c2.cpp': ('UNDECIDED', '', 'none'), g + 'cE/e1.cpp': ('EQUAL', '', 'none'), g + 'cE/e2.cpp': ('EQUAL', '', 'none'),
                         g + 'cE/e3.cpp': ('EQUAL', '', 'none')}}
        units = {g + 'cA/a1.cpp': 'A.cpp', g + 'cA/a2.cpp': 'A.cpp', g + 'cB/b1.cpp': 'B.cpp', g + 'cB/b2.cpp': 'B.cpp', g + 'cC/c1.cpp': 'C.cpp',
                 g + 'cE/e1.cpp': 'A.cpp', g + 'cE/e2.cpp': 'E.cpp'}
        emits = {g + 'cA/a1.cpp': {'?f@?$vector@H@_STL@@'}, g + 'cC/c1.cpp': {'?f@?$vector@H@_STL@@'}}
        lines = S.census_report(res, units, emits, {'proxy': [g + 'cC/c1.cpp', g + 'cA/a2.cpp']})
        out = '\n'.join(lines)
        self.assertEqual(lines[0], 'proxy against plain: 10 sources compared; 3 no effect, 2 EQUAL with an effect, 3 DIFFERENT, 1 UNDECIDED, 1 ERROR')
        # the reading counts the sources with an effect only, and says what DIFFERENT means
        self.assertIn('reading, from the 5 sources where proxy has an effect: 2 keep every linked byte, 3 are DIFFERENT', lines[1])
        self.assertIn('3 DIFFERENT sources hold functions that match today and would break under proxy', out)
        self.assertIn('3 sources with no effect say nothing', out)
        self.assertIn('DIFFERENT by set: game 3 of 9', out)
        self.assertIn('game/cA 2 of 2, game/cB 1 of 2', out)
        # the sources without an effect (cE, one of them of A.cpp) do not count as EQUAL of an original file
        self.assertIn('1 files only DIFFERENT, 1 only EQUAL with an effect, 1 with both; 0 DIFFERENT sources have no known original file', out)
        self.assertIn('only DIFFERENT  A.cpp', out)
        self.assertIn('both            B.cpp', out)
        self.assertIn('cA/a2.cpp is wanted under proxy by a pending file and is DIFFERENT under it itself', out)
        self.assertIn('would both emit: 1', out)
        self.assertIn('plain: %scA/a1.cpp' % g, out)
        self.assertIn('proxy: %scC/c1.cpp' % g, out)
        guide = out.split('reading guide:')[1]
        self.assertNotIn('the build was configured that way', guide)
        self.assertIn('never proof', guide)
        self.assertIn('match today and would break', guide)

    def test_report_all_equal_is_no_evidence(self):
        out = S.census_report({'hooks': {'reconstruction/src/game/cA/a%d.cpp' % i: ('EQUAL', '', 'none') for i in range(9)}})
        self.assertEqual(out[0], 'hooks against plain: 9 sources compared; 9 no effect, 0 EQUAL with an effect, 0 DIFFERENT, 0 UNDECIDED, 0 ERROR')
        self.assertIn('no source where hooks has an effect: nothing can be read from this', out[1])
        self.assertIn('9 sources with no effect say nothing', out[2])
        self.assertEqual(out[3], 'reading guide:')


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


    def test_declarations_come_along(self):
        own = ('extern float g_unset_00B22F98;   // 0x00B22F98\n#define ONE_00500400 1.0f\nextern float g_other_00B00000;\n'
               'struct cS3DVector3_00500400\n{\n\tfloat x, y, z;\n\tcS3DVector3_00500400() : x(g_unset_00B22F98), y(ONE_00500400), z(DAT_00b21838) {}\n};\n'
               'extern float DAT_00b21838;\n')
        self.put('reconstruction/src/game/_unsorted/V.cpp', 'extern float DAT_00b21838;\n' + own + OTHER.replace('00500100', '00500300'))
        v, _ = self.variants('mathclass')
        text = v[0][1]
        at = text.index('struct cS3DVector3\n{\n\tfloat x, y, z;\n\tcS3DVector3()')
        for line in ('extern float g_unset_00B22F98;   // 0x00B22F98\n', '#define ONE_00500400 1.0f\n', 'extern float DAT_00b21838;\n'):
            self.assertEqual(text.count(line), 1, line)
            self.assertLess(text.index(line), at, line)
        self.assertGreater(text.index('extern float g_unset_00B22F98;'), text.index('struct cTool'))   # right above the class text
        self.assertNotIn('g_other_00B00000', text)                 # not used by the text
        self.assertEqual(v[0][2]['with'], ['DAT_00b21838', 'g_unset_00B22F98', 'ONE_00500400'])
        # what the draft declares itself is not declared again
        draft = DRAFT.replace('struct cLot\n', 'extern float g_unset_00B22F98;\nstruct cLot\n', 1)
        ctx = S.context('mathclass', self.root)
        v, _ = S.variants_of('mathclass', self.rows[0], draft, ctx, {})
        self.assertEqual(v[0][1].count('extern float g_unset_00B22F98;'), 1)
        self.assertEqual(v[0][2]['with'], ['DAT_00b21838', 'ONE_00500400'])

    def test_declaration_of_the_type_itself(self):
        """A global of the swapped type stands above the class text: the type is announced first, under the draft's name."""
        self.put('reconstruction/src/game/_unsorted/V.cpp', 'struct cS3DVector3_00500400;\nextern const cS3DVector3_00500400 g_zero_00B20000;\n'
                 'struct cS3DVector3_00500400\n{\n\tfloat x, y, z;\n\tvoid Zero() { *this = g_zero_00B20000; }\n};\n' + OTHER.replace('00500100', '00500300'))
        text = self.variants('mathclass')[0][0][1]
        self.assertIn('struct cS3DVector3;\nextern const cS3DVector3 g_zero_00B20000;\nstruct cS3DVector3\n{', text)

    def test_helper_functions_and_names_the_class_hides(self):
        self.put('reconstruction/src/game/_unsorted/V.cpp', 'extern float Scale;\ninline float Half_00500400(float a) { return a * 0.5f; }\nfloat Far_00500400(float a);\n'
                 'float Length(float a) { return a; }\n'
                 'struct cS3DVector3_00500400\n{\n\tfloat x, y, z;\n\tfloat Scale() const { return Half_00500400(x) + Far_00500400(y); }\n\tfloat Length() const { return x; }\n};\n'
                 + OTHER.replace('00500100', '00500300'))
        name, text, info = self.variants('mathclass')[0][0]
        self.assertEqual(info['with'], ['Far_00500400', 'Half_00500400'])       # Scale and Length are the class's own here
        self.assertIn('inline float Half_00500400(float a) { return a * 0.5f; }\nfloat Far_00500400(float a);\nstruct cS3DVector3\n', text)

    def left_out(self, use, own=VEC, new=VEC2):
        """variants and texts left out for a draft that has `use` in its function"""
        self.put('reconstruction/src/game/_unsorted/V.cpp', new + OTHER.replace('00500100', '00500300'))
        draft = DRAFT.replace(VEC, own).replace('\tClear();\n', '\tClear();\n\t%s\n' % use)
        return S.variants_of('mathclass', self.rows[0], draft, S.context('mathclass', self.root), {})

    def test_text_without_a_member_the_draft_uses(self):
        v, out = self.left_out('cS3DVector3 v;\n\tv.Set(1.0f, 2.0f, 3.0f);')
        self.assertEqual(v, [])
        self.assertEqual([why for _, why in out], ['lacks a member the draft uses: Set'])
        self.assertTrue(out[0][0].startswith('m_Vector3_'))
        # reached through something else: left out only because no other type of the file declares a Set
        v, out = self.left_out('cS3DVector3 *p = 0;\n\tp->x = lot->pos.Set;')
        self.assertEqual([why for _, why in out], ['lacks a member the draft reaches and no other type of its file declares: Set'])
        draft = DRAFT.replace('\tClear();\n', '\tClear();\n\tcS3DVector3 *p = 0;\n\tp->x = lot->Set;\n').replace('\tint n;\n', '\tint n;\n\tint Set;\n', 1)
        v, out = S.variants_of('mathclass', self.rows[0], draft, S.context('mathclass', self.root), {})
        self.assertEqual((len(v), out), (1, []))                        # cLot has a Set of its own
        v, out = self.left_out('cS3DVector3 v;\n\tlot->Set(1);\n\tcLot w;\n\tw.Set(1);')     # a variable of another type
        self.assertEqual(out[0][1].split(':')[0], 'lacks a member the draft reaches and no other type of its file declares')
        v, out = self.left_out('cS3DVector3 v;\n\tv.x = 1.0f;')
        self.assertEqual((len(v), out), (1, []))

    def test_text_without_a_constructor_the_draft_uses(self):
        v, out = self.left_out('cS3DVector3 v = cS3DVector3(1.0f, 2.0f, 3.0f);')
        self.assertEqual([why for _, why in out], ['lacks a constructor the draft uses: 3 arguments'])
        with3 = VEC2.replace('float x, y, z;', 'float x, y, z;\n\tcS3DVector3_00500000(float a, float b, float c = 0.0f) : x(a), y(b), z(c) {}')
        v, out = self.left_out('cS3DVector3 v = cS3DVector3(1.0f, 2.0f, 3.0f);', new=with3)
        self.assertEqual((len(v), out), (1, []))
        v, out = self.left_out('cS3DVector3 v;', new=with3)             # constructors, but none without arguments
        self.assertEqual([why for _, why in out], ['lacks a constructor the draft uses: no arguments'])

    def test_text_without_an_operator_the_draft_uses(self):
        own = VEC.replace('void Set(', 'cS3DVector3 &operator*=(float f) { x *= f; return *this; }\n\tvoid Set(')
        v, out = self.left_out('cS3DVector3 v;\n\tv *= 2.0f;', own=own)
        self.assertEqual([why for _, why in out], ['lacks an operator the draft uses: *='])
        v, out = self.left_out('cS3DVector3 v;\n\tlot->n *= 2;', own=own)
        self.assertEqual((len(v), out), (1, []))
        own = VEC.replace('void Set(', 'float &operator[](int i) { return (&x)[i]; }\n\tvoid Set(')
        v, out = self.left_out('cS3DVector3 a[2];\n\ta[1].x = 0.0f;', own=own)      # an array of them, not the operator
        self.assertEqual((len(v), out), (1, []))
        v, out = self.left_out('cS3DVector3 a;\n\ta[1] = 0.0f;', own=own)
        self.assertEqual([why for _, why in out], ['lacks an operator the draft uses: []'])

    def test_plan_counts_what_is_left_out(self):
        self.put('reconstruction/src/game/_unsorted/V.cpp', VEC2 + OTHER.replace('00500100', '00500300'))
        self.put('dec/d_00501000_nm.cpp', DRAFT.replace('\tClear();\n', '\tClear();\n\tcS3DVector3 v;\n\tv.Set(1.0f, 2.0f, 3.0f);\n'))
        planned = S.plan('mathclass', self.rows, S.context('mathclass', self.root), {}, self.root)
        lines = S.plan_lines('mathclass', planned)
        self.assertEqual(lines[0], 'mathclass: 0 variants for 0 functions')
        self.assertIn('  left out: 1 lacks a member the draft uses', lines)

    INLINE = VEC.replace('void Set(', 'cS3DVector3() : x(0), y(0), z(0) {}\n\tcS3DVector3(float a, float b, float c) : x(a), y(b), z(c) {}\n\tvoid Set(')
    DECLARED = ('struct cS3DVector3_00500000\n{\n\tfloat x, y, z;\n\tcS3DVector3_00500000();\n'
                '\tcS3DVector3_00500000(float a, float b, float c) : x(a), y(b), z(c) {}\n\tvoid Set(float a, float b, float c);\n};\n')

    def test_text_that_only_declares_what_the_draft_has_inline(self):
        v, out = self.left_out('cS3DVector3 v;', own=self.INLINE, new=self.DECLARED)
        self.assertEqual(out, [])
        info = v[0][2]
        self.assertEqual(info['note'], S.INLINE_NOTE)
        self.assertEqual(info['declared_only'], ['Set(3)', 'cS3DVector3()'])
        self.assertEqual(S.INLINE_NOTE, 'changes what is inline: read against the assembly')
        v, _ = self.left_out('cS3DVector3 v;', own=self.INLINE, new=self.INLINE.replace('cS3DVector3', 'cS3DVector3_00500000').replace('x = a', 'x  =  (a)'))
        self.assertNotIn('note', v[0][2])

    def test_inline_change_is_not_a_plain_better(self):
        self.put('reconstruction/src/game/_unsorted/V.cpp', self.DECLARED + OTHER.replace('00500100', '00500300'))
        self.put('dec/d_00501000_nm.cpp', DRAFT.replace(VEC, self.INLINE))
        ctx = S.context('mathclass', self.root)
        planned = S.plan('mathclass', self.rows, ctx, {}, self.root)
        name = planned[0][1][0][0]
        lines = S.plan_lines('mathclass', planned)
        self.assertIn('  1 variants change what is inline: read against the assembly (marked *)', lines)
        self.assertTrue(lines[-1].endswith(': %s*' % name), lines)

        def grade(path):
            return [{'va': '00501000', 'verdict': 'DIFF', 'size': 40, 'rel': 0.1 if path.endswith('base.cpp') else 0.02}], []
        self.assertEqual(dict(S.run('mathclass', self.rows, ctx, {}, grade, self.root)), {'BETTER': 1})
        self.assertIn(S.INLINE_NOTE, S.log_rows('mathclass', self.root)[0][7])
        out = S.show('mathclass', self.root)
        self.assertIn('1 BETTER', out[0])
        self.assertIn('1 of them change what is inline: read against the assembly', out[0])
        self.assertIn('00501000 BETTER (changes what is inline: read against the assembly) rel 0.1 -> 0.02', out[1])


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


class MathHeader(unittest.TestCase):
    def test_calls_that_need_the_header(self):
        self.assertTrue(S.MATH_CALL.search('return sqrtf (x * x);'))
        self.assertTrue(S.MATH_CALL.search('float l = fabs(v.x);'))
        self.assertFalse(S.MATH_CALL.search('float sqrtOf = Sqrt(x); int fabsolute;'))


class SideEffects(unittest.TestCase):
    def test_another_function_of_the_file_gets_worse(self):
        before = [{'va': '005EBA70', 'verdict': 'DIFF', 'rel': 0.01}, {'va': '005EA610', 'verdict': 'DIFF', 'rel': 0.004},
                  {'va': '005EA700', 'verdict': 'MATCH'}, {'va': '005EA800', 'verdict': 'TAKEN'}]
        after = [{'va': '005EBA70', 'verdict': 'MATCH'}, {'va': '005EA610', 'verdict': 'DIFF', 'rel': 0.028},
                 {'va': '005EA700', 'verdict': 'DIFF', 'rel': 0.1}, {'va': '005EA800', 'verdict': 'TAKEN'}]
        self.assertEqual(S.side_effects('005EBA70', before, after),
                         S.WORSE_NOTE + ': 005EA610 0.004 to 0.028, 005EA700 0.000 to 0.100')
        self.assertEqual(S.side_effects('005EBA70', before, before), '')
        self.assertEqual(S.side_effects('005EBA70', None, after), '')


if __name__ == '__main__':
    unittest.main()
