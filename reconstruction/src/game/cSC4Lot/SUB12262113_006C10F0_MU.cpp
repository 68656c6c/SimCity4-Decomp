#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006C10F0")
// the occupancy for each developer type, weighted by the average capacity in the map that has it
void cSC4Lot::GetOccupancyByType(std::map<uint32_t, SC4Percentage> &sOccupancies) const
{
	uint32_t i;
	sOccupancies.clear();
	long total = 0;
	// long, not int: push_back() calls the copy of _M_insert_overflow() at 0x0051CA60, std::vector<int> has its own at 0x006151B0
	std::vector<long> averages;
	uint32_t buildingType = GetBuildingType(true);
	const PopulationVector &capacities = DAT_00b43d68->GetBuildingProfile(buildingType).capacities;
	for (i = 0; i < capacities.size(); i++)
	{
		averages.push_back(0);
		const PopulationMap &map = capacities[i];
		int32_t count = 0;
		for (PopulationMap::const_iterator it = map.begin(); it != map.end(); ++it)
		{
			unsigned long developerType = it->first;
			uint16_t amount = it->second;
			mPopulations[i][developerType];
			averages[i] += amount;
			++count;
		}
		averages[i] /= count;
		total += averages[i];
	}
	if (total > 0)
	{
		for (i = 0; i < capacities.size(); i++)
		{
			const PopulationMap &map = capacities[i];
			for (PopulationMap::const_iterator it = map.begin(); it != map.end(); ++it)
			{
				unsigned long developerType = it->first;
				uint16_t amount = it->second;
				// two locals: the original loads the population first and converts the capacity with an fild of its own (fdivp, not fidiv)
				uint16_t population = mPopulations[i][developerType];
				float capacity = amount;
				float share = (population / capacity) * ((float)averages[i] / (float)total);
				// one variable for the keys of both maps
				const uint32_t &occupancyType = reinterpret_cast<const uint32_t &>(developerType);
				if (sOccupancies.find(occupancyType) != sOccupancies.end())
					sOccupancies[occupancyType].value += share;
				else
					sOccupancies[occupancyType].value = share;
			}
		}
	}
}
#pragma code_seg()
