//@@block 00428590
// cSC4MySim, second batch: event pushes, ChangeResidence_0042C940, simulate_balloons_0042C940, DistanceToClosest_0042C940.
// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#define F_0042C940(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// --- stand-in interfaces (slot index in the name)
struct SB_0042C940
{
	virtual void pad00_0042C940() = 0;
	virtual void pad01_0042C940() = 0;
	virtual void pad02_0042C940() = 0;
	virtual void pad03_0042C940() = 0;
	virtual void pad04_0042C940() = 0;
	virtual void v05_0042C940() = 0;
	virtual void pad06_0042C940() = 0;
	virtual bool v07_0042C940(void *p, int a, int b) = 0;
	virtual void pad08_0042C940() = 0;
	virtual void pad09_0042C940() = 0;
	virtual void pad0a_0042C940() = 0;
	virtual void pad0b_0042C940() = 0;
	virtual void pad0c_0042C940() = 0;
	virtual bool v0d_0042C940(void *p) = 0;
	virtual void pad0e_0042C940() = 0;
	virtual void pad0f_0042C940() = 0;
	virtual void pad10_0042C940() = 0;
	virtual void pad11_0042C940() = 0;
	virtual void pad12_0042C940() = 0;
	virtual void pad13_0042C940() = 0;
	virtual void pad14_0042C940() = 0;
	virtual void pad15_0042C940() = 0;
	virtual void pad16_0042C940() = 0;
	virtual void pad17_0042C940() = 0;
	virtual void pad18_0042C940() = 0;
	virtual void pad19_0042C940() = 0;
	virtual void pad1a_0042C940() = 0;
	virtual void pad1b_0042C940() = 0;
	virtual void pad1c_0042C940() = 0;
	virtual void pad1d_0042C940() = 0;
	virtual void pad1e_0042C940() = 0;
	virtual void pad1f_0042C940() = 0;
	virtual void v20_0042C940() = 0;
	virtual void pad21_0042C940() = 0;
	virtual void pad22_0042C940() = 0;
	virtual void v23_0042C940() = 0;
	virtual void pad24_0042C940() = 0;
	virtual void pad25_0042C940() = 0;
	virtual void pad26_0042C940() = 0;
	virtual void v27_0042C940() = 0;
	virtual void pad28_0042C940() = 0;
	virtual void pad29_0042C940() = 0;
	virtual void pad2a_0042C940() = 0;
	virtual void pad2b_0042C940() = 0;
	virtual void pad2c_0042C940() = 0;
	virtual void pad2d_0042C940() = 0;
	virtual void pad2e_0042C940() = 0;
	virtual void pad2f_0042C940() = 0;
	virtual void pad30_0042C940() = 0;
	virtual void pad31_0042C940() = 0;
	virtual void pad32_0042C940() = 0;
	virtual void pad33_0042C940() = 0;
	virtual void pad34_0042C940() = 0;
	virtual void pad35_0042C940() = 0;
	virtual void pad36_0042C940() = 0;
	virtual void pad37_0042C940() = 0;
	virtual bool v38_0042C940() = 0;
	virtual void pad39_0042C940() = 0;
	virtual void pad3a_0042C940() = 0;
	virtual void pad3b_0042C940() = 0;
	virtual void pad3c_0042C940() = 0;
	virtual void pad3d_0042C940() = 0;
	virtual void pad3e_0042C940() = 0;
	virtual void pad3f_0042C940() = 0;
	virtual bool v40_0042C940() = 0;
	virtual void pad41_0042C940() = 0;
	virtual void pad42_0042C940() = 0;
	virtual void pad43_0042C940() = 0;
	virtual void v44_0042C940() = 0;
};

// command tools created by the MySim (ChangeHouse, ChangeJob_0042C940, Dispatch)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV_0042C940
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03_0042C940();
	virtual void pad04_0042C940();
	virtual void pad05_0042C940();
	virtual void pad06_0042C940();
	virtual void pad07_0042C940();
	virtual void pad08_0042C940();
	virtual void pad09_0042C940();
	virtual void pad0a_0042C940();
	virtual void pad0b_0042C940();
	virtual void pad0c_0042C940();
	virtual void pad0d_0042C940();
	virtual void pad0e_0042C940();
	virtual void pad0f_0042C940();
	virtual int v10_0042C940();
};

struct M : MV_0042C940
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0_0042C940();
	void Fn426DF0_0042C940(uint32_t id);
	bool Fn426480_0042C940();
	bool Fn426BA0();
	void Fn426000_0042C940();
	bool Fn426580_0042C940(int a, int b);
	void Fn426FA0_0042C940();
	void Fn426570_0042C940(char c);
	int Fn426950_0042C940();
	void Fn426EA0_0042C940();
	int Fn426560_0042C940();
};

