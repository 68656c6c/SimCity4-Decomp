"""Where the time of a command goes, on request (docs/latency.md).

    SC4_TIMING=1 ./sc4 check .local/work/<VA>/<VA>.cpp      appends lines to .local/timing.log
    python tools/timing.py                                  the phases of the last command, with their durations
    python tools/timing.py --clear

Every line is `<seconds since 1970> <process id> <what>`. tools/sc4.py, tools/var.py, tools/dec.sh and tools/decfast.py
mark their phases; without SC4_TIMING nothing is written and nothing is measured.
"""
import os
import sys
import time

LOG = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), '.local', 'timing.log')
ON = os.environ.get('SC4_TIMING', '') not in ('', '0', 'off', 'no')


def mark(what):
    if ON:
        try:
            os.makedirs(os.path.dirname(LOG), exist_ok=True)
            with open(LOG, 'a', encoding='utf-8', newline='\n') as f:
                f.write('%.3f %d %s\n' % (time.time(), os.getpid(), what))
        except OSError:
            pass


def report(lines):
    """the marks since the last 'sc4 start' (or all of them), each with the time since the one before"""
    rows = []
    for l in lines:
        w = l.rstrip('\n').split(' ', 2)
        try:
            rows.append((float(w[0]), w[1], w[2]))
        except (ValueError, IndexError):
            pass
    rows.sort()
    starts = [i for i, r in enumerate(rows) if r[2].startswith('sc4 start')]
    rows = rows[starts[-1]:] if starts else rows
    out, prev = [], None
    for t, pid, what in rows:
        out.append('%8.3f s  +%7.3f  %6s  %s' % (t - rows[0][0], t - prev if prev is not None else 0, pid, what))
        prev = t
    return out


if __name__ == '__main__':
    if '--clear' in sys.argv:
        if os.path.exists(LOG):
            os.remove(LOG)
    else:
        try:
            with open(LOG, encoding='utf-8', errors='replace') as f:
                print('\n'.join(report(f)) or 'no marks: run a command with SC4_TIMING=1')
        except OSError:
            print('no %s: run a command with SC4_TIMING=1' % LOG)
