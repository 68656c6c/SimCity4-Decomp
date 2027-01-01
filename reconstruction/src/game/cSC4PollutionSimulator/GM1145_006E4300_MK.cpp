#include "cISC4Occupant.h"
#include "cISC4PowerSimulator.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"
#include "cSC4PollutionSimulator.h"

extern const float DAT_00ab2554;   // 12582912.0f, 1.5 * 2^23

#pragma code_seg(".text$006E4300")
// The capacity times the efficiency, and times a curve of the occupant's age if it has one; 0 without power.
bool cSC4PollutionSimulator::GetCurrentCapacity(uint32_t propertyID, cISC4Occupant *occupant, uint32_t &capacity)
{
	if (cSCPropertyHelp::GetPropertyValue(occupant->AsPropertyHolder(), propertyID, capacity))
	{
		if (!powerSimulator->IsOccupantPowered(occupant))
			capacity = 0;
		capacity = (int32_t)((float)capacity * efficiency);
		cISCPropertyHolder *holder = occupant->AsPropertyHolder();
		const cISCProperty *property = holder->GetProperty(0x8a1e07ee);
		if (property)
		{
			cSC4ResponseCurve curve;
			curve.SetResponseCurveData(property);
			float age = 0;
			cSCPropertyHelp::GetPropertyValue(holder, 0xc910b4cf, age);
			float biased = (float)capacity * curve.GetOutputValue(age) + DAT_00ab2554;   // float to int through the bits
			capacity = *reinterpret_cast<int32_t *>(&biased) - 0x4b400000;
		}
		return true;
	}
	capacity = 0;
	return false;
}
#pragma code_seg()
