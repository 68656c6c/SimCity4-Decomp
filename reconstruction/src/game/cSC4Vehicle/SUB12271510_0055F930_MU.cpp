#include "cSC4Vehicle.h"

extern cISC4TrafficNetworkMap *DAT_00b43d54_0055F930;
#pragma code_seg(".text$0055F930")
// goes on to the cell at the end of the path, on a path that leaves it towards `target` or else on any path
bool cSC4Vehicle::ChooseNewPlayerDriveDestination(const cS3DVector3 &target)
{
	cISC4TrafficNetworkMap *network = DAT_00b43d54_0055F930;
	bool entered = false;
	uint8_t side = (uint8_t)pathKey;
	uint8_t opposite = (side + 2) % 4;
	cISC4TrafficNetworkMap::TileInfo *neighbor = network->GetTileInfoAtNeighborEdge(networkOccupant, side, false, 1);
	if (neighbor)
	{
		cISC4NetworkOccupant *next = neighbor->occupant;
		cISC4PathInfo *paths = next->GetPathInfo();
		uint32_t nextKey = 0;
		uint8_t exitEdge;
		GetEdgeFromVector(next, target, exitEdge, true);
		const cISC4PathInfo::tPathPoints *nextPath = 0;
		std::vector<uint32_t> keys = paths->GetPathsNearStartPoint(1, pathPosition, opposite, exitEdge, 4.0f);
		if (!keys.empty())
		{
			nextKey = keys[0];
			nextPath = paths->GetPath(nextKey, 0);
		}
		if (!nextPath)
		{
			std::vector<uint32_t> anyKeys = paths->GetPathsNearStartPoint(1, pathPosition, opposite, 0xff, 4.0f);
			if (!anyKeys.empty())
			{
				nextKey = anyKeys[0];
				nextPath = paths->GetPath(nextKey, 0);
			}
		}
		if (nextPath)
		{
			entered = true;
			SetPath(next, nextKey, nextPath, true);
		}
	}
	return entered;
}
#pragma code_seg()
