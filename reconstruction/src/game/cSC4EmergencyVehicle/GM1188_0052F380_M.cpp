#include "cISndService.h"
#include "cSC4EmergencyVehicle.h"

extern cISndService *DAT_00b43cb8;

#pragma code_seg(".text$0052F380")
bool cSC4EmergencyVehicle::Shutdown()
{
	if (sourceOccupant)
	{
		sourceOccupant->Release();
		sourceOccupant = 0;
	}
	emergencyLights = 0;
	if (DAT_00b43cb8)
		DAT_00b43cb8->PostEvent(0x6a451908, reinterpret_cast<uint32_t>(this), 0, 0, 0);
	return cSC4Vehicle::Shutdown();
}
#pragma code_seg()
