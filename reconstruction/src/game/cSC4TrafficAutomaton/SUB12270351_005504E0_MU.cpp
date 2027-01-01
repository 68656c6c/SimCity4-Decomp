// cSC4TrafficAutomaton: walks along its path points.
#include <math.h>
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b2293c_005504E0;   // default fill value of an unset vector component
extern const float gOne_005504E0;     // 0x00B0A07C

inline void Normalize(cS3DVector3 &v) { float scale = gOne_005504E0 / v.Length(); v.x *= scale; v.y *= scale; v.z *= scale; }

#pragma code_seg(".text$005504E0")
bool cSC4TrafficAutomaton::InterpolateAlongPath(float distance, const cS3DVector3 &start, cS3DVector3 &position, int32_t *pointIndex,
	const cISC4PathInfo::tPathPoints *path, float *remaining)
{
	bool isMoving = false;
	cS3DVector3 target(DAT_00b2293c_005504E0);
	if (remaining)
		*remaining = 0.0f;
	if (!path)
	{
		path = this->path;
		if (!path)
			return false;
	}
	if (!pointIndex)
		pointIndex = &pathPointIndex;
	uint32_t count = path->size();
	position = start;
	if (*pointIndex < 0)
		*pointIndex = 0;
	else if ((uint32_t)*pointIndex >= count - 1)
	{
		if (remaining)
			*remaining = distance;
		return false;
	}
	uint32_t last = count - 1;
	bool done = false;
	while (!done && (uint32_t)*pointIndex < last)
	{
		target = (*path)[*pointIndex + 1];
		OffsetPathPoint(target);
		cS3DVector3 step(DAT_00b2293c_005504E0);
		step = target - position;
		float length = step.Length();
		if (length > 1e-05f)
			Normalize(step);
		if (length >= distance)
		{
			isMoving = true;
			position += step * distance;
			done = true;
		}
		else if ((uint32_t)++*pointIndex >= last)
		{
			if (length > 0.0f && distance > 0.0f)
			{
				if (remaining)
					*remaining = distance - length;
				position += step * distance;
			}
			isMoving = false;
			done = true;
		}
		else
		{
			distance -= length;
			position = target;
		}
	}
	return isMoving;
}
#pragma code_seg()
