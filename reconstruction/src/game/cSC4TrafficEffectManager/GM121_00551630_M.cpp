#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$00551630")
uint32_t cSC4TrafficEffectManager::GetPopulateFlags(int32_t x, int32_t z)
{
	uint32_t flags = 0;
	std::list<cSC4TrafficEffect>::iterator end = effects.end();
	std::list<cSC4TrafficEffect>::iterator it = effects.begin();
	while (it != end)
	{
		const cSC4TrafficEffect &effect = *it++;
		if (effect.closedCells.Contains(x, z))
			flags |= 1;
		if (effect.cells.Contains(x, z))
			flags |= 2;
	}
	return flags;
}
#pragma code_seg()
