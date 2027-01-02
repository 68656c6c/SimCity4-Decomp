#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"
#include "cISC4View3DWin.h"
#include "cRZAutoRefCount.h"
#include "cSC4SubBudgetWindow.h"

class cModalWindowHost   // the object at 0x00B43CE0, the names are ours
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18(cIGZWin *window);        // after the window has closed
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28(cIGZWin *window, int);   // before the window opens
};
extern cModalWindowHost *DAT_00b43ce0;
extern cISC4View3DWin *DAT_00b43dc4;

struct cSC4BudgetUIWinProc
{
	char pad_0x00[0x18];
	cRZAutoRefCount<cSC4SubBudgetWindow> mSubBudgetWindow;   // +0x18
	char pad_0x1c[0x17c];
	int32_t mPeriodMode;                                     // +0x198

	void FUN_00767990();
	void DoSubBudgetWindow(int budgetKind);
};

#pragma code_seg(".text$00768460")
void cSC4BudgetUIWinProc::DoSubBudgetWindow(int budgetKind)
{
	cIGZWin *window = 0;
	if (!mSubBudgetWindow)
	{
		mSubBudgetWindow = new cSC4SubBudgetWindow();
		if (mSubBudgetWindow->CreateSubBudgetWindow(window, budgetKind, mPeriodMode, 0))
		{
			window->ShowWindow();
			window->SetFlag(0x800, true);
			window->PullToFront();
			window->SetFlag(0x800, false);
			window->SetFlag(0x100, true);
			cRZAutoRefCount<cIGZWinGen> general;
			if (window->QueryInterface(0x5386d516, general.AsPPVoid()))
			{
				general->SetWinGenFlag(0x1000, true);
				general->SetWinGenFlag(0x2000, true);
				general->SetWinGenFlag(0x4000, true);
			}
			DAT_00b43ce0->vfn_0x28(window, 1);
			RZGetWinMgr()->DoModalWin(window);
			cISC4View3DWin *view = DAT_00b43dc4;
			RZGetWinMgr()->GZSetFocus(view->AsIGZWin());
			DAT_00b43ce0->vfn_0x18(window);
			window->Release();
		}
		mSubBudgetWindow->DestroySubBudgetWindow();
		mSubBudgetWindow = 0;
		FUN_00767990();
	}
}
#pragma code_seg()
