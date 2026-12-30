"""Tests of tools/ifaceheaders.py. `python tests/test_ifaceheaders.py`"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import ifaceheaders as I  # noqa: E402
from structwork import vslots  # noqa: E402

GZCOM = '''#pragma once
typedef unsigned int uint32_t;
typedef int int32_t;
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};
'''
UNK = [('QueryInterface', 'unsigned int, void**', 'bool'), ('AddRef', '', 'uint32_t'), ('Release', '', 'uint32_t')]
# slots 3 to 9 of cIThing; slot 8 is not in the table
THING = UNK + [('Init', '', 'bool'), ('Set', 'const char*, unsigned int', 'void'), ('Set', 'const cIGZString&', 'void'), ('Get', ' ; const', 'int32_t'),
               ('Size', 'SC4Rect < int >& ; const', 'bool'), None, ('Move', 'float, float', 'void')]
HEAD = 'class cIThing : public cIGZUnknown\n{\npublic:\n'


def table(**faces):
    out = 'interface\tslot\tmethod\targs\tret\n'
    for name, rows in faces.items():
        out += ''.join('%s\t%d\t%s\t%s\t%s\n' % ((name, i) + r) for i, r in enumerate(rows) if r)
    return out


def tree(files, faces=None):
    """a repository with these sources (path under reconstruction/src -> text)"""
    root = tempfile.mkdtemp()
    files = dict({'../include/gzcom.h': GZCOM, '../../work/gx/classtables/interfaces.tsv': table(**(faces or {'cIThing': THING}))}, **files)
    for path, text in files.items():
        full = os.path.normpath(os.path.join(root, 'reconstruction', 'src', path))
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
    return root


def copy(body, head=HEAD, pre='#include "gzcom.h"\n'):
    return pre + head + body + '};\nint f() { return 1; }\n'


def one(body, **kw):
    """(findings as {kind: [slots]}, verdict) of a single private copy with this class body"""
    row = I.survey(root=tree({'game/a/a.cpp': copy(body, **kw)}))[0]
    c, res, v = row['copies'][0]
    out = {}
    for k, i, _ in res:
        out.setdefault(k, []).append(i)
    return out, v


FITS = ('\tvirtual bool Init();\n\tvirtual void Set(const cIGZString &s);\n\tvirtual void Set(const char *text, uint32_t n);\n'
        '\tvirtual int Get() const;\n\tvirtual bool Size(SC4Rect<int> &r) const;\n\tvirtual void vfn_0x20();\n\tvirtual void Move(float x, float y);\n')


class Text(unittest.TestCase):
    def test_tidy(self):
        self.assertEqual(I.tidy('SC4Rect < int >&'), 'SC4Rect<int> &')
        self.assertEqual(I.tidy('const char*'), 'const char *')
        self.assertEqual(I.tidy('cIGZPersistDBRecord**'), 'cIGZPersistDBRecord **')
        self.assertEqual(I.tidy('SC4List < std :: pair < int32_t , cRZAutoRefCount < cISC4Advice > > >&'), 'SC4List<std::pair<int32_t, cRZAutoRefCount<cISC4Advice>>> &')
        self.assertEqual(I.tidy('char const* (* ) ( lua_State* , void* , uint32_t* )'), 'char const *(*)(lua_State *, void *, uint32_t *)')
        self.assertEqual(I.tidy('unsigned  int'), 'unsigned int')

    def test_param(self):
        for arg, want in (('uint32_t flags', ('uint32_t', 'flags')), ('const char *text', ('const char *', 'text')), ('unsigned int', ('unsigned int', '')),
                          ('cIGZString &', ('cIGZString &', '')), ('const cRZRect', ('const cRZRect', '')), ('float v[3]', ('float[3]', 'v')),
                          ('bool on = true', ('bool', 'on')), ('void (*cb)(int)', ('void (*cb)(int)', '')), ('unsigned n', ('unsigned', 'n'))):
            self.assertEqual(I.param(arg), want, arg)

    def test_filler(self):
        for n in ('vfn_0x30', 'Slot12', 'Unused7', 'v12', 'S03', 'Rp4', 'vfn_0x1c_p4', 'Slot43Recursive', 'f1c', '_pad'):
            self.assertTrue(I.filler(n), n)
        for n in ('Init', 'GetFields12', 'Get3DPosition', 'QI', 'Is2D'):
            self.assertFalse(I.filler(n), n)


class Candidate(unittest.TestCase):
    def test_header(self):
        root = tree({'game/a/a.cpp': copy(FITS)})
        row = I.survey(root=root)[0]
        c = row['candidate']
        self.assertTrue(c.sound)
        body = c.text[c.text.index('class cIThing :'):]
        self.assertEqual(body, '''class cIThing : public cIGZUnknown
{
public:
	virtual bool Init();	// slot 3
	virtual void Set(const cIGZString &s);	// slot 5
	virtual void Set(const char *text, unsigned int n);	// slot 4
	virtual int32_t Get() const;	// slot 6
	virtual bool Size(SC4Rect<int> &r) const;	// slot 7
	virtual void vfn_0x20();	// slot 8; not in the table
	virtual void Move(float x, float y);	// slot 9
};
''')
        self.assertIn('#include "gzcom.h"\n\nclass cIGZString;\n\nclass cIThing', c.text)
        self.assertIn('// Types that have to come from elsewhere: SC4Rect\n', c.text)
        self.assertNotIn('= 0', c.text)
        self.assertEqual((row['slots'], row['missing'], row['needs'], row['n'], row['consistent'], row['ready']), (10, 1, 1, 1, 1, 1))
        self.assertEqual(c.pops[:10], [8, 0, 0, 0, 8, 4, 0, 4, 0, 8])

    def test_pure_destructor_and_no_base(self):
        faces = {'cIPlain': [('~', '', ''), ('Run', 'cRZAutoRefCount < cIPlain >, int', 'void'), ('operator==', 'const cIPlain& ; const', 'bool')]}
        row = I.survey(pure=True, root=tree({}, faces))[0]
        self.assertTrue(row['sound'])
        self.assertIn('class cIPlain\n{\npublic:\n\tvirtual ~cIPlain() = 0;\t// slot 0\n\tvirtual void Run(cRZAutoRefCount<cIPlain>, int) = 0;\t// slot 1\n'
                      '\tvirtual bool operator==(const cIPlain &) const = 0;\t// slot 2\n', row['candidate'].text)
        self.assertIn('elsewhere: cRZAutoRefCount (by value)', row['candidate'].text)
        self.assertEqual(I.taken(row, 0.8), 'no private copy to check it against')

    def test_needs(self):
        s = lambda a, r='void': I.Slot('F', tuple(I.tidy(x) for x in a), False, I.tidy(r), 'table')
        cls, tpl, other = I.needs('cIMe', [s(['cIGZString&', 'cIMe*', 'cRZAutoRefCount < cISC4City >*', 'SC4Percentage', 'cRZRect', 'cRZRect*', 'lua_State*'], 'cISC4SimGrid < uint8_t >*')])
        self.assertEqual(cls, ['cIGZString', 'cISC4City'])
        self.assertEqual(tpl, [('cISC4SimGrid', 1), ('cRZAutoRefCount', 1)])
        self.assertEqual(other, ['SC4Percentage (by value)', 'cRZRect (by value)', 'lua_State'])

    def test_slot_the_table_lacks(self):
        named = FITS.replace('virtual void vfn_0x20();', 'virtual bool Flush(int how);')
        row = I.survey(root=tree({'game/a/a.cpp': copy(named), 'game/a/b.cpp': copy(named), 'game/a/c.cpp': copy(FITS)}))[0]
        self.assertIn('\tvirtual bool Flush(int how);\t// slot 8; not in the table, as the private copies declare it\n', row['candidate'].text)
        self.assertTrue(row['sound'])
        other = FITS.replace('virtual void vfn_0x20();', 'virtual bool Drain();')
        row = I.survey(root=tree({'game/a/a.cpp': copy(named), 'game/a/b.cpp': copy(other)}))[0]          # they do not agree: a place holder
        self.assertIn('\tvirtual void vfn_0x20();\t// slot 8; not in the table\n', row['candidate'].text)
        self.assertEqual((row['consistent'], row['ready'], row['kinds']['unnamed']), (2, 2, 2))

    def test_base_seen_in_the_table(self):
        faces = {'cIThing': THING[:7], 'cIBigThing': THING[:7] + [('More', 'int', 'void')], 'cIOther': UNK + [('Init', 'int', 'bool')]}
        rows = {r['name']: r for r in I.survey(root=tree({}, faces))}
        self.assertIn('first slots are the table of cIThing', rows['cIBigThing']['candidate'].text)
        self.assertNotIn('first slots', rows['cIThing']['candidate'].text + rows['cIOther']['candidate'].text)
        self.assertTrue(all(r['sound'] for r in rows.values()))

    def test_unsound_is_never_written(self):
        """A name in two groups cannot be written as one class: cl would put the overloads together."""
        faces = {'cISplit': UNK + [('Set', 'int', 'void'), ('Get', '', 'int'), ('Set', 'float', 'void')]}
        root = tree({'game/a/a.cpp': copy('\tvirtual void vfn_0x0C();\n\tvirtual int Get();\n', head='class cISplit : public cIGZUnknown\n{\npublic:\n')}, faces)
        row = I.survey(root=root)[0]
        self.assertFalse(row['sound'])
        self.assertTrue(I.taken(row, 0.0).startswith('unsound'))
        out = os.path.join(root, 'out')
        self.assertEqual(I.write(out, [row], 0.0, root=root), [])


class Compare(unittest.TestCase):
    def test_fits(self):
        self.assertEqual(one(FITS), ({}, 'ready'))
        self.assertEqual(one('\tvirtual void vfn_0x0C();\n\tvirtual void Slot4();\n\tvirtual void Slot5();\n\tvirtual int Get() const;\n'), ({}, 'ready'))

    def test_own_base(self):
        """a copy that brings its own cIGZUnknown, or none"""
        own = 'struct cIGZUnknown_00401000 { virtual void QueryInterface(); virtual void AddRef(); virtual unsigned Release(); };\n'
        self.assertEqual(one('\tvirtual bool Init();\n', head='class cIThing_00401000 : public cIGZUnknown_00401000\n{\npublic:\n', pre=own)[1], 'ready')
        flat = '\tvirtual bool QueryInterface(unsigned id, void **out);\n\tvirtual unsigned AddRef();\n\tvirtual unsigned Release();\n\tvirtual bool Init();\n'
        self.assertEqual(one(flat, head='struct cIThing\n{\n', pre=''), ({}, 'ready'))

    def test_shift(self):
        f, v = one('\tvirtual void vfn_0x0C();\n\tvirtual bool Init();\n\tvirtual void vfn_0x14();\n\tvirtual void vfn_0x18();\n\tvirtual int Get() const;\n')
        self.assertEqual((f, v), ({'shift': [4, 7]}, 'conflict'))
        row = I.survey(root=tree({'game/a/a.cpp': copy('\tvirtual void vfn_0x0C();\n\tvirtual bool Init();\n')}))[0]
        self.assertEqual(dict(row['kinds']), {'shift-1': 1})
        self.assertIn('(-1)', row['copies'][0][1][0][2])

    def test_moved(self):
        f, v = one('\tvirtual int Get() const;\n\tvirtual void vfn_0x10();\n\tvirtual void vfn_0x14();\n\tvirtual bool Init();\n')
        self.assertEqual((f, v), ({'moved': [3, 6]}, 'conflict'))

    def test_overload_order(self):
        f, v = one('\tvirtual bool Init();\n\tvirtual void Set(const char *text, uint32_t n);\n\tvirtual void Set(const cIGZString &s);\n')
        self.assertEqual((f, v), ({'overload': [4, 5]}, 'conflict'))

    def test_bytes_and_types(self):
        f, v = one('\tvirtual bool Init();\n\tvirtual void vfn_0x10();\n\tvirtual void vfn_0x14();\n\tvirtual int Get() const;\n\tvirtual bool Size(void *r) const;\n'
                   '\tvirtual void vfn_0x20();\n\tvirtual void Move(float x);\n')
        self.assertEqual((f, v), ({'args': [7], 'bytes': [9]}, 'conflict'))
        f, v = one('\tvirtual void Init() = 0;\n\tvirtual void vfn_0x10();\n\tvirtual void vfn_0x14();\n\tvirtual unsigned Get();\n')
        self.assertEqual((f, v), ({'ret': [3, 6], 'pure': [3], 'const': [6]}, 'ready'))

    def test_a_name_that_only_holds_the_slot(self):
        f, v = one('\tvirtual bool Init();\n\tvirtual void vfn_0x10();\n\tvirtual void vfn_0x14();\n\tvirtual void Get();\n\tvirtual void Size();\n\tvirtual void vfn_0x20();\n\tvirtual void Move();\n')
        self.assertEqual((sorted(f), v), (['args', 'const', 'ret'], 'ready'))

    def test_invented_and_longer(self):
        f, v = one('\tvirtual bool Start();\n')
        self.assertEqual((f, v), ({'invented': [3]}, 'invented'))
        f, v = one(FITS + '\tvirtual void Extra();\n')
        self.assertEqual((f, v), ({'longer': [10]}, 'conflict'))
        f, v = one(FITS.replace('vfn_0x20', 'Flush'))
        self.assertEqual((f, v), ({}, 'ready'))                    # the only copy that names slot 8: the candidate takes its name

    def test_unread(self):
        row = I.survey(root=tree({'game/a/a.cpp': copy('\tvirtual bool Init();\n', head='class cIThing : public cNobodyKnows\n{\npublic:\n')}))[0]
        self.assertEqual((row['n'], row['readable'], row['copies'][0][2], dict(row['kinds'])), (1, 0, 'unread', {'unread': 1}))
        self.assertEqual(I.taken(row, 0.8), 'no private copy to check it against')

    def test_address_suffix_and_forward_declaration(self):
        src = '#include "gzcom.h"\nclass cIThing;\nstruct cIThing_00401000 : cIGZUnknown { virtual bool Init_00401000(); };\nstruct cOther { virtual void X(); };\n'
        row = I.survey(root=tree({'game/a/a.cpp': src}))[0]
        self.assertEqual((row['n'], row['ready'], row['copies'][0][0].cls), (1, 1, 'cIThing_00401000'))


class Returns(unittest.TestCase):
    """The return type of the table against what the private copies declare."""
    BOOL = FITS.replace('virtual int Get() const', 'virtual bool Get() const')

    def survey(self, *bodies):
        root = tree({'game/a/c%d.cpp' % i: copy(b) for i, b in enumerate(bodies)})
        return I.survey(root=root)[0], root

    def test_most_copies_against_the_table_is_a_finding(self):
        row, root = self.survey(self.BOOL, self.BOOL, self.BOOL, FITS)
        self.assertEqual(row['returns'], {6: I.Ret('bool', 3, 4, 'int32_t')})
        self.assertEqual((row['n'], row['consistent'], row['ready']), (4, 4, 4))               # counted as before, and reported
        self.assertEqual(I.findings(row), ['slot 6 Get: bool in 3 of 4 private copies, the table has int32_t'])
        self.assertIn('ret-table:1', I.line(row, 0.8))
        self.assertTrue(any(t.startswith('return types: 1 slot in 1 interface') for t in I.totals([row], 0.8)), list(I.totals([row], 0.8)))
        c = row['candidate']
        self.assertIn('\tvirtual bool Get() const;\t// slot 6; bool in 3 of 4 private copies, the table has int32_t\n', c.text)
        self.assertNotIn('int32_t Get', c.text)
        self.assertTrue(c.sound)
        self.assertEqual(c.slots[6].ret, 'int32_t')                                            # the table as it is; only the text follows the copies
        out = os.path.join(root, '.local', 'ifaces')
        self.assertEqual(I.write(out, [row], 0.8, root=root), ['cIThing'])
        with open(os.path.join(out, 'cIThing.h'), encoding='utf-8') as f:
            self.assertIn('virtual bool Get() const;\t// slot 6; bool in 3 of 4 private copies, the table has int32_t', f.read())

    def test_the_rule(self):
        self.assertEqual(self.survey(self.BOOL, self.BOOL)[0]['returns'], {})                  # fewer than 3 copies name the slot
        self.assertEqual(self.survey(self.BOOL, self.BOOL, FITS, FITS)[0]['returns'], {})      # 2 of 4: below two thirds
        self.assertEqual(self.survey(self.BOOL, self.BOOL, FITS)[0]['returns'], {6: I.Ret('bool', 2, 3, 'int32_t')})
        char = FITS.replace('virtual int Get() const', 'virtual char Get() const')
        self.assertEqual(self.survey(self.BOOL, self.BOOL, char, char, char, FITS)[0]['returns'], {})     # no one type has two thirds
        same = FITS.replace('virtual int Get() const', 'virtual int32_t Get() const')
        self.assertEqual(self.survey(same, FITS, same)[0]['returns'], {})                      # int and int32_t are one type
        other = FITS.replace('virtual int Get() const', 'virtual void vfn_0x18()')
        self.assertEqual(self.survey(self.BOOL, self.BOOL, other, other)[0]['returns'], {})    # a filler is no vote: 2 copies

    def test_a_declaration_that_only_holds_the_slot_is_no_vote(self):
        hold = FITS.replace('virtual bool Size(SC4Rect<int> &r) const', 'virtual void Size()')
        self.assertEqual(self.survey(hold, hold, hold, FITS)[0]['returns'], {})
        real = FITS.replace('virtual bool Size(SC4Rect<int> &r) const', 'virtual void Size(SC4Rect<int> &r) const')
        self.assertEqual(self.survey(real, real, real, hold)[0]['returns'], {7: I.Ret('void', 3, 3, 'bool')})

    def test_the_most_common_spelling_is_written(self):
        ptr = FITS.replace('virtual int Get() const', 'virtual cIGZString_00401000 *Get() const')
        row = self.survey(ptr, ptr, ptr.replace('cIGZString_00401000 *Get', 'cIGZString* Get'))[0]
        self.assertEqual(row['returns'], {6: I.Ret('cIGZString *', 3, 3, 'int32_t')})
        self.assertIn('\tvirtual cIGZString *Get() const;\t// slot 6; cIGZString * in 3 of 3 private copies, the table has int32_t\n', row['candidate'].text)
        self.assertIn('class cIGZString;', row['candidate'].text)


class Plan(unittest.TestCase):
    def sources(self, good, bad):
        files = {'game/a/g%d.cpp' % i: copy(FITS) for i in range(good)}
        files.update({'game/a/b%d.cpp' % i: copy('\tvirtual void vfn_0x0C();\n\tvirtual bool Init();\n') for i in range(bad)})
        return files

    def test_threshold_and_write(self):
        root = tree(self.sources(4, 1))
        rows = I.survey(root=root)
        self.assertEqual((rows[0]['n'], rows[0]['consistent'], rows[0]['share']), (5, 4, 0.8))
        self.assertEqual(I.taken(rows[0], 0.8), '')
        self.assertEqual(I.taken(rows[0], 0.9), '4 of 5 copies fit, below 90%')
        self.assertEqual(I.taken(rows[0], 0.8, least_copies=9), 'fewer than 9 copies')
        out = os.path.join(root, '.local', 'ifaces')
        self.assertEqual(I.write(out, rows, 0.9, root=root), [])
        self.assertEqual(I.write(out, rows, 0.8, root=root), ['cIThing'])
        with open(os.path.join(out, 'cIThing.h'), 'rb') as f:
            text = f.read().decode()
        self.assertIn('// 10 slots; 5 private copies when written. 4 of 5 readable copies are consistent with it, 4 also in every name.\n', text)
        self.assertNotIn('\r', text)
        view = vslots.View('reconstruction/include/cIThing.h', lambda p: text if p.endswith('cIThing.h') else I.read_file(p, root), {})
        back = view.layout(view.files[0], 'cIThing')[0]
        self.assertEqual([v.name for v in back], ['QueryInterface', 'AddRef', 'Release', 'Init', 'Set', 'Set', 'Get', 'Size', 'vfn_0x20', 'Move'])
        self.assertEqual([len(v.args) for v in back[4:6]], [2, 1])
        self.assertIn('4 consistent', I.line(rows[0], 0.8))
        self.assertTrue(any('1 would be written' in t for t in I.totals(rows, 0.8)))

    def test_never_into_reconstruction(self):
        root = tree(self.sources(1, 0))
        rows = I.survey(root=root)
        for folder in ('reconstruction/include', 'reconstruction/include/new', 'reconstruction'):
            with self.assertRaises(SystemExit):
                I.write(os.path.join(root, folder), rows, 0.0, root=root)
        self.assertFalse(os.path.exists(os.path.join(root, 'reconstruction', 'include', 'cIThing.h')))
        self.assertFalse(os.path.exists(os.path.join(root, 'reconstruction', 'include', 'new')))

    def test_shared_header(self):
        files = self.sources(2, 0)
        files['../include/cIThing.h'] = '#pragma once\n#include "gzcom.h"\n' + HEAD + FITS.replace('Init', 'Start') + '};\n'
        files['../include/models/cIThing.h'] = HEAD + '\tvirtual void Wrong();\n};\n'
        root = tree(files)
        row = I.survey(root=root)[0]
        self.assertEqual((row['n'], row['shared']), (2, 'cIThing.h invented'))                 # the header is no private copy
        self.assertEqual(I.taken(row, 0.8), 'has a shared header (cIThing.h invented)')
        self.assertEqual(I.write(os.path.join(root, 'out'), [row], 0.0, root=root), [])

    def test_names_asked_for(self):
        faces = {'cIThing': THING, 'cIOther': UNK + [('Run', '', 'void')], 'cRZConcrete': UNK}
        root = tree(self.sources(1, 0), faces)
        self.assertEqual([r['name'] for r in I.survey(root=root)], ['cIOther', 'cIThing'])           # only interfaces
        self.assertEqual([r['name'] for r in I.survey({'cIOther', 'cINone'}, root=root)], ['cIOther'])


class Program(unittest.TestCase):
    def test_bytes_the_program_pops(self):
        row = I.survey(root=tree({'game/a/a.cpp': copy(FITS)}))[0]

        class Fake:
            def of(self, name, text, count, notes, want):
                return [0xA00000] if name == 'cIThing' else []

            def at(self, table, slot):
                return vslots.PURE if slot == 3 else 0x400000 + slot

            def pops(self, va):
                return {0: 8, 4: 8, 5: 4, 6: 4, 7: None, 9: 12}.get(va - 0x400000, 0)
        self.assertEqual(I.program(row['candidate'], Fake()), (1, 7, [(6, 0, 4), (9, 8, 12)]))
        row['candidate'].name = 'cINobody'
        self.assertEqual(I.program(row['candidate'], Fake()), (0, 0, []))


class Repository(unittest.TestCase):
    def test_every_candidate_is_sound_and_the_reviewed_headers_fit(self):
        if not os.path.exists(os.path.join(I.ROOT, I.TABLE)):
            self.skipTest('no class tables')
        rows = I.survey()
        self.assertGreater(len(rows), 200)
        self.assertEqual([r['name'] for r in rows if not r['sound']], [])
        shared = [r for r in rows if r['shared']]
        self.assertGreater(len(shared), 10)
        self.assertGreater(sum(r['shared'].endswith(' fits') for r in shared), 0.8 * len(shared))
        self.assertGreater(sum(r['consistent'] for r in rows), 0.9 * sum(r['readable'] for r in rows))


if __name__ == '__main__':
    unittest.main()
