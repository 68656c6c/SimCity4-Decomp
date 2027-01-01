// flags: o1
// Init of cGZWinGen, a cGZWin-derived window class (other names inferred; offsets only).
#include "gzcom.h"
#include "models/RZSysServPtr.h"

class cISvcB { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void *m1c(unsigned id) = 0; };
class cISvcA { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual void m14(void *who, unsigned id) = 0; };
class cIMsgSink {  public:virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0;
	virtual bool m0c(void *who, void *m) = 0;
	virtual bool m10(void *who, unsigned a, unsigned b, unsigned c, unsigned d) = 0;
};
class cISubD8 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
	virtual bool m14(unsigned v);
	virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c(); virtual void s30();
	virtual void m34(unsigned a, void *b);
};
class cIObj74 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0;
    virtual void m74(unsigned v); };
struct MsgQ { unsigned type, a, b, c; };

class WinN
{
public:
	virtual void s0();
	virtual void s4();
	virtual void s8();
	virtual void sc();
	virtual void s10();
	virtual void s14();
	virtual cIObj74 *m18();
	virtual void s1c();
	virtual void s20();
	virtual void s24();
	virtual void s28();
	virtual void s2c();
	virtual void s30();
	virtual void s34();
	virtual void s38();
	virtual void s3c();
	virtual void s40();
	virtual void s44();
	virtual void s48();
	virtual void s4c();
	virtual void s50();
	virtual void s54();
	virtual void s58();
	virtual void s5c();
	virtual void s60();
	virtual void s64();
	virtual void s68();
	virtual void s6c();
	virtual void s70();
	virtual void s74();
	virtual void s78();
	virtual void s7c();
	virtual void s80();
	virtual void s84();
	virtual void s88();
	virtual void s8c();
	virtual void s90();
	virtual void s94();
	virtual void s98();
	virtual void s9c();
	virtual void sa0();
	virtual unsigned ma4();
	virtual unsigned ma8();
	char pad_0x4[0xf8 - 4];
	unsigned f0f8;
	unsigned char f0fc[4];
	char pad_0x100[0x10c - 0x100];
	cIMsgSink *sink;
	bool IsInit99BC31();
	void Init99C2C3();
	void create_title_bar();
	void F999BDD();
	void calc_user_area(unsigned a, unsigned b, void *c);
	void F99BDE4();
	void F999D43();
	bool Init();
};

#pragma code_seg(".text$0099AFA8")
bool WinN::Init()
{
	if (!IsInit99BC31())
	{
		Init99C2C3();
		cRZSysServPtrGame<cISvcB, 0x22C2EB1F, 0xC2C2EB0F> svc;
		if ((cISvcB *)svc && f0f8 == 0)
		{
			void *r = ((cISvcB *)svc)->m1c(0xe2b14588);
			if (r)
				((cISubD8 *)((char *)this + 0xd8))->m34(0, r);
		}
		if (!((cISubD8 *)((char *)this + 0xd8))->m14(0x1000))
			create_title_bar();
		F999BDD();
		calc_user_area(ma4(), ma8(), f0fc);
		cRZSysServPtrGame<cISvcA, 0xC1085722, 0x64063387> sp;
		if ((cISvcA *)sp)
			((cISvcA *)sp)->m14(this, 0xa2bf8ad8);
		m18()->m74(0);
		F99BDE4();
		if (sink)
		{
			MsgQ m;
			m.type = 0xa2bf8ad0;
			m.a = 0;
			m.b = 0;
			m.c = 0;
			if (!sink->m0c(this, &m) && sink && !sink->m10(this, m.type, 0, 0, 0))
				return false;
		}
		F999D43();
	}
	return true;
}
#pragma code_seg()
