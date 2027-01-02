#include "cSC4BuildingDevelopmentSimulator.h"

extern std::map<std::pair<int, uint8_t>, float> gMaxCapacities;   // 0x00B485AC, by zone and GetBuildingMapKey(purpose, wealth)

#pragma code_seg(".text$00696C20")
float cSC4BuildingDevelopmentSimulator::GetMaxCapacity(int32_t zone, int32_t purpose, int32_t wealth) const
{
	int capacity = 0;
	std::pair<int, uint8_t> key;
	key.first = zone;
	key.second = GetBuildingMapKey(purpose, wealth);
	std::map<std::pair<int, uint8_t>, float>::iterator it = gMaxCapacities.find(key);
	if (it != gMaxCapacities.end())
		capacity = static_cast<int>((*it).second);
	return static_cast<float>(capacity);
}
#pragma code_seg()
