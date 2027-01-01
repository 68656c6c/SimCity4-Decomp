#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$006474F0")
bool cSC4NetworkTunnelOccupant::Shutdown()
{
	if (IsInitialized()) {
		otherEnd = 0;
		return cSC4NetworkOccupantWithPreBuiltModel::Shutdown();
	}
	return true;
}
#pragma code_seg()
