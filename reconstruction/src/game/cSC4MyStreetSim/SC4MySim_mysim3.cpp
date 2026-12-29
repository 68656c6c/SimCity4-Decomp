// cSC4MyStreetSim (Mac name; clsid 0x0BF606A5): overrides of the MySim family at 0x43D0F0-0x43DFA0.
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

struct IMSS
{
	virtual void pad00();
	virtual void pad01();
	virtual void p2();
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

// cSC4MyStreetSim: derives from the full MySim object, adds the cISC4MyStreetSim-like
// interface at +0x2B8 (vtable 0xA85D20), total size 0x2C8; constructor at 0x0043D5F0.
struct MSS : M, IMSS
{
	char padMSS[0x2c8 - 0x2bc];
	MSS();
	bool QueryInterface(uint32_t iid, void **out);
	void simulate_day();
	void simulate_day_events();
	void simulate_month();
	void HideLocation();
	void Fn428590(int a);
	void Fn4286C0();
	void Fn42DDF0();
};

struct OStrmI : cIGZUnknown
{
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
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual bool GetError() = 0;
};

struct IStrmI : cIGZUnknown
{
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
	virtual void pad0e() = 0;
	virtual void pad0f() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual bool GetError() = 0;
};

struct VChild : cIGZUnknown
{
	virtual void s03(cIGZUnknown *p) = 0;
};


// +0xC subobject of the MyStreetSim: cIGZSerializable
struct SS
{
	bool BaseWrite(OStrmI *out);
	bool BaseRead(IStrmI *in);
	bool Write(OStrmI *out);
	bool Read(IStrmI *in);
};

#pragma code_seg(".text$0043D0F0")
bool MSS::QueryInterface(uint32_t iid, void **out)
{
	*out = 0;
	if (iid != 0xBF6069F)
	{
		if (iid != 0xBF61276)
			return M::QueryInterface(iid, out);
		*out = static_cast<IMSS *>(this);
		AddRef();
		return true;
	}
	*out = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$0043D1B0")
bool SS::Write(OStrmI *out)
{
	BaseWrite(out);
	return !out->GetError();
}

#pragma code_seg(".text$0043D1D0")
bool SS::Read(IStrmI *in)
{
	BaseRead(in);
	return !in->GetError();
}

#pragma code_seg(".text$0043D220")
uint32_t MSS_GetGZCLSID()
{
	return 0xBF606A5;
}

#pragma code_seg(".text$0043D330")
void MSS::simulate_day()
{
	if (F(int, 0xf8))
	{
		((SB *)((char *)this + 0xb8))->v44();
		Fn428590(0);
	}
}

#pragma code_seg(".text$0043D360")
void MSS::simulate_day_events()
{
	if (F(int, 0xf8))
	{
		((SB *)((char *)this + 0xb8))->v44();
		Fn4286C0();
	}
}

#pragma code_seg(".text$0043D390")
void MSS::simulate_month()
{
	if (F(int, 0xf8))
		Fn42DDF0();
}

#pragma code_seg(".text$0043D4F0")
void MSS::HideLocation()
{
	cRZAutoRefCount<VChild> p(F(VChild *, 0x40));
	if (p)
		((VChild *)((char *)this + 0x200))->s03(p);
}

#pragma code_seg(".text$0043DFA0")
void *CreateMyStreetSim()
{
	MSS *m = new MSS;
	return m ? static_cast<IMSS *>(m) : 0;
}
#pragma code_seg()
