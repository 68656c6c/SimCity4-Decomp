// Horizontal movement of the flight model of a helicopter.
#include "cSC4Helicopter.h"
#pragma intrinsic(sqrt, fabs)
extern float g_zero_b22898_005367C0;         // 0x00B22898
extern const float g_one_b09b34_005367C0;    // 0x00B09B34 (1.0f)
inline float LengthSquared_005367C0(float x, float y, float z) { return x * x + y * y + z * z; }
inline float Length(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
inline float Length(float x, float z) { return (float)sqrt(x * x + z * z); }
// codegen-only: __forceinline (plain inline tested: cl calls it, the binary expands it at both places)
__forceinline void Normalize_005367C0(float &x, float &y, float &z)
{
	if (Length(x, y, z) > 0.0f)
	{
		float inverse = g_one_b09b34_005367C0 / Length(x, y, z);
		x *= inverse;
		y *= inverse;
		z *= inverse;
	}
}
// codegen-only: __forceinline (plain inline tested: cl calls it)
__forceinline void ClampLength(cS3DVector3 &vector, float maximum)
{
	float squared = LengthSquared_005367C0(vector.x, vector.y, vector.z);
	if (squared > 0.0f)
		vector *= maximum / (float)sqrt(squared);
}
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }
// It stands above its caller: the original keeps a value in edx over the call.
#pragma code_seg(".text$005367C0")
float cSC4Helicopter::LiftCoeff(HELI_DATA *data)
{
	cS3DVector3 wind = -data->movement.velocity;
	float length = wind.Length();
	if (length > 0.0f)
		wind *= g_one_b09b34_005367C0 / length;
	float facing = (wind[0] * control->up[0] + wind[1] * control->up[1] + wind[2] * control->up[2] + 1.0f) * 0.5f;
	if (facing <= 0.45f)
	{
		float part = facing * 2.2222223f;
		return (part * 0.5f - 0.5f) * 0.015625f;
	}
	if (facing <= 0.7f)
	{
		float part = (facing - 0.45f) * 2.857143f;
		float drag = part * 0.2f;
		return drag * 0.015625f;
	}
	float part = (facing - 0.7f) * 3.3333333f;
	return (0.2f - part * 0.2f) * 0.015625f;
}
#pragma code_seg()
#pragma code_seg(".text$00539000")
void cSC4Helicopter::MoveXZReal(HELI_DATA *data, float elapsed)
{
	float oldSpeed = data->groundSpeed;
	HELI_TYPE_DATA *type = data->type;
	cS3DVector3 force(g_zero_b22898_005367C0);
	if (data->state == 6)
	{
		data->stepX = 0.0f;
		data->stepZ = 0.0f;
		return;
	}
	if (data->state == 5)
		return;
	cS3DVector3 forward = data->direction = direction;
	Normalize_005367C0(data->direction[0], data->direction[1], data->direction[2]);
	control->up = data->nodes[1]->transform.rotation * cS3DVector3(0.0f, 1.0f, 0.0f);
	Normalize_005367C0(control->up[0], control->up[1], control->up[2]);
	float upY = control->up[1];
	float upX = control->up[0];
	float upZ = control->up[2];
	if (data->engineRuns == 1 && data->groundSpeed < 120.0f)
	{
		float speedShare = data->groundSpeed * 0.008333334f;
		float liftShare = speedShare * 0.65f + 0.35f;
		control->force[1] = liftShare * (upY * control->enginePower);
		control->force[0] = liftShare * (upX * control->enginePower);
		control->force[2] = liftShare * (upZ * control->enginePower);
	}
	else
	{
		control->force[1] = upY * control->enginePower;
		control->force[0] = upX * control->enginePower;
		control->force[2] = upZ * control->enginePower;
	}
	control->force[0] += control->force[0] * ((float)fabs(forward[0]) * (1.0f - type->sideDamping));
	control->force[2] += control->force[2] * ((float)fabs(forward[2]) * (1.0f - type->sideDamping));
	control->force[1] -= data->movement.mass * 32.0f;
	float altitude = Max(0.0f, data->nodes[1]->position[1] - data->roofHeight);
	if (altitude < 100.0f)
	{
		float groundEffect = (100.0f - altitude) * 0.01f;
		control->force[1] += groundEffect * (data->movement.mass * 8.0f);
	}
	Get3dDrag(control->throttle, data, &force, data->groundSpeed);
	force *= type->dragFactor;
	float drag = LiftCoeff(data);
	drag *= data->airSpeed * data->airSpeed * data->movement.mass;
	control->force[1] += upY * drag;
	control->force[0] += upX * drag;
	control->force[2] += upZ * drag;
	Apply_Force(control->force, data->movement, elapsed, force, &data->airSpeed);
	float directionX = data->movement.velocity[0];
	float directionZ = data->movement.velocity[2];
	data->groundSpeed = Length(directionX, directionZ);
	if (data->groundSpeed > 0.0f)
	{
		float inverse = g_one_b09b34_005367C0 / Length(directionX, directionZ);
		directionX *= inverse;
		directionZ *= inverse;
	}
	if (data->slowTime > 0)
	{
		data->slowTime = (int)((float)data->slowTime - elapsed);
		data->groundSpeed = data->pitch * 0.125f;   // the program does read the pitch (+0x10c) here
	}
	data->groundAcceleration = data->groundSpeed - oldSpeed;
	data->movement.speed = (directionX * data->direction[0] + directionZ * data->direction[2]) * data->groundSpeed;
	control->field_0x30 = data->movement.speed * 0.0002f;
	control->field_0x30 = control->field_0x30 + (control->field_0x30 * data->movement.speed);
	if (control->field_0x30 > 1.0f)
		control->field_0x30 = 1.0f;
	if (Length(data->movement.velocity[0], data->movement.velocity[1], data->movement.velocity[2]) > type->maxSpeed)
		ClampLength(data->movement.velocity, type->maxSpeed);
	data->stepX = elapsed * data->movement.velocity[0];
	data->stepZ = elapsed * data->movement.velocity[2];
	if (data->state == 0)
	{
		data->groundSpeed = 0.0f;
		data->field_0x114 = 0.0f;
		data->field_0x118 = 0.0f;
		data->field_0x11c = 0.0f;
		data->stepX = 0.0f;
		data->stepZ = 0.0f;
	}
	data->nodes[1]->position[2] += data->stepZ;
	data->nodes[1]->position[0] += data->stepX;
}
#pragma code_seg()
