#include "cSC4Lot.h"

#pragma code_seg(".text$006BF560")
void cSC4Lot::GetCenter(float *fCenter) const
{
	// a cell is 16 wide
	float top = (float)(mCells.top << 4);
	float bottom = (float)((mCells.bottom + 1) * 16);
	float right = (float)((mCells.right + 1) * 16);
	float left = (float)(mCells.left << 4);
	fCenter[0] = (left + right) * 0.5f;
	fCenter[1] = mAltitude;
	fCenter[2] = (bottom + top) * 0.5f;
}
#pragma code_seg()
