#include "cSC4Watercraft.h"

struct cAutomataGroup_00567310
{
	float *GetDriveParams();

	char pad_0x00[0xc];
	cAutomataGroup_00567310 *parent;   // +0x0c
	char pad_0x10[0x60 - 0x10];
	float *driveParameters;            // +0x60
};

__forceinline float ValueOr_00567310(float value, float standard) { return value != 0.0f ? value : standard; }

#pragma code_seg(".text$00567310")
void cSC4Watercraft::LoadDriveParameters()
{
	cAutomataGroup_00567310 *group = reinterpret_cast<cAutomataGroup_00567310 *>(GetAutomataGroup());
	float *values;
	if (group && ((values = group->driveParameters) != 0 || (group->parent && (values = group->parent->GetDriveParams()) != 0)))
	{
		brakeFactor = ValueOr_00567310(values[0], 0.1f);
		playerTurnRate = ValueOr_00567310(values[1], 0.001f);
		playerTurnReturn = ValueOr_00567310(values[2], 1.0f);
		drag = ValueOr_00567310(values[3], 0.05f);
		distanceFactor = ValueOr_00567310(values[4], 0.2f);
		playerTurnBrake = ValueOr_00567310(values[5], 5.0f);
		minSpeed = ValueOr_00567310(values[6], -0.1f);
		maxSpeed = ValueOr_00567310(values[7], 0.3f);
		maxSteering = ValueOr_00567310(values[9], 2.0f);
		minSteering = ValueOr_00567310(values[8], -maxSteering);
		playerAcceleration = ValueOr_00567310(values[10], 0.001f);
		forwardTurnRadius = ValueOr_00567310(values[11], 50.0f);
		backwardTurnRadius = ValueOr_00567310(values[12], 5.0f);
		acceleration = ValueOr_00567310(values[13], 0.001f);
		steeringAcceleration = ValueOr_00567310(values[14], 0.001f);
		boatCrashRatio = ValueOr_00567310(values[15], 0.1f);
		obstacleCrashRatio = ValueOr_00567310(values[16], 0.5f);
		maxPitch = ValueOr_00567310(values[18], 0.31415927f);
		pitchPerSpeed = ValueOr_00567310(values[17], maxPitch / maxSpeed);
		maxRoll = ValueOr_00567310(values[20], 0.2617994f);
		rollPerSteering = ValueOr_00567310(values[19], maxRoll / maxSteering);
		crashDuration = ValueOr_00567310(values[21], 8000.0f);
		maxSinkAngle = ValueOr_00567310(values[22], 0.7853975f);
		slideFriction = ValueOr_00567310(values[23], 0.95f);
		maxRunAgroundAngle = ValueOr_00567310(values[24], 2.1816616f);
		runAgroundAngle = ValueOr_00567310(values[25], 1.0471976f);
		maxSlideStep = ValueOr_00567310(values[26], 10.0f);
		playerBoatCrashRatio = ValueOr_00567310(values[27], 0.5f);
		playerObstacleCrashRatio = ValueOr_00567310(values[28], 0.25f);
		bumpSlowdown = ValueOr_00567310(values[29], 0.75f);
		minThrottle = ValueOr_00567310(values[30], -2000.0f);
		maxThrottle = ValueOr_00567310(values[31], 3000.0f);
		minBackwardTime = ValueOr_00567310(values[32], 150.0f);
		minForwardTime = ValueOr_00567310(values[33], 0.0f);
		field_0x3cc = ValueOr_00567310(values[34], 2.0f);
		maxTickTime = ValueOr_00567310(values[35], 100.0f);
		dockRequestDistance = ValueOr_00567310(values[36], 300.0f);
		dockingDistance = ValueOr_00567310(values[37], 90.0f);
		guidedTurnRate = ValueOr_00567310(values[38], 1.0f);
		guidedSpeed = ValueOr_00567310(values[39], 1.0f);
		return;
	}
	brakeFactor = 0.1f;
	playerTurnRate = 0.001f;
	playerTurnReturn = 1.0f;
	drag = 0.05f;
	distanceFactor = 0.2f;
	playerTurnBrake = 5.0f;
	minSpeed = -0.1f;
	maxSpeed = 0.3f;
	maxSteering = 2.0f;
	minSteering = -maxSteering;
	playerAcceleration = 0.001f;
	forwardTurnRadius = 50.0f;
	backwardTurnRadius = 5.0f;
	acceleration = 0.001f;
	steeringAcceleration = 0.001f;
	boatCrashRatio = 0.1f;
	obstacleCrashRatio = 0.5f;
	maxPitch = 0.31415927f;
	pitchPerSpeed = maxPitch / maxSpeed;
	maxRoll = 0.2617994f;
	rollPerSteering = maxRoll / maxSteering;
	crashDuration = 8000.0f;
	maxSinkAngle = 0.7853975f;
	slideFriction = 0.95f;
	maxRunAgroundAngle = 2.1816616f;
	runAgroundAngle = 1.0471976f;
	maxSlideStep = 10.0f;
	playerBoatCrashRatio = 0.5f;
	playerObstacleCrashRatio = 0.25f;
	bumpSlowdown = 0.75f;
	minThrottle = -2000.0f;
	maxThrottle = 3000.0f;
	minBackwardTime = 150.0f;
	minForwardTime = 0.0f;
	field_0x3cc = 2.0f;
	maxTickTime = 100.0f;
	dockRequestDistance = 300.0f;
	dockingDistance = 90.0f;
	guidedTurnRate = 1.0f;
	guidedSpeed = 1.0f;
}
#pragma code_seg()
