"""Who matched which function: work/credits.tsv, the one place where contributors are named.

    python tools/credits.py of <VA> [VA ...]      the credits of these functions
    python tools/credits.py counts                credits per handle
    python tools/credits.py move [--dry-run]      take submission lines and marks of the tools out of the sources; the credits go on record
    python tools/credits.py prove <commit>        is every submission line of the sources of that commit on record?
    python tools/credits.py check                 is the record well-formed, and is no submission line left in the sources?

`./sc4 submit` writes a few lines at the end of a submission (`// submitted: <handle>; model <name>` and what the submission is for).
tools/intq2.py integrates the source without these lines and puts them on record once the build is confirmed. Sources that got there
another way: `move`, which can be run again at any time.

One row per credit:
  va         the first of `functions`
  n          order: 1 is the first credit of this source, 2 the next
  handle, model    as the contributor wrote them
  kind       match; improve, fix (the earlier draft was wrong code), clean (same score, cleaner source): a draft on the way to the
             match; merge: put into a source that existed; replace: a new version of a whole source; first: an earlier match
  functions  addresses the credit is for
  basis      where these come from: `line` (the submission named them), `place` (the functions above the line, below the line before),
             `file` (one submission, so all functions of the source), `shared` (several submissions, not known which function is whose)
  source     name of the source at that time. It may have another name today: the address is what counts
  note       what the submission said besides, such as what was wrong with the draft before
  draft      fingerprint of the submitted file, which tells a second contribution from the same one taken twice; empty for credits that
             `move` took out of a source
"""
import collections
import csv
import hashlib
import io
import itertools
import os
import re
import subprocess
import sys
import tarfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'work', 'credits.tsv')
COLUMNS = ('va', 'n', 'handle', 'model', 'kind', 'functions', 'basis', 'source', 'note', 'draft')
CREDIT = re.compile(r'// submitted: ([^;\r\n]+?)(?:; model ([^\r\n]*?))?[ \t]*\Z')
FIRST = re.compile(r'// ([0-9A-F]{8}) first integrated from: ([^;\r\n]+?)(?:; model ([^\r\n]*?))?[ \t]*\Z')
DETAIL = re.compile(r'// (merge-into|merge-vas|improves|replaces|replaces-volatile|fixes-bug|cleaner|needs-merge-with): ?(.*?)[ \t]*\Z')
CREDIT_LEFT = re.compile(r'^//@@block|// submitted: |first integrated from:|^// (?:merge-into|merge-vas): |^// -+ generated vtable types', re.M)
GLUED = re.compile(r'(?<=[^"\s])()(?=// submitted: )')
DETAILS = re.compile(r'^// (?:merge-into|merge-vas|improves|replaces|replaces-volatile|fixes-bug|cleaner|needs-merge-with):', re.M)
VA = re.compile(r'\b[0-9A-Fa-f]{8}\b')
SEGMENT = re.compile(r'\.text\$([0-9A-Fa-f]{8})')
KIND = {'merge-vas': 'merge', 'merge-into': 'merge', 'improves': 'improve', 'fixes-bug': 'fix', 'cleaner': 'clean', 'replaces': 'replace',
        'replaces-volatile': 'replace'}
NOTE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
RANK = ('match', 'improve', 'clean', 'fix', 'merge', 'replace')


