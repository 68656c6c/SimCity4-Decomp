#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F5EB0")
void cSC4ProtectionSimulator::CalculateAndWriteAdjustedGridDataByCell(int32_t tractX, int32_t tractZ, int32_t radius, const std::vector<std::vector<int16_t> > &unadjusted, std::vector<std::vector<uint8_t> > &adjusted)
{
	int32_t left = tractX - radius;
	int32_t top = tractZ - radius;
	int32_t bottom = tractZ + radius;
	int32_t right = tractX + radius;
	if (left < 0)
		left = 0;
	if (top < 0)
		top = 0;
	if (right > protectionGrid->GetTractCountX() - 1)
		right = protectionGrid->GetTractCountX() - 1;
	if (bottom > protectionGrid->GetTractCountZ() - 1)
		bottom = protectionGrid->GetTractCountZ() - 1;
	for (int32_t x = left; x <= right; x++)
	{
		for (int32_t z = top; z <= bottom; z++)
		{
			// 1.5 * 2^23 leaves the rounded integer in the low bits of the float
			float scaled = unadjusted[x][z] * adjustment + 12582912.0f;
			int value = *reinterpret_cast<int *>(&scaled) - 0x4b400000;
			if (value > 255)
				value = 255;
			else if (value < 0)
				value = 0;
			adjusted[x][z] = static_cast<uint8_t>(value);
		}
	}
}
#pragma code_seg()
