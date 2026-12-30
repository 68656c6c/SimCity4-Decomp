"""Worker cost ledger: tokens spent per worker against bytes it got integrated.

    python ledger.py                 print the table and per-model totals
    python ledger.py add <prefix> <model> <tokens> <tool_uses> <target...>
                     [--agent ID] [--lane NAME] [--no-usage]
    python ledger.py real            weighted tokens per matched byte, per lane, from real usage

`add` also records the worker's real token use when its transcript is there (`--agent ID`, or a prefix
tools/txstats.py knows): it runs `txstats.py record`, which appends input, cache and output tokens and
their weighted sum to work/worker_usage.tsv. The <tokens> figure of a task notification is only the
final context size (tools/txstats.py), so a new row gets a sixth column that says what its figure is:
`usage` (real use is in work/worker_usage.tsv) or `ctx` (context size only, no transcript found), and
a seventh with the lane when given. Rows written before this have five columns and are never rewritten;
`real` takes them as `usage` when worker_usage.tsv has their prefix and as `ctx` otherwise.
`--no-usage` or SC4_LEDGER_USAGE=0 writes the row without looking for a transcript.

work/worker_ledger.tsv holds one line per worker run: prefix, model, tokens,
tool uses, target. Bytes integrated are derived: every "OK <stem> -> src/<x>"
line in work/q_*.out maps a dec/ stem to its source file, and the ranges
decompiled.txt records for that source are summed (code and data). A worker
resumed after an interruption gets one line per run; tokens add up.

Cost is an estimate: the token counts mix input, cached input and output, so
they are priced at the input rate (output is a small share for these
workers). Rates per million tokens: Opus 5.5 $4 input; Sonnet 5.5 $2 input;
Haiku 5.5 $0.10 up to 100K-token prompts, $0.50 beyond (workers usually run
past 100K, so $0.50).
"""
import glob
import os
import re
import sys

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LEDGER = os.path.join(D, 'work', 'worker_ledger.tsv')
RATE = {'opus': 4.00, 'sonnet': 2.00, 'haiku': 0.50}


def integrated(placed=()):
    """dec stem -> src path. From the old queue outputs (q_*.out, "OK stem ->
    src/x"; written up to q_next49), then from the intq2 queue lists
    (q_next*.txt, "dec/x.cpp:[!]Name.cpp"; intq2 only logs to the overwritten
    work/intq.log) when the named source is really placed (in decompiled.txt).
    Later entries win. Returns (map, replaced stems): a "!" spec replaced an
    integrated source, so the file's bytes include earlier workers' functions
    and what the replacement added is not recoverable; those stems are not
    counted (the table marks them)."""
    m = {}
    replaced = set()
    for p in sorted(glob.glob(os.path.join(D, 'work', 'q_*.out'))):
        for line in open(p, errors='replace'):
            r = re.match(r'OK\s+(\S+) -> (src/\S+)', line)
            if r:
                m[r.group(1)] = r.group(2)
    by_base = {}
    for s in placed:
        by_base.setdefault(os.path.basename(s).lower(), s)
    num = lambda p: int((re.search(r'(\d+)', os.path.basename(p)) or re.match('', '0')).group(0) or 0)
    for p in sorted(glob.glob(os.path.join(D, 'work', 'q_next*.txt')), key=num):
        for line in open(p, errors='replace'):
            r = re.match(r'\s*dec/(\S+?)\.\w+:(!?)(\S+)', line)
            if r:
                name = r.group(3) if os.path.splitext(r.group(3))[1] else r.group(3) + '.cpp'
                s = by_base.get(os.path.basename(name).lower())
                if s:
                    m[r.group(1)] = s
                    (replaced.add if r.group(2) else replaced.discard)(r.group(1))
    return m, replaced


