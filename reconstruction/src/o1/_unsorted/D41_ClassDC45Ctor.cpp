// flags: o1
// NM 009358EC: orig 101 B, ours 101 B; vptr store scheduling
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5 { virtual void V0(); std::string s; uint32_t rc; sStrCD5(const char *p); };

struct cRefHD5p
{
	cRefHD5p() : p(0) {}
	void *p;
	cRefHD5p &Assign(void *np);   // 0x005447B0
};
struct cVecIntD5 { cVecIntD5 &Init(const char &a); uint32_t d[1]; };   // 0x004F5A00
struct cResManPtrD5
{
	cResManPtrD5();    // 0x004496C0
	~cResManPtrD5();   // 0x004495C0
	void *p;
};
struct Base0D5 { virtual void a0(); virtual void a1(); };
struct Base1D5 { Base1D5() {} virtual void b0(); };
struct Base2D5 { Base2D5() { uint32_t *p = &f; *p = 0; } virtual void c0(); uint32_t f; };

struct cClassDC45D5 : public Base0D5, public Base1D5, public Base2D5
{
	cClassDC45D5();
	virtual void a0();
	virtual void a1();
	virtual void b0();
	virtual void c0();
	cRefHD5p ref10;
	cVecIntD5 vec14;
	uint32_t f18;
};

#pragma code_seg(".text$009358EC")
cClassDC45D5::cClassDC45D5()
{
	char a;
	vec14.Init(a);
	f18 = 0;
	cResManPtrD5 rm;
	ref10.Assign(rm.p);
}
#pragma code_seg()


