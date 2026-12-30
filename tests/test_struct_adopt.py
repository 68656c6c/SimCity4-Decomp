"""Tests of tools/struct_adopt.py (the rewrite, the suffix rename, the keep-or-put-back loop, the candidates list).
`python tests/test_struct_adopt.py`
The object check itself needs the build container; here a stand-in gives the verdicts."""
import os
import shutil
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import struct_adopt as A  # noqa: E402

BASE_H = '#pragma once\nclass cIBase\n{\npublic:\n\tvirtual int Get() = 0;\n};\n'
STR_H = '#pragma once\n#include "cIBase.h"\nclass cStr : public cIBase\n{\npublic:\n\tvirtual int Get();\n\tint Len();\nprotected:\n\tint n;\n};\n'
COPY = 'class cStr : public cIBase\n{\npublic:\n\tvirtual int Get();\nprotected:\n\tint n;\n};\n'
BASE = 'class cIBase\n{\npublic:\n\tvirtual int Get() = 0;\n};\n'
TAIL = '\n#pragma code_seg(".text$00401000")\nint F(cStr *s)\n{\n\treturn s->Get();\n}\n#pragma code_seg()\n'


class Tree(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.root)
        A._declared.clear()
        self.put('reconstruction/include/cIBase.h', BASE_H)
        self.put('reconstruction/include/cStr.h', STR_H)
        self.types = A.header_types('cStr.h', self.root)[0]

    def put(self, path, text):
        p = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(text.encode('latin-1'))
        return path

    def get(self, path):
        return A.read(path, self.root).decode('latin-1')

    def rewrite(self, text, **kw):
        new, info = A.rewrite(text.encode('latin-1'), 'cStr.h', self.types, root=self.root, **kw)
        return (new.decode('latin-1') if new is not None else None), info


class Rewrite(Tree):
    def test_closure(self):
        self.assertEqual(self.types, {'cIBase': 'cIBase.h', 'cStr': 'cStr.h'})

    def test_both_copies_go(self):
        new, info = self.rewrite('// flags: o1\n#include <string>\n' + BASE + COPY + TAIL)
        self.assertEqual(new, '// flags: o1\n#include <string>\n#include "cStr.h"\n' + TAIL)
        self.assertEqual(info['removed'], ['cIBase', 'cStr'])

    def test_include_once(self):
        new, _ = self.rewrite('#include "cStr.h"\n' + COPY + TAIL)
        self.assertEqual(new.count('#include "cStr.h"'), 1)
        self.assertNotIn('class cStr', new)

    def test_other_types_and_forward_declarations_stay(self):
        new, _ = self.rewrite('class cStr;\nstruct Mine { int a; };\n' + COPY + TAIL)
        self.assertIn('class cStr;\nstruct Mine { int a; };\n#include "cStr.h"\n', new)

    def test_crlf_kept(self):
        new, _ = self.rewrite((COPY + TAIL).replace('\n', '\r\n'))
        self.assertNotIn('\n', new.replace('\r\n', ''))
        self.assertTrue(new.startswith('#include "cStr.h"\r\n'))

    def test_blank_lines_only_go_at_the_cut(self):
        body = 'int G()\n{\n\tint a = 1;\n\n\n\n\n\treturn a;\n}\n\n\n\n\nint H();\n'      # runs of blank lines that are not ours
        new, _ = self.rewrite('#include <map>\n\n' + COPY + '\n\n' + body)
        self.assertEqual(new, '#include <map>\n\n#include "cStr.h"\n\n\n' + body)
        new, _ = self.rewrite('#include "cStr.h"\n\n' + COPY + '\n\n' + body)                    # nothing put in: one blank line stays
        self.assertEqual(new, '#include "cStr.h"\n\n' + body)
        new, _ = self.rewrite(COPY + '\n' + body.replace('int G', '#include "cStr.h"\nint G'))      # at the top of the file
        self.assertTrue(new.startswith('#include "cStr.h"\nint G'), new[:40])
        self.assertTrue(new.endswith(body[7:]))

    def test_comment_behind_the_definition_goes_with_it(self):
        new, _ = self.rewrite(COPY.replace('};\n', '};   // +0x14\n') + 'int after;   // stays\n')
        self.assertEqual(new, '#include "cStr.h"\nint after;   // stays\n')

    def test_a_definition_across_a_conditional_is_left(self):
        head = '#if 1\nstruct cOther { int a; };\nclass cStr : public cOther\n#else\nclass cStr : public cIBase\n#endif\n'
        new, info = self.rewrite(head + COPY[COPY.index('{'):] + TAIL)
        self.assertIsNone(new)
        self.assertIn('#if/#else/#endif', info['skip'])
        inside = COPY.replace('{', '{\n#ifdef X\n\tint x;\n#endif', 1)                        # a whole block inside the type: fine
        new, info = self.rewrite(inside + TAIL)
        self.assertEqual(new, '#include "cStr.h"\n' + TAIL)
        new, info = self.rewrite('#ifdef X\n' + COPY + '#endif\n' + TAIL)                       # the type inside a block: one branch only
        self.assertIsNone(new)
        self.assertIn('inside an #if block', info['skip'])

    def test_defined_twice_is_left(self):
        both = '#ifdef SC4_SUPPORTS_MMX\nint asm_path;\n#endif\n' + COPY + '#if 0\n' + COPY + '#endif\n' + TAIL
        new, info = self.rewrite(both)
        self.assertIsNone(new)
        self.assertIn('more than once', info['skip'])

    def test_a_type_of_an_included_header_alone_is_left_to_that_header(self):
        new, info = self.rewrite(BASE + 'int G(cIBase *b);\n')
        self.assertIsNone(new)
        self.assertIn('cIBase.h', info['skip'])

    def test_odd_line_ends_and_macros_are_left(self):
        new, info = self.rewrite('int before;\r\r\n\r\r\n' + COPY + TAIL)
        self.assertIsNone(new)
        self.assertIn('carriage return', info['skip'])
        new, info = self.rewrite('#define HEAD class cStr : public cIBase \\\n{\nHEAD\npublic:\n\tint n;\n};\n' + TAIL)
        self.assertIsNone(new)

    def test_header_already_included_in_a_dead_block_is_left(self):
        new, info = self.rewrite('#if 0\n#include "cStr.h"\n#endif\n' + COPY + TAIL)
        self.assertIsNone(new)
        self.assertIn('inside an #if block', info['skip'])

    def test_a_block_comment_that_goes_on_stays_whole(self):
        new, _ = self.rewrite(COPY.replace('};\n', '};   /* was:\n   another */\n') + 'int after;\n')
        self.assertEqual(new, '#include "cStr.h"\n   /* was:\n   another */\nint after;\n')
        new, _ = self.rewrite(COPY.replace('};\n', '};   /* +0x14 */\n') + 'int after;\n')
        self.assertEqual(new, '#include "cStr.h"\nint after;\n')

    def test_mixed_line_endings_stay(self):
        head, tail = '// flags: o1\r\n#include <map>\n', '\nint G()\r\n{\n\treturn 1;\r\n}\n'
        new, _ = self.rewrite(head + COPY.replace('\n', '\r\n') + tail)
        self.assertEqual(new, head + '#include "cStr.h"\r\n' + tail)
        new, _ = self.rewrite(head.replace('<map>\n', '<map>\r\n') + COPY + tail)                  # the copy itself ends its lines with \n
        self.assertEqual(new, head.replace('<map>\n', '<map>\r\n') + '#include "cStr.h"\n' + tail)

    def test_comment_that_names_the_type(self):
        self.assertEqual(self.rewrite('// class cStr { is in the header\nint x;\n')[1]['skip'], 'defines none of its types')

    def test_extra_members_reported(self):
        _, info = self.rewrite(COPY.replace('int n;', 'int n;\n\tint Odd();') + TAIL)
        self.assertEqual(info['extra'], {'cStr': ['Odd']})

    def test_not_taken(self):
        for text, word in ((COPY.replace('cStr :', 'cStr_00401000 :') + TAIL, 'address suffix'),
                           ('namespace N {\n' + COPY + '}\n', 'namespace'),
                           (COPY.replace('};', '} gStr;'), 'also declares'),
                           ('int f()\n{\n\tif (1) {\n\treturn 0;\n}\n' + COPY, 'not scanned')):
            new, info = self.rewrite(text)
            self.assertIsNone(new, text)
            self.assertIn(word, info['skip'])

    def test_from_include(self):
        new, _ = self.rewrite('#include <map>\n#include "models/Str.h"\n' + TAIL, from_include='models/Str.h')
        self.assertEqual(new, '#include <map>\n#include "cStr.h"\n' + TAIL)
        new, _ = self.rewrite('#include "cStr.h"\n#include "models/Str.h"\n' + TAIL, from_include='models/Str.h')
        self.assertEqual(new, '#include "cStr.h"\n' + TAIL)


