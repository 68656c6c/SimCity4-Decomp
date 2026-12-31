#include "SC4CellRegion.h"

#pragma code_seg(".text$006BAEE0")
template <> void SC4CellRegion<int32_t>::Grow(int corners)
{
	SC4Rect<int32_t> bounds = mBounds;
	bounds.Inflate(1);
	cRZCellMapBool grown(bounds.Width(), bounds.Height(), false);
	int offsetX = mBounds.left - bounds.left;
	int offsetZ = mBounds.top - bounds.top;
	for (int x = 0, lastX = mBounds.right - mBounds.left; x <= lastX; ++x)
	{
		for (int z = 0, lastZ = mBounds.bottom - mBounds.top; z <= lastZ; ++z)
		{
			if (mCells.GetValue(x, z))
			{
				grown.SetValue(x + offsetX, z + offsetZ, true);
				grown.SetValue(x + offsetX - 1, z + offsetZ, true);
				grown.SetValue(x + offsetX + 1, z + offsetZ, true);
				grown.SetValue(x + offsetX, z + offsetZ - 1, true);
				grown.SetValue(x + offsetX, z + offsetZ + 1, true);
				if (corners == 1)
				{
					grown.SetValue(x + offsetX - 1, z + offsetZ - 1, true);
					grown.SetValue(x + offsetX - 1, z + offsetZ + 1, true);
					grown.SetValue(x + offsetX + 1, z + offsetZ - 1, true);
					grown.SetValue(x + offsetX + 1, z + offsetZ + 1, true);
				}
			}
		}
	}
	mBounds = bounds;
	mCells.Swap(grown);
}
#pragma code_seg()
