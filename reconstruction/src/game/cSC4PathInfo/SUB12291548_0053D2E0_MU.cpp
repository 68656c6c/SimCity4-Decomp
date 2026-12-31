// Snaps a position to a path: to the point where a line of half length 8 across the path runs through it, or to the
// nearer end of the path. Returns the index of the path's segment, -1 for an empty path.
#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector2.h"
#include "cSC4PathInfo.h"

inline float LengthSquared(const cS3DVector3 &v) { float sum = v.z * v.z; sum += v.y * v.y; sum += v.x * v.x; return sum; }
inline double Length(const cS3DVector3 &v) { return sqrt(LengthSquared(v)); }
bool LinesIntersect2D_0053D2E0(const cS3DVector2 &start1, const cS3DVector2 &end1, const cS3DVector2 &start2, const cS3DVector2 &end2, cS3DVector2 &point);   // 0x005D74D0
float Distance_0053D2E0(const cS3DVector2 &a, const cS3DVector2 &b);        // 0x005D6FC0
#pragma code_seg(".text$0053D2E0")
int32_t cSC4PathInfo::SnapPointToPath(cS3DVector3 &position, const tPathPoints *path) const
{
	if (!path || path->empty())
		return -1;
	tPathPoints::const_iterator point = path->begin();
	cS3DVector3 previous(*point);
	int index = 0;
	cS3DVector2 lineStart, lineEnd, segmentStart, segmentEnd, crossing;
	bool found = false;
	for (++point; point != path->end(); ++point, ++index)
	{
		cS3DVector3 step(*point - previous);
		float stepX = step.x;
		float stepZ = step[2];	// (scale * x, but z * scale in the binary; member for x and index for z found by trying)
		float lengthSquared = LengthSquared(step);
		if (lengthSquared > 0.0f)
		{
			float scale = 8.0f / sqrt(lengthSquared);
			stepX *= scale;
			stepZ *= scale;
		}
		lineStart.x = position[0] + stepZ;
		lineStart.y = position[2] - stepX;
		lineEnd.x = position[0] - stepZ;
		lineEnd.y = position[2] + stepX;
		segmentStart.x = previous.x;
		segmentStart.y = previous.z;
		segmentEnd.x = point->x;
		segmentEnd.y = point->z;
		if (LinesIntersect2D_0053D2E0(lineStart, lineEnd, segmentStart, segmentEnd, crossing))
		{
			position[0] = crossing.x;
			position[2] = crossing.y;
			float segmentLength = Distance_0053D2E0(segmentStart, segmentEnd);
			float crossingLength = Distance_0053D2E0(segmentStart, crossing);
			float part = segmentLength < 0.0001f ? 0.0f : crossingLength / segmentLength;
			position[1] = (point->y - previous.y) * part + previous.y;
			found = true;
			break;
		}
		previous = *point;
	}
	if (!found)
	{
		cS3DVector3 delta(position - path->front());
		float start = LengthSquared(delta);
		delta = position - path->back();
		float end = LengthSquared(delta);
		if (sqrt(start) <= sqrt(end))
		{
			position = path->front();
			index = 0;
		}
		else
		{
			position = path->back();
			index = path->size() - 2;
		}
	}
	return index;
}
#pragma code_seg()
