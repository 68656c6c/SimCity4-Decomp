// Turns the drive keys of the player into rotor controls, plays the missile and
// engine sounds, starts and stops the rotor and picks the place the search light points at.
#include <algorithm>
#include <math.h>
#include "cRZString.h"
#pragma intrinsic(fabs, sqrt)
#include "cISC4AEMSEvents.h"
#include "cISC43DRender.h"
#include "cSC4Helicopter.h"

cISC4AEMSEvents *GetAudioManager_005399D0();    // 0x00602640

extern cISC43DRender *DAT_00b43dd0_005399D0;
extern const float DAT_00a952e0_005399D0;    // -1.0f, the time of a key that is not pressed
extern bool DAT_00b09fcd_005399D0;    // the steering keys roll the helicopter
extern bool DAT_00b09fcc_005399D0;    // the steering keys also turn it

inline void SetTarget_005399D0(cTimedValue &value, float newTarget)
{
	if (newTarget != value.target)
	{
		value.start = value.GetCurrent();
		value.target = newTarget;
		value.duration = 0.0f;
		value.elapsed = 0.0f;
	}
}

// The commands that a helicopter follows, as places in commandTimes; a key is down when its time is not negative. Names are ours.
// Of the state it also uses field_0x28 (pitch), field_0x5c (roll), field_0x2c (lift), field_0x15c (missiles so far), field_0x1f8 (a missile is ready),
// field_0x214 and field_0x218 (the cursor) and field_0x229 (the search light follows the cursor).
enum { kForward = 0, kBackward = 1, kSteerLeft = 2, kSteerRight = 3, kClimb = 5, kDescend = 6, kFire = 7, kPointLight = 8, kBeam = 9 };

// codegen-only: __forceinline because the plain function stays a call; the binary expands it at both places
__forceinline void UpdateEngineEffects(cSC4Helicopter &helicopter)
{
	helicopter.EnableActiveSound(helicopter.heliData->engineRuns != 0);
	if (helicopter.heliData->engineRuns == 0)
	{
		helicopter.bladeEffects.vfn_0x1c(1);
		helicopter.stillBladeEffects.StartAllEffects(0);
	}
	else
	{
		helicopter.bladeEffects.StartAllEffects(0);
		helicopter.stillBladeEffects.vfn_0x1c(1);
	}
}

