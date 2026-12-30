"""The equivalence prover's stored verdicts, for the packet.

    python tools/eqscan.py rescan [status ...] [--region game] [--max BYTES]    scan the open pool, store the verdicts
    python tools/eqscan.py show <VA> [VA ...]                                   the packet line of a function
    python tools/eqscan.py stats                                                how many stored rows are current

tools/equiv.py proves a draft functionally identical to the original or reports why it could not; its
`--scan` writes one row per function. `rescan` runs that scanner unchanged (statuses near and draft, region
game unless told otherwise; it needs work/reference.exe and the build container) and stores its rows in
work/equiv_open.tsv with two more columns: the sha256 of the draft that was scanned and the day. Rows of
functions the run did not reach stay as they were. `--max BYTES` is the scanner's: the largest function size
in bytes that is scanned, not a number of functions. A rescan also updates the tracked work/equiv_cache.tsv
(the prover's own cache of results per draft): commit it with work/equiv_open.tsv. The scanner's table
work/equiv_open_scan.tsv is an intermediate file and is removed after the run.

A stored verdict is shown only when it is about the current best draft: the row names the function's
current best_file and that file still has the stored sha256. The older scan work/equiv_game_near.tsv has no
hash; it is read only with SC4_EQUIV_LEGACY=1, and then a row counts when it names the current best_file.

The packet line (SC4_EQUIV_LINE=0 turns it off):
  EQUIV    "proven equivalent: residue only". The draft does what the original does (under the prover's
           assumptions, tools/equiv.py); what is left is registers, slots or order, not wrong code.
  NOPROOF  shown only when the reason is a located difference (LOCATED, with "@ orig <addr>"). A NOPROOF
           is not proof of a difference: the line says so. Reasons that only say what the prover cannot
           do (timeouts, unsupported frames, unresolved targets, joins) are never shown.
"""
import hashlib
import os
import re
import subprocess
import sys
import time

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STORE = os.path.join('work', 'equiv_open.tsv')
LEGACY = os.path.join('work', 'equiv_game_near.tsv')
COLS = ['va', 'status', 'size', 'result', 'best_file', 'best_sha', 'scanned', 'reason']
LOCATED = re.compile(r'(different memory reads|branch conditions differ|memory effects differ|return value differs|'
                     r'ret \d+ vs ret \d+|control flow differs|tail jump differs)\b.* @ orig 0x[0-9A-Fa-f]+', re.S)
_T = {}


def sha(path):
    try:
        with open(path, 'rb') as f:
            return hashlib.sha256(f.read()).hexdigest()
    except OSError:
        return ''


def read(path):
    """{VA: row dict} of a scan table (the scanner's six columns or the stored eight); {} when it is not there."""
    rows = {}
    try:
        with open(path, encoding='utf-8', errors='replace') as f:
            head = next(f).rstrip('\n').split('\t')
            for line in f:
                c = line.rstrip('\n').split('\t')
                if len(c) >= 5:
                    r = dict(zip(head, c + [''] * (len(head) - len(c))))
                    rows[r['va'].upper().zfill(8)] = r
    except (OSError, StopIteration):
        pass
    return rows


def tables(root=D):
    if root not in _T:
        t = [read(os.path.join(root, STORE))]
        if os.environ.get('SC4_EQUIV_LEGACY') == '1':
            t.append(read(os.path.join(root, LEGACY)))
        _T[root] = t
    return _T[root]


def current(row, root=D):
    """The stored scan row that is about the current best draft of the fndb row, or None."""
    va, bf = row['va'].upper().zfill(8), row.get('best_file') or ''
    if not bf:
        return None
    for t in tables(root):
        r = t.get(va)
        if not r or r.get('best_file') != bf:
            continue
        if 'best_sha' in r:
            if not r['best_sha'] or r['best_sha'] != sha(os.path.join(root, bf)):
                continue
        return r
    return None


def line(row, root=D):
    """The packet line for an fndb row, or '' (nothing stored for the current draft, or nothing worth showing)."""
    if os.environ.get('SC4_EQUIV_LINE') == '0':
        return ''
    r = current(row, root)
    if not r:
        return ''
    when = 'scan of %s' % r['scanned'] if r.get('scanned') else 'older scan without a hash, same best_file name'
    if r.get('result') == 'EQUIV':
        return ('equivalence (tools/equiv.py, %s): proven equivalent: residue only. The best draft does what the '
                'original does; what is left is registers, slots or order, not wrong code.' % when)
    m = LOCATED.search(r.get('reason') or '')
    if r.get('result') == 'NOPROOF' and m:
        return ('equivalence (tools/equiv.py, %s): not proven; first located difference (a lead, not proof of '
                'wrong code): %s' % (when, ' '.join(r['reason'].split())[:400]))
    return ''