def split(text):
    """(text without submission lines, [credit]); a credit is a dict with handle, model, details [(key, value)], above (addresses of the
    functions between the credit before and this one). What was wrong with an earlier draft stays as a plain comment when no credit stands
    before it: nobody knows whose it is."""
    if '// submitted:' not in text and 'first integrated from:' not in text and not DETAILS.search(text):
        return text, []
    out, credits, above, block, end = [], [], [], None, False
    text = GLUED.sub(r'\1\n', text)               # a file that did not end with a line break when its line was added
    lines = text.split('\n')
    alone = []

    def remark():
        vas = ' '.join(x for k, x in alone if k == 'merge-vas')
        out.extend('// earlier draft%s: %s%s' % (vas and ' of ' + vas, x, '\r' if '\r\n' in text else '')
                   for k, x in alone if k in ('fixes-bug', 'cleaner') and x)
        alone.clear()
    for line in lines:
        bare = line.rstrip('\r')
        m, f, d = CREDIT.match(bare), FIRST.match(bare), DETAIL.match(bare)
        if m:
            block = {'handle': m.group(1), 'model': m.group(2) or '', 'details': [], 'above': above}
            credits.append(block)
            above = []
        elif f:
            credits.append({'handle': f.group(2), 'model': f.group(3) or '', 'details': [('first', f.group(1))], 'above': []})
        elif d:
            if block:
                block['details'].append(d.groups())
            else:
                alone.append(d.groups())
        else:
            remark()
            if bare.strip():
                block = None
                above += [v.upper() for v in SEGMENT.findall(bare)]
            elif end:                            # a blank line that only parted two submissions
                continue
            out.append(line)
            end = False
            continue
        end = True
    remark()
    if out == lines:
        return text, []
    new = '\n'.join(out).rstrip('\r\n \t')
    return new + ('\r\n' if '\r\n' in text else '\n'), credits


def tidy(text, known=()):
    """Take out the marks of the tools: `//@@block <VA>` and the two lines around generated types. The address stays as a plain comment when
    neither a code_seg line nor the ledger (`known`) says it."""
    if '//@@block' not in text and 'generated' not in text:
        return text
    known = {v.upper() for v in SEGMENT.findall(text)} | set(known)

    def block(m):
        rest = [v for v in m.group(1).split() if v.upper() not in known]
        return '// %s%s' % (' '.join(rest), m.group(2)) if rest else ''
    text = re.sub(r'^//@@block[ \t]*([^\r\n]*?)[ \t]*(\r?\n|\Z)', block, text, flags=re.M)
    return re.sub(r'^// -+ (?:generated vtable types|end generated types)[^\r\n]*\r?\n', '', text, flags=re.M)


def strip(text, known=()):
    """`text` as it goes into reconstruction/: no submission lines, no marks of the tools"""
    return tidy(split(text)[0], known)


def same_code(a, b):
    """equal but for comments, blank lines and trailing space?"""
    return all(x == y for x, y in itertools.zip_longest(*(filter(None, map(str.rstrip, NOTE.sub(
        lambda m: m.group(0) if m.group(0)[0] in '"\'' else ' ', t).split('\n'))) for t in (a, b))))


def rows_of(text, source, held=()):
    """The credits in `text` as rows. `held`: addresses of the functions the ledger has for this source."""
    credits = split(text)[1]
    named = [[v.upper() for k, x in c['details'] if k in ('merge-vas', 'improves', 'first') for v in VA.findall(x)] for c in credits]
    segments = {v.upper() for v in SEGMENT.findall(text)}
    everything = sorted(segments & set(held)) or sorted(segments) or sorted(held) or [v.upper() for v in VA.findall(source.replace('_', ' '))]
    plain = [i for i, x in enumerate(named) if not x]
    # credits that follow each other directly stand below the same functions
    place = []
    for c in credits:
        place.append(c['above'] or (place[-1] if place else []))
    rows = []
    for i, c in enumerate(credits):
        d = c['details']
        kind = max([KIND.get(k, 'match') for k, _ in d] + ['match'], key=RANK.index)
        if any(k == 'first' for k, _ in d):
            kind = 'first'
        merged = {v for x, y in zip(credits, named) if any(k == 'merge-vas' for k, _ in x['details']) for v in y}
        above = sorted(set(place[i]) - merged)
        if named[i]:
            vas, basis = named[i], 'line'
        elif above and len({tuple(p) for p in place if p}) > 1:
            vas, basis = above, 'place'
        else:
            # a later merge names its functions itself; what is left belongs to the others
            vas = [v for v in everything if v not in merged] or everything
            basis = 'file' if len(plain) == 1 or kind == 'replace' or len(vas) == 1 else 'shared'
        note = '; '.join('%s: %s' % x for x in d if x[0] in ('fixes-bug', 'cleaner', 'replaces-volatile', 'needs-merge-with') and x[1])
        rows.append({'va': min(vas) if vas else '', 'n': i + 1, 'handle': c['handle'], 'model': c['model'], 'kind': kind,
                     'functions': ' '.join(dict.fromkeys(vas)), 'basis': basis, 'source': os.path.basename(source),
                     'note': note.replace('\t', ' '), 'draft': ''})
    return rows


