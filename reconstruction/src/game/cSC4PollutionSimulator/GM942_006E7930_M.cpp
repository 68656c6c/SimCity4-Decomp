#include "cGZPersistResourceKey.h"
#include "cISC4HistoryWarehouse.h"
#include "cSC4PollutionSimulator.h"
#include "SC4MessageIDs.h"

extern cISC4HistoryWarehouse *gHistoryWarehouse_00B43DC0;
extern "C" void SC4PostMessage2(uint32_t messageID, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, cIGZUnknown *source);

#pragma code_seg(".text$006E7930")
// The averages of the cycle that ends, the numbers for the graphs, the messages about changes and the efficiency of the next cycle.
void cSC4PollutionSimulator::EndOfCycle()
{
	uint32_t averageRadiation = 0;
	CalculateRecyclingCenterEffect();
	uint32_t uncollected = totalGarbageUncollected;
	uint32_t tracts = developedTracts;
	isGarbageUncollected = uncollected != 0;
	if (tracts > 0)
	{
		averageAir = (uint32_t)totalAir / tracts;
		averageWater = (uint32_t)totalWater / tracts;
		averageGarbage = (uint16_t)(uncollected / tracts);
		averageRadiation = totalRadiation * 100 / tracts;
	}
	else
	{
		averageAir = 0;
		averageWater = 0;
		averageGarbage = 0;
	}
	lastWaterProduced = waterProduced;
	lastWaterTreated = waterTreated;
	cISC4HistoryWarehouse *history = gHistoryWarehouse_00B43DC0;
	history->RecordHistoryData(0xa1100e8, averageAir);
	history->RecordHistoryData(0xea110130, averageWater);
	history->RecordHistoryData(0xea110134, averageGarbage);
	history->RecordHistoryData(0xea110137, totalRadiation);
	history->RecordHistoryData(0xea110138, averageAir + averageRadiation);
	totalRadiation = 0;
	developedTracts = 0;
	waterTreated = 0;
	waterProduced = 0;
	totalWater = 0;
	totalAir = 0;
	if (hasRadiationChanged)
		SC4PostMessage2(kSC4MessagePollutionRadiationChange, 0, 0, 0, 0, 0);
	if (hasAirChanged)
		SC4PostMessage2(kSC4MessagePollutionAirChange, 0, 0, 0, 0, 0);
	if (hasWaterChanged)
		SC4PostMessage2(kSC4MessagePollutionWaterChange, 0, 0, 0, 0, 0);
	if (hasGarbageChanged)
		SC4PostMessage2(kSC4MessagePollutionGarbageChange, 0, 0, 0, 0, 0);
	hasRadiationChanged = false;
	hasAirChanged = false;
	hasWaterChanged = false;
	hasGarbageChanged = false;
	cSC4ResponseCurve efficiencyByFunding;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xc911e35b);
	efficiencyByFunding.SetResponseCurveData(key, 0x6911e2df);
	float percent = efficiencyByFunding.GetOutputValue(departmentBudget->GetFundingPercentage()->GetPercent());
	efficiency = percent * 0.01f;
	SC4PostMessage2(0xea418d8f, 8, 0, 0, 0, 0);
}
#pragma code_seg()
