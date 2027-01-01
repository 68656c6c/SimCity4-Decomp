"""Tests of the fingerprint of the STLport objects (tools/build_stlport.py): python tests/test_build_stlport.py [-v].
Made-up sources and objects in a temporary folder; needs no compiler."""
import os
import sys
import tempfile
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import build_stlport as B                                      # noqa: E402

ONLY = '453_vc70'


class State(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.saved = B.TP, B.SRC, B.BR, dict(B.SETS)
        B.BR = self.tmp.name
        B.TP = os.path.join(B.BR, 'ThirdParty')
        B.SRC = os.path.join(B.TP, 'STLport-4.5.3')
        self.put('src/a.cpp', b'int a;\n')
        self.put('stlport/a.h', b'int b;\n')
        self.done = os.path.join(B.BR, 'SC4000Projects', 'Ep1', 'out', 'ReleaseSRT', 'obj', 'libsrc', B.SETS[ONLY][3])
        os.makedirs(os.path.dirname(self.done))

    def tearDown(self):
        B.TP, B.SRC, B.BR, sets = self.saved
        B.SETS.update(sets)
        self.tmp.cleanup()

    def put(self, rel, data):
        p = os.path.join(B.SRC, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(data)

    def objects(self):
        return os.path.join(B.TP, B.SETS[ONLY][0])

    def test_missing_then_ok(self):
        self.assertEqual(B.state(ONLY), 'missing')
        B.install(ONLY, {'vc70_a.obj': b'x', 'vc70_b.obj': b'y'})
        self.assertEqual(B.state(ONLY), 'ok')

    def test_objects_without_a_fingerprint_are_old(self):
        B.install(ONLY, {'vc70_a.obj': b'x'})
        os.remove(os.path.join(self.objects(), B.STAMP))
        self.assertEqual(B.state(ONLY), 'old')

    def test_changed_source_header_or_options(self):
        B.install(ONLY, {'vc70_a.obj': b'x'})
        self.put('src/a.cpp', b'int a;\r\n')            # (git may change line ends)
        self.assertEqual(B.state(ONLY), 'ok')
        self.put('stlport/a.h', b'int c;\n')
        self.assertEqual(B.state(ONLY), 'old')
        self.put('stlport/a.h', b'int b;\n')
        self.put('src/b.cpp', b'')
        self.assertEqual(B.state(ONLY), 'old')
        os.remove(os.path.join(B.SRC, 'src', 'b.cpp'))
        self.assertEqual(B.state(ONLY), 'ok')
        B.SETS[ONLY] = B.SETS[ONLY][:2] + (lambda: 'other options',) + B.SETS[ONLY][3:]
        self.assertEqual(B.state(ONLY), 'old')

    def test_lost_object(self):
        B.install(ONLY, {'vc70_a.obj': b'x', 'vc70_b.obj': b'y'})
        os.remove(os.path.join(self.objects(), 'vc70_b.obj'))
        self.assertEqual(B.state(ONLY), 'old')

    def test_install_replaces_the_set_and_the_copy_of_the_build(self):
        B.install(ONLY, {'vc70_a.obj': b'x', 'vc70_gone.obj': b'y'})
        with open(self.done, 'w'):
            pass
        B.install(ONLY, {'vc70_a.obj': b'z'})
        self.assertEqual(B.objects_in(self.objects()), ['vc70_a.obj'])
        self.assertFalse(os.path.exists(self.done))


class RealSources(unittest.TestCase):
    def test_overlay_changes_what_it_should(self):
        o = B.overlay_453(B.SRC)
        self.assertIn('\n# define _STLP_USE_STATIC_LIB', o['stl/_site_config.h'])
        self.assertIn('\n#define _STLP_NO_EXTENSIONS 1', o['stl_user_config.h'])
        self.assertIn('_MSC_VER <= 1310', o['config/stl_msvc.h'])

    def test_marker_is_the_one_build_bat_uses(self):
        with open(os.path.join(ROOT, 'reconstruction', 'build.bat')) as f:
            bat = f.read()
        for folder, _build, _options, done, _what in B.SETS.values():
            self.assertIn('if not exist %OBJ%\\libsrc\\' + done, bat)
            self.assertIn('ThirdParty\\' + folder + '\\', bat)
        self.assertIn(B.STAMP, bat)


if __name__ == '__main__':
    unittest.main()
