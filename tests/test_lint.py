"""Tests of the lint wrapper (tools/lint.py): python tests/test_lint.py [-v].
The last test runs clang-tidy and is skipped where it or the copied headers are missing."""
import contextlib
import io
import os
import sys
import tempfile
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import lint                                                    # noqa: E402

OUTPUT = '''C:\\x\\a.cpp:3:7: warning: 16 is a magic number [readability-magic-numbers]
C:\\x\\a.cpp:4:7: warning: 0x212cdc1f is a magic number [readability-magic-numbers]
C:\\x\\a.cpp:5:9: warning: variable 'n' can be declared 'const' [misc-const-correctness]
C:\\x\\a.cpp:5:9: warning: variable 'n' can be declared 'const' [misc-const-correctness]
'''


def run(argv):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        return lint.main(argv), out.getvalue()


class Lint(unittest.TestCase):
    def test_magic_numbers_and_repeats(self):
        found, errors = lint.parse(OUTPUT, False)
        self.assertEqual([f['line'] for f in found], [4, 5])
        self.assertEqual(errors, [])
        self.assertEqual([f['line'] for f in lint.parse(OUTPUT, True)[0]], [3, 4, 5])

    def test_compile_error_is_not_a_suggestion(self):
        found, errors = lint.parse("a.cpp:1:2: error: 'x.h' file not found [clang-diagnostic-error]\n", False)
        self.assertEqual((found, len(errors)), ([], 1))

    def test_fix_is_refused(self):
        self.assertEqual(run(['--fix', 'a.cpp'])[0], 2)

    def test_missing_tool(self):
        with mock.patch.dict(os.environ, {'SC4_CLANG_TIDY': os.path.join(HERE, 'no-such-program')}):
            code, out = run([__file__])
        self.assertEqual(code, 5)
        self.assertIn('not installed', out)

    @unittest.skipUnless(lint.find_tidy() and os.path.isfile(os.path.join(lint.HEADERS, 'include', 'stddef.h'))
                         and os.path.isdir(os.path.join(ROOT, 'buildroot', 'ThirdParty', 'STLport-4.6.0')),
                         'clang-tidy or headers missing')
    def test_real_run(self):
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, 'a.cpp')
            with open(path, 'w') as f:
                f.write('#include <vector>\n#include <string>\nint f(char *p) { return *(int *)p; }\n')
            findings, errors = lint.lint(lint.find_tidy(), path, False)
        self.assertEqual(errors, [])
        self.assertIn('google-readability-casting', [x['check'] for x in findings])


if __name__ == '__main__':
    unittest.main()
