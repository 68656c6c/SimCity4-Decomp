"""Tests of the areas in tools/claims.py and of what tools/struct_work.py does with them: python tests/test_claims.py [-v]
A made-up thread stands in for GitHub: every call to gh ends in Fake.run, so nothing is read from or posted to the network."""
import contextlib
import datetime
import io
import json
import os
import re
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import claims  # noqa: E402
import struct_work  # noqa: E402

SRC = 'reconstruction/src/game/'


def ago(hours):
    return claims.stamp(claims.now() - datetime.timedelta(hours=hours))


class Fake:
    """gh: one discussion, some pull requests"""
    def __init__(self):
        self.me, self.comments, self.prs, self.calls, self.fail, self.long = 'me', [], [], [], '', []

    def add(self, who, *lines, hours=0.0, created=None):
        url = 'https://github.com/o/r/discussions/1#discussioncomment-%d' % (len(self.calls) + len(self.comments) + 1000)
        self.comments.append(dict(id='x', url=url, body='\n'.join(lines), createdAt=ago(hours if created is None else created),
                                  updatedAt=ago(hours), author={'login': who} if who else None))
        return url

    def area(self, who, name, hours=0.0, state='working', **k):
        return self.add(who, 'sc4-area v1 | %s | %s | %s | %s' % (name, who, state, ago(hours)), hours=hours, **k)

    def pr(self, number, who, *files, count=None):
        self.prs.append(dict(number=number, author={'login': who}, changedFiles=count or len(files), files=[{'path': f} for f in files]))

    def wrote(self):
        return [c for c in self.calls if c[0][:2] == ['discussion', 'comment']]

    def run(self, args, inp=None):
        self.calls.append((args, inp))
        if self.fail and self.fail in ' '.join(args):
            raise claims.Off('gh failed')
        if args[:2] == ['api', 'user']:
            return self.me + '\n'
        if args[:2] == ['api', 'graphql']:
            return json.dumps({'data': {'repository': {'discussion': {'comments': {'pageInfo': {'hasPreviousPage': False}, 'nodes': self.comments}}}}})
        if args[:2] == ['pr', 'list']:
            return json.dumps(self.prs)
        if args[:2] == ['api', '--paginate']:
            return '\n'.join(self.long)
        assert args[:2] == ['discussion', 'comment'], args
        if '--delete' in args:
            self.comments = [c for c in self.comments if c['url'] != args[2]]
        elif '--edit' in args:
            for c in self.comments:
                if c['url'] == args[2]:
                    c.update(body=inp, updatedAt=ago(0))
        else:
            return self.add(self.me, inp)
        return ''


class Case(unittest.TestCase):
    def setUp(self):
        self.gh = Fake()
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        env = {'SC4_CLAIMS_THREAD': 'o/r#1', 'SC4_CLAIMS': '1', 'SC4_CLAIM_PRUNE': '1', 'SC4_HANDLE': ''}
        for p in (mock.patch.object(claims, 'run', self.gh.run), mock.patch.object(claims, 'STORE', tmp.name), mock.patch.dict(os.environ, env),
                  mock.patch.object(claims.subprocess, 'run', side_effect=AssertionError('a real call'))):
            p.start()
            self.addCleanup(p.stop)

    def cmd(self, *args):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = claims.main(list(args))
        return code, out.getvalue(), err.getvalue()


class Names(unittest.TestCase):
    def test_one_spelling(self):
        for given, want in (('cFoo', 'cFoo'), ('cFoo.h', 'cFoo'), ('reconstruction/include/cFoo.h', 'cFoo'), ('include/lua/lgc.h', 'reconstruction/include/lua/lgc.h'),
                            ('game/cFoo/', SRC + 'cFoo'), ('reconstruction\\src\\game\\cFoo\\A.cpp', SRC + 'cFoo/A.cpp')):
            self.assertEqual(claims.area_norm(given), want)

    def test_refused(self):
        for bad in ('', '@me', 'a@b', 'https://x.y/z', 'www.x.com', 'x.com/a/b', '#146', 'a b', 'a|b', '[a](b)', '<b>', '`a`', 'a\nb', 'a\x1b[2J', '\u0441Foo', 'x' * 65,
                    'game', 'reconstruction/src', 'reconstruction/src/game', 'reconstruction/include', 'game/../../tools', 'game/@me', 'game/a//b',
                    'game/' + '/'.join(['a' * 40] * 4), '005D1990', '-x', '/etc/passwd', 'C:/x/y'):
            got = claims.area_norm(bad)
            self.assertTrue(got is None or bad in ('game', 'x.com/a/b'), (bad, got))
        self.assertEqual(claims.area_norm('x.com/a/b'), 'reconstruction/src/x.com/a/b')      # a path of ours, no link

    def test_touch(self):
        for a, b, want in (('cFoo', 'cfoo', True), ('cFoo', SRC + 'cFoo/A.cpp', True), ('cFoo', SRC + 'cFooBar/A.cpp', False), ('game', SRC + 'cFoo', False),
                           (SRC + 'cFoo', SRC + 'cFoo/A.cpp', True), (SRC + 'cFoo', SRC + 'cFoo2', False), ('cFoo', 'cBar', False),
                           ('lua', 'reconstruction/include/lua/lgc.h', True)):
            self.assertIs(claims.area_touch(a, b), want, (a, b))
            self.assertIs(claims.area_touch(b, a), want, (b, a))


