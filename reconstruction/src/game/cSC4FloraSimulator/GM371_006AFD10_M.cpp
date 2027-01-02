#include "cISC4NetworkOccupant.h"
#include "cISC4Occupant.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFD10")
bool cSC4FloraBlockingOccupantFilter::IsOccupantIncluded(cISC4Occupant *occupant)
{
	switch (occupant->GetType())
	{
	case 0x74758926:
	case 0x278128a0:
	case 0x6a11bd2b:
	case 0xa823821e:
		return true;
	case 0xc772bf98:
	{
		cRZAutoRefCount<cISC4NetworkOccupant> network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network.p))
		{
		}
		if (network && (network->GetNetworkFlag() & 0x1f4f))
			return true;
	}
	}
	return false;
}
#pragma code_seg()
