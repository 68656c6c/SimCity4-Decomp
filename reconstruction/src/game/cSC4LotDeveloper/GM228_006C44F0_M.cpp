#include "cISC4Demolition.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C44F0")
// Levels the area unless it is steeper than maxSlope; FLT_MAX stands for the tuned limit.
int32_t cSC4LotDeveloper::AttemptAreaLevelling(const SC4Rect<int32_t> &area, float, bool includeWater, bool flag, float maxSlope, cISC4Lot *lot)
{
	float altitude = GetAverageAreaAltitude(area, includeWater);
	if (maxSlope == 3.4028235e+38f)
		maxSlope = mMaxLevellingSlope;
	if (maxSlope < 1000.0f)
	{
		if (maxSlope < GetAreaSlope(area, includeWater))
			return 0;
	}
	return mDemolition->ModifyTerrainHeight(true, flag, area.left, area.top, area.right + 1, area.bottom + 1, altitude, lot, 5, 0);
}
#pragma code_seg()
