#include "cIGZFramework.h"
#define FLD(t, o) (*(t *)((char *)this + (o)))

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"
#include "cIMemSvc.h"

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
struct cIStr {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
    virtual void Copy(void *dst) = 0; };
struct sInfo
{
	cIGZUnknown *f0;
	char s4[0x14];
	char s18[0x28];
	uint32_t f40, f44;
	char b48, b49;
};
struct cMapNode { char unknown_0x00[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; };
struct cDbgMap
{
	cDbgMap *header;
	cMapIt find(const int &k);
};

extern cIMemSvc *gMemSvc8B;   // 0x00B5C430 (name inferred)
extern cIMemSvc *gMemSvc8B2;  // 0x00B5C42C (name inferred)
typedef cSvcP<cIMemSvc, 0x3ae4beab, 0x3ae4bea3> cMemSvcP;

struct Node3c { Node3c *next, *prev; char pad_0x8[0x3c - 8]; };

struct Obj11
{
	Obj11 *fn8B02B0(int);
	bool GetScriptInfo(int key, cIGZUnknown **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7);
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
bool Obj11::GetScriptInfo(int key, cIGZUnknown **o1, cIStr *s1, cIStr *s2, uint32_t *o5, uint32_t *o6, char *o7)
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
