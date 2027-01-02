// flags: o1
// Secondary-interface methods of a window-like object (this = sub-object at +0x4C; offsets only).
#include "gzcom.h"
#pragma optimize("ty", on)

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct BaseW : Fill<0x9c / 4> { virtual bool m9c() = 0; };
struct Painter {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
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
	char unknown_0x00[0x2c];
	Painter *p2c;
	char unknown_0x30[8];
	Ref m38;
	cIGZUnknown *ActiveDrawBuffer();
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
cIGZUnknown *SubW::ActiveDrawBuffer()
{
	return m38.p ? m38 : Ref((cIGZUnknown *)((char *)this - 0x4c));
}

#pragma code_seg()
