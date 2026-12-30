"""Tests of tools/tried.py (note classes, the stop rule, the packet digest). `python tests/test_tried.py`"""
import os
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import tried as T  # noqa: E402

# notes taken from work/fndb.tsv, shortened
GAIN = 'b128 cp: 0.295 -> 0.104. Clean bodies of the integrated GetCrossSections above the caller. Left: only the table ' \
       'entry pointer, which the original keeps in its slot (esp+0x10). No change: inline getters on the entry.'
STAYS = 'b130 th: 0.104 stays; read fresh, no wrong fact found. Symbol count 1 to 24: no effect at all.'
FIX = 'best draft is wrong code (best draft is __stdcall but the original is __cdecl); correct version: dec/sub1_004C92A0_nm.cpp'
SKIP = 'gm1749: skip - x87 st0 live across cdecl call 0x4c4160 (LTCG-like, RULES skip)'
FACT = 'written as copy_backward on a real element type (4 chars, 9 dwords, vector at +0x28) in place of the draft.'


class Classify(unittest.TestCase):
    def cls(self, text):
        return T.classify(text)[0]

    def test_classes(self):
        self.assertEqual(self.cls(GAIN), 'gain')
        self.assertEqual(self.cls(STAYS), 'nogain')
        self.assertEqual(self.cls(FIX), 'fix')
        self.assertEqual(self.cls(SKIP), 'skip')
        self.assertEqual(self.cls(FACT), 'other')
        self.assertEqual(self.cls('Read, not rewritten: three inline cpuid/rdtsc loops, cannot match without inline asm.'), 'skip')

    def test_gain_forms(self):
        self.assertEqual(self.cls('rel 0.005 (was 0.028), 1353 of 1353 B, 4 rows.'), 'gain')
        self.assertEqual(self.cls('rel 0.095 (54 rows), from 0.148. What worked: row * matrix as a loop.'), 'gain')
        self.assertEqual(self.cls('b128 agentdo: 18 -> 6 lines (rel 0.005): the junction fields are SC4Percentage.'), 'gain')
        self.assertEqual(self.cls('shape 0.061 -> 0.026, same size'), 'gain')

    def test_gain_written_with_to_or_with_a_bracket_before_the_arrow(self):
        self.assertEqual(self.cls('0.089 to 0.051 with one guard'), 'gain')
        self.assertEqual(self.cls('b130 it: 0.051 to 0.043 (26 rows).'), 'gain')
        self.assertEqual(self.cls('.119 (16 rows) -> 7 rows with a PixelFormat descriptor'), 'gain')
        self.assertEqual(self.cls('0.119 (16 rows) -> 0.052 (7 rows) with a descriptor'), 'gain')
        self.assertEqual(T.gains('.119 (16 rows) -> 7 rows with a descriptor')[0][:3], (16, 7, 'rows'))
        self.assertEqual(T.gains('b130 it: 0.051 to 0.043 (26 rows).')[0][:3], (0.051, 0.043, 'rel'))
        # the stop rule: one attempt after such a gain does not park
        self.assertIsNone(T.verdict(notes(SKIP, STAYS, '.119 (16 rows) -> 7 rows with a descriptor', STAYS))[0])

    def test_a_figure_that_went_up_or_is_a_range_is_no_gain(self):
        self.assertEqual(self.cls('with cdecl the value stays live: 0.101 -> 0.296 as a bug fix of the convention'), 'nogain')
        self.assertEqual(self.cls('renames registers across the whole function (rel 0.12-0.36); all 36 orders worse'), 'nogain')
        self.assertEqual(self.cls('the variants give 0.33-0.48, the record is another text'), 'other')
        self.assertEqual(self.cls('the variants give 0.33 to 0.48, the record is another text'), 'other')
        self.assertEqual(self.cls('0.051 to 0.089 with the guard removed'), 'other')
        self.assertEqual(self.cls('.052 (7 rows) -> 16 rows with the descriptor as a parameter'), 'other')
        self.assertEqual(self.cls('struct groups (the lever that took 005140A0 from 0.043 to 0.007) do nothing here: all 0.041'), 'other')
        self.assertEqual(self.cls('case 4 alone gives 17 rows less but the register-free comparison is worse (0.981 to 0.954)'),
                         'nogain')
        self.assertEqual(self.cls('Symbol count 1 to 24, 16 to 7 copies of the class: the text is the same one'), 'other')

    def test_gain_taken_back(self):
        # a strong phrase before the first figure
        self.assertEqual(self.cls('b130 pc: no gain (0.227 stays). New fact: 207 -> 171 rows, but the size is computed late'), 'nogain')
        # rows of one variant, and the note says it was not filed
        self.assertEqual(self.cls('batch130 scan: 220 -> 116 rows when the last loop reuses the variable. Held, not filed: no evidence.'), 'nogain')
        self.assertEqual(self.cls('ternaries give 144 -> 41 lines, but this is a false gain: they compile to sete'), 'nogain')
        self.assertEqual(self.cls('0.3 -> 0.2 with a dead read, not filed: dishonest'), 'nogain')

    def test_a_filed_gain_stays_a_gain_when_a_later_variant_was_not_filed(self):
        self.assertEqual(self.cls('0.019 -> 0.013 (18 -> 12 rows): threshold by const reference. ' + 'x' * 200 +
                                  ' A further form (0.002) NOT FILED: the twin has helpers.'), 'gain')

    def test_kinds_come_from_what_is_left(self):
        self.assertEqual(T.classify(GAIN)[1], ['frame'])
        self.assertEqual(T.classify('Left: this/manager in edi/esi swapped')[1], ['register'])
        self.assertEqual(T.classify(SKIP)[1], ['convention', 'x87'])
        self.assertEqual(T.classify('cl still tail-merges after the list branch')[1], ['tail-merge'])
        self.assertEqual(T.classify(FIX)[1], [])


