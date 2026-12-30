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


def face(name, body, pre='#include "gzcom.h"\n'):
    """a source with a private copy of an interface on cIGZUnknown"""
    return pre + 'class %s : public cIGZUnknown\n{\npublic:\n%s};\nint f() { return 1; }\n' % (name, body)


def solved(faces, files, **how):
    """({interface: row with 'out'}, root) of a small repository"""
    root = tree(files, faces)
    rows = I.survey(root=root)
    I.solve(rows, 0.8, root=root, **how)
    return {r['name']: r for r in rows}, root


def rule(row, name):
    return next((x.rule, x.kind, x.line) for x in row['out']['res'] if x.name == name)


class Uses(unittest.TestCase):
    def test_by_value_and_by_reference(self):
        u = lambda t: sorted(I.type_uses(I.tidy(t)))
        self.assertEqual(u('const cIGZString&'), [('cIGZString', False, 0)])
        self.assertEqual(u('SC4Percentage'), [('SC4Percentage', True, 0)])
        self.assertEqual(u('unsigned int'), [])
        self.assertEqual(u('cIGZFile::AccessMode'), [('cIGZFile::AccessMode', True, 0)])
        self.assertEqual(u('SC4Vector < cISC4Lot* >&'), [('SC4Vector', False, 1), ('cISC4Lot', False, 0)])
        self.assertEqual(u('cRZAutoRefCount < cISC4City >'), [('cISC4City', True, 0), ('cRZAutoRefCount', True, 1)])
        self.assertEqual(u('SC4Map < int32_t , cRZAutoRefCount < cISC4Advisor > >&'), [('SC4Map', False, 2), ('cISC4Advisor', False, 0), ('cRZAutoRefCount', False, 1)])
        self.assertEqual(u('std :: vector < Item >*'), [('Item', False, 0), ('std::vector', False, 1)])
        self.assertEqual(u('char const* (* ) ( lua_State* , Mode )'), [('Mode', False, 0), ('lua_State', False, 0)])          # all of a pointer to function may be incomplete

    def test_two_closing_brackets_are_written_apart(self):
        self.assertEqual(I.spaced('virtual SC4List<SC4Point<int>> &Get(A<B<C>>);'), 'virtual SC4List<SC4Point<int> > &Get(A<B<C> >);')
        self.assertEqual(I.spaced('virtual void operator>>(int);'), 'virtual void operator>>(int);')
        rows, _ = solved({'cIA': UNK + [('Get', 'SC4List < SC4Point < int > >&', 'void')]}, {'game/a/a.cpp': face('cIA', '\tvirtual void Get(void *l);\n')})
        self.assertIn('\tvirtual void Get(SC4List<SC4Point<int> > &);\t// slot 3\n', rows['cIA']['out']['text'])
        self.assertFalse(rows['cIA']['out']['fallback'])


