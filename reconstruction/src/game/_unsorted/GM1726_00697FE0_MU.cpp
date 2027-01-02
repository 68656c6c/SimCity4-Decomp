#include <algorithm>
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, std::vector<uint32_t> > BuildingFamilyMap_00697FE0;
extern BuildingFamilyMap_00697FE0 gBuildingFamilies;   // 0x00B48598, the building types of each family

#pragma code_seg(".text$00697FE0")
bool cSC4BuildingDevelopmentSimulator::IsBuildingInFamily(uint32_t buildingType, uint32_t family)
{
	if (buildingType == family)
		return true;
	BuildingFamilyMap_00697FE0::iterator it = gBuildingFamilies.find(family);
	if (it != gBuildingFamilies.end()) {
		std::vector<uint32_t> &types = (*it).second;
		if (std::find(types.begin(), types.end(), buildingType) != types.end())
			return true;
	}
	return false;
}
#pragma code_seg()
