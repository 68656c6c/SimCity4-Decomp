// Collisions of a flying helicopter with buildings and with the ground.
#include <algorithm>
#include <list>
#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cISC4AEMSEvents.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantFilter.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cISC4Occupant.h"
#include "cSC4Helicopter.h"
#include "cGZAllocatorServiceSTLAllocator.h"

extern float DAT_00b22898_0053AC50;   // coordinate of a point that was not set yet

// codegen-only: __forceinline; the binary has it expanded everywhere.
__forceinline float Dot(const cS3DVector3 &vector, const cS3DVector3 &other)
{ return vector.z * other.z + vector.y * other.y + vector.x * other.x; }

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_0053AC50;

struct cISC4AutomataManager { char pad_0x000[0xa98]; cISC4OccupantFilter *occupantFilter; };
cISC4AEMSEvents *GetAudioSystem_0053AC50();         // 0x00602640

extern cISTETerrain *gTerrain_0053AC50;              // 0xB43CF4
extern cISC4OccupantManager *gOccupantManager_0053AC50;   // 0xB43D0C
extern cISC4City *gCity_0053AC50;                    // 0xB43CEC
extern cISC4LotManager *gLotManager_0053AC50;      // 0xB43D08
extern cRZRandomSuper gRandom_0053AC50;                   // 0xB21D78

#pragma code_seg(".text$0053AC50")
void cSC4Helicopter::DetectCollisions()
{
	if (heliData->state == 0)
		return;
	bool inCity = gTerrain_0053AC50->LocationIsInBounds(position.x, position.z);
	if (inCity)
	{
		cS3DVector3 minimum, maximum;
		GetBoundingBox(&minimum, &maximum);
		OccupantList_0053AC50 occupants;
		gOccupantManager_0053AC50->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, 0x278128a0u, 0xffffffff);
		if (occupants.empty())
		{
			cISC4OccupantFilter *filter = gCity_0053AC50->GetAircraftManager()->occupantFilter;
			gOccupantManager_0053AC50->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, filter, 0xffffffff);
			if (occupants.empty())
				gOccupantManager_0053AC50->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), &minimum.x, &maximum.x, 0xc772bf98u, 0xffffffff);
		}
		if (!occupants.empty())
		{
			if (isPlayerDriven && heliData->state == 1)
			{
				cISC4AEMSEvents *audio = GetAudioSystem_0053AC50();
				audio->EndSound(7);
				audio->StartSound(7);
			}
			cISC4Occupant *occupant = occupants.front();
			cS3DVector3 center(DAT_00b22898_0053AC50, DAT_00b22898_0053AC50, DAT_00b22898_0053AC50);
			occupant->GetPosition(&center);
			cS3DVector3 boxMinimum, boxMaximum;
			occupant->GetBoundingBox(&boxMinimum, &boxMaximum);

			// Where the line from the occupant through the helicopter leaves the bounding box.
			// The binary reads the position through its own pointer here ([ebp+4]) and through "this" further down.
			const cS3DVector3 &place = position;
			float scale = 100.0f;
			cS3DVector3 hit;
			hit.x = place.x - center.x;
			hit.y = place.y - center.y;
			hit.z = place.z - center.z;
			hit *= scale;
			if (hit.x > 0.0f && hit.x + center.x > boxMaximum.x)
			{
				scale = (boxMaximum.x - center.x) / hit.x;
				hit *= scale;
			}
			if (hit.x < 0.0f && hit.x + center.x < boxMinimum.x)
			{
				scale = (boxMinimum.x - center.x) / hit.x;
				hit *= scale;
			}
			if (hit.y > 0.0f && hit.y + center.y > boxMaximum.y)
			{
				scale = (boxMaximum.y - center.y) / hit.y;
				hit *= scale;
			}
			if (hit.z > 0.0f && hit.z + center.z > boxMaximum.z)
			{
				scale = (boxMaximum.z - center.z) / hit.z;
				hit *= scale;
			}
			if (hit.z < 0.0f && hit.z + center.z < boxMinimum.z)
			{
				scale = (boxMinimum.z - center.z) / hit.z;
				hit *= scale;
			}
			hit += center;

			// Normal of the box side nearest to that point.
			cS3DVector3 normal(DAT_00b22898_0053AC50, DAT_00b22898_0053AC50, DAT_00b22898_0053AC50);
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

			float impact = std::max(0.1f, Dot(-normal, heliData->movement.velocity));
			if (normal.y == 0.0f)
			{
				// against a wall: put the helicopter outside, spin it and push it away
				if (fabs(hit.x - center.x) > fabs(position.x - center.x))
					heliData->nodes[1]->position.x = hit.x * (10.0f / 3.0f);
				if (fabs(hit.z - center.z) > fabs(position.z - center.z))
					heliData->nodes[1]->position.z = hit.z * (10.0f / 3.0f);
				bool fromLeft = true;
				const cS3DVector3 &velocity = heliData->movement.velocity;
				if (!(normal.x * velocity.z - normal.z * velocity.x > 0.0f))
					fromLeft = false;
				float spin = (float)(gRandom_0053AC50.RandomDoubleRangeUniform(0.0, impact) * 3.0);
				if (!(heliData->pitch > 0.0f))
					spin = -spin;
				heliData->pitch += spin;
				spin = (float)(gRandom_0053AC50.RandomDoubleRangeUniform(0.0, impact) * 3.0);
				if (!fromLeft)
					spin = -spin;
				heliData->roll += spin;
				spin = (float)(gRandom_0053AC50.RandomDoubleRangeUniform(0.0, impact) * 3.0);
				if (fromLeft)
					spin = -spin;
				heliData->heading += spin;
				scale = impact * 0.03f;
				heliData->movement.velocity += normal * scale;
				if (heliData->movement.velocity.y > 0.0f)
					heliData->movement.velocity.y = 0.0f;
			}
			else
			{
				// on the roof
				if (fabs(hit.y - center.y) > fabs(position.y - center.y))
					heliData->nodes[1]->position.y = hit.y * (10.0f / 3.0f);
				heliData->movement.velocity.y = 0.0f;
				int32_t state = heliData->state;
				bool landing = state == 1;
				if (state == 4)
				{
					tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(FindState(0x10));
					if (drive && drive->field_0x2c < 0.0f)
					{
						drive->field_0x2c = 0.0f;
						landing = true;
					}
				}
				if (landing && (position - takeOffPosition).Length() < 8.0f)
					SetHelicopterState(0);
			}
			position = heliData->nodes[1]->position * 0.3f;
			gOccupantManager_0053AC50->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
		}
	}

	float altitude = GetAltitude(position);
	float limit = altitude + 30.0f;
	if (position.y < limit)
	{
		cISC4LotManager *lots = gLotManager_0053AC50;
		cISC4Lot *lot = inCity ? lots->GetLot(position) : 0;
		if (lot == lots->GetLot(takeOffPosition))
		{
			limit = altitude + 2.0f;
			if (!(position.y < limit))
				return;
		}
		position[1] = limit;
		heliData->nodes[1]->position[1] = limit * (10.0f / 3.0f);
	}
}
#pragma code_seg()
