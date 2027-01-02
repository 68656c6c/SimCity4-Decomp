#include "cSC4Lot.h"
#include "cISC4ZoneManager.h"

extern cISC4ZoneManager *DAT_00b43d14;

#pragma code_seg(".text$006BFC40")
void cSC4Lot::UpdateZoneType()
{
	mZoneType = DAT_00b43d14->GetZoneType(mLocationX, mLocationZ);
}
#pragma code_seg()
