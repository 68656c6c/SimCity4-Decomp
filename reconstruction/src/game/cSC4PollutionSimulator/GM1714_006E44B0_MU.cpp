#include "cGZPersistResourceKey.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E44B0")
// The efficiency of all occupants, from the funding of the department.
void cSC4PollutionSimulator::SimulationBegin()
{
	cSC4ResponseCurve efficiencyByFunding;
	cGZPersistResourceKey key(0x6534284a, 0xe7e2c2db, 0xc911e35b);
	efficiencyByFunding.SetResponseCurveData(key, 0x6911e2df);
	float percent = efficiencyByFunding.GetOutputValue(departmentBudget->GetFundingPercentage()->GetPercent());
	efficiency = percent * 0.01f;
}
#pragma code_seg()
