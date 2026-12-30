// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009ADD09")
void cGZWinGrid::ResizeColumnToFitCellWindows(int32_t first, int32_t count)
{
	bool result = false;
	if (count)
	{
		cRZSparseMatrix<CellData *>::ColIterator end;
		end.cell = 0;
		end.matrix = &cells;
		CellFormatExtra *p;
		int32_t n = count;
		do
		{
			int32_t max = -1;
			cRZSparseMatrix<CellData *>::ColIterator it = cells.FindCol(first);
			end.row = cells.rows.end()._M_node;
			while (!(it == end))
			{
				CellData *rec = it.cell->value;
				if (rec && rec->type == 1)
				{
					cIGZWin *win = static_cast<cIGZWin *>(rec->value);
					if (win)
					{
						int32_t w = win->GetW();
						if (max == -1 || w > max)
							max = w;
					}
				}
				++it;
			}
			if (max != -1)
			{
				if (!columnFormats.GetCellPtr(first, 0, &p))
				{
					CellFormatExtra fmt;
					columnFormats.InsertCell(first, 0, &fmt, 0);
					if (!columnFormats.GetCellPtr(first, 0, &p))
						goto next;
				}
				if (p->sizeCachedActual == -1 || p->sizeCachedActual < max)
				{
					p->sizeCachedActual = (int16_t)max;
					result = true;
				}
			}
next:
			++first;
			--n;
		} while (n);
		if (result)
		{
			SetSizeCachedActualForRow(0, 0x7FFFFFFF, -1);
			layoutDirty = 1;
			RequestRedraw();
		}
	}
}
#pragma code_seg()
