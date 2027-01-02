#!/usr/bin/env python3
"""Where code belongs in the original file tree (docs/library-reconstruction.md), for moving sources.

  ./sc4 filetree where <VA or name> ... [--json]   target path of a function or variable, and how it is known
  ./sc4 filetree tree [PREFIX] [--counts] [--mac] [--json]   every known path (source files and headers)
  ./sc4 filetree file <path> [--json]              what belongs in one file
  python tools/filetree.py build <mac64_symbols.zip or folder>   re-import the Mac names (issue #169)

Targets are layout A: src/ followed by the original path. Every answer says how it is known; none is proof
that the Windows project had that path. The addresses are worked out on each call from the tracked tables;
only the Mac names are stored (work/libmap/filetree_mac.tsv, names and paths only, by alfrothull)."""
import bisect, collections, csv, io, json, os, re, sys, zipfile

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
DB = 'work/libmap/filetree_mac.tsv'
# Rows of pairs_without_position.tsv that turned out wrong when they were compared with their code (work/libmap/more_pairs.tsv)
WRONG_PAIRS = frozenset('''00557290 00602190 006D5AE0 00700E60 007C2EB0 0084BD40 00876894 0087C4C0 0087D670
    0088FF4E 00892EA0 008DBBE0 008DBF70 008FBDBD 0090AE54 0090B9E7 0090FD90 0094309C
    004FA960 00626860 007C3230 008CD710'''.split())
EAMAD = (0x823F78, 0x825B58)      # the doc's range: no original path is known
RANK = ('high', 'medium', 'low', 'none')


def lines(path):
    with open(os.path.join(ROOT, path), encoding='utf-8') as f:
        return [l.rstrip('\r\n') for l in f if l.strip() and not l.startswith('#')]


def table(path):
    return list(csv.DictReader(lines(path), delimiter='\t', quoting=csv.QUOTE_NONE))


def target(path):
    return 'src/' + path if path else None


def bare(name):
    """A C++ name without parameter list: cX::f(int) const -> cX::f."""
    depth, start = 0, 0
    for i, c in enumerate(name):
        if c == '<':
            depth += 1
        elif c == '>':
            depth -= 1
        elif c == '(' and depth <= 0 and not name.startswith('(anonymous', i) and name[:i][-8:] != 'operator':
            return name[start:i]
    return name


def demangle(symbol):
    """?f@cX@@... -> cX::f, enough to look a name up; anything else is returned as it is."""
    m = re.match(r'\?\?([01])(\w+(?:@\w+)*)@@', symbol)
    if m:
        scope = m[2].split('@')[::-1]
        return '::'.join(scope + [('~' if m[1] == '1' else '') + scope[-1]])
    m = re.match(r'\?(\w+(?:@\w+)*)@@', symbol)
    return '::'.join(m[1].split('@')[::-1]) if m else symbol


def build(source):
    """Write DB from the contributor's lists. They are data: only names, paths and addresses are read."""
    if os.path.isdir(source):
        read = lambda n: open(os.path.join(source, n), encoding='utf-8').read()
    else:
        archive = zipfile.ZipFile(source)
        read = lambda n: archive.read(n).decode('utf-8')

    def rows(name):
        body = [l for l in read(name).split('\n') if l and not l.startswith('#')]
        return csv.DictReader(io.StringIO('\n'.join(body)), delimiter='\t', quoting=csv.QUOTE_NONE)

    safe = lambda s: s and not s.startswith('@') and all(c >= ' ' for c in s)
    funcs, data = collections.defaultdict(set), collections.defaultdict(set)
    for r in rows('functions.tsv'):
        if safe(r['name']) and safe(r['source_file']):
            funcs[r['source_file']].add((r['name'], r['static'] == '1'))
    for r in rows('variables.tsv'):
        if safe(r['name']) and safe(r['source_file']) and not re.match(r'(typeinfo|vtable|guard variable|VTT|construction)', r['name']):
            data[r['source_file']].add((r['name'], r['static'] == '1'))
    with open(os.path.join(ROOT, DB), 'w', encoding='utf-8', newline='\n') as out:
        out.write('# Names of the 64-bit Mac edition of SimCity 4 (Aspyr 1.2.1) by source file, by alfrothull (issue #169). Names and paths only.\n'
                  '# Written by `python tools/filetree.py build`; used by tools/filetree.py. Not verified against the Mac binary.\n'
                  '# "@F path": functions of that file; "@V path": variables; a trailing tab and s = static.\n'
                  '# "@I": Windows address and file, from the pairing made without file, neighbour or table slot (lower threshold). 22 wrong rows of the list are taken out; they are named in more_pairs.tsv.\n')
        for tag, group in (('@F', funcs), ('@V', data)):
            for path in sorted(group):
                out.write('%s %s\n' % (tag, path))
                out.writelines(n + ('\ts' if s else '') + '\n' for n, s in sorted(group[path]))
        out.write('@I\n')
        count = 0
        for r in rows('pairs_without_position.tsv'):
            if re.fullmatch(r'[0-9A-F]{8}', r['va']) and r['va'] not in WRONG_PAIRS and safe(r['source_file']):
                out.write('%s\t%s\n' % (r['va'], r['source_file']))
                count += 1
    print('%s: %d functions, %d variables, %d independent pairs'
          % (DB, sum(map(len, funcs.values())), sum(map(len, data.values())), count))


