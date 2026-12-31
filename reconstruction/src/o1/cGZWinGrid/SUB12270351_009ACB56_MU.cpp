// flags: o1
// cGZWinGrid slot 94, SetCellBorder: the border byte and the border width of one
// cell's format; the cell and its format are made on first use.
#include "cGZWinGrid.h"
#include "cIGZFont.h"

// (the entry's place, 0 when the cell has none. The lookup's out-pointer and the new entry's pointer share one
// stack slot in the original, so the lookup has its own scope.)
// codegen-only: __forceinline, cl does not expand it by itself at /O1 (plain inline tested, 0.058; GetCellPtr
// written out in the caller 0.082)
__forceinline cIGZWinGrid::CellData **FindCell(cRZSparseMatrix<cIGZWinGrid::CellData *> &cells, int32_t column, int32_t row)
{
	cIGZWinGrid::CellData **place = 0;
	if (!cells.GetCellPtr(column, row, &place))
		return 0;
	return place;
}

#pragma code_seg(".text$009ACB56")
bool cGZWinGrid::SetCellBorder(int32_t column, int32_t row, int32_t border, int32_t width)
{
	if (IsCellWithinBounds(column, row))
	{
		CellData **slot = FindCell(cells, column, row);
		if (slot)
		{
			if (!(*slot)->format)
				(*slot)->format = new CellFormat;
			(*slot)->format->border = border;
			(*slot)->format->borderWidth = width;
		}
		else
		{
			CellData *entry = new CellData;
			CellData *value = entry;
			entry->format = new CellFormat;
			entry->format->border = border;
			entry->format->borderWidth = width;
			cells.InsertCell(column, row, &value, 0);
		}
		RequestRedraw();
		return true;
	}
	return false;
}
#pragma code_seg()
