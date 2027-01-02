#include "cSC4Watercraft.h"

#pragma code_seg(".text$0056F3F0")
void cSC4Watercraft::Ferry_InitializeCurrentRoute(FerryStationInformation information)
{
	currentRoute = information;
	currentRoute.holdsDock = true;
	if (currentRoute.cellsRead == 0)
		currentRoute.cellsRead = 2;
	currentRoute.routeStarted = false;
	ferryRoute.SetData(&currentRoute.route);
	travelPoints.clear();
}
#pragma code_seg()
