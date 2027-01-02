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

struct cRZMessage2Standard
{
	cRZMessage2Standard();
	static void *operator new(unsigned int);
	virtual bool qi(uint32_t, void **);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void v3(); virtual uint32_t v4(); virtual void SetType(uint32_t);
	virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
	virtual void SetData1(uint32_t);
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void SetData2(uint32_t);
	uint32_t data[10];
};
typedef cRZMessage2Standard cMsgStd;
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
struct cIImgSvc {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual cIGZUnknown *Create(cGuid3 *g, cIWinMgr5 *m, uint32_t id) = 0; };
struct cImgSvcPtr { cImgSvcPtr(); ~cImgSvcPtr(); cIImgSvc *p; };

struct cWinX : Fill<69> { virtual void s69() = 0; };

struct cIPoster : cIGZUnknown { virtual void Post(cMsgStd *m); };
struct cRefI { cIPoster *p; cRefI() : p(0) {} ~cRefI() { if (p) p->Release(); } void **AsPPVoid(); };
struct cRefM { cMsgStd *p; cRefM(cMsgStd *q);  };
// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cMsgStd *AddReference_008AF6C0(cMsgStd *object)
{
	cRefM reference(object);
	return reference.p;
}

cWinV *__cdecl FindLuaScriptViewWindow(uint32_t id);

__forceinline void Body(cSvc5P &sp, uint32_t id, bool show)
{
		cIWinMgr5 *m = sp.p->GetMgr();
		if (m)
		{
			cWinV *w = FindLuaScriptViewWindow(id);
			if (show)
			{
				if (w)
				{
					((cWinX *)w)->s69();
					return;
				}
				cImgSvcPtr img;
				if (img.p)
				{
					cGuid3 g;
					g.a = 0;
					g.b = 0x96a006b0;
					g.c = 0xcba9ef16;
					cIGZUnknown *o = img.p->Create(&g, m, 0xcba7ffbd);
					if (o)
					{
						cRefI r;
						if (o->QueryInterface(0x452294aa, r.AsPPVoid()))
						{
							cMsgStd *mp = AddReference_008AF6C0(new cMsgStd);
							mp->SetType(0x6ba990d8);
							mp->SetData1(id);
							r.p->Post(mp);
							mp->Release();
						}
						o->Release();
					}
				}
			}
			else if (w)
				sp.p->Reg(w);
		}
}
#pragma code_seg(".text$008AF6C0")
void __cdecl ShowLuaScriptView(uint32_t id, bool show)
{
	cSvc5P s;
	if (s.p)
		Body(s, id, show);
}
#pragma code_seg()
