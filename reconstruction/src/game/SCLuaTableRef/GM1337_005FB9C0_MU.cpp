//@@block 005FB9C0
#pragma code_seg()
template <int N> struct Idx_005FB9C0 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_005FB9C0<N>) = 0; };
template <> struct Fill<0> {};
struct G13Lw_005FB9C0 : Fill<6> { virtual int s6() = 0; };
#include <string>
struct Tr_005FB9C0_005FB9C0 : std::char_traits<char> {};
struct G13Str_005FB9C0_005FB9C0 : public std::basic_string<char, Tr_005FB9C0_005FB9C0> {
	virtual ~G13Str_005FB9C0_005FB9C0() {}
	unsigned rc;
	G13Str_005FB9C0_005FB9C0() : rc(0) {}
};
struct G13Ref_005FB9C0 {
	G13Lw_005FB9C0 *L; G13Str_005FB9C0_005FB9C0 s; int f18; bool f1c;
	G13Ref_005FB9C0(G13Lw_005FB9C0 *, int);
};
#pragma code_seg(".text$005FB9C0")
G13Ref_005FB9C0::G13Ref_005FB9C0(G13Lw_005FB9C0 *l, int idx)
{
	L = l; f18 = idx;
	if (idx < 0) f18 += L->s6() + 1;
	f1c = 0;
}
#pragma code_seg()




