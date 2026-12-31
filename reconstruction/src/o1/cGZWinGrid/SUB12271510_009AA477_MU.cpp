// flags: o1
// cGZWinGrid slot 44, AddCellToSelection: selects or deselects one cell.
#include "cGZWinGrid.h"

#pragma code_seg(".text$009AA477")
bool cGZWinGrid::AddCellToSelection(int32_t column, int32_t row, bool select)
{
	bool changed = false;
	if (GetCellIsSelected(column, row) != select)
	{
		CellCoordinates cell;
		cell.column = column;
		cell.row = row;
		int32_t count = selection.size();
		if (select)
		{
			if (count < maxSelection)
			{
				selection.push_back(cell);
				changed = true;
			}
		}
		else if (selectionRule == 0)
		{
			for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); )
			{
				if (column == it->column)
				{
					// a named iterator, as in the matched list walk of 0x008F8C5A (selection.erase(it++) gives other registers here)
					std::list<CellCoordinates>::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
		else if (selectionRule == 1)
		{
			for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); )
			{
				if (row == it->row)
				{
					std::list<CellCoordinates>::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
		else
		{
			for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); )
			{
				if (column == it->column && row == it->row)
				{
					std::list<CellCoordinates>::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
	}
	RequestRedraw();
	return changed;
}
#pragma code_seg()
