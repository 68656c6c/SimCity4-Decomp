#include "cISC4OccupantManager.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695740")
bool cSC4BuildingDevelopmentSimulator::AddNewBuildingOccupant(cISC4BuildingOccupant *occupant)
{
	if (occupantManager)
		return occupantManager->InsertOccupant(occupant->AsOccupant(), 0);
	return false;
}
#pragma code_seg()
