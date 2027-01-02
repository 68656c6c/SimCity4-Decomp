#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;
extern SC4Percentage DAT_00b49114;   // 0, returned when nothing can be counted

#pragma code_seg(".text$006C0CF0")
// how full the lot is: the sum of the shares in each map of capacities, weighted by the average capacity in the map
SC4Percentage cSC4Lot::GetOccupancy() const
{
	uint32_t buildingType = GetBuildingType(true);
	if (buildingType)
	{
		int32_t occupied = 0;
		int32_t total = 0;
		const PopulationVector &capacities = DAT_00b43d68->GetBuildingProfile(buildingType).capacities;
		for (uint32_t i = 0; i < capacities.size(); ++i)
		{
			float shares = 0;
			int32_t count = 0;
			int32_t sum = 0;
			const PopulationMap &map = capacities[i];
			for (PopulationMap::const_iterator it = map.begin(); it != map.end(); ++it)
			{
				unsigned long developerType = it->first;
				uint16_t amount = it->second;
				uint16_t population = mPopulations[i][developerType];
				float capacity = amount;   // converted with an fild of its own (fdivp, not fidiv), as in 0x006C10F0
				shares += population / capacity;
				sum += amount;
				++count;
			}
			int32_t average = sum / count;
			occupied = static_cast<int32_t>(average * shares + occupied);
			total += average;
		}
		if (total > 0)
		{
			float capacity = static_cast<float>(total);   // again an fild of its own (0x006C0E81) and fdivp
			return occupied / capacity;
		}
	}
	return DAT_00b49114;
}
#pragma code_seg()
