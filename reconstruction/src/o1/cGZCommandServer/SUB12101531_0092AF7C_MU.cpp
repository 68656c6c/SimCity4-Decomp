// flags: o1
// NM 0092AF7C: orig 89 B, ours 89 B; store/lea scheduling
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"

struct SvcAD5_0092AF7C { virtual void a0_0092AF7C(); virtual void a1_0092AF7C(); virtual void a2(); };
struct SvcBD5_0092AF7C { virtual void b0_0092AF7C(); virtual void b1_0092AF7C(); };
struct SysSvcD5_0092AF7C : public SvcAD5_0092AF7C, public SvcBD5_0092AF7C
{
	SysSvcD5_0092AF7C(uint32_t iid, int n);   // 0x0091DE0F
	char d[0x14];
};
struct IfD5_0092AF7C { virtual void i0_0092AF7C() = 0; virtual void i1() = 0; virtual void i2() = 0; virtual void i3_0092AF7C() = 0; virtual void i4_0092AF7C() = 0; };

struct cCellC_0092AF7C { cCellC_0092AF7C(); uint32_t d[3]; };
struct cSetC_0092AF7C { cSetC_0092AF7C(); uint32_t d[3]; };
struct P2_0092AF7C { P2_0092AF7C():a(0),b(0){} uint32_t a,b; };
struct cSparseSvcD5_0092AF7C : public IfD5_0092AF7C, public SysSvcD5_0092AF7C
{
	cSparseSvcD5_0092AF7C();
	virtual void i0_0092AF7C(); virtual void i1(); virtual void i2(); virtual void i3_0092AF7C(); virtual void i4_0092AF7C();
	virtual void a0_0092AF7C(); virtual void a1_0092AF7C(); virtual void a2(); virtual void b0_0092AF7C(); virtual void b1_0092AF7C();
	uint32_t f20;
	cCellC_0092AF7C cells;      // +0x24
	P2_0092AF7C p; uint32_t f38;
	cSetC_0092AF7C set3c;
	bool b48;
};

#pragma code_seg(".text$0092AF7C")
cSparseSvcD5_0092AF7C::cSparseSvcD5_0092AF7C() : SysSvcD5_0092AF7C(0xeb903a32, 0xfff0bdc0)
, f20(0), f38(0), b48(false)
{
}
#pragma code_seg()
// submitted: e1-b; model claude-fable-5-2
