"""Tests of tools/name_evidence.py: python tests/test_name_evidence.py [-v]. Small made-up claims, no game files, a second."""
import collections
import contextlib
import io
import json
import os
import sys
import tempfile
import types
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import name_evidence                                                      # noqa: E402
from nameproof import choices, model, records, sources                     # noqa: E402

VA = '00401000'
FOO, BAR = ('cFoo', 'Init'), ('cFoo', 'Shutdown')


def data(claims, slots=(), pops=None, args=None, header=None):
    d = sources.Data()
    d.claims, d.slots = {VA: [(n, g, k, '::'.join(n), '') for n, g, k in claims]}, {VA: list(slots)} if slots else {}
    d.size, d.tables, d.base, d.refuted = {VA: (10, 'game')}, {}, {}, {}
    d.pops, d.args, d.header, d.mac64 = {VA: {pops}} if pops is not None else {}, args or {}, {}, {}
    d.places, d.above, d.exe = collections.defaultdict(set), {}, True
    for (i, s), (m, n) in (header or {}).items():
        d.header[i, s] = m, '', n
        d.places[i, m].add(s)
    m = model.Model(d)
    m.rates = {'both Mac pairings': (.98, 400, 100, 96, 100), 'archive pair': (.96, 400, 100, 94, 99), 'similar body': (.95, 20, 5, 90, 99)}
    return m


class Names(unittest.TestCase):
    def test_spellings(self):
        for text, want in {'?Init@cFoo@@QAE_NXZ': ('cFoo', 'Init'), 'cFoo::Init(long, void**) const': ('cFoo', 'Init'), '??0cFoo@@QAE@XZ': ('cFoo', '='),
                           '??_GcFoo@@UAEPAXI@Z': ('cFoo', '~'), 'cFoo::~cFoo()': ('cFoo', '~'), '__ZThn4_N4cFoo4InitEv': ('cFoo', 'Init'),
                           '?size@?$vector@H@_STL@@QBEIXZ': ('vector', 'size'), '(anonymous_namespace)::Line': ('anon', 'Line'), 'cFoo::operator<<(int)': ('cFoo', 'operatorLTLT')}.items():
            self.assertEqual(sources.split(text), want, text)
        self.assertEqual([sources.undecorate(x) for x in ('_luaL_ref', '_WinMain@16')], ['luaL_ref', 'WinMain'])

    def test_corrected_rows_keep_what_the_archive_said(self):
        self.assertEqual(sources.was({'fix': 'gzcom; was cFoo::Init()'}), 'cFoo::Init()')
        self.assertEqual(sources.was({'fix': 'order; was blank'}), '')
        self.assertEqual(sources.was({}), '')


class Show(unittest.TestCase):
    def app(self):
        d = types.SimpleNamespace(size={VA: (10, 'game'), '00402000': (10, 'game')}, claims={}, ours={}, offset={'T8': 8},
                                  tables={VA: [('T8', 'cFoo', 3, set())], '00402000': [('T8', 'cFoo', 4, set()), ('T0', 'cFoo', 4, set())]})
        a = name_evidence.App.__new__(name_evidence.App)
        a.d, a.said, a.candidates = d, {}, lambda va: []
        a.m = types.SimpleNamespace(state=lambda va, cs: 'nothing')
        a.choices, a.classes = lambda: ({}, {}), dict
        return a

    def show(self, *words):
        with contextlib.redirect_stdout(io.StringIO()) as o, contextlib.redirect_stderr(io.StringIO()) as e:
            rc = name_evidence.show(self.app(), types.SimpleNamespace(words=list(words), limit=None, json=False))
        return rc, o.getvalue(), e.getvalue()

    def test_every_symbol_of_the_line(self):
        rc, out, _ = self.show(VA, '00402000')
        self.assertEqual((rc, 'fn:' + VA in out, 'fn:00402000' in out), (0, True, True))
        rc, out, err = self.show(VA, '00403000')
        self.assertEqual((rc, 'fn:' + VA in out, '00403000' in err), (1, True, True))

    def test_interface_part(self):
        self.assertIn('part at +8 of cFoo (table T8)', self.show(VA)[1])
        self.assertNotIn('part at', self.show('00402000')[1])                              # also in a table of the object itself


