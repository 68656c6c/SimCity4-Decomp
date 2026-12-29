// flags: o1
// MATCH 0092E298: orig 51 B, ours 51 B; byte-identical
// NM 0092E714: orig 73 B, ours 73 B; vptr store/p20 order
// NM 009397F8: orig 401 B, ours 404 B; cSndMgr dtor
// NM 00939EA4: orig 253 B, ours 253 B; one lea scheduled differently
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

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
struct IfD5 { virtual void i0() = 0; virtual void i1() = 0; virtual void i2() = 0; virtual void i3() = 0; virtual void i4() = 0; };

struct LockHolderD5
{
	void *p20;          // +0x20
	cSInitD5 init24;    // +0x24
	LockHolderD5() : p20(&init24) {}
};
struct cQM158D5 : public IfD5, public SysSvcD5, public LockHolderD5
{
	cQM158D5();
	virtual ~cQM158D5();
	tHoleSetD5 set2c;   // +0x2c
};


#pragma code_seg(".text$0092E714")
cQM158D5::cQM158D5() : SysSvcD5(0x64fa8434, 0x4c4b40)
{
}

#pragma code_seg()
