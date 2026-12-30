"""Tests of tools/struct_adopt.py (the rewrite and the keep-or-put-back loop). `python tests/test_struct_adopt.py`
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

    def test_only_the_cut_changes(self):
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


class Run(Tree):
    def setUp(self):
        super().setUp()
        self.a = self.put('reconstruction/src/game/cA/A.cpp', COPY + TAIL)
        self.b = self.put('reconstruction/src/game/cB/B.cpp', BASE + COPY + TAIL)
        self.c = self.put('reconstruction/src/o1/cC/C.cpp', 'int unrelated;\n')
        self.calls = []

    def checker(self, verdicts):
        def check(paths, jobs, say):
            self.calls.append(list(paths))
            return {p: (verdicts[p], 'why') for p in paths if p in verdicts}
        return check

    def test_keep_equal_put_back_the_rest(self):
        n = A.run('cStr.h', check=self.checker({self.a: 'EQUAL', self.b: 'DIFFERENT'}), root=self.root)
        self.assertEqual(dict(n), {'EQUAL': 1, 'DIFFERENT': 1})
        self.assertEqual(self.get(self.a), '#include "cStr.h"\n' + TAIL)
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)
        self.assertEqual(self.calls, [[self.a, self.b]])
        rows = A.load_log('cStr.h', self.root)
        self.assertEqual({p: r[3] for p, r in rows.items()}, {self.a: 'EQUAL', self.b: 'DIFFERENT'})
        self.assertEqual(rows[self.b][4:], ['cIBase cStr', 'why'])

    def test_not_tried_twice(self):
        A.run('cStr.h', check=self.checker({self.b: 'ERROR'}), root=self.root)
        n = A.run('cStr.h', check=self.checker({}), root=self.root)
        self.assertEqual(n['TRIED BEFORE'], 2)
        self.assertEqual(len(self.calls), 1)
        self.put('reconstruction/include/cStr.h', STR_H + '// changed\n')      # another header: again
        A.run('cStr.h', check=self.checker({}), root=self.root)
        self.assertEqual(len(self.calls), 2)

    def test_missing_verdict_and_undecided_go_back(self):
        n = A.run('cStr.h', check=self.checker({self.a: 'UNDECIDED'}), root=self.root)
        self.assertEqual(dict(n), {'UNDECIDED': 1, 'NOT COMPARED': 1})
        self.assertEqual(self.get(self.a), COPY + TAIL)
        self.assertEqual(self.get(self.b), BASE + COPY + TAIL)

    def test_failure_puts_everything_back(self):
        def boom(paths, jobs, say):
            self.assertEqual(self.get(self.a), '#include "cStr.h"\n' + TAIL)     # it was written
            raise KeyboardInterrupt
        with self.assertRaises(KeyboardInterrupt):
            A.run('cStr.h', check=boom, root=self.root)
        self.assertEqual(self.get(self.a), COPY + TAIL)
        self.assertEqual(A.load_log('cStr.h', self.root), {})

    def test_batches_folder_and_limit(self):
        A.run('cStr.h', batch=1, check=self.checker({self.a: 'EQUAL', self.b: 'EQUAL'}), root=self.root)
        self.assertEqual(self.calls, [[self.a], [self.b]])
        self.assertEqual(A.candidates(self.types, 'o1', root=self.root), [])
        self.assertEqual([r[0] for r in A.plan('cStr.h', listed=[self.c, self.a], root=self.root)[0]], [])   # a is converted now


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
        self.assertEqual((taken, kept), (['cIBase.h', 'cRect.h'], {'cStr': 'cStr.h'}))

    def test_nothing_holds_or_nothing_to_do(self):
        self.assertEqual(A.for_submission(self.raw, lambda t: False, self.root)[:2], (self.raw, []))
        calls = []
        self.assertEqual(A.for_submission(b'int x;\n', lambda t: calls.append(1), self.root), (b'int x;\n', [], {}))
        self.assertEqual(calls, [])


if __name__ == '__main__':
    unittest.main()
