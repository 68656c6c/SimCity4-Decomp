#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cIGZWinMgr.h"
#include "cSC4SubBudgetWindow.h"

#pragma code_seg(".text$00786530")
void cSC4SubBudgetWindow::DoIndividualBudgetWindow(uint32_t departmentID)
{
	cIGZWin *window = 0;
	if (!mIndividualWindow)
	{
		mIndividualWindow = new cSC4SubBudgetWindow();
		if (mIndividualWindow->CreateSubBudgetWindow(window, 0, mPeriodMode, departmentID))
		{
			cIGZWin *shown = *const_cast<cIGZWin *volatile *>(&window);
			shown->ShowWindow();
			shown->SetFlag(0x800, true);
			shown->PullToFront();
			shown->SetFlag(0x800, false);
			shown->SetFlag(0x100, true);
			cRZAutoRefCount<cIGZWinGen> general;
			if (shown->QueryInterface(0x5386d516, general.AsPPVoid()))
			{
				general->SetWinGenFlag(0x1000, true);
				general->SetWinGenFlag(0x2000, true);
				general->SetWinGenFlag(0x4000, true);
			}
			RZGetWinMgr()->DoModalWin(shown);
			shown->Release();
		}
		mIndividualWindow->DestroySubBudgetWindow();
		mIndividualWindow = 0;
	}
}
#pragma code_seg()