class Rules(unittest.TestCase):
    """one test for each rule that settles an outside name, in the order of the module text"""

    def test_1_a_shared_header_defines_it(self):
        string = ('#pragma once\n#include "gzcom.h"\n#ifdef GZ_STRING_NOVTABLE\nclass __declspec(novtable) cIGZString\n#else\nclass cIGZString\n#endif\n'
                  ' : public cIGZUnknown\n{\npublic:\n\tvirtual int Length() = 0;\n};\n')
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void Name(cIGZString &s);\n\tvirtual void Key(cGZKey &k);\n\tvirtual void Hidden(cInner *p);\n'),
                 '../include/cIGZString.h': string, '../include/models/GZKey.h': 'struct cGZKey { int a; };\n',
                 '../include/Deep.h': 'namespace n\n{\nclass cInner { int a; };\n}\n'}
        faces = {'cIA': UNK + [('Name', 'cIGZString&', 'void'), ('Key', 'cGZKey&', 'void'), ('Hidden', 'cInner*', 'void')]}
        rows, root = solved(faces, files)
        self.assertEqual(rule(rows['cIA'], 'cIGZString'), ('1', 'include', '#include "cIGZString.h"'))            # the head is written twice under #ifdef
        self.assertEqual(rule(rows['cIA'], 'cGZKey'), ('1', 'forward', 'struct cGZKey;'))                          # models/: one lineage, declared only
        self.assertEqual(rule(rows['cIA'], 'cInner')[:2], ('3', 'forward'))                                        # in a namespace: the header does not bring the name
        text = rows['cIA']['out']['text']
        self.assertIn('#include "gzcom.h"\n#include "cIGZString.h"\t// cIGZString, rule 1: cIGZString.h defines it\n\n', text)
        self.assertTrue(rows['cIA']['out']['own'])
        rows, _ = solved(faces, files, forward_shared=True)
        self.assertEqual(rule(rows['cIA'], 'cIGZString'), ('1', 'forward', 'class cIGZString;'))

    def test_2_another_candidate_defines_it(self):
        faces = {'cIA': UNK + [('Other', '', 'cIB*'), ('Take', 'cIB', 'void'), ('Third', 'cIC&', 'void')],
                 'cIB': UNK + [('Back', 'cIA*', 'void'), ('Kind', 'Nowhere', 'void')], 'cIC': UNK + [('Self', 'cIC*', 'void')],
                 'cID': UNK + [('Third', 'cIC&', 'void'), ('First', 'cIA*', 'void')], 'cINone': UNK + [('Run', '', 'void')]}
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void *Other();\n'), 'game/a/b.cpp': face('cIB', '\tvirtual void Back(void *a);\n'),
                 'game/a/c.cpp': face('cIC', '\tvirtual void Self(void *a);\n'), 'game/a/d.cpp': face('cID', '\tvirtual void Third(void *a);\n')}
        rows, root = solved(faces, files)
        self.assertEqual(rule(rows['cIA'], 'cIB'), ('2', 'include', '#include "cIB.h"'))                           # by value somewhere: complete
        self.assertEqual(rule(rows['cIA'], 'cIC'), ('2', 'forward', 'class cIC;'))
        self.assertEqual(rule(rows['cIB'], 'cIA'), ('2', 'forward', 'class cIA;'))                                 # no cycle of includes
        self.assertEqual(rows['cIC']['out']['res'], [])                                                            # its own name is no outside name
        self.assertEqual((rows['cIB']['out']['unresolved'], rows['cIB']['out']['own']), (['Nowhere'], False))
        self.assertEqual((rows['cIA']['out']['unresolved'], rows['cIA']['out']['own']), ([], False))               # it includes one that is not self-contained
        self.assertTrue(rows['cID']['out']['own'])                                                                 # a declaration does not need the other header
        self.assertNotIn('out', rows['cINone'])                                                                    # no copy: not written, so no candidate to lean on
        out = os.path.join(root, 'out')
        self.assertEqual(I.write(out, list(rows.values()), 0.8, root=root, only_own=True), ['cIC', 'cID'])
        self.assertEqual(sorted(os.listdir(out)), ['cIC.h', 'cID.h'])
        self.assertEqual(I.check_written(['cIC', 'cID'], I.read_in(out), root), {'cIC': [], 'cID': []})

    def test_3_a_declaration_with_the_keyword_of_the_tree(self):
        faces = {'cIA': UNK + [('A', 'cRZThing*, cS3DOne&, tPlain*, cSC4Split*, cRZNew**', 'void'), ('B', 'tValue', 'tKnown')]}
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void A();\n', '#include "gzcom.h"\nstruct tKnown { int a; int b; };\n'),
                 'game/a/b.cpp': 'struct cRZThing;\nstruct cRZThing { int a; };\nclass cRZThing_00401000 { int b; };\nstruct cS3DOne;\nclass cSC4Split;\nstruct cSC4Split { int a; };\n'}
        rows, _ = solved(faces, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'cRZThing'), ('3', 'forward', 'struct cRZThing;'))
        self.assertIn('struct cRZThing;\t// rule 3: class 1, struct 2 over the sources and headers\n', r['out']['text'])     # not unanimous: the counts
        self.assertIn('struct cS3DOne;\t// rule 3: every declaration says struct (1)\n', r['out']['text'])
        self.assertIn('class cSC4Split;\t// rule 3, a guess: class 1, struct 1 over the sources and headers: a tie, class written\n', r['out']['text'])
        self.assertIn('class cRZNew;\t// rule 3g, a guess: nothing declares it; `class` is a guess from its prefix\n', r['out']['text'])
        self.assertIn('struct tPlain;\t// rule 3g, a guess: nothing declares it; `struct` is a guess\n', r['out']['text'])
        self.assertEqual(rule(r, 'tKnown'), ('3v', 'forward', 'struct tKnown;'))                 # by value, a struct where the interface is: declared only
        self.assertEqual(r['out']['unresolved'], ['tValue'])                                     # by value and unknown: never declared on a guess
        self.assertIn('// NOT SELF-CONTAINED: nothing in the repository settles tValue.\n', r['out']['text'])
        self.assertIn('// Guessed keywords (nothing declares the name, or the declarations are split): cRZNew, cSC4Split, tPlain.\n', r['out']['text'])
        rows, _ = solved(faces, files, strict=True)
        self.assertEqual(rows['cIA']['out']['unresolved'], ['tPlain', 'tValue'])                 # --strict: a guess only for the prefixes
        self.assertEqual(rule(rows['cIA'], 'cRZNew')[0], '3g')

    def test_3_templates(self):
        faces = {'cIA': UNK + [('A', 'SC4Vector < int >&, SC4Map < int , cIA* >*, SC4Rect < int >&', 'cIGrid < char >*')], 'cIGrid': UNK + [('Get', 'T', 'void')]}
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void A();\n', '#include "gzcom.h"\nstruct SC4Rect { int a; };\n'), 'game/a/g.cpp': face('cIGrid', '\tvirtual void Get(int v);\n')}
        rows, _ = solved(faces, files)
        text = rows['cIA']['out']['text']
        self.assertIn('template <class T1, class T2> class SC4Map;\t// rule 3g, a guess: nothing declares it; `class` is a guess\n', text)
        self.assertIn('template <class T1> struct SC4Rect;\t// rule 3: every declaration says struct (1); never as a template there, the table uses it as one\n', text)
        self.assertIn('template <class T1> class cIGrid;\t// rule 3g, a guess: the table uses it as a template, but cIGrid.h of this set writes a class that is none', text)
        self.assertEqual(rows['cIGrid']['out']['unresolved'], ['T'])

    def test_4_the_definition_most_sources_agree_on(self):
        enum = 'enum eMode_00401000 { kOff, kOn };   // a comment\n'
        body = '\tvirtual void Set(eMode m);\n\tvirtual void Size(tSize n);\n\tvirtual void Odd(eOdd o);\n'
        pre = '#include "gzcom.h"\n%stypedef unsigned int tSize;\nenum eOdd { k%d };\n'
        files = {'game/a/a.cpp': face('cIA', body.replace('eMode', 'eMode_00401000'), pre % (enum, 1)), 'game/a/b.cpp': face('cIA', body, pre % ('enum eMode\n{\n\tkOff,\n\tkOn\n};\n', 2)),
                 'game/a/c.cpp': face('cIA', body, pre % ('enum eMode { kOff, kOn, kMore };\n', 3)),
                 'game/z/z.cpp': 'enum eMode { kElsewhere };\nenum eMode { kElsewhere };\nenum eMode { kElsewhere };\n'}             # no copy of the interface: not counted
        faces = {'cIA': UNK + [('Set', 'eMode', 'void'), ('Size', 'tSize', 'void'), ('Odd', 'eOdd', 'void')]}
        rows, root = solved(faces, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'eMode'), ('4', 'include', '#include "types/eMode.h"'))
        self.assertEqual(rule(r, 'tSize'), ('4', 'include', '#include "types/tSize.h"'))
        self.assertEqual(r['out']['unresolved'], ['eOdd'])                                       # three different bodies: no majority
        self.assertIn('the most common of 3 different definitions has 1 of 3', r['out']['text'])
        mode = r['out']['types']['eMode']
        self.assertIn('// 2 of its 3 definitions in the sources with a copy of the interface agree (2 different texts; address suffixes, comments and whitespace aside).\n', mode)
        self.assertIn('// Taken from reconstruction/src/game/a/a.cpp.', mode)
        self.assertIn('// Never compiled, not reviewed.', mode)
        self.assertTrue(mode.endswith('\n\nenum eMode { kOff, kOn };\n'))                        # the suffix of the name is gone
        self.assertTrue(r['out']['types']['tSize'].endswith('\n\ntypedef unsigned int tSize;\n'))
        out = os.path.join(root, 'out')
        I.write(out, list(rows.values()), 0.8, root=root)
        self.assertEqual(sorted(os.listdir(os.path.join(out, 'types'))), ['eMode.h', 'tSize.h'])
        self.assertEqual([w for _, _, w in I.check_written(['cIA'], I.read_in(out), root)['cIA']], ['eOdd is not declared before it is used'])

    def test_4_a_type_header_that_needs_another(self):
        pre = '#include "gzcom.h"\nenum eUnit { kA, kB };\nstruct tPair\n{\n\teUnit unit;\n\tuint32_t n;\n\tcIGZString *name;\n\ttLost lost;\n};\nstruct tGood { eUnit unit; uint32_t n; cIGZString *name; };\n'
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void Set(tPair p);\n', pre), 'game/a/b.cpp': face('cIA', '\tvirtual void Set(tPair p);\n', pre),
                 '../include/cIGZString.h': 'class cIGZString { };\n'}
        rows, root = solved({'cIA': UNK + [('Set', 'tPair', 'void'), ('Good', 'tGood', 'void')]}, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'tPair')[:2], ('3v', 'forward'))                                # its body uses a name nothing settles: declared only
        self.assertIn('uses tLost, which nothing here settles', r['out']['text'])
        self.assertEqual(rule(r, 'tGood'), ('4', 'include', '#include "types/tGood.h"'))
        self.assertEqual(sorted(r['out']['types']), ['eUnit', 'tGood'])
        self.assertIn('#include "gzcom.h"\n#include "cIGZString.h"\n#include "eUnit.h"\n\nstruct tGood', r['out']['types']['tGood'])
        out = os.path.join(root, 'out')
        I.write(out, list(rows.values()), 0.8, root=root)
        self.assertEqual(I.check_written(['cIA'], I.read_in(out), root), {'cIA': []})

    def test_4b_the_type_the_copies_use(self):
        body = '\tvirtual bool Open(uint32_t mode, int how);\n\tvirtual void Modes(uint32_t &mode);\n\tvirtual void Few(int kind);\n\tvirtual void Real(float f);\n'
        files = {'game/a/%d.cpp' % i: face('cIA', body) for i in range(3)}
        files['game/a/3.cpp'] = face('cIA', '\tvirtual bool Open(long mode, int how);\n\tvirtual void Modes(uint32_t &mode);\n\tvirtual void Few();\n')
        faces = {'cIA': UNK + [('Open', 'AccessMode, int', 'bool'), ('Modes', 'AccessMode&', 'void'), ('Few', 'cIFile::Kind', 'void'), ('Real', 'Ratio', 'void')],
                 'cIB': UNK + [('Open', 'Mode', 'void'), ('Open', 'Flag', 'void')], 'cIC': UNK + [('Two', 'Mode', 'void'), ('Two', 'tKnown*', 'void')]}
        files.update({'game/b/%d.cpp' % i: face('cIB', '\tvirtual void Open(uint32_t f);\n\tvirtual void Open(uint32_t m);\n') for i in range(3)})
        files.update({'game/c/%d.cpp' % i: face('cIC', '\tvirtual void Two(uint32_t m);\n') for i in range(2)})
        rows, _ = solved(faces, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'AccessMode')[:2], ('4b', 'replace'))
        self.assertIn('\tvirtual bool Open(uint32_t mode, int how);\t// slot 3; argument 1 uint32_t in 3 of 4 private copies, the table has AccessMode\n', r['out']['text'])
        self.assertIn('\tvirtual void Modes(uint32_t &mode);\t// slot 4; argument 1 uint32_t & in 4 of 4 private copies, the table has AccessMode &\n', r['out']['text'])
        self.assertEqual(rule(r, 'cIFile::Kind')[:2], ('4b', 'replace'))                         # a nested name without its outer type: the same rule
        self.assertEqual(r['out']['unresolved'], ['Ratio'])                                      # float for a type by value is no enum
        self.assertFalse(r['out']['fallback'])
        self.assertEqual(rows['cIB']['out']['unresolved'], ['Flag', 'Mode'])                     # both as uint32_t would make the two overloads one
        self.assertIn('\tvirtual void Open(Flag);\t// slot 4\n\tvirtual void Open(Mode);\t// slot 3\n', rows['cIB']['out']['text'])
        self.assertEqual(rows['cIC']['out']['unresolved'], ['Mode'])                             # two copies are not enough (the rule of the return types)

    def test_5_a_nested_name(self):
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void Set(int a);\n'),
                 '../include/cGZColor.h': 'struct cGZColor\n{\n\tenum eType { kA, kB };\n\ttypedef int tIndex;\n\tint v;\n};\n'}
        faces = {'cIA': UNK + [('Set', 'cGZColor::eType, cGZColor::tIndex', 'void'), ('Lost', 'cGZColor::eNone', 'void'), ('Other', 'cIB::Kind', 'void')],
                 'cIB': UNK + [('Run', '', 'void')]}
        files['game/b/b.cpp'] = face('cIB', '\tvirtual void Run();\n')
        rows, _ = solved(faces, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'cGZColor::eType'), ('5', 'include', '#include "cGZColor.h"'))
        self.assertEqual(rule(r, 'cGZColor::tIndex'), ('5', 'include', '#include "cGZColor.h"'))
        self.assertEqual(r['out']['unresolved'], ['cGZColor::eNone', 'cIB::Kind'])
        self.assertIn('//   cGZColor::eNone: cGZColor.h defines cGZColor without it', r['out']['text'])
        self.assertIn('//   cIB::Kind: the candidate cIB.h declares no nested type', r['out']['text'])

    def test_6_names_of_the_library(self):
        files = {'game/a/a.cpp': face('cIA', '\tvirtual void Set(void *a);\n')}
        faces = {'cIA': UNK + [('Set', 'std :: vector < int >&, size_t, const std :: pair < int , cIA* >&', 'intptr_t'), ('Win', 'HWND', 'std::wstring')]}
        rows, root = solved(faces, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'std::vector'), ('6', 'include', '#include <vector>'))
        self.assertEqual(rule(r, 'std::pair'), ('6', 'include', '#include <utility>'))
        self.assertEqual(rule(r, 'intptr_t'), ('6', 'include', '#include <stddef.h>'))
        self.assertEqual(rule(r, 'HWND'), ('6', 'include', '#include <windows.h>'))
        self.assertEqual(r['out']['unresolved'], ['std::wstring'])
        text = r['out']['text']
        self.assertLess(text.index('#include "gzcom.h"'), text.index('#include <stddef.h>\t// intptr_t, size_t, rule 6: '))
        self.assertLess(text.index('#include <vector>'), text.index('#include <windows.h>'))


