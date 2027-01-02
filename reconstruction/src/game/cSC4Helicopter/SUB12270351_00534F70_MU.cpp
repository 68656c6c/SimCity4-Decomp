#include "cSC4Helicopter.h"

inline float Clamp_00534F70(float value, float low, float high) { return (value < low) ? low : ((value > high) ? high : value); }

// Moves "from" towards "to" by at most "limit".
inline float Step_00534F70(float from, float to, float limit) { return Clamp_00534F70(to - from, -limit, limit) + from; }

#pragma code_seg(".text$00534F70")
void cSC4Helicopter::AI_ControlReset(float elapsed)
{
	HELI_CONTROL *current = control;
	float roll = current->roll;
	roll = Step_00534F70(roll, 0.0f, elapsed * 100.0f);
	float pitch = -current->pitch;
	pitch = Step_00534F70(pitch, 0.0f, elapsed * 100.0f);
	float yaw = current->yaw;
	yaw = Step_00534F70(yaw, 0.0f, elapsed * 100.0f);
	float lift = current->lift;
	lift = Step_00534F70(lift, -100.0f, elapsed * 100.0f);
	control->roll = roll;
	control->pitch = -pitch;
	control->yaw = yaw;
	control->lift = lift;
	HELI_TYPE_DATA *type = heliData->type;
	heliData->pitch = Clamp_00534F70(heliData->field_0x1c8 * type->maxPitchRate * pitch * 0.025f, -type->maxPitch, type->maxPitch);
	heliData->roll = Clamp_00534F70(roll * type->maxRollRate * 0.025f, -type->maxRoll, type->maxRoll);
}
#pragma code_seg()
