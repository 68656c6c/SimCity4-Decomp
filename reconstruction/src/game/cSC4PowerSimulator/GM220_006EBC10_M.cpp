#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006EBC10")
// Gives every plant of the current grid its share of the power that is used.
void cSC4PowerSimulator::MarkPowerPlantsAsVisited(uint32_t used, uint32_t capacity)
{
	float &share = *(float *)&used;   // the slot of the parameter is used again
	if (currentProduction > 0)
		share = (float)used / (float)capacity;
	else
		share = 0;
	std::list<PowerPlantNode>::iterator end = powerPlants.end();
	for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != end; ++it)
	{
		if (it->state == 1)
		{
			int32_t powerType = 0;
			cISCPropertyHolder *properties = it->plant->AsPropertyHolder();
			int32_t produced = GetCurrentPowerProduced(it->plant);
			cSCPropertyHelp::GetPropertyValue(properties, 0x27812853, powerType);
			int32_t usedFromPlant = (int32_t)(produced * share);
			cSCPropertyHelp::SetPropertyValue(properties, 0x8d9763d, usedFromPlant);
			monthlyConsumptionByPowerType[currentMonth][powerType] += usedFromPlant;
			it->state = 2;
		}
	}
}
#pragma code_seg()
