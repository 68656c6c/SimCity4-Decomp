#include "cSC4ProtectionSimulator.h"

extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006F61F0")
void cSC4ProtectionSimulator::DoDispatchActivated(uint32_t dispatchID, bool)
{
	if (gDispatchManager_00B43D04)
	{
		cISC4DispatchManager::DispatchInfo info;
		if (gDispatchManager_00B43D04->GetDispatchInfo(dispatchID, info) == true)
		{
			ProtectionEffect effect;
			ProtectionGetDispatchEffect(info.station, &effect);
			UpdateBothGridsByPosition(info.position.x, info.position.z, effect.radius);
		}
	}
}
#pragma code_seg()
