#include "cISC4ZoneManager.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EB350")
bool cSC4PowerSimulator::CellChanged(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
	SC4Rect<int32_t> cells;
	cells.left = left;
	cells.right = right;
	cells.top = top;
	cells.bottom = bottom;
	ExpandRectToIncludeNeighborhood(cells);
	if ((int8_t)zoneManager->GetZoneType(left, top))   // only the low byte is tested
	{
		SetWireBits(cells);
		AddChangedCells(cells);
		return true;
	}
	AddChangedCells(cells);
	return true;
}
#pragma code_seg()
