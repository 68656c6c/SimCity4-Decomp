#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00591160")
cSC4DecalEffect *cSC4EffectsManager::NewDecalEffect()
{
	if (!unusedDecalEffects.empty())
	{
		unsigned int index = unusedDecalEffects.back();
		unusedDecalEffects.pop_back();
		activeDecalEffects.push_back(index);
		return decalEffects[index];
	}
	cSC4DecalEffect *effect = new cSC4DecalEffect;
	effect->Init();
	activeDecalEffects.push_back(decalEffects.size());
	decalEffects.push_back(cRZAutoRefCount<cSC4DecalEffect>(effect));
	return effect;
}
#pragma code_seg()