GZ_H = ('#pragma once\ntypedef unsigned int u32;\n// a source may ask for the other form\n#ifdef UNK_NOVTABLE\nclass __declspec(novtable) cIUnk\n'
        '#else\nclass cIUnk\n#endif\n{\npublic:\n\tvirtual int Q() = 0;\n};\n')
UNK = 'class __declspec(novtable) cIUnk { public: virtual int Q() = 0; };\n'


class HeadInTwoBranches(Tree):
    """A header that writes the head of a class once per branch of an #if (gzcom.h does, for cIGZUnknown)."""

    def setUp(self):
        super().setUp()
        self.put('reconstruction/include/gz.h', GZ_H)
        self.put('reconstruction/include/cIBase.h', '#pragma once\n#include "gz.h"\nclass cIBase : public cIUnk\n{\npublic:\n\tvirtual int Get() = 0;\n};\n')
        self.types = A.header_types('cStr.h', self.root)[0]
        self.base = 'class cIBase : public cIUnk\n{\npublic:\n\tvirtual int Get() = 0;\n};\n'

    def test_the_type_is_one_of_the_closure(self):
        self.assertEqual(self.types, {'cIBase': 'cIBase.h', 'cStr': 'cStr.h', 'cIUnk': 'gz.h'})

    def test_its_private_copy_goes_too(self):
        new, info = self.rewrite('typedef unsigned int u32;\n' + UNK + '\n' + self.base + COPY + TAIL)
        # the copy had no vtable and the header has a switch for that: the source asks for the same form
        self.assertEqual(new, 'typedef unsigned int u32;\n#define UNK_NOVTABLE\n#include "cStr.h"\n' + TAIL)
        self.assertEqual(info['removed'], ['cIUnk', 'cIBase', 'cStr'])
        self.assertEqual(info['extra'], {})
        self.assertEqual(info['defines'], ['UNK_NOVTABLE'])

    def test_a_copy_with_a_vtable_asks_for_nothing(self):
        plain = UNK.replace('__declspec(novtable) ', '')
        new, info = self.rewrite('typedef unsigned int u32;\n' + plain + '\n' + self.base + COPY + TAIL)
        self.assertEqual(new, 'typedef unsigned int u32;\n#include "cStr.h"\n' + TAIL)
        self.assertEqual((info['defines'], info['novtable']), ([], []))

    def test_the_source_has_the_define_already(self):
        new, info = self.rewrite('#define UNK_NOVTABLE\n' + UNK + '\n' + self.base + COPY + TAIL)
        self.assertEqual(new, '#define UNK_NOVTABLE\n#include "cStr.h"\n' + TAIL)
        self.assertEqual(info['defines'], [])

    def test_novtable_without_a_switch_is_named(self):
        base = self.base.replace('class cIBase', 'class __declspec(novtable) cIBase')
        new, info = self.rewrite('typedef unsigned int u32;\n' + UNK + '\n' + base + COPY + TAIL)
        self.assertIsNotNone(new)
        self.assertEqual(info['novtable'], ['cIBase'])
        self.assertEqual(info['defines'], ['UNK_NOVTABLE'])

    def test_the_header_is_already_included_above(self):
        new, info = self.rewrite('#include "cStr.h"\n' + UNK + COPY + TAIL)
        self.assertIsNone(new)
        self.assertIn('novtable', info['skip'])

    def test_the_checks_hold_for_it(self):
        _, info = self.rewrite(UNK.replace('};', 'virtual int Mine() = 0; };') + self.base + COPY + TAIL)
        self.assertEqual(info['extra'], {'cIUnk': ['Mine']})
        new, info = self.rewrite('#if 1\n' + UNK + '#endif\n' + self.base + COPY + TAIL)
        self.assertIsNone(new)
        self.assertIn('#if block', info['skip'])
        new, info = self.rewrite(UNK.replace('cIUnk', 'cIUnk_00401000') + self.base.replace('cIUnk', 'cIUnk_00401000') + COPY + TAIL)
        self.assertIsNone(new)
        self.assertIn('address suffix', info['skip'])

    def test_only_heads_of_one_name_are_read_as_one(self):
        for text in ('#ifdef X\nclass cOne\n#else\nclass cTwo\n#endif\n{\npublic:\n\tint a;\n};\n',
                     '#ifdef X\nclass cOne\n#endif\n{\npublic:\n\tint a;\n};\n',
                     '#ifdef X\nint g;\nclass cOne\n#else\nclass cOne\n#endif\n{\npublic:\n\tint a;\n};\n'):
            self.assertEqual(A.one_head(text), text)
        text = '#if A\nstruct cOne : cB // x\n#elif B\nstruct cOne\n#else\n/* c */ class cOne\n#endif\n{\n\tint a;\n};\nint after;\n'
        got = A.one_head(text)
        self.assertEqual(len(got), len(text))
        self.assertEqual(got.split(), '#if A struct cOne : cB // x #elif B #else #endif { int a; }; int after;'.split())
        self.assertEqual(A.one_head(GZ_H).count('class'), 1)


