#include "cGZMessage.h"
#include "cIGZFramework.h"
#include "cWinV.h"
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};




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

struct cIWinMgr5 : Fill<32> { virtual void Enum(uint32_t iid, void *cb, void *ctx) = 0; };
class cIGZService000005A4 : public Fill<3>
{
public:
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
	void fn8AF930();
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
cWinV *__cdecl Find8AF640(uint32_t id)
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
	if (FLD(cI12c *, 0x12c)->s20(FLD(uint32_t, 0x138), 0, 0, 0, &FLD(int, 0x154), 0, 0))
	{
		while (FLD(int, 0x154) > 0)
			FLD(int, 0x154) = FLD(cI12c *, 0x12c)->vfn_0x28(FLD(uint32_t, 0x138));
	}
	FLD(uint8_t, 0x161) = 1;
}

#pragma code_seg(".text$008AF8A0")
void Obj7::fn8AF8A0()
{
	int n = 0;
	if (FLD(cI12c *, 0x12c)->s20(FLD(uint32_t, 0x138), 0, 0, 0, &n, 0, 0))
	{
		if (n == 0)
		{
			FLD(cI12c *, 0x12c)->s9(FLD(uint32_t, 0x138));
			return;
		}
		while (n > 0)
			n = FLD(cI12c *, 0x12c)->vfn_0x28(FLD(uint32_t, 0x138));
	}
}

#pragma code_seg(".text$008AF930")
void Obj7::fn8AF930()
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
