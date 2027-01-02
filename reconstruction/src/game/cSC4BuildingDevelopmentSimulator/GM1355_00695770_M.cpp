#include "cISC4FoundationOccupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695770")
bool cSC4BuildingDevelopmentSimulator::DemolishFoundationOccupant(cISC4FoundationOccupant *occupant, uint32_t)
{
	cISC4Occupant *removed = occupant->AsOccupant();
	return occupantManager->RemoveOccupant(removed, true, 0);
}
#pragma code_seg()
