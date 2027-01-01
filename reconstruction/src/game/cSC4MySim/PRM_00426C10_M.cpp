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

struct Rec3c { char unknown_0x00[0x3c]; int m3c; void Fn434670(); };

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
	bool MoveOut();
	void RemoveHomeSound();
	bool Fn426580(int a, int b);
	void LeaveCity();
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


#include <list>
#include <vector>
#include <map>
#include <math.h>

struct SubjI : cIGZUnknown
{
	virtual void pad03() = 0;
	virtual void pad04() = 0;
	virtual void pad05() = 0;
	virtual void pad06() = 0;
	virtual void s07(cIGZUnknown *o) = 0;
	virtual void pad08() = 0;
	virtual void pad09() = 0;
	virtual void s0a(int v) = 0;
};

struct AdvI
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
	virtual bool PushEvent(uint32_t guid, SubjI *s) = 0;
	virtual bool CommandWouldTrigger(uint32_t id) = 0;
};

struct OccI : cIGZUnknown
{
	virtual int s03() = 0;
};

struct VOcc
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
	virtual int s29() = 0;
};

inline float Dist2D(float x1, float y1, float x2, float y2)
{
	float dx = x1 - x2;
	float dy = y1 - y2;
	float s = dx * dx; s += dy * dy; return (float)sqrt(s);
}

struct SC : S
{
	bool GetCurrentScreenLocationXY(int *x, int *y);
	void DoBuildingAdded(OccI *occ);
	void DoFireAdded(float x, float y);
	void DoPipeBurst(float x, float y);
	void DoTornado(float x, float y);
	bool ChangeResidence(OccI *occ);
	int DistanceToClosest(uint32_t type);
	void DoBuildingRemoved(void *occ, int reason);
};

#pragma code_seg(".text$00426C10")
bool SC::ChangeResidence(OccI *occ)
{
    cRZAutoRefCount<OccI> old(F(OccI *, 0xc));
    if (!(v07(occ, 0, 0)))
    {
        return false;
    }
    M *m = (M *)((char *)this - 0xb8);
    m->MoveOut();
    v0d(occ);
    if (((AdvI *)((char *)this - 0xb0))->CommandWouldTrigger(0x6A47E79B))
    {
        m->MoveOut();
        v0d(old);
    }
    if (F(bool, 0x90))
    {
        v20();
    }
    FM(m, int, 0x150) = FM(m, Rec3c *, 0x20c)->m3c;
    if (F(OccI *, 0xc) != old.p)
    {
        if (F(VOcc *, 0x24))
        {
            F(int, 0x54) = F(VOcc *, 0x24)->s29();
        }
        F(int, 8) = 1;
        return true;
    }
    return false;
}
#pragma code_seg()
