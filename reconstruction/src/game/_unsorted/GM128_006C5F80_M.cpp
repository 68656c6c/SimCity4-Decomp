#include "cSC4LotDeveloper.h"

extern const float DAT_00ab1b04;

#pragma code_seg(".text$006C5F80")
int64_t cSC4LotDeveloper::GetLotDevelopmentCost(const SC4Rect<int32_t> &area)
{
	int width = area.right - area.left + 1;
	int depth = area.bottom - area.top + 1;
	float slope = GetAreaSlope(area, true) * DAT_00ab1b04;
	return (int64_t)(mResponseCurve.GetOutputValue(slope) * width * depth);
}
#pragma code_seg()
