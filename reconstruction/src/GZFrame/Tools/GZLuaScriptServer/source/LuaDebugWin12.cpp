typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

#include "cRZAutoRefCount.h"

void __cdecl Show8AF6C0(uint32_t id, bool show);

struct cI12cB {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void s8(int) = 0; };
struct cNew4c { cNew4c(); char unknown_0x00[0x4c]; };
struct cNew168 { cNew168(); char unknown_0x00[0x168]; };

struct Obj13
{
	int Get8B09E0();
	void Tail8B3550();
	void *Create8B10D0_dummy;
	void DoRequestViewLuaScript();
	void DoRequestCloseLuaScript();
	Obj13 *Body8B2BD0();
	Obj13 *fn8B37A0(uint32_t f);
	void *AsIGZCommandGenerator();
	bool BaseQI(uint32_t, void **);
	virtual bool qi(uint32_t, void **);
	virtual uint32_t AddRef();
	bool fn8B59C0(uint32_t iid, void **out);
};

#pragma code_seg(".text$008B10D0")
cNew4c *Create8B10D0() { return new cNew4c; }

#pragma code_seg(".text$008B10F0")
void Obj13::DoRequestViewLuaScript()
{
	int r = Get8B09E0();
	if (r != -1)
		Show8AF6C0(r, true);
}

#pragma code_seg(".text$008B3750")
void Obj13::DoRequestCloseLuaScript()
{
	int r = Get8B09E0();
	if (r != -1)
	{
		FLD(cI12cB *, 0x12c)->s8(r);
		Tail8B3550();
	}
}

#pragma code_seg(".text$008B3780")
cNew168 *Create8B3780() { return new cNew168; }

#pragma code_seg(".text$008B37A0")
Obj13 *Obj13::fn8B37A0(uint32_t f)
{
	Body8B2BD0();
	if (f & 1)
		delete this;
	return this;
}

#pragma code_seg(".text$008B59B0")
void *Obj13::AsIGZCommandGenerator()
{
	char *o = (char *)this - 0xc;
	return o ? (char *)this - 4 : 0;
}

#pragma code_seg()
