#include "cSC4TractDeveloper.h"

extern std::vector<cSC4TractDeveloper::CandidateLot *> DAT_00b4afcc;   // sPool

#pragma code_seg(".text$00707320")
void cSC4TractDeveloper::DeleteCandidateLot(CandidateLot *candidate)
{
	DAT_00b4afcc.push_back(candidate);
}
#pragma code_seg()
