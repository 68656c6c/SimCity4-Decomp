#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418830")
void cSC4AdvisorSystem::HideAdvisorWindow()
{
	if (mAdvisorWinProc)
		mAdvisorWinProc->HideWindow();
}
#pragma code_seg()
