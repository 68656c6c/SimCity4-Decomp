#include "cISC4AutomataManager.h"
#include "cISC4City.h"
#include "cISC4VisualEffect.h"
#include "cS3DTransform.h"
#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt)

class cSC4WatercraftManager : public cISC4AutomataManager
{
public:
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual bool IsAutomatonOnscreen(cISC4Automaton *automaton);   // 0x00507AC0
};
extern cISC4City *gCity_00572CF0;
extern float gIdleLimit_00572CF0;       // 0x00B0A178, 5000, in milliseconds
extern float gStopTime_00572CF0;        // 0x00B0A17C, 250, in milliseconds
extern float gStopDistance_00572CF0;    // 0x00B0A180, 0.01, the change of the direction below which the boat does not turn

// GetBehavior() is declared with a pointer, but gives the number of the state.
// State 0x10 is a boat that the player steers, state 7 is idle: DoStateTick() of cSC4Automaton (0x00508AA0).
#pragma code_seg(".text$00572CF0")
bool cSC4Watercraft::DoAnimationTick(uint32_t time, float elapsed)
{
	if (GetSpeedModifier() < 1e-05f)
		return true;

	if (isAdrift)
		adriftTime += elapsed;
	if (adriftTime > 60000.0f)
		PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);

	if (speed != 0.0f)
		UpdateActiveSound(elapsed);

	if (towedBoat) {
		cS3DTransform transform;
		GetTransform(transform);
		if (ropeEffect) {
			ropeEffect->SetSourceTransform(transform);
			if (!ropeEffect->IsStarted())
				ropeEffect->Start(0);
		}
	}
	else if (ropeEffect->IsStarted())
		ropeEffect->Stop(0);

	bool result = cSC4Automaton::DoAnimationTick(time, elapsed);
	if (!result)
		goto done;

	if (speed < 0.0f)
		backwardTime += elapsed;
	else
		backwardTime = 0;

	{
		static float minMovement = gCity_00572CF0->CellWidthX() * 0.2f;
		float x = currentPosition.x - previousPosition.x;
		float y = currentPosition.y - previousPosition.y;
		float z = currentPosition.z - previousPosition.z;
		cS3DVector3 turned;
		turned.x = currentDirection.x - previousDirection.x;
		turned.y = currentDirection.y - previousDirection.y;
		turned.z = currentDirection.z - previousDirection.z;
		if (speed == 0.0f &&
			(float)sqrt(z * z + y * y + x * x) < minMovement &&
			(float)sqrt(turned.z * turned.z + turned.y * turned.y + turned.x * turned.x) < gStopDistance_00572CF0) {
			if ((stillTime += elapsed) > gStopTime_00572CF0)
				StopRegularEffects();
		}
		else {
			StartRegularEffects();
			stillTime = 0;
		}
	}

	if (stillTime > gIdleLimit_00572CF0 &&
		!FindState(7) && !FindState(kStateFollowing) && !FindState(kStateWaiting) &&
		!FindState(kStateQueueing) && !FindState(kStateUndocking) && !FindState(0x10))
		return false;

	if (FindState(0x10) || FindState(kStateQueueing) || FindState(kStateDocking) || FindState(kStateUndocking) ||
		FindState(kStateFollowing) || wasTowed || isAdrift)
		goto done;

	// A boat that is too old fades out, but one on the screen stays and has no limit any more.
	if (maxAge != 0.0f && age > maxAge) {
		cSC4WatercraftManager *manager = static_cast<cSC4WatercraftManager *>(gCity_00572CF0->GetWatercraftManager());
		if (manager && manager->IsAutomatonOnscreen(this) && !FindState(kStateWaiting)) {
			SetAutomataFlag(0x10000, false);
			maxAge = 0;
		}
		else
			PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
		goto done;
	}
	if (FindState(kStateWaiting) || reinterpret_cast<int32_t>(GetBehavior()) == 7)
		goto done;

	age += elapsed;
	if (Engine_MovementPossible()) {
		float limit = maxTickTime;
		float step;
		if (elapsed < 0.0f)
			step = 0.0f;
		else if (elapsed > limit)
			step = limit;
		else
			step = elapsed;
		Engine_AIBoatMotion(step);
		Movement_PositionNew(step);
		Engine_DetectCollision();
		Ferry_DockRequests();
		Ferry_ClearDockRequests();
	}
	else if (OnLand())
		PushState(kStateRemove, 0, -1.0f, false, 0, 0, 0);

done:
	UpdateEffects();
	UpdateLighting();
	return result;
}
#pragma code_seg()
