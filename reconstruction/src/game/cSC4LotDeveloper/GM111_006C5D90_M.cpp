#include "cISC4Lot.h"
#include "cSC4LotDeveloper.h"

#pragma code_seg(".text$006C5D90")
float cSC4LotDeveloper::GetLotAltitudeRange(cISC4Lot *lot, bool includeWater)
{
	SC4Rect<int32_t> bounds;
	lot->GetBoundingRect(bounds);
	return GetAreaAltitudeRange(bounds, includeWater);
}
#pragma code_seg()