class Areas(Case):
    def test_claim_done_abandon(self):
        self.assertEqual(self.cmd('area', 'cFoo.h', 'game/cBar', 'cFoo')[0], 0)
        self.assertEqual(len(self.gh.wrote()), 1)
        body = self.gh.comments[0]['body'].splitlines()
        self.assertEqual([x.split(' | ')[1] for x in body], ['cFoo', SRC + 'cBar'])
        self.assertIn('done cFoo', self.cmd('area-done', 'cFoo')[1])
        self.assertRegex(self.gh.comments[0]['body'], r'cFoo \| me \| done')
        self.gh.me = 'other'
        self.assertEqual(self.cmd('areas', 'cFoo')[0], 0)                                      # done: free again
        self.assertEqual(self.cmd('areas', 'cBar')[0], 10)
        self.assertIn('no claim of mine', self.cmd('area-abandon', 'game/cBar')[1])
        self.gh.me = 'me'
        self.assertIn('abandoned', self.cmd('area-abandon', 'game/cBar')[1])
        self.assertNotIn('cBar', self.gh.comments[0]['body'])

    def test_abandoning_the_last_line_deletes_the_comment(self):
        self.cmd('area', 'cFoo')
        self.cmd('area-abandon', 'cFoo')
        self.assertEqual(self.gh.comments, [])

    def test_taken(self):
        self.gh.area('ann', 'cFoo', 1)
        code, out, err = self.cmd('area', 'cFoo', 'cBar')
        self.assertEqual(code, 10)
        self.assertIn('taken: cFoo (cFoo, claimed by ann 1.0h ago)', err)
        self.assertIn('claimed cBar', out)
        self.assertNotIn('cFoo', self.gh.comments[-1]['body'])
        self.assertEqual(self.cmd('area', 'game/cFoo')[0], 10)
        self.assertEqual(len(self.gh.wrote()), 1)

    def test_same_life_as_functions(self):
        self.gh.area('ann', 'cFoo', claims.TTL_H + 0.1)
        self.gh.area('ann', 'cBar', claims.TTL_H - 0.1)
        self.assertEqual((self.cmd('areas', 'cFoo')[0], self.cmd('areas', 'cBar')[0]), (0, 10))
        self.gh.area('ann', 'cOld', claims.DONE_H + 0.1, 'done')
        self.gh.area('ann', 'cNew', claims.DONE_H - 0.1, 'done')
        claims._cache_drop()
        out = self.cmd('areas')[1]
        self.assertIn('cNew ann done', out)
        self.assertNotIn('cOld', out)

    def test_renewed_in_its_own_comment(self):
        url = self.gh.area('me', 'cFoo', 2)
        code, out, _ = self.cmd('area', 'cFoo')
        self.assertEqual((code, len(self.gh.comments)), (0, 1))
        self.assertIn('renewed cFoo', out)
        self.assertEqual(self.gh.wrote()[0][0][2:6], [url, '-R', 'o/r', '--edit'])
        self.assertLess((claims.now() - claims.areas_live(claims.fetch())[0]['at']).total_seconds(), 60)

    def test_renewed_often_moves_to_a_new_comment(self):
        old = self.gh.area('me', 'cFoo', 2, created=claims.DONE_H + 5)
        self.assertIn('renewed cFoo', self.cmd('area', 'cFoo')[1])
        self.assertEqual(len(self.gh.comments), 1)
        self.assertNotEqual(self.gh.comments[0]['url'], old)

    def test_the_older_claim_keeps_it(self):
        self.gh.area('me', 'cFoo', 2)
        self.gh.area('ann', 'cFoo', 1)
        self.assertEqual(self.cmd('area', 'cFoo')[0], 0)

    def test_limit(self):
        code, out, err = self.cmd('area', *['c%d' % i for i in range(claims.MAX_WORKING + 2)])
        self.assertEqual((code, out.count('claimed'), err.count('not claimed')), (1, claims.MAX_WORKING, 2))
        self.gh.add('ann', *['sc4-area v1 | cX%d | ann | working | %s' % (i, ago(1)) for i in range(39)])
        claims._cache_drop()
        self.assertEqual(sum(a['who'] == 'ann' for a in claims.areas_live(claims.fetch())), claims.MAX_WORKING)

    def test_own_finished_lines_are_pruned(self):
        self.gh.area('me', 'cOld', 5)
        self.gh.area('me', 'cDone', claims.DONE_H + 1, 'done')
        keep = [self.gh.area('ann', 'cOld2', 5), self.gh.area('me', 'cDone2', 1, 'done'),
                self.gh.add('me', 'some text', 'sc4-area v1 | cOld3 | me | working | ' + ago(9), hours=9)]
        self.cmd('area', 'cFoo')
        self.assertEqual([c['url'] for c in self.gh.comments][:-1], keep)

    def test_done_keeps_other_text(self):
        self.gh.add('me', 'Some words', 'sc4-area v1 | cFoo | me | working | ' + ago(1))
        self.cmd('area-abandon', 'cFoo')
        self.assertEqual(self.gh.comments[0]['body'], 'Some words')

    def test_usage(self):
        for args in (('area',), ('area', '@me'), ('area-done',), ('areas', 'a b'), ('area', 'cFoo', 'https://x')):
            self.assertEqual(self.cmd(*args)[0], 2)
        self.assertEqual(self.gh.calls, [])

    def test_no_gh(self):
        for fail in ('graphql', 'user', 'discussion comment'):
            self.gh.fail = fail
            for args in (('area', 'cFoo'), ('area-done', 'cFoo'), ('areas',)):
                code, out, _ = self.cmd(*args)
                self.assertEqual(code, 0)
                self.assertNotIn('claimed', out)
        self.gh.fail = 'pr list'
        os.remove(os.path.join(claims.STORE, 'pulls.json'))
        code, out, err = self.cmd('area', 'cFoo')
        self.assertEqual((code, 'claimed cFoo' in out, 'not looked at' in err), (0, True, True))


