#include "cISC4AEMSEvents.h"
#include "cSC4Helicopter.h"

cISC4AEMSEvents *__cdecl FUN_00602640();

#pragma code_seg(".text$00534E20")
void cSC4Helicopter::AI_StartEngine()
{
	HELI_DATA *data = heliData;
	if (data->state != 0)
	{
		if (!(data->state == 4 && data->rotorSpeed >= 400.0f && data->movement.velocity.y > 0.0f))
			return;
		data->engineRuns = 1;
		heliData->state = 1;
		EnableActiveSound(heliData->engineRuns != 0);
		cSC4ModelRegEffects *blade = &bladeEffects;
		if (heliData->engineRuns == 0)
		{
			blade->vfn_0x1c(1);
			stillBladeEffects.StartAllEffects(0);
			return;
		}
		blade->StartAllEffects(0);
		stillBladeEffects.vfn_0x1c(1);
	}
	else
	{
		data->engineRuns = 1;
		if (isPlayerDriven)
		{
			cISC4AEMSEvents *sounds = FUN_00602640();
			sounds->StartSound(9);
		}
		heliData->state = 4;
		EnableActiveSound(heliData->engineRuns != 0);
		cSC4ModelRegEffects *blade = &bladeEffects;
		if (heliData->engineRuns == 0)
		{
			blade->vfn_0x1c(1);
			stillBladeEffects.StartAllEffects(0);
			return;
		}
		blade->StartAllEffects(0);
		stillBladeEffects.vfn_0x1c(1);
	}
}
#pragma code_seg()
