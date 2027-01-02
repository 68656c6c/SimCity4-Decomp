#include "cIGZFramework.h"
#define FLD(t, o) (*(t *)((char *)this + (o)))

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

struct cIFw2 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
    virtual void s10(void *) = 0; };
struct cNodeK { int p0, p1; cNodeK *left; cNodeK *right; int key; };
struct cP38b {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void s4() = 0; };
struct cP38 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual cP38b *s3() = 0; };
struct cP34 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual void s5() = 0; };
struct cIRel { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

struct Obj12 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
	virtual void s8(int key) = 0;
	bool Shutdown();
	Obj12 *Body8B0320();
	Obj12 *fn8B0840(uint32_t f);
};

#pragma code_seg(".text$008B01C0")
bool Obj12::Shutdown()
{
	if (FLD(char, 0x24))
	{
		FLD(char, 0x24) = 0;
		cIGZFramework *f = RZGetFramework();
		if (f)
			((cIFw2 *)f)->s10((char *)this + 4);
		while (FLD(uint32_t, 0x40))
			s8(FLD(cNodeK *, 0x3c)->left->key);
		if (FLD(cP38 *, 0x38))
		{
			FLD(cP38 *, 0x38)->s3()->s4();
			FLD(cRZAutoRefCount<cIRel>, 0x38) = 0;
		}
		if (FLD(cP34 *, 0x34))
		{
			FLD(cP34 *, 0x34)->s5();
			FLD(cRZAutoRefCount<cIRel>, 0x34) = 0;
		}
	}
	return true;
}

#pragma code_seg(".text$008B0840")
Obj12 *Obj12::fn8B0840(uint32_t f)
{
	Body8B0320();
	if (f & 1)
		delete this;
	return this;
}
#pragma code_seg()
