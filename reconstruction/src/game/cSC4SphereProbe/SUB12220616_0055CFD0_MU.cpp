// cSC4Vehicle::FindBackPosition (slot 182): finds the point where the rear end of the vehicle lies.
// The path is walked back from its last point, then the earlier paths of the history; when no point fits,
// the position is moved back along the path or along the heading.
// Declarations as in the matched siblings 0055D5A0 and 00550B60.
#include <deque>
#include <math.h>
#include <vector>
#pragma intrinsic(sqrt, fabs)
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "gzcom.h"
#include "cISC4PathInfo.h"

extern const float DAT_00b0a0e8;    // 1.0f
extern float DAT_00b22978;          // fill value of an unset vector component

inline bool IsNear(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return fabs(a.x - b.x) < 0.0001f && fabs(a.y - b.y) < 0.0001f && fabs(a.z - b.z) < 0.0001f;
}
inline void Scale(cS3DVector3 &vector, const float &factor) { vector.x *= factor; vector.y *= factor; vector.z *= factor; }
inline float Dot(const cS3DVector3 &vector, float x, float y, float z) { return vector.x * x + vector.y * y + vector.z * z; }

extern cISC4City *DAT_00b43cec;

struct tPathNode
{
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;   // 0x00
	uint32_t pathKey;                                 // 0x04
};
typedef std::deque<tPathNode> cPathHistory;

class cSC4Vehicle
{
public:
	bool FindBackPosition(const cS3DVector3 &position, cS3DVector3 &back, float distance, const cPathHistory &history);
	// 0x0055BB10, does not use this
	char IntersectSegmentSphere(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center, float radius,
		cS3DVector3 &first, cS3DVector3 &second);
	// 0x0055CFD0
	bool FindHitFacingCenter(const cS3DVector3 &start, const cS3DVector3 &end, const cS3DVector3 &center, float radius, cS3DVector3 &hit, float minCosine);

	char pad_0x000[0x58];
	cS3DVector3 direction;              // +0x58
	char pad_0x064[0x1f8 - 0x64];
	const cISC4PathInfo::tPathPoints *path;            // +0x1f8
	int segment;                        // +0x1fc
};

#pragma code_seg(".text$0055BB10")
char cSC4Vehicle::IntersectSegmentSphere(const cS3DVector3 &from, const cS3DVector3 &to, const cS3DVector3 &center, float radius,
	cS3DVector3 &first, cS3DVector3 &second)
{
	char count = 0;
	float t1 = 0.0f;
	float t2 = 0.0f;
	cS3DVector3 offset = from - center;
	cS3DVector3 along = to - from;
	float a = along.LengthSquared();
	float b = along.Dot(offset) * 2.0f;
	float c = offset.LengthSquared() - radius * radius;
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
bool cSC4Vehicle::FindHitFacingCenter(const cS3DVector3 &start, const cS3DVector3 &end, const cS3DVector3 &center, float radius, cS3DVector3 &hit, float minCosine)
{
    bool found = false;
    if (!IsNear(start, end))
    {
        cS3DVector3 secondHit(DAT_00b22978);
        cS3DVector3 direction = end - start;
        Scale(direction, DAT_00b0a0e8 / direction.Length());
        unsigned char hits = IntersectSegmentSphere(start, end, center, radius, hit, secondHit);
        if (hits == 2)
        {
            cS3DVector3 toCenter(DAT_00b22978);
            toCenter = center - secondHit;
            float distance = toCenter.Length();
            if (distance > 1e-5f)
            {
                Scale(toCenter, DAT_00b0a0e8 / distance);
                if (Dot(direction, toCenter.x, toCenter.y, toCenter.z) >= minCosine)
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
            float distance = toCenter.Length();
            if (distance > 1e-5f)
            {
                cS3DVector3 facing = toCenter;
                Scale(facing, DAT_00b0a0e8 / distance);
                if (Dot(direction, facing.x, facing.y, facing.z) >= minCosine)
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
bool cSC4Vehicle::FindBackPosition(const cS3DVector3 &position, cS3DVector3 &back, float distance, const cPathHistory &history)
{
	DAT_00b43cec->GetTrafficNetwork();
	const cISC4PathInfo::tPathPoints *points = path;
	cS3DVector3 point(DAT_00b22978);
	cS3DVector3 lastPoint(DAT_00b22978);
	bool found = false;
	cPathHistory::const_reverse_iterator it = history.rend();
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
					found = FindHitFacingCenter(point, lastPoint, position, distance, back, 0.1f);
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
		if (path && segment >= 0 && segment < path->size() - 1)
		{
			cS3DVector3 step = (*path)[segment + 1] - (*path)[segment];
			float length = step.Length();
			if (length >= 1e-5f)
			{
				step *= DAT_00b0a0e8 / length;
				back = position - step * distance;
			}
			else
				back = position - direction * distance;
		}
		else
			back = position - direction * distance;
	}
	return found;
}
#pragma code_seg()
// (0055BB10 has a source of its own by now, cSC4Vehicle/SUB12262138_0055BB10_MU.cpp; this function needs both callees visible)
