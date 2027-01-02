#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00593B90")
void cSC4EffectsManager::UpdateActiveVisualEffects()
{
	if (cityRunning)
	{
		for (std::vector<unsigned long>::iterator index = activeVisualEffects.begin(); index != activeVisualEffects.end(); index++)
			UpdateVisualEffect(visualEffects[*index], false);
		ActivateNewVisualEffects();
	}
}
#pragma code_seg()
