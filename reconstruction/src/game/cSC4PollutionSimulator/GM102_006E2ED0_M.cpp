#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E2ED0")
bool cSC4PollutionSimulator::IsRadioactive(uint32_t cellX, uint32_t cellZ)
{
	if (sourceGrids[3]->GetCellValue(cellX, cellZ))
		return true;
	return false;
}
#pragma code_seg()
