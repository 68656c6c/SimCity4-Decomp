#include "cISC4Occupant.h"
#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006DF820")
bool cSC4PoliceHelicopterDispatchSource::ReturnDispatchToStation(cISC4Occupant *station, uint32_t callNumber)
{
	uint32_t flags;
	uint32_t baseCallNumber = 0;
	uint32_t count;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);
	uint32_t helicoptersAtStation = 0;
	for (uint32_t mask = 1; mask; mask <<= 1)
	{
		if (flags & mask)
			helicoptersAtStation++;
	}
	if (helicoptersAtStation >= count)
		return false;
	uint32_t helicopter = 1 << (callNumber - baseCallNumber);
	if (flags & helicopter)
		return false;
	flags |= helicopter;
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0xec0b0709, flags);
	return true;
}
#pragma code_seg()
