#include "cSC4Lot.h"

#pragma code_seg(".text$006C0BA0")
void cSC4Lot::AddTravelPopulation(cISC4Lot *pLot)
{
	const PopulationVector &populations = pLot->GetPopulations();
	for (PopulationVector::const_iterator byType = populations.begin(); byType != populations.end(); ++byType)
	{
		for (PopulationMap::const_iterator it = byType->begin(); it != byType->end(); ++it)
		{
			unsigned long developerType = it->first;
			uint16_t population = it->second;
			if (mTravelPopulations.find(developerType) == mTravelPopulations.end())
				mTravelPopulations[developerType] = population;
			else
				mTravelPopulations[developerType] += population;
		}
	}
	float jobs[4];   // by wealth type, the first one is not used
	pLot->GetJobs(jobs);
	mTravelJobs[0] += jobs[1];
	mTravelJobs[1] += jobs[2];
	mTravelJobs[2] += jobs[3];
	UpdateJobs();
}
#pragma code_seg()
