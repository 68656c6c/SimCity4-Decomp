#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, cGZPersistResourceKey> KeyMap_00697B80;
extern KeyMap_00697B80 gBuildingKeys;   // 0x00B48548, mBuildingExemplarKeyMap

#pragma code_seg(".text$00697B80")
// Copies at most `count` types and sets `count` to the number copied. The result is the number of all types.
size_t cSC4BuildingDevelopmentSimulator::GetAllBuildingTypes(uint32_t *types, uint32_t &count)
{
	uint32_t total = gBuildingKeys.size();
	if (count > total)
		count = total;
	if (types != 0 && count != 0) {
		uint32_t i = 0;
		KeyMap_00697B80::iterator it = gBuildingKeys.begin();
		while (i < count && it != gBuildingKeys.end()) {
			types[i] = (*it).first;
			++it;
			++i;
		}
	}
	return total;
}
#pragma code_seg()
