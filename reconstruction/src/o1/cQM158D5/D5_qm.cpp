// flags: o1
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5 { virtual void V0(); std::string s; uint32_t rc; sStrCD5(const char *p); };

// MATCH 0092E714 cQM158 ctor
// MATCH 0092E298 cQM158 dtor
// MATCH 00939EA4 cSndMgr ctor
struct SvcAD5 { virtual void a0(); virtual void a1(); virtual void a2(); };
struct SvcBD5 { virtual void b0(); virtual void b1(); };
struct SysSvcD5 : public SvcAD5, public SvcBD5
{
	SysSvcD5(uint32_t iid, int n);   // 0x0091DE0F
	~SysSvcD5();                      // 0x0091DD53
	char d[0x14];
};
struct cSInitD5
{
	cSInitD5();                       // 0x00930B91
	void Init();                      // 0x00930B91 (same code, called by name)
	virtual ~cSInitD5();              // 0x00930B02
	uint32_t d;
};
struct tHoleSetD5
{
	tHoleSetD5();                     // 0x0092E6C9
	void Init();                      // 0x0092E6C9 (same code)
	~tHoleSetD5();                    // 0x0092E103
	uint32_t d[3];
};
struct IfD5 { virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4(); };

struct cQM158D5 : public IfD5, public SysSvcD5
{
	cQM158D5();
	virtual ~cQM158D5();
	void *p20;
	cSInitD5 init24;    // +0x24
	tHoleSetD5 set2c;   // +0x2c
};

#pragma code_seg(".text$0092E298")
cQM158D5::~cQM158D5()
{
}


#pragma code_seg()
