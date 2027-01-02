#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$00706B60")
void cSC4TractDeveloper::FreeBuildAttempt(BuildAttemptRecord &attempt)
{
	for (std::vector<CandidateLot *>::iterator it = attempt.candidateLots.begin(); it != attempt.candidateLots.end(); ++it)
		delete *it;
	attempt.candidateLots.clear();
}
#pragma code_seg()
