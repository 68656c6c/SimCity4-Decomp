#include "cISC4EffectsManager.h"
#include "cSC4PowerPoleOccupant.h"

extern cISC4EffectsManager *DAT_00b43d1c;

// A pole in distress has the effect "powerpolezap" at its position.
#pragma code_seg(".text$0064AA40")
void cSC4PowerPoleOccupant::SetDistressed(bool newDistressed)
{
	distressed = newDistressed;
	if (newDistressed)
	{
		cISC4EffectsManager *effectsManager;
		if (!distressEffect && (effectsManager = DAT_00b43d1c, effectsManager->CreateVisualEffect("powerpolezap", (cISC4VisualEffect **)distressEffect.AsPPVoid())))
		{
			cS3DTransform effectTransform;
			effectTransform.SetPosition(position);
			distressEffect->SetSourceTransform(effectTransform);
			distressEffect->Start(0);
		}
	}
	else
	{
		if (distressEffect && distressEffect->IsStarted())
			distressEffect->Stop(0);
		distressEffect = 0;
	}
}
#pragma code_seg()
