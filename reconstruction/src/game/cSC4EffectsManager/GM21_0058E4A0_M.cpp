#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058E4A0")
void cSC4EffectsManager::DoRotationChanged()
{
	std::vector<unsigned long>::iterator index = activeVisualEffects.begin();
	while (index != activeVisualEffects.end())
	{
		cSC4VisualEffect *effect = visualEffects[*index];
		if (effect->flags & 1)
			effect->SetSourceTransform(effect->sourceTransform);
		index++;
	}
}
#pragma code_seg()