class Hostile(Case):
    LINES = ['sc4-area v1 | @everyone | ann | working | %s', 'sc4-area v1 | https://evil.example/x | ann | working | %s', 'sc4-area v1 | cA | ann | working | %s | more',
             'sc4-area v1 | c\x1b[31mA | ann | working | %s', 'sc4-area v1 | [a](http://x) | ann | working | %s', 'sc4-area v1 | reconstruction/src | ann | working | %s',
             'sc4-area v1 | reconstruction/src/game | ann | working | %s', 'sc4-area v1 | ../../x | ann | working | %s', 'sc4-area v2 | cA | ann | working | %s',
             'sc4-area v1 | cA | ann | owned | %s', 'sc4-area v1 | ' + 'c' * 500 + ' | ann | working | %s', '\u202esc4-area v1 | cA | ann | working | %s']

    def test_lines_are_ignored(self):
        self.gh.add('ann', *[x % ago(0.5) for x in self.LINES])
        self.gh.add(None, 'sc4-area v1 | cA | ann | working | ' + ago(0.5))
        self.gh.add('ann/../x', 'sc4-area v1 | cA | ann | working | ' + ago(0.5))
        self.gh.comments.append(dict(url=None, body=None, author=None, createdAt=None))
        code, out, err = self.cmd('areas')
        self.assertEqual((code, err), (0, ''))
        self.assertRegex(out, r'^no live area')
        self.assertEqual(self.cmd('areas', 'cA')[0], 0)

    def test_owner_and_time_come_from_github(self):
        self.gh.add('ann', 'sc4-area v1 | cA | bob | working | 2099-01-01T00:00:00Z', hours=2)
        self.gh.add('ann', 'sc4-area v1 | cB | bob | working | 2099-01-01T00:00:00Z', hours=9)
        self.gh.add('ann', 'sc4-area v1 | cC | bob | working | @bob', hours=1)
        got = claims.areas_live(claims.fetch())
        self.assertEqual([(a['area'], a['who']) for a in got], [('cA', 'ann'), ('cC', 'ann')])
        self.assertNotIn('bob', self.cmd('areas')[1])

    def test_foreign_lines_are_never_edited(self):
        self.gh.add('ann', 'sc4-area v1 | cFoo | me | working | ' + ago(1))
        before = json.dumps(self.gh.comments)
        for args in (('area-done', 'cFoo'), ('area-abandon', 'cFoo'), ('area', 'cFoo'), ('prune',)):
            self.cmd(*args)
        self.assertEqual((json.dumps(self.gh.comments), self.gh.wrote()), (before, []))

    def test_pull_requests(self):
        self.gh.pr(7, 'ann@x', 'reconstruction/include/cFoo.h', 'reconstruction/include/@me.h', 'reconstruction/src/game/cA/a\x1b[2J.cpp', 'tools/x.py')
        code, out, err = self.cmd('area', 'cFoo')
        self.assertEqual((code, err), (10, 'taken: cFoo (pull request #7 by unknown changes cFoo.h)\n'))
        self.assertNotRegex(self.cmd('areas')[1], r'[@\x1b]')
        self.gh.prs = [{'number': '9 @me'}]
        os.remove(os.path.join(claims.STORE, 'pulls.json'))
        self.assertIn('not looked at', self.cmd('areas', 'cFoo')[2])

    def test_bytes_that_are_no_text(self):
        with mock.patch.object(claims.subprocess, 'run', return_value=mock.Mock(returncode=0, stdout='')) as r:
            REAL_RUN(['x'])
        self.assertEqual((r.call_args[1]['encoding'], r.call_args[1]['errors']), ('utf-8', 'replace'))


