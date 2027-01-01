#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7550")
// the city cells in the middle of the populated grid cells with the lowest and the highest health (HQ)
bool cSC4ResidentialSimulator::GetHQMinAndMaxCellCoords(uint32_t &minCellX, uint32_t &minCellZ, uint32_t &maxCellX, uint32_t &maxCellZ, float &minimum, float &maximum)
{
	if (!GetPopulation())
	{
		minCellX = maxCellX = 0;
		minCellZ = maxCellZ = 0;
		minimum = 0.0f;
		maximum = 0.0f;
		return false;
	}

	uint32_t width = hqGrids[0]->GetTractCountX();
	uint32_t height = hqGrids[0]->GetTractCountZ();
	minimum = 200.0f;
	maximum = -200.0f;
	uint32_t lowestX, lowestZ, highestX, highestZ;
	for (uint32_t x = 0; x < width; x++)
	{
		for (uint32_t z = 0; z < height; z++)
		{
			if (populationGrids[0]->GetTractValue(x, z) || populationGrids[1]->GetTractValue(x, z) || populationGrids[2]->GetTractValue(x, z))
			{
				float value = GetTractQuotient(hqGrids, populationGrids, x, z);
				if (value < minimum)
				{
					minimum = value;
					lowestX = x;
					lowestZ = z;
				}
				if (value > maximum)
				{
					maximum = value;
					highestX = x;
					highestZ = z;
				}
			}
		}
	}

	minCellX = lowestX * hqGrids[0]->GetTractSize() + hqGrids[0]->GetTractSize() / 2;
	minCellZ = lowestZ * hqGrids[0]->GetTractSize() + hqGrids[0]->GetTractSize() / 2;
	maxCellX = highestX * hqGrids[0]->GetTractSize() + hqGrids[0]->GetTractSize() / 2;
	maxCellZ = highestZ * hqGrids[0]->GetTractSize() + hqGrids[0]->GetTractSize() / 2;
	return true;
}
#pragma code_seg()
