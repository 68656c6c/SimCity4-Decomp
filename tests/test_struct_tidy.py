"""Tests of tools/struct_tidy.py (the three rewrites, their proofs and the write-when-proven loop). `python tests/test_struct_tidy.py`
The object check itself needs the build container; here a stand-in gives the verdicts."""
import os
import re
import shutil
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import struct_adopt as A  # noqa: E402
import struct_tidy as T  # noqa: E402
from structnotes import cxx  # noqa: E402

FN = '#pragma code_seg(".text$00401000")\nint F(int a)\n{\n\treturn a + 1;\n}\n#pragma code_seg()\n'
MARKED = '// flags: o1\n//@@block 00401000\nstruct S { int a; };   // kept\n' + FN + '// submitted: someone; model\n// merge-into: X.cpp\n// merge-vas: 00401000\n'
PLAIN = '// flags: o1\nstruct S { int a; };   // kept\n' + FN


class Tree(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.root)
        T._headers.clear()
        os.makedirs(os.path.join(self.root, A.INC))

    def put(self, name, text):
        path = A.SRC + '/' + name
        p = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(text.encode('latin-1'))
        return path

    def get(self, path):
        return A.read(path, self.root).decode('latin-1')

    def tidy(self, rule, text, **kw):
        path = self.put('game/t/one.cpp', text)
        new, info = T.PASS[rule](text.encode('latin-1'), path=path, root=self.root, **kw)
        return (new.decode('latin-1') if new is not None else None), info


class Markers(Tree):
    def test_the_lines_go_and_nothing_else(self):
        new, info = self.tidy(T.MARK, MARKED)
        self.assertEqual(new, PLAIN)
        self.assertEqual((info['fixed'], info['proof'], T.count(T.MARK, new)), (4, 'text', 0))

    def test_line_ends_stay(self):
        new, _ = self.tidy(T.MARK, MARKED.replace('\n', '\r\n'))
        self.assertEqual(new, PLAIN.replace('\n', '\r\n'))
        mixed = '// submitted: a\r\nint a;\nint b;\r\n//@@block 00401000\n' + FN
        self.assertEqual(self.tidy(T.MARK, mixed)[0], 'int a;\nint b;\r\n' + FN)
        self.assertIn('carriage return', self.tidy(T.MARK, '// submitted: a\rint a;\n')[1]['skip'])

    def test_generated_types_lose_both_banners(self):
        text = ('// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine ----\nstruct V { virtual int a(); };\n'
                '// ---- end generated types ----\nint g;\n')
        new, info = self.tidy(T.MARK, text)
        self.assertEqual(new, 'struct V { virtual int a(); };\nint g;\n')
        self.assertEqual(info['fixed'], 1)

    def test_a_marker_next_to_code_stays(self):
        new, info = self.tidy(T.MARK, 'int a;   // ---- generated vtable types\n' + FN)
        self.assertIsNone(new)
        self.assertEqual(info['left'], {'the marker shares its line with code': 1})

    def test_a_continued_line_stays(self):
        for text in ('// submitted: a \\\nint gone;\nint b;\n', '#define M(x) \\\n// submitted: a\nint b;\n', '// submitted: a ??/\nint gone;\n'):
            new, info = self.tidy(T.MARK, text)
            self.assertIsNone(new, text)
            self.assertEqual(info['left'], {'the line is continued with a backslash': 1})

    def test_a_marker_inside_a_block_comment_is_only_text(self):
        new, info = self.tidy(T.MARK, '/* notes\n// submitted: a\n*/\nint b;\n')
        self.assertEqual((new, info['proof']), ('/* notes\n*/\nint b;\n', 'text'))

    def test_refused_when_the_scanner_sees_other_code(self):
        saved = cxx.clean
        self.addCleanup(setattr, cxx, 'clean', saved)
        cxx.clean = lambda raw: saved(raw) if 'submitted' in raw else saved(raw.replace('int', 'INT'))
        new, info = self.tidy(T.MARK, MARKED.replace('//@@block 00401000\n', ''))
        self.assertIsNone(new)
        self.assertIn('same code', info['skip'])

    def test_line_numbers(self):
        """A file that reads line numbers after the first cut line is not proven by its text."""
        use = 'int L()\n{\n\treturn __LINE__;\n}\n'
        self.assertEqual(self.tidy(T.MARK, '// submitted: a\n' + use)[1]['proof'], 'object')
        self.assertEqual(self.tidy(T.MARK, use + '// submitted: a\n' + FN)[1]['proof'], 'text')
        self.assertEqual(self.tidy(T.MARK, '// submitted: a\nvoid G(int a)\n{\n\tassert(a);\n}\n')[1]['proof'], 'object')
        self.assertEqual(self.tidy(T.MARK, '// submitted: a\nvoid G(int a)\n{\n\tGZ_VERIFY(a);\n}\n')[1]['proof'], 'object')
        own = '#define HERE() Where(__LINE__)\n#define THERE() HERE()\n// submitted: a\nint G()\n{\n\treturn THERE();\n}\n'
        self.assertEqual(self.tidy(T.MARK, own)[1]['proof'], 'object')
        self.assertEqual(self.tidy(T.MARK, own.replace('return THERE()', 'return 1'))[1]['proof'], 'text')

    def test_line_numbers_through_a_header(self):
        with open(os.path.join(self.root, A.INC, 'dbg.h'), 'w') as f:
            f.write('#define CHECKPOINT(x) Report(x, __FILE__, \\\n\t__LINE__)\n#define MARKER(x) CHECKPOINT(x)\n')
        self.assertEqual(self.tidy(T.MARK, '#include "dbg.h"\n// submitted: a\nvoid G(int a)\n{\n\tMARKER(a);\n}\n')[1]['proof'], 'object')
        self.assertEqual(self.tidy(T.MARK, '#include "dbg.h"\n// submitted: a\nvoid G(int a)\n{\n\tOther(a);\n}\n')[1]['proof'], 'text')