class Run(Tree):
    def setUp(self):
        super().setUp()
        self.a = self.put('reconstruction/src/game/cA/A.cpp', COPY + TAIL)
        self.b = self.put('reconstruction/src/game/cB/B.cpp', BASE + COPY + TAIL)
        self.c = self.put('reconstruction/src/o1/cC/C.cpp', 'int unrelated;\n')
        self.calls = []
        self.before = [COPY + TAIL, BASE + COPY + TAIL]
        self.new_a = '#include "cStr.h"\n' + TAIL

    def checker(self, verdicts, then=None):
        def check(texts, jobs, say):
            self.calls.append(sorted(texts))
            if len(self.calls) == 1:                            # nothing is written before a verdict
                self.assertEqual(self.before, [self.get(self.a), self.get(self.b)])
            if then:
                then()
            return {p: v if isinstance(v, tuple) else (v, 'why') for p, v in verdicts.items() if p in texts}
        return check

    def test_only_equal_is_written(self):
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'DIFFERENT'}), root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), self.new_a)
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)
        self.assertEqual(self.calls, [[self.a, self.b]])
        rows = A.load_log('cStr.h', self.root)
        self.assertEqual({p: r[3] for p, r in rows.items()}, {self.a: 'EQUAL', self.b: 'DIFFERENT'})
        self.assertEqual(rows[self.b][4:], ['cIBase cStr', 'why'])
        self.assertEqual(sorted(os.listdir(os.path.join(self.root, 'reconstruction/src/game/cA'))), ['A.cpp'])   # no temporary file left

    def test_the_check_gets_the_rewritten_text(self):
        def check(texts, jobs, say):
            self.assertEqual(texts[self.a].decode(), self.new_a)
            return {p: ('DIFFERENT', 'x') for p in texts}
        A.run('cStr.h', check=check, root=self.root)

    def test_stopping_leaves_nothing_to_put_back(self):
        def boom(texts, jobs, say):
            raise KeyboardInterrupt
        with self.assertRaises(KeyboardInterrupt):
            A.run('cStr.h', check=boom, root=self.root)
        self.assertEqual(self.get(self.a), COPY + TAIL)
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)
        self.assertEqual(A.load_log('cStr.h', self.root), {})

    def test_a_file_changed_during_the_run_is_left_alone(self):
        edit = COPY + TAIL + '// pulled meanwhile\n'
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'DIFFERENT'}, then=lambda: self.put(self.a, edit)), root=self.root)
        self.assertEqual(dict(n), {'CHANGED MEANWHILE': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), edit)
        self.before[0] = edit
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL'}), root=self.root)      # the new text is a new try
        self.assertEqual(n['EQUAL'], 1)
        self.assertEqual(self.get(self.a), '#include "cStr.h"\n' + TAIL + '// pulled meanwhile\n')

    def test_not_tried_twice(self):
        A.run('cStr.h', check=self.checker({self.a: 'DIFFERENT', self.b: 'ERROR'}), root=self.root)
        n = A.run('cStr.h', check=self.checker({}), root=self.root)
        self.assertEqual(n['TRIED BEFORE'], 2)
        self.assertEqual(len(self.calls), 1)
        self.put('reconstruction/include/cStr.h', STR_H + '// changed\n')      # another header: again
        A.run('cStr.h', check=self.checker({self.a: 'DIFFERENT', self.b: 'ERROR'}), root=self.root)
        self.assertEqual(len(self.calls), 2)

    def test_a_kept_file_that_was_undone_is_tried_again(self):
        A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'DIFFERENT'}), root=self.root)
        self.put(self.a, COPY + TAIL)                           # git checkout
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL'}), root=self.root)
        self.assertEqual((n['EQUAL'], n['TRIED BEFORE']), (1, 1))
        self.assertEqual(self.get(self.a), self.new_a)

    def test_a_source_the_compiler_never_reached_is_tried_without_the_one_that_stopped_it(self):
        def check(texts, jobs, say):                           # b has a fatal error: cl drops what comes after it
            self.calls.append(sorted(texts))
            if self.b in texts:
                return {self.a: ('ERROR', 'no object'), self.b: ('ERROR', 'B.cpp(3) : fatal error C1020: unexpected #endif')}
            return {p: ('EQUAL', '') for p in texts}
        n = A.run('cStr.h', check=check, root=self.root)
        self.assertEqual(self.calls, [[self.a, self.b], [self.a]])
        self.assertEqual(dict(n), {'EQUAL': 1, 'ERROR': 1})
        self.assertEqual(self.get(self.a), self.new_a)
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)

    def test_no_object_and_nobody_to_blame_goes_in_halves_and_is_then_the_source_s_own(self):
        def check(texts, jobs, say):
            self.calls.append(sorted(texts))
            return {p: ('ERROR', 'no object') for p in texts}
        n = A.run('cStr.h', check=check, root=self.root)
        self.assertEqual(self.calls, [[self.a, self.b], [self.a], [self.b]])
        self.assertEqual(dict(n), {'ERROR': 2})
        self.assertIn('compiled alone', A.load_log('cStr.h', self.root)[self.a][5])
        self.assertEqual(A.run('cStr.h', check=self.checker({}), root=self.root)['TRIED BEFORE'], 2)

    def test_an_old_side_that_does_not_compile_is_the_build_not_the_source(self):
        old = ('ERROR', 'the old source does not compile: no object')
        with self.assertRaises(A.Environment):                 # a whole group: the build does not work, stop
            A.run('cStr.h', check=self.checker({self.a: old, self.b: old}), root=self.root)
        self.assertEqual(A.load_log('cStr.h', self.root), {})
        calls = []

        def check(texts, jobs, say):                           # one of a group: alone again, and never counted as tried
            calls.append(sorted(texts))
            return {p: old if p == self.a else ('DIFFERENT', 'x') for p in texts}
        A.run('cStr.h', check=check, root=self.root)
        self.assertEqual(calls, [[self.a, self.b], [self.a]])
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL'}), root=self.root)
        self.assertEqual((n['EQUAL'], n['TRIED BEFORE']), (1, 1))

    def test_a_name_clash_with_a_neighbour_of_the_group_is_tried_alone(self):
        def check(texts, jobs, say):
            self.calls.append(sorted(texts))
            if len(texts) == 2:
                return {self.a: ('DIFFERENT', 'x differs'), self.b: ('DIFFERENT', '?F@@ is 00401000 here and 00402000 in A.cpp')}
            return {p: ('EQUAL', '') for p in texts}
        n = A.run('cStr.h', check=check, root=self.root)
        self.assertEqual(self.calls, [[self.a, self.b], [self.b]])
        self.assertEqual(dict(n), {'DIFFERENT': 1, 'EQUAL': 1})

    def test_not_compared_is_tried_again(self):
        A.run('cStr.h', check=self.checker({}), root=self.root)
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'EQUAL'}), root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 2})

    def test_a_failure_of_one_source_does_not_end_the_run(self):
        class Fail(Exception):
            pass

        def check(texts, jobs, say):
            if self.b in texts:
                raise Fail('%s: no flags line' % self.b)
            return {p: ('EQUAL', '') for p in texts}
        n = A.run('cStr.h', check=check, root=self.root, stop_on=(Fail,))
        self.assertEqual(dict(n), {'EQUAL': 1, 'NOT COMPARED': 1})
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)

        def check(texts, jobs, say):
            raise Fail('headers changed too, name them or give no files: x.h')
        with self.assertRaises(Fail):
            A.run('cStr.h', retry=True, check=check, root=self.root, stop_on=(Fail,))

    def test_new_linker_names_are_not_kept_unless_asked(self):
        eq = ('EQUAL', '', {'?Get@cStr@@UAEHXZ': 0x401000}, [])
        n = A.run('cStr.h', check=self.checker({self.a: eq, self.b: 'DIFFERENT'}), root=self.root)
        self.assertEqual(dict(n), {'EQUAL, NEW NAMES': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), COPY + TAIL)
        self.assertIn('?Get@cStr@@UAEHXZ', A.load_log('cStr.h', self.root)[self.a][5])
        n = A.run('cStr.h', retry=True, new_names=True, check=self.checker({self.a: eq}), root=self.root)
        self.assertEqual(n['EQUAL'], 1)
        self.assertEqual(self.get(self.a), self.new_a)

    def test_new_names_must_agree_over_the_whole_run(self):
        def check(texts, jobs, say):                           # two batches: each is EQUAL by itself
            return {p: ('EQUAL', '', {'?Get@cStr@@UAEHXZ': 0x401000 if p == self.a else 0x402000}, []) for p in texts}
        n = A.run('cStr.h', batch=1, new_names=True, check=check, root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)
        self.assertIn('kept earlier', A.load_log('cStr.h', self.root)[self.b][5])

    def test_own_members_are_not_dropped_unless_asked(self):
        mine = COPY.replace('\tint n;\n', '\tint n;\n\tint Assign(int v);\n')
        self.put(self.a, mine + TAIL)
        self.before[0] = mine + TAIL
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'DIFFERENT'}), root=self.root)
        self.assertEqual(dict(n), {'HAS OWN MEMBERS': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), mine + TAIL)
        n = A.run('cStr.h', drop_members=True, check=self.checker({self.a: 'EQUAL'}), root=self.root)
        self.assertEqual(n['EQUAL'], 1)
        self.assertIn('Assign', A.load_log('cStr.h', self.root)[self.a][5])

    def test_batches_folder_limit_and_spread(self):
        import hashlib
        self.assertEqual([r[0] for r in A.plan('cStr.h', folder='game/cB', root=self.root)[0]], [self.b])
        self.assertEqual(A.candidates(self.types, 'o1', root=self.root), [])
        A.run('cStr.h', limit=1, check=self.checker({self.a: 'DIFFERENT'}), root=self.root)
        self.assertEqual(self.calls, [[self.a]])
        d = self.put('reconstruction/src/o1/cD/D.cpp', COPY + TAIL)
        order = sorted([self.a, self.b, d], key=lambda p: hashlib.sha1(p.encode()).hexdigest())
        del self.calls[:]
        A.run('cStr.h', limit=2, spread=True, retry=True, check=self.checker({self.a: 'DIFFERENT', self.b: 'DIFFERENT', d: 'DIFFERENT'}), root=self.root)
        self.assertEqual(self.calls, [sorted(order[:2])])
        del self.calls[:]
        A.run('cStr.h', batch=1, retry=True, check=self.checker({self.a: 'EQUAL', self.b: 'EQUAL', d: 'EQUAL'}), root=self.root)
        self.assertEqual(self.calls, [[self.a], [self.b], [d]])