def src_bytes():
    b = {}
    for line in open(os.path.join(D, 'reconstruction', 'decompiled.txt')):
        r = re.match(r'[0-9A-F]{8} +([0-9A-F]+) +(text|rdata|data|bss) +#.*  (src/\S+)$', line.rstrip())
        if r and r.group(2) == 'text':
            b[r.group(3)] = b.get(r.group(3), 0) + int(r.group(1), 16)
    return b


USAGE = os.path.join(D, 'work', 'worker_usage.tsv')
num = lambda x: int(x) if re.fullmatch(r'\d+', x or '') else 0      # "-" and "" count as 0


def record_usage(prefix, agent=None):
    """Run `txstats.py record` for the worker when its transcript exists. True when a row was appended."""
    import subprocess
    try:
        sys.path.insert(0, os.path.join(D, 'tools'))
        import txstats
        if not os.path.exists(txstats.path_of(agent or prefix)):
            return False
        r = subprocess.run([sys.executable, os.path.join(D, 'tools', 'txstats.py'), 'record', prefix, agent or prefix],
                           capture_output=True, text=True, errors='replace')
        return r.returncode == 0 and 'recorded' in r.stdout
    except Exception:
        return False


def add_row(argv, ledger=None, record=record_usage):
    """`add`: one ledger row (the first five columns as before, then usage|ctx and the lane). Returns the row."""
    opts, pos, it = {}, [], iter(argv)
    for x in it:
        if x in ('--agent', '--lane'):
            opts[x] = next(it, '')
        elif x == '--no-usage':
            opts[x] = True
        else:
            pos.append(x)
    prefix, model, tok, tools = pos[:4]
    off = opts.get('--no-usage') or os.environ.get('SC4_LEDGER_USAGE') == '0'
    mark = 'usage' if not off and record(prefix, opts.get('--agent')) else 'ctx'
    row = [prefix, model, tok, tools, ' '.join(pos[4:]).replace('\t', ' '), mark, opts.get('--lane', '').replace('\t', ' ')]
    with open(ledger or LEDGER, 'a') as f:
        f.write('\t'.join(row).rstrip('\t') + '\n')
    return row


def read_ledger(path=None):
    """Ledger rows as lists of seven columns (missing ones '')."""
    rows = []
    for line in open(path or LEDGER, errors='replace'):
        if line.startswith('#') or not line.strip():
            continue
        w = line.rstrip('\n').split('\t')
        rows.append(w + [''] * (7 - len(w)))
    return rows


def read_usage(path=None):
    """prefix -> weighted tokens (input units) summed over the worker's runs; a row repeated word for word
    (record run twice) counts once."""
    w, seen = {}, set()
    try:
        for line in open(path or USAGE, errors='replace'):
            c = tuple(line.rstrip('\n').split('\t'))
            if len(c) >= 10 and c[0] != 'prefix' and c not in seen and re.fullmatch(r'\d+', c[9]):
                seen.add(c)
                w[c[0]] = w.get(c[0], 0) + int(c[9])
    except OSError:
        pass
    return w


def lane_of(row):
    """The lane of a ledger row: its seventh column, else the prefix without its number ("gm1690" -> "gm")."""
    return row[6] or re.sub(r'[\d].*$', '', row[0]) or row[0]


def real_report(rows, usage, bytes_of):
    """Per lane: [lane, runs, runs with real usage, their ledger tokens, their weighted tokens, their matched
    bytes, runs with a context-size figure only, the ledger tokens of those]. bytes_of(prefix) -> matched bytes."""
    lanes = {}
    for prefix in sorted({r[0] for r in rows}):
        mine = [r for r in rows if r[0] == prefix]
        t = lanes.setdefault(lane_of(mine[-1]), [0, 0, 0, 0, 0, 0, 0])
        tok = sum(num(r[2]) for r in mine)
        t[0] += 1
        if prefix in usage:
            t[1] += 1; t[2] += tok; t[3] += usage[prefix]; t[4] += bytes_of(prefix)
        else:
            t[5] += 1; t[6] += tok
    return [[k] + v for k, v in sorted(lanes.items())]


