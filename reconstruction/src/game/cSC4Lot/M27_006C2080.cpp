#include "cSC4Lot.h"
#include "cSC4LotDeveloper.h"

int FUN_005e95c0(...);

#pragma code_seg(".text$006C2080")
float cSC4Lot::GetSlopeAtTimeOfConstruction() const
{
	return mConstructionSlope;
}

#pragma code_seg(".text$006C2130")
void cSC4Lot::SetVerticesAreLocked(bool bLocked)
{
	if (bLocked)
		mFlags |= kFlagVerticesAreLocked;
	else
		mFlags &= ~kFlagVerticesAreLocked;
}

#pragma code_seg(".text$006C2180")
bool cSC4Lot::IsInDemolishableState() const
{
	return (mState >= kStateConstruction && mState <= kStateAbandoned) || mState == 6;   // the meaning of 6 is not known
}

#pragma code_seg(".text$006C21C0")
void cSC4Lot::SetHasPower(bool bHasPower)
{
	if (bHasPower)
		mFlags |= kFlagHasPower;
	else
		mFlags &= ~kFlagHasPower;
}

#pragma code_seg(".text$006C21E0")
const cSC4Lot::PopulationVector &cSC4Lot::GetPopulations() const
{
	return mPopulations;
}

#pragma code_seg(".text$006C2200")
void cSC4Lot::SetBuildingType(uint32_t dwBuildingType)
{
	mBuildingType = dwBuildingType;
	mOccupantWealth = 0;
}

#pragma code_seg(".text$006C2230")
void cSC4Lot::SetHistorical(bool bHistorical)
{
	if (bHistorical)
		mFlags |= kFlagHistorical;
	else
		mFlags &= ~kFlagHistorical;
}

#pragma code_seg(".text$006C3B00")
uint32_t cSC4LotDeveloper::GetGZCLSID()
{
	return 0xa990bfe0;
}

#pragma code_seg(".text$006C3C40")
int32_t cSC4LotDeveloper::GetSimulatorType()
{
	return 0x6818e5c9;
}

#pragma code_seg(".text$006C4A00")
unsigned int __fastcall FUN_006c4a00(unsigned int arg1, int _edx, unsigned char arg2)
{
  FUN_005e95c0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
