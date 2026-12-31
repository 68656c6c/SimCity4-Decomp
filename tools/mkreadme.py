"""Generate the progress README and its SVG charts.

Usage:
    python tools/mkreadme.py                 # writes OUT (README.md next to tools/)
    python tools/mkreadme.py --out FILE      # writes FILE instead

Inputs (relative to D, the folder that holds tools/):
    docs/README.tpl.md   template; each <!-- progress:NAME --> marker is replaced
    work/fndb.tsv        one row per function: size, status, region, name
    work/burn/daily.tsv  integrated game bytes per day (trend chart, date stamp)
    work/gx/winmac.tsv   Windows VA -> Mac class::method (per-class table)
    work/struct_history.tsv   structural issues per day (tools/struct_history.py; optional)
    work/struct_places.tsv    structural issues of today by rule and by address (the same tool; optional)
    work/names_history.tsv    generated, weak and chosen names per day (tools/semnames/history.py; optional)
    work/name_confidence_history.tsv   how sure the function names are, per day (tools/name_evidence.py; optional)
    work/name_evidence_history.tsv   functions with a known original name (tools/name_evidence.py; optional)
Outputs: OUT, plus in docs/img: overview_matching.svg, overview_structure.svg and overview_names.svg (the three charts at the top),
structure_kinds.svg and structure_map.svg, progress_regions.svg, progress_trend.svg and progress_map.svg (map of .text).

Definitions match work/gx/gstat.py: "integrated" = status covered + match
(match means an exact dec file exists that has not been merged yet), and
"near or better" = integrated + near. Percentages are of function bytes.
The output depends only on the data files (the date stamp is the newest date in
daily.tsv), so reruns on unchanged data give byte-identical files.
"""
import argparse, collections, csv, datetime, math, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout  # noqa: E402  (the class heuristic)

D = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(D, 'README.md')
TPL = os.path.join(D, 'docs', 'README.tpl.md')
IMG = os.path.join(D, 'docs', 'img')
FNDB = os.path.join(D, 'work', 'fndb.tsv')
DAILY = os.path.join(D, 'work', 'burn', 'daily.tsv')
STRUCT = os.path.join(D, 'work', 'struct_history.tsv')
PLACES = os.path.join(D, 'work', 'struct_places.tsv')
NAMES = os.path.join(D, 'work', 'names_history.tsv')
CONFIDENCE = os.path.join(D, 'work', 'name_confidence_history.tsv')
ORIGINAL = os.path.join(D, 'work', 'name_evidence_history.tsv')
WINMAC = os.path.join(D, 'work', 'gx', 'winmac.tsv')

# status key, label, colour (mid-tones that read on GitHub's light and dark themes)
STATUS = [('covered', 'Integrated', '#2f9e44'), ('match', 'Matched, not integrated', '#8fce6b'),
          ('near', 'Near', '#3b8eea'), ('draft', 'Draft', '#8b7cf0'), ('rough', 'Rough', '#e8963a'),
          ('scaffold', 'Not started', '#8a8f98'), ('skip', 'Set aside', '#5d6470')]
LABEL = {k: l for k, l, _ in STATUS}
REGIONS = [('game', 'Game code', '0x407000-0x864B60'), ('framework', 'Framework incl. Miles', '0x864B60-0x9E0000'),
           ('library', 'Libraries and runtime', 'elsewhere')]
BUCKETS = [(0, 64, '< 64 B'), (64, 256, '64-255 B'), (256, 1024, '256-1023 B'),
           (1024, 4096, '1-4 KB'), (4096, 1 << 40, '> 4 KB')]
TEXT = '#8b949e'   # mid grey: legible on white and on GitHub dark (#0d1117)
GRID = '#8b949e'
DONE, REST, GOAL = '#2f9e44', '#8a8f98', '#2f9e44'
FONT = "font-family='-apple-system,Segoe UI,Helvetica,Arial,sans-serif'"


