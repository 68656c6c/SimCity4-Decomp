#include "cSC4Lot.h"

#pragma code_seg(".text$006C04A0")
uint16_t cSC4Lot::GetPopulation(int32_t eDeveloperType) const
{
	uint16_t population = 0;
	for (PopulationVector::const_iterator it = mPopulations.begin(); it != mPopulations.end(); ++it)
	{
		PopulationMap::const_iterator found = it->find(eDeveloperType);
		if (found != it->end())
			population += found->second;
	}
	return population;
}
#pragma code_seg()
