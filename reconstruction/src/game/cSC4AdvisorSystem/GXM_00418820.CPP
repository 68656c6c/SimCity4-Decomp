#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418820")
void cSC4AdvisorSystem::ShowAdvisorWindow()
{
	if (mAdvisorWinProc)
		mAdvisorWinProc->ShowWindow();
}
#pragma code_seg()
