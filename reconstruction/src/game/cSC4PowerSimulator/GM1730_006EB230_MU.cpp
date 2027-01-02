#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB230")
void cSC4PowerSimulator::AddChangedCells(const SC4Rect<int32_t> &cells)
{
	if (hasChangedCells)
	{
		changedCells.UnionRect(changedCells, cells);
		return;
	}
	hasChangedCells = true;
	isUpdateNeeded = true;
	changedCells = cells;
}
#pragma code_seg()
