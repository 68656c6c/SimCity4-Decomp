#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006BF9B0")
uint16_t cSC4Lot::GetCapacity(int32_t eWealthType) const
{
	uint32_t buildingType = GetBuildingType(true);
	if (buildingType)
	{
		cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
		const cISC4BuildingOccupant::BuildingProfile &profile = simulator->GetBuildingProfile(buildingType);
		int32_t developerType = simulator->GetDeveloperType(profile.purpose, eWealthType);
		return GetCapacity(developerType, false);
	}
	return 0;
}
#pragma code_seg()
