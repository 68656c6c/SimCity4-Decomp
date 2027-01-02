#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006C05A0")
uint16_t cSC4Lot::GetCapacity(int32_t eDeveloperType, bool bForceCalculation) const
{
	if (!(bForceCalculation || mState >= kStateConstruction && mState < kStateAbandoned))
		return 0;
	uint32_t buildingType = GetBuildingType(true);
	if (buildingType)
	{
		PopulationVector &capacities = DAT_00b43d68->GetBuildingProfile(buildingType).capacities;
		for (uint32_t i = 0, count = capacities.size(); i < count; i++)
		{
			PopulationMap &map = capacities[i];
			PopulationMap::iterator found = map.find(eDeveloperType);
			if (found != map.end())
				return found->second;
		}
	}
	return 0;
}
#pragma code_seg()
