#include "cISC4City.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4ModelMaker.h"

extern cISC4City *gCity;

#pragma code_seg(".text$0048F200")
bool cSC4ModelMaker::GetOccupantLotCondition(cISC4Occupant *occupant, uint32_t &condition)
{
	cS3DVector3 position;
	occupant->GetPosition(&position);
	int32_t x, z;
	gCity->PositionToCell(position.x, position.z, x, z);
	if (cityCells.Contains(x, z))
	{
		cISC4Lot *lot = lotManager->GetLot(x, z, false);
		if (lot)
		{
			condition = lot->GetCondition();
			return true;
		}
	}
	condition = 0;
	return false;
}
#pragma code_seg()
