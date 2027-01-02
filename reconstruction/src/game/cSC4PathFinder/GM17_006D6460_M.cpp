#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6460")
void cSC4PathFinder::TripNodePriorityQueue::UpdateNode(TripNode *node)
{
	uint32_t index = node->queueIndex;
	uint32_t parentIndex = index >> 1;
	while (parentIndex > 0)
	{
		TripNode *parent = nodes[parentIndex];
		if (!(parent->score > node->score))
			break;
		nodes[index] = parent;
		nodes[index]->queueIndex = index;
		index = parentIndex;
		parentIndex >>= 1;
	}
	nodes[index] = node;
	nodes[index]->queueIndex = index;
}
#pragma code_seg()
