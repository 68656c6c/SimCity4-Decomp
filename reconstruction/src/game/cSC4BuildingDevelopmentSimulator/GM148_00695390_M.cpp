#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695390")
bool cSC4BuildingDevelopmentSimulator::BuildingFitsInZone(uint32_t buildingZoneType, uint32_t zoneType)
{
	if (buildingZoneType == zoneType) return true;
	switch (zoneType) {
	case 2: return buildingZoneType == 1;
	case 3: return buildingZoneType == 1 || buildingZoneType == 2;
	case 5: return buildingZoneType == 4;
	case 6: return buildingZoneType == 4 || buildingZoneType == 5;
	case 9: return buildingZoneType == 8;
	case 11: case 12: case 15: return buildingZoneType == 0;
	}
	return false;
}
#pragma code_seg()
