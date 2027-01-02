#include "cISC4EffectsManager.h"
#include "cS3DTransform.h"
#include "cSC4MySim.h"

extern cISC4EffectsManager *DAT_00b43d1c;

#pragma code_seg(".text$00427030")
void cSC4MySim::StartGhostEffect()
{
	cISC4EffectsManager *effectsManager = DAT_00b43d1c;
	mGhostEffect = 0;
	if (effectsManager->CreateVisualEffect("MySimGhost", (cISC4VisualEffect **)mGhostEffect.AsPPVoid()))
	{
		cS3DVector3 position(mResidencePosition);
		cS3DTransform transform;
		transform.SetPosition(position);
		mGhostEffect->SetEffectTransform(transform);
		mGhostEffect->Start(0);
	}
}
#pragma code_seg()
