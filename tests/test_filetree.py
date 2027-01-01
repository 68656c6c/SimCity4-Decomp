"""Tests of tools/filetree.py on the tracked tables: python tests/test_filetree.py [-v]."""
import os
import sys
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import filetree                                                # noqa: E402

ADVICE = 'SC4000/SC4Advisors/source/SC4Advice.cpp'


class Names(unittest.TestCase):
    def test_bare_and_demangle(self):
        self.assertEqual(filetree.bare('cX::f(int) const'), 'cX::f')
        self.assertEqual(filetree.demangle('?Init@cSC4App@@QAE_NXZ'), 'cSC4App::Init')
        self.assertEqual(filetree.demangle('??1cX@@UAE@XZ'), 'cX::~cX')


class Lookups(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tree = filetree.Tree()

    def test_where(self):
        a = self.tree.where('00407AD0')['addresses'][0]
        self.assertEqual(a['target'], 'src/' + ADVICE)
        self.assertTrue(a['how'].startswith('direct pairing'))
        self.assertIn('00407AD0', [x['va'] for x in self.tree.where('cSC4Advice::SetAdvisorID')['addresses']])

    def test_guesses_are_low(self):
        for va in self.tree.between:
            a = self.tree.assign(va)
            if a['how'].startswith('interpolated'):
                self.assertEqual(a['confidence'], 'low')
                return
        self.fail('no interpolated address')

    def test_tree_and_file(self):
        paths = self.tree.listing()
        self.assertIn(ADVICE, paths)
        self.assertFalse([p for p in paths if p.startswith('Mac/')])
        self.assertEqual(self.tree.file('SC4Advice.cpp')['path'], ADVICE)


if __name__ == '__main__':
    unittest.main()
