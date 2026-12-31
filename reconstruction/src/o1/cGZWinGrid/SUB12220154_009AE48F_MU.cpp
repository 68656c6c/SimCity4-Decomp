// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AE48F")
bool cGZWinGrid::ScrollCellsVertically(int32_t amount)
{
	int32_t old = scrollY;
	if ((rowLimit != -1 && rowLimit != 0) || !(flags & 0x10000))
	{
		int32_t count = rowLimit;
		if (!(flags & 0x10000))
		{
			cRZRect r(0, 0, 0, 0);
			GetCellUsedRange(r);
			count = r.bottom + 1;
		}
		scrollY += amount;
		if (scrollY >= count)
			scrollY = count - 1;
		if (scrollY < 0)
			scrollY = 0;
		if (scrollY > 0)
		{
			int32_t total = 0;
			while (scrollY >= 0 && total < cellHeight)
			{
				total = 0;
				for (int32_t row = scrollY; row < count; ++row)
				{
					total += GetRowHeightInternal(row);
					if (total >= cellHeight)
						break;
				}
				if (total < cellHeight)
					--scrollY;
			}
		}
	}
	else
		scrollY = old + amount;
	if (scrollY < 0)
		scrollY = 0;
	if (old != scrollY)
	{
		RequestRedraw();
		layoutDirty = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
