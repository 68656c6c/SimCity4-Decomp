#include "cSC4Helicopter.h"

#pragma code_seg(".text$005353C0")
void cSC4Helicopter::AI_ControlHover(float altitude, float elapsed)
{
	float speed = heliData->movement.velocity.y * 0.3f;
	HELI_CONTROL *current = control;
	float lift = current->lift;
	elapsed = elapsed * 100.0f;
	float low = -elapsed;
	float change = ((altitude - (0.5f * speed + position.y)) * 0.1f - speed) * 0.5f + lift - lift;
	if (change < low)
		change = low;
	else if (change > elapsed)
		change = elapsed;
	change = change + lift;
	if (change < -150.0f)
		current->lift = -150.0f;
	else if (change > 100.0f)
		current->lift = 100.0f;
	else
		current->lift = change;
}
#pragma code_seg()
