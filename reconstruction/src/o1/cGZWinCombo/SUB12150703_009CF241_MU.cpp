// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"
#include "cIGZDrawContext.h"

void __cdecl RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009CF241")
bool cGZWinCombo::GZPaint()
{
	cIGZBuffer *img = arrowImage;
	cRZRect dst;
	int32_t dx = arrowX + rect24.left;
	int32_t dy = arrowY + rect24.top;
	dst.left = dx;
	dst.right = dx + frameW;
	dst.top = dy;
	dst.bottom = dy + frameH;
	if (img)
	{
		cRZRect src(frameX, imgTop, frameX + frameW, imgTop + frameH);
		member6C->Blt(img, src, dst);
	}
	else
		RZDrawBevelRect(member6C, &dst, arrowColor, !locked, 1);
	return true;
}


#pragma code_seg()
