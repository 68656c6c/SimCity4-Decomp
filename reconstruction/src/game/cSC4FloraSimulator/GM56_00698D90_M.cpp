#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00698D90")
uint8_t cSC4BuildingDevelopmentSimulator::GetBuildingMapKey(int32_t purpose, int32_t wealth) const
{
	uint8_t key = static_cast<uint8_t>(static_cast<uint8_t>(purpose) << 2);
	key += static_cast<uint8_t>(wealth);
	key++;
	return key;
}
#pragma code_seg()
