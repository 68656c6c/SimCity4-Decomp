"""What the notes of a function say, by fixed rules: parked functions and the packet's digest.

    python tools/tried.py list [--all]       open functions the stop rule takes out of the pools
    python tools/tried.py why <VA>           every note of one function with its class, and the verdict
    python tools/tried.py sample [N] [--seed S]    N random notes with their class, to judge the rules
    python tools/tried.py digest <VA>        the digest a packet shows above "tried before"

Notes are the entries of work/fndb.tsv column `tried` ("<date> <author>: <text>", joined by " | ") and
the files under submissions/notes/ that no integration has recorded yet. No model reads them here: every
class comes from the phrases listed below, so the same note always gets the same class.

Class of one note (first rule that fits):
  fix     it says the recorded draft was wrong code and names the correct version. Not an attempt on the
          difference: never counted.
  gain    it gives a figure that went down ("0.295 -> 0.104", "rel 0.005 (was 0.028)", "rel 0.095 (54 rows),
          from 0.148", "18 -> 6 lines", "0.089 to 0.051", ".119 (16 rows) -> 7 rows"; a shape figure counts too; a range such as
          "0.33-0.48" or a second figure that is higher does not) and does not take it back: no STRONG phrase ("no gain", "stays",
          "not filed", ...) stands before the first such figure; a rel figure is not followed within
          NEAR characters by a NOT_FILED phrase; a figure in lines or rows (often one variant, not the
          record) comes in a note with no NOT_FILED phrase at all.
  nogain  it says that nothing was filed (NOT_FILED).
  skip    it says the function was not attempted (SKIP).
  nogain  it says that the attempts changed nothing (NO_GAIN).
  other   none of these: facts, leads, questions.
Residue kinds of a note (KINDS) are looked for in what it says is left ("Left:", "Remaining:", ...), or
in the whole text when it has no such part.

Stop rule (docs/coordinator.md: three or more notes with the same blocker). Only dated notes count, and
only those after the last `gain` note: a function that just improved is still paying. In that window a
note is *stuck* when its class is nogain, or skip with a residue kind (a skip that names the blocker). A
function is parked when the window holds PARK_AT stuck notes. The reason is "residue <kind>" when PARK_AT
of the stuck notes name one residue kind (the first such kind in the order of KINDS), else "no gain". Two
stuck notes after a gain never park, whatever they name. A function with fewer than PARK_AT dated notes is
never parked.

Parked is computed, never stored: a new gain note takes the function back into the pools by itself.
"""
import csv
import os
import re
import sys

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PARK_AT = 3
OPEN = ('near', 'draft', 'rough')

FIX = re.compile(r'best draft is wrong code|correct version: |submitted as (a )?bug ?fix|fixes-bug', re.I)
NOT_FILED = re.compile(r'\bnot (filed|submitted)\b|\bnothing (was )?(filed|submitted)\b|\bfalse gain\b|\brefuted\b', re.I)
SKIP = re.compile(r'\bskip(ped)?\b|\bnot (retried|(re)?attempted|(re)?written|(re)?worked)\b|\bread only\b|\btriage=|'
                  r'\bcannot (be )?match', re.I)
STRONG = re.compile(NOT_FILED.pattern + r'|\bno (gain|progress)\b|\bstays?\b|\bstill (rel )?0?\.\d|\bunchanged\b', re.I)
NEAR = 160
NO_GAIN = re.compile(
    r'\bno (gain|change|effect|improvement|progress)\b|\bstays?\b|\bstill (rel )?0?\.\d|\bnone (beat|help)|'
    r'\bnothing (better|found|honest|new)\b|\bunchanged\b|\ball (the )?same\b|=\s*no\b|\bwithout effect\b|'
    r'\b(do|does|did) not help\b|\bno new form\b|\bworse\b|\bfinds? nothing\b|: nothing\b|\bno difference\b|'
    r'\balways \d+ (rows|lines)\b|\bsame (code|rows|lines|result|distance)\b', re.I)