inline float Clamp_005399D0(float value, float low, float high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

#pragma code_seg(".text$005399D0")
bool cSC4Helicopter::TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed)
{
	float seconds = elapsed * 0.001f;
	float pitchDecay = std::max(0.0f, 1.0f - seconds);
	float rollDecay = std::max(0.0f, 1.0f - seconds * 2.0f);
	cSC4Automaton::TranslatePlayerDriveCommands(state, elapsed);
	if (state->commandTimes[kFire] >= 0.0f)
	{
		effects.vfn_0x14();
		bool played = state->field_0x1f8[7] && (effects.StartNamedEffects("helicoptermissle", 0, false) || effects.StartNamedEffects("ufolaser", 0, false));
		if (played)
		{
			state->field_0x1c4[7] = 0;
			state->field_0x1f8[7] = false;
			state->field_0x15c[7]++;
		}
	}
	if (AsOccupant()->IsOccupantGroup(0x4308))
	{
		if (state->commandTimes[kBeam] != DAT_00a952e0_005399D0)
			GetAudioManager_005399D0()->StartSound(11);
		else
			GetAudioManager_005399D0()->EndSound(11);
	}
	if (heliData->engineRuns == 0)
	{
		state->field_0x5c = 0.0f;
		state->field_0x28 = 0.0f;
		state->field_0x2c = 0.0f;
		if (state->commandTimes[kClimb] >= 0.0f)
		{
			heliData->engineRuns = 1;
			if (isPlayerDriven)
				GetAudioManager_005399D0()->StartSound(9);
			heliData->state = 4;
			UpdateEngineEffects(*this);
		}
	}
	if (heliData->engineRuns == 1 && heliData->rotorSpeed >= 400.0f)
	{
		if (state->commandTimes[kSteerLeft] >= 0.0f)
		{
			state->field_0x5c -= (state->field_0x5c > 0.0f ? reverseFactor * rollRate : rollRate) * seconds;
		}
		else if (state->commandTimes[kSteerRight] >= 0.0f)
		{
			state->field_0x5c += (state->field_0x5c < 0.0f ? reverseFactor * rollRate : rollRate) * seconds;
		}
		else
		{
			state->field_0x5c = rollDecay * state->field_0x5c;
			if (fabsf(state->field_0x5c) < 1.0f)
				state->field_0x5c = 0.0f;
		}
		state->field_0x5c = Clamp_005399D0(state->field_0x5c, -100.0f, 100.0f);
		// one flag and one decay at the end: the binary has the decay once, reached from the key test and from the speed test
		bool pitched = false;
		if (state->commandTimes[kForward] >= 0.0f)
		{
			state->field_0x28 += (state->field_0x28 < 0.0f ? reverseFactor * pitchRate : pitchRate) * seconds;
			pitched = true;
		}
		else if (state->commandTimes[kBackward] >= 0.0f)
		{
			state->field_0x28 -= (state->field_0x28 > 0.0f ? reverseFactor * pitchRate : pitchRate) * seconds;
			pitched = true;
		}
		else if (state->commandTimes[kSteerLeft] >= 0.0f || state->commandTimes[kSteerRight] >= 0.0f)
		{
			cS3DVector3 velocity = heliData->movement.velocity * 0.3f;
			// a running sum: the binary squares x in its own register and keeps z
			float groundSpeed = velocity.x * velocity.x;
			groundSpeed += velocity.z * velocity.z;
			groundSpeed = sqrtf(groundSpeed);
			if (groundSpeed < 3.0f)
			{
				state->field_0x28 += (state->field_0x28 < 0.0f ? reverseFactor * pitchRate : pitchRate) * seconds;
				pitched = true;
			}
			else if (groundSpeed > 30.0f)
			{
				state->field_0x28 -= (state->field_0x28 > 0.0f ? reverseFactor * pitchRate : pitchRate) * seconds;
				pitched = true;
			}
		}
		if (!pitched)
		{
			state->field_0x28 = pitchDecay * state->field_0x28;
			if (fabsf(state->field_0x28) < 5.0f)
				state->field_0x28 = 0.0f;
		}
		state->field_0x28 = Clamp_005399D0(state->field_0x28, -100.0f, 100.0f);
		if (state->commandTimes[kClimb] >= 0.0f)
		{
			state->field_0x2c += seconds * liftRate;
			hoverHeight = heliData->nodes[1]->position.y * 0.3f;
		}
		else if (state->commandTimes[kDescend] >= 0.0f)
		{
			state->field_0x2c -= seconds * liftRate;
			hoverHeight = heliData->nodes[1]->position.y * 0.3f;
		}
		else if (heliData->state != 0)
		{
			GetAltitude(position);
			AI_ControlHover(hoverHeight, seconds);
			state->field_0x2c = control->lift;
		}
		state->field_0x2c = Clamp_005399D0(state->field_0x2c, -150.0f, 100.0f);
	}
	bool rollEnabled = DAT_00b09fcd_005399D0;
	control->roll = rollEnabled ? state->field_0x5c : 0.0f;
	control->pitch = -state->field_0x28;
	control->lift = state->field_0x2c;
	control->yaw = DAT_00b09fcc_005399D0 ? Clamp_005399D0(-state->field_0x5c, -100.0f, 100.0f) : 0.0f;
	HELI_TYPE_DATA *type = heliData->type;
	heliData->pitch = Clamp_005399D0(heliData->field_0x1c8 * type->maxPitchRate * state->field_0x28 * 0.025f, -type->maxPitch, type->maxPitch);
	heliData->roll = rollEnabled ? Clamp_005399D0(type->maxRollRate * state->field_0x5c * 0.025f, -type->maxRoll, type->maxRoll) : 0.0f;
	heliData->field_0x120 = 0.0f;
	heliData->field_0x108 = 0.0f;
	searchlightOn = state->field_0x229;
	if (state->commandTimes[kPointLight] >= 0.0f)
	{
		if (DAT_00b43dd0_005399D0->PickTerrain(state->field_0x214, state->field_0x218, reinterpret_cast<float *>(&searchPosition), true, true))
			state->field_0x21c = searchPosition;
		state->field_0x229 = true;
		searchlightOn = true;
	}
	cS3DVector3 toTakeOff = takeOffPosition - position;
	cS3DVector3 velocity = heliData->movement.velocity * 0.3f;
	float flightSpeed = velocity.Length();
	if (heliData->state == 4)
	{
		if (toTakeOff.Length() > 32.0f)
		{
			heliData->engineRuns = 1;
			heliData->state = 1;
			UpdateEngineEffects(*this);
		}
	}
	SetTarget_005399D0(speed, flightSpeed * 0.001f);
	state->field_0x238 = (type->maxRoll * 0.0017453292f) * state->field_0x5c * 0.01f;
	state->field_0x234 = type->maxRoll * 0.0017453292f;
	return true;
}
#pragma code_seg()
