#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006F79C0")
float cSC4ResidentialSimulator::GetCellEQ(uint32_t cellX, uint32_t cellZ)
{
	return GetTractQuotient(eqGrids, populationGrids, cellX / eqGrids[0]->GetTractSize(), cellZ / eqGrids[0]->GetTractSize());
}
#pragma code_seg()
