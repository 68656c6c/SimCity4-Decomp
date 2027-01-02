#include "cISC4Occupant.h"
#include "cSC4PoliceSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E0CB0")
bool cSC4PoliceSimulator::ProtectionGetDispatchEffect(cISC4Occupant *station, ProtectionEffect *effect)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	effect->x = 0;
	effect->z = 0;
	effect->strength = 0;
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71ed9, effect->strength);
	if (!effect->strength)
		return false;
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71eda, effect->strengthAtEdge);
	cSCPropertyHelp::GetPropertyValue(properties, 0x48d71edb, effect->radius);
	effect->field_0x14 = effect->strength;
	AdjustProtectionEffect(effect, GetStationEfficiency(station).value);
	return true;
}
#pragma code_seg()
