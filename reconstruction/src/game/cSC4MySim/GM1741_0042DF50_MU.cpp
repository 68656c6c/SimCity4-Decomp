//@@block 0042DF50
// cSC4MySim::DeleteFromGame
// cSC4MySim (Mac name; clsid 0x4A1DBBBF) methods, first batch.  Layout (from the
// constructor at 0x00429890): cSC4Advisor base (size 0xB8: vtables at +0, +8 cISC4Advisor,
// +0xC, +0x10), cISC4MySim interface base at +0xB8 (vtable 0xA85080; "S" below takes that
// pointer), members from +0xBC up to 0x2B8.  Method names are Mac names where the
// cISC4MySim header order ties them; FnXXXXXX are unidentified members of the full object.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#define F_0042DF50(T, o) (*(T *)((char *)this + (o)))
#define FM(m, T, o) (*(T *)((char *)(m) + (o)))

// --- stand-in interfaces (slot index in the name)
struct VK_0042DF50 : cIGZUnknown { virtual void s03_0042DF50() = 0; virtual void s04_0042DF50() = 0; virtual void s05() = 0; };

struct SB_0042DF50
{
	virtual void pad00_0042DF50() = 0;
	virtual void pad01_0042DF50() = 0;
	virtual void pad02_0042DF50() = 0;
	virtual void pad03_0042DF50() = 0;
	virtual void pad04_0042DF50() = 0;
	virtual void v05_0042DF50() = 0;
	virtual void pad06_0042DF50() = 0;
	virtual bool v07_0042DF50(void *p, int a, int b) = 0;
	virtual void pad08_0042DF50() = 0;
	virtual void pad09_0042DF50() = 0;
	virtual void pad0a_0042DF50() = 0;
	virtual void pad0b_0042DF50() = 0;
	virtual void pad0c_0042DF50() = 0;
	virtual bool v0d_0042DF50(void *p) = 0;
	virtual void pad0e_0042DF50() = 0;
	virtual void pad0f_0042DF50() = 0;
	virtual void pad10_0042DF50() = 0;
	virtual void pad11_0042DF50() = 0;
	virtual void pad12_0042DF50() = 0;
	virtual void pad13_0042DF50() = 0;
	virtual void pad14_0042DF50() = 0;
	virtual void pad15_0042DF50() = 0;
	virtual void pad16_0042DF50() = 0;
	virtual void pad17_0042DF50() = 0;
	virtual void pad18_0042DF50() = 0;
	virtual void pad19_0042DF50() = 0;
	virtual void pad1a_0042DF50() = 0;
	virtual void pad1b_0042DF50() = 0;
	virtual void pad1c_0042DF50() = 0;
	virtual void pad1d_0042DF50() = 0;
	virtual void pad1e_0042DF50() = 0;
	virtual void pad1f_0042DF50() = 0;
	virtual void v20_0042DF50() = 0;
	virtual void pad21_0042DF50() = 0;
	virtual void pad22_0042DF50() = 0;
	virtual void v23_0042DF50() = 0;
	virtual void pad24_0042DF50() = 0;
	virtual void pad25_0042DF50() = 0;
	virtual void pad26_0042DF50() = 0;
	virtual void v27_0042DF50() = 0;
	virtual void pad28_0042DF50() = 0;
	virtual void pad29_0042DF50() = 0;
	virtual void pad2a_0042DF50() = 0;
	virtual void pad2b_0042DF50() = 0;
	virtual void pad2c_0042DF50() = 0;
	virtual void pad2d_0042DF50() = 0;
	virtual void pad2e_0042DF50() = 0;
	virtual void pad2f_0042DF50() = 0;
	virtual void pad30_0042DF50() = 0;
	virtual void pad31_0042DF50() = 0;
	virtual void pad32_0042DF50() = 0;
	virtual void pad33_0042DF50() = 0;
	virtual void pad34_0042DF50() = 0;
	virtual void pad35_0042DF50() = 0;
	virtual void pad36_0042DF50() = 0;
	virtual void pad37_0042DF50() = 0;
	virtual bool v38_0042DF50() = 0;
	virtual void pad39_0042DF50() = 0;
	virtual void pad3a_0042DF50() = 0;
	virtual void pad3b_0042DF50() = 0;
	virtual void pad3c_0042DF50() = 0;
	virtual void pad3d_0042DF50() = 0;
	virtual void pad3e_0042DF50() = 0;
	virtual void pad3f_0042DF50() = 0;
	virtual bool v40_0042DF50() = 0;
	virtual void pad41_0042DF50() = 0;
	virtual void pad42_0042DF50() = 0;
	virtual void pad43_0042DF50() = 0;
	virtual void v44_0042DF50() = 0;
};

