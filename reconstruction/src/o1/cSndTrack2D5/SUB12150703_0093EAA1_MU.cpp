// flags: o1
// NM 0093EAA1: orig 404 B, ours 398 B; SetTrackDef property bag bind
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5_0093EAA1 { virtual void V0_0093EAA1(); std::string s; uint32_t rc; sStrCD5_0093EAA1(const char *p); };

struct IUnkD5_0093EAA1 { virtual bool QueryInterface(uint32_t iid, void **pp); virtual void AddRef(); virtual void Release(); };
struct tSndValueD5t_0093EAA1 { virtual void v0_0093EAA1(); uint32_t val; };
struct cKeyed3D5t_0093EAA1 { uint32_t a, b, c; };
struct cPropSrcD5t_0093EAA1;
struct cMsgRefD5t_0093EAA1
{
	cPropSrcD5t_0093EAA1 *p;
	cMsgRefD5t_0093EAA1(void *src);   // 0x00966956 (copy: AddRef)
	~cMsgRefD5t_0093EAA1();
	void Release();
};
struct cObjSrcD5t_0093EAA1
{
	virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1();
	virtual void GetObject(const cKeyed3D5t_0093EAA1 *key, uint32_t iid, cMsgRefD5t_0093EAA1 *out);   // 3
};
struct cPropSrcD5t_0093EAA1
{
	virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1(); virtual void v3(); virtual void v4(); virtual void v5_0093EAA1();
	virtual void v6_0093EAA1(); virtual void v7_0093EAA1();
	virtual bool Next(const uint32_t *key, tSndValueD5t_0093EAA1 *value);   // 8
};
inline cMsgRefD5t_0093EAA1::~cMsgRefD5t_0093EAA1() { if (p) ((IUnkD5_0093EAA1 *)p)->Release(); }
inline void cMsgRefD5t_0093EAA1::Release() { if (p) { cPropSrcD5t_0093EAA1 *q = p; p = 0; ((IUnkD5_0093EAA1 *)q)->Release(); } }

struct cAutoRefD5t_0093EAA1
{
	IUnkD5_0093EAA1 *p;
	cAutoRefD5t_0093EAA1 &operator=(void *np);   // 0x0094909A
};
struct cRefDD5t_0093EAA1 { void *p; cRefDD5t_0093EAA1 &operator=(const cRefDD5t_0093EAA1 &o); };   // 0x00969FEA
struct cPropMapImplD5t_0093EAA1 { cPropMapImplD5t_0093EAA1(); char d[0x18]; };   // 0x00939237
struct cBagClrD5t_0093EAA1 { virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1(); virtual void v3(); virtual void v4(); virtual void Clear(); };

struct cBagD5t_0093EAA1
{
	cBagClrD5t_0093EAA1 *first;    // +0
	cAutoRefD5t_0093EAA1 second;   // +4 (AutoRef pointer lives at +4)
};

