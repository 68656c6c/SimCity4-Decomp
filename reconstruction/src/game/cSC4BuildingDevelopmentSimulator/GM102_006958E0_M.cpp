#include "cISC4Demand.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$006958E0")
int16_t cSC4BuildingDevelopmentSimulator::GetFreeConstructionResources() const
{
	int free = static_cast<int>(constructionResources->QuerySupplyValue() - constructionResources->QueryDemandValue());
	if (free < 0)
		free = 0;
	return free;
}
#pragma code_seg()
