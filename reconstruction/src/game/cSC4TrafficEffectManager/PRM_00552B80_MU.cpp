#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$00552B80")
bool cSC4TrafficEffectManager::StopEffect(cSC4TrafficEffect *effect)
{
	for (std::list<cSC4TrafficEffect>::iterator it = effects.begin(), end = effects.end(); it != end; ++it)
	{
		cSC4TrafficEffect *current = &*it;
		if (effect == current)
		{
			ShutdownEffect(*current);
			effects.erase(it);
			break;
		}
	}
	return true;
}
#pragma code_seg()
