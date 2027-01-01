#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2DA0")
bool cSC4PollutionSimulator::GetMaxCapacity(uint32_t propertyID, cISC4Occupant *occupant, uint32_t &capacity)
{
	capacity = 0;
	return cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), propertyID, capacity);
}
#pragma code_seg()
