#include "cISC4Demand.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695910")
int16_t cSC4BuildingDevelopmentSimulator::GetTotalConstructionResources() const
{
	return static_cast<int16_t>(constructionResources->QuerySupplyValue());
}
#pragma code_seg()
