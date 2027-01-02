#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00419840")
void cSC4AdvisorSystem::PushContextAdvice(cISC4Advice *advice)
{
	mContextAdvices.push_back(advice);
}
#pragma code_seg()