SFX = '_00401000'
S_BASE = BASE.replace('cIBase', 'cIBase' + SFX)
S_COPY = COPY.replace('cStr', 'cStr' + SFX).replace('cIBase', 'cIBase' + SFX)
S_TAIL = TAIL.replace('cStr', 'cStr' + SFX)


class Rename(Tree):
    """--rename-suffixed: cStr_00401000 becomes cStr in the whole file, then the ordinary rewrite."""

    def rename(self, text, **kw):
        return self.rewrite(text, rename=True, **kw)

    def test_off_unless_asked(self):
        new, info = self.rewrite(S_COPY + S_TAIL)
        self.assertIsNone(new)
        self.assertIn('address suffix', info['skip'])
        self.assertIn('--rename-suffixed', info['skip'])

    def test_definitions_go_and_every_use_is_renamed(self):
        new, info = self.rename('// flags: o1\n' + S_BASE + S_COPY + 'struct Mine_00401000 { cStr_00401000 *s; };\n' + S_TAIL)
        self.assertEqual(new, '// flags: o1\n#include "cStr.h"\nstruct Mine_00401000 { cStr *s; };\n' + TAIL)
        self.assertEqual(info['removed'], ['cIBase', 'cStr'])
        self.assertEqual(info['renamed'], {'cIBase_00401000': 'cIBase', 'cStr_00401000': 'cStr'})
        self.assertEqual(info['skip'], '')

    def test_without_suffixed_names_it_is_the_ordinary_rewrite(self):
        self.assertEqual(self.rename(BASE + COPY + TAIL), self.rewrite(BASE + COPY + TAIL))
        self.assertNotIn('renamed', self.rename(COPY + TAIL)[1])

    def test_comments_are_renamed_and_strings_are_not(self):
        tail = ('// cStr_00401000 is 8 bytes /* and cStr_00401000x is another name */\n'
                'const char *n = "cStr_00401000";   /* cStr_00401000 */\nint c = \'cStr_00401000\';\n')
        new, info = self.rename(S_COPY + tail)
        self.assertEqual(new, '#include "cStr.h"\n// cStr is 8 bytes /* and cStr_00401000x is another name */\n'
                              'const char *n = "cStr_00401000";   /* cStr */\nint c = \'cStr_00401000\';\n')
        self.assertEqual(info['strings'], 2)

    def test_only_whole_tokens(self):
        new, _ = self.rename(S_COPY + 'int xcStr_00401000, cStr_00401000_b, cStr_004010001;\n' + S_TAIL)
        self.assertIn('int xcStr_00401000, cStr_00401000_b, cStr_004010001;\n', new)
        self.assertNotIn('cStr_00401000 ', new)

    def test_linker_names_of_place_lines(self):
        place = '// @place 00401000 ?F@@YAHPAVcStr_00401000@@@Z\n// @place 00401010 ?Get@cStr_00401000@@UAEHXZ\n'
        new, _ = self.rename(place + S_COPY + S_TAIL)
        self.assertEqual(new, '// @place 00401000 ?F@@YAHPAVcStr@@@Z\n// @place 00401010 ?Get@cStr@@UAEHXZ\n#include "cStr.h"\n' + TAIL)
        new, _ = self.rename('// not a place line: PAVcStr_00401000@@\n' + S_COPY + S_TAIL)      # elsewhere only whole tokens
        self.assertTrue(new.startswith('// not a place line: PAVcStr_00401000@@\n'))

    def test_the_letter_of_a_struct_that_is_a_class_in_the_header(self):
        copy = S_COPY.replace('class cStr', 'struct cStr')
        place = ('// @place 00401000 ?F@@YAHPAUcStr_00401000@@@Z\n'
                 '// @place 00401010 ?Get@cStr_00401000@@UAEHXZ\n'
                 '// @place 00401020 ?_M_new@?$tab@U?$pair@$$CBIUcStr_00401000@@@_STL@@IU?$hash@I@2@UOther@@@_STL@@IAEXXZ\n'
                 '// @place 00401030 ??UcStr_00401000@@QAEHH@Z\n'
                 '// @place 00401040 ??_UcStr_00401000@@SAPAXI@Z\n'
                 '// @place 00401050 ?G@@YAXABUcStr_00401000@@PAVcIBase_00401000@@0@Z\n')
        new, info = self.rename(place + S_BASE + copy + S_TAIL)
        self.assertEqual(info['skip'], '')
        self.assertEqual(new, '// @place 00401000 ?F@@YAHPAVcStr@@@Z\n'
                              '// @place 00401010 ?Get@cStr@@UAEHXZ\n'
                              '// @place 00401020 ?_M_new@?$tab@U?$pair@$$CBIVcStr@@@_STL@@IU?$hash@I@2@UOther@@@_STL@@IAEXXZ\n'
                              '// @place 00401030 ??UcStr@@QAEHH@Z\n'
                              '// @place 00401040 ??_UcStr@@SAPAXI@Z\n'
                              '// @place 00401050 ?G@@YAXABVcStr@@PAVcIBase@@0@Z\n#include "cStr.h"\n' + TAIL)

    def test_the_letter_the_other_way_round_and_of_a_union(self):
        self.put('reconstruction/include/cStr.h', STR_H.replace('class cStr', 'struct cStr'))
        A._declared.clear()
        new, _ = self.rename('// @place 00401000 ?F@@YAHPAVcStr_00401000@@@Z\n' + S_COPY + S_TAIL)
        self.assertTrue(new.startswith('// @place 00401000 ?F@@YAHPAUcStr@@@Z\n'), new)
        self.put('reconstruction/include/cStr.h', '#pragma once\nunion cStr\n{\n\tint n;\n\tchar c;\n};\n')
        A._declared.clear()
        self.types = A.header_types('cStr.h', self.root)[0]
        copy = 'struct cStr_00401000\n{\n\tint n;\n\tchar c;\n};\n'
        new, _ = self.rename('// @place 00401000 ?F@@YAHPAUcStr_00401000@@@Z\n' + copy + S_TAIL)
        self.assertTrue(new.startswith('// @place 00401000 ?F@@YAHPATcStr@@@Z\n'), new)
        new, info = self.rename('// @place 00401000 ?F@@YAHPTcStr_00401000@@H@Z\n' + copy.replace('struct', 'union') + S_TAIL)   # T: a member pointer, not a union
        self.assertTrue(new.startswith('// @place 00401000 ?F@@YAHPTcStr@@H@Z\n'), new)

    def test_a_back_reference_to_a_type_stops_the_change_of_letters(self):
        copy = S_COPY.replace('class cStr', 'struct cStr')
        place = '// @place 00401000 ?_M_new@?$tree@UcStr_00401000@@U1@@_STL@@IAEXXZ\n'
        new, info = self.rename(place + S_BASE + copy + S_TAIL)
        self.assertIsNone(new)
        self.assertEqual(info['skip'], 'no rename, a @place line needs another letter and names a type by a back reference: U1@ may be cStr_00401000')
        new, info = self.rename(place + S_BASE + S_COPY + S_TAIL)                                # no letter to change: as before
        self.assertTrue(new.startswith('// @place 00401000 ?_M_new@?$tree@UcStr@@U1@@_STL@@IAEXXZ\n'), new)

    def test_the_same_kind_keeps_its_letter(self):
        new, _ = self.rename('// @place 00401000 ?F@@YAHPAUcStr_00401000@@@Z\n' + S_COPY + S_TAIL)      # whatever stands there for a class
        self.assertTrue(new.startswith('// @place 00401000 ?F@@YAHPAUcStr@@@Z\n'), new)

    def test_a_kind_without_a_letter_is_left(self):
        self.put('reconstruction/include/cStr.h', '#pragma once\nenum cStr\n{\n\tkA,\n\tkB\n};\n')
        A._declared.clear()
        self.types = A.header_types('cStr.h', self.root)[0]
        copy = 'struct cStr_00401000\n{\n\tint kA;\n};\n'
        new, info = self.rename(copy + S_TAIL)
        self.assertIsNone(new)
        self.assertEqual(info['skip'], 'no rename, the header has another kind of type, and linker names have no letter to exchange: cStr_00401000 is a struct here and an enum there')
        new, info = self.rename('enum cStr_00401000\n{\n\tkA,\n\tkB\n};\n' + S_TAIL)
        self.assertEqual(info['skip'], '')

    def test_a_place_line_that_could_mean_a_longer_name_is_left(self):
        new, info = self.rename('// @place 00401000 ?F@@YAHPAVcStr_00401000@@@Z\n' + S_COPY + 'struct VcStr_00401000 { int a; };\n' + S_TAIL)
        self.assertIsNone(new)
        self.assertIn('cannot be told from a longer one', info['skip'])

    def test_line_ends_stay(self):
        new, _ = self.rename(('// flags: o1\n' + S_COPY + S_TAIL).replace('\n', '\r\n'))
        self.assertEqual(new, ('// flags: o1\n#include "cStr.h"\n' + TAIL).replace('\n', '\r\n'))
        mixed = '// cStr_00401000\r\n' + S_COPY + '\r\nint F(cStr_00401000 *s);\r\nint G(cStr_00401000 &s);\n'
        new, _ = self.rename(mixed)
        self.assertEqual(new, '// cStr\r\n#include "cStr.h"\n\r\nint F(cStr *s);\r\nint G(cStr &s);\n')

    def test_a_bare_name_that_is_also_used_is_left(self):
        new, info = self.rename(S_COPY + 'int G(cStr *other);\n' + S_TAIL)
        self.assertIsNone(new)
        self.assertIn('also uses the bare name', info['skip'])
        self.assertTrue(info['skip'].startswith(A.NO_RENAME))
        new, info = self.rename(S_COPY + '// cStr in a comment and "cStr" in a string are no use\nconst char *n = "cStr";\n' + S_TAIL)
        self.assertIsNotNone(new, info)

    def test_a_bare_name_the_file_declares_itself_would_collide(self):
        for own in ('struct cStr { int other; };\n', 'int cStr;\n', '#define cStr int\n', 'int cStr(int a)\n{\n\treturn a;\n}\n'):
            new, info = self.rename(own + S_COPY + S_TAIL)
            self.assertIsNone(new, own)
            self.assertIn('would collide', info['skip'], own)

    def test_two_suffixed_names_of_one_type_are_left(self):
        other = COPY.replace('cStr', 'cStr_00402000')
        for more in (other, 'class cStr_00402000;\n', 'int G(cStr_00402000 *s);\n'):
            new, info = self.rename(S_COPY + more + S_TAIL)
            self.assertIsNone(new, more)
            self.assertIn('two suffixed names of one type: cStr_00401000 and cStr_00402000', info['skip'])

    def test_a_suffixed_name_in_a_preprocessor_line_is_left(self):
        for line, word in (('#define STR cStr_00401000\n', 'stands in a #define'),
                           ('#define NEW(v) \\\n\tcStr_00401000 v\n', 'stands in a #define'),
                           ('#ifdef cStr_00401000\n#endif\n', 'stands in a preprocessor line'),
                           ('#define T(a) cStr##a\n', 'may paste'),
                           ('#define T(a) a##_00401000\n', 'may paste')):
            new, info = self.rename(line + S_COPY + S_TAIL)
            self.assertIsNone(new, line)
            self.assertIn(word, info['skip'], line)
        new, info = self.rename('#define OTHER(a) a##_x\n#define N 3\n' + S_COPY + S_TAIL)      # macros that have nothing to do with it
        self.assertIsNotNone(new, info)

    def test_a_declared_name_goes_along_with_its_suffix_only(self):
        new, info = self.rename('class cIBase_00401000;\n' + S_COPY.replace(' : public cIBase_00401000', '') + 'int G(cIBase_00401000 *b);\n')
        self.assertEqual(new, 'class cIBase;\n#include "cStr.h"\nint G(cIBase *b);\n')
        text = 'class cIBase_00402000;\nint G(cIBase_00402000 *b);\n' + COPY.replace(' : public cIBase', '') + TAIL
        new, info = self.rename(text)                           # nothing suffixed is defined: as without the flag
        self.assertEqual((new, info), self.rewrite(text))
        self.assertIn('cIBase_00402000', new)

    def test_other_shapes_of_suffix_stay_not_taken(self):
        for name in ('cStr_00401000_00402000', 'cStr_00401000_b'):
            new, info = self.rename(COPY.replace('cStr', name))
            self.assertIsNone(new, name)
        new, info = self.rename(COPY.replace('cStr', 'cStr_00401000_00402000'))
        self.assertIn('address suffix', info['skip'])

    def test_the_ordinary_reasons_still_hold_after_the_rename(self):
        for text, word in (('namespace N {\n' + S_COPY + '}\n', 'namespace'),
                           (S_COPY.replace('};', '} gStr;'), 'also declares'),
                           ('#ifdef X\n' + S_COPY + '#endif\n' + S_TAIL, 'inside an #if block'),
                           (S_COPY + '#if 0\n' + S_COPY + '#endif\n', 'more than once')):
            new, info = self.rename(text)
            self.assertIsNone(new, text)
            self.assertIn(word, info['skip'])
            self.assertEqual(info['renamed'], {'cStr_00401000': 'cStr'})

    def test_own_members_are_still_reported(self):
        _, info = self.rename(S_COPY.replace('int n;', 'int n;\n\tint Odd_00401000();') + S_TAIL)
        self.assertEqual(info['extra'], {'cStr': ['Odd_00401000']})


