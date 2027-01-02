#include "cSC4PathFinder.h"

int FUN_00910003(...);   // sets 32-bit values: destination, value, count

inline void cSC4PathFinder::TripNodeHashMap::Clear()
{
	TripNode *first = blocks[0];
	end.node = first;
	end.blockEnd = first + kNodesPerBlock;
	end.block = 0;
	FUN_00910003(buckets, 0, kBucketCount);
}

#pragma code_seg(".text$006D6730")
void cSC4PathFinder::ReleasePathNodes()
{
	nodes.Clear();
	if (!queue.IsEmpty())
		queue.count = 0;
	lastNode = 0;
}
#pragma code_seg()