class MergeReader(Tree):
    """tools/tumerge.py takes the addresses of a base file from its code_seg lines, its @place lines and its //@@block lines."""
    STRAY = '//@@block 00401000\n//@@block 00402000\nint Helper();\n' + FN

    def test_the_only_line_that_names_an_address_stays(self):
        new, info = self.tidy(T.MARK, self.STRAY)
        self.assertEqual(new, '//@@block 00402000\nint Helper();\n' + FN)
        self.assertEqual((info['kept'], info['fixed']), (1, 1))
        self.assertEqual(T.merge_addresses(new), T.merge_addresses(self.STRAY))

    def test_tumerge_reads_the_same_addresses_after_the_pass(self):
        for text in (MARKED, self.STRAY, '//@@block 00403000\n// @place 00403000 ?F@@YAHH@Z\nint F(int);\n'):
            new, _ = self.tidy(T.MARK, text)
            self.assertEqual(T.merge_addresses(new), T.merge_addresses(text))
            self.assertNotIn('// submitted', new)

    def test_all_markers(self):
        new, info = self.tidy(T.MARK, self.STRAY, all_markers=True)
        self.assertEqual((new, info['kept']), ('int Helper();\n' + FN, 0))
        self.assertEqual(T.merge_addresses(self.STRAY) - T.merge_addresses(new), {'00402000'})

    def test_loading_tumerge_keeps_the_working_directory(self):
        here = os.getcwd()
        T.merge_addresses('')
        self.assertEqual(os.getcwd(), here)


PADS = ('struct sA { int a; char pad_0xad[4]; short s; char pad_0xad2[2]; double d; char pad_0xad1c[3]; };\n'
        'struct sV { virtual void f(); char pad_0xad[8]; int n; };\n'
        'struct sD : sA { char pad_0xad[4]; };\n')


