#include "cISC4DisasterLayer.h"
#include "cSC4Airplane.h"

extern cISC4DisasterLayer *DAT_00b43d3c_00504980;
extern const float DAT_00b21d20_00504980;
extern const float DAT_00b09964_00504980;

#pragma code_seg(".text$00504980")
bool cSC4Airplane::DoAnimationTick(uint32_t time, float elapsed)
{
	float seconds = elapsed * 0.001f;
	if (!isPlayerDriven)
		seconds = (DAT_00b43d3c_00504980->IsADisasterOngoing() ? DAT_00b21d20_00504980 : DAT_00b09964_00504980) * seconds;
	if (seconds > 0.2f)
		seconds = 0.2f;
	if (dropTime > 0.0f)
		dropTime = dropTime - seconds;
	UpdateOpacity(elapsed);
	UpdateAnimation(elapsed);
	DoStateTick(elapsed);
	EnableActiveSound(controls.throttle > 0.0f && airplaneState != kStateOnGround);
	UpdateActiveSound(elapsed);
	if (reinterpret_cast<int32_t>(GetBehavior()) != 0x10)   // the type of the state; 0x10: the player drives
	{
		AI_PursueGoal(seconds);
		UpdatePhysics(seconds);
		UpdateLighting();
		UpdateEffects();
		FinishMove(true, true);
	}
	if (isDropping && dropTime <= 0.0f && IsOccupantGroup(0x4303))
		isDropping = false;
	UpdateGhostModel();
	return true;
}
#pragma code_seg()
