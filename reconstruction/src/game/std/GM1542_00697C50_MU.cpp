#include <hash_map>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, cGZPersistResourceKey> BuildingKeyMap_00697C50;
extern BuildingKeyMap_00697C50 gBuildingKeys;   // 0x00B48548, mBuildingExemplarKeyMap

#pragma code_seg(".text$00697C50")
void cSC4BuildingDevelopmentSimulator::GetAllBuildingTypes(std::vector<uint32_t> &types)
{
	types.clear();
	for (BuildingKeyMap_00697C50::iterator it = gBuildingKeys.begin(); it != gBuildingKeys.end(); ++it)
	{
		uint32_t buildingType = it->first;
		types.push_back(buildingType);
	}
}
#pragma code_seg()