class Callback(unittest.TestCase):
    def test_no_class_is_guessed_where_the_copies_have_a_pointer_to_function(self):
        body = '\tvirtual void Each(bool (__cdecl *callback)(cIA *, void *), void *context);\n'
        files = {'game/a/%s.cpp' % n: face('cIA', body) for n in 'abc'}
        rows, root = solved({'cIA': UNK + [('Each', 'EachCallback*, void*', 'void')]}, files)
        r = rows['cIA']
        self.assertEqual(rule(r, 'EachCallback')[:2], ('7', 'none'))
        self.assertEqual(r['out']['unresolved'], ['EachCallback'])
        self.assertFalse(r['out']['own'])
        self.assertNotIn('struct EachCallback;', r['out']['text'])
        self.assertIn('which a guessed declaration would not fit (slot 3 argument 1: 3 of 3)', r['out']['text'])


class ConstPointer(unittest.TestCase):
    def test_a_const_pointer_is_another_return_type(self):
        body = '\tvirtual const char *Path() const;\n'
        files = {'game/a/%s.cpp' % n: face('cIA', body) for n in 'abc'}
        rows, root = solved({'cIA': UNK + [('Path', ' ; const', 'const char* const')]}, files)
        r = rows['cIA']
        self.assertEqual(r['returns'], {3: I.Ret('const char *', 3, 3, 'const char *const')})
        self.assertIn('\tvirtual const char *Path() const;\t// slot 3; const char * in 3 of 3 private copies', r['out']['text'])
        same = {'game/a/%s.cpp' % n: face('cIA', '\tvirtual const char *const Path() const;\n') for n in 'abc'}
        self.assertEqual(solved({'cIA': UNK + [('Path', ' ; const', 'const char* const')]}, same)[0]['cIA']['returns'], {})


