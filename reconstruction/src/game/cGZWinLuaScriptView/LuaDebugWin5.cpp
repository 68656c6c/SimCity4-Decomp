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

template <class T, uint32_t iid, uint32_t srv>
struct cSvcP
{
	T *p;
	cSvcP() : p(0)
	{
		cIGZFramework *f = RZGetFramework();
		if (f)
			f->GetSystemService(srv, iid, (void **)&p);
	}
	~cSvcP();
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
	virtual void Enum(uint32_t iid, void *cb, void *ctx);
	virtual void v33(); virtual void v34();
	virtual cWinV *FindWin(uint32_t id);   // 35
};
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

struct cGuid3 { uint32_t a, b, c; };

class cISrc : public Fill<154>
{
public:
	virtual void a154(cWinV *w, uint32_t v) = 0;
	virtual void a155() = 0;
};
template <class T> struct cRefHand { cRefHand &Assign(T *); T *p; };
struct cResP2 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual cISrc *Create(cGuid3 *g, uint32_t id) = 0; };
typedef cSvcP<cResP2, 0xfa3562fa, 0x5a356e15> cSvcResP;
struct cWinS11 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
    virtual uint32_t s11(uint32_t) = 0; };
struct Obj8 : cWinV { void fn8AF280(bool); void fn8AF3C0(bool); void fn8AF500(bool); };
#pragma code_seg(".text$008AF280")
void Obj8::fn8AF280(bool enable)
{
	if (enable)
	{
		if (!FLD(cRefHand<cISrc>, 0x140).p)
		{
			cSvcResP s;
			if (s.p)
			{
				cGuid3 g;
				g.a = 0;
				g.b = 0x96a006b0;
				g.c = 0xebd5251b;
				cISrc *o = ((cResP2 *)s)->Create((cGuid3 *)&g.b, ((cWinS11 *)this)->s11(0x2bd64135));
				FLD(cRefHand<cISrc>, 0x140).Assign(o);
				if (FLD(cRefHand<cISrc>, 0x140).p)
					FLD(cRefHand<cISrc>, 0x140).p->a154(this, FLD(uint32_t, 0x13c));
				if (o)
					((cIGZUnknown *)o)->Release();
			}
		}
		cISrc *p = FLD(cRefHand<cISrc>, 0x140).p;
		if (p)
			p->a155();
	}
	else
	{
		cSvc5P s;
		if (FLD(cRefHand<cISrc>, 0x140).p && s.p)
			s.p->Reg(FLD(cRefHand<cISrc>, 0x140).p);
		cISrc *p = FLD(cRefHand<cISrc>, 0x140).p;
		if (p)
		{
			FLD(cRefHand<cISrc>, 0x140).p = 0;
			((cIGZUnknown *)p)->Release();
		}
	}
}

#pragma code_seg(".text$008AF3C0")
void Obj8::fn8AF3C0(bool enable)
{
	if (enable)
	{
		if (!FLD(cRefHand<cISrc>, 0x144).p)
		{
			cSvcResP s;
			if (s.p)
			{
				cGuid3 g;
				g.a = 0;
				g.b = 0x96a006b0;
				g.c = 0xcbd5251d;
				cISrc *o = ((cResP2 *)s)->Create((cGuid3 *)&g.b, ((cWinS11 *)this)->s11(0x8bd941f4));
				FLD(cRefHand<cISrc>, 0x144).Assign(o);
				if (FLD(cRefHand<cISrc>, 0x144).p)
					FLD(cRefHand<cISrc>, 0x144).p->a154(this, FLD(uint32_t, 0x13c));
				if (o)
					((cIGZUnknown *)o)->Release();
			}
		}
		cISrc *p = FLD(cRefHand<cISrc>, 0x144).p;
		if (p)
			p->a155();
	}
	else
	{
		cSvc5P s;
		if (FLD(cRefHand<cISrc>, 0x144).p && s.p)
			s.p->Reg(FLD(cRefHand<cISrc>, 0x144).p);
		cISrc *p = FLD(cRefHand<cISrc>, 0x144).p;
		if (p)
		{
			FLD(cRefHand<cISrc>, 0x144).p = 0;
			((cIGZUnknown *)p)->Release();
		}
	}
}

#pragma code_seg(".text$008AF500")
void Obj8::fn8AF500(bool enable)
{
	if (enable)
	{
		if (!FLD(cRefHand<cISrc>, 0x148).p)
		{
			cSvcResP s;
			if (s.p)
			{
				cGuid3 g;
				g.a = 0;
				g.b = 0x96a006b0;
				g.c = 0x6bd5251e;
				cISrc *o = ((cResP2 *)s)->Create((cGuid3 *)&g.b, ((cWinS11 *)this)->s11(0xbd94245));
				FLD(cRefHand<cISrc>, 0x148).Assign(o);
				if (FLD(cRefHand<cISrc>, 0x148).p)
					FLD(cRefHand<cISrc>, 0x148).p->a154(this, FLD(uint32_t, 0x13c));
				if (o)
					((cIGZUnknown *)o)->Release();
			}
		}
		cISrc *p = FLD(cRefHand<cISrc>, 0x148).p;
		if (p)
			p->a155();
	}
	else
	{
		cSvc5P s;
		if (FLD(cRefHand<cISrc>, 0x148).p && s.p)
			s.p->Reg(FLD(cRefHand<cISrc>, 0x148).p);
		cISrc *p = FLD(cRefHand<cISrc>, 0x148).p;
		if (p)
		{
			FLD(cRefHand<cISrc>, 0x148).p = 0;
			((cIGZUnknown *)p)->Release();
		}
	}
}

#pragma code_seg()
