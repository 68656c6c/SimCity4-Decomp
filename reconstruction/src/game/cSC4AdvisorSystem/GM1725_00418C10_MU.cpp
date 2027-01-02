#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418C10")
cISC4Advice *cSC4AdvisorSystem::GetContextAdvice()
{
	if (!mContextAdvices.empty())
		return mContextAdvices.back();
	return 0;
}
#pragma code_seg()
