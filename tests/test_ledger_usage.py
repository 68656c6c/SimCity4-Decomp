"""Tests of the real-usage side of tools/ledger.py. `python tests/test_ledger_usage.py`"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import ledger as L  # noqa: E402


class Ledger(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.p = os.path.join(self.tmp.name, 'ledger.tsv')
        with open(self.p, 'w') as f:
            f.write('# prefix\tmodel\ttokens\ttool_uses\ttarget\ngm1\topus\t100000\t50\tnear list 1\ndv2-a\tfable-low\t61671\t-\tDEVOL\n')
        self.env = os.environ.pop('SC4_LEDGER_USAGE', None)

    def tearDown(self):
        os.environ.pop('SC4_LEDGER_USAGE', None)
        if self.env is not None:
            os.environ['SC4_LEDGER_USAGE'] = self.env
        self.tmp.cleanup()

    def test_add_marks_the_row_and_keeps_the_old_ones(self):
        before = open(self.p).read()
        seen = []
        rec = lambda prefix, agent: seen.append((prefix, agent)) or True
        self.assertEqual(L.add_row(['gm2', 'opus', '90000', '40', 'near', 'list', '2', '--agent', 'abc', '--lane', 'spill'], self.p, rec),
                         ['gm2', 'opus', '90000', '40', 'near list 2', 'usage', 'spill'])
        self.assertEqual(L.add_row(['gm3', 'opus', '80000', '30', 'near list 3'], self.p, lambda p, a: False)[5], 'ctx')
        self.assertEqual(seen, [('gm2', 'abc')])
        text = open(self.p).read()
        self.assertTrue(text.startswith(before))
        self.assertEqual(text[len(before):], 'gm2\topus\t90000\t40\tnear list 2\tusage\tspill\ngm3\topus\t80000\t30\tnear list 3\tctx\n')

    def test_no_usage_never_looks_for_a_transcript(self):
        boom = lambda p, a: self.fail('looked for a transcript')
        self.assertEqual(L.add_row(['gm4', 'opus', '1', '1', 't', '--no-usage'], self.p, boom)[5], 'ctx')
        os.environ['SC4_LEDGER_USAGE'] = '0'
        self.assertEqual(L.add_row(['gm5', 'opus', '1', '1', 't'], self.p, boom)[5], 'ctx')

    def test_a_worker_without_a_transcript_is_ctx(self):
        self.assertFalse(L.record_usage('no-such-worker-prefix', 'no-such-agent-id'))

    def test_report(self):
        L.add_row(['gm2', 'opus', '50000', '40', 'x', '--lane', 'spill'], self.p, lambda p, a: True)
        L.add_row(['gm2', 'opus', '50000', '10', 'x resumed', '--lane', 'spill'], self.p, lambda p, a: True)
        u = os.path.join(self.tmp.name, 'usage.tsv')
        with open(u, 'w') as f:
            f.write('prefix\tmodel\tturns\tinput\tcache_w\tcache_r\toutput\tctx_avg\tctx_max\tweighted\n')
            f.write('gm1\tm\t1\t1\t1\t1\t1\t1\t1\t400000\n' * 2)          # recorded twice: counts once
            f.write('gm2\tm\t1\t1\t1\t1\t1\t1\t1\t300000\ngm2\tm\t2\t1\t1\t1\t1\t1\t1\t200000\n')   # two runs add up
        usage = L.read_usage(u)
        self.assertEqual(usage, {'gm1': 400000, 'gm2': 500000})
        rows = L.read_ledger(self.p)
        self.assertEqual([L.lane_of(r) for r in rows], ['gm', 'dv', 'spill', 'spill'])
        t = {r[0]: r[1:] for r in L.real_report(rows, usage, {'gm1': 1000, 'gm2': 250}.get)}
        self.assertEqual(t['gm'], [1, 1, 100000, 400000, 1000, 0, 0])
        self.assertEqual(t['spill'], [1, 1, 100000, 500000, 250, 0, 0])
        self.assertEqual(t['dv'], [1, 0, 0, 0, 0, 1, 61671])            # context size only, "-" tool uses read
        self.assertEqual(L.read_usage(os.path.join(self.tmp.name, 'none.tsv')), {})

    def test_bytes_by_prefix(self):
        d = os.path.join(self.tmp.name, 'decompiled.txt')
        with open(d, 'w') as f:
            f.write('# c\n0050F790 19A text  # ?A@@X  src/game/cA/GM1601_0050F790_MU.cpp\n'
                    '00629CF0 10 text  # ?B@@X  src/game/cB/GM1601_00629CF0_MU.cpp\n'
                    '00629D00 8 rdata  # ?C@@X  src/game/cB/GM1601_00629CF0_MU.cpp\n'
                    '00431300 18 text  # ?m@@X  src/game/cM/Misc.cpp\n')
        self.assertEqual(L.bytes_by_prefix(d), {'gm1601': 0x19A + 0x10})


if __name__ == '__main__':
    unittest.main()
