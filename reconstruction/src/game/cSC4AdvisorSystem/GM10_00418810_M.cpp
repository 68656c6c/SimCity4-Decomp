#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418810")
bool cSC4AdvisorSystem::IsAdvisorWindowVisible()
{
	if (mAdvisorWinProc)
		return mAdvisorWinProc->IsVisible();
	return false;
}
#pragma code_seg()