class Pads(Tree):
    def test_true_offsets(self):
        new, info = self.tidy(T.PAD, PADS)
        self.assertEqual(new, 'struct sA { int a; char unknown_0x04[4]; short s; char unknown_0x0a[2]; double d; char unknown_0x18[3]; };\n'
                              'struct sV { virtual void f(); char unknown_0x04[8]; int n; };\n'
                              'struct sD : sA { char unknown_0x20[4]; };\n')
        self.assertEqual((info['fixed'], T.count(T.PAD, new), info['proof']), (4, 0, 'object'))

    def test_the_text_that_proves_the_offsets(self):
        new, info = self.tidy(T.PAD, PADS)
        prove = info['prove'].decode('latin-1')
        self.assertIn('}; typedef char sc4_tidy_0[(unsigned)&((sA *)0)->unknown_0x04 == 0x04 ? 1 : -1]; typedef char sc4_tidy_1[', prove)
        self.assertIn('typedef char sc4_tidy_4[(unsigned)&((sD *)0)->unknown_0x20 == 0x20 ? 1 : -1];\n', prove)
        self.assertEqual(prove.count('\n'), new.count('\n'))                    # no line moves: __LINE__ reads the same
        self.assertEqual(re.sub(r' typedef char sc4_tidy_\d+\[[^;]*\];', '', prove), new)
        self.assertIsNone(self.tidy(T.PAD, PADS, trust_layout=True)[1]['prove'])

    def test_line_ends_stay(self):
        new, info = self.tidy(T.PAD, PADS.replace('\n', '\r\n'))
        self.assertEqual(new.replace('\r\n', '\n'), self.tidy(T.PAD, PADS)[0])
        self.assertEqual(new.count('\r\n'), 3)
        self.assertEqual(info['prove'].count(b'\r\n'), 3)

    def test_unknown_sizes_stop_it(self):
        text = ('struct sB { int a; char pad_0xad[4]; Other o; char pad_0xad2[4]; };\n'
                'struct sC : Elsewhere { char pad_0xad[4]; };\n'
                'struct sE { int a; char pad_0xad[N]; int b; char pad_0xad2[2]; };\n')
        new, info = self.tidy(T.PAD, text)
        self.assertEqual(new, text.replace('int a; char pad_0xad[4]; Other', 'int a; char unknown_0x04[4]; Other').replace('char pad_0xad[N]', 'char unknown_0x04[N]'))
        self.assertEqual(info['left'], {'a member or base of unknown size before it': 3})

    def test_what_makes_an_offset_uncertain(self):
        for text, why in (
                ('#pragma pack(push, 1)\nstruct sP { char c; int i; char pad_0xad[3]; };\n#pragma pack(pop)\n', 'the file changes packing or alignment'),
                ('struct A1 { int a; };\nstruct A2 { int b; };\nstruct sM : A1, A2 { char pad_0xad[4]; };\n', 'more than one base'),
                ('struct A1 { int a; };\nstruct sW : virtual A1 { char pad_0xad[4]; };\n', 'a virtual base'),
                ('struct sF { unsigned a : 3; unsigned b : 7; char pad_0xad[3]; };\n', 'a bit-field or a pointer to member before it'),
                ('struct A1 { int a; };\nstruct sQ { int A1::*p; char pad_0xad[3]; };\n', 'a bit-field or a pointer to member before it'),
                ('template <class X> struct sT { int a; char pad_0xad[4]; };\n', 'in a template'),
                ('struct sU { int a; union { int b; char pad_0xad[8]; }; };\n', 'no member the reader sees (a local, a global, an unnamed struct or union, a type in a macro or an #if)'),
                ('struct sU { char pad_0xad[4]; union { int b; char pad_0xad1[8]; }; };\n', 'in an unnamed struct or union'),
                ('struct sN { int a; int f_0x10; char pad_0xad[8]; };\n', 'a member named after its offset is not at that offset here'),
                ('#define PADDING char pad_0xad[4]\nstruct sO { int a; PADDING; };\n', 'a macro writes the name'),
                ('void F()\n{\n\tchar pad_0xad[4];\n\tUse(pad_0xad);\n}\n', 'no member the reader sees (a local, a global, an unnamed struct or union, a type in a macro or an #if)')):
            new, info = self.tidy(T.PAD, text)
            self.assertIsNone(new, text)
            self.assertIn(why, info['left'], text)

    def test_a_taken_name_stays(self):
        new, info = self.tidy(T.PAD, 'struct sK { int a; char pad_0xad[0]; char pad_0xad1[4]; };\n')
        self.assertEqual(new, 'struct sK { int a; char unknown_0x04[0]; char pad_0xad1[4]; };\n')
        self.assertEqual(info['left'], {'unknown_0xNN is taken in the type': 1})

    def test_names_the_detector_misses_go_too(self):
        new, info = self.tidy(T.PAD, 'struct sH { int a; char pad_0xad1b0[4]; char pad_0xad8[4]; int pad_0x0c; };\n')
        self.assertEqual(new, 'struct sH { int a; char unknown_0x04[4]; char unknown_0x08[4]; int pad_0x0c; };\n')
        self.assertEqual(info['fixed'], 1)

    def test_uses_follow_a_name_declared_once(self):
        text = 'struct sA { int a; char pad_0xad[4]; int Get() { return pad_0xad[1]; } };\nint F(sA *p)\n{\n\treturn p->pad_0xad[0];\n}\n'
        new, info = self.tidy(T.PAD, text)
        self.assertEqual(new, text.replace('pad_0xad', 'unknown_0x04'))
        self.assertEqual(info['fixed'], 3)

    def test_uses_of_a_name_declared_twice_keep_it(self):
        text = 'struct sA { int a; char pad_0xad[4]; };\nstruct sB { char pad_0xad[4]; char pad_0xad2[4]; };\nint F(sA *p)\n{\n\treturn p->pad_0xad[0];\n}\n'
        new, info = self.tidy(T.PAD, text)
        self.assertEqual(new, text.replace('pad_0xad2', 'unknown_0x04'))
        self.assertEqual(sum(info['left'].values()), 3)
        text = 'struct sA { int a; char pad_0xad[4]; };\n#define FIRST(p) ((p)->pad_0xad[0])\n'
        self.assertIsNone(self.tidy(T.PAD, text)[0])

    def test_types_of_a_header_count(self):
        with open(os.path.join(self.root, A.INC, 'base.h'), 'w') as f:
            f.write('#pragma once\nstruct sBase { virtual ~sBase(); int ref; };\n')
        new, _ = self.tidy(T.PAD, '#include "base.h"\nstruct sX : sBase { sBase inner; char pad_0xad[4]; };\n')
        self.assertIn('char unknown_0x10[4]', new)

    def test_an_inactive_branch_is_not_read(self):
        text = '#if 0\nstruct sA { int a; char pad_0xad[4]; };\n#endif\nstruct sB { char pad_0xad1[4]; };\n'
        new, info = self.tidy(T.PAD, text)
        self.assertEqual(new, text.replace('pad_0xad1', 'unknown_0x00'))
        self.assertEqual(sum(info['left'].values()), 1)


