#include "cSC4TractDeveloper.h"
#include "GameVector.h"

#pragma code_seg(".text$0070AF20")
void cSC4TractDeveloper::FreeGrowthAttempt(GrowthAttemptRecord &attempt)
{
	for (std::list<BuildAttemptRecord>::iterator it = attempt.buildAttempts.begin(); it != attempt.buildAttempts.end(); ++it)
		FreeBuildAttempt(*it);
	ClearVector(attempt.outcomeCounts);
}
#pragma code_seg()