# "0.295 -> 0.104", "0.089 to 0.051", "0.119 (16 rows) -> 0.052"; a range ("0.33-0.48") has neither arrow nor "to"
BRACKET = r'(?:\([^()]{0,40}\)\s*)?'
ARROW = re.compile(r'(?<![\w.])(\d?\.\d+)\s*' + BRACKET + r'(->|=>|\u2192|to\b)\s*(\d?\.\d+)(?![\w])')
# a pair written with "to" is not this function's gain when it is about another function ("took 005140A0 from
# 0.043 to 0.007") or stands for something that got worse ("the comparison is worse (0.981 to 0.954)")
NOT_OURS = re.compile(r'\b[0-9A-Fa-f]{8} from $|\bworse\b[^.;]{0,20}$', re.I)
WAS = re.compile(r'\brel (\d?\.\d+)(?: \([^)]{0,40}\),)? \(?(?:was|from) (\d?\.\d+)\b', re.I)
# "18 -> 6 lines", "16 rows -> 7 rows", ".119 (16 rows) -> 7 rows": an arrow only ("1 to 24 rows" is a range)
ROWS = re.compile(r'(?<![\w.])(\d+)(?:\s*(?:differing )?(?:lines|rows)\b\)?)?\s*(?:->|=>|\u2192)\s*(\d+)\s*'
                  r'(?:differing )?(lines|rows)\b', re.I)
LEFT = re.compile(r'\b(Left|Remaining|Still open|Open question|What is left|Missing)\b[^:.]{0,40}:', re.I)
KINDS = [
    ('convention', re.compile(r'usercall|custom (calling )?convention|caller-bound|register convention|LTCG|'
                              r'arguments? (arrive )?in registers', re.I)),
    ('asm', re.compile(r'hand-written|inline asm|__asm\b', re.I)),
    ('tail-merge', re.compile(r'tail[- ]merg|cross[- ]jump', re.I)),
    ('x87', re.compile(r'\bx87\b|\bst\(?[0-7]\)?|\bf(ld|stp|st|xch|add|mul|div|sub)p?\b', re.I)),
    ('frame', re.compile(r'\bslots?\b|\bframe\b|\bspill|\bstack\b|\[esp ?\+', re.I)),
    ('register', re.compile(r'regist|regalloc|\bregs?\b|\b(e[abcd]x|e[sd]i|ebp|[abd]l)\b', re.I)),
    ('order', re.compile(r'\b(order|reorder\w*)\b|schedul|interleav|\b(too )?(late|early)\b|numbering', re.I)),
]
NOTE = re.compile(r'(\d{4}-\d\d-\d\d) (?:([^\s:/]{1,40}): )?(.*)', re.S)      # (a path is not an author)


def split(tried):
    """[(date or '', author or '', text)] of a `tried` cell, oldest first. A piece without a date continues
    the note before it; only pieces before the first dated note stay undated."""
    res = []
    for t in (tried or '').split(' | '):
        t = t.strip()
        if not t:
            continue
        m = NOTE.match(t)
        if m:
            res.append((m.group(1), m.group(2) or '', m.group(3).strip()))
        elif res:           # a note whose own text holds " | " (a bitwise or): the rest of the note before
            res[-1] = res[-1][:2] + (res[-1][2] + ' | ' + t,)
        else:
            res.append(('', '', t))
    return res


def pending(va, root=D):
    """Notes of ./sc4 note that no integration has recorded yet (submissions/notes/<VA>_<time>.txt), as split() rows."""
    nd, res = os.path.join(root, 'submissions', 'notes'), []
    for f in (sorted(os.listdir(nd)) if os.path.isdir(nd) else []):
        m = re.match(r'([0-9A-Fa-f]{8})_(\d{4})(\d\d)(\d\d)\d{6}\.txt', f)
        if not m or m.group(1).upper() != va.upper():
            continue
        try:
            with open(os.path.join(nd, f), encoding='utf-8', errors='replace') as fh:
                txt = fh.read()
        except OSError:
            continue
        for l in txt.splitlines():
            w = l.split('\t', 2)
            if len(w) == 3 and w[2].strip():
                res.append(('%s-%s-%s' % m.group(2, 3, 4), w[1], w[2].strip()))
    return res


