#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4EmergencyVehicle.h"

extern cISC4TrafficNetworkMap *g_grid9B0_005329B0;

#pragma code_seg(".text$005329B0")
void cSC4EmergencyVehicle::HandleDispatched(const cS3DVector3 &position, cISC4Occupant *occupant)
{
	cSC4Vehicle::HandleDispatched(position, occupant);
	dispatchDestination = position;
	if (CheckAutomataFlag(0x400))
	{
		SetAutomataFlag(0x400, false);
		SetOpacity(1.0f, 0);
	}
	if (occupant || !sourceOccupant)
	{
		if (sourceOccupant)
			sourceOccupant->Release();
		sourceOccupant = occupant;
		if (occupant)
			occupant->AddRef();
	}
	if (!route.empty())
	{
		const tRouteStep &last = route.back();
		if (g_grid9B0_005329B0)
		{
			for (cISC4TrafficNetworkMap::TileInfo *tile = g_grid9B0_005329B0->SafeGetTileInfoAtCell(last.x, last.z); tile; tile = tile->next)
			{
				if (tile->occupant->HasAnyNetworkFlag(0x304))
				{
					AppendRouteToNearbyRoad(last.x, last.z, position);
					return;
				}
			}
		}
	}
}
#pragma code_seg()
