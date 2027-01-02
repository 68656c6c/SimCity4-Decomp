#include "cSC4Lot.h"

#pragma code_seg(".text$006C0550")
void cSC4Lot::ResetTravelPopulation()
{
	mTravelPopulations.clear();
	mTravelJobs[0] = 0;
	mTravelJobs[1] = 0;
	mTravelJobs[2] = 0;
	UpdateJobs();
}
#pragma code_seg()
