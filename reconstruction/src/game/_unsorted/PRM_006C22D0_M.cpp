#include "cSC4Lot.h"

#pragma code_seg(".text$006C22D0")
SC4Rect<int32_t> cSC4Lot::GetSourceCells()
{
	return SC4Rect<int32_t>(mCells.left, mCells.top, mCells.right, mCells.bottom);
}
#pragma code_seg()
