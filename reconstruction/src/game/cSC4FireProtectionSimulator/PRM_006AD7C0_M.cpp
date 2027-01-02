#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AD7C0")
bool cSC4FireProtectionSimulator::ProtectionGetStationEffect(cISC4Occupant *station, ProtectionEffect *effect)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	effect->strength = 0;
	effect->strengthAtEdge = 0;
	effect->radius = 0;
	bool hasEffect = cSCPropertyHelp::GetPropertyValue(properties, 0x8f55dc0, effect->strength);
	cSCPropertyHelp::GetPropertyValue(properties, 0x8f55dc1, effect->strengthAtEdge);
	if (!cSCPropertyHelp::GetPropertyValue(properties, 0x8f55dc2, effect->radius))
		hasEffect = false;
	cS3DVector3 position;
	station->GetPosition(&position);
	effect->x = position.x;
	effect->z = position.z;
	effect->field_0x14 = effect->strength;
	if (!hasEffect)
		return false;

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