// the cISC4MySim part (this = object + 0xB8)
struct S : SB_0042C940
{
	int GetHomeName_0042C940();
	int GetJobName_0042C940();
	int GetJobTitle_0042C940();
	void HideResidence_0042C940();
	void SetPylonVisibility_0042C940(int v);
	void DoNeighborConnectionRemoved_0042C940(int a, int b);
	bool CreateDispatchTool_0042C940();
	bool CreateChangeHouseTool_0042C940();
	bool CreateChangeJobTool_0042C940();
	void LeaveForWork_0042C940();
	void ReturnHome_0042C940();
	bool CanUDriveIt_0042C940();
	uint32_t GetModelButtonBitmapID_0042C940(bool pedestrian);
};


#include <list>
#include <vector>
#include <map>
#include <math.h>

struct SubjI_0042C940 : cIGZUnknown
{
	virtual void pad03_0042C940() = 0;
	virtual void pad04_0042C940() = 0;
	virtual void pad05_0042C940() = 0;
	virtual void pad06_0042C940() = 0;
	virtual void s07_0042C940(cIGZUnknown *o) = 0;
	virtual void pad08_0042C940() = 0;
	virtual void pad09_0042C940() = 0;
	virtual void s0a_0042C940(int v) = 0;
};

struct AdvI_0042C940
{
	virtual void pad00_0042C940() = 0;
	virtual void pad01_0042C940() = 0;
	virtual void pad02_0042C940() = 0;
	virtual void pad03_0042C940() = 0;
	virtual void pad04_0042C940() = 0;
	virtual void pad05_0042C940() = 0;
	virtual void pad06_0042C940() = 0;
	virtual void pad07_0042C940() = 0;
	virtual void pad08_0042C940() = 0;
	virtual void pad09_0042C940() = 0;
	virtual void pad0a_0042C940() = 0;
	virtual void pad0b_0042C940() = 0;
	virtual void pad0c_0042C940() = 0;
	virtual void pad0d_0042C940() = 0;
	virtual void pad0e_0042C940() = 0;
	virtual void pad0f_0042C940() = 0;
	virtual void pad10_0042C940() = 0;
	virtual void pad11_0042C940() = 0;
	virtual bool PushEvent(uint32_t guid, SubjI_0042C940 *s) = 0;
	virtual bool CommandWouldTrigger_0042C940(uint32_t id) = 0;
};

struct OccI_0042C940 : cIGZUnknown
{
	virtual int s03_0042C940() = 0;
};

inline float Dist2D_0042C940(float x1, float y1, float x2, float y2)
{
	float dx = x1 - x2;
	float dy = y1 - y2;
	float s = dx * dx; s += dy * dy; return (float)sqrt(s);
}

struct MB_0042C940 : M
{
	void Fn4276E0_0042C940(int which, int idx);
	void simulate_balloons_0042C940(bool all);
	int Fn424B80_0042C940(int a);
	void Fn42AA40();
	void Fn42C050();
};

struct SC_0042C940 : S
{
	bool GetCurrentScreenLocationXY_0042C940(int *x, int *y);
	void DoBuildingAdded_0042C940(OccI_0042C940 *occ);
	void DoFireAdded_0042C940(float x, float y);
	void DoPipeBurst_0042C940(float x, float y);
	void DoTornado_0042C940(float x, float y);
	bool ChangeResidence_0042C940(OccI_0042C940 *occ);
	int DistanceToClosest_0042C940(uint32_t type);
	void DoBuildingRemoved(void *occ, int reason);
};

#pragma code_seg(".text$0042C940")
void SC_0042C940::DoBuildingRemoved(void *occ, int reason)
{
    if (F_0042C940(int, 8))
    {
        if (F_0042C940(void *, 0xc) && F_0042C940(void *, 0xc) == occ)
        {
            if (reason)
            {
                {
                    MB_0042C940 *m = (MB_0042C940 *)((char *)this - 0xb8);
                    F_0042C940(int, 0xa4) = reason;
                    m->Fn42AA40();
                    ((AdvI_0042C940 *)((char *)this - 0xb0))->PushEvent(0xAA4D2D64, 0);
                    m->Fn426BA0();
                }
                return;
            }
            ((AdvI_0042C940 *)((char *)this - 0xb0))->PushEvent(0xAA48F5C1, 0);
            v05_0042C940();
            return;
        }
        if (F_0042C940(void *, 0x28) && F_0042C940(void *, 0x28) == occ)
        {
            if (reason)
            {
                F_0042C940(int, 0xa4) = reason;
                ((MB_0042C940 *)((char *)this - 0xb8))->Fn42AA40();
                ((AdvI_0042C940 *)((char *)this - 0xb0))->PushEvent(0xAA4D2D65, 0);
            }
            else
            {
                ((AdvI_0042C940 *)((char *)this - 0xb0))->PushEvent(0xCA48F879, 0);
            }
            ((MB_0042C940 *)((char *)this - 0xb8))->Fn42C050();
        }
    }
}
#pragma code_seg()
