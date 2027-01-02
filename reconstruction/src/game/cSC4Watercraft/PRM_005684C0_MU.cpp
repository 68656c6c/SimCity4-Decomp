#include "cSC4Watercraft.h"

#pragma code_seg(".text$005684C0")
int32_t cSC4Watercraft::Assist_DirLookup(int32_t index)
{
	if (static_cast<uint32_t>(index) >= travelPoints.size() - 2)
		return 0;
	int32_t dx = travelPoints[index + 1].x - travelPoints[index].x;
	int32_t dz = travelPoints[index + 1].z - travelPoints[index].z;
	if (dx == -1 && dz == -1)
		return 0;
	if (dx == 0 && dz == -1)
		return 1;
	if (dx == 1 && dz == -1)
		return 2;
	if (dx == 1 && dz == 0)
		return 3;
	if (dx == 1 && dz == 1)
		return 4;
	if (dx == 0 && dz == 1)
		return 5;
	if (dx == -1 && dz == 1)
		return 6;
	if (dx == -1 && dz == 0)
		return 7;
	return 0;
}
#pragma code_seg()
