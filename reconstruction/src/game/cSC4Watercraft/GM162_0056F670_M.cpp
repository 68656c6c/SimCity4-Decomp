#include "cSC4Watercraft.h"

#pragma code_seg(".text$0056F670")
void cSC4Watercraft::Ferry_SetStationInformation(FerryStationInformation first, FerryStationInformation second, bool start)
{
	stations[0] = first;
	stations[1] = second;
	if (start) {
		Ferry_InitializeCurrentRoute(stations[0]);
		isNearDock = true;
	}
}
#pragma code_seg()