class RenameRun(Tree):
    def setUp(self):
        super().setUp()
        self.a = self.put('reconstruction/src/game/cA/A.cpp', S_COPY + S_TAIL)
        self.b = self.put('reconstruction/src/game/cB/B.cpp', COPY + TAIL)
        self.new = '#include "cStr.h"\n' + TAIL
        self.name = {'?F@@YAHPAVcStr@@@Z': 0x401000}

    def check(self, verdicts):
        def check(texts, jobs, say):
            self.seen = dict(texts)
            return {p: verdicts[p] for p in texts}
        return check

    def test_plan_takes_suffixed_sources_only_when_asked(self):
        self.assertEqual([r[0] for r in A.plan('cStr.h', root=self.root)[0]], [self.b])
        rows = A.plan('cStr.h', root=self.root, rename=True)[0]
        self.assertEqual([(r[0], r[2].decode(), bool(r[3].get('renamed'))) for r in rows], [(self.a, self.new, True), (self.b, self.new, False)])
        self.assertEqual([p for p, _ in A.candidates(self.types, root=self.root, suffixed=True)], [self.a, self.b])
        self.put('reconstruction/src/game/cC/C.cpp', 'class cStr_x { int a; };\nclass cStr_0040100 { int a; };\n')
        self.assertEqual(len(A.candidates(self.types, root=self.root, suffixed=True)), 2)

    def test_without_the_flag_a_run_does_not_see_it(self):
        n = A.run('cStr.h', check=self.check({self.b: ('DIFFERENT', 'x')}), root=self.root)
        self.assertEqual((dict(n), sorted(self.seen)), ({'DIFFERENT': 1}, [self.b]))

    def test_new_linker_names_keep_a_renamed_source_unwritten_unless_asked(self):
        got = {self.a: ('EQUAL', '', self.name, []), self.b: ('DIFFERENT', 'x')}
        n = A.run('cStr.h', rename=True, check=self.check(got), root=self.root)
        self.assertEqual(self.seen[self.a].decode(), self.new)      # the check gets the renamed text
        self.assertEqual(dict(n), {'EQUAL, NEW NAMES': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), S_COPY + S_TAIL)
        row = A.load_log('cStr.h', self.root)[self.a]
        self.assertEqual(row[4], 'cStr(was cStr_00401000)')
        self.assertIn('?F@@YAHPAVcStr@@@Z', row[5])
        n = A.run('cStr.h', rename=True, check=self.check(got), root=self.root)      # tried, and not again
        self.assertEqual(n['TRIED BEFORE'], 2)
        n = A.run('cStr.h', rename=True, retry=True, new_names=True, check=self.check(got), root=self.root)
        self.assertEqual(n['EQUAL'], 1)
        self.assertEqual(self.get(self.a), self.new)
        self.assertIn('struct register', A.load_log('cStr.h', self.root)[self.a][5])

    def test_names_no_name_file_knows_are_new_names_too(self):
        n = A.run('cStr.h', rename=True, check=self.check({self.a: ('EQUAL', '', {}, ['?F@@YAHPAVcStr@@@Z']), self.b: ('DIFFERENT', 'x')}), root=self.root)
        self.assertEqual(n['EQUAL, NEW NAMES'], 1)
        self.assertEqual(self.get(self.a), S_COPY + S_TAIL)

    def test_renamed_names_must_agree_over_the_run(self):
        c = self.put('reconstruction/src/game/cC/C.cpp', (S_COPY + S_TAIL).replace('00401000', '00402000'))
        inline = '?Len@cStr@@QAEHXZ'                             # one name, two addresses: two bodies would link to one

        def check(texts, jobs, say):
            return {p: ('EQUAL', '', {inline: 0x401000 if p == self.a else 0x402000}, []) for p in texts}
        n = A.run('cStr.h', rename=True, new_names=True, batch=1, listed=[self.a, c], check=check, root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), self.new)
        self.assertEqual(self.get(c), (S_COPY + S_TAIL).replace('00401000', '00402000'))
        self.assertIn('kept earlier in this run', A.load_log('cStr.h', self.root)[c][5])

    def test_a_rename_without_new_names_is_written_like_any_other(self):
        n = A.run('cStr.h', rename=True, check=self.check({self.a: ('EQUAL', ''), self.b: ('EQUAL', '')}), root=self.root)
        self.assertEqual(n['EQUAL'], 2)
        self.assertEqual(self.get(self.a), self.new)

    def test_a_result_without_the_rename_does_not_count_for_it(self):
        self.assertNotEqual(A.key_of(b'x', 's', None), A.key_of(b'x', 's', None, True))


