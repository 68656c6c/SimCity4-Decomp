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
struct cIUnk2 { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };
struct cIStr : Fill<13> { virtual void Copy(void *dst) = 0; };
struct sInfo
{
	cIUnk2 *f0;
	char s4[0x14];
	char s18[0x28];
	uint32_t f40, f44;
	char b48, b49;
};
struct cMapNode { char pad_0xad[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; };
struct cDbgMap
{
	cDbgMap *header;
	cMapIt find(const int &k);
};

struct cIMemSvc : Fill<3>
{
	virtual void *Alloc(uint32_t n) = 0;   // 3
	virtual void Free(void *p) = 0;        // 4
};
extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

struct Node3c { Node3c *next, *prev; char pad_0x8[0x3c - 8]; };

struct Obj11
{
	Obj11 *fn8B02B0(int);
	bool GetScriptInfo(int key, cIUnk2 **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7);
	char GetScriptAutoYieldEnabled(int key);
	bool SetScriptAutoYieldEnabled(int key, bool v);
};

#pragma code_seg(".text$008B0160")
void __stdcall Free8B0160(void *p, int)
{
	if (!gMemSvc8B)
	{
		cMemSvcP s;
		gMemSvc8B = s;
	}
	gMemSvc8B->Free(p);
}

#pragma code_seg(".text$008B02B0")
Obj11 *Obj11::fn8B02B0(int)
{
	FLD(Node3c *, 0) = 0;
	if (!gMemSvc8B2)
	{
		cMemSvcP s;
		gMemSvc8B2 = s;
	}
	Node3c *h = (Node3c *)gMemSvc8B2->Alloc(0x3c);
	h->next = h;
	h->prev = h;
	FLD(Node3c *, 0) = h;
	return this;
}

#pragma code_seg(".text$008B0410")
bool Obj11::GetScriptInfo(int key, cIUnk2 **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
	sInfo *info = it.node->value;
	if (o1)
	{
		*o1 = info->f0;
		if (info->f0)
			info->f0->AddRef();
	}
	if (s1)
		s1->Copy(info->s4);
	if (s2)
		s2->Copy(info->s18);
	if (o5)
		*o5 = info->f40;
	if (o6)
		*o6 = info->f44;
	if (o7)
		*o7 = info->b48;
	return true;
	}
	return false;
}

#pragma code_seg(".text$008B04A0")
char Obj11::GetScriptAutoYieldEnabled(int key)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
		return it.node->value->b49;
	return 0;
}

#pragma code_seg(".text$008B04E0")
bool Obj11::SetScriptAutoYieldEnabled(int key, bool v)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	cMapIt it = m->find(key);
	if (it.node != (cMapNode *)m->header)
	{
		it.node->value->b49 = v;
		return true;
	}
	return false;
}
#pragma code_seg()
