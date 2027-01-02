#include "cISC4Occupant.h"
#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006DF770")
bool cSC4PoliceHelicopterDispatchSource::GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	uint32_t flags;
	uint32_t callNumber;
	uint32_t count;
	if (!cSCPropertyHelp::GetPropertyValue(properties, 0xcc0b0705, count))
		return false;
	if (dispatchCount)
		*dispatchCount = count;
	if (availabilityFlags)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0xec0b0709, flags))
			return false;
		flags &= (1u << count) - 1;
		*availabilityFlags = flags;
	}
	if (baseCallNumber)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0xac0b070e, callNumber))
			return false;
		*baseCallNumber = callNumber;
	}
	return true;
}
#pragma code_seg()
