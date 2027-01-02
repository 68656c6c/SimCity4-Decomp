#include "cISC4AEMSEvents.h"
#include "cSC4Helicopter.h"

cISC4AEMSEvents *__cdecl G227_00602640();

#pragma code_seg(".text$00533FA0")
void cSC4Helicopter::OnPlayerTakeOver()
{
	hoverHeight = position.y;
	if (FindState(0x10))
	{
		HELI_DATA *data = heliData;
		switch (data->state)
		{
		case 0:
			if (data->engineRuns == 1)
			{
				data->engineRuns = 1;
				if (isPlayerDriven)
					G227_00602640()->StartSound(9);
				heliData->state = 4;
				EnableActiveSound(heliData->engineRuns != 0);
				if (heliData->engineRuns == 0)
				{
					bladeEffects.vfn_0x1c(1);
					stillBladeEffects.StartAllEffects(0);
				}
				else
				{
					bladeEffects.StartAllEffects(0);
					stillBladeEffects.vfn_0x1c(1);
				}
			}
			break;
		case 1:
			if (isPlayerDriven)
				G227_00602640()->StartSound(8);
			break;
		}
	}
}
#pragma code_seg()
