#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695340")
bool cSC4BuildingDevelopmentSimulator::GrowthStageFitsInZone(int32_t stage, uint32_t zoneType)
{
	switch (zoneType) {
	case 1:
	case 4:
		return stage <= 3;
	case 2:
	case 5:
		return stage <= 6;
	case 3:
	case 6:
	case 7:
	case 8:
	case 9:
		return true;
	}
	return false;
}
#pragma code_seg()