struct cIfaceD5t_0093EAA1
{
	virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1(); virtual void v3();
	virtual void *GetHelper(uint32_t id);   // 4
};
struct cSinkD5t_0093EAA1
{
	virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1(); virtual void v3(); virtual void v4(); virtual void v5_0093EAA1();
	virtual void v6_0093EAA1(); virtual void v7_0093EAA1(); virtual void v8_0093EAA1(); virtual void v9_0093EAA1(); virtual void v10_0093EAA1(); virtual void v11_0093EAA1();
	virtual void v12_0093EAA1();
	virtual void Set(void *v);   // 13
};
struct cLookupD5t_0093EAA1
{
	virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void v2_0093EAA1(); virtual void v3(); virtual void v4(); virtual void v5_0093EAA1();
	virtual void v6_0093EAA1(); virtual void v7_0093EAA1(); virtual void v8_0093EAA1(); virtual void v9_0093EAA1(); virtual void v10_0093EAA1(); virtual void v11_0093EAA1();
	virtual void v12_0093EAA1(); virtual void v13_0093EAA1(); virtual void v14_0093EAA1(); virtual void v15_0093EAA1(); virtual void v16_0093EAA1(); virtual void v17_0093EAA1();
	virtual void v18_0093EAA1(); virtual void v19_0093EAA1(); virtual void v20_0093EAA1(); virtual void v21_0093EAA1();
	virtual void *Lookup(void *h);   // 22
};
struct cRefHD5t_0093EAA1 { void *p; cRefHD5t_0093EAA1 &Assign(void *np); };   // 0x005447B0
struct cMsgIfD5t_0093EAA1
{
	virtual bool QueryInterface(uint32_t iid, void **pp);
};
struct cDataObjD5t_0093EAA1 { virtual void v0_0093EAA1(); virtual void v1_0093EAA1(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void v5_0093EAA1(); virtual void v6_0093EAA1(); virtual void *GetData(); };

struct cSndTrack2D5_0093EAA1
{
	virtual void v0_0093EAA1();
	virtual void v1_0093EAA1();
	virtual void v2_0093EAA1();
	virtual void v3();
	virtual void v4();
	virtual void v5_0093EAA1();
	virtual void v6_0093EAA1();
	virtual bool SetTrackDef(cMsgIfD5t_0093EAA1 *msg);
	virtual void v8_0093EAA1();
	virtual void v9_0093EAA1();
	virtual void v10_0093EAA1();
	virtual void v11_0093EAA1();
	virtual void v12_0093EAA1();
	virtual void v13_0093EAA1();
	virtual void v14_0093EAA1();
	virtual void v15_0093EAA1();
	virtual void v16_0093EAA1();
	virtual void v17_0093EAA1();
	virtual void v18_0093EAA1();
	virtual void v19_0093EAA1();
	virtual void v20_0093EAA1();
	virtual void v21_0093EAA1();
	virtual void v22_0093EAA1();
	virtual void v23_0093EAA1();
	virtual void v24_0093EAA1();
	virtual void v25_0093EAA1();
	virtual void OnHelper_0093EAA1(void *h);
	char pad4[0x4];
	char padIface[0x4];
	cSinkD5t_0093EAA1 sink;         // +0xC
	char pad10[0x78];
	cRefHD5t_0093EAA1 ref88;
	cLookupD5t_0093EAA1 *p8c;
	char pad90[4];
	cObjSrcD5t_0093EAA1 *objSrc;    // +0x94
	char pad98[8];
	cBagD5t_0093EAA1 *bag;          // +0xA0
};

#pragma code_seg(".text$0093EAA1")
bool cSndTrack2D5_0093EAA1::SetTrackDef(cMsgIfD5t_0093EAA1 *msg)
{
	cBagClrD5t_0093EAA1 *f = bag->first;
	if (f)
		f->Clear();
	else
	{
		cPropMapImplD5t_0093EAA1 *m = new cPropMapImplD5t_0093EAA1;
		*(cAutoRefD5t_0093EAA1 *)bag = m;
	}
	bag->second = msg;
	int i = 1;
	tSndValueD5t_0093EAA1 value;
	value.val = 0;
	cMsgRefD5t_0093EAA1 ref(&bag->second);
	uint32_t key = 0xff4c97be;
	while (ref.p->Next(&key, &value))
	{
		if (value.val == 0)
			break;
		cObjSrcD5t_0093EAA1 *src = objSrc;
		cKeyed3D5t_0093EAA1 k3;
		k3.a = 0xb8d821a;
		k3.b = 0xfc45caf7;
		k3.c = value.val;
		ref.Release();
		src->GetObject(&k3, 0xebb10cdd, &ref);
		if (ref.p == 0)
			break;
		((cRefDD5t_0093EAA1 *)bag)[++i] = *(cRefDD5t_0093EAA1 *)&ref;
		key = 0xff4c97be;
	}
	cIfaceD5t_0093EAA1 *ifp = (cIfaceD5t_0093EAA1 *)((char *)this + 4);
	void *h = ifp->GetHelper(0xff5f15e1);
	if (h)
		OnHelper_0093EAA1(h);
	void *h2 = ifp->GetHelper(0xff891eaa);
	if (h2)
		ref88.Assign(p8c->Lookup(h2));
	IUnkD5_0093EAA1 *x = 0;
	if (msg->QueryInterface(0x3b93c5e7, (void **)&x))
	{
		cSinkD5t_0093EAA1 *sp = &sink;
		sp->Set(((cDataObjD5t_0093EAA1 *)x)->GetData());
	}
	if (x)
		x->Release();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
