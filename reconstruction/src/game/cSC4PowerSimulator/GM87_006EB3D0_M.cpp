#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4PowerSimulator.h"

extern cISC4LotManager *gLotManager_00B43D08;

#pragma code_seg(".text$006EB3D0")
bool cSC4PowerSimulator::IsOccupantPowered(cISC4Occupant *occupant)
{
	cISC4Lot *lot = gLotManager_00B43D08->GetOccupantLot(occupant);
	return lot && (lot->GetHasPower() || !lot->GetNeedsPower());
}
#pragma code_seg()
