#include "cISC4Occupant.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AC7C0")
bool cSC4FirePlaneDispatchSource::ReturnDispatchToStation(cISC4Occupant *station, uint32_t callNumber)
{
	uint32_t flags;
	uint32_t baseCallNumber = 0;
	uint32_t count;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);
	uint32_t planesAtStation = 0;
	for (uint32_t mask = 1; mask; mask <<= 1)
	{
		if (flags & mask)
			planesAtStation++;
	}
	if (planesAtStation >= count)
		return false;
	uint32_t plane = 1 << (callNumber - baseCallNumber);
	if (flags & plane)
		return false;
	flags |= plane;
	cSCPropertyHelp::SetPropertyValue(station->AsPropertyHolder(), 0xcc0afddb, flags);
	return true;
}
#pragma code_seg()
