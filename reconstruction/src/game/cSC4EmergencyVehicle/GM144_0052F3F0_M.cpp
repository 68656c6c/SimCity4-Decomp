#include "cISndService.h"
#include "cSC4EmergencyVehicle.h"

extern cISndService *DAT_00b43cb8;
extern unsigned char DAT_00b21cc0;   // how many pieces of network RemoveSurroundingAutomata() goes on beyond the direct neighbours

#pragma code_seg(".text$0052F3F0")
bool cSC4EmergencyVehicle::DoAnimationTick(uint32_t time, float elapsed)
{
	bool result = cSC4Vehicle::DoAnimationTick(time, elapsed);
	if (CheckAutomataFlag(0x80))
	{
		if (!GetMarkedForRemove())
		{
			RemoveSurroundingAutomata(networkOccupant, DAT_00b21cc0);
			if (DAT_00b43cb8)
				DAT_00b43cb8->PostEvent(0xca45190f, reinterpret_cast<uint32_t>(this), (int)position.x, (int)position.y, (int)position.z);
		}
	}
	return result;
}
#pragma code_seg()