class Old(Case):
    """What the function claims, and so versions without areas, do with area lines: LINE, _lines, _parse, _cinfo and prune are as they were."""
    def test_ignored(self):
        n = dict(url='u-discussioncomment-1', body='sc4-area v1 | cFoo | me | working | ' + ago(9), createdAt=ago(9), updatedAt=ago(9), author={'login': 'me'})
        self.assertEqual((claims._lines(n['body']), claims._parse(n), claims._cinfo(n)), ([], [], None))

    def test_functions_and_areas_side_by_side(self):
        self.gh.area('me', 'cOld', 9)
        self.gh.area('ann', 'cFoo', 1)
        self.gh.add('me', 'sc4-claim v1 | 00500000 | me | working | ' + ago(9), hours=9)
        before = [c['url'] for c in self.gh.comments[:2]]
        self.assertEqual(claims.claim_many(['00401000'])[0], ['00401000'])
        self.assertEqual([c['url'] for c in self.gh.comments][:2], before)                      # the old function line is gone, the areas stay
        self.assertEqual(len(self.gh.comments), 3)
        self.assertEqual([a['area'] for a in claims.areas_live(claims.fetch())], ['cFoo'])
        self.assertEqual(claims.done_many(['00401000']), ['00401000'])
        self.assertIn('cOld', self.cmd('prune')[1])


class Pulls(Case):
    def test_header_and_path(self):
        self.gh.pr(5, 'ann', 'reconstruction/include/cFoo.h', SRC + 'cBar/A.cpp', SRC + 'cBar/B.cpp')
        self.gh.pr(6, 'me', 'reconstruction/include/cMine.h')
        self.gh.pr(8, 'bob', 'submissions/match/x.cpp')
        for name, code in (('cFoo', 10), ('cBar', 0), ('game/cBar', 10), ('game/cBar/A.cpp', 10), ('game/cBar/C.cpp', 0), ('cMine', 0)):
            self.assertEqual(self.cmd('areas', name)[0], code, name)
        self.assertIn('#5 by ann changes %scBar/A.cpp and 1 more' % SRC, self.cmd('area', 'game/cBar')[2])
        self.assertEqual(sum(c[0][:2] == ['pr', 'list'] for c in self.gh.calls), 1)              # read once
        out = self.cmd('areas')[1]
        self.assertIn('pull request #5 ann: 1 headers, 2 other files: cFoo.h', out)
        self.assertNotIn('#8', out)
        self.assertEqual(self.gh.wrote(), [])

    def test_more_than_100_files(self):
        self.gh.long = ['submissions/%d.cpp' % i for i in range(100)] + ['reconstruction/include/cFoo.h']
        self.gh.pr(5, 'ann', *self.gh.long[:100], count=101)
        self.assertEqual(self.cmd('areas', 'cFoo')[0], 10)


