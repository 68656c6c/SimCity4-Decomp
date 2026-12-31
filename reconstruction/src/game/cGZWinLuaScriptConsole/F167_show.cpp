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

struct cIWinMgr5 : Fill<32>
{
	virtual void Enum(uint32_t iid, void *cb, void *ctx);
	virtual void v33(); virtual void v34();
	virtual cWinV *FindWin(uint32_t id);   // 35
};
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

struct cGuid3 { uint32_t a, b, c; };
struct cIImgSvc : Fill<4> { virtual cIGZUnknown *Create(cGuid3 *g, cIWinMgr5 *m, uint32_t id) = 0; };
struct cImgSvcPtr { cImgSvcPtr(); ~cImgSvcPtr(); cIImgSvc *p; };

struct cWinX : Fill<69> { virtual void s69() = 0; };

__forceinline void Body(cSvc5P &sp, bool show)
{
		cIWinMgr5 *m = ((cIGZService000005A4 *)sp.p)->GetMgr();
		if (m)
		{
			cWinV *w = m->FindWin(0xba2b02b);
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
					g.c = 0xcba2aedc;
					cIGZUnknown *o = img.p->Create(&g, m, 0xba2b02b);
					if (o)
						o->Release();
				}
			}
			else if (w)
				sp.p->Reg(w);
		}
}
#pragma code_seg(".text$008AF010")
void __cdecl Show8AF010(bool show)
{
	cSvc5P s;
	if (s.p)
		Body(s, show);
}
#pragma code_seg()
