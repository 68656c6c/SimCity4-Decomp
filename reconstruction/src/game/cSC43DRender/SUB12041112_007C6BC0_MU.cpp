#include "cSC43DRender.h"

#pragma code_seg(".text$007C6BC0")
int32_t cSC43DRender::StartScreenShake(float intensity, float duration)
{
	cSC4ShakeDescription description;
	description.duration = duration;
	description.aspect = 1.0f;
	description.strength.push_back(0.0f);
	description.strength.push_back(intensity);
	description.strength.push_back(0.0f);
	description.speed.push_back(0.0f);
	description.speed.push_back(60.0f);
	description.speed.push_back(0.0f);
	description.type = 0;
	return StartScreenShake(description, 0);
}
#pragma code_seg()
