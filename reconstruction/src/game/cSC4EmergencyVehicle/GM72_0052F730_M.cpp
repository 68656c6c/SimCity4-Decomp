#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052F730")
void cSC4EmergencyVehicle::UpdateAttraction()
{
	// GetBehavior() gives the number of the state (0x00509920), its declared result type is wrong
	if (!CheckAutomataFlag(0x80) && reinterpret_cast<uint32_t>(GetBehavior()) != 0x34)
	{
		cSC4Vehicle::UpdateAttraction();
		return;
	}
	attractionController = 0;
}
#pragma code_seg()
