// Starts the screen shake, the flashes and the tints of an effect at its place in the world.
#include "cSC4EffectsManager.h"

extern cISC43DRender *g3DRender_005908A0;              // 0x00B43DD0

__forceinline cS3DVector3 TransformPoint(const cS3DTransform &self, const cS3DVector3 &point)
{ cS3DVector3 result(self.rotation * point); result *= self.scale; result += self.position; return result; }

#pragma code_seg(".text$005908A0")
void cSC4EffectsManager::StartAncilliary(cSC4VisualEffect *effect)
{
	typedef cSC4EffectDescription::cEventRec cEventRec;
	const cSC4EffectDescription &description = effects[effect->description];
	cS3DVector3 position(TransformPoint(effect->effectTransform, cS3DVector3(effect->sourceTransform.position)));
	effect->shakeID = 0;
	for (std::vector<cEventRec>::const_iterator event = description.events.begin(); event != description.events.end(); ++event)
	{
		if (event->Has(cEventRec::kShake))
		{
			if (event->Has(cEventRec::kPositioned))
			{
				cISC43DRender *renderer = g3DRender_005908A0;
				cS3DVector2 ground(position.x, position.z);
				effect->shakeID = renderer->StartScreenShake(shakes[event->index], &ground);
			}
			else
			{
				cISC43DRender *renderer = g3DRender_005908A0;
				effect->shakeID = renderer->StartScreenShake(shakes[event->index], 0);
			}
		}
		else if (event->Has(cEventRec::kFlash))
		{
			if (event->Has(cEventRec::kPositioned))
			{
				cS3DVector2 ground(position.x, position.z);
				StartScreenFlash(lights[event->index], &ground, event->radius);
			}
			else
			{
				flash = lights[event->index];
				flashTime = 0.0f;
				flashRate = 1.0f / flash.duration;
				flashHasPosition = false;
			}
		}
		else if (event->Has(cEventRec::kTint))
			StartLightingTint(lights[event->index]);
	}
}
#pragma code_seg()
