// flags: o1
// cGZWinGen::on_layout: asks the window procedure for the limits of the user area (message 0xA2BF8AD2) and resizes the
// window when they change its size; otherwise the procedure is told about the user area (0xA2BF8AD3).
#include <climits>
#include "cGZMessage.h"
#include "cGZWinGen.h"
#include "cIGZWinProc.h"

#pragma code_seg(".text$00999D43")
bool cGZWinGen::on_layout()
{
	if (winProc)
	{
		cRZRect inner = userArea;
		cRZRect limits(0, 0, INT_MAX, INT_MAX);
		cGZMessage message = { 0xa2bf8ad2, reinterpret_cast<uint32_t>(&limits), reinterpret_cast<uint32_t>(&inner), 0 };
		if (winProc->DoWinProcMessage(this, message)
			|| (winProc && winProc->DoWinMsg(this, message.type, message.data1, message.data2, 0)))
		{
			if (inner.Width() < limits.left)
				inner.right = inner.left + limits.left;
			else if (inner.Width() > limits.right)
				inner.right = inner.left + limits.right;
			if (inner.Height() < limits.top)
				inner.bottom = inner.top + limits.top;
			else if (inner.Height() > limits.bottom)
				inner.bottom = inner.top + limits.bottom;
			cRZRect outer;
			calc_win_area(inner, outer);
			int32_t width = outer.Width();
			int32_t height = outer.Height();
			if (width != GetW() || height != GetH())
			{
				SetSize(width, height);
				return true;
			}
		}
		cGZMessage layoutMessage = { 0xa2bf8ad3, reinterpret_cast<uint32_t>(&userArea), 0, 0 };
		layoutMessage.data2 = reinterpret_cast<uint32_t>(GetArea());
		if (!winProc->DoWinProcMessage(this, layoutMessage) && winProc)
			winProc->DoWinMsg(this, layoutMessage.type, layoutMessage.data1, layoutMessage.data2, layoutMessage.data3);
		return true;
	}
	return false;
}
#pragma code_seg()
