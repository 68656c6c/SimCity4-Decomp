#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

extern SC4Percentage DAT_00b0d408;   // the full value

#pragma code_seg(".text$006E4410")
// A curve of the occupant's age, or the full value and false without one.
bool cSC4PollutionSimulator::GetCurrentOccupantCondition(cISC4Occupant *occupant, SC4Percentage &share)
{
	share = DAT_00b0d408;
	cISCPropertyHolder *holder = occupant->AsPropertyHolder();
	const cISCProperty *property = holder->GetProperty(0x8a1e07ee);
	if (property)
	{
		cSC4ResponseCurve curve;
		curve.SetResponseCurveData(property);
		float age = 0;
		cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4cf, age);
		share.value = curve.GetOutputValue(age) * share.value;
		return true;
	}
	return false;
}
#pragma code_seg()
