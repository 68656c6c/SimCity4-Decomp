#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AD8F0")
uint32_t cSC4FireProtectionSimulator::GetTotalDispatchCount()
{
	uint32_t total = 0;
	uint32_t count;
	for (SC4OccupantList::iterator it = stations.begin(); it != stations.end(); ++it)
	{
		count = 0;
		cISCPropertyHolder *properties = (*it)->AsPropertyHolder();
		if (cSCPropertyHelp::GetPropertyValue(properties, 0x8f55dc5, count))
			total += count;
	}
	return total;
}
#pragma code_seg()
