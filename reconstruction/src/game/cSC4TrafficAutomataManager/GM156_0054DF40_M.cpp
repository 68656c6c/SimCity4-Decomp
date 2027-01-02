#include "cSC4TrafficAutomataManager.h"
#include "cISC424HourClock.h"
#include "cISC4City.h"
#include "cISC4ResidentialSimulator.h"
#include "cSC4ResponseCurve.h"

extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$0054DF40")
float cSC4TrafficAutomataManager::GetEdgeDensityMultiplier(int32_t layer)
{
	int32_t population = DAT_00b43cec->GetResidentialSimulator()->GetPopulation();
	float timeMagnification;
	DAT_00b43cec->Get24HourClock()->GetTimeMagnification(timeMagnification);
	const cSC4ResponseCurve &curve = GetEdgeDensityCurve(layer);
	return curve.GetOutputValue((float)population) * (timeMagnification * 0.00027777778f);
}
#pragma code_seg()
