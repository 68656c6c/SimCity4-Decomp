#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

class cIGZFramework : public Fill<5> { public: virtual bool GetSystemService(uint32_t srvid, uint32_t iid, void **out) = 0; };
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
void RZSTLFree(void *);
#define VF(t, o) (*(t *)((char *)this + (o)))
struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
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

struct cIRel { virtual void v0(); virtual void v1(); virtual void Release(); };
struct Obj2cR { int f0; char s4[0x14]; char s18[0x14]; };
struct MapR { int a; void *hd; void Clear8EBA60(); void Dtor() { Clear8EBA60(); if (hd) RZSTLFree(hd); } };
struct MemR { void Dtor5650A0(); };
struct W61
{
	uint32_t vp0, pad4, vp8, vpc;
	cIRel *f10;
	Obj2cR *f14, *f18;
	uint32_t pad1c;
	MemR m20;
	MapR m24;
	char pad_0x2c[0x38 - 0x2c];
	cIRel *f38, *f3c, *f40;
	cRZString s44;
	void Base90D990();
	void Body8B61C0();
};
void __cdecl DestroyRange8B5ED0(Obj2cR *b, Obj2cR *e, char *tag);
#pragma code_seg(".text$008B61C0")
void W61::Body8B61C0()
{
	vp0 = 0xac8be0;
	vp8 = 0xac8bc4;
	vpc = 0xac8bb0;
	s44.cRZString::~cRZString();
	if (f40)
		f40->Release();
	if (f3c)
		f3c->Release();
	if (f38)
		f38->Release();
	m24.Dtor();
	m20.Dtor5650A0();
	char tag;
	DestroyRange8B5ED0(f14, f18, &tag);
	if (f14)
		RZSTLFree(f14);
	if (f10)
		f10->Release();
	Base90D990();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/_unsorted/LuaDbg86_k.cpp
