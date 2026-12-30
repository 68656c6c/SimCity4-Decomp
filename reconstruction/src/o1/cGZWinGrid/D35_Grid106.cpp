// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AE813")
bool cGZWinGrid::GetCellRect(int32_t column, int32_t row, cRZRect &rect)
{
	int32_t z = 0;
	rect.left = GetColumnWidth(z, column);
	rect.right = GetColumnWidthInternal(column) + rect.left;
	int32_t offsetX;
	if (scrollX != z)
		offsetX = GetColumnWidth(z, scrollX);
	else
		offsetX = z;
	rect.top = GetRowHeight(0, row);
	rect.bottom = GetRowHeightInternal(row) + rect.top;
	int32_t offsetY;
	if (scrollY)
		offsetY = GetRowHeight(0, scrollY);
	else
		offsetY = 0;
	rect.Offset(-offsetX, -offsetY);
	cRZRect area;
	GetCellArea(area);
	rect.Offset(area.left, area.top);
	return true;
}

#pragma code_seg()
