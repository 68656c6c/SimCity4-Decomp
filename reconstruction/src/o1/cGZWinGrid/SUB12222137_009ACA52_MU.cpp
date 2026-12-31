// flags: o1
// cGZWinGrid slot 93, SetCellAlignment: the two alignment bytes of one
// cell's format; the cell and its format are made on first use.
#include "cGZWinGrid.h"
#include "cIGZFont.h"

// (the entry's place, 0 when the cell has none. The lookup's out-pointer and the new entry's pointer share one
// stack slot in the original, so the lookup has its own scope.)
// codegen-only: __forceinline, cl does not expand it by itself at /O1 (plain inline tested, 0.058; GetCellPtr
// written out in the caller 0.163)
__forceinline cIGZWinGrid::CellData **FindCell(cRZSparseMatrix<cIGZWinGrid::CellData *> &cells, int32_t column, int32_t row)
{
	cIGZWinGrid::CellData **place = 0;
	if (!cells.GetCellPtr(column, row, &place))
		return 0;
	return place;
}

#pragma code_seg(".text$009ACA52")
bool cGZWinGrid::SetCellAlignment(int32_t column, int32_t row, int32_t horizontal, int32_t vertical)
{
	if (IsCellWithinBounds(column, row))
	{
		CellData **slot = FindCell(cells, column, row);
		if (slot)
		{
			if (!(*slot)->format)
				(*slot)->format = new CellFormat;
			(*slot)->format->alignment = horizontal;
			(*slot)->format->verticalAlignment = vertical;
		}
		else
		{
			CellData *entry = new CellData;
			CellData *value = entry;
			entry->format = new CellFormat;
			entry->format->alignment = horizontal;
			entry->format->verticalAlignment = vertical;
			cells.InsertCell(column, row, &value, 0);
		}
		RequestRedraw();
		return true;
	}
	return false;
}
