#include <string>
#include "cRZString.h"
#include <math.h>
#pragma intrinsic(fabs, sqrt)
#include "cSC4Airplane.h"
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline const T &Min_00501080(const T &a, const T &b) { return b < a ? b : a; }
// the clamps and decays work on the member through a reference: the state is reloaded after them
inline float Clamp_00501080(float value, float low, const float &high) { return value < low ? low : (value > high ? high : value); }
inline void ClampInPlace_00501080(float &value, float low, const float &high) { value = Clamp_00501080(value, low, high); }
inline bool Damp_00501080(float &value, float factor)        // true when the value has come to rest
{
	value *= factor;
	if ((float)fabs(value) < 0.01f)
	{
		value = 0.0f;
		return true;
	}
	return false;
}
inline float Length(const cS3DVector3 &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void SetTarget_00501080(cTimedValue &speed, float value)
{
	if (value != speed.target)
	{
		speed.start = speed.GetCurrent();
		speed.target = value;
		speed.duration = 0.0f;
		speed.elapsed = 0.0f;
	}
}
// The commands that an airplane follows, as places in commandTimes; a key is down when its time is not negative. Names are ours.
// Of the state it also uses, among others, field_0x15c (drops so far), field_0x1f8 (a drop is ready), field_0x5c (steering) and field_0x2c (throttle or brake).
enum { kThrottleUp = 0, kThrottleDown = 1, kSteerLeft = 2, kSteerRight = 3, kPitchUp = 5, kPitchDown = 6, kDropBomb = 7 };

inline float GetMaxRoll_00501080(const cSC4Airplane &airplane) { return airplane.maxRoll; }

#pragma code_seg(".text$00501080")
bool cSC4Airplane::TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed)
{
	float seconds = elapsed * 0.001f;
	float damping = Max(0.0f, 1.0f - seconds);
	float strongDamping = Max(0.0f, 1.0f - (seconds + seconds));
	float weakDamping = Max(0.0f, 1.0f - seconds * 0.2f);
	cSC4Automaton::TranslatePlayerDriveCommands(state, elapsed);
	if (state->commandTimes[kDropBomb] >= 0.0f)
	{
		effects.vfn_0x14();
		bool dropped = state->field_0x1f8[7] && effects.StartNamedEffects("jetbomb", 0, false);
		if (dropped)
		{
			state->field_0x1c4[7] = 0;
			state->field_0x1f8[7] = false;
			state->field_0x15c[7]++;
		}
	}
	if (state->commandTimes[kThrottleUp] >= 0.0f)
	{
		controls.throttle = seconds * throttleRate + controls.throttle;
	}
	else
	{
		if (state->commandTimes[kThrottleDown] >= 0.0f)
		{
			controls.throttle = controls.throttle - seconds * throttleRate;
		}
		else
		{
			if (airplaneState <= kStateOnGround)
			{
				controls.throttle = damping * controls.throttle;
			}
		}
	}
	if (state->commandTimes[kSteerLeft] >= 0.0f)
	{
		controls.roll = controls.roll - (controls.roll > 0.0f ? rollRate * 3.0f : rollRate) * seconds;
		controls.yaw = controls.yaw - (controls.yaw > 0.0f ? yawRate * 3.0f : yawRate) * seconds;
	}
	else
	{
		if (state->commandTimes[kSteerRight] >= 0.0f)
		{
			controls.roll = (controls.roll < 0.0f ? rollRate * 3.0f : rollRate) * seconds + controls.roll;
			controls.yaw = (controls.yaw < 0.0f ? yawRate * 3.0f : yawRate) * seconds + controls.yaw;
		}
		else
		{
			Damp_00501080(controls.roll, strongDamping);
			Damp_00501080(controls.yaw, strongDamping);
		}
	}
	if (airplaneState < kStateTakingOff)
	{
		controls.roll = 0.0f;
	}
	if (state->commandTimes[kPitchUp] >= 0.0f)
	{
		controls.pitch = seconds * pitchUpRate + controls.pitch;
		controls.flaps = seconds * flapRate + controls.flaps;
		controls.trim = strongDamping * controls.trim;
	}
	else
	{
		if (state->commandTimes[kPitchDown] >= 0.0f)
		{
			if (!(state->commandTimes[kThrottleDown] >= 0.0f))
			{
				controls.pitch = controls.pitch - seconds * pitchDownRate;
			}
			else
			{
				if (controls.pitch < approachPitch)
				{
					controls.pitch = seconds * pitchDownRate + controls.pitch;
				}
				else
				{
					controls.pitch = approachPitch;
				}
				controls.flaps = seconds * approachFlapRate + controls.flaps;
				if (controls.throttle > approachThrottle)
				{
					controls.throttle = controls.throttle - seconds * throttleRate;
				}
			}
			controls.trim = strongDamping * controls.trim;
		}
		else
		{
			Damp_00501080(controls.flaps, weakDamping);
			if (Damp_00501080(controls.pitch, damping))
			{
				if (velocity.y < -1.0f)
				{
					controls.trim = seconds * trimRate + controls.trim;
				}
				else
				{
					if (velocity.y > 1.0f)
					{
						controls.trim = controls.trim - seconds * trimRate;
					}
				}
			}
		}
	}
	ClampInPlace_00501080(controls.pitch, -1.0f, 1.0f);
	ClampInPlace_00501080(controls.roll, -1.0f, 1.0f);
	ClampInPlace_00501080(controls.yaw, -1.0f, 1.0f);
	float low = airplaneState >= kStateTakingOff ? minFlightThrottle : -1.0f;
	ClampInPlace_00501080(controls.throttle, low, 1.0f);
	ClampInPlace_00501080(controls.flaps, 0.0f, 1.0f);
	float high = maxTrim;
	ClampInPlace_00501080(controls.trim, -maxTrim, high);
	float speed = Length(velocity);
	SetTarget_00501080(this->speed, speed * 0.001f);
	state->field_0x5c = controls.roll * 100.0f;
	state->field_0x2c = controls.throttle >= 0.0f ? controls.throttle : Min_00501080(-controls.throttle, speed * 0.04f);
	state->field_0x238 = GetMaxRoll_00501080(*this) * controls.roll;
	state->field_0x234 = maxRoll;
	return true;
}
#pragma code_seg()
