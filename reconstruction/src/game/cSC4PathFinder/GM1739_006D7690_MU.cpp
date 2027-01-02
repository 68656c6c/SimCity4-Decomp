#include "cSC4PathFinder.h"

extern "C" void Memset32_910003_006D7690(void *destination, int value, unsigned count);   // 0x00910003

#pragma code_seg(".text$006D7690")
cSC4PathFinder::TripNodeHashMap::TripNodeHashMap()
{
	TripNode *block = static_cast<TripNode *>(operator new(kNodesPerBlock * sizeof(TripNode)));
	blocks.push_back(block);
	end.node = block;
	end.blockEnd = block + kNodesPerBlock;
	end.block = 0;
	Memset32_910003_006D7690(buckets, 0, kBucketCount);
	bucketsEnd = buckets + kBucketCount;
}
#pragma code_seg()
