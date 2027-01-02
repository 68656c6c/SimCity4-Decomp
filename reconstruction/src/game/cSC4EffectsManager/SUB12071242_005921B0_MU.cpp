#include "cSC4EffectsManager.h"

#pragma code_seg(".text$005921B0")
// Makes the new effects active. Their components can be effects too, which are new ones again, so this is done up to ten times.
void cSC4EffectsManager::ActivateNewVisualEffects()
{
	if (!updating)
	{
		int tries = 10;
		while (!newVisualEffects.empty())
		{
			if (tries-- <= 0)
				break;
			int first = activeVisualEffects.size();
			activeVisualEffects.insert(activeVisualEffects.end(), newVisualEffects.begin(), newVisualEffects.end());
			newVisualEffects.clear();
			for (std::vector<unsigned long>::iterator index = activeVisualEffects.begin() + first; index != activeVisualEffects.end(); ++index)
				UpdateVisualEffect(visualEffects[*index], true);
		}
	}
}
#pragma code_seg()
