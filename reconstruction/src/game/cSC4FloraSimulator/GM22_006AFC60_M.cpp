#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFC60")
bool cSC4FloraSimulator::DemolishFloraOccupant(cISC4Occupant *occupant, int32_t unknown2)
{
	return occupantManager->RemoveOccupant(occupant, true, 0);
}
#pragma code_seg()
