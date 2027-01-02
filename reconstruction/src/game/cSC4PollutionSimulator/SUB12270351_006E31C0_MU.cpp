#include "cISC4SimGrid.h"
#include "cISC4ZoneManager.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E31C0")
// Sets the landfill bit only where the landfill zone is (type 14).
void cSC4PollutionSimulator::SetIsActiveLandfill(uint32_t cellX, uint32_t cellZ, bool isActive)
{
	int32_t zoneType = zoneManager->GetZoneType(cellX, cellZ);
	if (isActive && zoneType != 14)
		return;
	bool wasActive = IsActiveLandfill(cellX, cellZ);
	if (isActive)
	{
		if (!wasActive)
		{
			uint16_t value = pollutionGrids[2]->GetCellValue(cellX, cellZ) | 0x8000;
			++activeLandfillCells;
			pollutionGrids[2]->SetTractValue(cellX, cellZ, value);
			hasGarbageChanged = true;
		}
	}
	else if (wasActive)
	{
		uint16_t value = pollutionGrids[2]->GetCellValue(cellX, cellZ) & 0x7fff;
		if (activeLandfillCells > 0)
			--activeLandfillCells;
		pollutionGrids[2]->SetTractValue(cellX, cellZ, value);
		hasGarbageChanged = true;
	}
}
#pragma code_seg()
