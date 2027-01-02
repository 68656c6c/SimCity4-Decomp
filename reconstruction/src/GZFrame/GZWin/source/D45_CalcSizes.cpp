// flags: o1
// cGZWinScrollbar2: the sizes of the images and of the window.
#include <algorithm>
#include "cGZWinScrollbar2.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009D80AD")
void cGZWinScrollbar2::CalcImageSizes()
{
	layoutFlags &= ~1;
	fixedWidth = 0;
	fixedHeight = 0;
	if (!arrowImage.p && !trackImage.p && !thumbImage.p)
	{
		arrowSize = 0x12;
		thumbCap = 4;
		if (!vertical)
		{
			fixedWidth = 0x36;
			fixedHeight = 0x12;
		}
		else
		{
			fixedWidth = 0x12;
			fixedHeight = 0x36;
		}
	}
	else if (!vertical)
	{
		if (arrowImage.p)
		{
			fixedHeight = std::max(fixedHeight, (int32_t)(static_cast<uint32_t>(arrowImage->Height()) >> 2));
			arrowSize = static_cast<uint32_t>(arrowImage->Width()) >> 1;
		}
		else
			arrowSize = 0;
		if (trackImage.p)
		{
			fixedHeight = std::max(fixedHeight, trackImage->Height());
			trackMiddle = static_cast<uint32_t>(trackImage->Width()) >> 1;
			trackCap = static_cast<uint32_t>(trackImage->Width()) >> 2;
		}
		else
		{
			trackMiddle = 0;
			trackCap = 0;
		}
		if (thumbImage.p)
		{
			fixedHeight = std::max(fixedHeight, (int32_t)(static_cast<uint32_t>(thumbImage->Height()) >> 2));
			thumbMiddle = static_cast<uint32_t>(thumbImage->Width()) >> 1;
			thumbCap = static_cast<uint32_t>(thumbImage->Width()) >> 2;
		}
		else
		{
			thumbMiddle = 0;
			thumbCap = 0;
		}
		int32_t a2 = thumbCap * 2;
		int32_t b2 = trackCap * 2;
		fixedWidth = std::max(b2, a2) + arrowSize * 2;
	}
	else
	{
		if (arrowImage.p)
		{
			fixedWidth = std::max(fixedWidth, (int32_t)(static_cast<uint32_t>(arrowImage->Width()) >> 2));
			arrowSize = static_cast<uint32_t>(arrowImage->Height()) >> 1;
		}
		else
			arrowSize = 0;
		if (trackImage.p)
		{
			fixedWidth = std::max(fixedWidth, trackImage->Width());
			trackMiddle = static_cast<uint32_t>(trackImage->Height()) >> 1;
			trackCap = static_cast<uint32_t>(trackImage->Height()) >> 2;
		}
		else
		{
			trackMiddle = 0;
			trackCap = 0;
		}
		if (thumbImage.p)
		{
			fixedWidth = std::max(fixedWidth, (int32_t)(static_cast<uint32_t>(thumbImage->Width()) >> 2));
			thumbMiddle = static_cast<uint32_t>(thumbImage->Height()) >> 1;
			thumbCap = static_cast<uint32_t>(thumbImage->Height()) >> 2;
		}
		else
		{
			thumbMiddle = 0;
			thumbCap = 0;
		}
		int32_t a2 = thumbCap * 2;
		int32_t b2 = trackCap * 2;
		fixedHeight = std::max(b2, a2) + arrowSize * 2;
	}
}




#pragma code_seg()

