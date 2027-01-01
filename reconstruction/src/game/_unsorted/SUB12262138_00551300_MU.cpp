// cSC4TrafficAutomaton::GetSafeDistance: how far the automaton may drive before it meets the end of its path or the
// automaton in front of it, at most 16.
#include <math.h>
#pragma intrinsic(sqrt)
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b2293c_00551300;          // fill value of an unset vector component

// a running sum: the binary squares z, y and x in this order, one expression squares z, x and y
inline float LengthSquared_00551300(const cS3DVector3 &v)
{
	float sum = v.z * v.z;
	sum += v.y * v.y;
	sum += v.x * v.x;
	return sum;
}
inline float Length(const cS3DVector3 &v) { return (float)sqrt(LengthSquared_00551300(v)); }
inline float Min_00551300(float a, float b) { return a < b ? a : b; }

#pragma code_seg(".text$00551300")
float cSC4TrafficAutomaton::GetSafeDistance()
{
	float leaderDistance = 16.0f;
	float pathDistance = 16.0f;
	cS3DVector3 offset(DAT_00b2293c_00551300);
	cS3DVector3 ownPosition(DAT_00b2293c_00551300);
	GetPosition(ownPosition);
	if (path && CheckAutomataFlag(0x10))
	{
		offset = path->back();
		offset -= ownPosition;
		pathDistance = Length(offset) - GetRadius();
		if (pathDistance < 1.0f)
			pathDistance = 0.0f;
	}
	if (leader && GetDetectCollisions())
	{
		leader->GetCollidePosition(offset);
		offset = offset - ownPosition;
		leaderDistance = Length(offset) - GetRadius() - 3.0f;
	}
	return Min_00551300(pathDistance, leaderDistance);
}
#pragma code_seg()
