#include "cISC4Occupant.h"
#include "cSCPropertyHelp.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695700")
int64_t cSC4BuildingDevelopmentSimulator::GetCostOfOccupantDemolition(cISC4BuildingOccupant *occupant, uint32_t)
{
	int64_t cost = 0;
	cSCPropertyHelp::GetPropertyValue(occupant->AsOccupant()->AsPropertyHolder(), 0x099afacd, cost);
	return cost;
}
#pragma code_seg()
