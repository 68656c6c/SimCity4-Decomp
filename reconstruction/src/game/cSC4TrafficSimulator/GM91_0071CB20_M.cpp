#include "cSC4ResponseCurve.h"
#include "cSC4TrafficSimulator.h"

extern const float DAT_00ab32c4, DAT_00ab1390;
extern cSC4ResponseCurve DAT_00b4b2f0;   // factor of a cost by traffic: 1 / speed factor (0x007170C0)

#pragma code_seg(".text$0071CB20")
float cSC4TrafficSimulator::TransitSwitchEntryCost(unsigned long transitSwitch)
{
	TransitSwitch &entry = transitSwitches[transitSwitch];
	float load = entry.traffic / entry.capacity;
	if (load < DAT_00ab32c4)
		return DAT_00b4b2f0.GetOutputValue(load) * transitSwitchCostScale * entry.entryCost;
	return DAT_00ab1390;
}
#pragma code_seg()
