#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418CE0")
cISC4Advice *cSC4AdvisorSystem::PopContextAdvice()
{
	if (!mContextAdvices.empty()) {
		cISC4Advice *advice = mContextAdvices.back();
		mContextAdvices.pop_back();
		return advice;
	}
	return 0;
}
#pragma code_seg()
