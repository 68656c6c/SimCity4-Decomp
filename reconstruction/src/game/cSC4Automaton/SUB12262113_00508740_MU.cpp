#include <math.h>
#include "cISC4City.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4Automaton.h"

extern float kOne_00508740;   // 0x00B09978

extern cISC4City *gCity_00508740;   // 0x00B43CEC

#pragma code_seg(".text$00508740")
inline void Advance_00508740(cTimedValue &value, float time)
{
	if (value.elapsed < value.duration)
	{
		value.elapsed += time;
		if (value.elapsed >= value.duration)
		{
			value.elapsed = 0.0f;
			value.duration = 0.0f;
			value.start = value.target;
		}
	}
}

bool cSC4Automaton::DoAnimationTick(uint32_t time, float elapsed)
{
	Advance_00508740(speed, elapsed * 0.001f);
	UpdateOpacity(elapsed);
	UpdateAnimation(elapsed);

	if (GetSelfControlling() && !DoStateTick(elapsed) && !GetReachedDestination())
	{
		if (destination.x < 0.0f || destination.y < 0.0f || destination.z < 0.0f)
			destination = position;

		cS3DVector3 toDestination = destination - position;
		cS3DVector3 oldPosition = position;
		float distance = toDestination.Length();
		if (distance > 0.01f)
		{
			toDestination *= kOne_00508740 / distance;
			direction = toDestination;

			cS3DVector3 velocity = direction * GetCurrentSpeed();
			cS3DVector3 newPosition = velocity * GetSpeedModifier() * elapsed + position;
			if (!CheckAutomataFlag(0x20000))
				gCity_00508740->GetTrafficNetwork()->ConstrainVectorToNetworkTile(position, newPosition, 0xc49);
			MoveTo(&newPosition, &direction);
			actualSpeed = (newPosition - oldPosition).Length() / elapsed;
		}
		else
		{
			SetAutomataFlag(4, true);
			SendCallbackMessage(4, 0);
		}
	}
	SendCallbackMessage(0, 0);
	return true;
}
#pragma code_seg()
