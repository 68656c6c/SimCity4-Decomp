"""Tests of the packet's computed lines: callee visibility (tools/callees.py), the stored equivalence
verdict (tools/eqscan.py), the notes digest hook in tools/pkt.py and the parked switch of tools/sc4.py.
`python tests/test_packet_lines.py`"""
import os
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import callees as C  # noqa: E402
import eqscan as E  # noqa: E402

OF = {'00401000': {'unit': 'RH/A/source/A.cpp', 'header': '', 'signature': 'A::Caller()'},
      '00400F00': {'unit': 'RH/A/source/A.cpp', 'header': '', 'signature': 'A::Above(int)'},
      '00401100': {'unit': 'RH/A/source/A.cpp', 'header': '', 'signature': 'A::Below()'},
      '00402000': {'unit': 'RH/A/source/A.cpp', 'header': 'RH/A/h/A.h', 'signature': 'A::Get() const'},
      '00403000': {'unit': 'RH/B/source/B.cpp', 'header': '', 'signature': 'B::Run()'},
      '00404000': {'unit': 'RH/B/source/B.cpp', 'header': '/SDK/c++/stl_vector.h', 'signature': 'std::vector<int>::size()'}}
ROW = {'va': '00401000', 'callees': '00400F00 00401100 00402000 00403000 00404000 00405000 00401000'}


class Callees(unittest.TestCase):
    def test_one_line_per_known_callee(self):
        ls = C.lines(ROW, of=OF)
        self.assertIn('callee visibility', ls[0])
        self.assertEqual(ls[1], 'this function: RH/A/source/A.cpp')
        body = {l.split()[0]: l for l in ls[2:]}
        self.assertIn('same file, above: its body was visible', body['00400F00'])
        self.assertIn('A::Above(int)', body['00400F00'])
        self.assertIn('same file, below: only its declaration', body['00401100'])
        self.assertIn('header: inline in RH/A/h/A.h', body['00402000'])
        self.assertIn('other file: B.cpp (could not be expanded here: declare it without a body)', body['00403000'])
        self.assertIn('library template', body['00404000'])
        self.assertNotIn('00401000', body)                      # a recursive call is not a callee line
        self.assertIn('1 callees without a pairing', ls[-1])    # 00405000

    def test_calls_of_the_assembly_are_added_when_it_is_there(self):
        row = {'va': '00401000', 'callees': ''}
        self.assertEqual(C.lines(row, of=OF), [])
        ls = C.lines(row, asm='00401005 call 0x403000\n0040100a call dword ptr [eax + 4]', of=OF)
        self.assertEqual([l.split()[0] for l in ls[2:]], ['00403000'])

    def test_caller_without_a_pairing_and_no_table(self):
        ls = C.lines({'va': '00409000', 'callees': '00403000 00402000'}, of=OF)
        self.assertEqual(ls[1], 'this function: original file not known')
        self.assertIn('in B.cpp (the file of this function is not known)', ls[3])
        self.assertIn('header: inline in RH/A/h/A.h', ls[2])
        self.assertEqual(C.lines(ROW, of={}), [])
        self.assertEqual(C.table(os.path.join(ROOT, 'no', 'such.tsv')), {})


def scan_file(d, name, rows, head=E.COLS):
    with open(os.path.join(d, 'work', name), 'w', newline='\n') as f:
        f.write('\t'.join(head) + '\n')
        for r in rows:
            f.write('\t'.join(r) + '\n')