class Grades(unittest.TestCase):
    def test_two_pairings_beat_one(self):
        m = data([(FOO, 'A', 'anchor'), (FOO, 'W', 'fp')])
        self.assertEqual(m.situation(VA, FOO), 'both Mac pairings')
        self.assertEqual(m.candidates(VA)[0]['grade'], 'certain')
        self.assertEqual(data([(FOO, 'A', 'anchor')]).candidates(VA)[0]['grade'], 'likely')

    def test_too_few_cases_give_no_percentage(self):
        self.assertEqual(data([]).grade('similar body')[:2], ('open', None))

    def test_arguments(self):
        c = [(FOO, 'A', 'anchor'), (FOO, 'W', 'fp')]
        self.assertEqual(data(c, pops=0, args={FOO: {8}}).candidates(VA)[0]['grade'], 'doubtful')
        self.assertEqual(data(c, pops=12, args={FOO: {8}}).candidates(VA)[0]['grade'], 'open')       # maybe a returned struct
        self.assertEqual(data(c, pops=8, args={FOO: {8}}).candidates(VA)[0]['grade'], 'certain')

    def test_shifted_row_the_header_wins(self):
        m = data([(BAR, 'A', 'anchor'), (FOO, 'G', 'header')], [('00A00000', 3, 'cFoo', 'cIFoo::Init')], header={('cIFoo', 3): ('Init', 0), ('cIFoo', 4): ('Shutdown', 0)})
        cs = m.candidates(VA)
        self.assertEqual((cs[0]['name'][1], cs[0]['grade'], cs[1]['grade']), ('Init', 'likely', 'doubtful'))
        self.assertEqual(m.state(VA, cs), 'original')

    def test_a_corrected_table_row(self):
        def grade(*claims):
            m = data(claims)
            m.d.refuted = {VA: {FOO[1]}}
            c = m.candidates(VA)[0]
            return c['grade'], c['situation'], m.situation(VA, FOO, 'W')
        m = data([(FOO, 'A', 'anchor')])
        self.assertEqual(m.candidates(VA)[0]['situation'], 'archive pair')
        self.assertEqual(grade((FOO, 'A', 'anchor')), ('doubtful', 'archive pair, corrected since', 'archive pair'))
        self.assertEqual(grade((FOO, 'A', 'anchor'), (FOO, 'W', 'string'))[1], 'unique text or constant')

    def test_one_body_for_two_methods(self):
        def state(*rows, base={}, above={}, size=10, name=FOO):
            m = data([(name, 'A', 'anchor'), (name, 'W', 'fp')])
            m.d.tables, m.d.base, m.d.above, m.d.size = {VA: [('00A00000', 'cFoo', 5, {name[1]})] + list(rows)}, base, above, {VA: (size, 'game')}
            return m.state(VA, m.candidates(VA))
        T = '00A10000'
        self.assertEqual(state(), 'original')
        self.assertEqual(state((T, 'cBar', 5, {'Init'})), 'original')                      # the same method of another class
        self.assertEqual(state((T, 'cBar', 5, {'Reset'})), 'shared')
        self.assertEqual(state((T, 'cBar', 7, set())), 'shared')                           # not known, but another slot
        self.assertEqual(state((T, 'cBar', 5, set())), 'original')
        self.assertEqual(state((T, 'cBar', 7, set()), size=100), 'original')
        self.assertEqual(state((T, 'cBar', 7, {'Reset'}), size=100), 'shared')
        self.assertEqual(state((T, 'cBar', 7, {'Reset'}), above={'cFoo': {'cBar'}}), 'original')
        self.assertEqual(state((T, 'Class_00A10000', 7, set())), 'shared')
        self.assertEqual(state((T, 'Class_00A10000', 7, set()), base={T: '00A20000', '00A00000': '00A20000'}), 'shared')        # a sibling
        for base in ({'00A00000': T}, {T: '00A00000'}):                                    # base, descendant
            self.assertEqual(state((T, 'Class_00A10000', 7, set()), base=base), 'original')
        self.assertEqual(state((T, 'Class_00A10000', 7, set()), name=('cFoo', 'AddRef')), 'original')
        self.assertEqual(state((T, 'cBar', 7, {'IsEqual'}), name=('cFoo', 'Release')), 'shared')

    def test_the_64_bit_mac_edition(self):
        def best(*claims, args=None, plain=False, **k):
            m = data(claims, **k)
            m.rates.update({'64-bit Mac pair': (.95, 80, 24, 90, 99), 'another Mac pairing and 64-bit Mac pair': (.99, 265, 66, 99, 100)})
            m.d.mac64 = {VA: args}
            m.d.slots = {} if plain else {VA: [('00A00000', 3, 'cFoo', '')]}
            c = m.candidates(VA)
            return c[0]['name'], c[0]['situation'], c[0]['grade'], m.state(VA, c)
        A, W, NEW, OLD = (FOO, 'A', 'anchor'), (FOO, 'W', 'fp'), ('cFoo', '='), ('cBar', '=')
        self.assertEqual(best((FOO, 'M', 'code'))[1:3], ('64-bit Mac pair', 'likely'))
        self.assertEqual(best((FOO, 'M', 'position'))[2], 'open')
        self.assertEqual(best((FOO, 'M', 'code'), plain=True)[1:], ('plain function, 64-bit Mac pair', 'estimated', 'estimated'))   # nothing can judge it
        self.assertEqual(best((BAR, 'W', 'fp'), (FOO, 'M', 'code'), plain=True)[2], 'estimated')
        self.assertEqual(best((FOO, 'W', 'fp'), (FOO, 'M', 'code'), plain=True)[2], 'certain')
        old, later = ('', 'ToUint32'), ('', 'ToUintPtr')                                     # renamed for the 64-bit program
        self.assertEqual(best((old, 'W', 'string'), (later, 'M', 'code'), plain=True)[:2], (old, 'unique text or constant'))
        self.assertEqual(best(W, (FOO, 'M', 'code'))[1:3], ('another Mac pairing and 64-bit Mac pair', 'certain'))
        self.assertEqual(best(W, (FOO, 'M', 'position'))[1], best(W)[1])                    # position proves nothing
        self.assertEqual(best((FOO, 'W', 'string'), (FOO, 'M', 'code'))[1], 'unique text or constant')      # the same text, one vote
        self.assertEqual(best(A, W, (FOO, 'M', 'code')), best(A, W))                         # one Mac port: no more than two pairings are worth
        self.assertEqual(best(A, W, (BAR, 'M', 'code'))[3], 'disputed')
        self.assertEqual(best(A, (BAR, 'M', 'position'))[:2], (FOO, 'archive pair'))
        self.assertEqual(best(W, (BAR, 'M', 'code'))[:3], (BAR, '64-bit Mac pair, another weak Mac pairing disagrees', 'likely'))
        self.assertEqual(best((OLD, 'W', 'fp'), (NEW, 'M', 'code'))[0], NEW)                 # constructors of two classes do not agree
        # its own symbol says which overload it is
        self.assertEqual(best((FOO, 'M', 'code'), args=8, pops=8)[1], '64-bit Mac pair')
        self.assertEqual(best((FOO, 'M', 'code'), args=4, pops=8)[1], 'pops 4 bytes more than the arguments')
        self.assertEqual(best((FOO, 'M', 'code'), args=8, pops=0, plain=True)[1], 'plain function, 64-bit Mac pair')     # a plain function: its caller pops
        self.assertEqual(best(A, (BAR, 'M', 'code'), args=4, pops=8)[:2], (FOO, 'archive pair'))             # wrong itself, no objection

    def test_the_second_64_bit_mac_table(self):
        def best(*claims, args=None, plain=False, **k):
            m = data(claims, **k)
            m.d.mac64 = {VA: args}
            m.d.slots = {} if plain else {VA: [('00A00000', 3, 'cFoo', '')]}
            c = m.candidates(VA)
            return c[0]['name'], c[0]['situation'], c[0]['grade'], m.state(VA, c)
        for kind, usual, plain in ('sure', 'certain', 'estimated'), ('likely', 'likely', 'estimated'), ('candidate', 'open', 'open'):      # as good as its class was measured
            self.assertEqual(best((FOO, 'M', kind))[1:3], ('second 64-bit table, ' + kind, usual))
            self.assertEqual(best((FOO, 'M', kind), plain=True)[1:3], ('plain function, second 64-bit table, ' + kind, plain))
        A, W = (FOO, 'A', 'anchor'), (FOO, 'W', 'fp')
        self.assertEqual(best(A, W, (FOO, 'M', 'likely')), best(A, W))                      # the same Mac port: the better one counts
        self.assertEqual(best(W, (FOO, 'M', 'likely'))[1:3], ('second 64-bit table, likely', 'likely'))
        self.assertEqual(best(W, (FOO, 'M', 'candidate'))[2], 'open')
        self.assertEqual(best((BAR, 'W', 'fp'), (FOO, 'M', 'sure'))[2], 'open')              # not measured with a rival
        self.assertEqual(best(A, (BAR, 'M', 'sure'))[:2], (FOO, 'archive pair'))
        self.assertEqual(best((FOO, 'M', 'sure'), args=4, pops=12)[1:3], ('arguments do not fit', 'doubtful'))
        for kind in 'code', 'sure', 'likely':                                                # one setting for ordinary functions of both tables
            m = data([(FOO, 'M', kind)])
            m.rates['64-bit Mac pair'] = (.95, 80, 24, 90, 99)
            self.assertEqual(m.state(VA, m.candidates(VA)), 'estimated')
            m.ordinary = True
            self.assertEqual((m.state(VA, m.candidates(VA)), m.candidates(VA)[0]['grade']), ('original', 'likely'))
        self.assertFalse(name_evidence.ORDINARY_MAC_PAIR_IS_ENOUGH)
        m = data([(FOO, 'M', 'sure'), (FOO, 'B', 'bytes')])                                  # not used for measuring the other kinds
        self.assertEqual(model.cases(m), [])

    def test_the_64_bit_mac_table(self):
        known = {r['va'] for r in sources.table('work/fndb.tsv')}
        clues = {'file', 'slot', 'text', 'constant', 'calls', 'callers', 'virtual calls', 'variable', 'reason'}
        rows, second = list(sources.table('names/mac64_pairs.tsv')), list(sources.table('names/mac64_pairs_2.tsv'))
        self.assertEqual(len({r['va'] for r in rows + second}), len(rows + second))
        for r in second:
            self.assertIn(r['va'], known)
            self.assertTrue(sources.split(r['mac_name'])[1] and r['class'] in model.SECOND, r)
            self.assertLessEqual(set(r['clues'].split(',')), clues | {''})
        self.assertEqual(len({r['va'] for r in rows}), len(rows))
        plain = [r for r in rows if sources.split(r['mac_name'])[1] not in ('~', '=')]       # those have several symbols with one name
        self.assertEqual(len({(r['mac_name'], r['source_file']) for r in plain}), len(plain))
        for r in rows:
            self.assertIn(r['va'], known)
            self.assertEqual(list(r), ['va', 'mac_name', 'source_file', 'score', 'clues', 'fix'])
            self.assertTrue(sources.split(r['mac_name'])[1] and (r['score'].isdigit() or r['fix']), r)
            self.assertRegex(r['source_file'], r'(?i)^[\w /.+-]+\.(cpp|c)$')
            self.assertLessEqual(set(r['clues'].split(',')), clues)

    def test_estimated_is_kept_apart(self):
        m = data([(FOO, 'W', 'fp')])
        m.neighbours = lambda va, cls: True
        cs = m.candidates(VA)
        self.assertEqual((cs[0]['grade'], m.state(VA, cs)), ('estimated', 'estimated'))
        self.assertNotIn('estimated', model.AVAILABLE)

    def test_every_situation_has_a_grade(self):
        for t, (g, why) in model.NOTE.items():
            self.assertIn(g, model.GRADES, t)
            self.assertTrue(why)
        self.assertGreater(len(model.measured()), 10)


