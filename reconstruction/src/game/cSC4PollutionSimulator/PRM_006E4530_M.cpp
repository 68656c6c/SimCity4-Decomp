#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E4530")
// The cost in the occupant's property, times a curve of its age; false when one of the three is missing.
bool cSC4PollutionSimulator::CalcOccupantMaintenanceCost(cISC4Occupant *occupant, int64_t &cost)
{
	cISCPropertyHolder *holder = occupant->AsPropertyHolder();
	float age = 0.0f;
	cost = 0;
	if (cSCPropertyHelp::GetPropertyValue(holder, 0x2a58d350, cost) && cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4cf, age))
	{
		const cISCProperty *property = holder->GetProperty(0x911e2e7);
		if (property)
		{
			cSC4ResponseCurve curve;
			curve.SetResponseCurveData(property);
			cost = (int64_t)((float)cost * curve.GetOutputValue(age));
			return true;
		}
	}
	return false;
}
#pragma code_seg()