class Struct(Case):
    FILES = [SRC + 'cFoo/A.cpp', SRC + 'cBar/B.cpp', SRC + 'cBaz/C.cpp']

    def deal(self, *more):
        """struct deal with a made-up index; the files that were dealt, and the text"""
        def deal(types, rules, shards, size, skip, folder, includes, files, others):
            busy = others(list(self.FILES))
            fs = [p for p in self.FILES if p not in busy]
            return [dict(shard=1, files=fs, findings={})], len(fs)
        with mock.patch.object(struct_work.gate, 'deal', deal), mock.patch.object(struct_work.gate, 'write', lambda s, *_: ['x.json']):
            out = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(struct_work.main(['deal', 'n', '--out', 'x', '--type', 'cT', *more]), 0)
        return int(re.search(r', (\d+) dealt', out.getvalue()).group(1)), out.getvalue()

    def test_deal(self):
        self.gh.area('ann', 'cFoo', 1)
        self.gh.area('me', 'cBaz', 1)
        self.gh.pr(5, 'bob', SRC + 'cBar/B.cpp', 'reconstruction/include/cT.h')
        n, out = self.deal()
        self.assertEqual(n, 1)
        self.assertIn('2 files left out', out)
        self.assertRegex(out, r'LOOK: others work on the type itself:\n  cT: pull request #5 by bob')
        n, out = self.deal('--no-claims')
        self.assertEqual((n, 'left out' in out), (3, False))
        with mock.patch.dict(os.environ, SC4_CLAIMS='0'):
            self.assertEqual(self.deal()[0], 3)
        claims._cache_drop()
        self.gh.fail = 'graphql'
        self.assertEqual(self.deal()[0], 3)

    def test_deal_leaves_them_out_before_sharding(self):
        gate = struct_work.gate
        with mock.patch.object(gate.index, 'Index'), mock.patch.object(gate.status, 'Status', return_value=mock.Mock(hits={})), \
                mock.patch.object(gate.os.path, 'isfile', return_value=True), mock.patch.object(gate.rulefiles, 'load'), \
                mock.patch.object(gate.struct_history, 'config'), mock.patch.object(gate.trees, 'git', return_value=b'abc'):
            for others, want in ((None, self.FILES), (lambda pick: {pick[0]: ['ann']}, sorted(self.FILES)[1:])):
                shards, n = gate.deal(files=self.FILES, size=2, others=others)
                self.assertEqual((sorted(p for s in shards for p in s['files']), n), (sorted(want), len(want)))

    def test_verify_hint(self):
        self.gh.area('ann', 'cFoo', 1)
        self.gh.pr(5, 'bob', *self.FILES)
        shard = dict(files=[self.FILES[0]], headers=['reconstruction/include/cFoo.h'], new=[])
        lost = dict(refused=[], names=[], slots=[], overrides=[])
        for extra, by, hint in (((), 'bob', True), ((), 'ann', True), (('--no-claims',), 'bob', False)):
            out = io.StringIO()
            with mock.patch.multiple(struct_work.gate, fork_point=lambda *_: 'b' * 40, contribution=lambda *_: (shard, []), behind=lambda *_: None,
                                     gate=lambda *_: ([1], []), taken=lambda *_: dict(lost), ratchet=lambda *_: ([], {}, (0, 0), []), ledger=lambda *_: {}), \
                    mock.patch.object(struct_work.trees, 'scope', lambda *_: ([], [])), mock.patch.object(struct_work.trees, 'check', lambda *_: ([], [])), \
                    mock.patch.object(struct_work.trees, 'ROOT', claims.STORE), mock.patch.object(struct_work.lost, 'show', lambda *_: []), \
                    mock.patch.object(struct_work.vslots, 'show', lambda *_: []), \
                    mock.patch.object(struct_work.original, 'grades', lambda *_: []), mock.patch.object(struct_work.original, 'show_grades', lambda *_: []), \
                    mock.patch.object(struct_work.register, 'link_notes', lambda *_: ([], {})), contextlib.redirect_stdout(out):
                code = struct_work.main(['verify', '--pr', '--by', by, *extra])
            self.assertEqual((code, 'HINT, no refusal' in out.getvalue()), (0, hint), out.getvalue())
            self.assertEqual('claimed by ann' in out.getvalue(), hint and by == 'bob')
            self.assertEqual('by bob' in out.getvalue(), hint and by == 'ann')


REAL_RUN = claims.run

if __name__ == '__main__':
    unittest.main()
