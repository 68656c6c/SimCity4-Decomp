#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006EB1C0")
uint32_t cSC4PowerSimulator::GetCurrentPowerProduced(cISC4Occupant *plant)
{
	uint32_t power = 0;
	if (plant)
	{
		cISCPropertyHolder *properties = plant->AsPropertyHolder();
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x27812852, power))
			power = (uint32_t)(power * (float)GetCurrentPlantEfficiencyPercent(plant));
	}
	return power;
}
#pragma code_seg()
