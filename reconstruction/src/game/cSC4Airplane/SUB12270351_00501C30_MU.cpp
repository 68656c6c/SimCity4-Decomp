// Finds a building in the way, puts the airplane outside of its box and lets it bounce off.
#include <algorithm>
#include <list>
#include <new>
#include <math.h>
#include <stddef.h>
#include "cISC4AEMSEvents.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#pragma intrinsic(sqrt, fabs, acos)
#include "cISTETerrain.h"
#include "cSC4Airplane.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern float DAT_00b21b00_00501C30;   // coordinate of a point that was not set yet

extern const float DAT_00b098f4_00501C30;  // 1.0f
// a loop over the components, as in 004FD420: the binary keeps the factor on the x87 stack after the last product
inline void Scale_00501C30(cS3DVector3 &vector, float factor) { for (int i = 0; i < 3; ++i) vector[i] *= factor; }
inline float Dot_00501C30(const cS3DVector3 &a, const cS3DVector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
// codegen-only: __forceinline on Normalize; the binary has it expanded everywhere, the plain inline form stays a call (tested here).
__forceinline void Normalize_00501C30(cS3DVector3 &vector) { Scale_00501C30(vector, DAT_00b098f4_00501C30 / vector.Length()); }
extern const cS3DVector3 DAT_00b09904_00501C30;   // (0, 0, 1), the direction of the model

struct cS3DQuaternion_00501C30
{
	cS3DVector3 axis;
	float w;
	// Shortest rotation that turns one direction into the other, expanded in 004FD420 and 00535560 too.
	// codegen-only: __forceinline, the plain member stays a call (tested), the binary expands it.
	__forceinline void SetRotationBetween(const cS3DVector3 &from, const cS3DVector3 &to)
	{
		float cosine = Dot_00501C30(from, to);
		if (cosine >= 0.9999f)
		{
			axis.Set(0.0f, 0.0f, 0.0f);
			w = 1.0f;
		}
		else if (cosine <= -0.9999f)
		{
			// opposite directions: any axis will do; (0, x, -y) is what the binary computes, although it is not at a right angle
			axis.Set(0.0f, from.x, -from.y);
			w = 0.0f;
			// the binary squares from.x read from the source vector and the negated from.y, as in matched 004FD420 and 00535560
			if (from.x * from.x + axis.z * axis.z < 0.0001f * 0.0001f)
				axis.Set(-from.z, 0.0f, from.x);
			Normalize_00501C30(axis);
		}
		else
		{
			cS3DVector3 normal = from.Cross(to);
			Normalize_00501C30(normal);
			Scale_00501C30(normal, (float)sqrt((1.0f - cosine) * 0.5f));
			axis = normal;
			w = (float)sqrt((1.0f + cosine) * 0.5f);
		}
	}
};

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_00501C30;

struct cISC4AutomataManager { char pad_0x000[0xa98]; cISC4OccupantFilter *occupantFilter; };
extern cISTETerrain *DAT_00b43cf4_00501C30;
extern cISC4City *DAT_00b43cec_00501C30;
extern cISC4OccupantManager *DAT_00b43d0c_00501C30;
cISC4AEMSEvents *FUN_00602640_00501C30();

#pragma code_seg(".text$00501C30")
void cSC4Airplane::DetectCollisions()
{
	if (!DAT_00b43cf4_00501C30->LocationIsInBounds(position.x, position.z))
		return;
	cS3DVector3 minimum, maximum;
	GetBoundingBox(&minimum, &maximum);
	OccupantList_00501C30 occupants;
	DAT_00b43d0c_00501C30->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, 0x278128a0u, 0xffffffff);
	if (occupants.empty())
	{
		// near the ground the box is cut off below the lowest flight height
		float lowest = GetAltitude(position) + 6.0f;
		if (minimum.y < lowest)
		{
			minimum.y = lowest;
			if (lowest > maximum.y)
				minimum.y = maximum.y - 1.0f;
		}
		cISC4OccupantFilter *filter = DAT_00b43cec_00501C30->GetAircraftManager()->occupantFilter;
		DAT_00b43d0c_00501C30->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, filter, 0xffffffff);
		if (occupants.empty())
			DAT_00b43d0c_00501C30->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, 0xc772bf98u, 0xffffffff);
	}
	if (!occupants.empty())
	{
		if (isPlayerDriven)
		{
			// the binary calls the same slot twice
			cISC4AEMSEvents *sounds = FUN_00602640_00501C30();
			sounds->StartSound(7);
			sounds->StartSound(7);
		}
		cISC4Occupant *occupant = occupants.front();
		cS3DVector3 center(DAT_00b21b00_00501C30, DAT_00b21b00_00501C30, DAT_00b21b00_00501C30);
		occupant->GetPosition(&center);
		cS3DVector3 boxMinimum, boxMaximum;
		occupant->GetBoundingBox(&boxMinimum, &boxMaximum);

		// Where the line from the occupant through the airplane leaves the bounding box.
		const cS3DVector3 &place = position;
		float scale = 100.0f;
		cS3DVector3 hit;
		hit.x = place.x - center.x;
		hit.y = place.y - center.y;
		hit.z = place.z - center.z;
		Scale_00501C30(hit, scale);
		if (hit.x > 0.0f && hit.x + center.x > boxMaximum.x)
		{
			scale = (boxMaximum.x - center.x) / hit.x;
			Scale_00501C30(hit, scale);
		}
		if (hit.x < 0.0f && hit.x + center.x < boxMinimum.x)
		{
			scale = (boxMinimum.x - center.x) / hit.x;
			Scale_00501C30(hit, scale);
		}
		if (hit.y > 0.0f && hit.y + center.y > boxMaximum.y)
		{
			scale = (boxMaximum.y - center.y) / hit.y;
			Scale_00501C30(hit, scale);
		}
		if (hit.z > 0.0f && hit.z + center.z > boxMaximum.z)
		{
			scale = (boxMaximum.z - center.z) / hit.z;
			Scale_00501C30(hit, scale);
		}
		if (hit.z < 0.0f && hit.z + center.z < boxMinimum.z)
		{
			scale = (boxMinimum.z - center.z) / hit.z;
			Scale_00501C30(hit, scale);
		}
		hit += center;

		// Normal of the box side nearest to that point.
		cS3DVector3 normal(DAT_00b21b00_00501C30, DAT_00b21b00_00501C30, DAT_00b21b00_00501C30);
		float nearest = 3.4028235e38f;
		float west = (float)fabs(hit.x - boxMinimum.x);
		if (west < nearest)
		{
			nearest = west;
			normal = cS3DVector3(-1.0f, 0.0f, 0.0f);
		}
		float east = (float)fabs(hit.x - boxMaximum.x);
		if (east < nearest)
		{
			nearest = east;
			normal = cS3DVector3(1.0f, 0.0f, 0.0f);
		}
		float top = (float)fabs(hit.y - boxMaximum.y);
		if (top < nearest)
		{
			nearest = top;
			normal = cS3DVector3(0.0f, 1.0f, 0.0f);
		}
		float north = (float)fabs(hit.z - boxMinimum.z);
		if (north < nearest)
		{
			nearest = north;
			normal = cS3DVector3(0.0f, 0.0f, -1.0f);
		}
		float south = (float)fabs(hit.z - boxMaximum.z);
		if (south < nearest)
			normal = cS3DVector3(0.0f, 0.0f, 1.0f);

		float impact = std::max(0.1f, Dot_00501C30(-normal, velocity));
		if (normal[1] == 0.0f)
		{
			// against a wall: put the airplane outside, push it away and point it along its new velocity
			if (fabs(hit.x - center.x) > fabs(position.x - center.x))
				position.x = hit.x;
			if (fabs(hit.z - center.z) > fabs(position.z - center.z))
				position.z = hit.z;
			velocity += normal * (impact * 2.0f);
			if (velocity.y > 0.0f)
				velocity.y = 0.0f;
			direction = velocity;
			if (direction.Length() > 0.0001f)
				Normalize_00501C30(direction);
			cS3DVector3 level(direction.x, 0.0f, direction.z);
			float length = level.Length();
			if (length > 0.0001f)
				Scale_00501C30(level, DAT_00b098f4_00501C30 / length);
			cS3DQuaternion_00501C30 rotation;
			rotation.SetRotationBetween(DAT_00b09904_00501C30, level);
			float sine = (float)sqrt(1.0f - rotation.w * rotation.w);
			float angle = (float)acos(rotation.w) * 2.0f;
			cS3DVector3 axis = rotation.axis * (fabs(sine) < 0.0001f ? 1.0f : 1.0f / sine);
			if (axis.y < 0.0f)
				angle = -angle;
			heading = -angle;
		}
		else
		{
			// on the roof
			if (fabs(hit.y - center.y) > fabs(position.y - center.y))
				position.y = hit.y;
			if (velocity.y < 0.0f)
				velocity.y = -velocity.y;
		}
		DAT_00b43d0c_00501C30->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
	}
}
#pragma code_seg()
