#include "cISC4Occupant.h"
#include "cSC4FireProtectionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006AD720")
bool cSC4FireProtectionSimulator::ProtectionGetDispatchEffect(cISC4Occupant *station, ProtectionEffect *effect)
{
	cISCPropertyHolder *properties = station->AsPropertyHolder();
	effect->x = 0;
	effect->z = 0;
	effect->strength = 0;
	cSCPropertyHelp::GetPropertyValue(properties, 0x29233e9a, effect->strength);
	if (!effect->strength)
		return false;
	cSCPropertyHelp::GetPropertyValue(properties, 0x29233e9b, effect->strengthAtEdge);
	cSCPropertyHelp::GetPropertyValue(properties, 0x29233e9c, effect->radius);
	effect->field_0x14 = effect->strength;
	AdjustProtectionEffect(effect, GetStationEfficiency(station).value);
	return true;
}
#pragma code_seg()