class Commands(Tree):
    """main() on a tree of its own."""

    def setUp(self):
        super().setUp()
        import io
        self.io = io
        real = A.ROOT
        A.ROOT = self.root
        self.addCleanup(setattr, A, 'ROOT', real)
        self.put('reconstruction/src/game/cA/A.cpp', S_COPY + S_TAIL)
        self.put('reconstruction/src/game/cB/B.cpp', COPY + TAIL)
        self.put('reconstruction/src/game/cC/C.cpp', S_COPY + 'int G(cStr *other);\n')

    def main(self, *argv):
        import contextlib
        import json
        out = self.io.StringIO()
        with contextlib.redirect_stdout(out):
            code = A.main(list(argv))
        text = out.getvalue()
        return code, json.loads(text) if '--json' in argv else text

    def test_plan_says_how_many_need_a_rename(self):
        code, d = self.main('plan', 'cStr.h', '--json')
        self.assertEqual((code, d['ready'], d['rename'], d['suffixed_only']), (0, 1, 0, 2))
        self.assertIn('not looked at, 2:', self.main('plan', 'cStr.h')[1])
        code, d = self.main('plan', 'cStr.h', '--rename-suffixed', '--json')
        self.assertEqual((d['ready'], d['rename'], d['rename_plain']), (2, 1, 1))
        self.assertEqual(d['skipped'], {'no rename, the file also uses the bare name, which may mean something else': 1})
        self.assertEqual([f['renamed'] for f in d['files']], [{'cStr_00401000': 'cStr'}, {}])
        text = self.main('plan', 'cStr.h', '--rename-suffixed')[1]
        self.assertIn('1 of them need a rename', text)
        self.assertIn('not taken, 1: no rename, the file also uses the bare name', text)
        self.assertEqual(self.get('reconstruction/src/game/cA/A.cpp'), S_COPY + S_TAIL)      # plan changes nothing

    def test_a_header_is_needed_except_for_candidates(self):
        import contextlib
        for argv in (['plan'], ['candidates', 'cStr.h']):
            with self.assertRaises(SystemExit), contextlib.redirect_stderr(self.io.StringIO()):
                A.main(argv)

    def test_candidates(self):
        code, text = self.main('candidates')
        self.assertEqual(code, 0)
        self.assertIn('0 names with at least 2 copies', text)
        for i, body in enumerate(['int a; int b;', 'int a;   // first\n\tint b;', 'int a; int b; int c;']):
            self.put('reconstruction/src/game/cD/D%d.cpp' % i, 'struct Pair_0040%d000\n{\n\t%s\n};\n' % (i, body))
        code, d = self.main('candidates', '--json')
        self.assertEqual([(r['name'], r['copies'], r['bodies'], r['modal']) for r in d['rows']], [('Pair', 3, 2, 2)])
        code, text = self.main('candidates', '--write', 'drafts')
        self.assertIn('Pair', text)
        self.assertIn('1 drafts written to drafts', text)
        self.assertIn('struct Pair\n{', self.get('drafts/Pair.h'))
        with self.assertRaises(SystemExit):
            self.main('candidates', '--write', 'reconstruction/include/new')
        self.assertFalse(os.path.exists(os.path.join(self.root, 'reconstruction/include/new')))


