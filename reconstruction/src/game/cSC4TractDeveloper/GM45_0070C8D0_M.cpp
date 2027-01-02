#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$0070C8D0")
uint32_t cSC4TractDeveloper::GetCurrentStyle() const
{
	if (mActiveStyles.empty())
		return 0;
	return mActiveStyles[mCurrentStyleIndex];
}
#pragma code_seg()
