// flags: o1
// HTML colour parsing: named colours (the 16 HTML 4 names) and "#RRGGBB" to
// a BGRA dword. IsHexDigit is a register-convention helper of the original,
// so it lives in this file with its caller.
#include <string>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZString.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};
template<int N, class R, class A, class B> struct V2 : Fill<N> { virtual R m(A, B) = 0; };
struct cURLm { cRZString *Get(); };   // 0x008216C0

class cHW2
{
public:
	bool F(cRZString *x);   // 0x008FC2BD
};

#pragma code_seg(".text$008FC2BD")
bool cHW2::F(cRZString *x)
{
	cRZString s;
	s = *((cURLm *)((char *)this + 0x208))->Get();
	std::string *p = x;
	s.append(*p);
	return ((V2<18, bool, cRZString *, int> *)this)->m(&s, 0);
}
#pragma code_seg()
