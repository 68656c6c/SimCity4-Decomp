#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$00707470")
// Keeps the current style if it is in the new list.
void cSC4TractDeveloper::SetActiveStyles(const std::vector<uint32_t> &styles)
{
	uint32_t newIndex = mCurrentStyleIndex;
	uint32_t count = styles.size();
	if (newIndex >= count)
		newIndex = 0;
	uint32_t currentStyle = mActiveStyles[mCurrentStyleIndex];
	for (uint32_t i = 0; i < count; i++)
	{
		if (styles[i] == currentStyle)
			newIndex = i;
	}
	mActiveStyles = styles;
	mCurrentStyleIndex = newIndex;
}
#pragma code_seg()
