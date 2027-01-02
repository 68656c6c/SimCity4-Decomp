#include "cSC4Lot.h"
#include <math.h>
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

#pragma code_seg(".text$006BF5C0")
void cSC4Lot::SetAltitude(float fAltitude)
{
	if (0.001 < fabs(fAltitude - mAltitude))
	{
		mAltitude = fAltitude;
		mSlope = mConstructionSlope = DAT_00b43d68->GetLotDeveloper()->GetLotSlope(this, false);
	}
}
#pragma code_seg()
