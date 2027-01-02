#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6BD0")
cSC4PathFinder::TripNodeHashMap::~TripNodeHashMap()
{
	for (uint32_t i = 0; i < blocks.size(); i++)
	{
		if (blocks[i])
			operator delete(blocks[i]);
	}
}
#pragma code_seg()
