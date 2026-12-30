"""tools/dec.sh in one Python process (docs/latency.md): the same files, the same batch file from the same template,
the same job in the same container, the same check.py call and the same output. What it leaves out is the two dozen
helper processes dec.sh starts on the host (head, grep, sed, md5sum, a Python for flagcheck.py, a shell and a Python
for cbox.sh and cjob.py), and it can take the object from tools/objcache.py when an identical compile was done before.

Used only when SC4_FASTDEC=1 or SC4_OBJCACHE is set: tools/dec.sh then hands over to this file, and tools/var.py
calls run() without starting a shell. Neither set: dec.sh works as it always did.

    python tools/decfast.py <file.cpp> [check.py options]
"""
import itertools
import os
import re
import shutil
import subprocess
import sys
import time

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(D, 'tools'))
import cjob  # noqa: E402
import flagcheck  # noqa: E402
import objcache  # noqa: E402
import timing  # noqa: E402

R = os.path.join(D, 'buildroot')
TRY = os.path.join(R, 'try')
EP1 = os.path.join(R, 'SC4000Projects', 'Ep1')
SP = '[ \t\n\r\f\v]'                         # grep's [[:space:]]
VC6_DEFAULT = '/Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl'
VC70_DEFAULT = '/G5 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl'
_count = itertools.count()


def wanted():
    return os.environ.get('SC4_FASTDEC', '') not in ('', '0', 'off', 'no') or objcache.enabled()


def first_line(path):
    """what `head -1` prints, without the line feed"""
    with open(path, 'rb') as f:
        return f.readline().decode('latin-1').rstrip('\n')


def has(first, word):
    return re.match(r'// flags:.*%s%s(%s|$)' % (SP, word, SP), first, re.S) is not None


def options(first):
    """the words of the flags line that start with a slash (dec.sh: sed, tr, grep '^/', tr)"""
    return ''.join(w + ' ' for w in re.sub(r'^// flags:', '', first).split(' ') if w.startswith('/'))


def plan(first):
    """(template, response file, extra options, error) for a first line, chosen in dec.sh's order"""
    rsp = 'flags_o1.rsp' if first.startswith('// flags: o1') else 'flags.rsp'
    if has(first, 'od'):
        rsp = 'flags_od.rsp'
    extra = '/EHsc' if has(first, 'eh') else ''
    tmpl, err = 'dec_template.bat', None
    if has(first, 'icl'):
        tmpl, extra = 'dec_template_icl.bat', options(first)
    if has(first, 'vc6'):
        tmpl, extra = 'dec_template_vc6.bat', options(first) or VC6_DEFAULT
    if has(first, 'vc6pp'):
        if not os.path.isfile(os.path.join(R, 'ThirdParty', 'VC6PP', 'BIN', 'C2.DLL')) or \
                not os.path.isfile(os.path.join(R, 'ThirdParty', 'VC6', 'BIN', 'CL.EXE')):
            err = 'error: buildroot/ThirdParty/VC6PP (Visual C++ 6 Processor Pack) or VC6 is missing: run ./sc4 setup'
        tmpl, extra = 'dec_template_vc6pp.bat', options(first) or VC6_DEFAULT
    if has(first, 'vc70'):
        if not os.path.isfile(os.path.join(R, 'ThirdParty', 'VC70', 'Vc7', 'bin', 'cl.exe')):
            err = 'error: buildroot/ThirdParty/VC70 (Visual C++ .NET 2002) is missing: run ./sc4 setup'
        tmpl, extra = 'dec_template_vc70.bat', options(first) or VC70_DEFAULT
    return tmpl, rsp, extra, err


def job_text(tmpl, stem, base, rsp, extra):
    """the batch file dec.sh's sed makes from a template (bytes)"""
    with open(os.path.join(D, 'tools', tmpl), 'rb') as f:
        t = f.read()
    for a, b in (('@STEM@', stem), ('@BASE@', base), ('@RSP@', rsp), ('@EXTRA@', extra)):
        t = t.replace(a.encode(), b.encode('latin-1'))
    return t


def _put(src, dst):
    tmp = '%s.%d_%d.tmp' % (dst, os.getpid(), next(_count))
    shutil.copyfile(src, tmp)
    for i in range(20):
        try:
            os.replace(tmp, dst)
            return
        except PermissionError:               # a compile has it open (Windows)
            time.sleep(0.05)
    shutil.copyfile(tmp, dst)
    os.remove(tmp)


def sync_headers():
    """buildroot/try/include gets the headers of reconstruction/include that differ from its own (dec.sh copies all of
    them when a hash over them changed). dec.sh's stamp is dropped when anything was copied, so it copies again itself."""
    copied = 0
    for sub in ('', 'models'):
        a, b = os.path.join(D, 'reconstruction', 'include', sub), os.path.join(TRY, 'include', sub)
        try:
            names = [f for f in os.listdir(a) if f.endswith('.h')]
        except OSError:
            continue
        os.makedirs(b, exist_ok=True)
        for f in names:
            try:
                with open(os.path.join(a, f), 'rb') as x:
                    new = x.read()
            except OSError:
                continue
            try:
                with open(os.path.join(b, f), 'rb') as x:
                    same = x.read() == new
            except OSError:
                same = False
            if not same:
                _put(os.path.join(a, f), os.path.join(b, f))
                copied += 1
    if copied:
        try:
            os.remove(os.path.join(D, 'work', '.dec_inc_stamp'))
        except OSError:
            pass
    return copied


