#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2F30")
void cSC4PollutionSimulator::GetGarbageValue(uint32_t cellX, uint32_t cellZ, int32_t &value)
{
	value = pollutionGrids[2]->GetCellValue(cellX, cellZ) & ~0x8000;   // without the landfill bit
}
#pragma code_seg()
