// flags: o1
// Secondary-interface methods of a window-like object (this = sub-object at +0x4C; offsets only).
#include "gzcom.h"
#pragma optimize("ty", on)

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct BaseW : Fill<0x9c / 4> { virtual bool m9c() = 0; };
struct Painter : Fill<0x34 / 4>
{
	virtual void m34(void *a, void *b, void *c);
	virtual void s38(); virtual void s3c();
	virtual void m40();
};
struct Ref
{
	cIGZUnknown *p;
	Ref() : p(0) {}
	Ref(cIGZUnknown *q) : p(q) { if (p) p->AddRef(); }
	~Ref() { if (p) p->Release(); }
	operator cIGZUnknown *() const { return p; }
};

struct SubW
{
	char pad_0xad[0x2c];
	Painter *p2c;
	char pad_0xad2[8];
	Ref m38;
	cIGZUnknown *GetRef();
	bool f9918B0();
};

#pragma code_seg(".text$009918B0")
bool SubW::f9918B0()
{
	BaseW *b = (BaseW *)((char *)this - 0x4c);
	if (b->m9c())
	{
		void *r = (char *)this - 0x38;
		p2c->m34(b, r, r);
		p2c->m40();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00991AC0")
cIGZUnknown *SubW::GetRef()
{
	return m38.p ? m38 : Ref((cIGZUnknown *)((char *)this - 0x4c));
}

#pragma code_seg()