def cache_key(src_in_try, obj_in_try, base, bat):
    """the hash of all that this compile reads (tools/objcache.py), or None when that cannot be told"""
    k = objcache.Key()
    k.add('tools', objcache.tools_digest())
    k.add('compiler', objcache.compiler_id())
    if not k.ok:
        return None
    k.add('batch file', bat)
    incs, hashed = objcache.command_key(k, [bat.decode('latin-1')], EP1, skip=(src_in_try, obj_in_try, EP1))
    try:
        with open(src_in_try, 'rb') as f:
            text = f.read()
    except OSError:
        return None
    k.add('source name', base)
    k.add('source', text)
    local = objcache.local_includes(text.decode('latin-1'), TRY, incs, hashed)
    if local is None:
        return None
    for p, d in local:
        k.add('beside ' + os.path.relpath(p, R).replace(os.sep, '/'), d)
    return k.hex()


def serve():
    """tools/cbox.sh `serve`: start the container's job server when its heartbeat is older than a minute"""
    try:
        if time.time() - os.path.getmtime(cjob.HB) < 60:
            return
    except OSError:
        pass
    from shell import SH
    subprocess.run([SH, os.path.join(D, 'tools', 'cbox.sh'), 'serve'], cwd=D, env=dict(os.environ, MSYS_NO_PATHCONV='1'))


def compile_job(jobw, timeout):
    """run the batch file in the container; what it printed"""
    serve()
    got = []
    try:
        cjob.run(jobw, timeout=timeout, capture=got)
    except OSError as e:                       # no docker on this machine
        got.append('error: the build container did not run: %s\n' % e)
    return ''.join(got)


def run(src, args=(), timeout=3600):
    """What `sh tools/dec.sh src args...` prints (stdout and stderr in one text), and its exit code."""
    out = []
    timing.mark('dec start ' + os.path.basename(src))
    why = flagcheck.problem(src) if os.path.exists(src) else None
    if why:
        return 'error: refused %s: %s\n' % (src, why), 1
    if not os.path.isfile(src):
        return "cp: cannot stat '%s': No such file or directory\n" % src, 1
    base = os.path.basename(src)
    stem = os.path.splitext(base)[0]
    tmpl, rsp, extra, err = plan(first_line(src))
    if err:
        return err + '\n', 1
    os.makedirs(TRY, exist_ok=True)
    sync_headers()
    src_try, obj_try = os.path.join(TRY, base), os.path.join(TRY, stem + '.obj')
    try:
        shutil.copyfile(src, src_try)
    except OSError as e:
        return 'cp: cannot open %s: %s\n' % (src, e), 1
    bat = job_text(tmpl, stem, base, rsp, extra)
    timing.mark('dec prepared')
    key = cache_key(src_try, obj_try, base, bat) if objcache.enabled() else None
    got = objcache.get(key, obj_try, base) if objcache.enabled() else None
    if objcache.enabled():
        timing.mark('dec cache %s' % ('hit' if got is not None else 'miss'))
    if got is not None:
        out.append(got.decode('utf-8', 'replace'))
    else:
        job = 'job_dec_%d_%d.bat' % (os.getpid(), next(_count))
        with open(os.path.join(TRY, job), 'wb') as f:
            f.write(bat)
        try:
            text = compile_job('C:\\SimCity4\\try\\' + job, timeout)
        finally:
            try:
                os.remove(os.path.join(TRY, job))
            except OSError:
                pass
        out.append(text)
        timing.mark('dec compiled')
        # (only what a compile made from inputs that are still the same is kept, and never a failed compile)
        if key and os.path.isfile(obj_try) and cache_key(src_try, obj_try, base, bat) == key:
            objcache.put(key, obj_try, text.encode('utf-8', 'replace'), base)
    objcache.save_memo()
    work_obj = os.path.join(D, 'work', stem + '.obj')
    try:
        os.makedirs(os.path.join(D, 'work'), exist_ok=True)
        shutil.copyfile(obj_try, work_obj)
    except OSError:
        out.append("cp: cannot stat '%s': No such file or directory\n" % obj_try)
        return ''.join(out), 1
    r = subprocess.run([sys.executable, os.path.join(D, 'tools', 'check.py'), work_obj, '--hints', src] + list(args),
                       cwd=os.getcwd(), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    lines = r.stdout.decode(errors='replace').splitlines(True)
    out += [l for l in lines if 'platform independent' not in l]
    timing.mark('dec checked')
    return ''.join(out), 0 if any('platform independent' not in l for l in lines) else 1      # (grep -v's exit code)


if __name__ == '__main__':
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(2)
    text, rc = run(sys.argv[1], sys.argv[2:])
    sys.stdout.write(text)
    sys.stdout.flush()
    sys.exit(rc)
