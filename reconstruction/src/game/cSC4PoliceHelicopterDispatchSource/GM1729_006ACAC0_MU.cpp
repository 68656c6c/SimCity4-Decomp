#include "cSC4FirePlaneDispatchSource.h"

extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006ACAC0")
void cSC4FirePlaneDispatchSource::DoDispatchActivated(uint32_t dispatchID, bool)
{
	cISC4DispatchManager::DispatchInfo info;
	if (gDispatchManager_00B43D04)
		gDispatchManager_00B43D04->GetDispatchInfo(dispatchID, info);   // the result is not used
}
#pragma code_seg()
