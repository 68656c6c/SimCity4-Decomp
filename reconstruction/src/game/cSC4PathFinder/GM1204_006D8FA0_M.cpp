#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D8FA0")
// Adds the cell x, z to the search, reached from the node before, or gives its node the new way if that is cheaper.
// With isOutside it is the cell outside the city beyond the entry edge of x, z.
void cSC4PathFinder::AddTripNode(int32_t x, int32_t z, uint8_t entryEdge, uint8_t travelType, float cost, TripNode *previous, float limit, bool isOutside)
{
	if (rejectedTypes & (1 << travelType))
		return;
	uint32_t key = ((((uint32_t)previous->entryEdge << 2 | entryEdge) << 8 | travelType) << 8 | (uint8_t)x) << 8 | (uint8_t)z;
	if (isOutside)
		key |= 0x80000000;
	if (previous->previous && previous->previous->key == key)
		return;
	float newCost = cost + previous->cost;
	if (!(tripFlags & kTripUnlimited) && !(newCost <= limit))
	{
		if (++rejectedNodes[travelType] > 0x40)
			rejectedTypes |= (uint8_t)(1 << travelType);
		return;
	}
	TripNode *node = nodes.GetNode(key);
	bool isQueued = node->isQueued;
	if (isQueued && newCost >= node->cost)
		return;
	if (node->isClosed && newCost >= node->cost)
		return;
	node->previous = previous;
	node->isClosed = false;
	node->cost = newCost;
	node->score = EstimateCost(x, z) * heuristicWeight + newCost;
	node->entryEdge = entryEdge;
	if (isQueued)
	{
		queue.UpdateNode(node);
		return;
	}
	queue.Push(node);
	node->isQueued = true;
}
#pragma code_seg()
