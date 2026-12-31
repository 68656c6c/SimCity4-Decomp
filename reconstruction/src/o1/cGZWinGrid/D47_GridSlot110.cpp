// flags: o1
#include <math.h>
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg()

#pragma code_seg(".text$009A7C69")
bool cGZWinGrid::DoCursorHitTest(int32_t x, int32_t z, CursorHitTestResult &result, CellCoordinates &cell)
{
	result.value = 0;
	cell.column = 0;
	cell.row = 0;
	cRZRect area, r;
	GetGridArea(area);
	if (area.ContainsInclusive(x, z))
	{
		GetCellArea(r);
		if (r.ContainsInclusive(x, z))
		{
			result.value = 5;
			goto locate;
		}
		if ((flags & 8) && (flags & 0x10))
		{
			bool inRows = z >= gutters[1] && z < headerSizes[0];
			bool inColumns = x >= gutters[0] && x < headerSizes[1];
			if (inRows && !inColumns)
			{
				result.value = 3;
				goto locate;
			}
			else if (!inRows && inColumns)
			{
				result.value = 2;
				goto locate;
			}
			else if (inRows && inColumns)
				result.value = 4;
		}
	}
	else
		result.value = 1;
	if (result.value != 5 && result.value != 3 && result.value != 2)
		goto done;
locate:
	{
		int32_t column = scrollX;
		double dColumn = ceil((double)visibleColumns);
		int32_t endColumn = (int32_t)dColumn + scrollX;
		for (; column < endColumn; ++column)
		{
			GetCellRect(column, 0, r);
			if (x < r.right)
			{
				cell.column = column;
				break;
			}
		}
		int32_t row = scrollY;
		double dRow = ceil((double)visibleRows);
		int32_t endRow = (int32_t)dRow + scrollY;
		for (; row < endRow; ++row)
		{
			GetCellRect(0, row, r);
			if (z < r.bottom)
			{
				cell.row = row;
				break;
			}
		}
		if (result.value == 3)
			cell.row = 0;
		else if (result.value == 2)
			cell.column = 0;
	}
done:
	return result.value != 0;
}

#pragma code_seg()
