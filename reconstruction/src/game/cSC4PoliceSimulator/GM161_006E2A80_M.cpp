#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

// Rounds to the nearest integer: after the addition the low bits of the float hold it.
inline int32_t RoundToInt(float value)
{
	value += 12582912.0f;
	return *(int32_t *)&value - 0x4b400000;
}

inline void cSC4PoliceSimulator::ReleaseCriminals()
{
	int32_t released = RoundToInt((float)criminals * releaseFactor.value);
	if (released != 0)
	{
		criminals -= released;
		if (criminals < 0)
			criminals = 0;
		RecalculateCriminalStatistics();
	}
}

#pragma code_seg(".text$006E2A80")
void cSC4PoliceSimulator::DoMonthlySimulation()
{
	cSC4ProtectionSimulator::DoMonthlySimulation();
	ReleaseCriminals();
	CheckForStrikeStartOrEnd();
	SC4OccupantList::iterator it = jails.begin();
	SC4OccupantList::iterator end = jails.end();
	while (it != end)
	{
		cISC4Occupant *jail = *it++;
		// The three values are not used.
		cISCPropertyHolder *properties = jail->AsPropertyHolder();
		uint32_t capacity = 0, population = 0, unknown = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ee0, capacity);
		cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ee1, population);
		cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ee4, unknown);
	}
	CheckForJailbreakEnd();
	CheckForJailbreakStart();
}
#pragma code_seg()
