#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00593AE0")
bool cSC4EffectsManager::CreateVisualEffect(uint32_t group, uint32_t instance, cISC4VisualEffect **result)
{
	if (result == 0)
		return false;
	int description = FindEffectDesc(cEffectKey(group, instance));
	if (description < 0 && effectsByKey.find(cEffectKey(group, instance)) == effectsByKey.end())
		return false;
	cSC4VisualEffect *effect = NewVisualEffect();
	effect->group = group;
	effect->instance = instance;
	effect->description = description;
	if (description >= 0)
	{
		effect->SetDescription(effects[description]);
		ActivateNewVisualEffects();
	}
	*result = effect;
	effect->AddRef();
	return true;
}
#pragma code_seg()
