#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695590")
bool cSC4BuildingDevelopmentSimulator::LocationIsOKForNewBuilding(uint32_t buildingType, float x, float z)
{
	if (IsBuildingTypeValid(buildingType)) {
		cISC4Occupant *occupant = 0;
		int32_t cellX;
		int32_t cellZ;
		city->PositionToCell(x, z, cellX, cellZ);
		occupantManager->GetFirstOccupantByStandardCityCell(occupant, cellX, cellZ, 0x278128a0);
		bool occupied = occupant != 0;
		if (occupant) occupant->Release();
		return !occupied;
	}
	return false;
}
#pragma code_seg()
