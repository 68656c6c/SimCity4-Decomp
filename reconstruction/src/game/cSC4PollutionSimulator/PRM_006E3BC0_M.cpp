#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3BC0")
// What mpPropRequestCurve gives for the average of the garbage of the cells.
int32_t cSC4PollutionSimulator::GetRequestedShare(const SC4Rect<int32_t> &cells) const
{
	uint32_t sum = 0;
	for (int32_t x = cells.left; x <= cells.right; x++)
	{
		for (int32_t z = cells.top; z <= cells.bottom; z++)
		{
			int32_t value;
			const_cast<cSC4PollutionSimulator *>(this)->GetGarbageValue(x, z, value);
			sum += value;
		}
	}
	uint32_t cellCount = (cells.bottom - cells.top + 1) * (cells.right - cells.left + 1);
	float average = (float)(sum / cellCount) * (1.0f / 32767.0f);
	float biased = mpPropRequestCurve->GetOutputValue(average) + 12582912.0f;   // float to int through the bits
	return *reinterpret_cast<int32_t *>(&biased) - 0x4b400000;
}
#pragma code_seg()
