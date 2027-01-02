"""Tests of the compiler choice by the first line of a source (tools/layout.py, tools/flagcheck.py): python tests/test_flags.py [-v].
Every flag set must be known to every tool that lists them; a set missing in one of them is silently not built."""
import os
import re
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import flagcheck                                               # noqa: E402
import layout                                                  # noqa: E402
import sync                                                    # noqa: E402

OTHER_COMPILERS = ('icl', 'vc6pp', 'vc70')


def read(*path):
    with open(os.path.join(ROOT, *path), encoding='utf-8') as f:
        return f.read()


class Sets(unittest.TestCase):
    def test_keyword_gives_its_own_set(self):
        for s in OTHER_COMPILERS:
            self.assertEqual(layout.set_for_flags('// flags: %s\n' % s), s)
            self.assertEqual(layout.set_for_flags('// flags: %s /O2 /MT /Zl\r\n' % s), s)
            self.assertEqual(layout.set_of('src/%s/_unsorted/a.cpp' % s), s)

    def test_every_set_is_compiled_and_checked(self):
        self.assertEqual(set(sync.COMPILE_TODO), set(layout.SETS))
        self.assertEqual(set(flagcheck.STRICT_SETS), set(OTHER_COMPILERS))
        bat, dec = read('reconstruction', 'build.bat'), read('tools', 'dec.sh')
        for s in OTHER_COMPILERS:
            for text in ('if exist %%OBJ%%\\todo_%s.lst ' % s, 'do call :%ssrc %%%%f' % s, '/sub %ssrc %%%%f' % s, '\n:sub_%ssrc\n' % s, '\n:%ssrc\n' % s):
                self.assertIn(text, bat)
            self.assertEqual(sync.COMPILE_TODO[s], ('%s.lst' % s, ('.c', '.cpp')))
            self.assertIn('dec_template_%s.bat' % s, dec)
            self.assertTrue(os.path.isfile(os.path.join(ROOT, 'tools', 'dec_template_%s.bat' % s)))

    def test_build_bat_has_crlf(self):
        """with bare LFs cmd misses labels that cross one of its 512-byte reads, depending on the text before them"""
        with open(os.path.join(ROOT, 'reconstruction', 'build.bat'), 'rb') as f:
            b = f.read()
        self.assertEqual(b.count(b'\r\n'), b.count(b'\n'))


class FlagsLine(unittest.TestCase):
    def refused(self, line, strict=False):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'a.cpp')
            with open(p, 'w', newline='') as f:
                f.write(line + '\nint x;\n')
            return flagcheck.problem(p, must_be_strict=strict) is not None

    def test_processor_pack_line(self):
        self.assertFalse(self.refused('// flags: vc6pp', strict=True))
        self.assertFalse(self.refused('// flags: vc6pp /O2 /MT /Zl', strict=True))

    def test_nothing_else_gets_through(self):
        for line in ('// flags: vc6pp /B2C:\\x.dll', '// flags: vc6pp & del x', '// flags: vc6ppx', '// flags: vc6 pp', '// flags: vc6pp /Fox.obj',
                     '// flags: vc6', '// flags: vc6 /O2', '// flags: o1 vc6'):
            self.assertTrue(self.refused(line), line)
        self.assertTrue(self.refused('', strict=True))

    def test_defaults_agree(self):
        """dec.sh (check) and build.bat (build) must use the same options for a bare line"""
        for s, var in (('vc6pp', 'VC6PPOPT'), ('vc70', 'VC70OPT')):
            build = re.search(r'if not defined %s set %s=(.*)' % (var, var), read('reconstruction', 'build.bat')).group(1).split()
            block = read('tools', 'dec.sh').split('dec_template_%s.bat' % s)[1]
            self.assertEqual(re.search(r'\|\| extra="([^"]*)"', block).group(1).split(), build)


if __name__ == '__main__':
    unittest.main()
