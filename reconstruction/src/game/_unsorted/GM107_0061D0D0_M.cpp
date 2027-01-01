#include "cSC4NetworkOccupant.h"

#pragma code_seg(".text$0061D0D0")
bool cSC4NetworkOccupantWithPreBuiltModel::Shutdown()
{
	if (IsInitialized()) {
		model = 0;
		supportModel = 0;
		return cSC4NetworkOccupant::Shutdown();
	}
	return true;
}
#pragma code_seg()
