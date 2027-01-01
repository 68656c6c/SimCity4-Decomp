#!/usr/bin/env python
"""clang-tidy suggestions for sources (docs/linting.md): ./sc4 lint [--all] [--json] FILE... | ./sc4 lint --setup

Suggestions only. Nothing is ever fixed automatically, a finding is no fault, and an edit made for one must be
checked for equal bytes. --all adds the bugprone-* checks and every magic number (mostly noise).
--setup copies the VC 7.1 and Platform SDK headers out of the build image into .local/lint/ (once).
Exit codes: 0 linted (with or without findings), 2 usage, 3 a file did not parse, 5 something is missing."""
import glob
import json
import os
import re
import shutil
import subprocess
import sys

from shell import SH

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HEADERS = os.path.join(ROOT, '.local', 'lint', 'vc7')
CONFIG = os.path.join(ROOT, 'tools', 'lint.yaml')
INSTALL = r'.local\uv\uv.exe pip install --python venv\Scripts\python.exe clang-tidy'
# clang-tidy.exe from PyPI needs the Microsoft C++ runtime; Windows has a copy here when none is installed
EDGE_RUNTIME = os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'Microsoft-Edge-WebView')
# bugprone checks that only repeat what the project's code does on purpose
EXTRA = ('bugprone-*,-bugprone-reserved-identifier,-bugprone-easily-swappable-parameters,'
         '-bugprone-macro-parentheses,-bugprone-suspicious-include')
FINDING = re.compile(r'^(.*?):(\d+):(\d+): (warning|error): (.*) \[([\w.,-]+)\]$')


def find_tidy():
    """The clang-tidy program: SC4_CLANG_TIDY, the venv's PyPI wheel, then PATH; None when there is none."""
    if 'SC4_CLANG_TIDY' in os.environ:
        p = os.environ['SC4_CLANG_TIDY']
        return p if os.path.isfile(p) else None
    wheel = glob.glob(os.path.join(ROOT, 'venv', '*', 'site-packages', 'clang_tidy', 'data', 'bin', 'clang-tidy.exe'))
    wheel += glob.glob(os.path.join(ROOT, 'venv', 'lib', '*', 'site-packages', 'clang_tidy', 'data', 'bin', 'clang-tidy'))
    return wheel[0] if wheel else shutil.which('clang-tidy')


def compile_args():
    """The build's preprocessor settings for clang. GNU driver and C++98: clang-cl starts at C++14, which
    rejects the old headers."""
    with open(os.path.join(ROOT, 'reconstruction', 'flags.rsp')) as f:
        defines = ['-D' + x[2:] for x in f.read().split() if x.startswith('/D')]
    args = ['--target=i686-pc-windows-msvc', '-fms-compatibility-version=13.10', '-fms-extensions', '-std=c++98',
            '-nostdinc', '-w', '-Wno-invalid-token-paste'] + defines       # STLport pastes a '/' into paths
    for d in ('reconstruction/include', 'reconstruction/include/stl', 'buildroot/ThirdParty/STLport-4.6.0/stlport'):
        args.append('-I' + os.path.join(ROOT, d))
    # STLport includes the compiler's headers as "../include/x", so that folder has to be named include
    for d in ('include', 'psdk'):
        args += ['-isystem', os.path.join(HEADERS, d)]
    return args


def parse(output, every):
    """clang-tidy's output -> (findings, errors). Without `every`, a magic number is reported only when it is
    written as a hex number of four digits or more (ids, flags, file tags)."""
    findings, errors, seen = [], [], set()
    for line in output.splitlines():
        m = FINDING.match(line.strip())
        if not m:
            continue
        path, row, col, kind, text, check = m.groups()
        check = check.split(',')[0]
        if kind == 'error' or check.startswith('clang-diagnostic'):
            errors.append('%s:%s: %s' % (path, row, text))
            continue
        if check == 'readability-magic-numbers' and not every and not re.match(r'0[xX][0-9a-fA-F]{4}', text):
            continue
        if (path, row, check, text) not in seen:
            seen.add((path, row, check, text))
            findings.append({'file': path, 'line': int(row), 'column': int(col), 'check': check, 'message': text})
    return findings, errors


