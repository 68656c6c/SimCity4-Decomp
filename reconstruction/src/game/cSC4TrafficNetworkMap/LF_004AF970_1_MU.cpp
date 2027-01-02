#include "cSC4TrafficNetworkMap.h"

extern float DAT_00a8fdf4_004AF970;

// the next lower cell: the added number leaves the rounded value in the low bits of the float
#define FLOOR_TO_CELL_004AF970(cell, value) { float scaled = (value) * 0.0625f; float rounded = (scaled - 0.5f) + DAT_00a8fdf4_004AF970; int i = *(int *)&rounded + 0xb4c00000; if (scaled == (float)(i + 1)) i = i + 1; cell = i; }

#pragma code_seg(".text$004AF970")
cISC4NetworkOccupant *cSC4TrafficNetworkMap::FindNetworkOccupant(const float *position) const
{
	cISC4NetworkOccupant *occupant = 0;
	if (position)
	{
		int x, z;
		FLOOR_TO_CELL_004AF970(x, position[0]);
		FLOOR_TO_CELL_004AF970(z, position[2]);
		occupant = FindNetworkOccupant(x, z);
	}
	return occupant;
}
#pragma code_seg()
