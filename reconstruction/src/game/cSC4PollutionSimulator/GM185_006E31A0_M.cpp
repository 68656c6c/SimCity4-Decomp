#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E31A0")
bool cSC4PollutionSimulator::IsActiveLandfill(uint32_t cellX, uint32_t cellZ)
{
	uint8_t isActive = ((uint32_t)pollutionGrids[2]->GetCellValue(cellX, cellZ) >> 15) & 1;
	return isActive;
}
#pragma code_seg()
