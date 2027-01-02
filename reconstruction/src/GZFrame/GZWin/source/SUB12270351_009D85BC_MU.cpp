// flags: o1
// cGZWinScrollbar2: the part of the bar under a point.
#include <algorithm>
#include "cGZWinScrollbar2.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009D85BC")
int32_t cGZWinScrollbar2::PickPart(int32_t x, int32_t y)
{
	if (layoutFlags & 2)
		CalcPositions();
	if (!vertical)
	{
		if (x < 0 || x >= area.Width() || y < 0 || y >= area.Height())
			return 0;
		if (x < arrowSize)
			return 1;
		if (x < thumbPosition + arrowSize)
			return 2;
		if (x < thumbSize + thumbPosition + arrowSize)
			return 5;
		if (x < area.Width() - arrowSize)
			return 3;
		return 4;
	}
	else
	{
		if (x < 0 || x >= area.Width() || y < 0 || y >= area.Height())
			return 0;
		if (y < arrowSize)
			return 1;
		if (y < thumbPosition + arrowSize)
			return 2;
		if (y < thumbSize + thumbPosition + arrowSize)
			return 5;
		if (y < area.Height() - arrowSize)
			return 3;
		return 4;
	}
}
#pragma code_seg()
