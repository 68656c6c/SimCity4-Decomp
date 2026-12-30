// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AD817")
bool cGZWinGrid::ScrollCellsHorizontally(int32_t amount)
{
	int32_t old = scrollX;
	if ((columnLimit != -1 && columnLimit != 0) || !(flags & 0x8000))
	{
		int32_t count = columnLimit;
		if (!(flags & 0x10000))
		{
			cRZRect r(0, 0, 0, 0);
			GetCellUsedRange(r);
			count = r.right + 1;
		}
		scrollX += amount;
		if (scrollX >= count)
			scrollX = count - 1;
		if (scrollX < 0)
			scrollX = 0;
		if (scrollX > 0)
		{
			int32_t total = 0;
			while (scrollX >= 0 && total < cellWidth)
			{
				total = 0;
				for (int32_t column = scrollX; column < count; ++column)
				{
					total += GetColumnWidthInternal(column);
					if (total >= cellWidth)
						break;
				}
				if (total < cellWidth)
					--scrollX;
			}
		}
	}
	else
		scrollX = old + amount;
	if (scrollX < 0)
		scrollX = 0;
	if (old != scrollX)
	{
		RequestRedraw();
		layoutDirty = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