class Split(unittest.TestCase):
    def test_dates_authors_and_a_bar_inside_a_note(self):
        rows = T.split('2026-12-01 ann: masks (a | b) tried | 0xff): no change | 2026-12-02 best draft is wrong code (x); '
                       'correct version: dec/a.cpp')
        self.assertEqual(rows[0], ('2026-12-01', 'ann', 'masks (a | b) tried | 0xff): no change'))
        self.assertEqual(rows[1][:2], ('2026-12-02', ''))
        self.assertEqual(T.split(''), [])
        # a note of work/fndb.tsv with an "or" between two masks: the separator counts only before a date
        rows = T.split('2026-12-14 ploppable-llama: Tried the matched Conv form (& 0xfffff800, | 0xffff0000), with/without '
                       'the or: all 0.071 identical. | 2026-12-16 ploppable-llama: fam3: worse')
        self.assertEqual(len(rows), 2)
        self.assertIn('(& 0xfffff800, | 0xffff0000), with/without', rows[0][2])
        self.assertEqual(T.split('old | older | 2026-12-01 a: x | y'), [('', '', 'old | older'), ('2026-12-01', 'a', 'x | y')])
        self.assertEqual(T.split('old undated note'), [('', '', 'old undated note')])

    def test_pending_notes(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'submissions', 'notes'))
            with open(os.path.join(d, 'submissions', 'notes', '00401000_20261230120000.txt'), 'w') as f:
                f.write('00401000\tann\tno gain, 5 variants\n')
            self.assertEqual(T.pending('00401000', d), [('2026-12-30', 'ann', 'no gain, 5 variants')])
            self.assertEqual(T.pending('00402000', d), [])


def notes(*texts):
    return [('2026-12-%02d' % (i + 1), 'w', t) for i, t in enumerate(texts)]


class StopRule(unittest.TestCase):
    def test_three_notes_without_a_gain(self):
        self.assertEqual(T.verdict(notes(STAYS, STAYS, STAYS))[0], 'no gain')
        self.assertIsNone(T.verdict(notes(STAYS, STAYS))[0])

    def test_a_gain_opens_a_new_window(self):
        self.assertIsNone(T.verdict(notes(STAYS, STAYS, STAYS, GAIN))[0])
        self.assertIsNone(T.verdict(notes(STAYS, STAYS, STAYS, GAIN, STAYS, STAYS))[0])
        self.assertEqual(T.verdict(notes(GAIN, STAYS, FACT, STAYS, STAYS))[0], 'no gain')

    def test_fix_notes_facts_and_bare_skips_do_not_count(self):
        self.assertIsNone(T.verdict(notes(STAYS, FIX, FIX, STAYS, FACT, 'Skipped (budget).'))[0])
        self.assertEqual(T.verdict(notes(STAYS, STAYS, SKIP))[0], 'no gain')     # a skip that names the blocker

    def test_the_same_residue_in_three_notes(self):
        reg = 'Left: this/manager in edi/esi swapped.'
        self.assertEqual(T.verdict(notes('0.3 -> 0.2. ' + reg, 'no change. ' + reg, 'still 0.2. ' + reg, 'stays. ' + reg))[0],
                         'residue register')
        # two failed attempts after a gain are not enough, whatever they name (as for "no gain")
        self.assertIsNone(T.verdict(notes('0.3 -> 0.2. ' + reg, 'no change. ' + reg, 'still 0.2. ' + reg))[0])
        # named three times, but only one of the notes is a failed attempt
        self.assertIsNone(T.verdict(notes('0.3 -> 0.2. ' + reg, 'fact: x. ' + reg, 'still 0.2. ' + reg))[0])
        # three failed attempts of which only two name the residue
        self.assertEqual(T.verdict(notes('no change. ' + reg, 'still 0.2. ' + reg, 'no gain'))[0], 'no gain')
        # three failed attempts with three different residues are still three notes without a gain
        self.assertEqual(T.verdict(notes('no gain. Left: sum order', 'no gain. Left: frame 0x40', 'no gain'))[0], 'no gain')

    def test_undated_notes_never_count(self):
        self.assertIsNone(T.verdict([('', '', STAYS)] * 5)[0])

    def test_parked_map_and_pending_notes(self):
        tr = ' | '.join('%s w: %s' % (d, t) for d, _, t in notes(STAYS, STAYS))
        db = {'00401000': {'va': '00401000', 'status': 'near', 'kind': 'code', 'tried': tr},
              '00402000': {'va': '00402000', 'status': 'covered', 'kind': 'code', 'tried': tr + ' | 2026-12-09 w: ' + STAYS},
              '00403000': {'va': '00403000', 'status': 'draft', 'kind': 'code', 'tried': ''}}
        with tempfile.TemporaryDirectory() as d:
            self.assertEqual(T.parked_map(db, d), {})
            os.makedirs(os.path.join(d, 'submissions', 'notes'))
            with open(os.path.join(d, 'submissions', 'notes', '00401000_20261230120000.txt'), 'w') as f:
                f.write('00401000\tann\tno gain, 5 variants\n')
            self.assertEqual(T.parked_map(db, d), {'00401000': 'no gain'})