def said(op, name, **k):
    return dict({'op': op, 's': 'fn:' + VA, 'name': '::'.join(name), 'why': 'it fits', 'read': 'h', 'cites': 'the call'}, **k)


class Readers(unittest.TestCase):
    def test_a_proposal_is_never_an_original_name(self):
        many = [said('propose', FOO)] + [said('support', FOO) for _ in range(9)]
        m = data([])
        cs = m.candidates(VA, many)
        self.assertEqual((cs[0]['grade'], m.state(VA, cs)), ('described', 'described'))

    def test_a_description_does_not_outrank_an_original_name(self):
        cs = data([(FOO, 'A', 'anchor')]).candidates(VA, [said('propose', ('cFoo', 'CreateEverything'))] * 5)
        self.assertEqual(cs[0]['name'], FOO)

    def test_many_votes_count_once(self):
        m = data([(FOO, 'A', 'anchor')])
        self.assertEqual(m.candidates(VA, [said('support', FOO)])[0]['rate'], m.candidates(VA, [said('support', FOO)] * 9)[0]['rate'])

    def test_a_poor_description_is_no_objection(self):
        m = data([(FOO, 'A', 'anchor')])
        rate = m.candidates(VA)[0]['rate']
        self.assertEqual(m.candidates(VA, [said('dispute', FOO)])[0]['rate'], rate)
        self.assertLess(m.candidates(VA, [said('dispute', FOO, hard='opposite')])[0]['rate'], rate)

    def test_disagreement_is_shown(self):
        m = data([(FOO, 'A', 'anchor')])
        cs = m.candidates(VA, [said('support', FOO), said('dispute', FOO, hard='args')])
        self.assertEqual(m.state(VA, cs), 'disputed')


