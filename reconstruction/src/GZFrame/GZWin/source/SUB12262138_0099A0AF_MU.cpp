// flags: o1
// cGZWinGen::SetArea: keeps the window at least minWidth x minHeight; before a size change the
// window procedure may limit the user area (message 0xA2BF8AD2), afterwards it is told about it (0xA2BF8AD3).
#include <climits>
#include "cGZMessage.h"
#include "cGZWinGen.h"
#include "cIGZWinProc.h"

__forceinline void SetWidth(cRZRect &rect, int32_t width) { rect.right = rect.left + width; }
__forceinline void SetHeight(cRZRect &rect, int32_t height) { rect.bottom = rect.top + height; }

#pragma code_seg(".text$0099A0AF")
void cGZWinGen::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (width <= minWidth)
		width = minWidth;
	if (height <= minHeight)
		height = minHeight;
	if (width == GetW() && height == GetH())
		cGZWin::SetArea(left, top, left + width, top + height);
	else
	{
		if (winProc)
		{
			cRZRect inner;
			calc_user_area(width, height, inner);
			cRZRect limits(0, 0, INT_MAX, INT_MAX);
			cGZMessage message = { 0xa2bf8ad2, reinterpret_cast<uint32_t>(&limits), reinterpret_cast<uint32_t>(&inner), 0 };
			if (winProc->DoWinProcMessage(this, message)
				|| (winProc && winProc->DoWinMsg(this, message.type, message.data1, message.data2, 0)))
			{
				if (inner.Width() < limits.left)
					SetWidth(inner, limits.left);
				else if (inner.Width() > limits.right)
					SetWidth(inner, limits.right);
				if (inner.Height() < limits.top)
					SetHeight(inner, limits.top);
				else if (inner.Height() > limits.bottom)
					SetHeight(inner, limits.bottom);
				cRZRect outer;
				calc_win_area(inner, outer);
				width = outer.Width();
				height = outer.Height();
			}
		}
		cGZWin::SetArea(left, top, left + width, top + height);
		layout_color_bars();
		calc_user_area(width, height, userArea);
	}
	if (winProc)
	{
		cGZMessage message;
		message.data1 = reinterpret_cast<uint32_t>(&userArea);
		message.data2 = message.data3 = 0;
		message.type = 0xa2bf8ad3;
		message.data2 = reinterpret_cast<uint32_t>(GetArea());
		if (!winProc->DoWinProcMessage(this, message) && winProc)
			winProc->DoWinMsg(this, message.type, message.data1, message.data2, message.data3);
	}
}
#pragma code_seg()
