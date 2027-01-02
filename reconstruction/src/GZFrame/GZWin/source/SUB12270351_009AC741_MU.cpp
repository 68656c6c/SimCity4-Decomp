// flags: o1
// cGZWinGrid::SetCellFont: the font of one cell; the cell and its format are made on first use.
#include "cGZWinGrid.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009AC741")
bool cGZWinGrid::SetCellFont(int32_t column, int32_t row, cIGZFont *font)
{
	if (IsCellWithinBounds(column, row))
	{
		bool changed = false;
		CellData **slot = 0;
		if (font)
		{
			font->AddRef();
			changed = true;
		}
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
			}
			else
				(*slot)->format = new CellFormat;
			(*slot)->format->font = font;
		}
		else
		{
			CellData *newCell = new CellData;
			CellFormat *cellFormat = new CellFormat;
			newCell->format = cellFormat;
			cellFormat->font = font;
			cells.InsertCell(column, row, &newCell, 0);
		}
		if (changed)
		{
			layoutDirty = true;
			RequestRedraw();
		}
		return true;
	}
	return false;
}
#pragma code_seg()
