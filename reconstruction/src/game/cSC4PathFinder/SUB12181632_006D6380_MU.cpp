#include "cSC4PathFinder.h"

// Moves a node down until none of its two children has a lower score. __forceinline: the original has it expanded.
__forceinline void SiftDown_006D6380(cSC4PathFinder::TripNodePriorityQueue &queue, uint32_t index)
{
	for (;;)
	{
		if (index >= queue.count)
			return;
		uint32_t child = index * 2;
		uint32_t lowest = index;
		if (child > queue.count)
			return;
		cSC4PathFinder::TripNode **nodes = &queue.nodes[0];
		cSC4PathFinder::TripNode *node = nodes[index];
		if (nodes[child]->score < node->score)
			lowest = child;
		child++;
		if (child <= queue.count && nodes[child]->score < nodes[lowest]->score)
			lowest = child;
		if (lowest == index)
			return;
		nodes[index] = nodes[lowest];
		queue.nodes[index]->queueIndex = index;
		queue.nodes[lowest] = node;
		queue.nodes[lowest]->queueIndex = lowest;
		index = lowest;
	}
}

#pragma code_seg(".text$006D6380")
cSC4PathFinder::TripNode *cSC4PathFinder::TripNodePriorityQueue::Pop()
{
	TripNode *first = nodes[1];
	if (count == 1)
		count = 0;
	else
	{
		nodes[1] = nodes[count];
		nodes[1]->queueIndex = 1;
		count--;
		SiftDown_006D6380(*this, 1);
	}
	return first;
}
#pragma code_seg()
