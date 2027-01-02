#include "cISC4Occupant.h"
#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006DFA00")
bool cSC4PoliceHelicopterDispatchSource::DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber)
{
	uint32_t baseCallNumber = 0;
	uint32_t flags;
	uint32_t count;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);

	for (int32_t limit = 1; limit != 0; limit <<= 1)
		;   // empty loop in the original

	uint32_t helicopter;
	uint32_t bit;   // stays unset when count is 0, as in the original
	if (*callNumber > 0)
	{
		helicopter = *callNumber - baseCallNumber;
		if (helicopter <= count)
			bit = 1 << helicopter;
		else
			return false;
	}
	else
	{
		for (helicopter = 0; helicopter < count; ++helicopter)
		{
			bit = 1 << helicopter;
			if (flags & bit)
				break;
		}
	}
	uint32_t newCallNumber = helicopter + baseCallNumber;
	flags &= ~bit;
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0xec0b0709, flags);
	*callNumber = newCallNumber;
	return true;
}
#pragma code_seg()
