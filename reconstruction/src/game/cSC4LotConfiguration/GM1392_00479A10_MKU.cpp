#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00479A10")
bool cSC4LotConfiguration::Shutdown()
{
	id = 0;
	name.clear();
	width = 0;
	depth = 0;
	familyIDs.clear();
	maximumSlope = 90.0f;
	minimumSlope = 0.0f;
	maximumSlopeBeforeFoundation = 90.0f;
	growthStage = 1;
	minBuildingCapacity = -1;
	maxBuildingCapacity = 0;
	compatibleWithWater = false;
	zoneTypes.clear();
	wealthTypes.clear();
	purposeTypes.clear();
	zoneTypes.resize(16, false);
	wealthTypes.resize(4, false);
	purposeTypes.resize(9, false);
	field_0x8C = false;
	doConstruction = false;
	requiredRoads = 8;
	objects.clear();
	retainingWallIDs.clear();
	fenceIDs.clear();
	fenceSegments.clear();
	return true;
}
#pragma code_seg()
