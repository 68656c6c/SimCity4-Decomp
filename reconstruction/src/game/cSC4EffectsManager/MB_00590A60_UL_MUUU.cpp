#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00590A60")
cSC4VisualEffect *cSC4EffectsManager::NewVisualEffect()
{
	if (!unusedVisualEffects.empty())
	{
		newVisualEffects.push_back(unusedVisualEffects.back());
		unusedVisualEffects.pop_back();
		return visualEffects[newVisualEffects.back()];
	}
	cSC4VisualEffect *effect = new cSC4VisualEffect;
	effect->manager = this;
	newVisualEffects.push_back(visualEffects.size());
	visualEffects.push_back(cRZAutoRefCount<cSC4VisualEffect>(effect));
	return effect;
}
#pragma code_seg()
