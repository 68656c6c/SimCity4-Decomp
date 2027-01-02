#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cSC4LotDeveloper.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$007055B0")
// What the lots of the candidate hold now: the capacity for this developer, the highest stage and the highest wealth.
void cSC4TractDeveloper::FindExistingCapacity(CandidateLot *candidate)
{
	if (candidate->abandonedCapacity >= 0 && candidate->existingCapacity >= 0)
		return;
	candidate->growthStage = 0;
	candidate->abandonedCapacity = 0;
	candidate->existingCapacity = 0;
	candidate->wealth = 0;
	switch (candidate->action)
	{
	case CandidateLot::kReoccupy:
	case CandidateLot::kBuildNew:
	case CandidateLot::kSubdivide:
	{
		cISC4Lot *lot = candidate->lot;
		uint32_t capacity = lot->GetCapacity(mState.developer->GetSubType(), true);
		if (lot->GetState() == 4)
			candidate->abandonedCapacity += capacity;
		else
			candidate->existingCapacity += capacity;
		cISC4LotConfiguration *lotConfiguration = lot->GetLotConfiguration();
		int32_t stage = lotConfiguration ? lotConfiguration->GetGrowthStage() : 0;
		if (candidate->growthStage < stage)
			candidate->growthStage = stage;
		uint32_t buildingType = lot->GetBuildingType(false);
		if (buildingType)
		{
			int32_t wealth = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType).wealth;
			if (candidate->wealth < wealth)
				candidate->wealth = wealth;
		}
		break;
	}
	case CandidateLot::kAggregate:
		for (std::set<cISC4Lot *>::iterator it = candidate->lots.begin(); it != candidate->lots.end(); ++it)
		{
			cISC4Lot *lot = *it;
			uint16_t capacity = lot->GetCapacity(mState.developer->GetSubType(), true);
			if (lot->GetState() == 4)
				candidate->abandonedCapacity += capacity;
			else
				candidate->existingCapacity += capacity;
			cISC4LotConfiguration *lotConfiguration = lot->GetLotConfiguration();
			int32_t stage = lotConfiguration ? lotConfiguration->GetGrowthStage() : 0;
			if (candidate->growthStage < stage)
				candidate->growthStage = stage;
			uint32_t buildingType = lot->GetBuildingType(false);
			if (buildingType)
			{
				int32_t wealth = mBuildingDevelopmentSimulator->GetBuildingProfile(buildingType).wealth;
				if (candidate->wealth < wealth)
					candidate->wealth = wealth;
			}
		}
		break;
	}
}
#pragma code_seg()
