#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E1520")
uint32_t cSC4PoliceSimulator::GetPoliceStationCrimeCount(cISC4Occupant *pStation)
{
	uint32_t count = 0;
	std::vector<uint32_t> counts;   // as UpdatePoliceStationCrimeStats() writes them
	if (cSCPropertyHelp::GetPropertyValue(pStation->AsPropertyHolder(), 0x8a70a0b9, counts))
		count = counts[0];
	return count;
}
#pragma code_seg()
