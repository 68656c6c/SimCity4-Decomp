// cSC4MySimWinProc_007721A0::DoMessage(cIGZMessage2_007721A0 *): the message target half of the My Sim window.
typedef unsigned int uint32_t;
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZWin;
struct cGZMessage
{
	cGZMessage(uint32_t t, uint32_t d1, uint32_t d2, uint32_t d3) : type(t), data1(d1), data2(d2), data3(d3) {}

	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

class cIGZMessage2_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_007721A0();
	virtual uint32_t GetType();   // 0x10
};
class cIGZMessage2Standard_007721A0 : public cIGZMessage2_007721A0
{
public:
	virtual void vfn_0x14_007721A0(); virtual void vfn_0x18_007721A0(); virtual void vfn_0x1c_007721A0();
	virtual void vfn_0x20_007721A0(); virtual void vfn_0x24_007721A0(); virtual void vfn_0x28_007721A0(); virtual void vfn_0x2c_007721A0();
	virtual void vfn_0x30_007721A0(); virtual void vfn_0x34_007721A0(); virtual void vfn_0x38_007721A0(); virtual void vfn_0x3c_007721A0();
	virtual void vfn_0x40_007721A0(); virtual void vfn_0x44_007721A0(); virtual void vfn_0x48_007721A0(); virtual void vfn_0x4c_007721A0();
	virtual void vfn_0x50_007721A0(); virtual void vfn_0x54_007721A0(); virtual void vfn_0x58_007721A0(); virtual void vfn_0x5c_007721A0();
	virtual void vfn_0x60_007721A0(); virtual void vfn_0x64_007721A0(); virtual void vfn_0x68_007721A0(); virtual void vfn_0x6c_007721A0();
	virtual void vfn_0x70_007721A0(); virtual void vfn_0x74_007721A0(); virtual void vfn_0x78_007721A0(); virtual void vfn_0x7c_007721A0();
	virtual cIGZUnknown *GetIGZUnknown();   // 0x80
};

class cISC4Advice_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_007721A0();
	virtual void vfn_0x10_007721A0(); virtual void vfn_0x14_007721A0(); virtual void vfn_0x18_007721A0(); virtual void vfn_0x1c_007721A0();
	virtual void vfn_0x20_007721A0(); virtual void vfn_0x24_007721A0(); virtual void vfn_0x28_007721A0();
	virtual uint32_t GetAdvisorID();   // 0x2c
};
class cISC4Advisor_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_007721A0(); virtual void vfn_0x10_007721A0();
	virtual uint32_t GetID();   // 0x14
};
class cISC4MySim_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cISC4Advisor_007721A0 *AsAdvisor();   // 0x0c
};
class cIMainWindowOwner_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetMainWindow();   // 0x0c
};

class cIGZWinProc_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage_007721A0(cIGZWin *win, cGZMessage &message);   // 0x0c
};
class cIGZMessageTarget2_007721A0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2_007721A0 *message);   // 0x0c
};

class cSC4MySimWinProc_007721A0 : public cIGZWinProc_007721A0, public cIGZMessageTarget2_007721A0
{
public:
	virtual bool DoMessage(cIGZMessage2_007721A0 *message);

	void FUN_0076F7C0_007721A0();
	void SetCurrentSim_007721A0(int index, bool a, bool b);        // 0x00771940
	void SetMySimMainWindow_007721A0();                            // 0x007719F0
	void FUN_0076EFB0_007721A0(cISC4Advice_007721A0 *message);       // appends the message to the list
	void FUN_0076EF40_007721A0(cISC4Advice_007721A0 *message);
	void updateBodyTextCtrl_007721A0();                            // 0x00770740

	char pad_0x08[0x10 - 0x08];
	cRZAutoRefCount<cIMainWindowOwner_007721A0> mainWindow;   // 0x10
	char pad_0x14[0x1c - 0x14];
	cRZAutoRefCount<cISC4MySim_007721A0> sims[5];              // 0x1c, released by the destructor 0x0076F010 like +0x10
	char pad_0x30[0x48 - 0x30];
	int currentSim;                  // 0x48
	uint32_t field_0x4c;
	char pad_0x50[0x58 - 0x50];
	bool field_0x58;
};

#pragma code_seg(".text$007721A0")
bool cSC4MySimWinProc_007721A0::DoMessage(cIGZMessage2_007721A0 *message)
{
	switch (message->GetType())
	{
	case 0xaa25827c:
		if (field_0x58)
		{
			int previousSim = currentSim;
			uint32_t previousCount = field_0x4c;
			FUN_0076F7C0_007721A0();
			if (field_0x4c > previousCount)
				SetCurrentSim_007721A0(previousSim, true, false);
			if (!sims[currentSim])
				SetMySimMainWindow_007721A0();
		}
		break;
	case 0x8a09fa64:
		{
			cRZAutoRefCount<cISC4Advice_007721A0> advice;
			static_cast<cIGZMessage2Standard_007721A0 *>(message)->GetIGZUnknown()->QueryInterface(0x8a09f5f5, advice.AsPPVoid());
			if (advice)
			{
				if (sims[currentSim])
				{
					if (advice->GetAdvisorID() == sims[currentSim]->AsAdvisor()->GetID())
						FUN_0076EFB0_007721A0(advice);
				}
			}
			updateBodyTextCtrl_007721A0();
			break;
		}
	case 0xca09fa6c:
		{
			cISC4MySim_007721A0 *sim = sims[currentSim];
			if (!sim)
				break;
			if (sim->AsAdvisor())
			{
				cRZAutoRefCount<cISC4Advice_007721A0> advice;
				static_cast<cIGZMessage2Standard_007721A0 *>(message)->GetIGZUnknown()->QueryInterface(0x8a09f5f5, advice.AsPPVoid());
				if (advice)
				{
					if (sims[currentSim])
					{
						if (advice->GetAdvisorID() == sims[currentSim]->AsAdvisor()->GetID())
							FUN_0076EF40_007721A0(advice);
					}
				}
			}
		}
		// fall through
	case 0x8a09fa65:
		updateBodyTextCtrl_007721A0();
		break;
	case 0xac08746e:
		DoWinProcMessage_007721A0(mainWindow->GetMainWindow(), cGZMessage(3, 0x287259f6, 0x2bbaaa68, 0));
		break;
	case 0xac08746f:
		DoWinProcMessage_007721A0(mainWindow->GetMainWindow(), cGZMessage(3, 0x287259f6, 0xebbaaa70, 0));
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
