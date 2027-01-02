#include "cSC4Helicopter.h"

extern const float g_one_b09b34_00535180;
inline float Clamp_00535180(float value, float low, float high) { return (value < low) ? low : ((value > high) ? high : value); }

// Moves "from" towards "to" by at most "limit".
inline float Step_00535180(float from, float to, float limit) { return Clamp_00535180(to - from, -limit, limit) + from; }

#pragma code_seg(".text$00535180")
void cSC4Helicopter::AI_ControlMaintainPositionXZ(float elapsed)
{
	HELI_DATA *data = heliData;
	HELI_CONTROL *current = control;
	cS3DVector3 velocity(data->movement.velocity.x * 0.3f, 0.0f, data->movement.velocity.z * 0.3f);
	cS3DTransform &transform = data->nodes[1]->transform;
	const cS3DVector3 *rows = transform.rotation.rows;
	cS3DVector3 local(velocity.x * rows[0].x + velocity.y * rows[1].x + velocity.z * rows[2].x,
		velocity.x * rows[0].y + velocity.y * rows[1].y + velocity.z * rows[2].y,
		velocity.x * rows[0].z + velocity.y * rows[1].z + velocity.z * rows[2].z);
	float inverse = g_one_b09b34_00535180 / transform.scale;
	local *= inverse;
	float roll = current->roll;
	roll = Step_00535180(roll, local.x * 10.0f, elapsed * 100.0f);
	float pitch = -current->pitch;
	pitch = Step_00535180(pitch, local.z * -10.0f, elapsed * 100.0f);
	float oldYaw = current->yaw;
	float yaw = Step_00535180(oldYaw, 0.0f, elapsed * 100.0f);
	control->roll = roll;
	control->pitch = -pitch;
	control->yaw = yaw;
	HELI_TYPE_DATA *type = heliData->type;
	heliData->pitch = Clamp_00535180(heliData->field_0x1c8 * type->maxPitchRate * pitch * 0.025f, -type->maxPitch, type->maxPitch);
	heliData->roll = Clamp_00535180(roll * type->maxRollRate * 0.025f, -type->maxRoll, type->maxRoll);
}
#pragma code_seg()
