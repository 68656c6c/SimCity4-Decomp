#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E30F0")
// Keeps the landfill bit of the cell.
void cSC4PollutionSimulator::SetGarbageValue(uint32_t cellX, uint32_t cellZ, int32_t value)
{
	int32_t shift = pollutionGrids[2]->GetTractShift();
	int32_t previous = pollutionGrids[2]->GetCellValue(cellX, cellZ);
	pollutionGrids[2]->SetTractValue(cellX >> shift, cellZ >> shift, (previous & ~0x7fff) | value);
	hasGarbageChanged = true;
}
#pragma code_seg()
