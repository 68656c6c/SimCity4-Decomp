#include "cSC4Airplane.h"

__forceinline float GClamp(float v, float lo, float hi) { return (v < lo) ? lo : ((v > hi) ? hi : v); }

// Brakes: pitch and flaps go to 1, the throttle below 0 and the rest to 0, none faster than its rate. Below a speed of 0.1 all become 0 and the result is true.
#pragma code_seg(".text$004FDCF0")
bool cSC4Airplane::AI_Stop(float elapsed)
{
	float speedAhead = velocity.x * direction.x + velocity.y * direction.y + velocity.z * direction.z;
	if (speedAhead < 0.1f)
	{
		controls.throttle = 0.0f;
		controls.roll = 0.0f;
		controls.yaw = 0.0f;
		controls.pitch = 0.0f;
		controls.flaps = 0.0f;
		controls.trim = 0.0f;
		return true;
	}
	float throttle = speedAhead * -0.03f;
	if (throttle < -1.0f)
		throttle = -1.0f;
	else if (throttle > 0.0f)
		throttle = 0.0f;
	float limit = elapsed * throttleRate;
	float negativeLimit = -limit;
	float change = throttle - controls.throttle;
	if (change < negativeLimit)
		change = negativeLimit;
	else if (change > limit)
		change = limit;
	controls.throttle = change + controls.throttle;
	float step = elapsed * rollRate;
	controls.roll = GClamp(-controls.roll, -step, step) + controls.roll;
	step = elapsed * yawRate;
	controls.yaw = GClamp(-controls.yaw, -step, step) + controls.yaw;
	step = elapsed * pitchUpRate;
	controls.pitch = GClamp(1.0f - controls.pitch, -step, step) + controls.pitch;
	step = elapsed * flapRate;
	controls.flaps = GClamp(1.0f - controls.flaps, -step, step) + controls.flaps;
	elapsed = elapsed * trimRate;
	controls.trim = GClamp(-controls.trim, -elapsed, elapsed) + controls.trim;
	return false;
}
#pragma code_seg()
