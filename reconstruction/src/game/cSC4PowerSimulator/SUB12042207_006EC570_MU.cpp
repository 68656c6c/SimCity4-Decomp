#include "cISC4OrdinanceSimulator.h"
#include "cSC4PowerSimulator.h"

extern cISC4OrdinanceSimulator *gOrdinanceSimulator_00B43D90;
extern SC4Percentage gFullPercentage_00B4A5B0;   // 100%

#pragma code_seg(".text$006EC570")
void cSC4PowerSimulator::DoMonthlySimulation()
{
	consumptionFactor = gOrdinanceSimulator_00B43D90->GetCumulativeFactor(0x911e117, 0);
	if (++currentMonth >= 12)
		currentMonth = 0;
	for (int type = 0; type < 10; type++)
	{
		annualConsumption[type] -= monthlyConsumptionByPowerType[currentMonth][type];
		monthlyConsumptionByPowerType[currentMonth][type] = 0;
	}
	if (currentConsumption > currentProduction && currentProduction > 0)
		reserve = (float)((currentProduction - currentConsumption) / currentProduction);   // an integer division
	else
		reserve = gFullPercentage_00B4A5B0;
	for (int type = 0; type < 10; type++)
		annualConsumption[type] += monthlyConsumptionByPowerType[currentMonth][type];
	isUpdateNeeded = true;
	isNewMonth = true;
	ApplyPoleFunding(*GetFundingPercent());
}
#pragma code_seg()
