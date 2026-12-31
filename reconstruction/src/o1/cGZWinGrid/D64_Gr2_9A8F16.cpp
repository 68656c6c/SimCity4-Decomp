// flags: o1
#include "cGZWinGrid.h"

#pragma optimize("y", off)
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$009A8F16")
bool cGZWinGrid::IsWindowACellWindow(cIGZWin *win, uint32_t id, int32_t *column, int32_t *row)
{
	for (std::set<CellData>::iterator it = windowCells.begin(); it != windowCells.end(); ++it)
	{
		cIGZWin *cellWindow = static_cast<cIGZWin *>(it->value);
		if ((win && win == cellWindow) || (!win && cellWindow->GetID() == id))
		{
			if (column)
				*column = it->column;
			if (row)
				*row = it->row;
			return true;
		}
	}
	return false;
}
#pragma code_seg()
#pragma optimize("", on)
