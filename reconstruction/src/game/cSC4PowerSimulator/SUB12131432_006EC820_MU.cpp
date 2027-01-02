#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"

extern SC4Percentage gFullPercentage_00B4A5B0;   // 100%

#pragma code_seg(".text$006EC820")
SC4Percentage cSC4PowerSimulator::GetCurrentPlantConditionPercent(cISC4Occupant *occupant)
{
	SC4Percentage condition = gFullPercentage_00B4A5B0;
	if (occupant == 0)
	{
	}
	else
	{
		cISCPropertyHolder *properties = occupant->AsPropertyHolder();
		const cISCProperty *curveProperty = properties->GetProperty(0x8a1e07ee);
		if (curveProperty)
		{
			cSC4ResponseCurve curve;
			curve.SetResponseCurveData(curveProperty);
			float age = 0;
			cSCPropertyHelp::GetPropertyValue(properties, 0xc910b4cf, age);
			condition = curve.GetOutputValue(age);
		}
	}
	return condition;
}
#pragma code_seg()
