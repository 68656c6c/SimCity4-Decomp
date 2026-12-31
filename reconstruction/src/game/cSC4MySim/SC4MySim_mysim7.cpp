// cSC4MySim state helpers and cSC4MySimAgentSimulator (clsid 0x29E37DEC) small methods.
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

struct Rec3c { char unknown_0x00[0x3c]; int m3c; void Fn434670(); };

// command tools created by the MySim (ChangeHouse, ChangeJob, Dispatch)
struct M;

void __cdecl Fn424FE0();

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

// the cISC4MySim part (this = object + 0xB8)
struct S : SB
{
	int GetHomeName();
	int GetJobName();
	int GetJobTitle();
	void HideResidence();
	void SetPylonVisibility(int v);
	void DoNeighborConnectionRemoved(int a, int b);
	bool CreateDispatchTool();
	bool CreateChangeHouseTool();
	bool CreateChangeJobTool();
	void LeaveForWork();
	void ReturnHome();
	bool CanUDriveIt();
	uint32_t GetModelButtonBitmapID(bool pedestrian);
};


struct GX2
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
	virtual void pad20() = 0;
	virtual void pad21() = 0;
	virtual void pad22() = 0;
	virtual void pad23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void pad27() = 0;
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual bool s2a(int a) = 0;
};

extern GX2 *gGX2;               // 0x00B43DA4
struct OStrmW : cIGZUnknown
{
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual bool SetUint16(int v) = 0;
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

struct MQ : M
{
	void Fn42C050();
	void Fn42CA30();
	void Fn42CA60();
	void Fn42CAD0();
	void Fn42AA40();
	void StartGhostEffect();
	void Fn429D90();
	M *DeletingDtor(uint32_t flags);
};

struct SQ : S
{
	void DoBuildingChanged(void *occ);
};

// cSC4MySimAgentSimulator: three interface bases at +0, +4, +8
struct AB0 { virtual void a0() = 0; virtual void AddRef() = 0; };
struct AB1 { virtual void a1() = 0; };
struct AB2 { virtual void a2() = 0; };
struct AgentSim : AB0, AB1, AB2
{
	virtual void a0() {}
	virtual void AddRef();
	bool QueryInterface(uint32_t iid, void **out);
	bool Write(OStrmW *out);
	int Fn42E410();
};

#pragma code_seg(".text$0042AA20")
M *MQ::DeletingDtor(uint32_t flags)
{
	Fn429D90();
	if (flags & 1)
		delete (void *)this;
	return this;
}

#pragma code_seg(".text$0042C020")
void SQ::DoBuildingChanged(void *occ)
{
	if (F(int, 8))
	{
		if (occ == F(void *, 0xc) || occ == F(void *, 0x28))
			((MQ *)((char *)this - 0xb8))->Fn42AA40();
	}
}

#pragma code_seg(".text$0042C050")
void MQ::Fn42C050()
{
	if (F(int, 0xc0))
	{
		if (F(int, 0xe0))
		{
			((SB *)((char *)this + 0xb8))->v27();
			F(cRZAutoRefCount<cIGZUnknown>, 0xe0) = 0;
		}
		else if (F(int, 0xe4))
		{
			F(cRZAutoRefCount<cIGZUnknown>, 0xe4) = 0;
			F(int, 0xe8) = 0;
			F(int, 0xec) = 0;
		}
		if (F(int, 0xc0) != 5)
			F(int, 0xc0) = 2;
		Fn42AA40();
	}
}

#pragma code_seg(".text$0042CA30")
void MQ::Fn42CA30()
{
	if (F(int, 0xc0))
	{
		Fn42C050();
		F(bool, 0x158) = true;
		F(int, 0x150) = F(Rec3c *, 0x20c)->m3c;
	}
}

#pragma code_seg(".text$0042CA60")
void MQ::Fn42CA60()
{
	if (F(int, 0xc0))
	{
		F(unsigned short, 0x110)++;
		F(bool, 0x158) = false;
		F(cRZAutoRefCount<cIGZUnknown>, 0x178) = 0;
		F(bool, 0x128) = gGX2->s2a(F(int, 0x10c));
		Fn42C050();
		StartGhostEffect();
		Fn424FE0();
	}
}

#pragma code_seg(".text$0042CAD0")
void MQ::Fn42CAD0()
{
	if (F(int, 0xc0))
	{
		int v = F(int, 0x10c);
		if (v < 3)
		{
			F(int, 0x10c) = v + 1;
			Fn42C050();
			((SB *)((char *)this + 0xb8))->v05();
		}
	}
}

#pragma code_seg(".text$0042E300")
uint32_t AgentSim_GetGZCLSID()
{
	return 0x29E37DEC;
}

#pragma code_seg(".text$0042E310")
bool AgentSim::QueryInterface(uint32_t iid, void **out)
{
	*out = 0;
	switch (iid)
	{
	case 1:
		*out = static_cast<AB0 *>(this);
		AddRef();
		return true;
	case 0x452294AA:
		*out = static_cast<AB1 *>(this);
		AddRef();
		return true;
	case 0xA9E37EBB:
		*out = static_cast<AB0 *>(this);
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*out = static_cast<AB2 *>(this);
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$0042E440")
bool AgentSim::Write(OStrmW *out)
{
	out->SetUint16(1);
	return !out->GetError();
}
#pragma code_seg()
