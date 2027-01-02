// flags: o1
// cGZWinGrid::DoArrowKey: moves the selection one cell with an arrow key (0x25 left, 0x26 up, 0x27
// right, 0x28 down) and scrolls the new cell into view.
#include "cGZWinGrid.h"
#include "cGZMessage.h"
#include "cIGZMessageTarget.h"

#pragma code_seg(".text$009A85B6")
void cGZWinGrid::DoArrowKey(uint32_t key, uint32_t modifiers)
{
	bool extend = (modifiers & 1) != 0;
	CellCoordinates cell;
	cell.column = 0;
	cell.row = 1;
	cRZRect used(0, 0, 0, 0);
	GetCellUsedRange(used);
	if (!selection.empty())
		cell = selection.back();
	if (key == 0x25)
	{
		if (cell.column <= 0)
		{
			PlaySoundA(2);
			return;
		}
		--cell.column;
	}
	else if (key == 0x26)
	{
		if (cell.row <= 0)
		{
			PlaySoundA(2);
			return;
		}
		--cell.row;
	}
	else if (key == 0x27)
	{
		int32_t limit = columnLimit;
		if ((limit != -1 && limit != 0) || !(flags & 0x8000))
		{
			int32_t count = limit;
			if (!(flags & 0x8000))
				count = used.right + 1;
			if (cell.column < count - 1)
				++cell.column;
			else if (flags & 0x8000)
			{
				PlaySoundA(2);
				return;
			}
		}
		else
			++cell.column;
	}
	else if (key == 0x28)
	{
		int32_t limit = rowLimit;
		if ((limit != -1 && limit != 0) || !(flags & 0x10000))
		{
			int32_t count = limit;
			if (!(flags & 0x10000))
				count = used.bottom + 1;
			if (cell.row >= count - 1)
			{
				if (flags & 0x10000)
				{
					PlaySoundA(2);
					return;
				}
			}
			else
				++cell.row;
		}
		else
			++cell.row;
	}

	else
		return;
	if (!selection.empty() && !extend)
		selection.clear();
	cGZMessage msg = { 0x9A1552D2, reinterpret_cast<uint32_t>(this), reinterpret_cast<uint32_t>(&cell), 0 };
	SendMsg(notificationTarget, msg);
	AddCellToSelection(cell.column, cell.row, true);
	switch (key)
	{
	case 0x28:
		if (cell.row >= scrollY + visibleRows)
			ScrollToRow((int32_t)(cell.row - visibleRows + 1.0f));
		break;
	case 0x27:
		if (cell.column >= scrollX + visibleColumns)
			ScrollToColumn((int32_t)(cell.column - visibleColumns + 1.0f));
		break;
	case 0x26:
		if (cell.row < scrollY)
			ScrollToRow(cell.row);
		break;
	case 0x25:
		if (cell.column < scrollX)
			ScrollToColumn(cell.column);
		break;
	}
	SetScrollBarValues();
	layoutDirty = true;
	RequestRedraw();
}
#pragma code_seg()