def lint(tidy, path, every):
    env = dict(os.environ)
    if os.name == 'nt' and os.path.isdir(EDGE_RUNTIME):
        env['PATH'] = env.get('PATH', '') + os.pathsep + EDGE_RUNTIME       # last: an installed runtime wins
    cmd = [tidy, path, '--config-file=' + CONFIG, '--quiet'] + (['--checks=' + EXTRA] if every else [])
    p = subprocess.run(cmd + ['--'] + compile_args(), capture_output=True, text=True, errors='replace', env=env)
    findings, errors = parse(p.stdout, every)
    if p.returncode and not errors:
        why = p.stderr.strip() or 'exit code %d' % p.returncode
        if p.returncode & 0xffffffff == 0xC0000135:
            why = 'clang-tidy cannot start: install the Microsoft Visual C++ Redistributable (x64)'
        errors.append(why)
    return findings, errors


def setup():
    """Copy the compiler's headers out of the build container (they are not ours to commit)."""
    stage = os.path.join(ROOT, 'buildroot', 'try', 'lintinc')
    script = stage + '.cmd'
    os.makedirs(os.path.dirname(stage), exist_ok=True)
    vc = r'C:\Program Files (x86)\Microsoft Visual Studio .NET 2003\Vc7'
    with open(script, 'w') as f:
        f.write('@echo off\n')
        for src, dst in (('include', 'include'), (r'PlatformSDK\Include', 'psdk')):
            f.write('robocopy "%s\\%s" "C:\\SimCity4\\try\\lintinc\\%s" /E /NFL /NDL /NJH /NJS /NP >nul\n' % (vc, src, dst))
        f.write('exit /b 0\n')
    try:
        env = dict(os.environ, MSYS_NO_PATHCONV='1')
        p = subprocess.run([SH, 'tools/cbox.sh', 'run', 'cmd', '/c', r'C:\SimCity4\try\lintinc.cmd'], cwd=ROOT, env=env)
        if p.returncode or not os.path.isfile(os.path.join(stage, 'include', 'stddef.h')):
            print('lint: could not copy the headers from the build container (./sc4 doctor)')
            return 5
        shutil.rmtree(HEADERS, ignore_errors=True)
        os.makedirs(os.path.dirname(HEADERS), exist_ok=True)
        shutil.move(stage, HEADERS)
    finally:
        os.remove(script)
        shutil.rmtree(stage, ignore_errors=True)
    print('lint: headers are in %s' % os.path.relpath(HEADERS, ROOT))
    return 0


def main(argv):
    flags = {a for a in argv if a.startswith('-')}
    files = [a for a in argv if not a.startswith('-')]
    if flags - {'--all', '--json', '--setup'} or not (files or '--setup' in flags):
        print(__doc__)          # this also refuses clang-tidy's --fix
        return 2
    if '--setup' in flags:
        code = setup()
        if code or not files:
            return code
    tidy = find_tidy()
    missing = []
    if not tidy:
        missing.append('clang-tidy is not installed (optional). To install it: ' + INSTALL)
    if not os.path.isfile(os.path.join(HEADERS, 'include', 'stddef.h')):
        missing.append('the compiler headers are not copied yet: ./sc4 lint --setup')
    missing += ['no such file: ' + f for f in files if not os.path.isfile(f)]
    if missing:
        print('\n'.join('lint: ' + m for m in missing))
        return 5
    findings, errors = [], []
    for path in files:
        got, bad = lint(tidy, path, '--all' in flags)
        if bad:
            errors += ['%s: %s' % (path, bad[0])]       # findings of a file that did not parse are unreliable
        else:
            findings += got
    if '--json' in flags:
        print(json.dumps({'findings': findings, 'errors': errors,
                          'next': 'suggestions only: after an edit, prove that the bytes are the same'}))
    else:
        for f in findings:
            print('%(file)s:%(line)d:%(column)d: %(message)s [%(check)s]' % f)
        for e in errors:
            print('NOT PARSED ' + e)
        print('%d suggestion(s) in %d file(s). Check every edit for equal bytes (docs/linting.md).'
              % (len(findings), len(files) - len(errors)))
    return 3 if errors else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
