#include "cSC4Lot.h"
#include "cISC4TrafficSimulator.h"

extern cISC4TrafficSimulator *DAT_00b43da8;

#pragma code_seg(".text$006BFCE0")
bool cSC4Lot::HasJobAccess() const
{
	cISC4TrafficSimulator *simulator = DAT_00b43da8;
	cISC4Lot *lot = const_cast<cSC4Lot *>(this);
	for (int32_t i = 0; i < 2; i++)
	{
		if (simulator->GetConnectedDestinationCount(lot, i) > 0)
			return true;
	}
	return false;
}
#pragma code_seg()
