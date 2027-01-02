// flags: o1
// cGZWinGrid::GetSelection: the first selected cell.
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009A87DC")
bool cGZWinGrid::GetSelection(int32_t &column, int32_t &row)
{
	if (!selection.empty())
	{
		column = selection.begin()->column;
		row = selection.begin()->row;
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
