#include "cSC4EffectsManager.h"

#pragma code_seg(".text$0058FE70")
void cSC4EffectsManager::StartLightingTint(const cSC4LightDescription &light)
{
	tint = light;
	tintTime = 0.0f;
	tintRate = 1.0f / tint.duration;
}
#pragma code_seg()
