#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E0A00")
int32_t cSC4PoliceSimulator::ResetUnjailedCriminals()
{
	int32_t maxCriminals = (int32_t)((float)jailCapacity * maxCriminalsFactor.value);
	int32_t oldCriminals = criminals;
	int32_t unjailed = unsolvedCrimes;
	unsolvedCrimes = 0;
	int32_t result;
	if (oldCriminals >= maxCriminals)
	{
		int32_t rest = unjailed - maxCriminals;
		result = rest + oldCriminals;
		criminals = maxCriminals;
	}
	else
		result = unjailed;
	return result;
}
#pragma code_seg()