def gains(text):
    """[(before, after, unit, position)] of every figure the note says went down (unit rel, lines or rows)."""
    res = []
    for m in ARROW.finditer(text):
        a, b = float(m.group(1)), float(m.group(3))
        if m.group(2) == 'to' and NOT_OURS.search(text[:m.start()]):
            continue
        if b < a <= 1:      # "shape 0.061 -> 0.026" is another measure: a gain, but never the best rel
            res.append((a, b, 'shape' if re.search(r'shape\W{0,3}$', text[:m.start()], re.I) else 'rel', m.start()))
    for m in WAS.finditer(text):
        b, a = float(m.group(1)), float(m.group(2))
        if b < a <= 1:
            res.append((a, b, 'rel', m.start()))
    for m in ROWS.finditer(text):
        a, b = int(m.group(1)), int(m.group(2))
        if b < a:
            res.append((a, b, m.group(3).lower(), m.start()))
    return res


def kept_gain(text):
    """True when the note records a gain it does not take back (class `gain` in the module docstring)."""
    g = sorted(gains(text), key=lambda x: x[3])
    if not g or STRONG.search(text[:g[0][3]]):
        return False
    for a, b, unit, pos in g:
        if unit in ('rel', 'shape') and not NOT_FILED.search(text[pos:pos + NEAR]):
            return True
    return not NOT_FILED.search(text)


def left_part(text):
    """What the note says is left: the text after its last "Left:" marker, or None."""
    ms = list(LEFT.finditer(text))
    return text[ms[-1].end():].strip() if ms else None


def kinds(text):
    part = left_part(text)
    part = text if part is None else part
    return [k for k, rx in KINDS if rx.search(part)]


def classify(text):
    """(class, [residue kinds]) of one note's text; the rules are in the module docstring."""
    if FIX.search(text):
        return 'fix', []
    if kept_gain(text):
        cls = 'gain'
    elif NOT_FILED.search(text):
        cls = 'nogain'
    elif SKIP.search(text):
        cls = 'skip'
    elif NO_GAIN.search(text):
        cls = 'nogain'
    else:
        cls = 'other'
    return cls, kinds(text)


def verdict(notes):
    """(reason or None, rows) for split() rows: reason is 'no gain', 'residue <kind>' or None (not parked);
    rows are (date, author, class, kinds, in window, stuck, text)."""
    cl = [(d, a, t) + classify(t) for d, a, t in notes]
    dated = [i for i, c in enumerate(cl) if c[0]]
    last_gain = max([i for i in dated if cl[i][3] == 'gain'], default=-1)
    rows, stuck, by_kind = [], 0, {}
    for i, (d, a, t, cls, ks) in enumerate(cl):
        inwin = bool(d) and i >= last_gain and cls != 'fix'
        st = inwin and i > last_gain and (cls == 'nogain' or (cls == 'skip' and bool(ks)))
        rows.append((d, a, cls, ks, inwin, st, t))
        if inwin:
            stuck += st
            for k in (ks if st else ()):
                by_kind[k] = by_kind.get(k, 0) + 1
    why = None
    if len(dated) >= PARK_AT and stuck >= PARK_AT:
        why = next(('residue ' + k for k, _ in KINDS if by_kind.get(k, 0) >= PARK_AT), 'no gain')
    return why, rows


def notes_of(row, root=D):
    return split(row.get('tried')) + pending(row['va'].upper().zfill(8), root)


def parked_map(db, root=D, statuses=OPEN):
    """VA -> reason for every row of db (VA -> fndb row) with one of the statuses that the stop rule parks."""
    res = {}
    nd = os.path.join(root, 'submissions', 'notes')
    have = {f[:8].upper() for f in os.listdir(nd)} if os.path.isdir(nd) else set()
    for va, r in db.items():
        if r.get('status') not in statuses or r.get('kind', 'code') != 'code':
            continue
        if not r.get('tried') and va not in have:
            continue
        why = verdict(split(r.get('tried')) + (pending(va, root) if va in have else []))[0]
        if why:
            res[va] = why
    return res


