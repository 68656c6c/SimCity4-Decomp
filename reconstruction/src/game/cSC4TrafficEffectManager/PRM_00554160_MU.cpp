#include "cSC4TrafficEffectManager.h"

#pragma code_seg(".text$00554160")
cSC4TrafficEffect *cSC4TrafficEffectManager::CreateEffect(int32_t x, int32_t z, int32_t radius, cISC4Occupant *occupant)
{
	effects.push_back(cSC4TrafficEffect());
	cSC4TrafficEffect &effect = effects.back();
	effect.timeLeft = 0xffffffff;
	effect.x = x;
	effect.z = z;
	effect.radius = radius;
	UpdateAreas(effect);
	effect.occupant = occupant;
	effect.hasControllers = false;
	return &effect;
}
#pragma code_seg()
