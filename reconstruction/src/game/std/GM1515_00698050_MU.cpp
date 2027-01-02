#include "cGZPersistResourceKey.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::hash_map<uint32_t, cGZPersistResourceKey> KeyMap_00698050;
extern KeyMap_00698050 gFoundationKeys;   // 0x00B485B8, mFoundationKeyMap, name not certain

#pragma code_seg(".text$00698050")
size_t cSC4BuildingDevelopmentSimulator::GetAllFoundationTypes(std::vector<uint32_t> &types)
{
	types.clear();
	for (KeyMap_00698050::iterator it = gFoundationKeys.begin(); it != gFoundationKeys.end(); ++it) {
		uint32_t type = (*it).first;
		types.push_back(type);
	}
	return gFoundationKeys.size();
}
#pragma code_seg()