class Digest(unittest.TestCase):
    def test_parts(self):
        d = T.digest(notes(FIX, STAYS, GAIN, 'no gain over 0.104. Worse: flat = false after the edge count. Left: the '
                                             'pointer stays in ebx.'))
        text = '\n'.join(d)
        self.assertIn('digest of 4 notes', d[0])
        self.assertIn('1 gain, 2 nogain, 1 fix', d[0])
        self.assertIn('best so far: rel 0.104 (from 0.295), 2026-12-03 w: b128 cp: 0.295 -> 0.104.', text)
        self.assertIn('left (2026-12-04 w): the pointer stays in ebx.', text)
        self.assertIn('an older draft was wrong code: best draft is __stdcall but the original is __cdecl (correct: '
                      'dec/sub1_004C92A0_nm.cpp)', text)
        self.assertIn('x 2026-12-04 w: Worse: flat = false after the edge count.', text)
        self.assertIn('x 2026-12-02 w: Symbol count 1 to 24: no effect at all.', text)
        self.assertLess(text.index('2026-12-04 w: Worse'), text.index('2026-12-02 w: Symbol'))      # newest first

    def test_a_skipped_note_establishes_nothing(self):
        skip = 'batch51 agentG: read only; h (edi) load before operator new is a scheduling choice, no new lever beyond the ' \
               'earlier tries. The holder must be the parent entry.'
        self.assertEqual(T.classify(skip)[0], 'skip')
        d = T.digest(notes(skip, 'The holder is a cSC4Entry, confirmed in 00474A50.'))
        est = d[d.index('  established (newest first):') + 1:]
        self.assertEqual(len(est), 1)
        self.assertIn('The holder is a cSC4Entry', est[0])
        self.assertNotIn('read only', '\n'.join(d))

    def test_a_ruled_out_line_names_what_was_ruled_out(self):
        d = '\n'.join(T.digest(notes('Stays 2 rows. Scan: the list pointer through a reference does not help.',
                                     'Stays at 7 rows (.052). No gain over 0.104. Still 0.052, all the same.',
                                     'No effect: global or class operator new.')))
        self.assertNotIn('Stays 2 rows', d)
        self.assertNotIn('Stays at 7 rows', d)
        self.assertNotIn('No gain over', d)
        self.assertNotIn('Still 0.052', d)
        self.assertIn('x 2026-12-01 w: Scan: the list pointer through a reference does not help.', d)
        self.assertIn('x 2026-12-03 w: No effect: global or class operator new.', d)
        self.assertNotIn('established', d)

    def test_shape_is_not_the_best_rel_and_empty(self):
        d = '\n'.join(T.digest(notes('0.336 -> 0.231 (shape 0.061 -> 0.026, same size): the switch as an inline member.')))
        self.assertIn('best so far: rel 0.231 (from 0.336)', d)
        self.assertEqual(T.digest([]), [])

    def test_same_input_same_output_and_bounded(self):
        ns = notes(*([GAIN, STAYS, FACT] * 20))
        self.assertEqual(T.digest(ns), T.digest(ns))
        self.assertLessEqual(len(T.digest(ns)), 3 + 1 + 8 + 1 + 10)


@unittest.skipUnless(os.path.exists(os.path.join(ROOT, 'work', 'fndb.tsv')), 'no work/fndb.tsv')
class RealNotes(unittest.TestCase):
    def test_every_open_function_gets_a_verdict_and_a_digest(self):
        db = T.load()
        op = [r for r in db.values() if r.get('status') in T.OPEN]
        pm = T.parked_map(db)
        self.assertTrue(set(pm) <= {r['va'].upper().zfill(8) for r in op})
        for r in op:
            ns = T.notes_of(r)
            why, rows = T.verdict(ns)
            self.assertEqual(len(rows), len(ns))
            if why:
                self.assertGreaterEqual(sum(1 for x in rows if x[0]), T.PARK_AT)
            self.assertEqual(bool(T.digest(ns)), bool(ns))


if __name__ == '__main__':
    unittest.main()
