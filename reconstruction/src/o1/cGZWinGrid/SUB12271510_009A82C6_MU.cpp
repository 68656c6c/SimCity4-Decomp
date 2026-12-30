// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$009A82C6")
bool cGZWinGrid::TestForPossibleScrollBarAdditionOrRemoval()
{
	if (flags & 4)
	{
		if (!((rowLimit == -1 || rowLimit == 0) && (flags & 0x10000)))
		{
			int32_t cellCount = rowLimit;
			if (!(flags & 0x10000))
			{
				cRZRect used(0, 0, 0, 0);
				GetCellUsedRange(used);
				cellCount = used.bottom + 1;
			}
			if (cellCount > visibleRows)
			{
				if (!scrollBarV)
					AddScrollBar(true, false);
			}
			else
			{
				if (scrollBarV)
					RemoveScrollBar(true, false);
			}
		}
		else
		{
			if (!scrollBarV)
				AddScrollBar(true, false);
		}
	}
	if (flags & 2)
	{
		if (!((rowLimit == -1 || rowLimit == 0) && (flags & 0x10000)))
		{
			int32_t cellCount = columnLimit;
			if (!(flags & 0x10000))
			{
				cRZRect used(0, 0, 0, 0);
				GetCellUsedRange(used);
				cellCount = used.right + 1;
			}
			if (cellCount > visibleColumns)
			{
				if (!scrollBarH)
					AddScrollBar(false, true);
			}
			else
			{
				if (scrollBarH)
					RemoveScrollBar(false, true);
			}
		}
		else
		{
			if (!scrollBarH)
				AddScrollBar(false, true);
		}
	}
	if (scrollBarV || scrollBarH)
	{
		SetScrollBarValues();
		SetScrollBarPositions();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
