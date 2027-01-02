#include "cSC4TrafficAutomataManager.h"

extern bool DAT_00b21b9c;

#pragma code_seg(".text$00553300")
void cSC4TrafficAutomataManager::DoAnimationTick(uint32_t time, float elapsed)
{
	effectManager.Update();
	if (maxAutomata > 0 && !isPaused && !DAT_00b21b9c)
	{
		if (isActive)
			PopulateVisibleArea(elapsed);
		if (!responseAutomata.empty())
			UpdateResponseList(elapsed);
	}
	cSC4AutomataManager::DoAnimationTick(time, elapsed);
}
#pragma code_seg()
