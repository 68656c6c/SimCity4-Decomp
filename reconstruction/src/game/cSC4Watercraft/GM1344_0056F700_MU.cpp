#include "cSC4Watercraft.h"

#pragma code_seg(".text$0056F700")
void cSC4Watercraft::Ferry_SwitchActiveStation()
{
	if (stations[0].active && stations[1].active)
		Ferry_InitializeCurrentRoute(Ferry_OtherStationInformation());
	else
		Remove(true);
}
#pragma code_seg()
