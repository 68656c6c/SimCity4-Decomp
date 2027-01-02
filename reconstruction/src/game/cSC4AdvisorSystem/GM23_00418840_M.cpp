#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418840")
void cSC4AdvisorSystem::RemoveWinProcs()
{
	if (mAdvisorWinProc) {
		mAdvisorWinProc->Shutdown();
		mAdvisorWinProc = 0;
	}
}
#pragma code_seg()
