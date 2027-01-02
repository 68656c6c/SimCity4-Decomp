"""tools/mklibs.py (library trees as .lib files) and the places new sources go to (tools/layout.py)."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import layout  # noqa: E402
import libmove  # noqa: E402
import mklibs  # noqa: E402

FOLDERS = {'GZFrame/Rizzo': 'Rizzo', 'GZFrame/Rizzo/png': 'png'}


def src(rel):
    return os.path.join(layout.SRC, *rel.split('/'))


class Table(unittest.TestCase):
    def read(self, text):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'a.txt')
            with open(p, 'w') as f:
                f.write(text)
            return mklibs.table(p)

    def test_rows(self):
        self.assertEqual(self.read('# x\nRizzo folder GZFrame/Rizzo  # y\nlua objects lApi lvm\n'),
                         ({'GZFrame/Rizzo': 'Rizzo'}, {'lapi': 'lua', 'lvm': 'lua'}))

    def test_refused(self):
        for text in ('Rizzo GZFrame/Rizzo\n', 'a folder x\nb folder x\n', 'gimex folder a\nGimex folder b\n'):
            with self.assertRaises(SystemExit):
                self.read(text)

    def test_the_real_one(self):
        folders, objects = mklibs.table()
        self.assertTrue(folders and objects)


class Plan(unittest.TestCase):
    def test_members(self):
        s = [src(x) for x in ('GZFrame/Rizzo/b.cpp', 'GZFrame/Rizzo/png/c.cpp', 'GZFrame/Rizzo/source/A.cpp', 'game/cX/d.cpp', 'o1/std/e.cpp')]
        libs, left = mklibs.plan(s, ['lvm', 'other'], FOLDERS, {'lvm': 'png', 'e': 'stl'})
        self.assertEqual(libs, {'png': [('libs', 'lvm'), ('src', 'c')], 'Rizzo': [('src', 'A'), ('src', 'b')], 'stl': [('src', 'e')]})
        self.assertEqual(left, [('libs', 'other'), ('src', 'd')])

    def test_every_member_is_asked_for_by_its_own_symbol(self):
        out = mklibs.files({'x': [('src', 'a'), ('libs', 'a')]}, [('src', 'b')])
        self.assertEqual(out['member0.rsp'], ['/INCLUDE:__member_a', '/INCLUDE:__member_libs_a'])
        self.assertEqual(mklibs.member_args(src('GZFrame/Rizzo/a.cpp'), (FOLDERS, {})), ['-member', '__member_a'])
        self.assertEqual(mklibs.placed_args('a', ({}, {'a': 'x'})), ['-member', '__member_libs_a'])
        self.assertEqual(mklibs.member_args(src('game/cX/a.cpp'), (FOLDERS, {})), [])

    def test_long_lists_are_split(self):
        p = mklibs.parts(['x' * 50] * 5000)
        self.assertEqual(sum(map(len, p)), 5000)
        self.assertTrue(len(p) > 1 and all(sum(len(x) + 2 for x in q) <= mklibs.LIMIT for q in p))


class Refused(unittest.TestCase):
    def test_a_library_tree_without_a_library(self):
        s = [src(x) for x in ('GZFrame/Rizzo/a.cpp', 'GZFrame/New/b.cpp', 'SC4000/SC4Sim/source/c.cpp', 'game/cX/d.cpp')]
        self.assertEqual(mklibs.without_library(s, FOLDERS, {}), [s[1]])

    def test_no_table(self):
        with self.assertRaises(SystemExit):
            mklibs.table(os.path.join(layout.ROOT, 'no such file'))


class Moves(unittest.TestCase):
    def test_rows_of_libraries_only(self):
        f = {'GZFrame/Rizzo/source': 'Rizzo', 'Gimex/cmn': 'gimex'}
        rows = ['# x\n', 'source\tdirectory\n', 'src/o1/a.cpp\tGZFrame/Rizzo/source\tx\n', 'src/icl/b.c\t[gimex]/cmn\n', 'src/game/c.cpp\tSC4000/SC4Sim/source\n',
                'src/od/d.cpp\t[stlport453]\n', 'src/game/e.cpp\t\n']
        self.assertEqual(libmove.library_rows(rows, f), ['src/o1/a.cpp\tGZFrame/Rizzo/source', 'src/icl/b.c\tGimex/cmn'])
        with self.assertRaises(SystemExit):
            libmove.library_rows(['src/o1/a.cpp\tGZFrame/New/source\n'], f)


class NewSources(unittest.TestCase):
    ROWS = {'src/GZFrame/A/1.cpp': [('00001000', 'a')], 'src/GZFrame/A/2.cpp': [('00003000', 'b')],
            'src/game/cX/3.cpp': [('00005000', 'c')], 'src/GZFrame/B/4.cpp': [('00007000', 'd')]}

    def tree(self, *vas):
        return layout.tree_for_vas(vas, self.ROWS)

    def test_between_two_of_one_library(self):
        self.assertEqual(self.tree('00002000'), 'src/GZFrame/A')
        self.assertEqual(self.tree('00001800', '00002000'), 'src/GZFrame/A')

    def test_no_answer(self):
        self.assertIsNone(self.tree('00004000'))                # the other neighbour was not moved
        self.assertIsNone(self.tree('00002000', '00006000'))
        self.assertIsNone(self.tree('00000800'))
        self.assertIsNone(self.tree('00008000'))


if __name__ == '__main__':
    unittest.main()
