#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$006956A0")
cISC4BuildingOccupant *cSC4BuildingDevelopmentSimulator::AddNewBuildingOccupant(uint32_t buildingType, int32_t cellX, int32_t cellZ, int32_t orientation)
{
	float position[3];
	city->CellCenterToPosition(cellX, cellZ, position[0], position[2]);
	position[1] = terrain->GetAltitude(position[0], position[2]);
	return AddNewBuildingOccupant(buildingType, position, orientation);
}
#pragma code_seg()
