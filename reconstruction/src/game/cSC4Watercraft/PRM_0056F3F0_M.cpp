#include <vector>
#include "cISC4Lot.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4CompressedRouteReader.h"

// a boat's way over a route
struct FerryStationInformation
{
	FerryStationInformation &operator=(const FerryStationInformation &other);   // 0x0056D920

	cRZAutoRefCount<cISC4Lot> station;
	std::vector<uint8_t> route;   // +0x04
	cS3DVector3 position;         // +0x10
	cS3DVector3 direction;        // +0x1c
	bool field_0x28;
	int cellsTravelled;           // +0x2c
	bool routeStarted;            // +0x30
	bool active;
};

struct TravelPoint_0056F3F0 { int x, z; uint8_t flags; int dir; };

class cSC4Watercraft_0056F3F0
{
public:
	void Ferry_InitializeCurrentRoute(FerryStationInformation information);

	char pad_0x000[0x24c];
	FerryStationInformation currentRoute;                // +0x24c
	char pad_0x280[0x28c - 0x280];
	cSC4CompressedRouteReader ownRoute;                  // +0x28c
	std::vector<TravelPoint_0056F3F0> travelPoints;      // +0x2a4
};

#pragma code_seg(".text$0056F3F0")
void cSC4Watercraft_0056F3F0::Ferry_InitializeCurrentRoute(FerryStationInformation information)
{
	currentRoute = information;
	currentRoute.field_0x28 = true;
	if (currentRoute.cellsTravelled == 0)
		currentRoute.cellsTravelled = 2;
	currentRoute.routeStarted = false;
	ownRoute.SetData(&currentRoute.route);
	travelPoints.clear();
}
#pragma code_seg()
