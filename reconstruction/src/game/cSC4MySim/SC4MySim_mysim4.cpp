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

struct MB : M
{
	bool Fn427490(int which, int arg);
	void Fn427690();
	void Fn4276E0(int which, int idx);
	void simulate_balloons(bool all);
	BObj *Fn427540(int which);
};
struct cObj431 { void Refresh100(); };
struct SB2 : S
{
	BObj *GetNextBalloonAdvice();
	BObj *GetNextBalloonEventAdvice();
	void HideLocation();
};

#pragma code_seg(".text$00427490")
bool MB::Fn427490(int which, int arg)
{
	std::list<int> &l = (which == 1) ? F(std::list<int>, 0x230) : F(std::list<int>, 0x22c);
	int idx;
	if (l.empty() || (idx = l.front()) < 0 || (unsigned)idx >= F(std::vector<BRec>, 0x214).size())
		return false;
	BRec *r = &F(std::vector<BRec>, 0x214)[idx];
	if (!r->p->s0e(arg))
		return false;
	r->b = r->p->s04()->s10() + F(int, 0x5c);
	r->p->s0d(7, 0);
	l.pop_front();
	return true;
}

#pragma code_seg(".text$004275E0")
BObj *SB2::GetNextBalloonAdvice()
{
	return ((MB *)((char *)this - 0xb8))->Fn427540(2);
}

#pragma code_seg(".text$004275F0")
BObj *SB2::GetNextBalloonEventAdvice()
{
	return ((MB *)((char *)this - 0xb8))->Fn427540(1);
}

#pragma code_seg(".text$00427690")
void MB::Fn427690()
{
	int n = 1000;
	do
	{
		if (!Fn427490(1, 0xffff))
			break;
	} while (--n);
	n = 1000;
	do
	{
		if (!Fn427490(2, 0xffff))
			break;
	} while (--n);
}
#pragma code_seg(".text$004276E0")
void MB::Fn4276E0(int which, int idx)
{
	std::list<int> &l = (which == 1) ? F(std::list<int>, 0x230) : F(std::list<int>, 0x22c);
	if (F(bool, 0x210))
	{
		if (idx >= 0 && (unsigned)idx < F(std::vector<BRec>, 0x214).size())
		{
			BRec *r = &F(std::vector<BRec>, 0x214)[idx];
			r->c = F(int, 0x200);
			r->b = 0;
			r->p->s0d(1, 1);
			l.push_back(idx);
		}
	}
}

#pragma code_seg(".text$004288D0")
void SB2::HideLocation()
{
	F(cObj431 *, 0x154)->Refresh100();
	((MB *)((char *)this - 0xb8))->Fn427690();
	F(bool, 0x158) = false;
}
#pragma code_seg()
