// flags: o1
// cGZWinGrid::SetCellColors: one color of one cell; the cell and its format are made on first use.
#include "cGZWinGrid.h"
#include "cIGZFont.h"
#include "cRZSparseMatrixInsert.h"

#pragma code_seg(".text$009AC866")
bool cGZWinGrid::SetCellColors(int32_t column, int32_t row, int32_t index, uint32_t color)
{
	if (IsCellWithinBounds(column, row))
	{
		CellData **slot = 0;
		if (cells.GetCellPtr(column, row, &slot) && slot)
		{
			if (!(*slot)->format)
				(*slot)->format = new CellFormat;
			(*slot)->format->colors[index] = color;
		}
		else
		{
			CellData *newCell = new CellData;
			newCell->format = new CellFormat;
			newCell->format->colors[index] = color;
			cells.InsertCell(column, row, &newCell, 0);
		}
		RequestRedraw();
		return true;
	}
	return false;
}
#pragma code_seg()
