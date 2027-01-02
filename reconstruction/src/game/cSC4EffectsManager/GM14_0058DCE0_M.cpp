#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058DCE0")
// Stops the effects that only the manager still holds.
void cSC4EffectsManager::KillOrphanedEffects()
{
	std::vector<unsigned long>::iterator index = activeVisualEffects.begin();
	playingEffectCount = 0;
	updating = true;
	for (; index != activeVisualEffects.end(); ++index)
	{
		cSC4VisualEffect *effect = visualEffects[*index];
		if (effect->refCount == 1)
			effect->Stop(1);
	}
}
#pragma code_seg()
