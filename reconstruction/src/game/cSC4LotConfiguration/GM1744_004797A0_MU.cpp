#define GZ_UNKNOWN_NOVTABLE
#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$004797A0")
cSC4LotConfiguration::cSC4LotConfiguration()
	: refCount(0), id(0), width(0), depth(0), maximumSlope(90.0f), minimumSlope(0.0f), maximumSlopeBeforeFoundation(90.0f),
	  growthStage(1), minBuildingCapacity(-1), maxBuildingCapacity(0), compatibleWithWater(false),
	  field_0x8C(false), doConstruction(false), requiredRoads(8)
{
	zoneTypes.resize(16, false);
	wealthTypes.resize(4, false);
	purposeTypes.resize(9, false);
}
#pragma code_seg()
