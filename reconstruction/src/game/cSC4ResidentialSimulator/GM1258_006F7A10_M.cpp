#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F7A10")
float cSC4ResidentialSimulator::GetCellHQ(uint32_t cellX, uint32_t cellZ)
{
	return GetTractQuotient(hqGrids, populationGrids, cellX / hqGrids[0]->GetTractSize(), cellZ / hqGrids[0]->GetTractSize());
}
#pragma code_seg()
