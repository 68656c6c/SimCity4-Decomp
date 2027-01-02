// flags: o1
// cGZWinCombo: paints the arrow button, from its image or as a bevel.
#include "cGZWinCombo.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"

void RZDrawRaisedRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

#pragma code_seg(".text$009CF241")
bool cGZWinCombo::GZPaint()
{
	cIGZBuffer *image = arrowImage;
	cRZRect target;
	int32_t x = arrowX + rect24.left;
	int32_t y = arrowY + rect24.top;
	target.left = x;
	target.right = x + arrowWidth;
	target.top = y;
	target.bottom = y + arrowHeight;
	if (image)
	{
		cRZRect source(arrowFrameX, arrowImageTop, arrowFrameX + arrowWidth, arrowImageTop + arrowHeight);
		member6C->Blt(image, source, target);
	}
	else
		RZDrawRaisedRect(member6C, &target, comboDownColor, !droppedDown, 1);
	return true;
}

#pragma code_seg()
