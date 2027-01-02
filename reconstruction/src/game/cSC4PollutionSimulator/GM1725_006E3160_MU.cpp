#include "cISC4Occupant.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E3160")
uint32_t cSC4PollutionSimulator::GetBuildingGarbageCapacity(cISC4Occupant *occupant)
{
	int32_t capacity;
	if (cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), 0x48ee7a44, capacity))
		return capacity;
	return 0;
}
#pragma code_seg()