PROTOS = ('// flags: o1\nint Used(int);\nint Unused(int);   // gone with it\nstruct Only { int unknown_0x00; };\nstruct Kept { int a; };\n\n'
          'void G(Only *);\n\nint H(Kept *k)\n{\n\treturn Used(k->a);\n}\n')


class Unused(Tree):
    def test_declarations_go_until_none_is_unused(self):
        new, info = self.tidy(T.DEAD, PROTOS)
        self.assertEqual(new, '// flags: o1\nint Used(int);\nstruct Kept { int a; };\n\nint H(Kept *k)\n{\n\treturn Used(k->a);\n}\n')
        self.assertEqual((info['fixed'], T.count(T.DEAD, new), info['proof']), (2, 0, 'object'))     # Only was in use until G went

    def test_line_ends_stay(self):
        new, _ = self.tidy(T.DEAD, PROTOS.replace('\n', '\r\n'))
        self.assertEqual(new, self.tidy(T.DEAD, PROTOS)[0].replace('\n', '\r\n'))

    def test_a_declaration_that_shares_its_line(self):
        new, _ = self.tidy(T.DEAD, 'typedef int BOOL; void int3(...);\n#define swi(x) ((code*)0)\nBOOL b;\n')
        self.assertEqual(new, 'typedef int BOOL;\n#define swi(x) ((code*)0)\nBOOL b;\n')
        new, _ = self.tidy(T.DEAD, 'void int3(...); typedef int BOOL;\nBOOL b;\n')
        self.assertEqual(new, ' typedef int BOOL;\nBOOL b;\n')

    def test_a_comment_in_front_on_the_line_goes_with_it(self):
        new, _ = self.tidy(T.DEAD, 'int a;\n/* WARNING: overlap */ void Unused(int);\nint b;\n')
        self.assertEqual(new, 'int a;\nint b;\n')
        text = 'int a;\n/* a note\n   that ends here */ void Unused(int);\nint b;\n'
        self.assertEqual(self.tidy(T.DEAD, text)[0], 'int a;\n/* a note\n   that ends here */\nint b;\n')

    def test_what_stays(self):
        for text, why in (
                ('#ifdef X\nint Unused(int);\n#endif\nint a;\n', 'inside an #if block: the check compiles one branch only'),
                ('struct Unused {\n#define N 4\n\tint pad_0x00[N];\n};\nint b[N];\n', 'a preprocessor line inside the declaration')):
            new, info = self.tidy(T.DEAD, text)
            self.assertIsNone(new, text)
            self.assertEqual(info['left'], {why: 1})

    def test_used_things_stay(self):
        text = 'int Used(int);\nstruct S { int a; } s;\nenum E { kA, kB };\nint F()\n{\n\treturn Used(kA);\n}\n'
        new, info = self.tidy(T.DEAD, text)
        self.assertIsNone(new)
        self.assertEqual(info['skip'], 'nothing unused')

    NAMED = 'named members or slots: only listed, --with-named deletes it too'

    def test_a_type_with_named_members_or_slots_is_only_listed(self):
        face = 'struct cIThing_VT\n{\n\tvoid *vfn_0x00;\n\tint (__thiscall *GetGroup)(void *self, int id);\n\tvoid *Unused03;\n\tuint32_t (__thiscall *vfn_0x0c)(void *self);\n};\n'
        rec = 'struct cField { int font; int colors[4]; char pad_0x14[4]; };\n'
        cls = 'class cIOther\n{\npublic:\n\tvirtual void Slot0();\n\tvirtual int GetCount() const;\n};\n'
        empty = ('struct sFill { char pad_0x00[8]; int unknown_0x08; void *field_0c; int pad; };\n'
                 'class cIBlank\n{\npublic:\n\tvirtual void vfn_0x00();\n\tvirtual void Slot1();\n\tvirtual void Unused2();\n};\n'
                 'struct sFill_00401000 { int unk_4; void *Slot3_009BD610; };\n')
        rest = 'int Unused(int);\nint g;\n'
        new, info = self.tidy(T.DEAD, face + rec + cls + empty + rest)
        self.assertEqual(new, face + rec + cls + 'int g;\n')
        self.assertEqual(info['left'], {self.NAMED: 3})
        self.assertEqual(info['named'], [('cIThing_VT', ['GetGroup']), ('cField', ['font', 'colors']), ('cIOther', ['GetCount'])])
        self.assertEqual(info['fixed'], 4)
        new, info = self.tidy(T.DEAD, face + rec + cls + empty + rest, with_named=True)
        self.assertEqual((new, dict(info['left']), info['named'], info['fixed']), ('int g;\n', {}, [], 7))

    def test_only_named_types_leave_the_source_alone(self):
        new, info = self.tidy(T.DEAD, 'struct cTEU32Vec { int *start; int *finish; };\nint g;\n')
        self.assertIsNone(new)
        self.assertEqual((info['left'], info['skip']), ({self.NAMED: 1}, 'nothing it may delete'))

    def test_what_a_named_type_uses_stays_with_it(self):
        text = 'struct sFill { char pad_0x00[8]; };\nstruct cRec { sFill head; int count; };\nint g;\n'
        self.assertIsNone(self.tidy(T.DEAD, text)[0])
        self.assertEqual(self.tidy(T.DEAD, text, with_named=True)[0], 'int g;\n')

    def test_an_enum_with_named_values_is_only_listed(self):
        text = 'enum eKind { kRoad, kRail };\nenum eFill { unknown_0, unknown_1 };\nint g;\n'
        new, info = self.tidy(T.DEAD, text)
        self.assertEqual((new, info['named']), ('enum eKind { kRoad, kRail };\nint g;\n', [('eKind', ['kRoad', 'kRail'])]))

    def test_filler_names(self):
        for n in ('pad_0xad', 'unknown_0x1c', 'vfn_0x30', 'Unused03', 'Slot12', 'field_0c', 'field_abc', 'pad', 'padding', '_pad', 'reserved', 'unk',
                  'pad_u1', 'gap18', 'm0c', 'm_0x10', 'f1c', 'vptr', 'vtable', 'Slot12_009BD610', 'unknown_0x1c_00401000'):
            self.assertTrue(cxx.filler_member(n), n)
        for n in ('font', 'GetGroup', 'start', 'a', 'x', 'Fill', 'FillRect2', 'mode', 'fade', 'GetProperty_6', 'padLeft', 'm_count'):
            self.assertFalse(cxx.filler_member(n), n)

    def test_one_filler_pattern_for_slots(self):
        import ifaceheaders
        self.assertIs(ifaceheaders.FILLER, cxx.FILLER)
        for n in ('vfn_0x30', 'Slot12', 'Unused7', 'v12', 'Slot43Recursive'):
            self.assertTrue(cxx.filler(n) and cxx.filler_member(n), n)


