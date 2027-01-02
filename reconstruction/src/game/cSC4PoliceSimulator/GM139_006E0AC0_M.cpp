#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

// Rounds to the nearest integer: after the addition the low bits of the float hold it.
inline int32_t RoundToInt(float value)
{
	value += 12582912.0f;
	return *(int32_t *)&value - 0x4b400000;
}

#pragma code_seg(".text$006E0AC0")
int32_t cSC4PoliceSimulator::GetJailCapacity(cISC4Occupant *pJail)
{
	cISCPropertyHolder *properties = pJail->AsPropertyHolder();
	SC4Percentage efficiency = CalculateJailEfficiency(properties);
	uint32_t capacity = 0;
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ee0, capacity);
	return RoundToInt((float)capacity * efficiency.value);
}
#pragma code_seg()
