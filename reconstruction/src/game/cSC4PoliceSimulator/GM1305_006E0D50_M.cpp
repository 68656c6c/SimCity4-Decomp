#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E0D50")
bool cSC4PoliceSimulator::ProtectionGetStationEffect(cISC4Occupant *station, ProtectionEffect *effect)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	effect->strength = 0;
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed0, effect->strength);
	if (effect->strength == 0)
		return false;
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed1, effect->strengthAtEdge);
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed2, effect->radius);
	cS3DVector3 position;
	station->GetPosition(&position);
	effect->x = position.x;
	effect->z = position.z;
	effect->field_0x14 = effect->strength;

	cIGZUnknown *unknown = 0;
	float efficiency;
	if (station->QueryInterface(0xe9793a65, (void **)&unknown))
		efficiency = efficiencyCurve.GetOutputValue(departmentBudget->GetFundingPercentage()->value * 100.0f) * 0.01f;
	else
		efficiency = GetStationEfficiency(station).value;
	AdjustProtectionEffect(effect, efficiency);
	if (unknown)
		unknown->Release();
	return true;
}
#pragma code_seg()
