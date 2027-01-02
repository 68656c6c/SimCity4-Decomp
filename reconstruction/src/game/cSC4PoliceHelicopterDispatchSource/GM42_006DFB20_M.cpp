#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006DFB20")
uint32_t cSC4FirePlaneDispatchSource::GetMaxPossibleDispatchCount()
{
	uint32_t total = 0;
	uint32_t count = 0;
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		GetDispatchesAtStation(*it, 0, 0, &count);
		total += count;
	}
	return total;
}
#pragma code_seg()