class InOrder(unittest.TestCase):
    def test_wchar_t_in_a_shared_header(self):
        files = {'cIA.h': self.HEAD % ('#include "cIGZVariant.h"\n', '\tvirtual void Set(cIGZVariant *v);\n')}
        shared = {'cIGZVariant.h': '#pragma once\n#include "gzcom.h"\nclass cIGZVariant\n{\npublic:\n\tvirtual void Set(const wchar_t *s);\n};\n'}
        self.assertEqual(self.check(files, shared), [('cIGZVariant.h', 6, 'the shared header uses wchar_t, and nothing read before it declares it (<stddef.h> does)')])
        first = {'cIA.h': files['cIA.h'].replace('#include "cIGZVariant.h"', '#include <stddef.h>\n#include "cIGZVariant.h"')}
        self.assertEqual(self.check(first, shared), [])                                       # as the compiler reads it: declared by then
        shared['cIGZVariant.h'] = shared['cIGZVariant.h'].replace('#include "gzcom.h"', '#include "gzcom.h"\n#include <stddef.h>')
        self.assertEqual(self.check(files, shared), [])

    def check(self, files, shared=None):
        shared = dict({'gzcom.h': GZCOM}, **(shared or {}))
        return [(f, l, w) for f, l, w in I.in_order('cIA.h', files.get, shared.get)]

    HEAD = '#pragma once\n#include "gzcom.h"\n%s\nclass cIA : public cIGZUnknown\n{\npublic:\n%s};\n'

    def test_declared_before_use(self):
        ok = self.HEAD % ('#include <stddef.h>\n#include "cIB.h"\n#include "types/eMode.h"\nclass cIC;\ntemplate <class T1> class SC4Vector;\nstruct tVal;\n',
                          '\tvirtual cIC *Get(eMode m, cIB b, size_t n, SC4Vector<cIC *> &v, tVal byValue, cIA *me, uint32_t u);\n')
        files = {'cIA.h': ok, 'cIB.h': '#pragma once\n#include "gzcom.h"\nclass cIA;\nclass cIB : public cIGZUnknown\n{\npublic:\n\tvirtual cIA *Back();\n};\n',
                 'types/eMode.h': '#pragma once\nenum eMode { kA };\n'}
        self.assertEqual(self.check(files), [])
        files['cIA.h'] = ok.replace('class cIC;\n', '').replace('#include <stddef.h>\n', '')
        self.assertEqual(self.check(files), [('cIA.h', 11, 'cIC is not declared before it is used'), ('cIA.h', 11, 'size_t is not declared before it is used'),
                                             ('cIA.h', 11, 'cIC is not declared before it is used')])
        files['cIA.h'] = ok.replace('#include "cIB.h"\n', '#include "cINone.h"\n')
        self.assertEqual([w for _, _, w in self.check(files)], ['"cINone.h" is neither in the written set nor in reconstruction/include', 'cIB is not declared before it is used'])
        files['cIA.h'] = ok
        files['cIB.h'] = files['cIB.h'].replace('class cIA;\n', '')                             # what an included header lacks is found too
        self.assertEqual(self.check(files), [('cIB.h', 6, 'cIA is not declared before it is used')])

    def test_the_order_counts(self):
        late = self.HEAD % ('', '\tvirtual void Set(cIC *c);\n') + 'class cIC;\n'
        self.assertEqual(self.check({'cIA.h': late}), [('cIA.h', 7, 'cIC is not declared before it is used')])

    def test_kinds_that_do_not_go_together(self):
        files = {'cIA.h': self.HEAD % ('#include "cRZBox.h"\ntemplate <class T1> struct cRZBox;\nclass tIndex;\nclass cIC;\n', '\tvirtual void Set(cRZBox<int> &b, cIC<int> *c);\n')}
        shared = {'cRZBox.h': 'struct cRZBox { int a; };\ntypedef int tIndex;\nnamespace n { class cHidden { }; }\n'}
        self.assertEqual([w for _, _, w in self.check(files, shared)], [
            'cRZBox is a template struct here and a struct in cRZBox.h', 'tIndex is a class here and a typedef in cRZBox.h', 'cRZBox is a struct and is used as a template',
            'cIC is a class and is used as a template'])
        files = {'cIA.h': self.HEAD % ('#include "cRZBox.h"\n', '\tvirtual void Set(cHidden *h, cRZBox b, tIndex i);\n')}
        self.assertEqual([w for _, _, w in self.check(files, shared)], ['cHidden is not declared before it is used'])

    def test_a_type_header_is_read_too(self):
        files = {'cIA.h': self.HEAD % ('#include "types/tPair.h"\n', '\tvirtual void Set(tPair p);\n'), 'types/tPair.h': '#pragma once\nstruct tPair\n{\n\teUnit unit;\n\tint n;\n};\n'}
        self.assertEqual(self.check(files), [('types/tPair.h', 2, 'eUnit is not declared before it is used')])
        files['types/tPair.h'] = '#pragma once\n#include "eUnit.h"\nstruct tPair\n{\n\teUnit unit;\n\tint n;\n};\n'
        files['types/eUnit.h'] = 'enum eUnit { kA };\n'
        self.assertEqual(self.check(files), [])