def tsv(path):
    with open(path, encoding='utf-8', errors='replace', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def kb(b): return '{:,.1f}'.format(b / 1024)
def pct(a, t): return '{:.2f}%'.format(100.0 * a / t) if t else '-'
def integ(c): return c['covered'] + c['match']


# ---- data ----------------------------------------------------------------

def load_fns():
    rows = []
    for r in tsv(FNDB):
        rows.append((r['va'].upper(), r['name'], int(r['size'] or 0), r['status'], r['region']))
    return rows


def load_daily():
    """[(date, bytes_cum)], plus the game total; the 'base' row goes the day before the first date."""
    pts, base, total = [], None, 0
    for r in tsv(DAILY):
        cum = int(r['bytes_cum']); total = cum + int(r['bytes_left'])
        if r['date'] == 'base': base = cum
        else: pts.append((datetime.date.fromisoformat(r['date']), cum))
    pts.sort()
    if base is not None and pts: pts.insert(0, (pts[0][0] - datetime.timedelta(days=1), base))
    return pts, total


def class_map(fns):
    """va -> class name: tools/layout.py's heuristic (Mac symbols first, else the class in the Windows
    mangled name when it looks like a real SC4/GZ class; most mangled classes are worker placeholders).
    Only those two tiers: the neighbour tier layout uses to group files is not used for reporting."""
    return layout.class_map({va: name for va, name, _, _, _ in fns}, stl=False)


# ---- svg -----------------------------------------------------------------

def svg(w, h, body, title):
    return ("<svg xmlns='http://www.w3.org/2000/svg' width='%d' height='%d' viewBox='0 0 %d %d' %s "
            "font-size='13' role='img' aria-label='%s'>\n<title>%s</title>\n%s\n</svg>\n"
            % (w, h, w, h, FONT, title, title, '\n'.join(body)))


def legend(x, y, items, w):
    """Swatch + label items laid out left to right, wrapping at width w. Returns (svg, height)."""
    out, cx, cy = [], x, y
    for label, col in items:
        iw = 22 + 7.2 * len(label) + 18
        if cx + iw > x + w: cx, cy = x, cy + 22
        out.append("<rect x='%d' y='%d' width='12' height='12' rx='3' fill='%s'/>" % (cx, cy, col))
        out.append("<text x='%d' y='%d' fill='%s'>%s</text>" % (cx + 18, cy + 11, TEXT, label))
        cx += iw
    return out, cy - y + 22


def chart_regions(reg):
    W, X0, BW = 820, 190, 540
    body, lh = legend(16, 12, [(l, c) for k, l, c in STATUS if any(reg[g][k] for g, _, _ in REGIONS)], W - 32)
    y = 12 + lh + 14
    for g, name, span in REGIONS:
        c = reg[g]; t = sum(c.values())
        body.append("<text x='16' y='%d' fill='%s' font-weight='600'>%s</text>" % (y + 13, TEXT, name))
        body.append("<text x='16' y='%d' fill='%s' font-size='11'>%s KB</text>" % (y + 29, TEXT, kb(t)))
        x = float(X0)
        for k, l, col in STATUS:
            if not c[k]: continue
            sw = BW * c[k] / t
            gap = 2 if sw > 4 else 0
            body.append("<rect x='%.2f' y='%d' width='%.2f' height='26' rx='%d' fill='%s'><title>%s: %s KB (%s)</title></rect>"
                        % (x, y + 4, max(sw - gap, 0.5), 3 if sw > 8 else 0, col, l, kb(c[k]), pct(c[k], t)))
            x += sw
        body.append("<text x='%d' y='%d' fill='%s' font-weight='600'>%s</text>" % (X0 + BW + 12, y + 16, TEXT, pct(integ(c), t)))
        body.append("<text x='%d' y='%d' fill='%s' font-size='11'>integrated</text>" % (X0 + BW + 12, y + 30, TEXT))
        y += 48
    return svg(W, y + 4, body, 'Function bytes by region and status')


# ---- map of the binary -----------------------------------------------------

# Parts of .text drawn as separate blocks (each starts a new row), and labelled sub-bands inside them.
MAP_PARTS = [('game', 'Game code', 0x407000, 0x864B60), ('framework', 'Framework incl. Miles', 0x864B60, 0x9E0000),
             ('library', 'Libraries and runtime', 0x9E0000, None)]
MAP_BANDS = [(0x864B60, 0x874340, 'Sound: EA SNDSYS + Miles (VC6 + Processor Pack)'), (0x89A578, 0x8A1A4A, 'T2K font scaler'),
             (0x9FF000, 0xA62000, 'EA Gimex (libpng, zlib, jpeg; Intel C++)')]
MAP_ROW = 0x30000          # bytes per row (192 KB)
MAP_GAP = 64               # same-status functions this close (padding) merge into one rect


def map_classes(fns, cls, n=20, split=0x1000):
    """[(lo, hi, class)] for the n classes with the most function bytes: the address span of each class's
    largest cluster (its functions in address order, split where two are more than `split` bytes apart)."""
    size = {va: s for va, _, s, _, _ in fns}
    by, vas = collections.Counter(), collections.defaultdict(list)
    for va, c in cls.items():
        if va in size and c != 'std':        # STLport instances are spread over the whole binary
            by[c] += size[va]; vas[c].append(int(va, 16))
    out = []
    for c, _ in sorted(by.items(), key=lambda kv: (-kv[1], kv[0]))[:n]:
        v = sorted(vas[c]); groups = [[v[0]]]
        for a in v[1:]:
            if a - groups[-1][-1] > split: groups.append([a])
            else: groups[-1].append(a)
        g = max(groups, key=lambda g: (sum(size['%08X' % a] for a in g), -g[0]))
        out.append((g[0], g[-1] + size['%08X' % g[-1]], c))
    return out


def chart_map(fns, cls):
    """Address-ordered map of .text: one block per part, rows of MAP_ROW bytes, each function a rect as wide
    as its size, coloured by status (adjacent same-status functions merged)."""
    W, X0, BW = 1100, 92, 990
    RH, LANE = 13, 15                  # row height; label lane above each row
    px = BW / MAP_ROW
    col = {k: c for k, _, c in STATUS}
    fs = sorted((int(va, 16), s, st, r) for va, _, s, st, r in fns if s > 0)
    end_all = max(a + s for a, s, _, _ in fs)
    used = [(l, c) for k, l, c in STATUS if any(st == k for _, _, st, _ in fs)]
    body, lh = legend(16, 12, used + [('Padding, data, no function', '#8b949e40')], W - 32)
    body.insert(0, "<text x='16' y='%d' fill='%s' font-size='11'>%s</text>" % (
        12 + lh + 8, TEXT, 'Each row is %d KB of .text in address order; every function is as wide as its code. '
        'Brackets mark sub-bands (bold) and the largest code cluster of the 20 biggest classes.' % (MAP_ROW // 1024)))
    y = 12 + lh + 22
    labels = map_classes(fns, cls)
    for key, name, lo, hi in MAP_PARTS:
        hi = hi or end_all
        part = [f for f in fs if lo <= f[0] < hi]
        tot = sum(s for _, s, _, _ in part)
        integ_b = sum(s for _, s, st, _ in part if st in ('covered', 'match'))
        y += 22
        body.append("<text x='16' y='%d' fill='%s' font-weight='600' font-size='14'>%s</text>"
                    "<text x='%d' y='%d' fill='%s' font-size='11'>0x%06X-0x%06X, %s KB of functions, %s integrated</text>"
                    % (y, TEXT, name, 16 + 8.2 * len(name) + 12, y, TEXT, lo, hi, kb(tot), pct(integ_b, tot)))
        y += 6
        nrows = (hi - lo + MAP_ROW - 1) // MAP_ROW
        rowy = []
        for i in range(nrows):
            ry = y + LANE + i * (RH + LANE)
            rowy.append(ry)
            ra = lo + i * MAP_ROW; rb = min(ra + MAP_ROW, hi)
            body.append("<text x='%d' y='%d' fill='%s' font-size='10' text-anchor='end'>0x%06X</text>" % (X0 - 6, ry + 10, TEXT, ra))
            body.append("<rect x='%d' y='%d' width='%.2f' height='%d' fill='%s' fill-opacity='0.25'/>" % (X0, ry, (rb - ra) * px, RH, GRID))

        def segs(a, b):
            """(x0, x1, row) pieces of the byte range [a, b) inside this part."""
            a, b = max(a, lo), min(b, hi)
            while a < b:
                i = (a - lo) // MAP_ROW
                e = min(b, lo + (i + 1) * MAP_ROW)
                yield X0 + (a - lo - i * MAP_ROW) * px, X0 + (e - lo - i * MAP_ROW) * px, i
                a = e
        runs = []
        for a, s, st, _ in part:
            if runs and runs[-1][2] == st and a - runs[-1][1] <= MAP_GAP: runs[-1][1] = a + s
            else: runs.append([a, a + s, st])
        for a, b, st in runs:
            for x0, x1, i in segs(a, b):
                body.append("<rect x='%.2f' y='%d' width='%.2f' height='%d' fill='%s'/>" % (x0, rowy[i], max(x1 - x0, 0.15), RH, col[st]))
        # labels in the lane above each row: sub-bands first (bold), then classes; skip a label that would collide
        taken = collections.defaultdict(list)
        items = [(a, b, t, True) for a, b, t in MAP_BANDS if a < hi and b > lo] + \
                [(a, b, t, False) for a, b, t in labels if lo <= a < hi]
        for a, b, text, band in items:
            pieces = list(segs(a, b))
            x0, _, i = pieces[0]
            tw = (6.6 if band else 5.9) * len(text) + 4
            tx = min(x0, X0 + BW - tw)
            if not band and any(tx < e and s < tx + tw for s, e in taken[i]):
                continue
            taken[i].append((tx, tx + tw))
            sw = 2 if band else 1
            for p0, p1, j in pieces:
                yy = rowy[j] - 2
                body.append("<path d='M%.2f %d V%d H%.2f V%d' fill='none' stroke='%s' stroke-width='%d'%s/>"
                            % (p0, yy + 2, yy, p1, yy + 2, TEXT, sw, '' if band else " stroke-opacity='0.7'"))
            body.append("<text x='%.2f' y='%d' fill='%s' font-size='10'%s>%s</text>"
                        % (tx, rowy[i] - 5, TEXT, " font-weight='600'" if band else '', text))
        y = rowy[-1] + RH + 6
    return svg(W, y + 10, body, 'Map of the binary: .text functions in address order, coloured by status')


MB = 1024 * 1024   # binary units, matching the KB (1024 B) used in the tables


def load_names():
    """{kind: rows by date} of work/names_history.tsv; {} when there is none."""
    if not os.path.exists(NAMES): return {}
    out = collections.defaultdict(list)
    for r in tsv(NAMES):
        x = {k: int(v) if v.isdigit() and k not in ('commit', 'rules', 'ids') else v for k, v in r.items()}
        x['date'] = datetime.date.fromisoformat(r['date']); out[r['kind']].append(x)
    if len({r['rules'] for v in out.values() for r in v}) > 1: raise ValueError('rows made with different rules')
    return dict(out)


def load_original():
    """The last row of work/name_evidence_history.tsv as numbers; None when there is none."""
    rows = tsv(ORIGINAL) if os.path.exists(ORIGINAL) else []
    if not rows: return None
    r = {k: int(rows[-1][k]) for k in ('functions', 'available', 'used', 'other', 'generated', 'weak', 'missing', 'estimated')}
    r['forwarding'] = int(rows[-1].get('forwarding') or 0)
    if not 0 < r['available'] <= r['functions'] or sum(r[k] for k in ('used', 'other', 'generated', 'weak', 'missing', 'forwarding')) != r['available']:
        raise ValueError('the figures do not add up')
    r['recheck'] = int(rows[-1].get('recheck') or 0)
    return r


def nice_step(top, n=5):
    raw = top / n; p = 10 ** math.floor(math.log10(raw))
    for m in (1, 2, 2.5, 5, 10):
        if m * p >= raw: return m * p
    return 10 * p


def chart_trend(pts, total):
    W, H, L, R, T, B = 820, 320, 70, 24, 20, 46
    goal = total // 2
    top = max(goal, pts[-1][1]) * 1.08
    step = nice_step(top / MB) * MB; top = step * math.ceil(top / step)
    d0, d1 = pts[0][0], pts[-1][0]; span = max((d1 - d0).days, 1)
    px = lambda d: L + (W - L - R) * (d - d0).days / span
    py = lambda v: T + (H - T - B) * (1 - v / top)
    body = []
    v = 0
    while v <= top + 1:
        body.append("<line x1='%d' x2='%d' y1='%.1f' y2='%.1f' stroke='%s' stroke-opacity='0.3' stroke-width='1'/>" % (L, W - R, py(v), py(v), GRID))
        body.append("<text x='%d' y='%.1f' fill='%s' text-anchor='end' font-size='11'>%s</text>" % (L - 8, py(v) + 4, TEXT, '%.1f MB' % (v / MB) if v else '0'))
        v += step
    d = d0
    while d <= d1:   # x ticks on the 1st and the 15th of each month
        if d.day in (1, 15):
            body.append("<line x1='%.1f' x2='%.1f' y1='%d' y2='%d' stroke='%s' stroke-width='1'/>" % (px(d), px(d), H - B, H - B + 5, GRID))
            body.append("<text x='%.1f' y='%d' fill='%s' text-anchor='middle' font-size='11'>%s</text>" % (px(d), H - B + 19, TEXT, d.strftime('%b ') + str(d.day)))
        d += datetime.timedelta(days=1)
    body.append("<text x='%d' y='%d' fill='%s' text-anchor='middle' font-size='11'>date (integrations counted by source-file modification day)</text>" % ((L + W - R) // 2, H - 6, TEXT))
    body.append("<text x='14' y='%d' fill='%s' font-size='11' transform='rotate(-90 14 %d)' text-anchor='middle'>integrated game bytes</text>" % ((T + H - B) // 2, TEXT, (T + H - B) // 2))
    body.append("<line x1='%d' x2='%d' y1='%.1f' y2='%.1f' stroke='%s' stroke-width='1.5' stroke-dasharray='5 4'/>" % (L, W - R, py(goal), py(goal), TEXT))
    body.append("<text x='%d' y='%.1f' fill='%s' font-size='11'>50%% of game code (%.2f MB)</text>" % (L + 6, py(goal) - 6, TEXT, goal / MB))
    line = ' '.join('%.1f,%.1f' % (px(d), py(v)) for d, v in pts)
    col = STATUS[0][2]
    body.append("<polygon points='%.1f,%.1f %s %.1f,%.1f' fill='%s' fill-opacity='0.25'/>" % (px(d0), py(0), line, px(d1), py(0), col))
    body.append("<polyline points='%s' fill='none' stroke='%s' stroke-width='2' stroke-linejoin='round'/>" % (line, col))
    for d, v in pts:
        body.append("<circle cx='%.1f' cy='%.1f' r='6' fill='%s' fill-opacity='0'><title>%s: %s KB (%s)</title></circle>"
                    % (px(d), py(v), col, d.isoformat(), kb(v), pct(v, total)))
    ld, lv = pts[-1]
    body.append("<circle cx='%.1f' cy='%.1f' r='4' fill='%s'/>" % (px(ld), py(lv), col))
    body.append("<text x='%.1f' y='%.1f' fill='%s' text-anchor='end' font-weight='600'>%.2f MB (%s)</text>" % (px(ld) - 8, py(lv) - 10, TEXT, lv / MB, pct(lv, total)))
    return svg(W, H, body, 'Integrated game code bytes over time')


# ---- structural issues -----------------------------------------------------

TOTAL = '#8a8f98'
NAMED = [('proven', 'Original, 90%+ sure', '#2f9e44'), ('probable', 'Probably original', '#3b8eea'), ('open', 'Chosen, no proof', '#8a8f98'),
         ('against', 'Evidence against', '#e8963a'), ('unnamed', 'No real name', '#d9508a')]
CHANGES = [('added_new', 'Added with new functions', '#3b8eea'), ('added_existing', 'Added in existing functions', '#d9508a'),
           ('resolved', 'Resolved', '#2f9e44')]


def load_struct():
    """Rows of work/struct_history.tsv with numbers and dates; [] when there are none."""
    if not os.path.exists(STRUCT): return []
    rows = []
    for r in tsv(STRUCT):
        x = {k: int(v) if v.isdigit() and k not in ('commit', 'rules', 'ids') else v for k, v in r.items()}
        x['date'] = datetime.date.fromisoformat(r['date']); rows.append(x)
    if len({r['rules'] for r in rows}) > 1: raise ValueError('rows made with different rules')
    return rows


def thousands(v): return '%gK' % (v / 1000) if v else '0'


def frame(W, H, L, R, T, B, d0, d1, lo, hi, step, ylab, form=None):
    """Axes of a chart over time. Returns (svg parts, x of a date, y of a value)."""
    span = max((d1 - d0).days, 1)
    px = lambda d: L + (W - L - R) * (d - d0).days / span
    py = lambda v: T + (H - T - B) * (hi - v) / (hi - lo)
    body, v = [], lo
    while v <= hi:
        body.append("<line x1='%d' x2='%d' y1='%.1f' y2='%.1f' stroke='%s' stroke-opacity='%s' stroke-width='1'/>"
                    % (L, W - R, py(v), py(v), GRID, '0.3' if v else '0.8'))
        body.append("<text x='%d' y='%.1f' fill='%s' text-anchor='end' font-size='11'>%s</text>" % (L - 8, py(v) + 4, TEXT, form % v if form else thousands(abs(v))))
        v += step
    ticks = [d0 + datetime.timedelta(days=i) for i in range((d1 - d0).days + 1)]
    ticks = [d for d in ticks if (d.weekday() == 0 if span <= 70 else d.day == 1)]
    every = math.ceil(len(ticks) / 14) or 1
    for d in ticks[::every]:
        body.append("<line x1='%.1f' x2='%.1f' y1='%d' y2='%d' stroke='%s' stroke-width='1'/>" % (px(d), px(d), H - B, H - B + 5, GRID))
        body.append("<text x='%.1f' y='%d' fill='%s' text-anchor='middle' font-size='11'>%s</text>" % (px(d), H - B + 19, TEXT, d.strftime('%b ') + str(d.day)))
    body.append("<text x='14' y='%d' fill='%s' font-size='11' transform='rotate(-90 14 %d)' text-anchor='middle'>%s</text>"
                % ((T + H - B) // 2, TEXT, (T + H - B) // 2, ylab))
    return body, px, py


def periods(rows):
    """[(label, counter of added_new, added_existing, resolved)] per week; per month once there are more than 12 weeks."""
    monday = lambda d: d - datetime.timedelta(days=d.weekday())
    month = (monday(rows[-1]['date']) - monday(rows[0]['date'])).days > 12 * 7
    per = {}
    for r in rows[1:]:
        c = per.setdefault(r['date'].replace(day=1) if month else monday(r['date']), collections.Counter())
        for k, _, _ in CHANGES: c[k] += r[k]
    return [(d.strftime('%b %Y') if month else 'week of ' + day(d), c) for d, c in sorted(per.items())]


def day(d): return d.strftime('%b ') + str(d.day)


def target(x0, x1, y, text, ty):
    """The goal of a chart: a dashed line with its name at the right end."""
    return ["<line x1='%d' x2='%d' y1='%.1f' y2='%.1f' stroke='%s' stroke-width='2' stroke-dasharray='6 4'/>" % (x0, x1, y, y, GOAL),
            "<text x='%d' y='%.1f' fill='%s' font-weight='600'>%s</text>" % (x1 + 8, ty, TEXT, text)]


def chart_matching(done, total):
    """The whole executable as one bar: matching or not."""
    W, X0, BW, Y = 820, 16, 788, 40
    w = BW * done / total
    label = lambda x, anchor, col, text: [
        "<rect x='%d' y='12' width='12' height='12' rx='3' fill='%s'/>" % (x, col),
        "<text x='%d' y='23' fill='%s' font-weight='600'>%s</text>" % (x + 18, TEXT, text)]
    left, right = 'Matching %s' % pct(done, total), 'Not matching yet %s' % pct(total - done, total)
    body = label(X0, 'start', DONE, left) + label(X0 + BW - 18 - int(7.4 * len(right)), 'start', REST, right)
    body.append("<rect x='%d' y='%d' width='%.1f' height='34' rx='4' fill='%s'/>" % (X0, Y, w - 2, DONE))
    body.append("<rect x='%.1f' y='%d' width='%.1f' height='34' rx='4' fill='%s'/>" % (X0 + w, Y, BW - w, REST))
    return svg(W, Y + 46, body, 'Matching: %s of the executable' % pct(done, total))


def chart_waterfall(rows):
    """From the first count of structural issues to the present one: added and resolved per period, with the target of 0."""
    W, H, L, R, T, B = 820, 340, 60, 100, 48, 34
    per = periods(rows)
    top = level = rows[0]['issues']
    for _, c in per:
        top = max(top, level + c['added_new'] + c['added_existing']); level += c['added_new'] + c['added_existing'] - c['resolved']
    step = int(nice_step(top * 1.08)); hi = step * math.ceil(top * 1.08 / step)
    py = lambda v: T + (H - T - B) * (hi - v) / hi
    col = (W - L - R) / (len(per) + 2)
    body, _ = legend(L, 10, [('Counted in all', TOTAL)] + [(l, c) for _, l, c in CHANGES], W - L - 16)
    for v in range(step, hi + 1, step):
        body.append("<line x1='%d' x2='%d' y1='%.1f' y2='%.1f' stroke='%s' stroke-opacity='0.3'/>" % (L, W - R, py(v), py(v), GRID))
        body.append("<text x='%d' y='%.1f' fill='%s' text-anchor='end' font-size='11'>%s</text>" % (L - 8, py(v) + 4, TEXT, thousands(v)))
    body.append("<text x='%d' y='%.1f' fill='%s' text-anchor='end' font-size='11'>0</text>" % (L - 8, py(0) + 4, TEXT))

    def bar(x, w, a, b, colour, tip):
        y0, y1 = sorted((py(a), py(b)))
        body.append("<rect x='%.1f' y='%.1f' width='%.1f' height='%.1f' fill='%s'><title>%s</title></rect>" % (x, y0, w, max(y1 - y0, 1), colour, tip))

    def text(x, y, s, weight=600, size=12):
        body.append("<text x='%.1f' y='%.1f' fill='%s' text-anchor='middle' font-size='%d' font-weight='%d'>%s</text>" % (x, y, TEXT, size, weight, s))
    short = lambda v: '{:,}'.format(v) if v < 1000 else '%.1fK' % (v / 1000)
    bw = min(56, col * 0.6)
    for i, (r, name) in ((0, (rows[0], day(rows[0]['date']))), (len(per) + 1, (rows[-1], 'Now'))):
        x = L + col * (i + 0.5)
        bar(x - bw / 2, bw, 0, r['issues'], TOTAL, '%s: %s issues' % (r['date'], '{:,}'.format(r['issues'])))
        text(x, py(r['issues']) - 7, '{:,}'.format(r['issues']), 700, 13); text(x, H - B + 20, name, 400, 11)
    level, half = rows[0]['issues'], min(26, col * 0.3)
    for i, (name, c) in enumerate(per):
        x, up = L + col * (i + 1.5), level + c['added_new'] + c['added_existing']
        bar(x - half - 1, half, level, level + c['added_new'], CHANGES[0][2], '%s: %s added with new functions' % (name, '{:,}'.format(c['added_new'])))
        if c['added_existing']:
            bar(x - half - 1, half, level + c['added_new'], up, CHANGES[1][2], '%s: %s added in existing functions' % (name, '{:,}'.format(c['added_existing'])))
        text(x - half / 2 - 1, py(up) - 6, '+' + short(up - level), size=11)
        if c['resolved']:
            bar(x + 1, half, up, up - c['resolved'], CHANGES[2][2], '%s: %s resolved' % (name, '{:,}'.format(c['resolved'])))
            text(x + half / 2 + 1, py(up - c['resolved']) + 14, '\u2212' + short(c['resolved']), size=11)
        level = up - c['resolved']; text(x, H - B + 20, name, 400, 11)
    body += target(L, W - R, py(0), 'Target: 0', py(0) + 4)
    return svg(W, H, body, 'Structural issues: %s now, target 0' % '{:,}'.format(rows[-1]['issues']))


def load_confidence():
    """Rows of work/name_confidence_history.tsv; [] without it."""
    if not os.path.exists(CONFIDENCE): return []
    rows = [dict({k: int(r[k]) for k in [n for n, _, _ in NAMED] + ['weight']}, date=datetime.date.fromisoformat(r['date']), version=r['version']) for r in tsv(CONFIDENCE)]
    if len({r['version'] for r in rows}) > 1: raise ValueError('rows judged with different evidence')
    return rows


def chart_names(rows):
    """Function names by how sure they are, stacked as shares: proven at the bottom, no real name on top."""
    W, H, L, R, T, B = 820, 330, 60, 170, 58, 34
    d0, d1 = rows[0]['date'], rows[-1]['date']
    body, px, py = frame(W, H, L, R, T, B, d0, d1, 0, 100, 25, '', '%d%%')
    head, _ = legend(L, 10, [(l, c) for _, l, c in NAMED], W - L - R)
    body += head
    whole = [sum(r[c] for c, _, _ in NAMED) or 1 for r in rows]
    low = [0] * len(rows)
    for k, label, col in NAMED:
        high = [a + 100.0 * r[k] / n for a, r, n in zip(low, rows, whole)]
        up = ['%.1f,%.1f' % (px(r['date']), py(v)) for r, v in zip(rows, high)]
        down = ['%.1f,%.1f' % (px(r['date']), py(v) - (2 if v else 0)) for r, v in zip(rows, low)]      # a gap of 2 px between the areas
        body.append("<polygon points='%s' fill='%s' fill-opacity='0.75'/>" % (' '.join(up + down[::-1]), col))
        body.append("<text x='%d' y='%.1f' fill='%s' font-weight='600'>%s %.0f%%</text>" % (W - R + 8, (py(low[-1]) + py(high[-1])) / 2 + 4, TEXT, label, high[-1] - low[-1]))
        low = high
    for a, r in enumerate(rows):                               # hover: the whole height around each day
        x0 = (px(rows[a - 1]['date']) + px(r['date'])) / 2 if a else px(r['date'])
        x1 = (px(rows[a + 1]['date']) + px(r['date'])) / 2 if a + 1 < len(rows) else px(r['date'])
        body.append("<rect x='%.1f' y='%d' width='%.1f' height='%d' fill-opacity='0'><title>%s: %s</title></rect>" % (
            x0, T, x1 - x0, H - T - B, r['date'], ', '.join('%s %s' % ('{:,}'.format(r[k]), k) for k, _, _ in NAMED)))
    body += target(L, W - R, py(100), 'Target: 100%', py(100) + 4)
    return svg(W, H, body, 'Function names by evidence; target 100% proven or checked')


# ---- where the structural issues are ----------------------------------------

GROUPS = [('Types declared again instead of shared', ('type-private-copy',)),
          ('Leftovers of our tools: notes, generated names', ('note-tool-marker', 'name-generated')),
          ('Placeholder members and virtual functions', ('pad-false-offset', 'virt-filler')),
          ('Memory reached by offset or address', ('mem-offset-cast', 'mem-offset-index', 'mem-offset-macro', 'alloc-by-address', 'data-image-address', 'data-float-bits')),
          ('Objects and virtual calls built by hand', ('obj-this-adjust', 'obj-vtable-store', 'obj-deleting-dtor', 'obj-static-guard', 'virt-by-offset', 'fn-fastcall-member')),
          ('Code that only steers the compiler', ('steer-wrapper', 'hard-asm', 'hard-volatile', 'header-shape-macro', 'lib-open-private')),
          ('Unused declarations', ('decl-unused',))]
HEAT = [('none found', DONE, 1), ('up to 10', '#e8963a', 0.3), ('10 to 25', '#e8963a', 0.6), ('more than 25', '#e8963a', 1)]
HEAT_LIMITS = (0, 10, 25)
CELL = 4096


def load_places():
    """({rule: issues}, {address of a 4 KB cell: (bytes, issues)}) of work/struct_places.tsv; two empty ones without it."""
    if not os.path.exists(PLACES): return {}, {}
    rows = tsv(PLACES)
    return ({r['key']: int(r['issues']) for r in rows if r['kind'] == 'rule'},
            {int(r['key'], 16): (int(r['bytes']), float(r['issues'])) for r in rows if r['kind'] == 'cell'})


def chart_kinds(rules):
    """Issues per group of rules, largest first."""
    known = {r for _, g in GROUPS for r in g}
    data = [(l, sum(rules.get(r, 0) for r in g)) for l, g in GROUPS] + [('Other', sum(n for r, n in rules.items() if r not in known))]
    data = sorted((x for x in data if x[1]), key=lambda x: -x[1])
    W, X0, BW, y = 820, 330, 380, 12
    total, top, body = sum(n for _, n in data), data[0][1], []
    for label, n in data:
        body.append("<text x='%d' y='%d' fill='%s' text-anchor='end'>%s</text>" % (X0 - 12, y + 14, TEXT, label))
        body.append("<rect x='%d' y='%d' width='%.1f' height='18' rx='3' fill='%s'/>" % (X0, y, max(BW * n / top, 1), '#e8963a'))
        body.append("<text x='%.1f' y='%d' fill='%s' font-weight='600'>%s</text>" % (X0 + BW * n / top + 8, y + 14, TEXT, '{:,} ({:.0f}%)'.format(n, 100 * n / total)))
        y += 28
    return svg(W, y + 4, body, 'Structural issues by kind')


def chart_heat(cells, fns):
    """One square per 4 KB of code in address order, coloured by the density of structural issues."""
    W, X0, PER, P = 820, 84, 90, 8
    used = {}                                                  # square -> square whose figures it shows: a long function covers several
    for a, s in sorted((int(va, 16), s) for va, _, s, _, _ in fns if s > 0):
        used[a // CELL * CELL] = a // CELL * CELL
        for b in range(a // CELL * CELL + CELL, a + s, CELL): used.setdefault(b, a // CELL * CELL)
    end = max(used) + CELL
    body, x = ["<text x='16' y='23' fill='%s'>Issues per KB of code:</text>" % TEXT], 166
    for label, col, op in HEAT + [('not counted', GRID, 0.2)]:
        body.append("<rect x='%d' y='12' width='12' height='12' rx='2' fill='%s' fill-opacity='%s'/>" % (x, col, op))
        body.append("<text x='%d' y='23' fill='%s'>%s</text>" % (x + 18, TEXT, label)); x += 36 + int(7.2 * len(label))
    y, squares = 40, collections.defaultdict(list)
    for _, name, lo, hi in MAP_PARTS:
        lo, hi = lo // CELL * CELL, (hi or end) // CELL * CELL
        y += 16; body.append("<text x='16' y='%d' fill='%s' font-weight='600'>%s</text>" % (y, TEXT, name)); y += 8
        for i, a in enumerate(range(lo, hi, CELL)):
            r, c = divmod(i, PER)
            if not c and r % 2 == 0:
                body.append("<text x='%d' y='%d' fill='%s' font-size='9' text-anchor='end'>0x%06X</text>" % (X0 - 8, y + r * P + 7, TEXT, a))
            if a not in used: continue
            size, n = cells.get(used[a], (0, 0))
            col, op = (GRID, 0.2) if not size else HEAT[sum(n * 1024 / size > v for v in HEAT_LIMITS)][1:]
            squares[col, op].append('M%d %dh7v7h-7z' % (X0 + c * P, y + r * P))
        y += ((hi - lo) // CELL + PER - 1) // PER * P + 8
    body += ["<path fill='%s' fill-opacity='%s' d='%s'/>" % (col, op, ''.join(d)) for (col, op), d in sorted(squares.items())]
    return svg(W, y + 4, body, 'Structural issues by address')


# ---- markdown sections ---------------------------------------------------

def table(head, rows, right_from=1):
    al = ['---'] * right_from + ['---:'] * (len(head) - right_from)
    return '\n'.join('| ' + ' | '.join(map(str, r)) + ' |' for r in [head, al] + rows)


def sec_summary(reg, regn):
    g, gn = reg['game'], regn['game']
    gt = sum(g.values()); gi = integ(g)
    a, an = collections.Counter(), collections.Counter()
    for c in reg.values(): a.update(c)
    for c in regn.values(): an.update(c)
    at = sum(a.values())
    return table(['', 'Bytes', 'Share', 'Functions'], [
        ['**Game code integrated**', '%s KB of %s KB' % (kb(gi), kb(gt)), '**%s**' % pct(gi, gt),
         '{:,} of {:,}'.format(integ(gn), sum(gn.values()))],
        ['Game code near or better', '%s KB' % kb(gi + g['near']), pct(gi + g['near'], gt), '{:,}'.format(integ(gn) + gn['near'])],
        ['Whole executable integrated', '%s KB of %s KB' % (kb(integ(a)), kb(at)), pct(integ(a), at),
         '{:,} of {:,}'.format(integ(an), sum(an.values()))],
    ]) + ('\n\n"Integrated" counts functions merged into the source tree plus %s KB of exact matches waiting to be merged. '
          '"Near" means the rebuilt bytes differ only slightly from the original.' % kb(a['match']))


def sec_regions(reg, regn, img):
    rows = []
    for k, name, span in REGIONS:
        c, n = reg[k], regn[k]; t = sum(c.values())
        rows.append(['%s (%s)' % (name, span), '{:,}'.format(sum(n.values())), kb(t), pct(integ(c), t), pct(integ(c) + c['near'], t)]
                    + [kb(c[s]) for s, _, _ in STATUS[1:]])
    return ('![Function bytes by region and status](%s/progress_regions.svg)\n\n' % img
            + table(['Region', 'Functions', 'KB', 'Integrated', 'Near or better'] + ['%s KB' % l for _, l, _ in STATUS[1:]], rows))


def sec_map(img):
    return ('![Map of the binary](%s/progress_map.svg)\n\n'
            'Every function of `.text` in address order, as wide as its code and coloured by status '
            '(green integrated, blue near, purple draft, orange rough, grey not started or set aside).' % img)


def sec_trend(pts, total, img):
    return ('![Integrated game code bytes over time](%s/progress_trend.svg)\n\n'
            'Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; '
            'the first point is code with no dated source file). Latest: %s KB (%s); this file is rebuilt by `work/burn/mk.py` '
            'and can trail the headline numbers above.' % (img, kb(pts[-1][1]), pct(pts[-1][1], total)))


def sec_todo(fns):
    c, n, big = collections.Counter(), collections.Counter(), collections.Counter()
    for va, name, s, st, r in fns:
        if r == 'game' and st not in ('covered',):
            c[st] += s; n[st] += 1
            if s >= 1024: big[st] += 1
    left = sum(c.values())
    hint = {'match': 'exact match found; only needs merging', 'near': 'a few bytes off; usually the cheapest wins',
            'draft': 'compiles, larger differences', 'rough': 'first pass, structure only',
            'scaffold': 'no attempt yet', 'skip': 'set aside (hard or blocked)'}
    rows = [[LABEL[s], hint[s], '{:,}'.format(n[s]), '{:,}'.format(big[s]), kb(c[s]), pct(c[s], left)]
            for s, _, _ in STATUS[1:] if n[s]]
    return ('Game code that is not integrated yet, by status (%s KB in all):\n\n' % kb(left)
            + table(['Status', 'Meaning', 'Functions', 'of them >= 1 KB', 'KB', 'Share of remaining'], rows, right_from=2))


def bucket(s):
    for i, (a, b, _) in enumerate(BUCKETS):
        if a <= s < b: return i


def sec_sizes(fns):
    c = collections.defaultdict(collections.Counter); n = collections.defaultdict(collections.Counter)
    for va, name, s, st, r in fns:
        if r == 'game': c[bucket(s)][st] += s; n[bucket(s)][st] += 1
    used = [(k, l) for k, l, _ in STATUS if any(n[i][k] for i in n)]
    rows = []
    for i, (_, _, lab) in enumerate(BUCKETS):
        t = sum(c[i].values())
        rows.append([lab, '{:,}'.format(sum(n[i].values())), kb(t), pct(integ(c[i]), t)]
                    + ['{:,} / {}'.format(n[i][k], kb(c[i][k])) if n[i][k] else '' for k, _ in used])
    return ('Cells are functions / KB.\n\n'
            + table(['Size', 'Functions', 'KB', 'Integrated %'] + [l for _, l in used], rows))


def sec_classes(fns, cls, N=25):
    c = collections.defaultdict(collections.Counter); n = collections.Counter()
    att = 0
    for va, name, s, st, r in fns:
        k = cls.get(va)
        if k: c[k][st] += s; n[k] += 1; att += s
    tot = sum(s for _, _, s, _, _ in fns)
    rem = lambda k: sum(c[k].values()) - integ(c[k])
    top = sorted((k for k in c if rem(k)), key=lambda k: (-rem(k), k))[:N]
    rows = [['`%s`' % k, '{:,}'.format(n[k]), kb(sum(c[k].values())), pct(integ(c[k]), sum(c[k].values())), kb(rem(k)),
             kb(c[k]['near']), kb(c[k]['draft']), kb(c[k]['rough'] + c[k]['scaffold'] + c[k]['skip'])] for k in top]
    return ('Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the '
            'Windows symbols; they cover %s of all function bytes, so this is a partial view.\n\n' % pct(att, tot)
            + table(['Class', 'Functions', 'KB', 'Integrated', 'Remaining KB', 'Near KB', 'Draft KB', 'Rough or not started KB'], rows))


def about(v): return '{:,}'.format(round(v, -3))


def share_chosen(r): return '%.0f%%' % (100.0 * r['chosen'] / ((r['generated'] + r['weak'] + r['chosen']) or 1))


KINDS = [('function', 'Functions'), ('type', 'Types'), ('member', 'Members'), ('slot', 'Virtual methods'), ('parameter', 'Parameters'),
         ('local', 'Locals'), ('global', 'Globals')]


def sec_names(names, original, sure=()):
    """Names over time (work/names_history.tsv) and original names (work/name_evidence_history.tsv); each part only when its data exists."""
    n = '{:,}'.format
    o = []
    if sure:
        e = sure[-1]; total = sum(e[k] for k, _, _ in NAMED)
        what = {'proven': 'the original name, at least 90% likely', 'probable': 'some evidence for it, but weaker or not measured',
                'open': 'chosen by us or by a contributor; nothing proves or disproves it', 'against': 'another name is at least 90% likely, or the evidence speaks against ours',
                'unnamed': 'made by a tool, or says little (`F`, `tmp`)'}
        o += [table(['Function names', 'Meaning', 'Functions', 'Share'], [[l, what[k], n(e[k]), pct(e[k], total)] for k, l, _ in NAMED], right_from=2),
              'The chart at the top shows these shares per day, all judged with the evidence of today. Integrated functions only, without those that only pass a call '
              'on. For many functions no original name can be found; there the target means a name that somebody has checked against the code. Such checks are not recorded yet.']
    if names:
        rows = names['all']; e, first = rows[-1], rows[0]
        line = lambda label, r: [label] + [n(r[k]) for k in ('generated', 'weak', 'chosen')] + [share_chosen(r)]
        rest = {k: e[k] - sum(names[q][-1][k] for q, _ in KINDS) for k in ('generated', 'weak', 'chosen')}
        o += ['A name is *generated* when a tool, an address or a counter made it (`FUN_00412345`, `iVar3`, `field_0x34`), *weak* when it says little '
              '(`p`, `tmp`), and *chosen* otherwise. **Chosen does not mean right.** On %s, %s of the names were chosen.' % (first['date'], share_chosen(first)),
              table(['Names in our own code', 'Generated', 'Weak', 'Chosen', 'Share chosen'],
                    [line(label, names[k][-1]) for k, label in KINDS] + [line('Other', rest), line('**All**', e)], right_from=1),
              'A type or function that many files declare counts once. How it is counted: [docs/semantic-names.md](docs/semantic-names.md).']
    if original:
        r = original
        row = lambda label, k: [label, n(r[k]), pct(r[k], r['available'])]
        o += ['**Original names.** For %s of the %s functions in the executable (%s) a name the developers used is available: at least 90%% likely by '
              'measured evidence such as the Mac versions of the game, library code, or a few kinds of case judged by hand. That is not certainty.'
              % (n(r['available']), n(r['functions']), pct(r['available'], r['functions'])),
              table(['Functions with an original name available', 'Functions', 'Share'],
                    [row('Our source uses it', 'used'), row('Our source has another name', 'other'), row('Our source has a generated name', 'generated'),
                     row('Our source has a weak name', 'weak')] + [row('Only passes a call on, made by a tool, gets no name', 'forwarding')] * bool(r['forwarding']) + [row('Not integrated yet', 'missing')], right_from=1),
              'For another %s functions there is only an estimate; they are not in the table. No evidence is not proof of a wrong name. '
              'How the evidence is weighed: [docs/name-evidence.md](docs/name-evidence.md).' % n(r['estimated'])]
        if r['recheck']:
            o.append('%s names chosen or confirmed earlier should be looked at again: the evidence or the source has changed since.' % n(r['recheck']))
    return '\n\n'.join(['### Names'] + o) if o else ''


def sec_overview(reg, struct, sure, img):
    """The three stages: one chart and one or two sentences each."""
    a = collections.Counter()
    for c in reg.values(): a.update(c)
    o = ['**1. Matching: does our source compile to the original bytes?**', '![Share of the executable that matches](%s/overview_matching.svg)' % img,
         '%s KB of %s KB of code. The target is all of it.' % (kb(integ(a)), kb(sum(a.values())))]
    if struct:
        o += ['**2. Structural: is it built the way a C++ programmer would build it?**', '![Structural issues: added, resolved and left](%s/overview_structure.svg)' % img,
              'An issue is a place that breaks one of our [structural rules](docs/structural-rules.md), counted by scripts. Newly matched functions bring '
              'issues with them; clean-up removes them.']
    if sure:
        e = sure[-1]; n = sum(e[k] for k, _, _ in NAMED)
        o += ['**3. Semantic: do the names say what things mean?**', '![Function names by strength of the evidence](%s/overview_names.svg)' % img,
              'How sure we are that a function has its original name, judged by evidence such as the Mac versions of the game. Weighted by how often '
              'each kind of evidence is right, about %.0f%% of the function names are backed so far. For types, members and variables there is no such evidence yet.'
              % (100.0 * e['weight'] / n)]
    return '\n\n'.join(o)


def sec_structure(struct, rules, cells, img):
    """What kind of structural issues are left and where, from the two tables of tools/struct_history.py; '' without them."""
    if not struct: return ''
    e, first = struct[-1], struct[0]
    n = '{:,}'.format
    rate = lambda r: '{:,.0f}'.format(1000 * r['issues'] / r['functions'])
    new, old, gone = (sum(r[k] for r in struct[1:]) for k in ('added_new', 'added_existing', 'resolved'))
    kind = lambda k: pct(e[k], e['functions'])
    only = '{:.2f}%'.format(100.0 * (e['ok1_functions'] - e['ok2_functions']) / e['functions'])
    o = ['### Structure']
    if rules:
        o += ['**What is left, by kind**', '![Structural issues by kind](%s/structure_kinds.svg)' % img]
    if cells:
        o += ['**Where it is**', '![Structural issues by address](%s/structure_map.svg)' % img,
              'Each square is 4 KB of the executable, in address order. Grey: not integrated yet or third-party code.']
    o += ['**How far functions are**',
          table(['Functions', 'Share'], [['No issue found', kind('ok2_functions')], ['Issues only in the types and declarations they use', only],
                                         ['Issues in their own code', '{:.2f}%'.format(100.0 * (e['functions'] - e['ok1_functions']) / e['functions'])]])]
    text = ['- **Counted by scripts:** %s issues in %s functions, %s per 1,000 functions (%s on %s). Third-party code is left out.' % (
                n(e['issues']), n(e['functions']), rate(e), rate(first), first['date']),
            '- **Since %s:** %s came with new functions, %s appeared in existing ones, %s were resolved.' % (first['date'], n(new), n(old), n(gone))]
    for s in [r for r in struct if r['reader_issues'] != ''][-1:]:
        text.append('- **Seen only by a reader:** about %s (95%% range %s to %s), estimated on %s from a random 10%% of the functions read by a language model. '
                    'This overlaps a little with the count of the scripts.' % (
            about(s['reader_issues']), about(s['reader_low']), about(s['reader_high']), s['date']))
    text.append('- **Nothing found is not proof** that a function is free of problems. New rules raise the count without the code getting worse; '
                'the counts of all dates are then computed again.')
    return '\n\n'.join(o + ['\n'.join(text), 'How it is measured: [docs/structural-review.md](docs/structural-review.md).'])


# ---- main ----------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--out', default=OUT)
    out = os.path.abspath(ap.parse_args().out)
    fns = load_fns(); pts, total = load_daily()
    reg = collections.defaultdict(collections.Counter); regn = collections.defaultdict(collections.Counter)
    for va, name, s, st, r in fns: reg[r][st] += s; regn[r][st] += 1
    os.makedirs(IMG, exist_ok=True)
    cls = class_map(fns)
    for fn, text in (('progress_regions.svg', chart_regions(reg)), ('progress_trend.svg', chart_trend(pts, total)),
                     ('progress_map.svg', chart_map(fns, cls))):
        with open(os.path.join(IMG, fn), 'w', encoding='utf-8', newline='\n') as f: f.write(text)
    whole = collections.Counter()
    for c in reg.values(): whole.update(c)
    with open(os.path.join(IMG, 'overview_matching.svg'), 'w', encoding='utf-8', newline='\n') as f: f.write(chart_matching(integ(whole), sum(whole.values())))
    struct, rules, cells = [], {}, {}
    try:                                  # an extra: trouble here must not stop the rest
        struct = load_struct()
        if len(struct) > 1:
            charts = [('overview_structure.svg', chart_waterfall(struct))]
            rules, cells = load_places()
            if rules and sum(rules.values()) != struct[-1]['issues']:
                print('WARNING: work/struct_places.tsv is of another day than work/struct_history.tsv; run `python tools/struct_history.py update`')
            if rules: charts.append(('structure_kinds.svg', chart_kinds(rules)))
            if cells: charts.append(('structure_map.svg', chart_heat(cells, fns)))
            for fn, text in charts:
                with open(os.path.join(IMG, fn), 'w', encoding='utf-8', newline='\n') as f: f.write(text)
        else:
            struct = []
    except (ValueError, KeyError, TypeError, OSError, IndexError) as e:
        struct, rules, cells = [], {}, {}
        print('WARNING: structural figures left out, work/struct_history.tsv is not usable: %s' % e)
    names = {}
    try:
        names = load_names()
        if names and len(names['all']) > 1:
            sec_names(names, None)
        else:
            names = {}
    except (ValueError, KeyError, TypeError, OSError, IndexError, ZeroDivisionError) as e:
        names = {}
        print('WARNING: figures about names left out, work/names_history.tsv is not usable: %s' % e)
    sure = []
    try:
        sure = load_confidence()
        if len(sure) > 1:
            with open(os.path.join(IMG, 'overview_names.svg'), 'w', encoding='utf-8', newline='\n') as f: f.write(chart_names(sure))
        else:
            sure = []
    except (ValueError, KeyError, TypeError, OSError, IndexError, ZeroDivisionError) as e:
        sure = []
        print('WARNING: the chart of the names left out, work/name_confidence_history.tsv is not usable: %s' % e)
    original = None
    try:
        original = load_original()
    except (ValueError, KeyError, TypeError, OSError) as e:
        print('WARNING: figures about original names left out, work/name_evidence_history.tsv is not usable: %s' % e)
    img = os.path.relpath(IMG, os.path.dirname(out)).replace(os.sep, '/')
    parts = {'overview': sec_overview(reg, struct, sure, img), 'summary': sec_summary(reg, regn), 'regions': sec_regions(reg, regn, img), 'trend': sec_trend(pts, total, img),
             'todo': sec_todo(fns), 'sizes': sec_sizes(fns), 'classes': sec_classes(fns, cls), 'map': sec_map(img),
             'structure': sec_structure(struct, rules, cells, img), 'names': sec_names(names, original, sure),
             'updated': '<sub>Last updated %s (newest date in the progress data).</sub>' % pts[-1][0].isoformat()}
    with open(TPL, encoding='utf-8') as f: md = f.read()
    for k, v in parts.items(): md = md.replace('<!-- progress:%s -->' % k, v)
    with open(out, 'w', encoding='utf-8', newline='\n') as f: f.write(md)
    g = reg['game']; gt = sum(g.values())
    print('wrote', out, '| game integrated %d %s, near-or-better %s' % (integ(g), pct(integ(g), gt), pct(integ(g) + g['near'], gt)))


if __name__ == '__main__':
    main()
