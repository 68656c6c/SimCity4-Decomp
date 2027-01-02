#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004ADEB0")
bool cTrafficNetworkFilter_NetworkMap::IsOccupantIncluded(cISC4Occupant *occupant)
{
	bool isIncluded = false;
	if (occupant->GetType() == 0xc772bf98)
	{
		cISC4NetworkOccupant *network;
		if (occupant->QueryInterface(0xa821ef94, reinterpret_cast<void **>(&network)))
		{
			if (network->HasAnyNetworkFlag(0x1fcf))
				isIncluded = true;
			network->Release();
		}
	}
	return isIncluded;
}
#pragma code_seg()
