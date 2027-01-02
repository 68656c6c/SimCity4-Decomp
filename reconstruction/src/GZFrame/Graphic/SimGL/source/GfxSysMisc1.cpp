// f13: small window-class methods (generic stand-in structs), batch c.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

#include "cRZRect.h"

class IQI
{
public:
	virtual bool QI(uint32_t, void **) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

struct Obj
{
	bool fn99C20D();
	bool Plot();
	int fn99C1E1(const cRZRect *o);
	void SetCaption(const void *s);
	bool PlotD();
	void SetCaptionD(const void *);
	void B0eb();
	bool fn9917B0(uint32_t, void **);
	bool fn991A60();
};
struct SB { bool QI(uint32_t, void **); };
struct IR2 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void rel() = 0; virtual void v3() = 0; virtual void v4() = 0; };

#pragma code_seg(".text$00991A60")
bool Obj::fn991A60()
{
	IR2 *p = FLD(IR2 *, 0x84);
	if (p)
	{
		FLD(IR2 *, 0x84) = 0;
		p->rel();
	}
	if (FLD(IR2 *, 0x74))
	{
		FLD(IR2 *, 0x74)->rel();
		FLD(IR2 *, 0x74) = 0;
	}
	if (FLD(IR2 *, 0x78))
	{
		FLD(IR2 *, 0x78)->rel();
		FLD(IR2 *, 0x78) = 0;
	}
	if (FLD(IR2 *, 0x7c))
	{
		FLD(IR2 *, 0x7c)->v4();
		FLD(IR2 *, 0x7c)->rel();
		FLD(IR2 *, 0x7c) = 0;
	}
	FLD(uint8_t, 8) = 0;
	FLD(uint8_t, 0x50) = 0;
	return true;
}
#pragma code_seg()
#pragma code_seg(".text$009917B0")
bool Obj::fn9917B0(uint32_t iid, void **out)
{
	if (iid != 0xe3094dc8)
		return ((SB *)this)->QI(iid, out);
	*out = this ? (char *)this + 0x4c : 0;
	((IQI *)this)->AddRef();
	return true;
}

#pragma code_seg()