# ----------------------------------------------------------------- digest
RULED = re.compile(NO_GAIN.pattern + r'|\bnot filed\b|\bfalse gain\b|\brefuted\b|\bno\b(?= ?[:=])', re.I)
FACT = re.compile(r'^\s*(New )?facts?\b|\bfix(es|ed)? found\b|\bwhat fixed\b|\bworked\b|\bsolved\b|\bconfirmed\b|'
                  r'\b(as|like) in the original\b|\bgives? the (original|right)\b|\bexact(ly)?\b|\bis a \b|\bare \b.*\bnot\b|'
                  r'\bmust be\b|\bneeds?\b', re.I)
SENT = re.compile(r'(?<=[.;])\s+(?=[A-Z(\d])')
# words that say how a result stands but not what was tried: a "ruled out" line needs a word beside them
# and beside batch tags ("b130", "batch127")
BARE = frozenset('rows row lines line rel shape the and all that this there here are was were has had but for with over still '
                 'again also only now too very than its not none yet filed submitted recorded record best draft form '
                 'result results figure identical nothing change changes changed better worse same stays stay gain '
                 'effect difference attempts attempt variants variant tried tries batch against bytes new old drop '
                 'rounds stripped hand left get registers'.split())
TAG = re.compile(r'(b|batch|wave)\d+$', re.I)


def sentences(text):
    return [s.strip() for s in SENT.split(text) if len(s.strip()) > 12]


def names_something(s):
    """False for a sentence that only gives a result ("Stays 2 rows.", "No gain over 0.104."): nothing ruled out."""
    words = re.findall(r'[A-Za-z_][\w.]{2,}', RULED.sub(' ', s))
    return any(w.lower().strip('.') not in BARE and not TAG.match(w) for w in words)


def cut(s, n):
    s = ' '.join(s.split())
    return s if len(s) <= n else s[:n - 4].rstrip() + ' ...'


def digest(notes, width=220, facts=8, ruled=10):
    """Lines for the top of a packet's "tried before": best result and its lever, what is left, facts,
    ruled-out levers. Every line comes from one sentence of one note and carries the note's date, so the
    full text can be found with ./sc4 packet <VA> --notes. Newest first within a group. [] without notes."""
    if not notes:
        return []
    best, left, fa, ru, seen = None, None, [], [], set()
    counts = {}
    for d, a, t in notes:
        cls, ks = classify(t)
        counts[cls] = counts.get(cls, 0) + 1
        tag = (d or 'undated') + (' ' + a if a else '')
        if cls == 'gain':
            for before, after, unit, pos in gains(t):
                if unit == 'rel' and (best is None or after <= best[0]):
                    ss = sentences(t)
                    i = next((i for i, s in enumerate(ss) if t.find(s) <= pos < t.find(s) + len(s)), None)
                    lever = t if i is None else ' '.join(ss[i:i + 2]) if len(ss[i]) < 60 else ss[i]
                    best = (after, before, tag, lever)
        lp = left_part(t)
        if lp and cls != 'fix':
            left = (tag, lp)
        if cls == 'fix':
            m = re.search(r'wrong code \((.*)\); correct version: (\S+)', t, re.S)
            fa.append((tag, 'an older draft was wrong code: %s (correct: %s)' % (cut(m.group(1), width - 60), m.group(2))
                       if m else t))
            continue
        body = t if lp is None else t[:len(t) - len(lp)]
        for s in sentences(body):
            key = re.sub(r'\W+', ' ', s.lower())[:80]
            if key in seen or LEFT.match(s):
                continue
            seen.add(key)
            if RULED.search(s):
                if names_something(s):
                    ru.append((tag, s))
            elif cls != 'skip' and (FACT.search(s) or (cls == 'gain' and gains(s))):
                fa.append((tag, s))
    out = ['digest of %d notes, %d characters (by fixed rules; %s):' % (
        len(notes), sum(len(t) for _, _, t in notes),
        ', '.join('%d %s' % (counts[c], c) for c in ('gain', 'nogain', 'skip', 'fix', 'other') if counts.get(c)))]
    if best:
        out.append('  best so far: rel %s (from %s), %s: %s' % (
            '%.3f' % best[0], '%.3f' % best[1], best[2], cut(best[3], width + 80)))
    if left:
        out.append('  left (%s): %s' % (left[0], cut(left[1], width + 80)))
    if fa:
        out.append('  established (newest first%s):' % (', %d more in --notes' % (len(fa) - facts) if len(fa) > facts else ''))
        out += ['    + %s: %s' % (tag, cut(s, width)) for tag, s in fa[::-1][:facts]]
    if ru:
        out.append('  ruled out (newest first%s):' % (', %d more in --notes' % (len(ru) - ruled) if len(ru) > ruled else ''))
        out += ['    x %s: %s' % (tag, cut(s, width)) for tag, s in ru[::-1][:ruled]]
    return out