class Candidates(Tree):
    def setUp(self):
        super().setUp()
        self.one = 'struct Node_00401000\n{\n\tNode_00401000 *next;   // +0x00\n\tcStr *name;\n\tKey_00401000 key;\n};\n'
        self.put('reconstruction/src/game/cA/A.cpp', 'struct Key_00401000 { int k; };\n' + self.one + COPY)
        self.put('reconstruction/src/game/cB/B.cpp', 'struct Key_00402000 { int k; };\nstruct Node_00402000 { Node_00402000 *next; /* same */ cStr *name; Key_00402000 key; };\n')
        self.put('reconstruction/src/o1/cC/C.cpp', 'struct Key { int k; };\nstruct Node_00403000 { Node_00403000 *next; cStr *name; Key key; int more; };\nenum Solo { A };\n')
        self.put('reconstruction/src/o1/cD/D.cpp', 'namespace N {\nstruct Node { Node *next; cStr *name; Key key; };\n}\nint f()\n{\n\tstruct Key { int k; };\n\treturn 0;\n}\n')
        self.put('reconstruction/include/models/Sub.h', 'struct InSub { int a; };\n')

    def rows(self, **kw):
        rows, total, listed, known = A.identical_copies(root=self.root, **kw)
        return {r['name']: (r['copies'], r['bodies'], r['modal'], r['share']) for r in rows}, total, rows, listed, known

    def test_copies_are_compared_without_suffix_comments_and_whitespace(self):
        got, total, rows, _, _ = self.rows()
        self.assertEqual(got, {'Node': (4, 2, 3, 0.75), 'Key': (3, 1, 3, 1.0)})      # a type inside a function is not a copy
        self.assertEqual([r['name'] for r in rows], ['Key', 'Node'])                  # most agreeing copies first, then the name
        self.assertEqual(rows[1]['source'], 'reconstruction/src/game/cA/A.cpp')
        self.assertEqual((total['definitions'], total['suffixed'], total['with a header'], total['names'], total['names with copies'],
                          total['copies'], total['equal to the most common']), (9, 5, 1, 3, 2, 7, 6))

    def test_types_of_any_header_are_left_out(self):
        self.assertEqual(A.all_header_types(self.root), {'cIBase', 'cStr', 'InSub'})
        self.put('reconstruction/src/o1/cE/E.cpp', 'struct InSub_00404000 { int a; };\nstruct InSub_00405000 { int a; };\n')
        self.assertNotIn('InSub', self.rows()[0])

    def test_min_share_and_folder(self):
        self.assertEqual(sorted(self.rows(minimum=4)[0]), ['Node'])
        self.assertEqual(sorted(self.rows(share=0.8)[0]), ['Key'])
        self.assertEqual(self.rows(folder='game')[0], {'Node': (2, 1, 2, 1.0), 'Key': (2, 1, 2, 1.0)})

    def test_a_source_the_scanner_cannot_read_is_counted_and_left(self):
        self.put('reconstruction/src/o1/cE/E.cpp', 'int f()\n{\n\tif (1) {\n\treturn 0;\n}\nstruct Key { int k; };\n')
        got, total, _, _, _ = self.rows()
        self.assertEqual((got['Key'][0], total['unread']), (3, 1))

    def test_draft(self):
        _, _, rows, listed, known = self.rows()
        text = A.draft_header(rows[1], listed, known, self.root)
        self.assertTrue(text.endswith('#pragma once\n\nstruct Node\n{\n\tNode *next;   // +0x00\n\tcStr *name;\n\tKey key;\n};\n'), text)
        self.assertIn('3 of its 4 private copies', text)
        self.assertIn('// uses: Key (no header yet), cStr\n', text)
        self.assertIn('Never compiled', text)
        self.assertIn('// Types that have to come from elsewhere: Key, cStr\n', text)
        done = A.write_drafts(rows, listed, known, 'out/drafts', self.root)
        self.assertEqual(sorted(os.path.basename(p) for p in done), ['Key.h', 'Node.h'])
        for bad in ('reconstruction/include', 'reconstruction/include/models', 'reconstruction/src/../include/x'):
            with self.assertRaises(SystemExit):
                A.write_drafts(rows, listed, known, bad, self.root)
        self.assertEqual(sorted(os.listdir(os.path.join(self.root, 'reconstruction/include'))), ['cIBase.h', 'cStr.h', 'models'])

    def test_names_a_body_uses_but_does_not_define(self):
        f = lambda text, name='T': A.undefined_names(text, name)
        self.assertEqual(f('struct AllocHold { cIAlloc *p; ~AllocHold(); };', 'AllocHold'), ['cIAlloc'])
        self.assertEqual(f('template <> struct Fill<0> {};', 'Fill'), ['Fill'])
        self.assertEqual(f('template <class K, int N> struct T { K k; char pad[N]; T<K, N> *next; };'), [])
        self.assertEqual(f('struct T { int a; unsigned short b : 3; float f[4]; T *next; struct In { int x; } in; In *more; };'), [])
        self.assertEqual(f('enum T { kA, kB = 2, kC = kA + kB };'), [])
        self.assertEqual(f('struct T { int operator()(Key const key, const Arg) const { return key.n + *p; } T *const p; };'), ['Arg', 'Key'])
        self.assertEqual(f('struct T { unsigned u0, v0; int e, f[2], *g; std::map<int, Key, Less> m, n; void Set(int, Arg, Arg2); };'),
                         ['Arg', 'Arg2', 'Key', 'Less', 'std::map'])
        self.assertEqual(f('class T : public cBase, private ns::cOther\n{\npublic:\n\tvirtual bool Get(const cKey &key, u32 n, Cb) const;\n'
                           '\tint Len() { return Count(this) + n; }\n\tenum { kMax = LIMIT };\n\tstd::vector<Item *> items;\n\tint n;\n};'),
                         ['Cb', 'Count', 'Item', 'LIMIT', 'cBase', 'cKey', 'ns::cOther', 'std::vector', 'u32'])
        self.assertEqual(f('typedef struct { RECT r; void (*cb)(HWND w, int); int (T::*pm)(); } T;'), ['HWND', 'RECT'])

    def test_normal_form(self):
        self.assertEqual(A.normal_form('struct A_00401000 {\n\tint  a ;\n}'), A.normal_form('struct A_00402000{int a;}'))
        self.assertNotEqual(A.normal_form('struct A { int a; }'), A.normal_form('struct A { int b; }'))
        self.assertNotEqual(A.normal_form('struct A { FUN_00401000 a; }'), A.normal_form('struct A { FUN_00402000 a; }'))   # there the address is the name


