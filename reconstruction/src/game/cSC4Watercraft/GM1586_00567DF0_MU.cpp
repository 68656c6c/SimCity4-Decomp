#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cSC4Watercraft.h"

extern cISC4City *g_b43cec_00567DF0;
extern cISTETerrain *g_b43cf4_00567DF0;

#pragma code_seg(".text$00567DF0")
bool cSC4Watercraft::OnLand()
{
	int32_t mapX, mapZ;
	g_b43cec_00567DF0->PositionToCell(currentPosition.x, currentPosition.z, mapX, mapZ);
	if (g_b43cec_00567DF0->CellIsInBounds(mapX, mapZ)) {
		cISTETerrain *terrain = g_b43cf4_00567DF0;
		float height = g_b43cf4_00567DF0->GetMaxSurfaceLevel(mapX, mapZ);
		if (terrain->GetSeaLevel() < height)
			return true;
	}
	return false;
}
#pragma code_seg()
