// cSC4PathFinder::WasTripReversible: walks the path back from its last node and tests whether every step could
// also be made in the other direction.
#include "cSC4PathFinder.h"
#include "cSC4TrafficSimulator.h"

// Expanded accessors: the binary zero-extends the entry edge to pass it on and compares the four bits as a byte.
__forceinline bool HasConnection(const cSC4TrafficSimulator::CellConnections &cell, uint8_t type, uint8_t from, int to) { return (cell.connections[type] & (1 << (from + to * 4))) != 0; }
__forceinline uint8_t GetTransfers(const cSC4TrafficSimulator::CellConnections &cell, uint8_t type, uint8_t edge) { return (cell.transfers[type] >> (edge * 4)) & 0xf; }

// Side through which the step leaves; expanded in the binary, which widens its uint8_t result (xor al,al; movzx edx,al).
__forceinline uint8_t GetDirection(int fromX, int fromZ, int toX, int toZ)
{
	if (fromX < toX)
		return 0;
	if (fromX > toX)
		return 2;
	return fromZ >= toZ ? 3 : 1;
}

#pragma code_seg(".text$006D61E0")
bool cSC4PathFinder::WasTripReversible()
{
	TripNode *node = lastNode;
	if (!node)
		return true;
	int lastType = node->travelType;
	int lastDirection = -1;
	while (node->previous)
	{
		uint8_t type = node->travelType;
		TripNode *previous = node->previous;
		int x = node->x;
		int z = node->z;
		int previousX = previous->x;
		int previousZ = previous->z;
		uint8_t previousType = previous->travelType;
		if (IsInCity(x, z) && IsInCity(previousX, previousZ) && (x != previousX || z != previousZ))
		{
			const cSC4TrafficSimulator::CellConnections &cell = trafficSimulator->GetCellConnections(x, z);
			if (!(cell.flags & cSC4TrafficSimulator::CellConnections::kHasTunnel) || !(trafficSimulator->GetCellConnections(previousX, previousZ).flags & cSC4TrafficSimulator::CellConnections::kHasTunnel))
			{
				if (lastDirection != -1)
				{
					if (lastType != type)
					{
						if (GetTransfers(cell, type, lastDirection) == 0xf)
							return false;
					}
					else if (previousType == type)
					{
						if (!HasConnection(cell, type, node->entryEdge, lastDirection))
							return false;
					}
				}
				lastDirection = GetDirection(x, z, previousX, previousZ);
			}
			else
				lastDirection = -1;
		}
		else
			lastDirection = -1;
		lastType = type;
		node = previous;
	}
	return true;
}
#pragma code_seg()
