#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3070")
void cSC4PollutionSimulator::SetAirValue(uint32_t cellX, uint32_t cellZ, int32_t value)
{
	int32_t shift = pollutionGrids[0]->GetTractShift();
	pollutionGrids[0]->SetTractValue(cellX >> shift, cellZ >> shift, value);
	hasAirChanged = true;
}
#pragma code_seg()
