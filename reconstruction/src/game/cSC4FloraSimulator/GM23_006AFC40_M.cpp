#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFC40")
bool cSC4FloraSimulator::AddNewFloraOccupant(cISC4Occupant *occupant)
{
	if (occupantManager)
		return occupantManager->InsertOccupant(occupant, 0);
	return false;
}
#pragma code_seg()
