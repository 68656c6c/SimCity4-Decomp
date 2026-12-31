// cSC4PathInfo::OffsetAndScissor (vtable slot 29): a copy of the path set, moved by an offset and cut off
// at a rectangle. Path keys: variant (4 bits), type (4), lane (8), from edge (8), to edge (8).
#include <math.h>
#include "cSC4PathInfo.h"
#include "SC4Rect.h"
#pragma intrinsic(fabs)

extern float DAT_00b228c4;   // (initial value of a point's coordinates)

// Point where the line crosses the rectangle side named by the outside bits; stores the side.
cS3DVector3 ComputeLineToRectIntersection(const SC4Rect<float> &rect, uint32_t outside, const cS3DVector3 &from, const cS3DVector3 &to, uint8_t *side);   // 0x0053D160
void ComputePathLength(cISC4PathInfo::tPath *path);                         // 0x0053D280

// Side of the rectangle that a point lies on: 0 left, 1 top, 2 right, 3 bottom.
inline uint8_t GetRectSide(const cS3DVector3 &point, const SC4Rect<float> &rect)
{
	if (fabs(point.x - rect.left) <= 0.1f)
		return 0;
	if (fabs(point.z - rect.top) <= 0.1f)
		return 1;
	if (fabs(point.x - rect.right) <= 0.1f)
		return 2;
	if (fabs(point.z - rect.bottom) <= 0.1f)
		return 3;
	return 0xff;
}
inline bool operator!=(const cS3DVector3 &a, const cS3DVector3 &b)
{
	return fabs(a.x - b.x) >= 0.001f || fabs(a.y - b.y) >= 0.001f || fabs(a.z - b.z) >= 0.001f;
}

// Sides of the rectangle that a point lies outside of: 1 left, 2 top, 4 right, 8 bottom.
inline uint32_t GetOutsideBits(const cS3DVector3 &point, const SC4Rect<float> &rect)
{
	uint32_t outside = 0;
	if (point.x < rect.left)
		outside += 1;
	if (point.z < rect.top)
		outside += 2;
	if (point.x > rect.right)
		outside += 4;
	if (point.z > rect.bottom)
		outside += 8;
	return outside;
}
// Its body is visible to OffsetAndScissor in the binary.
#pragma code_seg(".text$0053D160")
cS3DVector3 ComputeLineToRectIntersection(const SC4Rect<float> &rect, uint32_t outside, const cS3DVector3 &from, const cS3DVector3 &to, uint8_t *side)
{
	float t = 0.0f;
	if (outside & 1)
	{
		float crossing = (rect.left - from.x) / (to.x - from.x);
		if (crossing >= t) { *side = 0; t = crossing; }
	}
	if (outside & 2)
	{
		float crossing = (rect.top - from.z) / (to.z - from.z);
		if (crossing >= t) { *side = 1; t = crossing; }
	}
	if (outside & 4)
	{
		float crossing = (rect.right - from.x) / (to.x - from.x);
		if (crossing >= t) { *side = 2; t = crossing; }
	}
	if (outside & 8)
	{
		float crossing = (rect.bottom - from.z) / (to.z - from.z);
		if (crossing >= t) { *side = 3; t = crossing; }
	}
	cS3DVector3 result = (to - from) * t + from;
	return result;
}
#pragma code_seg(".text$00541AE0")
cISC4PathInfo *cSC4PathInfo::OffsetAndScissor(float offsetX, float offsetY, float offsetZ, const SC4Rect<float> &rect)
{
	cSC4PathInfo *copy = new cSC4PathInfo;
	copy->AddRef();
	copy->SetUseElevationFlag(UseElevation());

	for (tPathMap::const_iterator it = paths.begin(), end = paths.end(); it != end; ++it)
	{
		uint32_t key = it->first;
		cS3DVector3 previous(DAT_00b228c4);
		uint32_t previousOutside;
		bool havePrevious = false;
		uint8_t from, to;
		tPath clipped;   // only its points are used; the slot has the size of a whole entry
		int type = (key >> 24) & 0xF;
		uint8_t lane = (uint8_t)(key >> 16);

		for (tPathPoints::const_iterator p = it->second.points.begin(); p != it->second.points.end(); ++p)
		{
			cS3DVector3 point(offsetX + p->x, offsetY + p->y, offsetZ + p->z);
			uint32_t outside = GetOutsideBits(point, rect);
			if (outside == 0)
			{
				if (!havePrevious)
					from = GetRectSide(point, rect);
				else if (previousOutside != 0)
					clipped.points.push_back(ComputeLineToRectIntersection(rect, previousOutside, previous, point, &from));
				if (clipped.points.empty() || clipped.points.back() != point)
					clipped.points.push_back(point);
			}
			else if (havePrevious)
			{
				uint32_t changed = previousOutside ^ outside;
				if (previousOutside == 0)
				{
					cS3DVector3 crossing = ComputeLineToRectIntersection(rect, changed, point, previous, &to);
					while (!clipped.points.empty() && &clipped.points.front() != &clipped.points.back() && !(clipped.points.back() != crossing))
						clipped.points.pop_back();
					clipped.points.push_back(crossing);
					tPath *path = copy->NewPath(copy->GetUniquePathKey(type, from, to, lane));
					if (path)
					{
						path->points.swap(clipped.points);
						path->flags = it->second.flags;
						ComputePathLength(path);
					}
					clipped.points.clear();
				}
				else if (!(outside & previousOutside))
				{
					cS3DVector3 direction = point - previous;
					float start = 0.0f;
					float stop = 1.0f;
					if (changed & 1)
					{
						float t = (rect.left - previous.x) / (point.x - previous.x);
						if (previousOutside & 1)
						{
							if (t >= start)
							{
								start = t;
								from = 0;
							}
						}
						else if (t <= stop)
						{
							stop = t;
							to = 0;
						}
					}
					if (changed & 2)
					{
						float t = (rect.top - previous.z) / (point.z - previous.z);
						if (previousOutside & 2)
						{
							if (t >= start)
							{
								start = t;
								from = 1;
							}
						}
						else if (t <= stop)
						{
							stop = t;
							to = 1;
						}
					}
					if (changed & 4)
					{
						float t = (rect.right - previous.x) / (point.x - previous.x);
						if (previousOutside & 4)
						{
							if (t >= start)
							{
								start = t;
								from = 2;
							}
						}
						else if (t <= stop)
						{
							stop = t;
							to = 2;
						}
					}
					if (changed & 8)
					{
						float t = (rect.bottom - previous.z) / (point.z - previous.z);
						if (previousOutside & 8)
						{
							if (t >= start)
							{
								start = t;
								from = 3;
							}
						}
						else if (t <= stop)
						{
							stop = t;
							to = 3;
						}
					}
					if (stop > start)
					{
						tPath *path = copy->NewPath(copy->GetUniquePathKey(type, from, to, lane));
						if (path)
						{
							path->points.push_back(direction * start + previous);
							path->points.push_back(direction * stop + previous);
							path->flags = it->second.flags;
							ComputePathLength(path);
						}
					}
				}
			}
			previous = point;
			previousOutside = outside;
			havePrevious = true;
		}

		if (havePrevious && previousOutside == 0)
		{
			to = GetRectSide(previous, rect);
			tPath *path = copy->NewPath(copy->GetUniquePathKey(type, from, to, lane));
			if (path)
			{
				path->points.swap(clipped.points);
				path->flags = it->second.flags;
				ComputePathLength(path);
			}
		}
	}
	copy->RemoveDuplicatePaths();
	return copy;
}
#pragma code_seg()
