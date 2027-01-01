#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C90A0")
void cSC4LotDeveloper::EndDemolishLot(cISC4Lot *lot)
{
	if (lot->IsInitialized())
	{
		lot->SetState(6, 0, 0);
		ClearLot(lot);
		int32_t zoneType = lot->GetZoneType();
		if (zoneType == 0 || zoneType == 15 || zoneType == 11 || zoneType == 12)
			mLotManager->DeleteLot(lot);
	}
}
#pragma code_seg()
