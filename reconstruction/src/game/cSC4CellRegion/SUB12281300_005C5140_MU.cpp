#include <algorithm>
#include "SC4CellRegion.h"

#pragma code_seg(".text$005C5140")
// Grows the region to include the given cells and sets or clears all of them.
template <> void SC4CellRegion<int32_t>::AddRect(const SC4Rect<int32_t> &cells, bool value)
{
	SC4Rect<int32_t> bounds(std::min(cells.left, mBounds.left), std::min(cells.top, mBounds.top),
		std::max(cells.right, mBounds.right), std::max(cells.bottom, mBounds.bottom));
	if (bounds.left != mBounds.left || bounds.top != mBounds.top || bounds.right != mBounds.right || bounds.bottom != mBounds.bottom)
	{
		cRZCellMapBool grown(bounds.Width(), bounds.Height(), false);
		int32_t offsetX = mBounds.left - bounds.left;
		int32_t offsetZ = mBounds.top - bounds.top;
		for (int32_t x = 0, lastX = mBounds.right - mBounds.left; x <= lastX; ++x)
			for (int32_t z = 0, lastZ = mBounds.bottom - mBounds.top; z <= lastZ; ++z)
				if (mCells.GetValue(x, z))
					grown.SetValue(x + offsetX, z + offsetZ, true);
		mBounds = bounds;
		mCells.Swap(grown);
	}
	for (int32_t x = cells.left - mBounds.left, lastX = cells.right - mBounds.left; x <= lastX; ++x)
		for (int32_t z = cells.top - mBounds.top, lastZ = cells.bottom - mBounds.top; z <= lastZ; ++z)
			mCells.SetValue(x, z, value);
}
#pragma code_seg()
