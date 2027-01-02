#include "cSC4Lot.h"
#include "cISC4LandValueSimulator.h"

extern cISC4LandValueSimulator *DAT_00b43d88;

#pragma code_seg(".text$006BFC60")
int64_t cSC4Lot::GetLandValue() const
{
	cISC4LandValueSimulator *simulator = DAT_00b43d88;
	int64_t sum = 0;
	for (int32_t z = mCells.top; z <= mCells.bottom; z++)
	{
		for (int32_t x = mCells.left; x <= mCells.right; x++)
			sum += simulator->GetLandValue(z, x);   // the row comes first in the original too (0x006BFC9A)
	}
	return sum;
}
#pragma code_seg()