# ----------------------------------------------------------------- command line
def load(root=D):
    try:
        sys.path.insert(0, os.path.join(root, 'tools'))
        import io
        from sc4 import fndb_text
        f = io.StringIO(fndb_text())
    except Exception:
        f = open(os.path.join(root, 'work', 'fndb.tsv'), encoding='utf-8', errors='replace', newline='')
    return {r['va'].upper().zfill(8): r for r in csv.DictReader(f, delimiter='\t')}


def show_why(va, row):
    why, rows = verdict(notes_of(row))
    print('%s  %s  %s B  rel %s  %s' % (va, row.get('status'), row.get('size'), row.get('rel'), row.get('name', '')[:60]))
    for d, a, cls, ks, inwin, st, t in rows:
        print('  %s %-6s %s %s [%s] %s' % ('*' if st else ('.' if inwin else ' '), cls, d or 'undated   ', a or '-',
                                         ','.join(ks) or '-', cut(t, 160)))
    print('  (* stuck, . in the window after the last gain)')
    print('verdict: ' + ('PARKED (%s): dealt only with --parked or --lever "<name>"' % why if why else 'not parked'))


def main(a=None):
    a = list(sys.argv[1:] if a is None else a)
    cmd = a[0] if a else 'list'
    if cmd not in ('list', 'why', 'sample', 'digest'):
        print(__doc__.split('\n\n')[1])
        return 2
    db = load()
    if cmd in ('why', 'digest'):
        vas = [x.upper().replace('0X', '').zfill(8) for x in a[1:] if not x.startswith('--')]
        if not vas:
            print('usage: ./sc4 parked why <VA> [VA ...]')
            return 2
        for va in vas:
            if va not in db:
                print('%s: not a function start in work/fndb.tsv' % va)
            elif cmd == 'why':
                show_why(va, db[va])
            else:
                print('\n'.join(digest(notes_of(db[va])) or ['%s: no notes' % va]))
        return 0
    if cmd == 'sample':
        import random
        pos = [x for x in a[1:] if not x.startswith('--') and x.isdigit()]
        n = int(pos[0]) if pos else 20
        seed = int(a[a.index('--seed') + 1]) if '--seed' in a else 0
        pool = [(va, d, au, t) for va, r in sorted(db.items()) if r.get('status') in OPEN and r.get('region') == 'game'
                for d, au, t in split(r.get('tried'))]
        for va, d, au, t in random.Random(seed).sample(pool, min(n, len(pool))):
            cls, ks = classify(t)
            print('%-6s [%s] %s %s %s: %s' % (cls, ','.join(ks) or '-', va, d, au or '-', cut(t, 300)))
        return 0
    pm = parked_map(db)
    rows = sorted((va, why) for va, why in pm.items() if '--all' in a or db[va].get('region') == 'game')
    tot = 0
    print('va\tstatus\tsize\trel\tnotes\treason\tname')
    for va, why in rows:
        r = db[va]
        tot += int(r.get('size') or 0)
        print('%s\t%s\t%s\t%s\t%d\t%s\t%s' % (va, r['status'], r['size'], r.get('rel', ''), len(notes_of(r)), why,
                                             r.get('name', '')[:50]))
    op = [r for r in db.values() if r.get('status') in OPEN and r.get('kind') == 'code'
          and ('--all' in a or r.get('region') == 'game')]
    print('# %d of %d open %sfunctions parked, %d B of %d B; ./sc4 parked why <VA> shows the notes' % (
        len(rows), len(op), '' if '--all' in a else 'game ', tot, sum(int(r.get('size') or 0) for r in op)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
