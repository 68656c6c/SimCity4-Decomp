"""Build the STLport 4.5.3 objects the project links, in the build container.

    python tools/build_stlport.py [--only 453_vc70|453]   build and install
    python tools/build_stlport.py --check [--only ...]    build, but only compare with what is installed
    python tools/build_stlport.py --state                 are the installed objects there and up to date? (no build)

  buildroot/ThirdParty/stlport453_vc70/vc70_*.obj
      the game's STLport library (0x9DC720-0x9EEB70): the unmodified sources and headers of
      buildroot/ThirdParty/STLport-4.5.3, built by their own makefile (nmake /f vc7.mak release_static)
      with Visual C++ .NET 2002 (cl 13.00.9466, ThirdParty/VC70), taken out of the static library it makes.
      The one thing left out is /YX: automatic precompiled headers stop this compiler in the
      container, and they do not change the code.
  buildroot/ThirdParty/stlport453/*.obj
      32 of these sources with cl 13.10 (the same options plus /Gy), a stand-in for 42 copies of library templates
      outside that range: the original has them from objects that use STLport; which ones is open. A small config
      overlay sets _STLP_USE_STATIC_LIB and _STLP_NO_EXTENSIONS and has the cl 7.1 fix in
      config/stl_msvc.h (4.5.x only knows MSVC up to 1300).

Both run in a scratch copy under buildroot/try/; the sources are never modified. Each installed set has a file
built_from.txt with the fingerprint of its sources and options: when these change, --state, `./sc4 doctor` and
tools/build.sh say that the objects are old, and `./sc4 setup` builds them again. --check ignores time stamps
and debug records; everything else must be the same byte for byte.
"""
import hashlib
import os
import re
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402

ROOT, BR = layout.ROOT, layout.BUILDROOT
TP = os.path.join(BR, 'ThirdParty')
SRC = os.path.join(TP, 'STLport-4.5.3')
TRY = os.path.join(BR, 'try')
VSVARS = r'call "C:\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat" >nul'
VC70 = r'C:\SimCity4\ThirdParty\VC70'
# (cl also needs Common7\IDE: mspdb70.dll, msvcr70.dll; as build.bat's :vc70src)
VC70_ENV = [r'set PATH=%s\Vc7\bin;%s\Common7\IDE;%%PATH%%' % (VC70, VC70),
            r'set INCLUDE=%s\Vc7\include;%s\Vc7\PlatformSDK\include' % (VC70, VC70),
            r'set LIB=%s\Vc7\lib;%s\Vc7\PlatformSDK\lib' % (VC70, VC70)]
CFLAGS_453 = ('/nologo /c /W3 /GR /GX /DWIN32 /D_WINDOWS /D_STLP_NO_FORCE_INSTANTIATE '
              '/FI vc_warning_disable.h /D_MBCS /MT /O2 /DNDEBUG /Gy')
STAMP = 'built_from.txt'
NMAKE_VC70 = (r'nmake /nologo /f vc7.mak release_static "CXXFLAGS_RELEASE_static=$(FLAGS_COMMON_static) /MT '
              r'$(FLAGS_NDEBUG) /Fo$(RELEASE_OBJDIR_static)\\ /Fd$(RELEASE_OBJDIR_static)\\"')


def bash():
    """sh on Windows hosts lives in Git for Windows; elsewhere it is on PATH (tools/shell.py)."""
    from shell import sh_exe
    return sh_exe()


def in_container(bat_name, lines):
    """Write buildroot/try/<bat_name> and run it in this checkout's build container."""
    os.makedirs(TRY, exist_ok=True)         # not in a fresh clone
    with open(os.path.join(TRY, bat_name), 'w', newline='\r\n') as f:
        f.write('@echo off\n' + VSVARS + '\n' + '\n'.join(lines) + '\n')
    r = subprocess.run([bash(), os.path.join(ROOT, 'tools', 'cbox.sh'), 'run', 'cmd', '/c',
                        'C:\\SimCity4\\try\\' + bat_name], cwd=ROOT, capture_output=True, text=True, errors='replace')
    return r.returncode, r.stdout + r.stderr


