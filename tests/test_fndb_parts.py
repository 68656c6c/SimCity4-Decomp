"""Tests of the rule for rows inside a placed function (tools/fndb.py, inside_placed): python tests/test_fndb_parts.py [-v].
Ghidra starts rows of the ledger at exception fragments and jump targets. Such a row counts as covered when it
starts in a placed function that starts earlier and all of it is placed. Needs only committed files; with
work/reference.exe the gaps between two placed functions are checked too."""
import csv
import os
import sys
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import fndb                                                    # noqa: E402

csv.field_size_limit(10 ** 9)


class Rule(unittest.TestCase):
    def parts(self, ranges, ext, *filler):
        return {va: whole for va, (whole, label) in fndb.inside_placed(sorted(ranges), ext, *filler).items()}

    def test_wholly_inside(self):
        self.assertEqual(self.parts([(0x100, 0x80, 'f')], {0x100: 0x20, 0x120: 0x20, 0x140: 0x40}), {0x120: 0x100, 0x140: 0x100})

    def test_only_touching_is_not_inside(self):
        f = [(0x100, 0x80, 'f')]
        self.assertEqual(self.parts(f, {0x170: 0x11}), {})     # reaches one byte past the end
        self.assertEqual(self.parts(f, {0x180: 0x10}), {})     # starts at the end
        self.assertEqual(self.parts(f, {0xF0: 0x20}), {})      # starts before it

    def test_placed_and_empty_rows_are_no_parts(self):
        self.assertEqual(self.parts([(0x100, 0x80, 'f'), (0x140, 0x10, 'g')], {0x140: 0x10, 0x150: 0}), {})

    def test_runs_on_into_the_next_function(self):
        f = [(0x100, 0x20, '_f  a.obj'), (0x120, 0x20, '_g')]
        self.assertEqual(fndb.inside_placed(f, {0x110: 0x20}), {0x110: (0x100, '_f a.obj + _g')})
        self.assertEqual(self.parts(f, {0x110: 0x31}), {})     # one byte after the second is not placed

    def test_gap_with_padding_only(self):
        f = [(0x100, 0x14, 'f'), (0x120, 0x20, 'g')]
        text = bytearray(b'\xcc' * 0x100)
        filler = fndb.is_fill((0x100, 0x100, text))
        self.assertEqual(self.parts(f, {0x110: 0x20}, filler), {0x110: 0x100})
        self.assertEqual(self.parts(f, {0x110: 0x20}), {})     # (the bytes are not known)
        text[0x14:0x1A] = bytes.fromhex('b801000000c3')        # mov eax, 1; ret
        self.assertEqual(self.parts(f, {0x110: 0x20}, fndb.is_fill((0x100, 0x100, text))), {})
        text[0x14:0x20] = b'\xcc' * 11 + b'\xc3'               # a lone ret
        self.assertEqual(self.parts(f, {0x110: 0x20}, fndb.is_fill((0x100, 0x100, text))), {})

    def test_gap_beyond_the_boundary(self):
        filler = fndb.is_fill((0x100, 0x100, b'\xcc' * 0x100))
        self.assertEqual(self.parts([(0x100, 0x14, 'f'), (0x130, 0x20, 'g')], {0x110: 0x30}, filler), {})

    def test_fill_instructions(self):
        filler = lambda h: fndb.is_fill((0, 0, bytes.fromhex(h)))(0, len(h) // 2)
        for h in ('', 'cccc', '9090', '0000', '8bff', '8d4900', '8d642400', '8da42400000000', '8d9b00000000', '8d742600', '8d49008bffcc'):
            self.assertTrue(filler(h), h)
        for h in ('c3', '33c0c3', '8d4904', '8d49', '8bc1', 'cccccce9', '8da42404000000', '0501000000'):
            self.assertFalse(filler(h), h)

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
        cls.ranges = fndb.placed_text()
        exe = os.path.join(ROOT, 'work', 'reference.exe')
        cls.filler = staticmethod(fndb.is_fill(fndb.load_pe(exe)['.text']) if os.path.exists(exe) else lambda a, b: True)
        cls.parts = fndb.inside_placed(cls.ranges, cls.size, cls.filler)

    def test_no_byte_counts_twice(self):
        # a parent row must end where its first part starts, or the figures count the part's bytes twice
        vas = sorted(self.size)
        self.assertEqual(['%08X' % a for a, b in zip(vas, vas[1:]) if a + self.size[a] > b], [])

    def test_placed_functions_inside_a_part_have_no_row_that_counts(self):
        # a part may run over the start of the next placed function: that one must have no bytes in another row
        starts = {va for va, sz, label in self.ranges}
        over = {va: [s for s in range(va + 1, va + self.size[va]) if s in starts] for va in self.parts}
        self.assertTrue(any(over.values()))
        self.assertEqual(['%08X' % s for inner in over.values() for s in inner if self.size.get(s)], [])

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
