// flags: o1
// cGZWinScrollbar2: dragging the thumb, and the part under the mouse.
#include <algorithm>
#include "cGZWinScrollbar2.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009D934D")
bool cGZWinScrollbar2::GZOnMouseMove(int32_t x, int32_t y, uint32_t flags)
{
	if (IsMouseCaptured())
	{
		switch (pressedPart)
		{
		case 1:
		case 2:
		case 3:
		case 4:
			{
				int32_t part = PickPart(x, y);
				if (hoverPart != part)
				{
					hoverPart = (uint8_t)part;
					InvalidateSelfAndParents();
				}
				break;
			}
		case 5:
			{
				if (thumbSize <= 0)
					return false;
				int32_t range = maximum - minimum;
				if (range < 0)
					range = 0;
				range -= pageSize;
				if (range < 0)
					range = 0;
				int32_t moved, length;
				if (!vertical)
				{
					moved = x - dragOffset;
					const cRZRect *a = &area;   // (as in CalcPositions, 0x009D8343)
					length = a->right - arrowSize * 2 - a->left;
				}
				else
				{
					moved = y - dragOffset;
					length = area.bottom - arrowSize * 2 - area.top;
				}
				int32_t travel = length - thumbSize;
				if (travel > 0)
					SetValue(moved * range / travel, true);
				else
					SetValue(0, true);
				break;
			}
		}
	}
	else
	{
		int32_t part = PickPart(x, y);
		if (hoverPart != part)
		{
			hoverPart = (uint8_t)part;
			InvalidateSelfAndParents();
		}
	}
	return false;
}
#pragma code_seg()
