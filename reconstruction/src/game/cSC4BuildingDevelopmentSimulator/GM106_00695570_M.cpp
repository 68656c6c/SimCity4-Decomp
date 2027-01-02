#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695570")
cISC4BuildingOccupant *cSC4BuildingDevelopmentSimulator::PlopBuilding(const ConstructionProfile &profile)
{
	return AddNewBuildingOccupant(profile.buildingType, profile.cellX, profile.cellZ, profile.orientation);
}
#pragma code_seg()
