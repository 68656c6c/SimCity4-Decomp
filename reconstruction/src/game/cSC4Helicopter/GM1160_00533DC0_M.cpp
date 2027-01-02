#include "cISC4AEMSEvents.h"
#include "cSC4Helicopter.h"
#pragma intrinsic(sqrt)

extern float DAT_00a81054;   // 0.0f
cISC4AEMSEvents *__cdecl Aems_602640();

__forceinline void SetLengthToZero(cS3DVector3 &vector)
{
	float z = vector.z, y = vector.y, x = vector.x;
	float squared = x * x + y * y + z * z;
	if (squared > DAT_00a81054)
	{
		float factor = DAT_00a81054 / (float)sqrt(squared);
		vector.x *= factor;
		vector.y *= factor;
		vector.z *= factor;
	}
}

#pragma code_seg(".text$00533DC0")
void cSC4Helicopter::SetHelicopterState(uint32_t newState)
{
	switch (newState)
	{
	case 0:
		heliData->engineRuns = 0;
		isLanding = false;
		SetLengthToZero(heliData->movement.velocity);
		SetLengthToZero(heliData->turnRates);
		if (isPlayerDriven)
		{
			cISC4AEMSEvents *sounds = Aems_602640();
			sounds->EndSound(9);
			sounds->EndSound(8);
			sounds->EndSound(10);
			sounds->StartSound(10);
		}
		break;
	case 1:
		heliData->engineRuns = 1;
		break;
	case 4:
		heliData->engineRuns = 1;
		if (isPlayerDriven)
			Aems_602640()->StartSound(9);
		break;
	}
	heliData->state = newState;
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
#pragma code_seg()