def read(path=TABLE):
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE))


def write(rows, path=TABLE):
    out = io.StringIO()
    out.write('\t'.join(COLUMNS) + '\n')
    for r in sorted(rows, key=lambda r: (r['va'], r['source'], int(r['n']))):
        out.write('\t'.join(str(r[c]) for c in COLUMNS) + '\n')
    tmp = path + '.new'
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        f.write(out.getvalue())
    os.replace(tmp, path)


def add(new, path=TABLE, draft='', again=False):
    """Put rows on record; returns how many were new.
    Without `draft` (lines found in a source): a credit counts as known when the record has as many like it (source, handle, model, kind,
    functions) as the source has, so the same source taken twice adds nothing.
    With `draft`, the fingerprint of a submission: known if the fingerprint is on record. Else its last credit is the contribution itself
    and new, even if an earlier one looks the same; the credits before it came with the source it was made from, and count as above.
    `again`: the source was integrated before and is only looked at again: a row without a fingerprint that fits is this contribution."""
    rows = read(path)
    if draft and any(r['draft'] == draft for r in rows):
        return 0
    same = lambda r: tuple(r[k] for k in ('source', 'handle', 'model', 'kind', 'functions'))
    have, seen, last, n = collections.Counter(map(same, rows)), collections.Counter(), collections.Counter(), 0
    for r in rows:
        last[r['source']] = max(last[r['source']], int(r['n']))
    if draft and again and new:
        old = [r for r in rows if not r['draft'] and all(r[k] == new[-1][k] for k in ('source', 'handle', 'model'))
               and set(r['functions'].split()) & set(new[-1]['functions'].split())]
        if old:
            old[-1]['draft'] = draft
            write(rows, path)
            return 0
    for i, r in enumerate(new):
        seen[same(r)] += 1
        mine = draft and i == len(new) - 1
        if mine:
            r = dict(r, draft=draft)
        if mine or seen[same(r)] > have[same(r)]:
            last[r['source']] += 1
            rows.append(dict(r, n=last[r['source']]))
            n += 1
    if n:
        write(rows, path)
    return n


def held(root=ROOT):
    """{source: addresses of the functions the ledger has for it}"""
    out = collections.defaultdict(list)
    with open(os.path.join(root, 'reconstruction', 'decompiled.txt'), encoding='utf-8', errors='replace') as f:
        for line in f:
            m = re.match(r'([0-9A-F]{8})\s+[0-9A-F]+ text .*\s(\S+)\s*$', line) or re.match(r'([0-9A-F]{8})\s+#.*\s(src/\S+)\s*$', line)
            if m:
                out[m.group(2)].append(m.group(1))
    return out


def load(path):
    # (latin-1 and newline='': every byte that is not touched stays as it is)
    with open(path, encoding='latin-1', newline='') as f:
        return f.read()


def utf8(rows):
    fix = lambda s: s.encode('latin-1').decode('utf-8', 'replace') if isinstance(s, str) else s
    return [{k: fix(v) for k, v in r.items()} for r in rows]


def sources(root=ROOT):
    for top in ('src', 'include'):
        for d, _, files in os.walk(os.path.join(root, 'reconstruction', top)):
            for f in files:
                yield os.path.join(d, f)


def fingerprint(text):
    return hashlib.sha1(text.replace('\r\n', '\n').encode('latin-1')).hexdigest()[:12]


def record(draft, dest, again=False, path=TABLE):
    """For the integrator: `draft` was integrated as `dest` (src/...); `again`: it was before, and nothing was built now."""
    text = load(draft)
    return add(utf8(rows_of(text, dest, held().get(dest, ()))), path, fingerprint(text), again)


