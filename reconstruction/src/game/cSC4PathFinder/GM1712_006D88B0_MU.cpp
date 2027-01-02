#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D88B0")
void cSC4PathFinder::TripNodePriorityQueue::Push(TripNode *node)
{
	uint32_t index = ++count;
	if (index > lastIndex)
	{
		nodes.assign(index * 2, 0);
		lastIndex = nodes.size() - 1;
	}
	index = count;
	uint32_t parentIndex;
	while ((parentIndex = index >> 1) > 0)
	{
		TripNode *parent = nodes[parentIndex];
		if (!(parent->score > node->score))
			break;
		nodes[index] = parent;
		nodes[index]->queueIndex = index;
		index = parentIndex;
	}
	nodes[index] = node;
	nodes[index]->queueIndex = index;
}
#pragma code_seg()
