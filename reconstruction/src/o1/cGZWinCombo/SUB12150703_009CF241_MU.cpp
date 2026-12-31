// flags: o1
// cGZWinCombo: paints the arrow button, from its image or as a bevel.
#include "cGZWinCombo.h"
#include "cIGZBuffer.h"
#include "cIGZDrawContext.h"

void RZDrawBevelRect(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, bool raised, int32_t width);   // 0x008D9900

struct cSizedRect : public cRZRect
{
	void SetPosSize(int32_t x, int32_t y, int32_t width, int32_t height)
	{
		left = x;
		right = x + width;
		top = y;
		bottom = y + height;
	}
};

#pragma code_seg(".text$009CF241")
bool cGZWinCombo::GZPaint()
{
	cIGZBuffer *image = arrowImage;
	cSizedRect target;
	int32_t x = arrowX + rect24.left;
	int32_t y = arrowY + rect24.top;
	target.SetPosSize(x, y, arrowWidth, arrowHeight);
	if (image)
	{
		cRZRect source(arrowFrameX, arrowImageTop, arrowFrameX + arrowWidth, arrowImageTop + arrowHeight);
		member6C->Blt(image, source, target);
	}
	else
		RZDrawBevelRect(member6C, &target, comboDownColor, !droppedDown, 1);
	return true;
}

#pragma code_seg()