class Tree:
    def __init__(self):
        self.mac = []                 # (name, path, kind, static)
        self.independent = {}
        tag = path = None
        for l in lines(DB):
            if l.startswith('@'):
                tag, path = l[1], l[3:]
            elif tag == 'I':
                va, f = l.split('\t')
                self.independent[va] = f
            else:
                name, _, flag = l.partition('\t')
                self.mac.append((name, path, 'function' if tag == 'F' else 'variable', flag == 's'))
        self.paths = collections.defaultdict(set)       # path -> how it is known
        for r in table('work/libmap/mac64_tree.tsv'):
            self.paths[r['path']].add('Mac ' + ('source' if r['kind'] == 'compiled' else r['kind']))
        for r in table('work/libmap/files.tsv'):
            self.paths[r['file']].add('Mac pairs')

        self.funcs = {f['va']: f for f in table('work/fndb.tsv')}
        self.pairs = {}
        for name, kind in (('mac64_variables', 'variable'), ('mac64_pairs_2', 'function'), ('mac64_pairs', 'function')):
            for r in table('names/%s.tsv' % name):
                self.pairs[r['va']] = dict(r, table=name, kind=kind)
        self.several = collections.defaultdict(set)
        for r in table('names/mac64_several.tsv'):
            self.several[r['va']].add(r['source_file'])
        self.sources = {}
        for l in lines('reconstruction/decompiled.txt'):
            m = re.match(r'([0-9A-F]{8})\b.*\s(src/\S+)\s*$', l)
            if m:
                self.sources[m[1]] = 'reconstruction/' + m[2]
        self.placed = {}
        for l in lines('reconstruction/place/libs/ranges.txt'):
            m = re.match(r'([0-9A-F]{8}) \w+ text\s+# (\S+) ([^:]+):', l)
            if m:
                self.placed[m[1]] = (m[2], m[3])
                self.paths['[%s]/%s' % (m[2], m[3])].add('placed object (object name, not a path)')
        self.intel = []
        for r in table('work/gimex_modules.tsv'):
            mods = [m.replace('\\', '/') for m in r['modules'].split()]
            self.intel.append((int(r['start'], 16), int(r['end'], 16), r['placed'] == 'yes', mods))
            for m in mods:
                self.paths[m].add('Intel compile record')
        self.paths['EAMad/'].add('EA MAD decoder (our folder name; original path unknown)')
        self.libs = [(int(r['first'], 16), int(r['last'], 16), r['dir']) for r in table('work/libmap/libs.tsv')]
        self._interpolate()

    def _interpolate(self):
        """The same file (or folder) on both sides, as in work/libmap/libmap.py."""
        order = sorted((v for v, f in self.funcs.items() if f['kind'] == 'code'), key=lambda v: int(v, 16))
        solid = [i for i, v in enumerate(order) if v in self.pairs and self._content(v) and len(self.several.get(v, ())) < 2]
        self.between = {}
        for i, j in zip(solid, solid[1:]):
            a, b = self.pairs[order[i]]['source_file'], self.pairs[order[j]]['source_file']
            for v in order[i + 1:j]:
                if a == b:
                    self.between[v] = (a, None)
                elif a.rsplit('/', 1)[0] == b.rsplit('/', 1)[0]:
                    self.between[v] = (None, a.rsplit('/', 1)[0])

    def _content(self, va):
        r = self.pairs[va]
        if r['table'] == 'mac64_pairs':
            return bool(set(r['clues'].split(',')) - {'file', 'slot', ''})
        return r['class'] in ('sure', 'likely')

    def assign(self, va):
        """Best answer for one address: path (or None), folder, how, confidence, and what else applies."""
        a = {'va': va, 'name': self.funcs.get(va, {}).get('name'), 'path': None, 'folder': None,
             'how': 'unknown', 'confidence': 'none', 'note': '', 'source': self.sources.get(va)}
        pair, n = self.pairs.get(va), int(va, 16)
        between = self.between.get(va, (None, None))
        several = sorted(self.several.get(va, ()))
        block = next((d for first, last, d in self.libs if first <= n <= last), None)
        record = next((r for r in self.intel if r[0] <= n < r[1]), None)

        def answer(how, confidence, path=None, folder=None, note=''):
            a.update(how=how, confidence=confidence, path=path, folder=folder or (path.rsplit('/', 1)[0] if path and '/' in path else None), note=note)

        if pair and len(several) < 2:
            path, content = pair['source_file'], self._content(va)
            agree = between[0] == path or self.independent.get(va) == path
            confidence = ('high' if agree else 'medium') if content else ('medium' if agree else 'low')
            answer('direct pairing' if content else 'direct pairing (position clues only)', confidence, path,
                   note='%s, %s' % (pair['table'], pair.get('class') or 'score ' + (pair.get('score') or '-')))
            if pair['kind'] == 'variable' and pair['class'] == 'candidate':
                a['confidence'] = 'low'
            a['mac_name'] = pair['mac_name']
        elif len(several) > 1:
            answer('several files (one body stands for several functions)', 'low', note=', '.join(several))
        elif va in self.placed:
            lib, obj = self.placed[va]
            answer('placed object', 'high', '[%s]/%s' % (lib, obj), note='object name of the public library, not a path')
        elif record:
            exact = record[2] and len(record[3]) == 1
            answer('Intel compile record', 'high' if exact else 'low', record[3][0] if exact else None,
                   note='' if exact else 'one of: ' + ' '.join(record[3]))
        elif va in self.independent:
            answer('independent pairing', 'low', self.independent[va], note='no published pair; lower threshold')
        elif between[0]:
            answer('interpolated from neighbours', 'low', between[0], note='guess')
        elif EAMAD[0] <= n < EAMAD[1]:
            answer('EA MAD decoder range', 'low', 'EAMad/', note='our folder; original library and file unknown')
        elif between[1]:
            answer('interpolated from neighbours (folder only)', 'low', folder=between[1], note='guess')
        elif block:
            answer('library block only', 'low', folder=block, note='edges of the block are approximate')
        a['target'] = target(a['path']) or (target(a['folder']) + '/' if a['folder'] else None)
        return a

    def by_name(self, query):
        """(addresses, Mac entries without an address) whose name is the query, or ends in ::query."""
        query = bare(demangle(query.strip()))
        hit = lambda name: bool(name) and (name == query or name.endswith('::' + query))
        found = {v for v, r in self.pairs.items() if hit(bare(r['mac_name']))}
        found |= {v for v, f in self.funcs.items() if f['name'] == query or hit(bare(demangle(f['name'] or '')))}
        for r in table('names/in_use.tsv'):
            if query in (r['new'], r['original']) or hit(r['new']):
                found.add(r['function'])
        paired = {(r['mac_name'], r['source_file']) for r in self.pairs.values()}
        rest = [{'mac_name': n, 'path': p, 'target': target(p), 'kind': k, 'static': s,
                 'how': 'Mac list, no Windows address paired', 'confidence': 'low'}
                for n, p, k, s in self.mac if hit(bare(n)) and (n, p) not in paired]
        return sorted(found, key=lambda v: int(v, 16)), rest

    def where(self, query):
        m = re.fullmatch(r'(?:0x)?([0-9A-Fa-f]{6,8})', query)
        if m:
            return {'query': query, 'addresses': [self.assign('%08X' % int(m[1], 16))], 'mac_only': []}
        found, rest = self.by_name(query)
        return {'query': query, 'addresses': [self.assign(v) for v in found], 'mac_only': rest}

    def listing(self, prefix='', mac_port=False):
        prefix = prefix[4:] if prefix.startswith('src/') else prefix
        out = [p for p in self.paths if p.startswith(prefix) and (mac_port or prefix.startswith('Mac') or not p.startswith('Mac/'))]
        return sorted(out, key=str.lower)

    def counts(self):
        windows = collections.Counter(self.assign(v)['path'] for v, f in self.funcs.items() if f['kind'] == 'code')
        mac = collections.Counter(p for _, p, k, _ in self.mac if k == 'function')
        return windows, mac

    def file(self, path):
        path = path.replace('\\', '/')
        path = path[4:] if path.startswith('src/') else path
        match = [p for p in self.paths if p.lower() == path.lower()] or \
                [p for p in self.paths if p.lower().endswith('/' + path.lower())]
        if len(match) != 1:
            return {'query': path, 'matches': sorted(match)}
        p = match[0]
        vas = {v for v, f in self.funcs.items() if f['kind'] == 'code'} | set(self.pairs)
        here = [a for a in map(self.assign, sorted(vas, key=lambda v: int(v, 16))) if a['path'] == p]
        paired = {a.get('mac_name') for a in here}
        return {'path': p, 'target': target(p), 'known_from': sorted(self.paths[p]), 'addresses': here,
                'mac_only': [{'mac_name': n, 'kind': k, 'static': s} for n, q, k, s in self.mac if q == p and n not in paired]}


