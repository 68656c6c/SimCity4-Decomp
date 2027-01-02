#include "cISC4Occupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cSC4PowerSimulator.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$006EB490")
// The result says if the sum has changed.
bool cSC4PowerSimulator::RecomputeInfrastructureCosts()
{
	uint32_t sum = 0;
	std::vector<cISC4PowerPoleOccupant *>::iterator it = powerPoles.begin();
	std::vector<cISC4PowerPoleOccupant *>::iterator end = powerPoles.end();
	for (; it != end; it++)
	{
		cISCPropertyHolder *properties = (*it)->AsOccupant()->AsPropertyHolder();
		int64_t cost = 0;
		cSCPropertyHelp::GetPropertyValue(properties, 0x9132de8, cost);
		sum += (int32_t)cost;
	}
	bool hasChanged = infrastructureCost != sum;
	infrastructureCost = sum;
	return hasChanged;
}
#pragma code_seg()
