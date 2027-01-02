#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E0220")
bool cSC4PoliceSimulator::GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	uint32_t flags;
	uint32_t callNumber;
	uint32_t count;
	if (!cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed5, count))
		return false;
	if (dispatchCount)
		*dispatchCount = count;
	if (availabilityFlags)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed8, flags))
			return false;
		flags &= (1u << count) - 1;
		*availabilityFlags = flags;
	}
	if (baseCallNumber)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed7, callNumber))
			return false;
		*baseCallNumber = callNumber;
	}
	return true;
}
#pragma code_seg()
