// NM 00695610: code bytes identical with the 0.0625f scale as a TU-static float (static float DAT_00b0d1dc = 0.0625f; same header static as gCellsPerUnit 0xB07F28). check.py UNPLACED: non-COMDAT .data static (tool limitation). Before: 10 diff lines; after: 0 (UNPLACED).
#include "SC4Rect.h"
#include "cSC4BuildingDevelopmentSimulator.h"

static float DAT_00b0d1dc = 0.0625f;   // cells per unit of length

#pragma code_seg(".text$00695610")
void cSC4BuildingDevelopmentSimulator::GetStandardCityCellArea(const SC4Rect<float> &area, SC4Rect<int32_t> &cells) const
{
	cells.left = static_cast<int>(DAT_00b0d1dc * area.left);
	cells.top = static_cast<int>(DAT_00b0d1dc * area.top);
	cells.right = static_cast<int>(DAT_00b0d1dc * area.right);
	cells.bottom = static_cast<int>(DAT_00b0d1dc * area.bottom);
	if (cells.left < 0) cells.left = 0;
	if (cells.top < 0) cells.top = 0;
	if (cells.right >= cellCountX) cells.right = cellCountX - 1;
	if (cells.bottom >= cellCountZ) cells.bottom = cellCountZ - 1;
}
#pragma code_seg()
