#include "cRZRandom.h"
#include "cSC4Automaton.h"

extern cRZRandomSuper DAT_00b21d78;

__forceinline cS3DVector3 operator*(float factor, const cS3DVector3 &v) { return cS3DVector3(factor * v.x, factor * v.y, factor * v.z); }

#pragma code_seg(".text$00511450")
bool cSC4Automaton::HandleEnterState(tAutomataState *state)
{
	if (state != 0)
	{
		state->savedFlags = automataFlags;
		PlayAnim(state->animOffset);
		if (state->sound != 0)
			StartSFX(state->sound);
		switch (state->stateType)
		{
		case 0xb:
		{
			tAutomataStateRandomWalk *walk = static_cast<tAutomataStateRandomWalk *>(state);
			walk->stateTime = -0.01f;
			walk->turnTime = 0.0f;
			walk->direction = direction;
			walk->isIdle = false;
			break;
		}
		case 0xf:
		{
			tAutomataStatePlopJump *jump = static_cast<tAutomataStatePlopJump *>(state);
			jump->groundHeight = position.y;
			jump->fallSpeed = (float)(DAT_00b21d78.RandomDoubleRangeUniform(30.0, 50.0) * 0.0002777778f);
			break;
		}
		case 0xe:
		{
			tAutomataStatePlummet *plummet = static_cast<tAutomataStatePlummet *>(state);
			plummet->field_0x38 = 0.0f;
			plummet->duration = (float)(DAT_00b21d78.RandomDoubleRangeUniform(1.0, 2.5) * 1000.0);
			plummet->startSlope = direction.y;
			plummet->field_0x28 = -15.0f * 0.0002777778f;
			plummet->field_0x2c = 0.5f;
			plummet->field_0x3c = 0;
			break;
		}
		case 0x10:
		{
			tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
			drive->field_0x28 = 0.0f;
			drive->driveDirection = direction;
			drive->previousDirection = drive->driveDirection;
			drive->rearPosition = position - (radius * direction) * 0.5f;
			drive->field_0x5c = 0.0f;
			drive->field_0x2c = 0.0f;
			drive->field_0x214 = 0;
			drive->field_0x218 = 0;
			drive->field_0x228 = false;
			drive->field_0x60 = 0.0f;
			drive->field_0x229 = false;
			drive->field_0x22c = -1;
			drive->field_0x230 = -1;
			SetMarkedForRemove(false);
			SetOpacity(1.0f, 0.0f);
			SetAutomataFlag(0x2000000, true);
			SetAutomataFlag(2, true);
			SetAutomataFlag(0x10000, true);
			speed.elapsed = 0.0f;
			speed.duration = 0.0f;
			speed.target = 0.0f;
			speed.start = 0.0f;
			for (int i = 0; i < 13; i++)
			{
				drive->commandTimes[i] = -1.0f;
				drive->field_0xf4[i] = 0;
				drive->field_0xe4[i] = false;
				drive->field_0x128[i] = -1;
				drive->field_0x15c[i] = 0;
				drive->field_0x190[i] = -1.0f;
				drive->field_0x1c4[i] = 0;
				drive->field_0x1f8[i] = true;
				drive->keepEffect[i] = false;
			}
			drive->commandTimes[4] = 0.0f;
			drive->field_0x74 = 0.0f;
			break;
		}
		case 0x14:
			AddToCollisionSystem(static_cast<tAutomataStateCollide *>(state));
			break;
		case 0x12:
			SetAutomataFlag(0x2000000, true);
			SetAutomataFlag(0x2000, true);
			break;
		}
		const tBehaviorTemplate *behavior = state->behavior;
		if (behavior != 0)
		{
			if (behavior->setsFlag0x2000) SetAutomataFlag(0x2000, true);
			if (behavior->setsFlag0x20000) SetAutomataFlag(0x20000, true);
			if (behavior->setsFlag0x40000) SetAutomataFlag(0x40000, true);
			if (behavior->setsFlag0x4000) SetAutomataFlag(0x4000, true);
			if (behavior->setsFlag0x400000) SetAutomataFlag(0x400000, true);
			if (behavior->setsFlag0x800000) SetAutomataFlag(0x800000, true);
			SetSpeedFromBehaviorTemplate(behavior);
		}
		if (state->stateType == 1)
			Remove(false);
		SendCallbackMessage(0xc, state->stateType);
		if (state->controller != 0)
			return state->controller->HandleEnterState(this, state->stateType);
	}
	else
	{
		PlayAnim((uint32_t)0);
		SendCallbackMessage(0xc, 0);
	}
	return false;
}
#pragma code_seg()