struct Rec3c_0042DF50 { char pad_0xad[0x3c]; int m3c; void Fn434670(); };

// command tools created by the MySim (ChangeHouse, ChangeJob_0042DF50, Dispatch)
struct M;

// the full object (this of the cSC4Advisor part)
struct MV_0042DF50
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void pad03_0042DF50();
	virtual void pad04_0042DF50();
	virtual void pad05_0042DF50();
	virtual void pad06_0042DF50();
	virtual void pad07_0042DF50();
	virtual void pad08_0042DF50();
	virtual void pad09_0042DF50();
	virtual void pad0a_0042DF50();
	virtual void pad0b_0042DF50();
	virtual void pad0c_0042DF50();
	virtual void pad0d_0042DF50();
	virtual void pad0e_0042DF50();
	virtual void pad0f_0042DF50();
	virtual int v10_0042DF50();
};

struct M : MV_0042DF50
{
	char pad_0x4[0x2b8 - 4];
	M();
	bool Fn426CE0_0042DF50();
	void Fn426DF0_0042DF50(uint32_t id);
	bool Fn426480_0042DF50();
	bool Fn426BA0();
	void Fn426000_0042DF50();
	bool Fn426580_0042DF50(int a, int b);
	void Fn426FA0_0042DF50();
	void Fn426570_0042DF50(char c);
	int Fn426950_0042DF50();
	void Fn426EA0_0042DF50();
	int Fn426560_0042DF50();
};

// the cISC4MySim part (this = object + 0xB8)
struct S : SB_0042DF50
{
	int GetHomeName_0042DF50();
	int GetJobName_0042DF50();
	int GetJobTitle_0042DF50();
	void HideResidence_0042DF50();
	void SetPylonVisibility_0042DF50(int v);
	void DoNeighborConnectionRemoved_0042DF50(int a, int b);
	bool CreateDispatchTool_0042DF50();
	bool CreateChangeHouseTool_0042DF50();
	bool CreateChangeJobTool_0042DF50();
	void LeaveForWork_0042DF50();
	void ReturnHome_0042DF50();
	bool CanUDriveIt_0042DF50();
	uint32_t GetModelButtonBitmapID_0042DF50(bool pedestrian);
};


class cRZMessage2Standard_0042DF50 : public cIGZUnknown
{
public:
	cRZMessage2Standard_0042DF50();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_0042DF50() const;
	virtual void SetType(uint32_t type);                 // +0x14
};
struct MsgSrv_0042DF50 : cIGZUnknown
{
	virtual void MessageSend(cRZMessage2Standard_0042DF50 *m) = 0;
};

extern MsgSrv_0042DF50 *gMsgSrv_0042DF50;                // 0x00B43CCC

struct MD_0042DF50 : M
{
	bool Fn426480x();
	void Fn42DBF0();
};
struct SD_0042DF50 : S
{
	bool DeleteFromGame();
};

inline bool MD_0042DF50::Fn426480x()
{
	VK_0042DF50 *p = F_0042DF50(VK_0042DF50 *, 0x248);
	if (p)
	{
		p->s05();
		if (F_0042DF50(VK_0042DF50 *, 0x248))
		{
			VK_0042DF50 *q = F_0042DF50(VK_0042DF50 *, 0x248);
			F_0042DF50(VK_0042DF50 *, 0x248) = 0;
			q->Release();
		}
		F_0042DF50(bool, 0x245) = false;
	}
	return true;
}

struct T3_DF50_0042DF50 { int a, b, c; void Clear() { a = 0; b = 0; c = 0; } };
__forceinline void Z3_DF50_0042DF50(char *p) { *(int *)(p + 0x194) = 0; *(int *)(p + 0x198) = 0; *(int *)(p + 0x19c) = 0; }
#pragma code_seg(".text$0042DF50")
bool SD_0042DF50::DeleteFromGame()
{
	F_0042DF50(Rec3c_0042DF50 *, 0x154)->Fn434670();
	MD_0042DF50 *m = (MD_0042DF50 *)((char *)this - 0xb8);
	m->Fn426480x();
	F_0042DF50(T3_DF50_0042DF50, 0x194).Clear();
	F_0042DF50(T3_DF50_0042DF50, 0x1a0).Clear();
	m->Fn426BA0();
	F_0042DF50(int, 8) = 0;
	v23_0042DF50();
	m->Fn42DBF0();
	cRZMessage2Standard_0042DF50 *msg = new cRZMessage2Standard_0042DF50;
	if (msg)
		msg->AddRef();
	msg->SetType(0xAA25827C);
	gMsgSrv_0042DF50->MessageSend(msg);
	msg->Release();
	return true;
}
#pragma code_seg()








