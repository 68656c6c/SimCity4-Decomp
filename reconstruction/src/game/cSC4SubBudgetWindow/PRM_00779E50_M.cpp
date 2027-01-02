#include "cIGZCOM.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cSC4SubBudgetWindow.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

#pragma code_seg(".text$00779E50")
bool cSC4SubBudgetWindow::CreateSubBudgetWindow(cIGZWin *&window, uint32_t budgetKind, uint32_t periodMode, uint32_t departmentID)
{
	cRZAutoRefCount<cIGZWinGen> general;
	window = 0;
	if (GZCOM()->GetClassObject(0x4386d516, 0x5386d516, general.AsPPVoid()))
	{
		window = general->AsIGZWin();
		window->AddRef();
		mWindow = window;
		general->SetWinGenFlag(1, true);
		general->SetWinGenFlag(2, false);
		general->SetWinGenFlag(0x10000, false);
		general->SetWinGenFlag(0x20, false);
		general->SetWinGenFlag(0x40, false);
		general->SetWinGenFlag(0x1000, true);
		general->SetWinGenFlag(0x2000, false);
		general->SetWinGenFlag(0x4000, false);
		general->SetWinProc(this);
		window->SetFlag(0x100, true);
		window->SetFlag(0x10000, false);
		window->SetFlag(4, true);
		window->SetFlag(0x800, false);
		window->SetID(0x423278f);
		mBudgetKind = budgetKind;
		mDepartmentID = departmentID;
		mPeriodMode = periodMode;
		return true;
	}
	return false;
}
#pragma code_seg()