def show(a):
    print('%s  %s  [%s, confidence %s]%s' % (a['va'], a['target'] or '-', a['how'], a['confidence'],
                                            '  ' + a['note'] if a['note'] else ''))
    name = a.get('mac_name') or a['name']
    if name or a['source']:
        print('    %s%s' % (name or '', '  now in ' + a['source'] if a['source'] else ''))


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    flags = {x for x in argv if x.startswith('--')}
    args = [x for x in argv if not x.startswith('--')]
    cmd, args = (args[0], args[1:]) if args else ('', [])
    if flags - {'--json', '--counts', '--mac'} or cmd not in ('build', 'where', 'tree', 'file') or (cmd != 'tree' and not args):
        print(__doc__)
        return 2
    if cmd == 'build':
        build(args[0])
        return 0
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    tree = Tree()
    if cmd == 'where':
        results = [tree.where(q) for q in args]
        if '--json' in flags:
            print(json.dumps({'results': results}))
        else:
            for r in results:
                for a in r['addresses']:
                    show(a)
                for m in r['mac_only']:
                    print('--------  %s  [%s]\n    %s' % (m['target'], m['how'], m['mac_name']))
                if not r['addresses'] and not r['mac_only']:
                    print('%s: not found' % r['query'])
        return 0 if all(r['addresses'] or r['mac_only'] for r in results) else 1
    if cmd == 'tree':
        paths = tree.listing(args[0] if args else '', '--mac' in flags)
        windows, mac = tree.counts() if '--counts' in flags else ({}, {})
        rows = []
        for p in paths:
            row = {'path': p, 'target': target(p), 'known_from': sorted(tree.paths[p])}
            if '--counts' in flags:
                row.update(windows_functions=windows[p], mac_functions=mac[p])
            rows.append(row)
        if '--json' in flags:
            print(json.dumps({'paths': rows}))
        else:
            if '--counts' in flags:
                print('# windows functions, Mac functions, path, how the path is known')
            for r in rows:
                head = '%6d %6d  ' % (r['windows_functions'], r['mac_functions']) if '--counts' in flags else ''
                print('%s%s  (%s)' % (head, r['target'], ', '.join(r['known_from'])))
            print('# %d paths' % len(rows))
        return 0 if rows else 1
    r = tree.file(args[0])
    if '--json' in flags:
        print(json.dumps(r))
    elif 'path' not in r:
        print('%s: %s' % (args[0], 'several paths:\n  ' + '\n  '.join(r['matches']) if r['matches'] else 'no such path'))
    else:
        print('%s  (%s)' % (r['target'], ', '.join(r['known_from'])))
        for a in r['addresses']:
            show(a)
        print('# Mac functions and variables of this file without a Windows address here: %d' % len(r['mac_only']))
        for m in r['mac_only']:
            print('    %s%s%s' % (m['mac_name'], '  (static)' if m['static'] else '', '  (variable)' if m['kind'] == 'variable' else ''))
    return 0 if 'path' in r else 1


if __name__ == '__main__':
    sys.exit(main())
