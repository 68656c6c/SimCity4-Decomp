#include "cSC4EmergencyVehicle.h"

extern unsigned DAT_00b21cbc;   // speed of a vehicle that was sent out, per hour

#pragma code_seg(".text$0052F130")
bool cSC4EmergencyVehicle::Init()
{
	if (IsInitialized())
		return true;
	if (cSC4Vehicle::Init())
	{
		if (CheckAutomataFlag(0x80))
		{
			ShowEmergencyLights(true);
			float speed = DAT_00b21cbc * 0.00027777781f;   // one hour has 3600 seconds
			defaultSpeed = speed;
			SetSpeed(speed, 1.0f);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
