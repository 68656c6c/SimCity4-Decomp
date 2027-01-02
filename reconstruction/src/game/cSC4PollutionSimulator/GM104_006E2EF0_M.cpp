#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2EF0")
void cSC4PollutionSimulator::GetAirValue(uint32_t cellX, uint32_t cellZ, int32_t &value)
{
	value = pollutionGrids[0]->GetCellValue(cellX, cellZ);
}
#pragma code_seg()
