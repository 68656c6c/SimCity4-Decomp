#include "cSC4TractDeveloper.h"

extern std::vector<cSC4TractDeveloper::CandidateLot *> DAT_00b4afcc;   // sPool

#pragma code_seg(".text$00707370")
void cSC4TractDeveloper::ClearCandidateList(std::vector<CandidateLot *> &candidates)
{
	while (!candidates.empty())
	{
		CandidateLot *candidate = candidates.back();
		candidates.pop_back();
		DAT_00b4afcc.push_back(candidate);
	}
}
#pragma code_seg()
