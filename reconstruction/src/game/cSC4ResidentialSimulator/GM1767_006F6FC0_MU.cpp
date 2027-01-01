#include "cSC4ResidentialSimulator.h"

// The average of the three grids of values in one tract, by the population of each wealth.
#pragma code_seg(".text$006F6FC0")
float cSC4ResidentialSimulator::GetTractQuotient(cISC4SimGrid<float> **values, cISC4SimGrid<uint16_t> **populations, uint32_t tractX, uint32_t tractZ)
{
	unsigned short total = populations[0]->GetTractValue(tractX, tractZ) + populations[1]->GetTractValue(tractX, tractZ) + populations[2]->GetTractValue(tractX, tractZ);
	if (total)
	{
		cISC4SimGrid<uint16_t> *highPopulation = populations[2];
		cISC4SimGrid<float> *highValues = values[2];
		cISC4SimGrid<uint16_t> *mediumPopulation = populations[1];
		cISC4SimGrid<uint16_t> *lowPopulation = populations[0];
		cISC4SimGrid<float> *mediumValues = values[1];
		cISC4SimGrid<float> *lowValues = values[0];
		float sum = (float)mediumPopulation->GetTractValue(tractX, tractZ) * mediumValues->GetTractValue(tractX, tractZ)
			+ ((float)highPopulation->GetTractValue(tractX, tractZ) * highValues->GetTractValue(tractX, tractZ));
		sum = (float)lowPopulation->GetTractValue(tractX, tractZ) * lowValues->GetTractValue(tractX, tractZ) + sum;
		return sum / (int)total;
	}
	return 0.0f;
}
#pragma code_seg()
