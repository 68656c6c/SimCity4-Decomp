#include "cSC4ProtectionSimulator.h"

// Returns the clamped value it writes: caller 006F6A70 keeps the result of this call.
#pragma code_seg(".text$006F5E40")
int cSC4ProtectionSimulator::CalculateAndWriteAdjustedGridDataByCell(int32_t tractX, int32_t tractZ, const std::vector<std::vector<int16_t> > &unadjusted, std::vector<std::vector<uint8_t> > &adjusted)
{
	// 1.5 * 2^23 leaves the rounded integer in the low bits of the float
	float scaled = unadjusted[tractX][tractZ] * adjustment + 12582912.0f;
	int value = *reinterpret_cast<int *>(&scaled) - 0x4b400000;
	if (value > 255)
		value = 255;
	else if (value < 0)
		value = 0;
	adjusted[tractX][tractZ] = static_cast<uint8_t>(value);
	return value;
}
#pragma code_seg()