class Choices(unittest.TestCase):
    """A choice stays open: problem() compares it with the evidence of today"""
    BOTH = [(FOO, 'A', 'anchor'), (FOO, 'W', 'fp')]

    def line(self, m, name=FOO):
        return choices.row(m, VA, 'F_00401000', name[1], name, m.candidates(VA), '2026-01-01', '1')

    def problem(self, r, m, have=(FOO,), name=FOO):
        return choices.problem(m, VA, r, list(have), name, m.candidates(VA))

    def test_line(self):
        r = self.line(data(self.BOTH))
        self.assertEqual((r['original'], r['situation'], r['grade'], r['rate']), ('cFoo::Init', 'both Mac pairings', 'certain', '0.980'))

    def test_reasons(self):
        r = self.line(data(self.BOTH))
        self.assertEqual(self.problem(r, data(self.BOTH)), '')
        self.assertEqual(self.problem(r, data(self.BOTH[:1])), '')                                             # certain -> likely
        self.assertEqual(self.problem(r, data(self.BOTH), [BAR]), 'gone')
        self.assertEqual(self.problem(r, data([])), 'fell')
        self.assertEqual(self.problem(r, data(self.BOTH, pops=0, args={FOO: {8}})), 'fell')
        self.assertEqual(self.problem(r, data([(BAR, 'A', 'anchor'), (BAR, 'W', 'fp')])), 'better')
        said = [dict(op=o, s='fn:' + VA, name='cFoo::Init', why='x', read='x', hard='args', by='x', id='1') for o in ('support', 'dispute')]
        m = data(self.BOTH)
        m.candidates = lambda va, f=m.candidates: f(va, said)
        self.assertEqual(self.problem(r, m), 'disputed')

    def test_going_back(self):
        m = data([(FOO, 'A', 'anchor')])
        there = choices.row(m, VA, 'F_00401000', FOO[1], FOO, m.candidates(VA), '2026-01-01', '1')
        m.d.refuted = {VA: {FOO[1]}}
        self.assertEqual(choices.problem(m, VA, there, [FOO], FOO, m.candidates(VA)), 'fell')
        old = ('', 'F_00401000')
        back = choices.row(m, VA, FOO[1], old[1], old, m.candidates(VA), '2026-01-02', '2')
        self.assertEqual((back['grade'], back['situation']), ('none', 'archive pair, corrected since'))
        self.assertEqual(choices.problem(m, VA, back, [old], old, m.candidates(VA)), '')
        self.assertEqual([choices.goes_back([there, back], i) for i in (0, 1)], [False, True])

    def test_what_was_known_is_not_repeated(self):
        m = data(self.BOTH)
        self.assertEqual(self.problem(self.line(m, BAR), m, [BAR], BAR), '')                                   # we kept our name knowingly

    def test_classes(self):
        m = data(self.BOTH)
        r = choices.class_row(m, [VA], 'G1_00401000', 'cFoo_00401000', m.candidates, '2026-01-01', '1')
        self.assertEqual((r['functions'], r['original'], r['grade']), (VA, 'cFoo', 'certain'))
        self.assertIsNone(choices.class_row(m, [VA], 'G1_00401000', 'cOther_00401000', m.candidates, '2026-01-01', '1'))
        def problem(m, have='cFoo_00401000'):
            return choices.class_problem(m, r, {have}, m.candidates)
        self.assertEqual((problem(m), problem(m, 'G2')), ('', 'gone'))
        self.assertEqual(problem(data([(('cBar', 'Init'), 'A', 'anchor'), (('cBar', 'Init'), 'W', 'fp')])), 'better')
        self.assertEqual(problem(data([])), 'fell')

    def test_class_not_proven_by_a_shared_body(self):
        m = data(self.BOTH)
        old = choices.class_row(m, [VA], 'G1_00401000', 'cFoo_00401000', m.candidates, '2026-01-01', '1')
        m.d.tables = {VA: [('00A00000', 'cFoo', 5, {'Init'}), ('00A10000', 'cBar', 5, {'Init'})]}
        self.assertEqual(m.state(VA, m.candidates(VA)), 'original')                        # the same method in both
        self.assertEqual(choices.class_problem(m, old, {'cFoo_00401000'}, m.candidates), 'fell')
        self.assertIsNone(choices.class_row(m, [VA], 'G1', 'cFoo_00401000', m.candidates, '2026-01-01', '1'))
        back = choices.class_row(m, [VA], 'cFoo_00401000', 'Neutral_00401000', m.candidates, '2026-01-02', '1', True)
        self.assertEqual((back['original'], back['grade']), ('', 'none'))
        self.assertEqual(choices.class_problem(m, back, {'Neutral_00401000'}, m.candidates), '')
        m.d.tables = {}
        self.assertEqual(choices.class_problem(m, back, {'Neutral_00401000'}, m.candidates), 'better')

    def test_exception_handlers_are_not_choices(self):
        import name_evidence as n
        self.assertTrue(n.HANDLER.match(sources.undecorate('__ehhandler$?Init@cFoo@@QAE_NXZ')))
        self.assertFalse(n.HANDLER.match('cFoo::HandleInit'))

    def test_files_only_grow(self):
        with tempfile.TemporaryDirectory() as d:
            f, r = os.path.join(d, 'x.tsv'), self.line(data(self.BOTH))
            choices.append(f, choices.COLUMNS, [r])
            with open(f, 'rb') as g:
                before = g.read()
            choices.append(f, choices.COLUMNS, [r])
            with open(f, 'rb') as g:
                self.assertTrue(g.read().startswith(before))
            self.assertEqual(choices.read(f, choices.COLUMNS), [r, r])
            with open(f, 'a') as g:
                g.write('broken\n')
            with self.assertRaises(ValueError):
                choices.read(f, choices.COLUMNS)

    def test_the_project_files(self):
        self.assertTrue(choices.read(choices.CHOSEN, choices.COLUMNS))
        self.assertTrue(choices.read(choices.IN_USE, choices.SEEN))
        self.assertTrue(choices.read(choices.CLASSES, choices.CLASS_COLUMNS))


