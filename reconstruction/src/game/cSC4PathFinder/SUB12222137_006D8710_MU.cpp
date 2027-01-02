#include <algorithm>
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

// 0 west, 1 north, 2 east, 3 south
// The binary carries the direction in cl to one store at 0x006D8779, and compares the x values as int.
inline uint8_t GetDirection(int fromX, int fromZ, int toX, int toZ)
{
	if (toX < fromX)
		return 0;
	if (toX > fromX)
		return 2;
	return toZ >= fromZ ? 3 : 1;
}
#pragma code_seg(".text$006D8710")
void cSC4PathFinder::DoSuccessfulTrip()
{
	TripNode *node = lastNode;
	tripLength = node->cost;
	while (node->previous)
	{
		// 1 is the car
		if (node->previous->travelType == 1 && node->travelType != 1)
		{
			parkingX = node->x;
			parkingZ = node->z;
			parkingEdge = GetDirection(parkingX, parkingZ, node->previous->x, node->previous->z);
		}
		node = node->previous;
	}
	tripLength -= node->cost;
	tripLength = std::max(tripLength, 0.0f);
	if ((destinationFilter == kDestinationStandard || destinationFilter == kDestinationRect) && destinationWealth != 3)
	{
		if (lastNode->x >= cellCountX || lastNode->z >= cellCountZ)
		{
			cSC4TrafficSimulator::TrafficNeighborConnection *connection = trafficSimulator->GetTrafficNeighborConnection(lastNode->x, lastNode->z);
			if (connection)
				tripLength += connection->commuteCost;
		}
	}
	if (route)
	{
		route->clear();   // 0x006DB440
		TripNode *step = lastNode;
		do
		{
			route->push_front(RouteData(step->x, step->z, step->travelType));
			step = step->previous;
		}
		while (step);
	}
}
#pragma code_seg()
