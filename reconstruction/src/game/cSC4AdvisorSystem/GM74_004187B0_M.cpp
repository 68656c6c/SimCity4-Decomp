#include "cSC4AdvisorSystem.h"

// Creates the advisor window the first time.
#pragma code_seg(".text$004187B0")
void cSC4AdvisorSystem::startAdvisorWindow()
{
	if (!mAdvisorWinProc) {
		mAdvisorWinProc = new cSC4AdvisorUIAdvisorWinProc;
		mAdvisorWinProc->Init();
	}
}
#pragma code_seg()
