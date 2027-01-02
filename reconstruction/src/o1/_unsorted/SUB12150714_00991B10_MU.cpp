// flags: o1
// Method of the second base class of a window-like object (offsets only).
#include "gzcom.h"
#pragma optimize("ty", on)

struct RectL_00991B10 { int l, t, r, b; };

struct Painter_00991B10 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
	virtual void m34_00991B10(void *a, void *b, void *c);
	virtual void s38_00991B10(); virtual void s3c_00991B10();
	virtual void m40_00991B10();
};
struct IQ_00991B10 : cIGZUnknown
{
	virtual void s3_00991B10(); virtual void s4_00991B10(); virtual void s5_00991B10(); virtual void s6_00991B10(); virtual void s7_00991B10();
	virtual void m20();
};
struct Ref_00991B10
{
	cIGZUnknown *p;
	Ref_00991B10() : p(0) {}
	Ref_00991B10(cIGZUnknown *q) : p(q) { if (p) p->AddRef(); }
	~Ref_00991B10() { if (p) p->Release(); }
	operator cIGZUnknown *() const { return p; }
};

struct FirstW_00991B10
{
	virtual bool m0_00991B10();
	char pad[0x14 - 4];
	RectL_00991B10 r14;
	char pad2[0x4c - 0x24];
};
struct SecondW_00991B10   // at +0x4C of the whole object: vtable 0x00ADB388
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual bool ModifyAppWindow(const RectL_00991B10 *r) = 0;   // slot 10
	cIGZUnknown *GetRef_00991B10();
	bool f9918B0_00991B10();
};
struct FullW_00991B10 : FirstW_00991B10, SecondW_00991B10
{
	char pad3[4];
	RectL_00991B10 r54;
	RectL_00991B10 r64;
	char pad4[4];
	Painter_00991B10 *p78;
	char pad5[8];
	Ref_00991B10 p84;
	virtual bool ModifyAppWindow(const RectL_00991B10 *r);
};

#pragma code_seg(".text$00991B10")
bool FullW_00991B10::ModifyAppWindow(const RectL_00991B10 *r)
{
	r54 = *r;
	r14.r = r->r - r->l;
	r14.b = r->b - r->t;
	r64 = r14;
	cIGZUnknown *o = 0;
	cIGZUnknown *q = p84;
	if (q)
	{
		if (q->QueryInterface(0xab300b2b, (void **)&o))
			((IQ_00991B10 *)o)->m20();
		if (o)
			o->Release();
	}
	return true;
}
#pragma code_seg()
