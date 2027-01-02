#include "cSC4AdvisorSystem.h"

#pragma code_seg(".text$00418C80")
void cSC4AdvisorSystem::simulate_all_advisors(int32_t mode)
{
	tAdvisors::iterator end = mAdvisors.end();
	for (tAdvisors::iterator it = mAdvisors.begin(); it != end; ++it)
		it->second->Simulate(mode);
}
#pragma code_seg()
