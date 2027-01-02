#include <math.h>
#include "cISC4City.h"
#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4EmergencyVehicle.h"

#pragma intrinsic(sqrt)

extern cISC4City *DAT_00b43cec_0052F9A0;
extern cISC4TrafficNetworkMap *DAT_00b43d54_0052F9A0;
extern unsigned char DAT_00b21cb8_0052F9A0;   // greatest distance in cells

#pragma code_seg(".text$0052F9A0")
bool cSC4EmergencyVehicle::CloseEnoughToDispatchDestination() const
{
	const cS3DVector3 &target = GetDispatchDestination();
	float dx = target.x - position.x;
	float dy = target.y - position.y;
	float dz = target.z - position.z;
	bool closeEnough = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz)) <= static_cast<float>(DAT_00b21cb8_0052F9A0 << 4);
	if (closeEnough)
	{
		int32_t cellX, cellZ;
		DAT_00b43cec_0052F9A0->PositionToCell(position.x, position.z, cellX, cellZ);
		for (cISC4TrafficNetworkMap::TileInfo *tile = DAT_00b43d54_0052F9A0->SafeGetTileInfoAtCell(cellX, cellZ); tile; tile = tile->next)
		{
			if (tile->occupant->HasAnyNetworkFlag(0x304))
			{
				closeEnough = false;
				break;
			}
		}
	}
	return closeEnough;
}
#pragma code_seg()
