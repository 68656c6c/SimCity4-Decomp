// cSC4Vehicle::FindBackPosition (slot 182): finds the point where the rear end of the vehicle lies.
// The path is walked back from its last point, then the earlier paths of the history; when no point fits,
// the front is moved back along the path or along the direction of the vehicle.
// Declarations as in the matched siblings 0055D5A0 and 00550B60.
#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include "cISC4City.h"
#include "cSC4Vehicle.h"

extern const float DAT_00b0a0e8;    // 1.0f
extern float DAT_00b22978;          // fill value of an unset vector component

inline bool IsNear(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return fabs(a.x - b.x) < 0.0001f && fabs(a.y - b.y) < 0.0001f && fabs(a.z - b.z) < 0.0001f;
}
inline void Scale(cS3DVector3 &vector, const float &factor) { vector.x *= factor; vector.y *= factor; vector.z *= factor; }
inline float Dot(const cS3DVector3 &vector, float x, float y, float z) { return vector.x * x + vector.y * y + vector.z * z; }

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$0055BB10")
uint8_t cSC4Vehicle::LineIntersectsSphere(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center, float sphereRadius,
	cS3DVector3 &first, cS3DVector3 &second) const
{
	uint8_t count = 0;
	float t1 = 0.0f;
	float t2 = 0.0f;
	cS3DVector3 offset = from - center;
	cS3DVector3 along = to - from;
	float a = along.LengthSquared();
	float b = along.Dot(offset) * 2.0f;
	float c = offset.LengthSquared() - sphereRadius * sphereRadius;
	float discriminant = b * b - c * a * 4.0f;
	if (discriminant >= 0.0f)
	{
		float root = (float)sqrt(discriminant);
		t1 = (root - b) / (a * 2.0f);
		t2 = (-b - root) / (a * 2.0f);
		if (t1 >= 0.0f && t1 <= 1.0f)
		{
			count = 1;
			first = along * t1 + from;
		}
		if (t2 >= 0.0f && t2 <= 1.0f)
		{
			second = along * t2 + from;
			if (++count == 1)
				first = second;
		}
	}
	return count;
}
#pragma code_seg()

#pragma code_seg(".text$0055CFD0")
bool cSC4Vehicle::FindPathIntersection(const cS3DVector3 &start, const cS3DVector3 &end, const cS3DVector3 &center, float circleRadius, cS3DVector3 &hit, float minCosine)
{
    bool found = false;
    if (!IsNear(start, end))
    {
        cS3DVector3 secondHit(DAT_00b22978);
        cS3DVector3 pathDirection = end - start;
        Scale(pathDirection, DAT_00b0a0e8 / pathDirection.Length());
        unsigned char hits = LineIntersectsSphere(start, end, center, circleRadius, hit, secondHit);
        if (hits == 2)
        {
            cS3DVector3 toCenter(DAT_00b22978);
            toCenter = center - secondHit;
            float centerDistance = toCenter.Length();
            if (centerDistance > 1e-5f)
            {
                Scale(toCenter, DAT_00b0a0e8 / centerDistance);
                if (Dot(pathDirection, toCenter.x, toCenter.y, toCenter.z) >= minCosine)
                {
                    hit = secondHit;
                    found = true;
                }
            }
        }
        if (!found && hits >= 1)
        {
            cS3DVector3 toCenter(DAT_00b22978);
            toCenter = center - hit;
            float centerDistance = toCenter.Length();
            if (centerDistance > 1e-5f)
            {
                cS3DVector3 facing = toCenter;
                Scale(facing, DAT_00b0a0e8 / centerDistance);
                if (Dot(pathDirection, facing.x, facing.y, facing.z) >= minCosine)
                {
                    found = true;
                }
            }
        }
    }
    return found;
}
#pragma code_seg()

#pragma code_seg(".text$0055FE60")
bool cSC4Vehicle::FindBackPosition(const cS3DVector3 &front, cS3DVector3 &back, float distance, const std::deque<tPathNode> &history)
{
	DAT_00b43cec->GetTrafficNetwork();
	const cISC4PathInfo::tPathPoints *points = path;
	cS3DVector3 point(DAT_00b22978);
	cS3DVector3 lastPoint(DAT_00b22978);
	bool found = false;
	std::deque<tPathNode>::const_reverse_iterator it = history.rend();
	if (points)
	{
		lastPoint = points->back();
		uint32_t i = points->size() - 2;
		for (;;)
		{
			for (;; i--)
			{
				if (i < points->size())
				{
					point = (*points)[i];
					found = FindPathIntersection(point, lastPoint, front, distance, back, 0.1f);
					if (found)
						break;
					lastPoint = point;
				}
				if (i <= 0)
					break;
			}
			if (found)
				break;
			if (it == history.rend())
				it = history.rbegin();
			else
				++it;
			if (it == history.rend())
				break;
			const tPathNode &node = *(it.base() - 1);
			if (!node.occupant)
				break;
			cISC4PathInfo *info = node.occupant->GetPathInfo();
			if (!info)
				break;
			points = info->GetPath(node.pathKey, 0);
			if (!points)
				break;
			i = points->size() - 2;
		}
	}
	if (!found)
	{
		if (path && pathPointIndex >= 0 && pathPointIndex < path->size() - 1)
		{
			cS3DVector3 step = (*path)[pathPointIndex + 1] - (*path)[pathPointIndex];
			float length = step.Length();
			if (length >= 1e-5f)
			{
				step *= DAT_00b0a0e8 / length;
				back = front - step * distance;
			}
			else
				back = front - direction * distance;
		}
		else
			back = front - direction * distance;
	}
	return found;
}
#pragma code_seg()
// (0055BB10 has a source of its own by now, cSC4Vehicle/SUB12262138_0055BB10_MU.cpp; this function needs both callees visible)
