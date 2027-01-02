#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3030")
void cSC4PollutionSimulator::SetIsRadioactive(uint32_t cellX, uint32_t cellZ, bool isRadioactive)
{
	int32_t shift = sourceGrids[3]->GetTractShift();
	sourceGrids[3]->SetTractValue(cellX >> shift, cellZ >> shift, isRadioactive);
	hasRadiationChanged = true;
}
#pragma code_seg()
