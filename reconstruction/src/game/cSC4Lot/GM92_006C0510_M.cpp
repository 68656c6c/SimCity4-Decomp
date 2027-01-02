#include "cSC4Lot.h"

#pragma code_seg(".text$006C0510")
uint16_t cSC4Lot::GetTravelPopulation(int32_t eDeveloperType) const
{
	uint16_t population = 0;
	PopulationMap::const_iterator found = mTravelPopulations.find(eDeveloperType);
	if (found != mTravelPopulations.end())
		population = found->second;
	return population;
}
#pragma code_seg()
