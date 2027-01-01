// cSC4Automaton::DoRandomWalkTick (slot +0x1c4): an automaton without a goal walks for a while, turns by a random angle
// now and then, and stands idle between two walks.
#include <math.h>
#include "cRZString.h"
#pragma intrinsic(sqrt, fabs, sin, cos, atan2)
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4Automaton.h"

extern const float DAT_00b09978_0050CF90;   // 1.0f

inline void Normalize(cS3DVector3 &v)
{
	float inverse = DAT_00b09978_0050CF90 / v.Length();
	v.x *= inverse;
	v.y *= inverse;
	v.z *= inverse;
}

extern cISC4City *DAT_00b43cec_0050CF90;

extern cRZRandomSuper DAT_00b21d78_0050CF90;

extern tBehaviorTemplate DAT_00b09988_0050CF90;           // default parameters
static const char *kIdleAnimation = "idle";      // 0x00B09954, used only here

#pragma code_seg(".text$0050CF90")
bool cSC4Automaton::DoRandomWalkTick(float elapsed)
{
	tAutomataStateRandomWalk *walk = static_cast<tAutomataStateRandomWalk *>(GetState());
	tBehaviorTemplate *params = walk->behavior;
	if (!params)
		params = &DAT_00b09988_0050CF90;
	float seconds = elapsed * 0.001f;
	if (walk->stateTime < 0.0f)
	{
		walk->stateTime += seconds;
		if (walk->stateTime >= 0.0f)
		{
			walk->stateTime = (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->walkTimeMin, params->walkTimeMax);
			SetSpeedFromBehaviorTemplate(params);
			walk->isIdle = false;
			PlayAnim(walk->animOffset);
		}
		else if (!walk->isIdle && GetCurrentSpeed() < 0.01f)
		{
			walk->isIdle = true;
			cRZString name(kIdleAnimation);
			PlayAnimByName(name);
		}
	}
	else
	{
		if (!(fabs(params->walkTimeMin - 1e-05f) < 0.0001f))
		{
			walk->stateTime -= seconds;
			if (walk->stateTime <= 0.0f)
			{
				walk->stateTime = (float)-DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->idleTimeMin, params->idleTimeMax);
				SetSpeed(0.0f, params->idleSpeedChangeTime);
				return true;
			}
		}
		walk->turnTime -= seconds;
		while (walk->turnTime <= 0.0f)
		{
			walk->turnTime += (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(params->turnTimeMin, params->turnTimeMax);
			float angle = (float)atan2(walk->direction[2], walk->direction[0]);
			float turn = (float)DAT_00b21d78_0050CF90.RandomDoubleRangeUniform(-params->turnRange - 1e-05, params->turnRange + 1e-05);
			angle += turn * 6.2831855f;
			if (turn < 0.0f)
				angle = angle - params->turnMinimum * 6.2831855f;
			else
				angle = angle + params->turnMinimum * 6.2831855f;
			walk->direction.Set((float)cos(angle), 0.0f, (float)sin(angle));
		}

		cS3DVector3 newDirection = walk->direction;
		if (!CheckAutomataFlag(0x4000))
			newDirection += attraction;
		cS3DVector3 newPosition = position;
		newDirection = newDirection * (elapsed * 0.002f) + direction;
		Normalize(newDirection);
		newPosition += newDirection * speed.GetCurrent() * GetSpeedModifier() * elapsed;
		cISC4TrafficNetworkMap *trafficNetwork = DAT_00b43cec_0050CF90->GetTrafficNetwork();
		if (!CheckAutomataFlag(0x20000))
			trafficNetwork->ConstrainVectorToNetworkTile(position, newPosition, 0xc49);
		else if (!CheckAutomataFlag(0x40000))
			newPosition[1] = trafficNetwork->GetRoadAltitude(newPosition[0], newPosition[2]);
		MoveTo(&newPosition, &newDirection);
		if (!CheckAutomataFlag(0x4000))
			UpdateAttraction();
	}
	return true;
}
#pragma code_seg()
