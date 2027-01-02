// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009A8F7A")
void cGZWinGrid::DoCellWindowMove(CellData *data)
{
	if (data->type == 1)
	{
		cIGZWin *win = static_cast<cIGZWin *>(data->value);
		std::set<CellData>::iterator end = windowCells.end();
		for (std::set<CellData>::iterator it = windowCells.begin(); it != end; ++it)
		{
			CellData &cell = const_cast<CellData &>(*it);
			if (cell.type == 1 && cell.value == win)
			{
				cell.column = data->column;
				cell.row = data->row;
				break;
			}
		}
	}
}
#pragma code_seg()
