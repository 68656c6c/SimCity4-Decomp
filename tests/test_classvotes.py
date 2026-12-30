"""Tests of tools/classvotes.py. `python tests/test_classvotes.py`"""
import collections
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import classvotes as C  # noqa: E402

VTABLES = '''va\tslots\tclass\toffset\tbase_vftable\tdepth
00A00000\t3\tcRZUnknown\t0\t\t0
00A00100\t9\tcGZWin\t0\t00A00000\t1
00A00200\t12\tcGZWinBtn\t0\t00A00100\t2
00A00300\t4\tcSC4Lot\t0\t\t0
00A00400\t4\tcSC4City\t0\t\t0
00A00500\t4\tClass_00A00500\t0\t\t0
'''
FNSLOTS = '''function\tvftable\tslot\tclass\toffset\tmethod
00401000\t00A00100\t3\tcGZWin\t0\tInit
00401000\t00A00200\t3\tcGZWinBtn\t0\tInit
00402000\t00A00300\t3\tcSC4Lot\t0\tGetX
00402000\t00A00400\t3\tcSC4City\t0\tGetY
'''


def fixture(symbols, winmac):
    d = tempfile.mkdtemp()
    os.makedirs(os.path.join(d, 'ct', 'archive'))

    def put(name, text):
        with open(os.path.join(d, name), 'w', encoding='utf-8', newline='\n') as f:
            f.write(text)
    put('ct/vtables.tsv', VTABLES)
    put('ct/fnslots.tsv', FNSLOTS)
    put('ct/archive/inheritance.tsv', 'vftable\tclass\tbase_vftable\tbase_class\n00A00300\tcSC4Lot\t00A00000\tcRZUnknown\n')
    put('symbols.txt', '# comment\n' + ''.join('%s F %s\n' % x for x in symbols))
    put('winmac.tsv', 'win_va\tmac_va\tmac_name\tmethod\tvotes\n' + ''.join('%s\t0\t%s\tfp0\t1\n' % x for x in winmac))
    table, count = C.build(os.path.join(d, 'symbols.txt'), os.path.join(d, 'winmac.tsv'), C.Tables(os.path.join(d, 'ct')))
    return {r['private']: r for r in table}, count, d


class Names(unittest.TestCase):
    def test_member(self):
        self.assertEqual(C.member('?Init@cGZWin@@UAE_NXZ'), ('cGZWin', 'Init'))
        self.assertEqual(C.member('??0AStr_0046AEC0@@QAE@XZ'), ('AStr_0046AEC0', '?0'))
        self.assertEqual(C.member('??_GcFoo@@UAEPAXI@Z'), ('cFoo', '?_G'))
        self.assertEqual(C.member('?Assign@H204@Sub42@@QAEXH@Z'), ('Sub42::H204', 'Assign'))
        self.assertEqual(C.member('?Count@cFoo@@SAHXZ'), ('cFoo', 'Count'))          # a static member is a member
        for free in ('?RZSTLAlloc@@YAPAXI@Z', '?f@ns@@YAXXZ', '??A?$deque@UcR@@@_STL@@QAEAAUcR@@I@Z', '_main', '?g_x@@3HA'):
            self.assertIsNone(C.member(free), free)

    def test_mac_member(self):
        self.assertEqual(C.mac_member('cSC4Lot::GetX'), ('cSC4Lot', 'GetX'))
        self.assertEqual(C.mac_member('(anonymous_namespace)::cCmd::Parse'), ('cCmd', 'Parse'))
        self.assertEqual(C.mac_member('cSC4Advisor::cAdviceInfo::~cAdviceInfo'), ('cSC4Advisor::cAdviceInfo', '~cAdviceInfo'))
        for no in ('_STREAM_kill', 'std::swap', 'std::vector<int,std::allocator<int>>::size', '(anonymous_namespace)::Parse'):
            self.assertIsNone(C.mac_member(no), no)

    def test_same(self):
        self.assertEqual(C.plain('Sub_00401000::cFoo_00401000_00401000'), 'Sub::cFoo')
        self.assertTrue(C.same_class('cAdviceInfo', 'cSC4Advisor::cAdviceInfo'))
        self.assertFalse(C.same_class('nA::cFoo', 'nB::cFoo'))
        self.assertTrue(C.same_method('?0', 'cFoo', 'nA::cFoo'))
        self.assertTrue(C.same_method('?1', '~cFoo', 'cFoo'))
        self.assertTrue(C.same_method('Init_00401000', 'Init', 'cFoo'))
        self.assertFalse(C.same_method('Start', 'Init', 'cFoo'))


