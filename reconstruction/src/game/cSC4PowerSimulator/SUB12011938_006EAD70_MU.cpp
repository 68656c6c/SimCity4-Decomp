#include "cISC4City.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006EAD70")
void cSC4PowerSimulator::GetNeighborhoodOfPoint(int32_t x, int32_t z, SC4Rect<int32_t> &cells) const
{
	if ((uint32_t)x > wireRadius)
		cells.left = x - wireRadius;
	else
		cells.left = 0;
	if ((uint32_t)z > wireRadius)
		cells.top = z - wireRadius;
	else
		cells.top = 0;
	if (x + wireRadius < (uint32_t)city->CellCountX())
		cells.right = x + wireRadius;
	else
		cells.right = city->CellCountX() - 1;
	if (z + wireRadius < (uint32_t)city->CellCountZ())
		cells.bottom = z + wireRadius;
	else
		cells.bottom = city->CellCountZ() - 1;
}
#pragma code_seg()
