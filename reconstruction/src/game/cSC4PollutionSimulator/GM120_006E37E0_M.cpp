#include <algorithm>
#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E37E0")
// Not below 0.
uint16_t cSC4PollutionSimulator::GetPollutionValue(uint32_t pollutionType, uint32_t cellX, uint32_t cellZ)
{
	return std::max<short>(sourceGrids[pollutionType]->GetCellValue(cellX, cellZ), 0);
}
#pragma code_seg()
