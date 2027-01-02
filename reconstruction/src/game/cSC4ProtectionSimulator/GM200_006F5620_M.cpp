#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F5620")
bool cSC4ProtectionSimulator::ReturnDispatchToStation(cISC4Occupant *station, uint32_t callNumber)
{
	uint32_t flags, count;
	uint32_t baseCallNumber = 0;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);
	uint32_t vehiclesAtStation = 0;
	for (uint32_t mask = 1; mask; mask <<= 1)
	{
		if (flags & mask)
			vehiclesAtStation++;
	}
	if (vehiclesAtStation >= count)
		return false;
	uint32_t vehicle = 1 << (callNumber - baseCallNumber);
	if (flags & vehicle)
		return false;
	flags |= vehicle;
	ProtectionSetStationAvailabilityFlags(station, flags);
	return true;
}
#pragma code_seg()
