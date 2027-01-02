#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cSC4PollutionSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006E3F50")
// The current capacity of each building is its largest one times the share of the garbage capacity that it used last month.
void cSC4PollutionSimulator::ComputeWasteToEnergyListCurrentCapacity()
{
	tOccupantList::iterator end = wasteToEnergyBuildings.end();
	for (tOccupantList::iterator it = wasteToEnergyBuildings.begin(); it != end; ++it)
	{
		cISCPropertyHolder *holder = (*it)->AsPropertyHolder();
		uint32_t used, maxOutput, maxCapacity;
		if (cSCPropertyHelp::GetPropertyValue(holder, 0x8fd1613, maxOutput) && cSCPropertyHelp::GetPropertyValue(holder, 0x48ebd0b1, maxCapacity) &&
			cSCPropertyHelp::GetPropertyValue(holder, 0x88ecf76c, used))
		{
			holder->AddProperty(0x27812852, used * maxOutput / maxCapacity, false);
		}
	}
}
#pragma code_seg()
