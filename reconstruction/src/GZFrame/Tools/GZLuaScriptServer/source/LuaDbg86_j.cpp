#include <string.h>
#include <string>
#include "cRZString.h"
#include "cGZMessage.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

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
#include <new>
#include "cIMemSvc.h"
#define VF(t, o) (*(t *)((char *)this + (o)))
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

__forceinline void FreeNode2(void *p)
{
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	gMemSvc8B2->Free(p);
}

struct cIMsg4 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual uint32_t GetType() = 0; };
struct B0y { virtual void v0(); char unknown_0x04[0x124]; };
struct SecY { virtual void s0(); virtual bool DoMessage(cIMsg4 *m); };
struct DbgWin2 : B0y, SecY
{
	virtual bool DoMessage(cIMsg4 *m);
	void B8b3550();
};
struct WinYB : Fill<155> { virtual void s155() = 0; };
struct Inner5880 { void B8b5880(int v); };
struct WinY : WinYB
{
	char unknown_0x04[0x128];
	Inner5880 *f12c;
	int pad130;
	int f134;
	bool DoMessageBase8aea60(cGZMessage *m);
	bool DoMessage(cGZMessage *m);
};
struct Obj2c
{
	int f0;
	cRZString s4, s18;
	Obj2c();
	__declspec(noinline) Obj2c(const Obj2c &o);
};
struct ZZ { void Body8B61C0(); ZZ *Del8B6530(uint32_t f); };
struct WinW { void Fn8b66e0(int a, const Obj2c &o); void F8B69A0(int a); };
#pragma code_seg(".text$008B4580")
bool DbgWin2::DoMessage(cIMsg4 *m)
{
	uint32_t t = m->GetType();
	if (t == 0x6ba990d8 || t == 0xcba990d3 || t == 0xebaaf9be)
		B8b3550();
	return true;
}
#pragma code_seg(".text$008B5960")
bool WinY::DoMessage(cGZMessage *m)
{
	if (m->type != 0x9a1552d4)
		return DoMessageBase8aea60(m);
	if ((int)m->data1 == f134) {
		uint32_t *d = (uint32_t *)m->data2;
		if (d[0] == 5) {
			f12c->B8b5880(d[2]);
			s155();
		}
	}
	return true;
}
#pragma code_seg(".text$008B6530")
ZZ *ZZ::Del8B6530(uint32_t f)
{
	Body8B61C0();
	if (f & 1)
		operator delete(this);
	return this;
}
#pragma code_seg(".text$008B69A0")
void WinW::F8B69A0(int a)
{
	Fn8b66e0(a, Obj2c());
}
#pragma code_seg()
