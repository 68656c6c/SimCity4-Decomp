#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, std::vector<uint32_t> > BuildingFamilyMap_00697D10;
extern BuildingFamilyMap_00697D10 gBuildingFamilies;   // 0x00B48598, the building types of each family

#pragma code_seg(".text$00697D10")
void cSC4BuildingDevelopmentSimulator::GetAllBuildingFamilyTypes(std::vector<uint32_t> &types)
{
	types.clear();
	for (BuildingFamilyMap_00697D10::iterator it = gBuildingFamilies.begin(); it != gBuildingFamilies.end(); ++it) {
		uint32_t type = (*it).first;
		types.push_back(type);
	}
}
#pragma code_seg()
