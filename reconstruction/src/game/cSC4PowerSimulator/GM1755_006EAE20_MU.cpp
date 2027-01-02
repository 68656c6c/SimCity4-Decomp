#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EAE20")
void cSC4PowerSimulator::ExpandRectToIncludeNeighborhood(SC4Rect<int32_t> &cells) const
{
	if ((uint32_t)cells.left > wireRadius)
		cells.left -= wireRadius;
	else
		cells.left = 0;
	if ((uint32_t)cells.top > wireRadius)
		cells.top -= wireRadius;
	else
		cells.top = 0;
	if (cells.right + wireRadius < (uint32_t)city->CellCountX())
		cells.right += wireRadius;
	else
		cells.right = city->CellCountX() - 1;
	if (cells.bottom + wireRadius < (uint32_t)city->CellCountZ())
		cells.bottom += wireRadius;
	else
		cells.bottom = city->CellCountZ() - 1;
}
#pragma code_seg()
