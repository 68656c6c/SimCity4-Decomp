// flags: o2
// Hands out a free unit of a protection station: *callNumber is 0 for any free unit.
#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F5570")
bool cSC4ProtectionSimulator::DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber)
{
	uint32_t count;
	uint32_t flags;
	uint32_t baseCallNumber = 0;
	GetDispatchesAtStation(station, &flags, &baseCallNumber, &count);
	int used = 0;
	for (uint32_t mask = 1; mask; mask <<= 1)
	{
		if (flags & mask)
			++used;
	}
	uint32_t unit;
	uint32_t bit;   // left unset when the station has no units, as in the binary
	if (*callNumber > 0)
	{
		unit = *callNumber - baseCallNumber;
		if (unit <= count)
			bit = 1 << unit;
		else
			return false;
	}
	else
	{
		for (unit = 0; unit < count; ++unit)
		{
			bit = 1 << unit;
			if (flags & bit)
				break;
		}
	}
	flags &= ~bit;
	uint32_t newCallNumber = baseCallNumber + unit;   // formed before the call, stored after it
	ProtectionSetStationAvailabilityFlags(station, flags);
	*callNumber = newCallNumber;
	return true;
}
#pragma code_seg()
