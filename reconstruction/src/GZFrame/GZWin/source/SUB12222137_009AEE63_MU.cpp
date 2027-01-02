// flags: o1
// cGZWinGrid::RecalculateAll: how many columns and rows (the last one partly) fit in the cell area.
#include "cGZWinGrid.h"
#include <math.h>

extern int32_t gGridUpdateDepth;   // 0x00BAC064

#pragma code_seg(".text$009AEE63")
bool cGZWinGrid::RecalculateAll()
{
	if (gGridUpdateDepth >= 2)
		return true;
	++gGridUpdateDepth;
	if (pauseCount <= 0 && IsInitialized())
	{
		cRZRect grid, cellArea;
		GetGridArea(grid);
		GetCellArea(cellArea);
		gridWidth = grid.Width();
		gridHeight = grid.Height();
		cellWidth = cellArea.Width();
		cellHeight = cellArea.Height();
		{
			visibleColumns = 0;
			int32_t total = 0;
			int32_t index = scrollX;
			int32_t limit = (columnLimit == -1 || columnLimit == 0) ? 0x7FFFFFFF : columnLimit;
			if (!(flags & 0x8000))
			{
				cRZRect used(0, 0, 0, 0);
				GetCellUsedRange(used);
				if (used.right <= limit)
					limit = used.right + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += GetColumnWidthInternal(index);
				if (total > cellWidth)
				{
					float part = ((float)cellWidth - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleColumns += part;
					break;
				}
				visibleColumns += 1.0f;
			}
		}
		{
			visibleRows = 0;
			int32_t total = 0;
			int32_t index = scrollY;
			int32_t limit = (rowLimit == -1 || rowLimit == 0) ? 0x7FFFFFFF : rowLimit;
			if (!(flags & 0x10000))
			{
				cRZRect used(0, 0, 0, 0);
				GetCellUsedRange(used);
				if (used.bottom <= limit)
					limit = used.bottom + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += GetRowHeightInternal(index);
				if (total > cellHeight)
				{
					float part = ((float)cellHeight - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleRows += part;
					break;
				}
				visibleRows += 1.0f;
			}
		}
		int32_t before = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		TestForPossibleScrollBarAdditionOrRemoval();
		int32_t after = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		if (before != after)
			RecalculateAll();
		if (gGridUpdateDepth == 1)
			PlaceAllCellWindows();
	}
	--gGridUpdateDepth;
	layoutDirty = false;
	return true;
}
#pragma code_seg()
