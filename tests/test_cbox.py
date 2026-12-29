"""Tests of tools/cbox.sh with a docker that only writes down what it is told: the first callers come at the same time, one
container and one job server is started, and a container that does not start says why. `python tests/test_cbox.py`"""
import os
import shutil
import sys
import subprocess
import tempfile
import time
import unittest
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from shell import SH  # noqa: E402

DOCKER = r'''#!/bin/sh
echo "$*" | tr '\n' ' ' >>"$T/log"; echo >>"$T/log"
case "$1 $2" in
"image inspect") echo image1 ;;
"container inspect")
  [ -e "$T/box" ] || { echo "No such container" >&2; exit 1; }
  case "$*" in *Running*Image*) echo "true image1" ;; *Running*) echo true ;; *Image*) echo image1 ;; esac ;;
"run -d")
  [ -e "$T/broken" ] && { echo "no room left" >&2; exit 125; }
  mkdir "$T/making" 2>/dev/null || { echo "name in use" >&2; exit 125; }
  sleep 0.5; touch "$T/box" ;;
"exec -d") [ -e "$T/box" ] || exit 1; (sleep 0.5; touch "$T/buildroot/try/q/heartbeat") & ;;
esac
'''


@unittest.skipUnless(shutil.which('cygpath') or os.name == 'nt', 'needs Git Bash')
class Box(unittest.TestCase):
    def setUp(self):
        self.t = tempfile.mkdtemp(prefix='cbox_')
        for d in ('tools', 'work', 'buildroot', 'bin'):
            os.makedirs(os.path.join(self.t, d))
        for f in ('cbox.sh', 'cserve.ps1'):
            shutil.copy(os.path.join(ROOT, 'tools', f), os.path.join(self.t, 'tools', f))
        with open(os.path.join(self.t, 'bin', 'docker'), 'w', newline='\n') as f:
            f.write(DOCKER)
        os.chmod(os.path.join(self.t, 'bin', 'docker'), 0o755)

    def tearDown(self):
        shutil.rmtree(self.t, ignore_errors=True)

    def call(self, *args):
        t = self.t.replace('\\', '/')
        cmd = 'T=$(cygpath "%s"); export T; PATH="$T/bin:$PATH"; exec sh "$T/tools/cbox.sh" "$@"' % t
        env = {k: v for k, v in os.environ.items() if k not in ('SC4_BOX', 'SC4_IMG')}
        return subprocess.run([SH, '-c', cmd, 'x'] + list(args), capture_output=True, text=True, env=env, timeout=60)

    def log(self):
        with open(os.path.join(self.t, 'log')) as f:
            return f.read().splitlines()

    def together(self, *args):
        with ThreadPoolExecutor(5) as ex:
            r = [f.result() for f in [ex.submit(self.call, *args) for _ in range(5)]]
        self.assertEqual([(x.returncode, x.stderr) for x in r], [(0, '')] * 5)
        self.assertEqual([x for x in os.listdir(os.path.join(self.t, 'work')) if x.endswith('.lock')], [])

    def test_first_calls_at_once(self):
        self.together('ensure')
        self.assertEqual(sum(x.startswith('run -d') for x in self.log()), 1)

    def test_one_job_server(self):
        self.together('serve')
        self.assertEqual([sum(x.startswith(w) for x in self.log()) for w in ('run -d', 'exec -d')], [1, 1])

    def test_everybody_waits_for_the_server(self):
        with ThreadPoolExecutor(2) as ex:
            first = ex.submit(self.call, 'serve')
            time.sleep(0.3)
            self.call('serve')
            self.assertTrue(os.path.exists(os.path.join(self.t, 'buildroot', 'try', 'q', 'heartbeat')))
            first.result()

    def test_reason(self):
        open(os.path.join(self.t, 'broken'), 'w').close()
        r = self.call('ensure')
        self.assertEqual(r.returncode, 1)
        self.assertIn('no room left', r.stderr)

    def test_old_lock(self):
        d = os.path.join(self.t, 'work', '.cbox.lock')
        os.mkdir(d)
        os.utime(d, (time.time() - 600,) * 2)
        self.assertEqual(self.call('ensure').returncode, 0)


if __name__ == '__main__':
    unittest.main()
