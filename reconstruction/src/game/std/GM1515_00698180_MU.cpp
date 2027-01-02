#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, cGZPersistResourceKey> KeyMap_00698180;
extern KeyMap_00698180 gLotRetainingWallKeys;   // 0x00B485CC, mLotRetainingWallKeyMap, name not certain

#pragma code_seg(".text$00698180")
size_t cSC4BuildingDevelopmentSimulator::GetAllLotRetainingWallTypes(std::vector<uint32_t> &types)
{
	types.clear();
	for (KeyMap_00698180::iterator it = gLotRetainingWallKeys.begin(); it != gLotRetainingWallKeys.end(); ++it) {
		uint32_t type = (*it).first;
		types.push_back(type);
	}
	return gLotRetainingWallKeys.size();
}
#pragma code_seg()