class Fake:
    def hash(self, va):
        return 'aaaaaaaaaaaa' if va == VA else ''


class Records(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.root = t.name
        os.makedirs(os.path.join(self.root, 'structural'))
        with open(os.path.join(self.root, 'structural', 'config.json'), 'w') as f:
            json.dump({'maintainers': ['boss']}, f)
        self.ok = said('support', FOO, read='aaaaaaaaaaaa')

    def write(self, *r, by='boss'):
        return records.write(list(r), by, 'person', Fake(), self.root, '2026-01-02')

    def test_write_load_retract(self):
        p = self.write(self.ok, dict(self.ok, op='dispute', hard='type'))
        self.assertIn(os.path.join('names', 'records', '2026-01'), p)
        got, bad = records.load(Fake(), self.root)
        self.assertEqual((len(got[VA]), bad), (2, []))
        self.write({'op': 'retract', 'at': got[VA][0]['id'], 'why': 'mistake'})
        self.assertEqual([r['op'] for r in records.load(Fake(), self.root)[0][VA]], ['dispute'])

    def test_a_changed_file_is_refused(self):
        p = self.write(self.ok)
        with open(p, 'ab') as f:
            f.write(json.dumps(self.ok).encode() + b'\n')
        got, bad = records.load(Fake(), self.root)
        self.assertEqual((got, len(bad)), ({}, 1))

    def test_others_only_in_their_own_name(self):
        with open(self.write(self.ok, by='someone'), 'rb') as f:
            data = f.read()
        self.assertEqual(records.load(Fake(), self.root)[1], [])
        self.assertEqual(records.parse(data, Fake(), '', ['someone'])[1], [])
        self.assertIn('somebody else', records.parse(data, Fake(), '', ['boss'])[1][0])

    def test_what_is_refused(self):
        for change in ({'extra': 'x'}, {'s': 'fn:1'}, {'s': 'fn:00402000'}, {'name': 'a b'}, {'why': 'x' * 201}, {'why': 'a\nb'}, {'read': 'bbbbbbbbbbbb'}, {'hard': 'ugly', 'op': 'dispute'}):
            self.assertTrue(records.problem(dict(self.ok, **change), Fake()), change)
        r = dict(self.ok)
        del r['cites']
        self.assertTrue(records.problem(r, Fake()))
        self.assertEqual(records.problem(self.ok, Fake()), '')

    def test_records_of_the_project(self):
        self.assertEqual(records.load(records.Bodies({r['va']: (int(r['size'] or 0), r['region']) for r in sources.table('work/fndb.tsv')}, 'none'))[1], [])


class Table(unittest.TestCase):
    @staticmethod
    def text(p):
        with open(p, encoding='utf-8') as f:
            return f.read()

    def test_update(self):
        import name_evidence as n
        app = type('App', (), {})()
        app.d, app.bad = type('D', (), {'exe': True})(), []
        keep = n.figures, n.rules
        self.addCleanup(lambda: (setattr(n, 'figures', keep[0]), setattr(n, 'rules', keep[1])))
        f = dict.fromkeys(('functions', 'available', 'used', 'other', 'generated', 'weak', 'missing', 'estimated', 'recheck', 'forwarding'), 1)
        n.figures, n.rules = lambda a: dict(f, states={}), type('R', (), {'VERSION': 1})
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        p = os.path.join(t.name, 't.tsv')
        self.assertEqual(n.update(app, None, p), 0)
        f['used'] = 2
        n.update(app, None, p)
        rows = self.text(p).splitlines()
        self.assertEqual((len(rows), rows[0].split('\t'), rows[1].split('\t')[4]), (2, n.COLUMNS, '2'))
        app.d.exe = False
        f['used'] = 3
        self.assertEqual(n.update(app, None, p), 1)
        self.assertEqual(self.text(p).splitlines(), rows)


if __name__ == '__main__':
    unittest.main()
