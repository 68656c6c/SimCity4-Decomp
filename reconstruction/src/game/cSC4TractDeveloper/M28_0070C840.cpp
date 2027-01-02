#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$0070C840")
const std::vector<uint32_t> &cSC4TractDeveloper::GetActiveStyles() const
{
	return mActiveStyles;
}

#pragma code_seg(".text$0070C850")
bool cSC4TractDeveloper::IsUsingAllStylesAtOnce() const
{
	return !mbUseOneStyleAtATime;
}

#pragma code_seg(".text$0070C860")
void cSC4TractDeveloper::UseAllStylesAtOnce(bool useAll)
{
	mbUseOneStyleAtATime = !useAll;
}

#pragma code_seg(".text$0070D7D0")
uint32_t FUN_0070d7d0()
{
	return 0x6990c1aa;
}
#pragma code_seg()
