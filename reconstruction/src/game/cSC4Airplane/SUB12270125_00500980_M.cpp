#include <math.h>
#pragma intrinsic(sqrt, acos)
#include "cSC4Airplane.h"

extern const float DAT_00b098f4;                      // 1.0f
extern const float DAT_00b09930;                      // the heading tolerance
inline void Normalize(cS3DVector3 &v)
{
	float inv = DAT_00b098f4 / v.Length();
	v.x *= inv;
	v.y *= inv;
	v.z *= inv;
}
inline float Clamp(float value, float low, float high) { return value < low ? low : (value > high ? high : value); }
inline void Approach(float &value, float target, float limit) { value += Clamp(target - value, -limit, limit); }
#pragma code_seg(".text$00500980")
void cSC4Airplane::AI_Taxi(const cS3DVector3 &goal, float elapsed)
{
	cS3DVector3 target = goal - position;
	float distance = target.Length();
	target[1] = 0.0f;
	Normalize(target);
	float speed = velocity.Length();
	cS3DVector3 heading(direction.x, 0.0f, direction.z);
	Normalize(heading);
	cS3DVector3 turn = target.Cross(heading);
	float angle = acosf(Clamp(heading.Dot(target), -1.0f, 1.0f));
	Approach(controls.yaw, Clamp(turn.y, -0.2f, 0.2f), elapsed * yawRate);
	float cruise = distance * 0.02f - speed * 0.1f;
	float wanted = angle > DAT_00b09930 + DAT_00b09930 ? Clamp(speed * -0.002f, -0.1f, 0.0f) : Clamp(cruise, -0.2f, 0.03f);
	Approach(controls.throttle, wanted, elapsed * throttleRate);
	Approach(controls.roll, 0.0f, elapsed * rollRate);
	Approach(controls.pitch, 0.0f, elapsed * pitchUpRate);
	Approach(controls.flaps, 0.0f, elapsed * flapRate);
	Approach(controls.trim, 0.0f, elapsed * trimRate);
}
#pragma code_seg()
