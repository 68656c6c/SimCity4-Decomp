// flags: o1
// cGZWinGrid::ClearCellFormat: releases the font of a cell format, frees the format, and removes the cell when it has no value.
#include "cGZWinGrid.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009AB8FE")
bool cGZWinGrid::ClearCellFormat(int32_t column, int32_t row)
{
	bool changed = false;
	CellData **slot = 0;
	if (cells.GetCellPtr(column, row, &slot) && slot)
	{
		CellFormat *cellFormat = (*slot)->format;
		if (cellFormat)
		{
			if (cellFormat->font)
			{
				cellFormat->font->Release();
				changed = true;
			}
			delete (*slot)->format;
			(*slot)->format = 0;
			if ((*slot)->value == 0)
			{
				cells.RemoveCell(column, row, 0);
				changed = true;
			}
			if (changed)
				layoutDirty = true;
		}
	}
	RequestRedraw();
	return true;
}
#pragma code_seg()
