#include "cSC4ProtectionSimulator.h"

extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006F5A40")
void cSC4ProtectionSimulator::DoDispatchEnd(uint32_t dispatchID)
{
	cISC4DispatchManager::DispatchInfo info;
	if (gDispatchManager_00B43D04 && gDispatchManager_00B43D04->GetDispatchInfo(dispatchID, info))
		ReturnDispatchToStation(info.station, info.callNumber);
}
#pragma code_seg()
