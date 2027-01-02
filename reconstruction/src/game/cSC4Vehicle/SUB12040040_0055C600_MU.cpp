#include "cSC4Vehicle.h"

struct Tmpl55_0055C600 { tAutomataPlayerDriveParams *GetPlayerDriveParams(); };
struct Occ55_0055C600 { char pad_0x00[0xc]; Tmpl55_0055C600 *parent; char pad_0x10[0x54]; tAutomataPlayerDriveParams *params; };   // cSC4OccupantGroupTemplate
extern const float DAT_00b0a0f4_0055C600;
__forceinline float Clamp55_0055C600(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

#pragma code_seg(".text$0055C600")
bool cSC4Vehicle::TranslatePlayerDriveCommands(tAutomataStatePlayerDrive *state, float elapsed)
{
	float seconds = elapsed * 0.001f;
	// GetAutomataGroup() gives a pointer, its declared result type is wrong
	Occ55_0055C600 *group = reinterpret_cast<Occ55_0055C600 *>(GetAutomataGroup());
	tAutomataPlayerDriveParams *params = 0;
	if (group)
	{
		params = group->params;
		if (!params)
			params = group->parent ? group->parent->GetPlayerDriveParams() : 0;
	}
	if (!params)
		return false;
	// field_0x28 is the throttle, field_0x5c the turn angle; commands 0 and 1: forward and back, 2 and 3: left and right
	float change = params->decelPerSecond;
	if ((speed.GetCurrent() > 0.0f && state->commandTimes[0] >= 0.0f) || (speed.GetCurrent() < 0.0f && state->commandTimes[1] >= 0.0f))
		change = params->accelPerSecond;
	if (state->commandTimes[0] >= 0.0f)
		state->field_0x28 = change * seconds + state->field_0x28;
	else if (state->commandTimes[1] >= 0.0f)
		state->field_0x28 = state->field_0x28 - change * seconds;
	else
		state->field_0x28 = 0.0f;
	float turnSpeed;
	if (CheckAutomataFlag(0x2000))
	{
		float ratio = actualSpeed / params->maxSpeed;
		float lowest = params->offRoadTurnAngleRange[0];
		turnSpeed = (params->offRoadTurnAngleRange[1] - lowest) * Clamp55_0055C600(ratio, 0.0f, 1.0f) + lowest;
	}
	else
		turnSpeed = params->turnPerSec;
	if (state->commandTimes[3] >= 0.0f)
		state->field_0x5c = state->field_0x5c - seconds * turnSpeed;
	else if (state->field_0x5c < 0.0f)
	{
		float angle = seconds * params->restoreTurnPerSec + state->field_0x5c;
		state->field_0x5c = angle;
		if (0.0f < angle)
			angle = 0.0f;
		state->field_0x5c = angle;
	}
	if (state->commandTimes[2] >= 0.0f)
		state->field_0x5c = turnSpeed * seconds + state->field_0x5c;
	else if (state->field_0x5c > 0.0f)
	{
		float angle = state->field_0x5c - seconds * params->restoreTurnPerSec;
		state->field_0x5c = angle;
		if (0.0f > angle)
			angle = 0.0f;
		state->field_0x5c = angle;
	}
	if (CheckAutomataFlag(0x2000))
		state->field_0x5c = Clamp55_0055C600(state->field_0x5c, -params->maxTurnAngle, params->maxTurnAngle);
	else
		state->field_0x5c = Clamp55_0055C600(state->field_0x5c, -DAT_00b0a0f4_0055C600, DAT_00b0a0f4_0055C600);
	return cSC4TrafficAutomaton::TranslatePlayerDriveCommands(state, elapsed);
}
#pragma code_seg()
