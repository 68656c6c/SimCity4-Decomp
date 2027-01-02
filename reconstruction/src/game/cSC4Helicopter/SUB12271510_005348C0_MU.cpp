// Vertical movement of a helicopter.
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4Helicopter.h"

extern cISTETerrain *gTerrain_005348C0;         // 0x00B43CF4
extern cISC4OccupantManager *gOccupantManager_005348C0;  // 0x00B43D0C

#pragma code_seg(".text$005348C0")
void cSC4Helicopter::MoveYReal(HELI_DATA *data, float elapsed)
{
	float altitude = GetAltitude(position);
	data->roofHeight = data->groundHeight = altitude * 3.3333333f;
	data->field_0x13c = 0;

	cISTETerrain *terrain = gTerrain_005348C0;
	// kept in a bool and used twice, as in the matched 0x0053AC50 (same class), 0x00507470 and 0x00503CB0
	bool inBounds = terrain->LocationIsInBounds(position.x, position.z);
	if (inBounds)
	{
		cISC4Occupant *building = 0;
		gOccupantManager_005348C0->GetFirstOccupantByPosition(building, position.x, position.z, 0x278128A0);
		if (building)
		{
			cS3DVector3 low, high;
			building->GetBoundingBox(&low, &high);
			data->roofHeight = high.y * 3.3333333f;
			building->Release();
		}
	}
	float surface = inBounds ? terrain->GetWaterLevel(position.x, position.z) : terrain->GetSeaLevel();
	data->isBelowWater = surface > altitude;

	if (data->state == 5 || data->state == 6)
		return;

	// velocity is read through operator[]: the binary copies this value with fld/fst, velocity.y copies it through a register
	if ((data->climbSpeed = data->movement.velocity[1]) > 0.0f)
		data->verticalDirection = 1;
	else
		data->verticalDirection = -1;

	if (data->engineRuns == 1 && data->rotorSpeed < 400.0f)
	{
		data->climbSpeed = 0.0f;
		data->movement.velocity[1] = 0.0f;
		return;
	}
	if (data->state == 0)
	{
		if (data->engineRuns == 0)
		{
			data->climbSpeed = 0.0f;
			data->movement.velocity[1] = 0.0f;
			return;
		}
		if (data->climbSpeed < 0.0f)
		{
			data->climbSpeed = 0.0f;
			data->movement.velocity[1] = 0.0f;
		}
	}
	data->movement.velocity[1] = data->climbSpeed;
	data->nodes[1]->position.y += elapsed * data->climbSpeed;
	data->height = data->nodes[1]->position.y - data->groundHeight;
	if (data->state == 0 && data->climbSpeed > 0.0f)
	{
		data->roll = data->field_0x108 = data->pitch = 0.0f;
		data->field_0x118 = 0.0f;
	}
}
#pragma code_seg()
