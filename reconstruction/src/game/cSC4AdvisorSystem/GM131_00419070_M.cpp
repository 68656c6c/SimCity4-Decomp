#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00419070")
cISC4Advisor *cSC4AdvisorSystem::GetAdvisor(int32_t advisorID)
{
	cISC4Advisor *advisor = 0;
	tAdvisors::iterator it = mAdvisors.find(advisorID);
	if (it != mAdvisors.end())
		advisor = it->second;
	return advisor;
}
#pragma code_seg()
