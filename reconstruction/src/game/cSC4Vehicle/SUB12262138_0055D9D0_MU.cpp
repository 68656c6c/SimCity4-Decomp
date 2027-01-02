#include <math.h>
#include "cSC4Vehicle.h"

extern float DAT_00b22978_0055D9D0;          // fill value of an unset vector component
extern const float DAT_00a9bce0_0055D9D0;    // 1.0f, an own constant of this module (the other 1.0f here is the literal at 0x00a81228)

#pragma code_seg(".text$0055D9D0")
float cSC4Vehicle::GetSafeDistance()
{
	float leaderDistance = 16.0f;
	float endDistance = 16.0f;
	cS3DVector3 ownPosition = pathPosition;
	if (path && CheckAutomataFlag(0x10))
	{
		cS3DVector3 toEnd = path->back();
		toEnd -= ownPosition;
		endDistance = toEnd.Length();
		if (endDistance < DAT_00a9bce0_0055D9D0)
			endDistance = 0.0f;
	}
	if (leader && GetDetectCollisions())
	{
		cS3DVector3 leaderPosition(DAT_00b22978_0055D9D0);
		cS3DVector3 leaderDirection(DAT_00b22978_0055D9D0);
		leader->GetPosition(leaderPosition);
		leader->GetOrientation(leaderDirection);
		cS3DVector3 leaderRear = leaderPosition - leaderDirection * leader->GetRadius();
		float rearDistance = (leaderRear - ownPosition).Length();
		leaderDistance = (leaderPosition - ownPosition).Length();
		if (leaderDistance >= rearDistance)
			leaderDistance = rearDistance - 1.0f;
		else
			leaderDistance -= 3.0f;
		leaderDistance -= radius * 0.5f;
	}
	return endDistance < leaderDistance ? endDistance : leaderDistance;
}
#pragma code_seg()
