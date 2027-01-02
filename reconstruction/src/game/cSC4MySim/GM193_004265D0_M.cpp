#include "cISTETerrain.h"
#include "cSC4MySim.h"

extern cISTETerrain *gTerrain;   // 0x00B43CF4

#pragma code_seg(".text$004265D0")
bool cSC4MySim::GetLocation(float *position) const
{
	if (!mDispatch)
		return false;
	cSC4MySimDispatch::cLocation location(mDispatch->GetCurrentLocation());
	if (location.mCellX < 0 || location.mCellZ < 0)
		return false;
	position[0] = location.mX;
	position[1] = 0;
	position[2] = location.mZ;
	if (gTerrain)
		position[1] = gTerrain->GetAltitude(location.mX, location.mZ);
	return true;
}
#pragma code_seg()
