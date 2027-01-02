#include "cISC4NetworkOccupant.h"
#include "cISC4PathInfo.h"
#include "cSC4TrafficNetworkMap.h"

// times of the signals
extern float g_b21c74, g_b21c78;
extern float g_b21c7c;              // for roads
extern float g_b21c80_004AE9E0;     // for network type 6

#pragma code_seg(".text$004AE9E0")
void cSC4TrafficNetworkMap::InitializeIntersectionEdge(cISC4NetworkOccupant *occupant, cISC4NetworkOccupant *neighbor, IntersectionArray &intersection, IntersectionInfo &side, uint8_t edge)
{
	bool connects = true;
	if (!occupant->ConnectsToNeighbor(edge, 0) && !occupant->ConnectsToNeighbor(edge, 3) && !occupant->ConnectsToNeighbor(edge, 1) &&
		!occupant->ConnectsToNeighbor(edge, 7) && !occupant->ConnectsToNeighbor(edge, 8) && !occupant->ConnectsToNeighbor(edge, 6))
	{
		connects = false;
	}
	side.isChanging = false;
	side.type = 0;
	side.isOpen = true;
	if (occupant->GetPathInfo()->GetStopPointCount(0, edge, 0xff, 0xff) > 0 && connects)
	{
		if (occupant->IsOfType(1) || occupant->IsOfType(8))
		{
			side.type = 3;
			side.closedTime = 0;
			side.openTime = 0;
		}
		else if (neighbor && neighbor->IsOfType(3))
		{
			side.type = 1;
			side.closedTime = g_b21c74;
			side.openTime = g_b21c78;
		}
		else
		{
			side.type = 2;
			if (occupant->IsOfType(3))
				side.closedTime = g_b21c78;
			else if (occupant->IsOfType(0))
				side.closedTime = g_b21c7c;
			else if (occupant->IsOfType(6))
				side.closedTime = g_b21c80_004AE9E0;
			if (!neighbor)
				side.openTime = g_b21c7c;
			else if (neighbor->IsOfType(0))
				side.openTime = g_b21c7c;
			else if (neighbor->IsOfType(6))
				side.openTime = g_b21c80_004AE9E0;
		}
		if (side.type == 3)
		{
			side.isOpen = intersection.trains.empty();
			side.timeLeft = 0;
			return;
		}
		if (side.type == 1)
		{
			side.isOpen = false;
			side.timeLeft = side.closedTime;
			return;
		}
		bool isCrossDirection = edge == 1 || edge == 3;
		if (occupant->IsOfType(0))
		{
			side.isOpen = isCrossDirection ? roadPhase : !roadPhase;
			side.timeLeft = g_b21c7c - roadTimer;
			return;
		}
		if (occupant->IsOfType(6))
		{
			side.isOpen = isCrossDirection ? avenuePhase : !avenuePhase;
			side.timeLeft = g_b21c80_004AE9E0 - avenueTimer;
		}
	}
}
#pragma code_seg()
