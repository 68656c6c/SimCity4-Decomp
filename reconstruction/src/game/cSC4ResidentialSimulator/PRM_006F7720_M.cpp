#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7720")
float cSC4ResidentialSimulator::GetGlobalEQ()
{
	if (GetPopulation() == 0)
	{
		return 0.0f;
	}
	else
	{
		int tractCountX = eqGrids[0]->GetTractCountX();
		unsigned tractCountZ = eqGrids[0]->GetTractCountZ();
		float total = 0.0f;
		for (unsigned x = 0; x < tractCountX; x++)
		{
			unsigned z = 0;
			while (z < tractCountZ)
			{
				cISC4SimGrid<uint16_t> *highPopulation = populationGrids[2];
				cISC4SimGrid<float> *high = eqGrids[2];
				cISC4SimGrid<uint16_t> *mediumPopulation = populationGrids[1];
				cISC4SimGrid<float> *medium = eqGrids[1];
				cISC4SimGrid<uint16_t> *lowPopulation = populationGrids[0];
				cISC4SimGrid<float> *low = eqGrids[0];
				float lowAndMedium = medium->GetTractValue(x, z) * (float)(int)mediumPopulation->GetTractValue(x, z)
					+ (low->GetTractValue(x, z) * (float)(int)lowPopulation->GetTractValue(x, z));
				total = high->GetTractValue(x, z) * (float)(int)highPopulation->GetTractValue(x, z) + lowAndMedium + total;
				z++;
			}
		}
		return total / (float)GetPopulation();
	}
}
#pragma code_seg()
