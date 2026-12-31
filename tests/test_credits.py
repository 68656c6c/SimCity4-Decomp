"""python tests/test_credits.py: submission lines go from the sources to work/credits.tsv and none gets lost."""
import os
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import credits as C  # noqa: E402

CODE = '// flags: eh\n#pragma code_seg(".text$00401000")\nint a() { return 1; }\n#pragma code_seg()\n'
TWO = CODE + '#pragma code_seg(".text$00402000")\nint b() { return 2; }\n#pragma code_seg()\n'


class Credits(unittest.TestCase):
    def rows(self, text, source='src/game/x/X_00401000_M.cpp', held=()):
        return [(r['handle'], r['model'], r['kind'], r['functions'], r['basis']) for r in C.rows_of(text, source, held)]

    def test_plain(self):
        t = CODE + '// submitted: ann; model Opus 5\n'
        self.assertEqual(C.strip(t), CODE)
        self.assertEqual(self.rows(t), [('ann', 'Opus 5', 'match', '00401000', 'file')])

    def test_no_model_crlf_no_line_break(self):
        t = (CODE + '// submitted: ann').replace('\n', '\r\n')
        self.assertEqual(C.strip(t), CODE.replace('\n', '\r\n'))
        self.assertEqual(self.rows(t), [('ann', '', 'match', '00401000', 'file')])

    def test_glued(self):
        t = CODE[:-1] + '// submitted: ann; model A// submitted: bob; model B\n'
        self.assertEqual(C.strip(t), CODE)
        self.assertEqual([r[:2] for r in self.rows(t)], [('ann', 'A'), ('bob', 'B')])

    def test_details(self):
        t = TWO + '// submitted: ann\n// improves: 00401000\n// fixes-bug: wrong sign\n\n// submitted: bob; model B\n' \
            '// merge-into: src/x.cpp\n// merge-vas: 00402000\n// submitted: cy\n'
        self.assertEqual(C.strip(t), TWO)
        self.assertEqual(self.rows(t), [('ann', '', 'fix', '00401000', 'line'), ('bob', 'B', 'merge', '00402000', 'line'),
                                        ('cy', '', 'match', '00401000', 'file')])
        self.assertEqual(C.rows_of(t, 'src/x.cpp')[0]['note'], 'fixes-bug: wrong sign')

    def test_place(self):
        a, b = CODE, TWO[len(CODE):]
        t = a + '// submitted: ann\n' + b + '// a remark that stays\n// submitted: bob\n'
        self.assertEqual(C.strip(t), TWO + '// a remark that stays\n')
        self.assertEqual(self.rows(t)[0][3:], ('00401000', 'place'))

    def test_marks(self):
        t = '//@@block 00401000\n//@@block 00409990\n// ---- generated vtable types (x) ----\nstruct A;\n// ---- end generated types ----\n' + CODE
        self.assertEqual(C.strip(t), '// 00409990\nstruct A;\n' + CODE)
        self.assertEqual(C.strip(C.strip(t)), C.strip(t))

    def test_untouched(self):
        for t in (CODE, 'char *s = "// submitted: x";\n', '\n\n// replaces the loop\n', ''):
            self.assertEqual(C.strip(t), t)

    def test_same_code(self):
        self.assertTrue(C.same_code('a; // x\n\nb;\n', 'a;\nb;'))
        self.assertFalse(C.same_code('s = "//a";', 's = "//b";'))
        self.assertFalse(C.same_code('a;\nb;', 'a;'))

    def test_add(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'c.tsv')
            twice = C.rows_of(CODE + '// submitted: ann\n// submitted: ann\n// submitted: bob\n', 'src/x.cpp')
            self.assertEqual(C.add(twice, p), 3)
            self.assertEqual(C.add(twice, p), 0)
            self.assertEqual(C.add(C.rows_of(CODE + '// submitted: cy; model "M"\n', 'src/x.cpp'), p), 1)
            self.assertEqual([(r['handle'], r['n']) for r in C.read(p)], [('ann', '1'), ('ann', '2'), ('bob', '3'), ('cy', '4')])
            self.assertEqual(C.counts(C.read(p))['ann'], 2)

    def test_place_of_the_last(self):
        a, b = CODE, TWO[len(CODE):]
        t = a + '// submitted: ann\n' + b + '// submitted: bob\n'
        self.assertEqual([r[3:] for r in self.rows(t)], [('00401000', 'place'), ('00402000', 'place')])
        t = a + '// submitted: ann\n' + b + '// submitted: bob\n// submitted: cy\n'
        self.assertEqual([r[3:] for r in self.rows(t)][1:], [('00402000', 'place')] * 2)
        self.assertEqual([r[4] for r in self.rows(TWO + '// submitted: ann\n// submitted: bob\n')], ['shared', 'shared'])

    def test_remark_without_credit(self):
        t = CODE + '// needs-merge-with: src/x.cpp\n// fixes-bug: wrong sign\n// merge-vas: 00402000\nint c;\n'
        self.assertEqual(C.strip(t), CODE + '// earlier draft of 00402000: wrong sign\nint c;\n')
        self.assertEqual(self.rows(t), [])

    def test_submissions(self):
        """a second contribution that looks the same counts; the same one again does not"""
        with tempfile.TemporaryDirectory() as d:
            table = os.path.join(d, 'c.tsv')

            def take(text, again=False):
                p = os.path.join(d, 'draft.cpp')
                with open(p, 'w', newline='\n') as f:
                    f.write(text)
                return C.record(p, 'src/none/X.cpp', again, table)
            one, two = CODE + '// submitted: ann\n// replaces: X.cpp\n', CODE + '// better\n// submitted: ann\n// replaces: X.cpp\n'
            self.assertEqual((take(one), take(one), take(two), take(two), take(one, True)), (1, 0, 1, 0, 0))
            both = CODE + '// submitted: ann\n// replaces: X.cpp\n// submitted: bob\n'
            self.assertEqual((take(both), take(both)), (1, 0))
            self.assertEqual([r['handle'] for r in C.read(table)], ['ann', 'ann', 'bob'])
            # integrated before the record had fingerprints, and its source has more functions now
            C.write([dict(C.rows_of(TWO + '// submitted: cy\n', 'src/none/X.cpp')[0])], table)
            self.assertEqual((take(CODE + '// submitted: cy\n', True), take(CODE + '// submitted: cy\n')), (0, 0))
            self.assertEqual(len(C.read(table)), 1)

    def test_failed_record(self):
        """a credit that could not be written is named at the end of the run, and the next run (SKIP, same content) makes up for it"""
        import intq2
        said, calls, was = [], [], (intq2.log, C.record, intq2.state)

        class It:
            stem, draft, full, summary = 'x', 'dec/x.cpp', 'game/X.cpp', ''

        def broken(*a):
            raise OSError('no space')
        try:
            intq2.log, intq2.state = said.append, {}
            C.record = broken
            intq2.integrated(It)
            intq2.done()
            self.assertTrue(any(x.startswith('CREDITS MISSING for 1 integrated: x.') for x in said))
            intq2.state = {}
            C.record = lambda *a: calls.append(a) or 1
            intq2.credit(It, 'game/X.cpp', again=True)
            intq2.done()
            self.assertEqual(calls[0][1:], ('src/game/X.cpp', True))
            self.assertEqual(len([x for x in said if x.startswith('CREDITS MISSING')]), 1)
        finally:
            intq2.log, C.record, intq2.state = was

    def test_skip_puts_on_record(self):
        """fast mode: a source that is integrated already, with the same content"""
        import intq2
        got, was = [], (intq2.log, intq2.credit, intq2.classes, intq2.EP1, intq2.scaffold_preflight)
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'src', 'game'))
            for p in ('src/game/X.cpp', 'x.cpp'):
                with open(os.path.join(d, p), 'w') as f:
                    f.write(CODE)

            class It:
                stem, name, old, replace, src = 'x', 'X.cpp', 'game/X.cpp', False, os.path.join(d, 'x.cpp')
            try:
                intq2.log, intq2.credit = got.append, lambda it, dest, again=False: got.append((dest, again))
                intq2.classes, intq2.EP1, intq2.scaffold_preflight = lambda: None, d, lambda x: x
                self.assertEqual(list(intq2.fast_prechecks([It])), [])
            finally:
                intq2.log, intq2.credit, intq2.classes, intq2.EP1, intq2.scaffold_preflight = was
        self.assertIn(('game/X.cpp', True), got)

    def test_this_checkout(self):
        self.assertEqual(C.check(), [])

    def test_integration(self):
        """intq2 integrates a copy without the lines and still finds them in the draft"""
        import intq2
        with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, '.local') if os.path.isdir(os.path.join(ROOT, '.local')) else None) as d:
            p = os.path.join(d, 'zz_00401000_credit_test.cpp')
            with open(p, 'w', newline='\n') as f:
                f.write(CODE + '// submitted: ann; model M\n')
            it = intq2.Item(p.replace(os.sep, '/') + ':ZZ_00401000_CREDIT_TEST.cpp') if ':' not in p else \
                intq2.Item(os.path.relpath(p, ROOT).replace(os.sep, '/') + ':ZZ_00401000_CREDIT_TEST.cpp')
            src = it.src if os.path.isabs(it.src) else os.path.join(ROOT, it.src)
            self.assertEqual(C.load(src), CODE)
            self.assertEqual(self.rows(C.load(os.path.join(ROOT, it.draft))), [('ann', 'M', 'match', '00401000', 'file')])
            os.remove(src)


if __name__ == '__main__':
    os.chdir(ROOT)
    unittest.main()
