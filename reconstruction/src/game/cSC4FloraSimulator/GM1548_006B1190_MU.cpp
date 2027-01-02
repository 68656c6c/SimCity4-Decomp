#include "cISC4Occupant.h"
#include "cRZAutoRefCount.h"
#include "cSC4FloraSimulator.h"

inline SC4OccupantList::iterator FindOccupant(SC4OccupantList::iterator first, SC4OccupantList::iterator last, const cRZAutoRefCount<cISC4Occupant> &occupant)
{
	while (first != last && *first != occupant.p)
		++first;
	return first;
}

#pragma code_seg(".text$006B1190")
void cSC4FloraSimulator::DoOccupantRemoved(cISC4Occupant *occupant, uint32_t occupantType)
{
	if (occupantType == 0x74758926 && !deadOccupants.empty())
	{
		SC4OccupantList::iterator it = FindOccupant(deadOccupants.begin(), deadOccupants.end(), cRZAutoRefCount<cISC4Occupant>(occupant));
		if (it != deadOccupants.end())
		{
			occupant->Release();
			deadOccupants.erase(it);
		}
	}
}
#pragma code_seg()
