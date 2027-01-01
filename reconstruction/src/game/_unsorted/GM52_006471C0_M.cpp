#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$006471C0")
bool cSC4NetworkTunnelOccupant::Init()
{
	if (!IsInitialized()) {
		bool result = cSC4NetworkOccupantWithPreBuiltModel::Init();
		ClearNetworkFlag(kTranslucent);
		return result;
	}
	return true;
}
#pragma code_seg()
