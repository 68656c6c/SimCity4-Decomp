#include "cISC4Demand.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695980")
bool cSC4BuildingDevelopmentSimulator::ReleaseConstructionResources(uint16_t amount)
{
	constructionResources->AddToDemandValue(static_cast<float>(-static_cast<int>(amount)));
	return constructionResources->EndOfCycle();
}
#pragma code_seg()