class Equiv(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.d = self.tmp.name
        os.makedirs(os.path.join(self.d, 'work'))
        os.makedirs(os.path.join(self.d, 'dec'))
        for n in ('a', 'b', 'c', 'e'):
            with open(os.path.join(self.d, 'dec', n + '.cpp'), 'w') as f:
                f.write('// ' + n + '\n')
        self.sha = lambda n: E.sha(os.path.join(self.d, 'dec', n + '.cpp'))
        E._T.clear()
        self.env = {k: os.environ.pop(k, None) for k in ('SC4_EQUIV_LINE', 'SC4_EQUIV_LEGACY')}

    def tearDown(self):
        for k, v in self.env.items():
            os.environ.pop(k, None)
            if v is not None:
                os.environ[k] = v
        self.tmp.cleanup()
        E._T.clear()

    def row(self, va, n):
        return {'va': va, 'best_file': 'dec/%s.cpp' % n}

    def test_lines(self):
        loc = 'branch conditions differ: orig x vs ours y @ orig 0x451B09 / ours +0xFF'
        scan_file(self.d, 'equiv_open.tsv', [
            ['00401000', 'near', '50', 'EQUIV', 'dec/a.cpp', self.sha('a'), '2026-12-30', ''],
            ['00402000', 'near', '50', 'NOPROOF', 'dec/b.cpp', self.sha('b'), '2026-12-30', loc],
            ['00403000', 'near', '50', 'NOPROOF', 'dec/c.cpp', self.sha('c'), '2026-12-30',
             'orig: esp is not a known frame address [push ebx] @ orig 0x6D2A20 / ours +0x0'],
            ['00404000', 'near', '50', 'NOPROOF', 'dec/c.cpp', self.sha('c'), '2026-12-30', 'timeout (30s)'],
            ['00405000', 'near', '50', 'EQUIV', 'dec/e.cpp', 'feed', '2026-12-30', ''],        # the draft changed since
            ['00406000', 'near', '50', 'EQUIV', 'dec/old.cpp', self.sha('a'), '2026-12-30', '']])  # another best file
        self.assertIn('scan of 2026-12-30): proven equivalent: residue only', E.line(self.row('00401000', 'a'), self.d))
        l = E.line(self.row('00402000', 'b'), self.d)
        self.assertIn('not proven; first located difference', l)
        self.assertIn('@ orig 0x451B09', l)
        for va, n in (('00403000', 'c'), ('00404000', 'c'), ('00405000', 'e'), ('00406000', 'a'), ('00407000', 'a')):
            self.assertEqual(E.line(self.row(va, n), self.d), '', va)
        self.assertEqual(E.line({'va': '00401000', 'best_file': ''}, self.d), '')
        os.environ['SC4_EQUIV_LINE'] = '0'
        self.assertEqual(E.line(self.row('00401000', 'a'), self.d), '')

    def test_the_old_scan_counts_only_when_asked_for(self):
        scan_file(self.d, 'equiv_game_near.tsv', [['00401000', 'near', '50', 'EQUIV', 'dec/a.cpp', '']],
                  head=['va', 'status', 'size', 'result', 'best_file', 'reason'])
        self.assertEqual(E.line(self.row('00401000', 'a'), self.d), '')
        E._T.clear()
        os.environ['SC4_EQUIV_LEGACY'] = '1'
        self.assertIn('older scan without a hash', E.line(self.row('00401000', 'a'), self.d))
        self.assertEqual(E.line(self.row('00401000', 'b'), self.d), '')

    def test_merge_keeps_rows_the_scan_did_not_reach_and_write_reads_back(self):
        old = {'00401000': {'va': '00401000', 'result': 'EQUIV', 'best_file': 'dec/a.cpp', 'best_sha': 'x', 'scanned': '2026-12-01'},
               '00402000': {'va': '00402000', 'result': 'EQUIV', 'best_file': 'dec/b.cpp', 'best_sha': 'y', 'scanned': '2026-12-01'}}
        new = {'00402000': {'va': '00402000', 'status': 'near', 'size': '9', 'result': 'NOPROOF', 'best_file': 'dec/c.cpp',
                            'reason': 'return value\tdiffers @ orig 0x402000 / ours +0x0'}}
        rows = E.merge(old, new, {'dec/c.cpp': 'z'}, '2026-12-30')
        self.assertEqual(rows['00401000']['scanned'], '2026-12-01')
        self.assertEqual((rows['00402000']['best_sha'], rows['00402000']['scanned']), ('z', '2026-12-30'))
        p = os.path.join(self.d, 'work', 'equiv_open.tsv')
        E.write(p, rows)
        back = E.read(p)
        self.assertEqual(sorted(back), ['00401000', '00402000'])
        self.assertEqual(back['00402000']['reason'], 'return value differs @ orig 0x402000 / ours +0x0')
        self.assertEqual(E.read(os.path.join(self.d, 'work', 'none.tsv')), {})

    def test_rescan_without_the_binary_stores_nothing(self):
        self.assertEqual(E.rescan([], self.d), 5)
        self.assertFalse(os.path.exists(os.path.join(self.d, 'work', 'equiv_open.tsv')))

    def scanner(self, rows, rc=0, write=True):
        """rescan with a scanner that writes `rows` (six columns) and exits with rc; (exit code, what was printed)"""
        import contextlib
        import io
        import types
        import tried
        open(os.path.join(self.d, 'work', 'reference.exe'), 'w').close()
        self.cmds = []

        def run(cmd, cwd=None):
            self.cmds.append(cmd)
            if write:
                scan_file(self.d, cmd[cmd.index('--out') + 1].replace(os.sep, '/').split('/')[-1], rows, E.COLS[:5] + ['reason'])
            return types.SimpleNamespace(returncode=rc)
        old = E.subprocess, tried.load
        E.subprocess, tried.load = types.SimpleNamespace(run=run), lambda root=None: {}
        out = io.StringIO()
        try:
            with contextlib.redirect_stdout(out):
                got = E.rescan(self.args, self.d)
        finally:
            E.subprocess, tried.load = old
        return got, out.getvalue()

    def left(self):
        return sorted(os.listdir(os.path.join(self.d, 'work')))

    def test_rescan_stores_the_rows_and_leaves_no_file_behind(self):
        self.args = ['--max', '1500']
        rc, out = self.scanner([['00401000', 'near', '99', 'EQUIV', 'dec/a.cpp', '']])
        self.assertEqual(rc, 0)
        self.assertIn('stored 1 rows', out)
        self.assertEqual(self.cmds[0][self.cmds[0].index('--max') + 1], '1500')
        self.assertEqual(self.left(), ['equiv_open.tsv', 'reference.exe'])

    def test_rescan_that_selects_nothing_says_so(self):
        self.args = ['--max', '12']
        rc, out = self.scanner([])
        self.assertEqual(rc, 1)
        self.assertIn('no function was selected', out)
        self.assertIn('--max 12', out)
        self.assertIn('bytes', out)
        self.assertNotIn('failed', out)
        self.assertEqual(self.left(), ['reference.exe'])                       # no intermediate file, nothing stored

    def test_rescan_after_a_failed_scanner_removes_its_file(self):
        self.args = []
        rc, out = self.scanner([['00401000', 'near', '99', 'EQUIV', 'dec/a.cpp', '']], rc=3)
        self.assertEqual(rc, 3)
        self.assertIn('the scanner failed (exit 3)', out)
        self.assertEqual(self.left(), ['reference.exe'])
        rc, out = self.scanner([], write=False)
        self.assertEqual(rc, 1)
        self.assertIn('wrote no table', out)

    def test_help_says_what_max_is_and_what_a_rescan_changes(self):
        import sc4
        for text in (E.__doc__, sc4.cmd_equiv.__doc__):
            self.assertIn('--max BYTES', text)
            self.assertNotIn('--max N', text)
            self.assertIn('work/equiv_cache.tsv', text)
        with open(os.path.join(ROOT, 'docs', 'coordinator.md'), encoding='utf-8') as f:
            self.assertIn('work/equiv_cache.tsv', f.read())


class Hooks(unittest.TestCase):
    def setUp(self):
        self.env = {k: os.environ.pop(k, None) for k in ('SC4_DIGEST', 'SC4_CALLEE_LINES', 'SC4_PARKED')}

    def tearDown(self):
        for k, v in self.env.items():
            os.environ.pop(k, None)
            if v is not None:
                os.environ[k] = v

    def test_packet_hooks_and_their_switches(self):
        import pkt
        row = {'va': '0FFFF000', 'tried': '2026-12-01 w: 0.3 -> 0.2. Left: one register | 2026-12-02 w: no gain', 'callees': ''}
        d = pkt.digest_lines(row)
        self.assertTrue(d[0].startswith('  digest of 2 notes'))
        self.assertEqual(pkt.callee_lines(row), [])
        os.environ['SC4_DIGEST'] = '0'
        self.assertEqual(pkt.digest_lines(row), [])
        os.environ['SC4_CALLEE_LINES'] = '0'
        self.assertEqual(pkt.callee_lines(dict(row, callees='00403000')), [])

    def test_parked_switches(self):
        import sc4
        tr = ' | '.join('2026-12-0%d w: no gain, %d forms' % (i, i) for i in (1, 2, 3))
        db = {'0FFFF000': {'va': '0FFFF000', 'status': 'near', 'kind': 'code', 'tried': tr},
              '0FFFF100': {'va': '0FFFF100', 'status': 'near', 'kind': 'code', 'tried': '2026-12-01 w: no gain'}}
        self.assertEqual(sc4.parked_for(db), {})         # off until the owner turns it on
        os.environ['SC4_PARKED'] = '1'
        self.assertEqual(sc4.parked_for(db), {'0FFFF000': 'no gain'})
        self.assertEqual(sc4.parked_for(db, ['--parked']), {})
        self.assertEqual(sc4.parked_for(db, ['--lever', 'callee bodies in view']), {})
        os.environ['SC4_PARKED'] = '0'
        self.assertEqual(sc4.parked_for(db), {})
        del os.environ['SC4_PARKED']
        self.assertEqual(sc4.parked_for(None), {})      # unreadable notes never stop a deal


class NotesOf(unittest.TestCase):
    def test_a_bar_inside_a_note_does_not_split_it(self):
        import pkt
        cell = 'old undated | 2026-12-14 a: Conv form (& 0xfffff800 | 0xffff0000), same | 2026-12-15 b: next'
        self.assertEqual(pkt.notes_of(cell), ['old undated', '2026-12-14 a: Conv form (& 0xfffff800 | 0xffff0000), same',
                                              '2026-12-15 b: next'])
        self.assertEqual(pkt.notes_of(''), [])
        self.assertEqual(pkt.notes_of('one | two'), ['one', 'two'])


if __name__ == '__main__':
    unittest.main()
