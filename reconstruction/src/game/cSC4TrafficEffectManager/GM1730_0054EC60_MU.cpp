#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$0054EC60")
bool cSC4TrafficEffectManager::UpdateAreas(cSC4TrafficEffect &effect)
{
	int32_t x = effect.x, z = effect.z, radius = effect.radius;
	int32_t closedRadius = radius - 1;
	if (closedRadius < 0)
		closedRadius = 0;
	effect.closedCells.Set(x - closedRadius, z - closedRadius, x + closedRadius, z + closedRadius);
	effect.cells.Set(x - radius, z - radius, x + radius, z + radius);
	return true;
}
#pragma code_seg()
