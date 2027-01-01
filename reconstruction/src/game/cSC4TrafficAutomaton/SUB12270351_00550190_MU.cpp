// cSC4TrafficAutomaton::DoStraightLineTick: moves the automaton straight towards its target over the terrain.
#include <math.h>
#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"
#pragma intrinsic(sqrt)

extern const float DAT_00b0a07c_00550190;    // 1.0f
extern float DAT_00b2293c_00550190;          // fill value of an unset vector component

__forceinline cS3DVector3 Normalized(const cS3DVector3 &self)
{ return self * (DAT_00b0a07c_00550190 / self.Length()); }

extern cISC4City *DAT_00b43cec_00550190;

#pragma code_seg(".text$00550190")
bool cSC4TrafficAutomaton::DoStraightLineTick(float elapsed)
{
	cS3DVector3 start(position);
	cS3DVector3 newDirection(0.0f, 0.0f, 0.0f);
	cS3DVector3 next(DAT_00b2293c_00550190);
	if (destination.x < 0.0f || destination.y < 0.0f || destination.z < 0.0f)
		destination = start;
	start.y = destination.y;
	cS3DVector3 step = destination - start;
	float remaining = step.Length();
	float distance = elapsed * (GetSpeedModifier() * GetCurrentSpeed());
	if (remaining > 0.0f && distance > 0.0f)
	{
		if (CheckAutomataFlag(8) && GetCollidingAutomaton(1.0f))
			remaining = 0.0f;
		step = Normalized(step) * distance;
		if (step.Length() >= remaining)
		{
			SetAutomataFlag(0x20, true);
			SetAutomataFlag(4, true);
			SendCallbackMessage(4, 0);
			return true;
		}
		SetAutomataFlag(0x20, false);
		next = position + step;
		if (next.x < 0.0f || next.z < 0.0f || DAT_00b43cec_00550190->SizeX() <= next.x || DAT_00b43cec_00550190->SizeZ() <= next.z)
			return false;
		UpdateOrientation(next, &newDirection.x);
		cISC4TrafficNetworkMap *network = DAT_00b43cec_00550190->GetTrafficNetwork();
		if (!CheckAutomataFlag(0x20000))
		{
			int surfaces = IsTrain() ? 2 : 0xc49;
			if (!network->ConstrainVectorToNetworkTile(position, next, surfaces))
				Remove(false);
			else
				next.y = network->GetRoadAltitude(next.x, next.z);
		}
		MoveTo(&next, &newDirection);
		return true;
	}
	SetAutomataFlag(0x20, true);
	SetAutomataFlag(4, true);
	SendCallbackMessage(4, 0);
	return true;
}
#pragma code_seg()
#pragma code_seg()