def merge(old, new, shas, day):
    """Stored rows after a scan: `new` (the scanner's rows) with the sha taken before the scan and the day,
    plus every row of `old` the scan did not reach."""
    rows = dict(old)
    for va, r in new.items():
        rows[va] = dict(r, best_sha=shas.get(r.get('best_file', ''), ''), scanned=day)
    return rows


def write(path, rows):
    tmp = path + '.tmp'
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(COLS) + '\n')
        for va in sorted(rows):
            f.write('\t'.join(' '.join(str(rows[va].get(c, '')).split()) if c == 'reason' else str(rows[va].get(c, ''))
                              for c in COLS) + '\n')
    os.replace(tmp, path)


def _remove(path):
    try:
        os.remove(path)
    except OSError:
        pass


def rescan(a, root=D):
    """Run `tools/equiv.py --scan` unchanged over the open pool and store its rows (module docstring)."""
    opts, sts, it = {'--region': 'game'}, [], iter(a)
    for x in it:
        if x in ('--region', '--max'):
            opts[x] = next(it, '')
        elif not x.startswith('--'):
            sts.append(x)
    sts = sts or ['near', 'draft']
    if not os.path.exists(os.path.join(root, 'work', 'reference.exe')):
        print('equiv rescan: work/reference.exe is not there (./sc4 doctor); nothing scanned, nothing stored')
        return 5
    import tried
    db = tried.load(root)
    shas = {r['best_file']: sha(os.path.join(root, r['best_file'])) for r in db.values()
            if r.get('region') == opts['--region'] and r.get('status') in sts and r.get('best_file')}
    raw = os.path.join('work', 'equiv_open_scan.tsv')
    cmd = [sys.executable, os.path.join('tools', 'equiv.py'), '--scan'] + sts + ['--region', opts['--region'], '--out', raw]
    if opts.get('--max'):
        cmd += ['--max', opts['--max']]
    rawp, store = os.path.join(root, raw), STORE.replace(os.sep, '/')
    _remove(rawp)                           # (what an interrupted run left is not this run's answer)
    try:
        rc = subprocess.run(cmd, cwd=root).returncode
        wrote = os.path.exists(rawp)
        new = read(rawp)
    finally:
        _remove(rawp)
    if rc:
        print('equiv rescan: the scanner failed (exit %d); %s is unchanged' % (rc, store))
        return rc
    if not wrote:
        print('equiv rescan: the scanner wrote no table (exit 0); %s is unchanged' % store)
        return 1
    if not new:
        print('equiv rescan: no function was selected (status %s, region %s%s); nothing scanned, %s is unchanged' % (
            ' '.join(sts), opts['--region'],
            ', --max %s: only functions of at most that many bytes' % opts['--max'] if opts.get('--max') else '', store))
        return 1
    rows = merge(read(os.path.join(root, STORE)), new, shas, time.strftime('%Y-%m-%d'))
    write(os.path.join(root, STORE), rows)
    n = sum(1 for r in new.values() if r.get('result') == 'EQUIV')
    print('stored %d rows in %s (%d scanned now: %d EQUIV, %d with a located difference)' % (
        len(rows), STORE.replace(os.sep, '/'), len(new), n,
        sum(1 for r in new.values() if r.get('result') == 'NOPROOF' and LOCATED.search(r.get('reason') or ''))))
    return 0


def main(a=None):
    a = list(sys.argv[1:] if a is None else a)
    if a[:1] == ['rescan']:
        return rescan(a[1:])
    if a[:1] not in (['show'], ['stats']):
        print(__doc__.split('\n\n')[1])
        return 2
    import tried
    db = tried.load()
    if a[0] == 'show':
        for x in a[1:]:
            va = x.upper().replace('0X', '').zfill(8)
            print('%s: %s' % (va, (line(db[va]) or 'nothing stored for the current best draft') if va in db
                              else 'not a function start in work/fndb.tsv'))
        return 0
    for name, t in zip((STORE, LEGACY), tables()):
        op = [v for v in t if v in db and db[v].get('status') in tried.OPEN]
        cur = [v for v in op if current(db[v])]
        print('%s: %d rows, %d of open functions, %d about their current best draft, %d of those with a packet line' % (
            name.replace(os.sep, '/'), len(t), len(op), len(cur), sum(1 for v in cur if line(db[v]))))
    return 0


if __name__ == '__main__':
    sys.exit(main())