class RealCheck(unittest.TestCase):
    def test_it_hands_the_texts_over_and_keeps_the_names(self):
        from structwork import trees
        seen = {}

        def compare(ref, files, jobs, keep, say, only=None, texts=None):
            seen.update(ref=ref, files=files, only=only, texts=texts)
            return [], [dict(path='reconstruction/src/a.cpp', verdict='EQUAL', diff=[], unsure=[], bind={'n': 1}, unbound={'n': 1}),
                        dict(path='reconstruction/src/b.cpp', verdict='ERROR', diff=['the old source does not compile: no object'], unsure=[])]
        real, trees.compare = trees.compare, compare
        self.addCleanup(setattr, trees, 'compare', real)
        t = {'reconstruction/src/b.cpp': b'B', 'reconstruction/src/a.cpp': b'A'}
        got = A.real_check(t, 2, lambda s: None)
        self.assertEqual((seen['ref'], seen['files'], seen['only'], seen['texts']), ('HEAD', None, ([], sorted(t)), t))
        self.assertEqual(got['reconstruction/src/a.cpp'], ('EQUAL', '', {'n': 1}, ['n']))
        self.assertTrue(A.unsettled(*got['reconstruction/src/b.cpp'][:2]))

    def test_errors_go_to_the_source_cl_was_compiling(self):
        from structwork import trees
        log = ('win99_a.cpp\nc:\\x\\include\\cStr.h(12) : error C2011: \'cStr\' : \'class\' type redefinition\n'
               'gzwin99_a.cpp\nc:\\x\\src\\gzwin99_a.cpp(3) : fatal error C1020: unexpected #endif\n')
        got = trees.errors_by_source([log], {'win99_a.cpp', 'gzwin99_a.cpp', 'later.cpp'})
        self.assertEqual(sorted(got), ['gzwin99_a.cpp', 'win99_a.cpp'])
        self.assertIn('C2011', got['win99_a.cpp'][0])
        self.assertEqual(len(got['win99_a.cpp']), 1)           # not the error of the longer name that ends the same


class Submission(Tree):
    def setUp(self):
        super().setUp()
        self.put('reconstruction/include/cRect.h', 'struct cRect { int l, t, r, b; };\n')
        self.rect = 'struct cRect { int l, t, r, b; };\n'
        self.raw = ('// flags: game\n' + self.rect + BASE + COPY + TAIL).encode()

    def test_index(self):
        self.put('reconstruction/include/other.h', 'struct cRect { int x; };\nstruct Solo { int a; };\n')
        self.assertEqual(A.header_index(self.root), {'cIBase': 'cIBase.h', 'cStr': 'cStr.h', 'Solo': 'other.h'})

    def test_all_at_once(self):
        seen = []
        text, taken, kept = A.for_submission(self.raw, lambda t: seen.append(t) or True, self.root)
        self.assertEqual(text.decode(), '// flags: game\n#include "cRect.h"\n#include "cStr.h"\n' + TAIL)
        self.assertEqual((sorted(taken), kept, len(seen)), (['cRect.h', 'cStr.h'], {}, 1))

    def test_one_header_loses_the_match(self):
        text, taken, kept = A.for_submission(self.raw, lambda t: b'#include "cStr.h"' not in t, self.root)
        self.assertEqual(text.decode(), '// flags: game\n#include "cRect.h"\n#include "cIBase.h"\n' + COPY + TAIL)   # the base alone holds
        self.assertEqual((taken, kept), (['cIBase.h', 'cRect.h'], {'cStr': ('cStr.h', 'with the shared header the match is lost')}))

    def test_nothing_holds_or_nothing_to_do(self):
        self.assertEqual(A.for_submission(self.raw, lambda t: False, self.root)[:2], (self.raw, []))
        calls = []
        self.assertEqual(A.for_submission(b'int x;\n', lambda t: calls.append(1), self.root), (b'int x;\n', [], {}))
        self.assertEqual(calls, [])


if __name__ == '__main__':
    unittest.main()
