#include "cISC4Occupant.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AC710")
bool cSC4FirePlaneDispatchSource::GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	uint32_t flags;
	uint32_t callNumber;
	uint32_t count;
	if (!cSCPropertyHelp::GetPropertyValue(properties, 0x0c0afdd7, count))
		return false;
	if (dispatchCount)
		*dispatchCount = count;
	if (availabilityFlags)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0xcc0afddb, flags))
			return false;
		flags &= (1u << count) - 1;
		*availabilityFlags = flags;
	}
	if (baseCallNumber)
	{
		if (!cSCPropertyHelp::GetPropertyValue(properties, 0x0c0aff3f, callNumber))
			return false;
		*baseCallNumber = callNumber;
	}
	return true;
}
#pragma code_seg()
