// flags: o1
// MATCH 00936176: orig 37 B, ours 37 B; byte-identical
// MATCH 00939D62: orig 63 B, ours 63 B; byte-identical
// MATCH 00939FBD: orig 63 B, ours 63 B; byte-identical
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

struct IFwD5
{
	virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
	virtual void GetService(uint32_t clsid, uint32_t iid, void *out);   // 5
};
IFwD5 *RZGetFramework171();   // 0x008793EC

struct cFwPtr2D5
{
	void *p;
	cFwPtr2D5 *Init();
};

#pragma code_seg(".text$00936176")
cFwPtr2D5 *cFwPtr2D5::Init()
{
	p = 0;
	IFwD5 *fw = RZGetFramework171();
	if (fw)
		fw->GetService(0xfbc9cd04, 0x7bba0cbd, this);
	return this;
}

struct Triple3D5 { uint32_t a, b, c; };
struct cKeyedCopyD5
{
	cKeyedCopyD5(const Triple3D5 *t);   // 0x00939750 (3B) / 0x009396D8 (3A)
	cKeyedCopyD5 *AssignFrom(const cKeyedCopyD5 *o);   // 0x00939FFC
	virtual bool QueryInterface(uint32_t iid, void **pp);
	char d[0x24];
};
struct cKeyedCopyAD5
{
	cKeyedCopyAD5(const Triple3D5 *t);   // 0x009396D8
	cKeyedCopyAD5 *AssignFrom(const cKeyedCopyAD5 *o);   // 0x00939FFC
	virtual bool QueryInterface(uint32_t iid, void **pp);
	char d[0x24];
};

struct cSubD5
{
	virtual void s0();
	bool CreatePrivateCopy(uint32_t iid, void **pp);
	bool CloneA(uint32_t iid, void **pp);
};

#pragma code_seg(".text$00939D62")
bool cSubD5::CreatePrivateCopy(uint32_t iid, void **pp)
{
	cKeyedCopyD5 *o = new cKeyedCopyD5((const Triple3D5 *)((char *)this + 4));
	o->AssignFrom((const cKeyedCopyD5 *)((char *)this - 0x18));
	return o->QueryInterface(iid, pp);
}

#pragma code_seg(".text$00939FBD")
bool cSubD5::CloneA(uint32_t iid, void **pp)
{
	cKeyedCopyAD5 *o = new cKeyedCopyAD5((const Triple3D5 *)((char *)this + 4));
	o->AssignFrom((const cKeyedCopyAD5 *)((char *)this - 0x18));
	return o->QueryInterface(iid, pp);
}
#pragma code_seg()
