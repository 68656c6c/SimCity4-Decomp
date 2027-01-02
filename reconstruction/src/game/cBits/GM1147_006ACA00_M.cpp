#include "cISC4Occupant.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006ACA00")
bool cSC4FirePlaneDispatchSource::DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber)
{
	uint32_t baseCallNumber = 0;
	uint32_t flags;
	uint32_t count;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);

	for (int32_t limit = 1; limit != 0; limit <<= 1)
		;   // empty loop in the original

	uint32_t plane;
	uint32_t bit;   // stays unset when count is 0, as in the original
	if (*callNumber > 0)
	{
		plane = *callNumber - baseCallNumber;
		if (plane <= count)
			bit = 1 << plane;
		else
			return false;
	}
	else
	{
		for (plane = 0; plane < count; ++plane)
		{
			bit = 1 << plane;
			if (flags & bit)
				break;
		}
	}
	uint32_t newCallNumber = plane + baseCallNumber;
	flags &= ~bit;
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0xcc0afddb, flags);
	*callNumber = newCallNumber;
	return true;
}
#pragma code_seg()