def move(root=ROOT, dry=False):
    """returns (files with such lines, credits in them, new rows)"""
    ledger, new, edits = held(root), [], []
    for p in sorted(sources(root)):
        text, rel = load(p), os.path.relpath(p, os.path.join(root, 'reconstruction')).replace(os.sep, '/')
        bare = strip(text, ledger.get(rel, ()))
        if bare == text:
            continue
        if not same_code(text, bare):
            print('left alone, more than comments would change: ' + rel)
            continue
        edits.append((p, bare))
        new += utf8(rows_of(text, rel, ledger.get(rel, ())))
    if dry:
        return len(edits), len(new), None
    n = add(new, os.path.join(root, 'work', 'credits.tsv'))
    for p, bare in edits:                        # the record is on disk before the first line goes
        with open(p, 'w', encoding='latin-1', newline='') as f:
            f.write(bare)
    return len(edits), len(new), n


def counts(rows):
    return collections.Counter(r['handle'] for r in rows)


def check(root=ROOT):
    bad = []
    for i, r in enumerate(read(os.path.join(root, 'work', 'credits.tsv')), 2):
        vas = r['functions'].split()
        if not r['handle'] or not vas or r['va'] != min(vas) or not all(VA.fullmatch(v) for v in vas) or not r['n'].isdigit() \
                or r['kind'] not in RANK + ('first',) or r['basis'] not in ('line', 'place', 'file', 'shared') or not re.fullmatch('(?:[0-9a-f]{12})?', r['draft'] if r['draft'] is not None else '-'):
            bad.append('work/credits.tsv:%d is not well-formed' % i)
    for p in sources(root):
        text = load(p)
        if CREDIT_LEFT.search(text):
            bad.append('%s has submission lines or marks of the tools: python tools/credits.py move' % os.path.relpath(p, root).replace(os.sep, '/'))
    return bad


def prove(ref, root=ROOT):
    """Is every submission line that the sources of commit `ref` have on record? Prints handle, lines then, credits now. The lines are
    counted by a plain search, not by `split`."""
    tar = subprocess.run(['git', 'archive', ref, 'reconstruction/src', 'reconstruction/include'], cwd=root, capture_output=True, check=True).stdout
    line = re.compile(r'(?:// submitted|first integrated from): ([^;\r\n]+?)(?:; model ([^\r\n]*?))?[ \t]*(?=// submitted: |\r?$)', re.M)
    then = collections.Counter()
    with tarfile.open(fileobj=io.BytesIO(tar)) as t:
        for f in t:
            if f.isfile():
                for h, m in line.findall(t.extractfile(f).read().decode('utf-8', 'replace')):
                    then[os.path.basename(f.name), h, m] += 1
    now = collections.Counter((r['source'], r['handle'], r['model']) for r in read(os.path.join(root, 'work', 'credits.tsv')))
    lost = then - now
    a, b = collections.Counter(), collections.Counter()
    for c, out in ((then, a), (now, b)):
        for k, n in c.items():
            out[k[1]] += n
    for h, n in b.most_common():
        print('%6d %6d  %s' % (a[h], n, h))
    print('lines in %s: %d; on record: %d; missing: %d' % (ref[:12], sum(a.values()), sum(b.values()), sum(lost.values())))
    for k in list(lost)[:20]:
        print('MISSING %s: %s; %s' % k)
    return not lost


def main(a):
    if not a or a[0] not in ('of', 'counts', 'move', 'check', 'prove') or a[0] == 'prove' and len(a) != 2:
        print(__doc__)
        return 2
    if a[0] == 'of':
        want = {v.upper().replace('0X', '').zfill(8) for v in a[1:]}
        for r in read():
            if want & set(r['functions'].split()):
                print('%s  %s%s  %s%s%s' % (' '.join(sorted(want & set(r['functions'].split()))), r['handle'], ' (%s)' % r['model'] if r['model'] else '',
                                          r['kind'], ', one of several contributors to its source' if r['basis'] == 'shared' else '',
                                          '  ' + r['note'] if r['note'] else ''))
    elif a[0] == 'counts':
        for h, n in counts(read()).most_common():
            print('%6d  %s' % (n, h))
    elif a[0] == 'move':
        files, n, new = move(dry='--dry-run' in a)
        print('%d sources with such lines, %d credits; %s' % (files, n, 'nothing written' if new is None else '%d new on record' % new))
    elif a[0] == 'prove':
        return 0 if prove(a[1]) else 1
    else:
        bad = check()
        print('\n'.join(bad[:40]) or 'good')
        return 1 if bad else 0
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