class Run(Tree):
    def setUp(self):
        super().setUp()
        self.calls = []

    def check(self, verdicts=None, default='EQUAL'):
        def f(texts, jobs, say):
            self.calls.append({p: t.decode('latin-1') for p, t in texts.items()})
            return {p: (verdicts or {}).get(os.path.basename(p), (default, '')) for p in texts}
        return f

    def log(self, rule):
        return {r[1]: r[3] for r in T.load_log(rule, self.root).values()}

    def test_plan_changes_nothing(self):
        a = self.put('game/a/a.cpp', MARKED)
        rows = T.plan(T.MARK, root=self.root)
        self.assertEqual([(r[0], r[3]['fixed']) for r in rows], [(a, 4)])
        self.assertEqual(self.get(a), MARKED)
        self.assertFalse(os.path.exists(os.path.join(self.root, '.local')))
        s = T.summary(rows)
        self.assertEqual((s['text'], s['text_files'], s['object']), (4, 1, 0))

    def test_folder(self):
        self.put('game/a/a.cpp', MARKED)
        b = self.put('o1/b/b.cpp', MARKED)
        self.assertEqual([r[0] for r in T.plan(T.MARK, 'o1/', root=self.root)], [b])

    def test_third_party_sources_are_left(self):
        self.put('game/a/a.cpp', '// origin: zlib 1.1.4\n' + MARKED)
        self.assertEqual(T.plan(T.MARK, root=self.root), [])

    def test_text_proof_needs_no_check(self):
        a = self.put('game/a/a.cpp', MARKED)
        n = T.run(T.MARK, root=self.root, check=self.check())
        self.assertEqual((dict(n), self.calls), ({'SAME CODE': 1}, []))
        self.assertEqual(self.get(a), PLAIN)
        self.assertEqual(self.log(T.MARK), {a: 'SAME CODE'})
        self.assertEqual(dict(T.run(T.MARK, root=self.root, check=self.check())), {})

    def test_a_file_that_reads_lines_goes_through_the_check(self):
        text = '// submitted: a\nint L()\n{\n\treturn __LINE__;\n}\n'
        a, b = self.put('game/a/a.cpp', text), self.put('game/a/b.cpp', text)
        n = T.run(T.MARK, root=self.root, check=self.check(), text_only=True)
        self.assertEqual((dict(n), self.calls, self.get(a)), ({'NEEDS THE OBJECT CHECK': 2}, [], text))
        n = T.run(T.MARK, root=self.root, check=self.check({'a.cpp': ('DIFFERENT', 'a constant')}))
        self.assertEqual(dict(n), {'DIFFERENT': 1, 'EQUAL': 1})
        self.assertEqual((self.get(a), self.get(b)), (text, text[len('// submitted: a\n'):]))
        self.assertEqual(dict(T.run(T.MARK, root=self.root, check=self.check())), {'TRIED BEFORE': 1})
        self.assertEqual(dict(T.run(T.MARK, root=self.root, check=self.check(), retry=True)), {'EQUAL': 1})

    def test_pads_are_checked_twice(self):
        a = self.put('game/a/a.cpp', PADS)
        n = T.run(T.PAD, root=self.root, check=self.check())
        self.assertEqual(dict(n), {'EQUAL': 1})
        self.assertEqual(len(self.calls), 2)
        self.assertIn('sc4_tidy_0', self.calls[0][a])
        self.assertNotIn('sc4_tidy', self.calls[1][a])
        self.assertEqual(self.get(a), self.calls[1][a])
        self.assertNotIn('pad_0xad', self.get(a))

    def test_an_offset_the_compiler_refuses(self):
        a = self.put('game/a/a.cpp', PADS)
        n = T.run(T.PAD, root=self.root, check=self.check({'a.cpp': ('ERROR', 'a.cpp(1) : error C2118: negative subscript')}))
        self.assertEqual((dict(n), len(self.calls), self.get(a)), ({'OFFSET NOT PROVEN': 1}, 1, PADS))
        self.assertIn('negative subscript', T.load_log(T.PAD, self.root)[a][5])

    def test_trusted_layout_is_checked_once(self):
        a = self.put('game/a/a.cpp', PADS)
        T.run(T.PAD, root=self.root, check=self.check(), trust_layout=True)
        self.assertEqual(len(self.calls), 1)
        self.assertNotIn('sc4_tidy', self.calls[0][a])

    def test_only_equal_is_written(self):
        a, b, c = [self.put('game/a/%s.cpp' % x, PROTOS) for x in 'abc']
        n = T.run(T.DEAD, root=self.root, check=self.check({'a.cpp': ('DIFFERENT', 'F: 3 bytes'), 'b.cpp': ('ERROR', 'b.cpp(3) : error C2065')}))
        self.assertEqual(dict(n), {'DIFFERENT': 1, 'ERROR': 1, 'EQUAL': 1})
        self.assertEqual((self.get(a), self.get(b)), (PROTOS, PROTOS))
        self.assertNotIn('Unused', self.get(c))
        self.assertEqual(self.log(T.DEAD), {a: 'DIFFERENT', b: 'ERROR', c: 'EQUAL'})

    def test_new_names_are_not_written(self):
        a = self.put('game/a/a.cpp', PROTOS)

        def check(texts, jobs, say):
            return {p: ('EQUAL', '', {'?G@@YAXH@Z': 0x401000}, []) for p in texts}
        self.assertEqual(dict(T.run(T.DEAD, root=self.root, check=check)), {'EQUAL, NEW NAMES': 1})
        self.assertEqual(self.get(a), PROTOS)

    def test_a_file_that_changed_under_the_run_is_left(self):
        a = self.put('game/a/a.cpp', PROTOS)

        def check(texts, jobs, say):
            self.put('game/a/a.cpp', PROTOS + 'int more;\n')
            return {p: ('EQUAL', '') for p in texts}
        self.assertEqual(dict(T.run(T.DEAD, root=self.root, check=check)), {'CHANGED MEANWHILE': 1})
        self.assertEqual(self.get(a), PROTOS + 'int more;\n')
        self.assertEqual(dict(T.run(T.DEAD, root=self.root, check=self.check())), {'EQUAL': 1})

    def test_sources_the_compiler_dropped_are_compiled_again(self):
        paths = [self.put('game/a/%s.cpp' % x, PROTOS) for x in 'abcd']

        def check(texts, jobs, say):
            self.calls.append(sorted(os.path.basename(p) for p in texts))
            if len(texts) > 1 and any(p.endswith('b.cpp') for p in texts):
                return {p: ('ERROR', 'b.cpp(3) : error C2065' if p.endswith('b.cpp') else 'no object') for p in texts}
            return {p: ('ERROR', 'no object') if p.endswith('b.cpp') else ('EQUAL', '') for p in texts}
        n = T.run(T.DEAD, root=self.root, check=check)
        self.assertEqual(dict(n), {'ERROR': 1, 'EQUAL': 3})
        self.assertEqual(self.calls, [['a.cpp', 'b.cpp', 'c.cpp', 'd.cpp'], ['a.cpp', 'c.cpp', 'd.cpp']])
        self.assertEqual([('Unused' in self.get(p)) for p in paths], [False, True, False, False])

    def test_a_build_that_does_not_work_stops_the_run(self):
        for x in 'ab':
            self.put('game/a/%s.cpp' % x, PROTOS)
        with self.assertRaises(A.Environment):
            T.run(T.DEAD, root=self.root, check=lambda texts, jobs, say: {p: ('ERROR', A.OLD_SIDE + ': x') for p in texts})

    def test_limit_and_spread(self):
        for x in 'abcdef':
            self.put('game/%s/%s.cpp' % (x, x), PROTOS)
        self.assertEqual(sum(T.run(T.DEAD, root=self.root, check=self.check(), limit=2, spread=True).values()), 2)
        self.assertEqual(len(self.calls[0]), 2)


if __name__ == '__main__':
    unittest.main()
