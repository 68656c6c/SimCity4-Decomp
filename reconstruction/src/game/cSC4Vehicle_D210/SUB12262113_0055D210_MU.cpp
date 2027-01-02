#include <math.h>
#include "cSC4Vehicle.h"
#pragma intrinsic(fabs, sqrt)

extern const float DAT_00b0a068_0055D210;    // 1.0f
extern float DAT_00b22978_0055D210;          // fill value of an unset vector component

__forceinline cS3DVector3 operator/(const cS3DVector3 &vector, float f)
{ return vector * (DAT_00b0a068_0055D210 / f); }

__forceinline float Length(const cS3DVector3 &vector)
{ return (float)sqrt((double)(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z)); }

__forceinline bool IsNear(const cS3DVector3 &vector, const cS3DVector3 &o)
{
	return (float)fabs(vector.x - o.x) < 0.0001f && (float)fabs(vector.y - o.y) < 0.0001f && (float)fabs(vector.z - o.z) < 0.0001f;
}

extern const cS3DVector3 kInvalidDirection_0055D210;
inline float Min_0055D210(float a, float b) { return a < b ? a : b; }

#pragma code_seg(".text$0055D210")
bool cSC4Vehicle::StartTrip(cISC4NetworkOccupant *occupant, uint32_t key, bool keepPosition)
{
	bool started = cSC4TrafficAutomaton::StartTrip(occupant, key, keepPosition);
	if (!started || !path || CheckAutomataFlag(0x2000))
		return started;
	if (pathDistance > 0.0f)
	{
		float step = Min_0055D210(pathDistance, GetSafeDistance());
		pathDistance = step;
		cS3DVector3 newDirection(DAT_00b22978_0055D210);
		cS3DVector3 start = (*path)[0];
		if (InterpolateAlongPath(step, start, pathPosition, &pathPointIndex, path, &pathDistance))
			newDirection = (*path)[pathPointIndex + 1] - (*path)[pathPointIndex];
		else
		{
			unsigned int count = path->size();
			newDirection = (*path)[count - 1] - (*path)[count - 2];
		}
		float size = Length(newDirection);
		if (size > 1e-05f)
		{
			newDirection *= DAT_00b0a068_0055D210 / size;
			if (!IsNear(previousOrientation, kInvalidDirection_0055D210))
				newDirection = (newDirection + newDirection + previousOrientation) / 3.0f;
		}
		else
		{
			newDirection = previousOrientation;
		}
		destination = pathPosition - newDirection * radius * 0.5f;
		MoveTo(&destination, &newDirection);
		previousOrientation = newDirection;
		SetAutomataFlag(0x20, false);
		return started;
	}
	pathInfo->SnapPointToPath(pathPosition, path);
	return started;
}
#pragma code_seg()
