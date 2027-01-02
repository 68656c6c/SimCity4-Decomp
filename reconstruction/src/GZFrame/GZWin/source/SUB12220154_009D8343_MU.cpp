// flags: o1
// cGZWinScrollbar2: where the thumb is.
#include <algorithm>
#include "cGZWinScrollbar2.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009D8343")
void cGZWinScrollbar2::CalcPositions()
{
	if (layoutFlags & 1)
		CalcImageSizes();
	layoutFlags &= ~2;
	int32_t length;
	if (!vertical)
	{
		const cRZRect *a = &area;
		int32_t b2 = arrowSize * 2;
		length = a->right;
		length -= b2;
		length -= a->left;
	}
	else
		length = area.bottom - (arrowSize << 1) - area.top;
	int32_t range = maximum - minimum;
	if (range < 0)
		range = 0;
	int32_t minThumb = thumbCap * 2;
	if (length <= minThumb + 2)
	{
		thumbSize = 0;
		thumbPosition = 0;
	}
	else if (range > pageSize && range > 0)
	{
		int32_t span = range - pageSize;
		thumbSize = pageSize * length / range;
		if (thumbSize < minThumb)
			thumbSize = minThumb;
		length -= thumbSize;
		thumbPosition = ((value - minimum) * length + span / 2) / span;
	}
	else
	{
		thumbSize = length;
		thumbPosition = 0;
	}
}




#pragma code_seg()
