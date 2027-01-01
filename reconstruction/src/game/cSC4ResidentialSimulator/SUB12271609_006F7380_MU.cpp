#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7380")
// the city cells in the middle of the populated grid cells with the lowest and the highest education (EQ)
bool cSC4ResidentialSimulator::GetEQMinAndMaxCellCoords(uint32_t &minCellX, uint32_t &minCellZ, uint32_t &maxCellX, uint32_t &maxCellZ, float &minimum, float &maximum)
{
	if (!GetPopulation())
	{
		minCellX = maxCellX = 0;
		minCellZ = maxCellZ = 0;
		minimum = 0.0f;
		maximum = 0.0f;
		return false;
	}

	uint32_t width = eqGrids[0]->GetTractCountX();
	uint32_t height = eqGrids[0]->GetTractCountZ();
	minimum = 200.0f;
	maximum = -200.0f;
	uint32_t lowestX, lowestZ, highestX, highestZ;
	for (uint32_t x = 0; x < width; x++)
	{
		for (uint32_t z = 0; z < height; z++)
		{
			if (populationGrids[0]->GetTractValue(x, z) || populationGrids[1]->GetTractValue(x, z) || populationGrids[2]->GetTractValue(x, z))
			{
				float value = GetTractQuotient(eqGrids, populationGrids, x, z);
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

	minCellX = lowestX * eqGrids[0]->GetTractSize() + eqGrids[0]->GetTractSize() / 2;
	minCellZ = lowestZ * eqGrids[0]->GetTractSize() + eqGrids[0]->GetTractSize() / 2;
	maxCellX = highestX * eqGrids[0]->GetTractSize() + eqGrids[0]->GetTractSize() / 2;
	maxCellZ = highestZ * eqGrids[0]->GetTractSize() + eqGrids[0]->GetTractSize() / 2;
	return true;
}
#pragma code_seg()
