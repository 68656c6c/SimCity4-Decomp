#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E30B0")
void cSC4PollutionSimulator::SetWaterValue(uint32_t cellX, uint32_t cellZ, int32_t value)
{
	int32_t shift = pollutionGrids[1]->GetTractShift();
	pollutionGrids[1]->SetTractValue(cellX >> shift, cellZ >> shift, value);
	hasWaterChanged = true;
}
#pragma code_seg()
