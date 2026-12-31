// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg()

#pragma code_seg(".text$009ACC5A")
void cGZWinGrid::SetSizeCachedActualForRow(int32_t first, int32_t count, int32_t size)
{
	int32_t last = 0x7FFFFFFF;
	if (rowLimit != -1 && rowLimit != 0)
		last = rowLimit - 1;
	if (count == 0x7FFFFFFF)
	{
		count = 0x7FFFFFFF - first;
		if (first + count > last)
			count = last - first + 1;
		if (size == -1)
		{
			cRZSparseMatrix<CellFormatExtra> *formats = &rowFormats;
			cRZSparseMatrix<CellFormatExtra>::ColIterator it = formats->FindCol(0);
			cRZSparseMatrix<CellFormatExtra>::ColIterator end;
			end.cell = 0;
			end.matrix = formats;
			end.row = formats->rows.end()._M_node;
			for (; !(it == end); ++it)
				it.cell->value.sizeCachedActual = -1;
			return;
		}
	}
	if (count)
	{
		cRZSparseMatrix<CellFormatExtra> *formats = &rowFormats;
		CellFormatExtra *format;
		for (; count; ++first, --count)
		{
			if (!formats->GetCellPtr(0, first, &format))
			{
				if (size == -1)
					continue;
				CellFormatExtra newFormat;
				formats->InsertCell(0, first, &newFormat, 0);
				if (formats->GetCellPtr(0, first, &format))
					format->sizeCachedActual = static_cast<int16_t>(size);
				continue;
			}
			format->sizeCachedActual = static_cast<int16_t>(size);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
