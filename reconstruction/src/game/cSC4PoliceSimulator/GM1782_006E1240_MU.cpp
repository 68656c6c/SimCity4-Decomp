#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

// Rounds to the nearest integer: after the addition the low bits of the float hold it.
inline int32_t RoundToInt(float value)
{
	value += 12582912.0f;
	return *(int32_t *)&value - 0x4b400000;
}

#pragma code_seg(".text$006E1240")
void cSC4PoliceSimulator::RecalculateCriminalStatistics()
{
	jailCapacity = 0;
	jailPopulation = 0;
	for (SC4OccupantList::iterator it = jails.begin(), end = jails.end(); it != end; ++it)
	{
		cISC4Occupant *jail = *it;
		jailCapacity += GetJailCapacity(jail);
	}
	float jailedShare = 0.0f;
	int32_t capacity = jailCapacity;
	if (capacity > 0)
	{
		if (criminals <= capacity)
			jailedShare = (float)criminals / (float)capacity;
		else
			jailedShare = 1.0f;
	}
	for (SC4OccupantList::iterator it = jails.begin(), end = jails.end(); it != end; ++it)
	{
		cISCPropertyHolder *properties = (*it)->AsPropertyHolder();
		uint32_t inmates = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ee0, inmates);
		SC4Percentage efficiency = CalculateJailEfficiency(properties);
		inmates = RoundToInt((float)inmates * efficiency.value);
		uint32_t population = RoundToInt((float)inmates * jailedShare);
		cSCPropertyHelp::SetPropertyValue(properties, 0x48d71ee1, population);
		jailPopulation += population;
	}
}
#pragma code_seg()
