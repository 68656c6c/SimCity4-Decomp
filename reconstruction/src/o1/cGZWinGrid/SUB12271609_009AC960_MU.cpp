// flags: o1
// cGZWinGrid::SetCellWrapping: whether the text of one cell wraps; the cell and its format are made on first use.
#include "cGZWinGrid.h"
#include "cIGZFont.h"
#include "cRZSparseMatrixInsert.h"

#pragma code_seg(".text$009AC960")
bool cGZWinGrid::SetCellWrapping(int32_t column, int32_t row, int32_t wrap)
{
	if (IsCellWithinBounds(column, row))
	{
		CellData **slot = 0;
		if (cells.GetCellPtr(column, row, &slot) && slot)
		{
			if (!(*slot)->format)
				(*slot)->format = new CellFormat;
			(*slot)->format->wrap = static_cast<uint8_t>(wrap);
		}
		else
		{
			CellData *newCell = new CellData;
			newCell->format = new CellFormat;
			newCell->format->wrap = static_cast<uint8_t>(wrap);
			cells.InsertCell(column, row, &newCell, 0);
		}
		RequestRedraw();
		return true;
	}
	return false;
}
#pragma code_seg()