class Written(unittest.TestCase):
    def test_the_layout_holds_and_two_runs_agree(self):
        body = '\tvirtual bool Init();\n\tvirtual void Set(const cIGZString &s);\n\tvirtual void Set(uint32_t mode, uint32_t n);\n\tvirtual bool Get() const;\n'
        files = {'game/a/%d.cpp' % i: face('cIThing', body + '\tvirtual bool Size(SC4Rect<int> &r) const;\n\tvirtual void vfn_0x20();\n\tvirtual void Move(float x, float y);\n') for i in range(3)}
        faces = {'cIThing': UNK + [('Init', '', 'bool'), ('Set', 'eMode, unsigned int', 'void'), ('Set', 'const cIGZString&', 'void'), ('Get', ' ; const', 'int32_t'),
                                   ('Size', 'SC4Rect < int >& ; const', 'bool'), None, ('Move', 'float, float', 'void')]}
        root = tree(files, faces)
        texts = []
        for folder in ('one', 'two'):
            rows = I.survey(root=root)
            out = os.path.join(root, folder)
            self.assertEqual(I.write(out, rows, 0.8, root=root), ['cIThing'])
            with open(os.path.join(out, 'cIThing.h'), 'rb') as f:
                texts.append(f.read().decode())
        self.assertEqual(texts[0], texts[1])
        text = texts[0]
        self.assertIn('\tvirtual void Set(uint32_t mode, unsigned int n);\t// slot 4; argument 1 uint32_t in 3 of 3 private copies, the table has eMode\n', text)
        self.assertIn('\tvirtual bool Get() const;\t// slot 6; bool in 3 of 3 private copies, the table has int32_t\n', text)           # the return type findings stay
        self.assertIn('// 10 slots; 3 private copies when written. 3 of 3 readable copies are consistent with it, 3 also in every name.\n', text)
        self.assertIn('// Outside types: 3, each declared or included below (rule 3g: 2, rule 4b: 1). The names resolve in order by the tool\'s own reading; that is no compile.\n', text)
        view = vslots.View('reconstruction/include/cIThing.h', lambda p: text if p.endswith('cIThing.h') else I.read_file(p, root), {})
        back = view.layout(view.files[0], 'cIThing')[0]
        self.assertEqual([v.name for v in back], ['QueryInterface', 'AddRef', 'Release', 'Init', 'Set', 'Set', 'Get', 'Size', 'vfn_0x20', 'Move'])
        self.assertEqual([len(v.args) for v in back[4:6]], [2, 1])
        self.assertEqual(I.check_written(['cIThing'], I.read_in(os.path.join(root, 'one')), root), {'cIThing': []})
        lines = list(I.outside_totals(rows, {'cIThing': []}))
        self.assertIn('outside types: 1 of 1 candidates are self-contained by the tool\'s reckoning', lines[0])
        self.assertIn('names resolve in order', lines[1])
        self.assertIn('1 of 1', lines[1])
        self.assertEqual(lines[2], 'names settled, by rule: 3g: 2, 4b: 1')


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
        I.solve(rows, 0.8)
        go = [r for r in rows if 'out' in r]
        self.assertGreater(len(go), 150)
        self.assertEqual([r['name'] for r in go if r['out']['fallback']], [])                    # every settled header still lays out as the table says
        own = sorted(r['name'] for r in go if r['out']['own'])
        self.assertGreater(len(own), 100)                                                       # 57 compiled alone before the outside types were settled
        checked = I.check_written([r['name'] for r in go], I.files(go).get)
        self.assertEqual(sorted(n for n in checked if not checked[n]), own)                      # the reckoning and the reading in order agree


if __name__ == '__main__':
    unittest.main()
