#include <algorithm>
#include "cISC4Occupant.h"
#include "cSC4FirePlaneDispatchSource.h"

#pragma code_seg(".text$006ACB60")
void cSC4FirePlaneDispatchSource::DoOccupantRemoved(cISC4Occupant *occupant)
{
	if (occupant->GetType() == 0x278128a0)
	{
		SC4OccupantList::iterator it = std::find(stations.begin(), stations.end(), occupant);
		if (it != stations.end())
		{
			stations.erase(it);
			occupant->Release();
		}
	}
}
#pragma code_seg()