def fresh_copy(src, dst, parts):
    if os.path.exists(dst):
        shutil.rmtree(dst)
    for p in parts:
        s = os.path.join(src, p)
        (shutil.copytree if os.path.isdir(s) else shutil.copy2)(s, os.path.join(dst, p))


# ------------------------------------------------------------------ comparison
def obj_key(data):
    """What of a COFF object can reach the executable: every non-debug section's header
    fields, raw data and relocations, plus the symbol and string tables. Left out: the
    TimeDateStamp and the .debug$S/.debug$T sections (object path, PDB GUID); the build
    links without /DEBUG, so the linker discards those."""
    import struct
    if len(data) < 20:
        return data
    nsec, _, symptr, nsym = struct.unpack_from('<HIII', data, 2)
    strtab = data[symptr + 18 * nsym:]

    def sym_name(e):
        if e[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', e, 4)[0]
            return strtab[off:strtab.index(b'\0', off)]
        return e[:8].rstrip(b'\0')
    # symbols, by index; .file records (source and header paths) are left out, and relocations
    # are compared by the symbol they name, so the index shift those paths cause does not count
    syms, i = {}, 0
    while i < nsym:
        e = data[symptr + 18 * i:symptr + 18 * i + 18]
        value, secnum, typ, cls, naux = struct.unpack_from('<IhHBB', e, 8)
        if cls != 103:                                   # IMAGE_SYM_CLASS_FILE
            syms[i] = (sym_name(e), value, secnum, typ, cls)
        i += 1 + naux
    parts = []
    for i in range(nsec):
        o = 20 + 40 * i
        name = data[o:o + 8]
        size, ptr, rptr, _, nrel, _, ch = struct.unpack_from('<IIIIHHI', data, o + 16)
        if name.startswith(b'.debug'):
            continue
        rel = [(struct.unpack_from('<I', data, rptr + 10 * k)[0], syms.get(struct.unpack_from('<I', data, rptr + 10 * k + 4)[0]),
                struct.unpack_from('<H', data, rptr + 10 * k + 8)[0]) for k in range(nrel)]
        body = data[ptr:ptr + size] if ptr else b''
        if name.rstrip(b'\0') == b'.sxdata':           # safe-SEH handler list: symbol indices
            body = repr([syms.get(struct.unpack_from('<I', body, k)[0]) for k in range(0, len(body) - 3, 4)]).encode()
        parts.append(repr((name, size, ch, body, rel)).encode())
    parts.append(repr(sorted(v for v in syms.values() if not v[0].startswith(b'.debug'))).encode())
    return b''.join(parts)


def exact_key(data):
    return data[:4] + b'\0\0\0\0' + data[8:] if len(data) > 8 else data


def ar_members(path):
    """name -> data of the object members of a COFF archive (linker members skipped)."""
    data = open(path, 'rb').read()
    assert data[:8] == b'!<arch>\n', path
    i, names, out, longnames = 8, [], {}, b''
    while i + 60 <= len(data):
        hdr = data[i:i + 60]
        name, size = hdr[:16].decode('latin1').strip(), int(hdr[48:58])
        body = data[i + 60:i + 60 + size]
        if name == '//':
            longnames = body
        elif name != '/':
            if name.startswith('/') and name[1:].isdigit():
                off = int(name[1:])
                name = longnames[off:longnames.index(b'\0', off)].decode('latin1')
            out[name.rstrip('/').replace('\\', '/').split('/')[-1]] = body
        i += 60 + size + (size & 1)
    return out


def same_objects(old, new):
    """(equal, report) for two {name: data} maps, timestamps ignored."""
    names = sorted(set(old) | set(new))
    diff = [n for n in names if n not in old or n not in new or obj_key(old[n]) != obj_key(new[n])]
    exact = sum(1 for n in names if n in old and n in new and exact_key(old[n]) == exact_key(new[n]))
    return not diff, '%d objects, %d differ in code/data/relocations/symbols%s; %d identical byte for byte' % (
        len(names), len(diff), (': ' + ' '.join(diff[:10])) if diff else '', exact)


# ------------------------------------------------------------------ STLport 4.5.3
def overlay_453(S):
    """{path: text} of the three config files of the overlay for cl 13.10 (see the module docstring)."""
    def read(rel):
        with open(os.path.join(S, 'stlport', rel), newline='', encoding='latin-1') as f:
            return f.read()
    t = read('config/stl_msvc.h')
    t = re.sub(r'(?m)^# if \(_MSC_VER <= 1300\) *(\r?)$', r'# if (_MSC_VER <= 1310)\1', t)
    t = re.sub(r'(?m)^#  define _STLP_NO_TYPENAME_ON_RETURN_TYPE 1 *(\r?)$',
               r'# if (_STLP_MSVC <= 1300)\1\n#  define _STLP_NO_TYPENAME_ON_RETURN_TYPE 1\1\n# endif\1', t)
    return {'stl/_site_config.h': re.sub(r'(?m)^// *# *define _STLP_USE_STATIC_LIB', '# define _STLP_USE_STATIC_LIB',
                                         read('stl/_site_config.h')),
            'stl_user_config.h': re.sub(r'(?m)^// *define _STLP_NO_EXTENSIONS.*', '#define _STLP_NO_EXTENSIONS 1',
                                        read('stl_user_config.h')),
            'config/stl_msvc.h': t}


def build_453_vc70():
    """(the library's {name: object} or None, log)"""
    if not os.path.exists(os.path.join(TP, 'VC70', 'Vc7', 'bin', 'cl.exe')):
        return None, 'buildroot/ThirdParty/VC70 is missing: run ./sc4 setup'
    work = os.path.join(TRY, 'stl453_vc7mak')
    fresh_copy(SRC, work, ['src', 'stlport'])
    rc, log = in_container('job_stl453_vc7mak.bat', VC70_ENV + [r'cd /d C:\SimCity4\try\stl453_vc7mak\src', NMAKE_VC70])
    lib = os.path.join(work, 'lib', 'stlport_vc7_static.lib')
    objs = {'vc70_' + n: d for n, d in ar_members(lib).items()} if os.path.exists(lib) else None
    shutil.rmtree(work, ignore_errors=True)
    return objs, log


def build_453():
    work = os.path.join(TRY, 'stl453_build')
    fresh_copy(SRC, work, ['src', 'stlport'])
    for rel, text in overlay_453(SRC).items():
        p = os.path.join(work, 'ovl', rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', newline='', encoding='latin-1') as f:
            f.write(text)
    # objects go to the folder the shipped set was compiled into: cl records the object's path in
    # .debug$S, so the same path makes the objects identical byte for byte (timestamps aside)
    out = os.path.join(TRY, 'stl1_4.5.3_o2')
    if os.path.exists(out):
        shutil.rmtree(out)
    os.makedirs(out)
    stems = sorted(f[:-4] for f in os.listdir(os.path.join(SRC, 'src')) if f.endswith('.cpp'))
    W, O = r'C:\SimCity4\try\stl453_build', r'C:\SimCity4\try\stl1_4.5.3_o2'
    lines = [r'cd /d %s\src' % W]
    lines += [r'cl %s /I %s\ovl /I %s\stlport /Fo%s\%s.obj %s.cpp >%s\%s.log 2>&1 || echo FAIL %s'
              % (CFLAGS_453, W, W, O, b, b, O, b, b) for b in stems]
    rc, log = in_container('job_stl453.bat', lines)
    built = {f: open(os.path.join(out, f), 'rb').read() for f in os.listdir(out) if f.endswith('.obj')}
    return (built if len(built) == len(stems) else None), '%d of %d objects built\n%s' % (len(built), len(stems), log)


# ------------------------------------------------------------------ installed sets
# name for --only -> (folder in ThirdParty, builder, options that make it, marker of build.bat's copy, what it is)
SETS = {
    '453_vc70': ('stlport453_vc70', build_453_vc70, lambda: NMAKE_VC70, 'stlport453_vc7mak.done',
                 'the STLport 4.5.3 library, from Visual C++ .NET 2002'),
    '453': ('stlport453', build_453, lambda: CFLAGS_453 + repr(sorted(overlay_453(SRC).items())).replace(r'\r\n', r'\n'),
            'stlport453.done', 'STLport 4.5.3 objects from cl 13.10, for copies outside the library'),
}


def fingerprint(only):
    """of the sources and options `only` is built from (line ends do not count: git may change them)"""
    h = hashlib.sha256(SETS[only][2]().encode())
    for part in ('src', 'stlport'):
        for d, dirs, files in os.walk(os.path.join(SRC, part)):
            dirs.sort()
            for f in sorted(files):
                p = os.path.join(d, f)
                with open(p, 'rb') as fh:
                    data = fh.read().replace(b'\r\n', b'\n')
                h.update(('%s %d\n' % (os.path.relpath(p, SRC).replace(os.sep, '/'), len(data))).encode() + data)
    return h.hexdigest()[:16]


def objects_in(dst):
    return sorted(f for f in os.listdir(dst) if f.endswith('.obj')) if os.path.isdir(dst) else []


def state(only):
    """'ok', 'missing' or 'old' (built from other sources or options, or files lost since)"""
    dst = os.path.join(TP, SETS[only][0])
    objs = objects_in(dst)
    if not objs:
        return 'missing'
    try:
        with open(os.path.join(dst, STAMP)) as f:
            have = f.readline().split()
    except OSError:
        return 'old'
    return 'ok' if have == [fingerprint(only), str(len(objs))] else 'old'


def install(only, objs):
    dst = os.path.join(TP, SETS[only][0])
    os.makedirs(dst, exist_ok=True)
    stamp = os.path.join(dst, STAMP)
    for f in [stamp] + [os.path.join(dst, f) for f in objects_in(dst)]:
        if os.path.exists(f):
            os.remove(f)
    for f, data in objs.items():
        with open(os.path.join(dst, f), 'wb') as fh:
            fh.write(data)
    with open(stamp, 'w', newline='') as f:         # last: an interrupted run leaves an old set, not a good one
        f.write('%s %d\n' % (fingerprint(only), len(objs)))
    done = os.path.join(BR, 'SC4000Projects', 'Ep1', 'out', 'ReleaseSRT', 'obj', 'libsrc', SETS[only][3])
    if os.path.exists(done):                        # (build.bat copies the objects again)
        os.remove(done)


def make(only, check=False):
    """Build one set; (ok, message)"""
    folder, build, _options, _done, what = SETS[only]
    dst = os.path.join(TP, folder)
    objs, log = build()
    if not objs:
        return False, 'building %s failed: %s' % (what, log[-1500:])
    if not check:
        install(only, objs)
        return True, 'installed %d objects in %s' % (len(objs), os.path.relpath(dst, ROOT))
    have = {f: open(os.path.join(dst, f), 'rb').read() for f in objects_in(dst)}
    if not have:
        return False, 'nothing installed to compare with (%s)' % dst
    ok, rep = same_objects(have, objs)
    return ok, '%s, built vs installed: %s' % (what, rep)


def main():
    a = sys.argv[1:]
    only = a[a.index('--only') + 1] if '--only' in a else None
    if only and only not in SETS:
        sys.exit('--only takes %s' % ' or '.join(SETS))
    ok_all = True
    for name in [only] if only else list(SETS):
        if '--state' in a:
            st = state(name)
            ok, msg = st == 'ok', 'buildroot/ThirdParty/%s (%s): %s' % (SETS[name][0], SETS[name][4], st)
        else:
            ok, msg = make(name, '--check' in a)
        print(msg)
        ok_all &= ok
    if '--state' in a and not ok_all:
        print('run ./sc4 setup: it builds these again')
    sys.exit(0 if ok_all else 1)


if __name__ == '__main__':
    main()
