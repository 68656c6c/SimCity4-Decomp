"""Tests of the rule for rows inside a placed function (tools/fndb.py, inside_placed): python tests/test_fndb_parts.py [-v].
Ghidra starts rows of the ledger at exception fragments and jump targets. Such a row counts as covered when all
of it lies in a placed function that starts earlier. Needs only committed files."""
import csv
import os
import sys
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import fndb                                                    # noqa: E402

csv.field_size_limit(10 ** 9)


class Rule(unittest.TestCase):
    def parts(self, ranges, ext):
        return {va: whole for va, (whole, label) in fndb.inside_placed(sorted(ranges), ext).items()}

    def test_wholly_inside(self):
        self.assertEqual(self.parts([(0x100, 0x80, 'f')], {0x100: 0x20, 0x120: 0x20, 0x140: 0x40}), {0x120: 0x100, 0x140: 0x100})

    def test_only_touching_is_not_inside(self):
        f = [(0x100, 0x80, 'f')]
        self.assertEqual(self.parts(f, {0x170: 0x11}), {})     # reaches one byte past the end
        self.assertEqual(self.parts(f, {0x180: 0x10}), {})     # starts at the end
        self.assertEqual(self.parts(f, {0xF0: 0x20}), {})      # starts before it

    def test_placed_and_empty_rows_are_no_parts(self):
        self.assertEqual(self.parts([(0x100, 0x80, 'f'), (0x140, 0x10, 'g')], {0x140: 0x10, 0x150: 0}), {})

    def test_two_neighbours_do_not_add_up(self):
        self.assertEqual(self.parts([(0x100, 0x20, 'f'), (0x120, 0x20, 'g')], {0x110: 0x20}), {})

    def test_longer_range_that_started_earlier(self):
        self.assertEqual(self.parts([(0x100, 0x80, 'f'), (0x110, 0x10, 'g')], {0x140: 0x10}), {0x140: 0x100})

    def test_label(self):
        self.assertEqual(fndb.inside_placed([(0x100, 0x80, '_f   src/a.cpp')], {0x120: 4}), {0x120: (0x100, '_f src/a.cpp')})


class Ledger(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with open(os.path.join(ROOT, 'work', 'fndb.tsv'), encoding='utf-8', errors='replace', newline='') as f:
            cls.rows = {int(r['va'], 16): r for r in csv.DictReader(f, delimiter='\t')}
        cls.size = {va: int(r['size'] or 0) for va, r in cls.rows.items()}
        cls.parts = fndb.inside_placed(fndb.placed_text(), cls.size)

    def test_no_byte_counts_twice(self):
        # a parent row must end where its first part starts, or the figures count the part's bytes twice
        vas = sorted(self.size)
        self.assertEqual(['%08X' % a for a, b in zip(vas, vas[1:]) if a + self.size[a] > b], [])

    def test_parts_are_covered_and_name_their_function(self):
        self.assertGreater(len(self.parts), 300)
        for va, (whole, label) in self.parts.items():
            self.assertEqual(self.rows[va]['status'], 'covered', '%08X' % va)
            self.assertIn('%s%08X' % (fndb.PART, whole), self.rows[va]['notes'], '%08X' % va)

    def test_notes_only_on_parts(self):
        wrong = ['%08X' % va for va, r in self.rows.items() if fndb.PART in r['notes'] and va not in self.parts]
        self.assertEqual(wrong, [])


if __name__ == '__main__':
    unittest.main()
