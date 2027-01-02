// flags: o1
// cGZWinGrid::CopyCellData: copies or moves what one cell holds to another cell.
#include "cGZWinGrid.h"
#include <stddef.h>

#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$009AD512")
bool cGZWinGrid::CopyCellData(int32_t fromColumn, int32_t fromRow, int32_t toColumn, int32_t toRow, bool copy)
{
	if (IsCellWithinBounds(fromColumn, fromRow))
	{
	if (fromColumn == toColumn && fromRow == toRow)
		return true;
	CellData *source = NULL;
	if (IsCellWithinBounds(toColumn, toRow))
	{
		CellData **cell;
		if (copy)
		{
			if (!cells.GetCellPtr(fromColumn, fromRow, &cell))
				goto clear;
			source = *cell;
		}
		else
			cells.RemoveCell(fromColumn, fromRow, &source);
		if (source)
		{
			CellData *dest;
			if (cells.GetCellPtr(toColumn, toRow, &cell))
				dest = *cell;
			else
			{
				dest = new CellData;
				cell = reinterpret_cast<CellData **>(dest);
				cells.InsertCell(toColumn, toRow, reinterpret_cast<CellData **>(&cell), NULL);
			}
			if (copy)
				CopyCellData(fromColumn, fromRow, source, toColumn, toRow, dest);
			else
			{
				DisposeOfCellData(toColumn, toRow, dest, false);
				*dest = *source;
				int32_t *pos = &dest->column;
				pos[0] = toColumn;
				pos[1] = toRow;
				if (dest->type == 1)
					DoCellWindowMove(dest);
				delete source;
			}
			return true;
		}
	clear:
		ClearCell(toColumn, toRow);
	}
	else if (!copy)
		ClearCell(fromColumn, fromRow);
	return true;
	}
	return false;
}
#pragma code_seg()
