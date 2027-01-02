#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$007045A0")
uint32_t cSC4TractDeveloper::GetGZCLSID()
{
	return 0x2990c142;
}

#pragma code_seg(".text$00704770")
// The lower score comes first.
bool cSC4TractDeveloper::CompareCandidateLots(const CandidateLot *left, const CandidateLot *right)
{
	return left->score < right->score;
}
#pragma code_seg()
