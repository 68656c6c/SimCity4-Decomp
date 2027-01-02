#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F6180")
bool cSC4ProtectionSimulator::IsProtectionGridCellZoned(int32_t tractX, int32_t tractZ, const std::vector<std::vector<int8_t> > &zones)
{
	for (int32_t x = tractSize * tractX; x < (tractX + 1) * tractSize; x++)
	{
		for (int32_t z = tractSize * tractZ; z < (tractZ + 1) * tractSize; z++)
		{
			if (zones[x][z] != 0)
				return true;
		}
	}
	return false;
}
#pragma code_seg()
