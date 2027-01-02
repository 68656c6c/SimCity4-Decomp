#include "cSC4EffectsManager.h"

extern cISC43DRender *g3DRender_0058E340;              // 0x00B43DD0

#pragma code_seg(".text$0058E340")
// Ends the screen shake of an effect that stops, and starts the effect that follows it.
void cSC4EffectsManager::StopAncilliary(cSC4VisualEffect *effect)
{
	const cSC4EffectDescription &description = effects[effect->description];
	if (effect->shakeID)
	{
		g3DRender_0058E340->StopScreenShake(effect->shakeID);
		effect->shakeID = 0;
	}
	if (!description.followingEffect.empty())
	{
		cISC4VisualEffect *following = 0;
		if (CreateVisualEffect(description.followingEffect.c_str(), &following))
		{
			following->SetSourceTransform(effect->sourceTransform);
			following->SetEffectTransform(effect->effectTransform);
			following->Start(0);
		}
		if (following)
			following->Release();
	}
}
#pragma code_seg()
