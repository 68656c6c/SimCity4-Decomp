//@@block 00428590
// cSC4MySim, second batch: event pushes, ChangeResidence, simulate_balloons, DistanceToClosest.
// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#define F(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// --- stand-in interfaces (slot index in the name)
struct SB
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void v05() = 0;
	virtual void pad06() = 0;
	virtual bool v07(void *p, int a, int b) = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual bool v0d(void *p) = 0;
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad1a() = 0;
	virtual void pad1b() = 0;
	virtual void pad1c() = 0;
	virtual void pad1d() = 0;
	virtual void pad1e() = 0;
	virtual void pad1f() = 0;
	virtual void v20() = 0;
	virtual void pad21() = 0;
	virtual void pad22() = 0;
	virtual void v23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void v27() = 0;
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual void pad2a() = 0;
	virtual void pad2b() = 0;
	virtual void pad2c() = 0;
	virtual void pad2d() = 0;
	virtual void pad2e() = 0;
	virtual void pad2f() = 0;
	virtual void pad30() = 0;
	virtual void pad31() = 0;
	virtual void pad32() = 0;
	virtual void pad33() = 0;
	virtual void pad34() = 0;
	virtual void pad35() = 0;
	virtual void pad36() = 0;
	virtual void pad37() = 0;
	virtual bool v38() = 0;
	virtual void pad39() = 0;
	virtual void pad3a() = 0;
	virtual void pad3b() = 0;
	virtual void pad3c() = 0;
	virtual void pad3d() = 0;
	virtual void pad3e() = 0;
	virtual void pad3f() = 0;
	virtual bool v40() = 0;
	virtual void pad41() = 0;
	virtual void pad42() = 0;
	virtual void pad43() = 0;
	virtual void v44() = 0;
};

// command tools created by the MySim (ChangeHouse, ChangeJob, Dispatch)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03();
	virtual void pad04();
	virtual void pad05();
	virtual void pad06();
	virtual void pad07();
	virtual void pad08();
	virtual void pad09();
	virtual void pad0a();
	virtual void pad0b();
	virtual void pad0c();
	virtual void pad0d();
	virtual void pad0e();
	virtual void pad0f();
	virtual int v10();
};

struct M : MV
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0();
	void Fn426DF0(uint32_t id);
	bool Fn426480();
	bool Fn426BA0();
	void Fn426000();
	bool Fn426580(int a, int b);
	void Fn426FA0();
	void Fn426570(char c);
	int Fn426950();
	void Fn426EA0();
	int Fn426560();
};

#include <list>
#include <vector>
#include <map>
#include <math.h>

struct BX
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void pad07() = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual void pad0c() = 0;
	virtual void pad0d() = 0;
	virtual void s0e(int a, int b) = 0;
	virtual bool s0f(int a) = 0;
	virtual int s10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void s18(int a) = 0;
};

struct BObj
{
	virtual void pad00() = 0;
	virtual void pad01() = 0;
	virtual void pad02() = 0;
	virtual void pad03() = 0;
	virtual BX *s04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void pad07() = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void pad0a() = 0;
	virtual void pad0b() = 0;
	virtual bool s0c() = 0;
	virtual void s0d(int a, int b) = 0;
	virtual bool s0e(int a) = 0;
};

struct BRec
{
	BObj *p;
	int b;
	int c;
};
extern const float gBalloonFraction;   // 0x00A84FF8
extern const float gFloatMax;          // 0x00A81228

inline float Dist2D(float x1, float y1, float x2, float y2)
{
	float dx = x1 - x2;
	float dy = y1 - y2;
	float s = dx * dx; s += dy * dy; return (float)sqrt(s);
}

struct MB : M
{
	void Fn4276E0(int which, int idx);
	void simulate_balloons(bool all);
	int Fn424B80(int a);
	void Fn42AA40();
	void Fn42C050();
};

#pragma code_seg(".text$00428590")
void MB::simulate_balloons(bool all)
{
	if (F(bool, 0x210))
	{
		int n = F(std::vector<BRec>, 0x214).size();
		if (n)
		{
			int count = (int)(n * gBalloonFraction + gFloatMax);
			if (all)
				count = n;
			((SB *)((char *)this + 0xb8))->v44();
			if (count)
			{
				for (int i = count; i; --i)
				{
					if (F(int, 0x234) >= n)
						F(int, 0x234) = 0;
					BRec *r = &F(std::vector<BRec>, 0x214)[F(int, 0x234)];
					BX *x = r->p->s04();
					if (!r->p->s0e(1) && !x->s0f(0x40))
					{
						if (r->b <= F(int, 0x5c) || all)
						{
							if (r->p->s0c())
								Fn4276E0(2, F(int, 0x234));
							else
								r->b = r->p->s04()->s10() + F(int, 0x5c);
						}
					}
					F(int, 0x234)++;
				}
			}
		}
	}
}
#pragma code_seg()




