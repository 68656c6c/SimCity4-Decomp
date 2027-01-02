#include "cISC4ZoneManager.h"
#include "cSC4ProtectionSimulator.h"

extern float gNoZonesCoverage_00B4AF88;   // the coverage of a city without zones

#pragma code_seg(".text$006F6A70")
void cSC4ProtectionSimulator::DoDailySimulation(uint32_t)
{
	int32_t count = tractsPerDay;
	std::vector<std::vector<uint8_t> > &adjusted = protectionGrid->GetGridData();
	std::vector<std::vector<int16_t> > &unadjusted = unadjustedGrid->GetGridData();
	const cISC4SimGrid<int8_t> *zoneGrid = zoneManager->GetZoneGrid();
	const std::vector<std::vector<int8_t> > &zones = zoneGrid->GetGridData();
	while (count)
	{
		int32_t x, z;
		if (tractIterator.GetNext(&x, &z))
		{
			int value = CalculateAndWriteAdjustedGridDataByCell(x, z, unadjusted, adjusted);
			ProtectionProcessCell(x, z, value);
			if (IsProtectionGridCellZoned(x, z, zones))
			{
				++zonedTracts;
				zonedTotal += value;
				if (value)
					++coveredTracts;
			}
			--count;
		}
		else
		{
			if (zonedTracts > 0)
			{
				averageCoverage = (float)zonedTotal / zonedTracts;
				percentCoverage = (float)coveredTracts / zonedTracts;
			}
			else
			{
				averageCoverage = 0.0f;
				percentCoverage = gNoZonesCoverage_00B4AF88;
			}
			zonedTracts = 0;
			zonedTotal = 0;
			coveredTracts = 0;
			ProtectionEndOfCycle();
			tractIterator.Reset(true);
		}
	}
}
#pragma code_seg()
