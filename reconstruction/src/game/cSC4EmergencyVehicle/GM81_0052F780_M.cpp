#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F780")
bool cSC4EmergencyVehicle::HandlePlayerDriveCommand(int32_t command, bool pressed)
{
	if (command == 9 && !pressed)
	{
		ShowEmergencyLights(!emergencyLights);
		return true;
	}
	return cSC4Vehicle::HandlePlayerDriveCommand(command, pressed);
}
#pragma code_seg()
