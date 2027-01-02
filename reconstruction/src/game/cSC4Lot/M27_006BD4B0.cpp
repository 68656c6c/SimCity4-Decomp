#include "cSC4Lot.h"
#include "cSC4BusinessUnit.h"
#include "cSC4Occupant.h"

#pragma code_seg(".text$006BD4B0")
// the class number of cSC4LandValueSimulator
unsigned int FUN_006bd4b0()
{
	return 0xe990c18e;
}

#pragma code_seg(".text$006BDD80")
uint32_t cSC4Occupant::GetType()
{
	return occupantType;
}

#pragma code_seg(".text$006BDD90")
class cSC4LandValueSimulator_006BDD90
{
public:
	uint8_t GetAverageLandValue();
	float GetModeAltitude();

	char unknown_0x00[0x74];
	uint8_t averageLandValue;
	char unknown_0x75[0x2b];
	float modeAltitude;
};

uint8_t cSC4LandValueSimulator_006BDD90::GetAverageLandValue()
{
	return averageLandValue;
}

#pragma code_seg(".text$006BDDA0")
float cSC4LandValueSimulator_006BDD90::GetModeAltitude()
{
	return modeAltitude;
}

#pragma code_seg(".text$006BF180")
uint32_t cSC4Lot::GetGZCLSID()
{
	return 0xc9bd5d4a;
}

#pragma code_seg(".text$006BF2E0")
void cSC4Lot::GetLocation(int32_t &nPosX, int32_t &nPosZ) const
{
	nPosX = mLocationX;
	nPosZ = mLocationZ;
}

#pragma code_seg(".text$006BF300")
void cSC4Lot::GetSize(uint8_t &nSizeX, uint8_t &nSizeZ) const
{
	nSizeX = mWidth;
	nSizeZ = mDepth;
}

#pragma code_seg(".text$006BF320")
void cSC4Lot::GetBoundingRect(SC4Rect<int32_t> &sRect) const
{
	sRect.left = mCells.left;
	sRect.top = mCells.top;
	sRect.right = mCells.right;
	sRect.bottom = mCells.bottom;
}

#pragma code_seg(".text$006BF380")
uint32_t cSC4BusinessUnit::GetGZCLSID()
{
	return 0x4a232da8;
}

#pragma code_seg(".text$006C2020")
bool cSC4Lot::IsInitialized() const
{
	return mInitialized;
}

#pragma code_seg(".text$006C2060")
float cSC4Lot::GetAltitude() const
{
	return mAltitude;
}

#pragma code_seg(".text$006C2070")
float cSC4Lot::GetSlope() const
{
	return mSlope;
}
#pragma code_seg()