class Tables(unittest.TestCase):
    def test_bases_and_folded(self):
        _, _, d = fixture([], [])
        t = C.Tables(os.path.join(d, 'ct'))
        self.assertEqual(t.bases('cGZWinBtn'), {'cGZWin', 'cRZUnknown'})
        self.assertEqual(t.bases('cSC4Lot'), {'cRZUnknown'})                         # from the archive's inheritance table
        self.assertEqual(t.bases('nobody'), set())
        self.assertEqual(t.folded, {'00402000'})                                     # 00401000 is in a table and in its descendant's
        self.assertNotIn('Class_00A00500', t.named)

    def test_no_tables(self):
        t = C.Tables(os.path.join(tempfile.mkdtemp(), 'none'))
        self.assertEqual((t.folded, t.bases('x')), (set(), set()))


class Votes(unittest.TestCase):
    def test_kinds(self):
        sym = [('00410000', '?Lock@cSC4Lot@@QAEXXZ'), ('00410000', '?Lock@cSC4Lot_00410000@@QAEXXZ'), ('00410000', '?Lock@G12S@@QAEXXZ'),
               ('00410010', '?Free@cSC4Lot_00410000@@QAEXXZ'), ('00410010', '?Unlock@G12S@@QAEXXZ'), ('00410010', '?m@One@@QAEXXZ'),
               ('00410020', '?a@Mix@@QAEXXZ'), ('00410000', '?b@Mix@@QAEXXZ'),
               ('00410030', '?Free@cNotPaired@@QAEXXZ')]
        mac = [('00410000', 'cSC4Lot::Lock'), ('00410010', 'cSC4Lot::Unlock'), ('00410020', 'cSC4City::Tick')]
        t, count, _ = fixture(sym, mac)
        self.assertEqual({k: (r['real'], r['confidence'], r['votes'], r['total'], r['agree']) for k, r in t.items()}, {
            'cSC4Lot': ('cSC4Lot', 'same', 1, 1, 1), 'cSC4Lot_00410000': ('cSC4Lot', 'copy', 2, 2, 1), 'G12S': ('cSC4Lot', 'clear', 2, 2, 2),
            'One': ('cSC4Lot', 'single', 1, 1, 0), 'Mix': ('cSC4City', 'mixed', 1, 2, 0)})
        self.assertEqual(t['G12S']['addresses'], '00410000 00410010')
        self.assertEqual(t['Mix']['rivals'], 'cSC4Lot:1')
        self.assertEqual((count['classes'], count['paired'], count['clear']), (5, 3, 1))
        self.assertEqual(C.aliases(t.values()), {'cSC4Lot': ['G12S', 'cSC4Lot_00410000']})

    def test_method_of_a_base_called_on_a_derived_class(self):
        """The trap: cGZWin::Show on a button votes for cGZWin."""
        sym = [('00420000', '?Show@G7_W@@QAEXXZ'), ('00420010', '?Move@G7_W@@QAEXXZ'), ('00420020', '?Press@G7_W@@QAEXXZ'),
               ('00420000', '?Show@cGZWinBtn_00420000@@QAEXXZ'), ('00420010', '?Move@cGZWinBtn_00420000@@QAEXXZ'),
               ('00420000', '?Show@G8@@QAEXXZ'), ('00420010', '?Move@G8@@QAEXXZ'),
               ('00420000', '?Show@cSC4Lot_00420000@@QAEXXZ'),
               ('00420000', '?Show@G9@@QAEXXZ'), ('00420030', '?Hit@G9@@QAEXXZ'), ('00420020', '?Press@G9@@QAEXXZ')]
        mac = [('00420000', 'cGZWin::Show'), ('00420010', 'cGZWin::Move'), ('00420020', 'cGZWinBtn::Press'), ('00420030', 'cGZWinBtn::Hit')]
        t, count, _ = fixture(sym, mac)
        self.assertEqual((t['G7_W']['real'], t['G7_W']['confidence'], t['G7_W']['votes'], t['G7_W']['own']), ('cGZWinBtn', 'chain', 3, 1))
        self.assertEqual((t['G9']['real'], t['G9']['confidence'], t['G9']['votes'], t['G9']['own'], t['G9']['rivals']), ('cGZWinBtn', 'clear', 3, 2, ''))
        self.assertEqual((t['cGZWinBtn_00420000']['real'], t['cGZWinBtn_00420000']['confidence']), ('cGZWin', 'base'))     # keeps its name
        self.assertEqual((t['cSC4Lot_00420000']['real'], t['cSC4Lot_00420000']['confidence']), ('cGZWin', 'other'))
        self.assertEqual((t['G8']['real'], t['G8']['confidence']), ('cGZWin', 'clear'))                # the limit: cGZWin or something derived from it
        self.assertNotIn('cGZWinBtn_00420000', sum(C.aliases(t.values()).values(), []))
        self.assertEqual(count['test clear base'] + count['test single wrong'], 2)

    def test_methods_every_class_has(self):
        """AddRef and Release of unrelated classes fold into one body: no vote, and a class known only by them is left out."""
        sym = [('00430000', '?AddRef@G1@@UAEIXZ'), ('00430000', '?AddRef@G2@@UAEIXZ'), ('00430010', '?Release@G1@@UAEIXZ'),
               ('00430020', '?Ref@G2@@UAEIXZ'), ('00430030', '??2G3@@SAPAXI@Z'), ('00402000', '?GetX@G4@@UAEHXZ'), ('00401000', '?Init@G5@@UAE_NXZ'),
               ('00430040', '?Tick@G2@@QAEXXZ')]
        mac = [('00430000', 'cRZUnknown::AddRef'), ('00430010', 'cRZUnknown::Release'), ('00430020', 'cSC4City::AddRef'), ('00430030', 'cSC4Vehicle::operator.new'),
               ('00402000', 'cSC4Lot::GetX'), ('00401000', 'cGZWin::Init'), ('00430040', 'cSC4City::Tick')]
        t, count, _ = fixture(sym, mac)
        self.assertEqual(sorted(t), ['G2', 'G5'])
        self.assertEqual((t['G2']['real'], t['G2']['confidence'], t['G2']['dropped']), ('cSC4City', 'single', 2))
        self.assertEqual(t['G5']['real'], 'cGZWin')                                   # in the tables of a class and its descendant: not folded
        self.assertEqual((count['dropped: every class has one'], count['dropped: allocation'], count['dropped: folded'], count['only dropped addresses']), (3, 1, 1, 3))

    def test_write_load_show(self):
        t, count, d = fixture([('00410000', '?Lock@G12S@@QAEXXZ')], [('00410000', 'cSC4Lot::Lock')])
        path = os.path.join(d, 'out.tsv')
        C.write(t.values(), path)
        back = C.load(path)
        self.assertEqual([(r['private'], r['real'], r['confidence'], r['votes']) for r in back], [('G12S', 'cSC4Lot', 'single', '1')])
        with open(path, 'rb') as f:
            self.assertEqual(f.read().count(b'\r'), 0)
        self.assertTrue(any('single' in l for l in C.summary(count)))
        with self.assertRaises(SystemExit):
            C.load(os.path.join(d, 'missing.tsv'))

    def test_repository(self):
        root = C.ROOT
        if not os.path.exists(os.path.join(root, C.SYMBOLS)) or not os.path.exists(os.path.join(root, C.WINMAC)):
            self.skipTest('no symbols or no pairing')
        table, count = C.build(os.path.join(root, C.SYMBOLS), os.path.join(root, C.WINMAC), C.Tables(os.path.join(root, C.TABLES)))
        kinds = collections.Counter(r['confidence'] for r in table)
        self.assertGreater(kinds['clear'], 500)
        self.assertGreater(count['test clear right'], 20 * (count['test clear base'] + count['test clear wrong']))
        self.assertFalse([r for r in table if r['private'] in ('std', '__gnu_cxx') or r['real'] in ('std', '__gnu_cxx')])
        self.assertLess(max(collections.Counter(r['real'] for r in table if r['confidence'] == 'clear').values()), 200)     # no class that swallows the rest


if __name__ == '__main__':
    unittest.main()
