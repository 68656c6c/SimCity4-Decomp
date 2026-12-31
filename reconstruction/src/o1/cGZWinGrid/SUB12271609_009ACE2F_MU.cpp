// flags: o1
// cGZWinGrid::SetCellExtraData: the extra data of one cell, a plain pointer; the cell is made if there is none and the data is not null.
#include "cGZWinGrid.h"
#include "cIGZFont.h"
#include "cRZSparseMatrixInsert.h"

#pragma code_seg(".text$009ACE2F")
bool cGZWinGrid::SetCellExtraData(int32_t column, int32_t row, void *data)
{
	extraDataKind = 1;
	if (IsCellWithinBounds(column, row))
	{
		CellData **slot;
		if (cells.GetCellPtr(column, row, &slot))
		{
			if (*slot)
			{
				(*slot)->extraData = static_cast<cIGZUnknown *>(data);
				return true;
			}
		}
		else
		{
			if (data)
			{
				CellData *newCell = new CellData;
				newCell->extraData = static_cast<cIGZUnknown *>(data);
				cells.InsertCell(column, row, &newCell, 0);
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
