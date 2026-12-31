// flags: o1
// cGZWinGrid::PlaceAllCellWindows: moves the windows of the visible cells to their cells and hides the others.
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AA991")
void cGZWinGrid::PlaceAllCellWindows()
{
	if (!IsInitialized())
		return;
	cRZRect visible;
	GetCellVisibleRange(visible);
	std::set<CellData>::iterator end = windowCells.end();
	std::set<CellData>::iterator it = windowCells.begin();
	for (; it != end; ++it)
	{
		if (it->type == 1)
		{
			CellData **slot;
			if (cells.GetCellPtr(it->column, it->row, &slot))
			{
				CellData *cell = *slot;
				if (cell)
				{
					cIGZWin *win = static_cast<cIGZWin *>(cell->value);
					if (win)
					{
						if (visible.ContainsInclusive(cell->column, cell->row))
						{
							cRZRect r;
							GetCellRect(cell->column, cell->row, r);
							r.left += cellGutters[0];
							r.top += cellGutters[1];
							r.right -= cellGutters[2];
							r.bottom -= cellGutters[3];
							win->ShowWindow();
							win->GZWinMoveTo(r.left, r.top);
							if (cell->flags & 1)
								win->SetW(r.right - r.left);
							if (cell->flags & 2)
								win->SetH(r.bottom - r.top);
						}
						else
							win->HideWindow();
					}
				}
			}
		}
	}
}
#pragma code_seg()
