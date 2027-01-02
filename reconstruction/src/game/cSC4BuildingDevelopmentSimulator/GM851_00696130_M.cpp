#include "cISC4Demand.h"
#include "cISC4DemandSimulator.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4DemandSimulator *gDemandSimulator;   // 0x00B43D74

#pragma code_seg(".text$00696130")
void cSC4BuildingDevelopmentSimulator::DoMonthlySimulation()
{
	if (updateState == 0) {
		cISC4DemandSimulator *demandSimulator = gDemandSimulator;
		float residential = demandSimulator->GetDemand(0x1001, 0)->QuerySupplyValue();
		float commercial = demandSimulator->GetDemand(0x3001, 0)->QuerySupplyValue();
		float industrial = demandSimulator->GetDemand(0x4001, 0)->QuerySupplyValue();
		uint32_t resources = static_cast<uint32_t>((industrial + commercial + residential) * constructionResourcesPerDemand);
		if (resources < minConstructionResources)
			resources = minConstructionResources;
		if (resources > maxConstructionResources)
			resources = maxConstructionResources;
		constructionResources->SetSupplyValue(static_cast<float>(static_cast<int>(resources)));
		for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
			(*it).second->StartMapUpdate();
		updateState = 1;
	}
}
#pragma code_seg()
