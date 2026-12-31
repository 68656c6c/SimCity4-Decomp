#include "cRZCellMapBool.h"

#pragma code_seg(".text$006BA840")
cRZCellMapBool &cRZCellMapBool::operator=(const cRZCellMapBool &o)
{
	if (this != &o)
	{
		DestroyData();
		mWidth = o.mWidth;
		mHeight = o.mHeight;
		mWordsPerColumn = o.mWordsPerColumn;
		mData = new uint32_t *[mWidth];
		for (uint32_t x = 0; x < mWidth; x++)
		{
			mData[x] = new uint32_t[mWordsPerColumn];
			for (uint32_t z = 0; z < mHeight; z++)
				SetValue(x, z, o.GetValue(x, z));
		}
	}
	return *this;
}
#pragma code_seg()
