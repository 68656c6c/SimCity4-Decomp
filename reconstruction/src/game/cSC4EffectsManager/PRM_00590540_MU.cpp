#include "cSC4EffectsManager.h"

#pragma code_seg(".text$00590540")
void cSC4EffectsManager::StartScreenFlash(const cSC4LightDescription &light, const cS3DVector2 *position, float radius)
{
	flash = light;
	flashTime = 0.0f;
	flashRate = 1.0f / flash.duration;
	if (position != 0)
	{
		flashHasPosition = true;
		flashPosition = *position;
		flashRadius = radius;
	}
	else
	{
		flashHasPosition = false;
	}
}
#pragma code_seg()
