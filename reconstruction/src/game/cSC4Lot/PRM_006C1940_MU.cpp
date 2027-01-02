#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006C1940")
bool cSC4Lot::SetPopulation(int32_t eDeveloperType, uint16_t wPopulation)
{
	uint16_t capacity = GetAvailableCapacity(eDeveloperType, false);
	if (wPopulation > capacity)
		wPopulation = capacity;
	cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
	PopulationVector &capacities = simulator->GetBuildingProfile(GetBuildingType(true)).capacities;
	for (uint32_t i = 0; i < capacities.size(); i++)
	{
		if (capacities[i].find(eDeveloperType) != capacities[i].end())
		{
			unsigned long developerType = eDeveloperType;
			mPopulations[i][developerType] = wPopulation;
			UpdatePrimaryOccupantWealth();
			return true;
		}
	}
	return false;
}
#pragma code_seg()
