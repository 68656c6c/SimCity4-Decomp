#include "cGZMessage.h"
#include "cIGZFramework.h"
#include "cWinV.h"

class cIGZWinMgr; class cIGZKeyboard; class cIGZWin; class cIGZString; struct cRZRect; struct cRZPoint;
class cIGZWinKeyAccelerator; class cIGZCursor; class cIGZWinDraw; class cIGZBuffer; class cIGZVariant;
class cIGZWinMessageFilter;
typedef void *EnumChildrenCallback; typedef void *SortChildrenCallback; typedef void *EnumParamsCallback;

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

class cIGZService000005A4;
template <class T, uint32_t iid, uint32_t srv>
class cRZSysServPtrGame
{
public:
	T *p;
	cRZSysServPtrGame() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cRZSysServPtrGame();
	operator T *() const { return p; }
};

struct cIWinMgr5 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0; virtual void vfn_0x7c() = 0;
    virtual void Enum(uint32_t iid, void *cb, void *ctx) = 0; };
class cIGZService000005A4 {  public:virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0;
	virtual cIWinMgr5 *GetMgr() = 0;   // 3
	virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
	virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
	virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
	virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
	virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0;
	virtual void Reg(void *w) = 0;   // 23 (0x5c)
};
typedef cRZSysServPtrGame<cIGZService000005A4, 0x5A4, 0xA417445E> cSvc5P;

struct cI12c
{
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual int s9(uint32_t);
	virtual int vfn_0x28(uint32_t);
	virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual bool s20(uint32_t, int, int, int, int *, int, int);
};

struct Ctx8AEA10 { uint32_t id; cWinV *out; };
bool __cdecl Cb8AEA10(uint32_t, uint32_t, cWinV *w, Ctx8AEA10 *c);

struct Obj7
{
	Obj7 *Body8AFA30();
	Obj7 *Body9A31A2();
	Obj7 *fn8AFF90(uint32_t f);
	Obj7 *fn8AF100(uint32_t f);
	void fn8AF840();
	void fn8AF8A0();
	void DoRequestClose();
	char unknown_0x00[0x12c]; cI12c *field_0x12c; char unknown_0x130[0x8]; uint32_t field_0x138; char unknown_0x13c[0x18]; int field_0x154;
	char unknown_0x158[0x9]; uint8_t field_0x161;
};

#pragma code_seg(".text$008AF100")
Obj7 *Obj7::fn8AF100(uint32_t f)
{
	Body9A31A2();
	if (f & 1)
		delete this;
	return this;
}

#pragma code_seg(".text$008AF640")
cWinV *__cdecl FindLuaScriptViewWindow(uint32_t id)
{
	Ctx8AEA10 c;
	c.id = id;
	c.out = 0;
	cSvc5P s;
	if (s.p)
	{
		cIWinMgr5 *m = s.p->GetMgr();
		if (m)
			m->Enum(0x6ba6cd0c, Cb8AEA10, &c);
	}
	return c.out;
}

#pragma code_seg(".text$008AF840")
void Obj7::fn8AF840()
{
	if (field_0x12c->s20(field_0x138, 0, 0, 0, &field_0x154, 0, 0))
	{
		while (field_0x154 > 0)
			field_0x154 = field_0x12c->vfn_0x28(field_0x138);
	}
	field_0x161 = 1;
}

#pragma code_seg(".text$008AF8A0")
void Obj7::fn8AF8A0()
{
	int n = 0;
	if (field_0x12c->s20(field_0x138, 0, 0, 0, &n, 0, 0))
	{
		if (n == 0)
		{
			field_0x12c->s9(field_0x138);
			return;
		}
		while (n > 0)
			n = field_0x12c->vfn_0x28(field_0x138);
	}
}

#pragma code_seg(".text$008AF930")
void Obj7::DoRequestClose()
{
	cSvc5P s;
	if (s.p)
		s.p->Reg(this);
}

#pragma code_seg(".text$008AFF90")
Obj7 *Obj7::fn8AFF90(uint32_t f)
{
	Body8AFA30();
	if (f & 1)
		delete this;
	return this;
}
#pragma code_seg()
