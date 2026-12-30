"""Tests of tools/origfiles.py. `python tests/test_origfiles.py`"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'tools'))
import origfiles as O  # noqa: E402

D = '/AspyrBuild/depot/SC4RH/'


def row(t, addr='00000000', name='', dem=None):
    return ['0', t, '1', '0', addr, name, name if dem is None else dem, '']


class Map(unittest.TestCase):
    def test_units_headers_and_names(self):
        rows = [row('64', name=D), row('64', name=D + 'Libraries/../RH_Merge/A/source/A.cpp'), row('66', name='A.o'),
                row('2e', '00001000'), row('24', '00001000', '__ZN1A3GetEv', 'A::Get()'), row('84', name=D + 'RH_Merge/A/source/A.cpp'),
                row('24', '00000010'), row('4e', '00001000'),
                row('2e', '00001010'), row('24', '00001010', '__ZNK1B3LenEm', 'B::Len(unsigned long) const'),
                row('84', name='RH_Merge/B/h/B.h'), row('84', name=D + 'RH_Merge/A/source/A.cpp'), row('24', '00000004'), row('4e', '00001010'),
                row('84', name='stray.h'),
                row('64', name=''), row('64', name=D + 'Mac/Main/M.cp'), row('24', '00002000', '_main'), row('4e', '00002000')]
        m = O.debug_map(rows)
        self.assertEqual(m['00001000'], ('__ZN1A3GetEv', 'A::Get()', 'RH_Merge/A/source/A.cpp', ''))
        self.assertEqual(m['00001010'][2:], ('RH_Merge/A/source/A.cpp', 'RH_Merge/B/h/B.h'))
        self.assertEqual(m['00002000'], ('_main', '_main', 'Mac/Main/M.cp', ''))
        self.assertEqual(len(m), 3)

    def test_tidy(self):
        self.assertEqual(O.tidy('/Developer/SDKs/x/stl_vector.h'), '/Developer/SDKs/x/stl_vector.h')
        self.assertEqual(O.tidy(D + 'Libraries/../RH_Merge/x.c'), 'RH_Merge/x.c')


class Params(unittest.TestCase):
    def test_split(self):
        self.assertEqual(O.split_params('A::F(std::map<int, long> const&, float) const'), ['std::map<int, long> const&', 'float'])
        self.assertEqual(O.split_params('A::F()'), [])
        self.assertEqual(O.split_params('void A::F(void)'), [])
        self.assertEqual(O.split_params('A::operator()(int)'), ['int'])
        self.assertEqual(O.split_params('bool (*cb)(int, int), void *ctx)'.join(['void F(', ''])), ['bool (*cb)(int, int)', 'void *ctx'])
        self.assertIsNone(O.split_params('_main'))

    def verdict(self, orig, ours):
        return O.compare_params(orig, ours)[0]

    def test_same(self):
        for orig, ours in (('A::Set(unsigned long, float)', 'void A::Set(uint32_t id, float value)'),
                           ('A::Read(cIGZIStream&)', 'bool A_00401000::Read(cIGZIStream &stream)'),
                           ('A::Put(cRZRect const&, char const*)', 'void A::Put(const cRZRect &area, const char *text)'),
                           ('A::Go(long, bool)', 'int A::Go(int32_t, bool)'),
                           ('A::Name(cRZString_0040AAAA*)', 'void A::Name(cRZString *s)'),
                           ('A::Get() const', 'int A::Get() const')):
            self.assertEqual(self.verdict(orig, ours), 'same', (orig, ours))

    def test_differences(self):
        self.assertEqual(self.verdict('A::Set(unsigned long, float)', 'void A::Set(uint32_t id)'), 'count')
        self.assertEqual(self.verdict('A::Set(float)', 'void A::Set(int b)'), 'kind')
        self.assertEqual(self.verdict('A::Set(cIGZBuffer*)', 'void A::Set(int x)'), 'kind')
        self.assertEqual(self.verdict('A::Set(cISC4Occupant*)', 'void A::Set(G67O_004965B0 *o)'), 'type')
        self.assertEqual(self.verdict('A::Set(bool)', 'void A::Set(uint32_t b)'), 'type')
        self.assertEqual(self.verdict('A::Get(float&) const', 'void A::Get(float *out) const'), 'type')

    def test_not_judged(self):
        self.assertEqual(self.verdict('std::vector<int, std::allocator<int> >::resize(unsigned long, int)', 'void f(int n)'), 'unknown')
        self.assertEqual(self.verdict('A::~A()', 'void *A::Delete(uint32_t flags)'), 'unknown')
        self.assertEqual(self.verdict('A::Sprintf(char const*, ...)', 'void A::Sprintf(const char *f, ...)'), 'unknown')


    def test_plain_unsigned_is_an_integer(self):
        self.assertEqual(self.verdict('A::Set(unsigned long)', 'void A::Set(unsigned v)'), 'same')
        self.assertEqual(self.verdict('A::Set(unsigned long, bool)', 'void A::Set(unsigned, bool on)'), 'same')
        self.assertEqual(self.verdict('A::Set(unsigned char)', 'void A::Set(unsigned char v)'), 'same')

    def test_a_fastcall_stand_in_is_never_called_the_same(self):
        self.assertEqual(self.verdict('A::Get() const', 'uint32_t __fastcall F_00441080(char *p)'), 'stand-in')
        self.assertEqual(self.verdict('A::Set(bool)', 'char __fastcall F(int self, int _edx, bool on)'), 'stand-in')
        self.assertEqual(self.verdict('A::Set(bool)', 'char __fastcall F(int self, int a, int b, int c)'), 'count')
        self.assertEqual(self.verdict('A::Set(long)', 'void __fastcall F(A *self, float *a, int b)'), 'count')    # a real second one
        self.assertEqual(self.verdict('A::Set(long)', 'void __fastcall F(int x)'), 'count')                      # ours has `this` only
        self.assertEqual(self.verdict('nsUtil::Reset()', 'void __fastcall Reset(int count, float *table)'), 'count')
        self.assertEqual(self.verdict('NS::Clamp(float)', 'float __fastcall Clamp(cX *p, float v)'), 'stand-in')
        self.assertEqual(self.verdict('Free(bool)', 'char __fastcall F(int a, int b)'), 'count')       # not a member: nothing hidden
        self.assertEqual(self.verdict('A::Set(bool, long)', 'void __fastcall A::Set(bool on, long n)'), 'same')
        self.assertEqual(self.verdict('A::Set(bool)', 'void __fastcall A::Set(int x, bool on)'), 'count')

    def test_no_false_same(self):
        self.assertEqual(self.verdict('A::Set(char const*)', 'void A::Set(char *const p)'), 'type')
        self.assertEqual(self.verdict('A::Set(char const**)', 'void A::Set(char *const *p)'), 'type')
        self.assertEqual(self.verdict('A::Set(char const*)', 'void A::Set(const char *p)'), 'same')
        self.assertEqual(self.verdict('A::Set(cFoo const&)', 'void A::Set(const cFoo &f)'), 'same')
        self.assertEqual(self.verdict('A::Set(long)', 'void A::Set(const long n)'), 'same')
        self.assertEqual(self.verdict('A::Set(std::vector<cFoo const*>&)', 'void A::Set(const std::vector<cFoo*> &v)'), 'type')
        self.assertEqual(self.verdict('A::Set(long)', 'void A::Set(undefined4 x)'), 'unknown')
        self.assertEqual(self.verdict('A::Set(unsigned long)', 'void A::Set(unsigned __int64)'), 'type')
        self.assertEqual(self.verdict('A::Set(int)', 'SC4_X(int) void A::Set(float a)'), 'kind')
        self.assertEqual(self.verdict('A::operator()(int)', 'int A::operator()(int a)'), 'same')

    def test_the_list_follows_the_function_name(self):
        self.assertEqual(O.split_params('(anonymous namespace)::cX::Parse(char const*, long)'), ['char const*', 'long'])
        self.assertEqual(O.split_params('(anonymous namespace)::cS<char, 1024u>::append(char const&)'), ['char const&'])
        self.assertEqual(O.split_params('(anonymous namespace)::Reset()'), [])
        self.assertEqual(O.split_params('A::F((anonymous namespace)::cT*, int)'), ['(anonymous namespace)::cT*', 'int'])
        self.assertEqual(O.split_params('cA<void (*)(int, int)>::Call(long)'), ['long'])
        self.assertEqual(O.split_params('cA<(anonymous namespace)::cT>::Get() const'), [])
        self.assertEqual(O.split_params('(anonymous namespace)::cF::operator()(int, float) const'), ['int', 'float'])
        self.assertEqual(O.split_params('cA<void (*)(int)>::operator()(long)'), ['long'])
        self.assertEqual(O.split_params('A::operator<(A const&) const'), ['A const&'])
        self.assertEqual(O.split_params('A::operator<<(int)'), ['int'])
        self.assertEqual(O.split_params('A::operator->()'), [])
        self.assertEqual(O.split_params('cA<int>::operator>(cA<int> const&)'), ['cA<int> const&'])
        self.assertEqual(O.split_params('A::A(int x) : b(x)'), ['int x'])
        self.assertEqual(self.verdict('(anonymous namespace)::cX::Parse(char const*, long)', 'bool cX::Parse(const char *s, int n)'), 'same')
        self.assertEqual(self.verdict('(anonymous namespace)::cX::Parse(char const*, long)', 'bool cX::Parse(const char *s)'), 'count')
        self.assertEqual(self.verdict('(anonymous namespace)::cX::~cX()', 'void *cX::Delete(uint32_t flags)'), 'unknown')
        self.assertEqual(self.verdict('(anonymous namespace)::cX::Set(bool)', 'char __fastcall F(int self, int _edx, bool on)'), 'stand-in')

    def test_an_enum_against_an_integer_is_a_type_difference(self):
        self.assertEqual(self.verdict('A::Set(eGDTexCoordSource)', 'void A::Set(int source)'), 'type')
        self.assertEqual(self.verdict('A::Set(cA::tPathType, long)', 'void A::Set(uint32_t t, int n)'), 'type')
        self.assertEqual(self.verdict('A::Set(cA::WealthType)', 'void A::Set(uint8_t w)'), 'type')
        self.assertEqual(self.verdict('A::Set(long)', 'void A::Set(enum Colour c)'), 'type')
        self.assertEqual(self.verdict('A::Set(long)', 'void A::Set(eColour c)'), 'type')
        self.assertEqual(self.verdict('A::Set(eColour)', 'void A::Set(eColour c)'), 'same')
        self.assertEqual(self.verdict('A::Set(eColour)', 'void A::Set(float c)'), 'kind')
        self.assertEqual(self.verdict('A::Set(eColour)', 'void A::Set(int *c)'), 'kind')
        self.assertEqual(self.verdict('A::Set(eColour*)', 'void A::Set(int c)'), 'kind')
        self.assertEqual(self.verdict('A::Set(cRZColor)', 'void A::Set(int c)'), 'kind')                 # an object by value
        self.assertEqual(self.verdict('A::Set(cRZRect)', 'void A::Set(uint32_t c)'), 'kind')

    def test_declspec_is_not_the_parameter_list(self):
        self.assertEqual(O.split_params('static __declspec(noinline) void Send(bool post, cA *self, uint32_t t)'),
                         ['bool post', 'cA *self', 'uint32_t t'])
        self.assertEqual(self.verdict('Send(bool, cA*, unsigned long)', 'static __declspec(noinline) void Send(bool post, cA *self, uint32_t t)'), 'same')


if __name__ == '__main__':
    unittest.main()
