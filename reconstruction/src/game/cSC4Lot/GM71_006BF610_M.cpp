#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006BF610")
void cSC4Lot::UpdateSlope()
{
	mSlope = DAT_00b43d68->GetLotDeveloper()->GetLotSlope(this, false);
}
#pragma code_seg()
