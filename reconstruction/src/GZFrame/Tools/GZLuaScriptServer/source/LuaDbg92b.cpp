#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"

#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};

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
void RZSTLFree(void *);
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

struct Obj20 { int f0; cRZString s4; int f18; char f1c; cRZString s20; Obj20(); Obj20(const Obj20 &o); };

struct N20 { N20 *next, *prev; Obj20 d; };
struct It20 { N20 *node; It20(N20 *n) : node(n) {} };
struct sAlloc { sAlloc() {} };
struct L20 { N20 *head; L20(const sAlloc &a); It20 erase(It20 p); __declspec(noinline) void clear(); __declspec(noinline) ~L20(); __declspec(noinline) N20 *NewNode(const Obj20 &o); };

struct sInfo
{
	cRZAutoRefCount<cIGZUnknown> f0;
	cRZString s4, s18, s2c;
	int f40, f44;
	char b48, b49;
	int f4c;
	L20 l50;
	sInfo();
	~sInfo();
};

struct tRbNode { int color; tRbNode *parent, *left, *right; };
struct Obj12;
struct sMap { tRbNode *header; uint32_t count; };
struct cMapNode { char unknown_0x00[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; };
struct cDbgMap { cDbgMap *header; cMapIt find(const int &k); };
template <int N, class B> struct Pad : Pad<N - 1, B> { virtual void f(Idx<N>, B *) = 0; };
template <class B> struct Pad<0, B> : B {};
struct sIntVec { int *b, *e, *cap; };
struct cIObj7 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void v7(int a) = 0; };
struct cIObj10 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
    virtual int v10() = 0; };
tRbNode *__cdecl RbRebalanceForErase(tRbNode *node, tRbNode **root, tRbNode **leftmost, tRbNode **rightmost);   // 0x0040DAF0
void __cdecl RZFreeF83(void *p);   // 0x005E5620 (operator delete)
extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
struct cM0 { virtual void s0() = 0; };
struct cM9 : Pad<8, cM0> { virtual void s9(int key) = 0; };
struct cM10 : cM9 { virtual void s10(int key) = 0; };
struct cM19 : Pad<8, cM10> { virtual void s19(sIntVec *v) = 0; };
struct Obj12 : cM19
{
	void PostScriptChangeMessage(int key, uint32_t id, int n);
	bool fn8B4210(int key, const cIGZString *name, L20 *out);
	bool KillScript(int key);
	int PauseScript(int key);
	int ResumeScript(int key);
};
__forceinline void FreeNode1(void *p)
{
	if (!gMemSvc8B)
	{
		cMemSvcP s;
		gMemSvc8B = s;
	}
	gMemSvc8B->Free(p);
}

#pragma code_seg(".text$008B1180")
int Obj12::PauseScript(int key)
{
	if (key == -1)
	{
		sIntVec v;
		v.b = 0; v.e = 0; v.cap = 0;
		s19(&v);
		uint32_t n = v.e - v.b;
		for (uint32_t i = 0; i < n; i++)
			s9(v.b[i]);
		if (v.b)
			FreeNode1(v.b);
		return 1;
	}
	{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (++info->f40 == 1)
			PostScriptChangeMessage(key, 0xebaaf9be, info->f40);
		return info->f40;
	}
	return 0;
	}
}
#pragma code_seg(".text$008B1290")
int Obj12::ResumeScript(int key)
{
	if (key == -1)
	{
		sIntVec v;
		v.b = 0; v.e = 0; v.cap = 0;
		s19(&v);
		uint32_t n = v.e - v.b;
		for (uint32_t i = 0; i < n; i++)
			s10(v.b[i]);
		if (v.b)
			FreeNode1(v.b);
		return 1;
	}
	{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (--info->f40 == 0)
		{
			PostScriptChangeMessage(key, 0xebaaf9be, 0);
			info->f44++;
		}
		return info->f40;
	}
	return 0;
	}
}
#pragma code_seg(".text$008B22B0")
bool Obj12::KillScript(int key)
{
	bool r = false;
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		cIObj7 *svc = FLD(cIObj7 *, 0x34);
		svc->v7(((cIObj10 *)info->f0.p)->v10());
		PostScriptChangeMessage(((cIObj10 *)info->f0.p)->v10(), 0xcba990d3, 0);
		info->f0 = 0;
		info->~sInfo();
		RZFreeF83(info);
		tRbNode *h = (tRbNode *)m->header;
		tRbNode *n = RbRebalanceForErase((tRbNode *)it.node, &h->parent, &h->left, &h->right);
		if (n)
			RZSTLFree(n);
		((sMap *)m)->count--;
		r = true;
	}
	return r;
}
#pragma code_seg()