def bytes_by_prefix(path=None):
    """worker prefix -> bytes of code now built from sources that carry it in their name
    (reconstruction/decompiled.txt: src/.../GM1601_0050F790_MU.cpp is worker gm1601). A source renamed since,
    or merged into another worker's file, is not counted for the worker: a lower bound."""
    b = {}
    for line in open(path or os.path.join(D, 'reconstruction', 'decompiled.txt'), errors='replace'):
        r = re.match(r'[0-9A-F]{8} +([0-9A-F]+) +text +#.*\s(src/\S+)$', line.rstrip())
        if r and '_' in os.path.basename(r.group(2)):
            k = os.path.basename(r.group(2)).split('_')[0].lower()
            b[k] = b.get(k, 0) + int(r.group(1), 16)
    return b


def cmd_real():
    rows, usage = read_ledger(), read_usage()
    by = bytes_by_prefix()
    table = real_report(rows, usage, lambda p: by.get(p.lower(), 0))
    print('weighted = input + 1.25 cache writes + r cache reads + 5 output (tools/txstats.py); bytes = code built '
          'from sources named after the worker (a lower bound)')
    print('%-10s %5s %5s %11s %12s %6s %8s %9s  %5s %11s' % ('lane', 'runs', 'real', 'ledger tok', 'weighted', 'x', 'bytes',
                                                           'wtok/B', 'ctx', 'ctx tokens'))
    for lane, n, nr, tok, w, b, nc, ctok in table:
        print('%-10s %5d %5d %11d %12d %6s %8d %9s  %5d %11d' % (
            lane[:10], n, nr, tok, w, '%.1f' % (w / tok) if tok else '-', b, '%.0f' % (w / b) if b else '-', nc, ctok))
    print('real: runs with a row in work/worker_usage.tsv; ctx: runs whose only figure is the final context size '
          '(not in wtok/B)')


def main():
    if sys.argv[1:2] == ['add']:
        add_row(sys.argv[2:])
        return
    if sys.argv[1:2] == ['real']:
        return cmd_real()
    runs = {}
    for line in open(LEDGER):
        if line.startswith('#') or not line.strip():
            continue
        w = line.rstrip('\n').split('\t')
        k = (w[0], w[1])
        r = runs.setdefault(k, [0, 0, w[4] if len(w) > 4 else ''])
        r[0] += num(w[2])
        r[1] += num(w[3])
    sb = src_bytes()
    integ, replaced = integrated(sb)
    tot = {}
    print('%-6s %-7s %9s %8s %8s %9s  %s' % ('worker', 'model', 'tokens', 'bytes', 'B/ktok', '$/KB', 'target'))
    for (prefix, model), (tok, tools, target) in sorted(runs.items()):
        mine = [stem for stem in integ if stem.startswith(prefix + '_')]
        srcs = {integ[stem] for stem in mine if stem not in replaced}
        b = sum(sb.get(s, 0) for s in srcs)
        nrep = sum(1 for stem in mine if stem in replaced)
        if nrep:
            target = '%s (+%d replacement%s, uncounted)' % (target, nrep, 's' if nrep > 1 else '')
        cost = tok / 1e6 * RATE.get(model, 0)
        t = tot.setdefault(model, [0, 0, 0.0, 0])
        t[0] += tok; t[1] += b; t[2] += cost; t[3] += 1
        print('%-6s %-7s %9d %8d %8.2f %9s  %s' % (prefix, model, tok, b, b / (tok / 1000.0) if tok else 0,
                                                  '%.3f' % (cost / (b / 1024.0)) if b else '-', target[:70]))
    print()
    for model, (tok, b, cost, n) in sorted(tot.items()):
        print('%-7s %3d runs  %10d tokens  %8d bytes  %6.2f bytes/ktok  ~$%.2f  ~$%.3f per KB'
              % (model, n, tok, b, b / (tok / 1000.0) if tok else 0, cost, cost / (b / 1024.0) if b else 0))


if __name__ == '__main__':
    main()
