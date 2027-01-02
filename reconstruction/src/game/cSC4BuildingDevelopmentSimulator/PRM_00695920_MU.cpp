#include "cISC4Demand.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695920")
bool cSC4BuildingDevelopmentSimulator::ClaimConstructionResources(uint16_t amount)
{
	float claimed = static_cast<float>(amount);
	if ((constructionResources->QueryDemandValue() + claimed) <= constructionResources->QuerySupplyValue()) {
		constructionResources->AddToDemandValue(claimed);
		constructionResources->EndOfCycle();
		return true;
	}
	return false;
}
#pragma code_seg()
