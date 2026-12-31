// flags: o1
// cGZWinSpinner: paints the two buttons from the image: disabled, normal, pressed, or under the mouse.
#include "cGZWinSpinner.h"
#include "cIGZDrawContext.h"

#pragma code_seg(".text$009C4ED7")
void cGZWinSpinner::paint_btns_image(int32_t x)
{
	int32_t half = GetH() / 2;
	bool enabled = GetFlag(2);
	cRZRect dst;
	cRZRect src;
	dst.left = rect24.left + x;
	dst.top = rect24.top + (half - buttonHeight) / 2;
	dst.right = dst.left + buttonWidth;
	dst.bottom = dst.top + buttonHeight;
	src.top = imageTop;
	src.bottom = imageTop + buttonHeight;
	if (enabled)
	{
		if (pressedButton == kMouseElsewhere)
		{
			if (hoverButton == kMouseUpButton)
				src.left = imageLeft + buttonWidth * 3;
			else
				src.left = imageLeft + buttonWidth;
		}
		else if (pressedButton == kMouseUpButton)
		{
			if (hoverButton == kMouseUpButton)
				src.left = imageLeft + buttonWidth * 2;
			else
				src.left = imageLeft + buttonWidth;
		}
		else
			src.left = imageLeft + buttonWidth;
		src.right = src.left + buttonWidth;
		member6C->Blt(buttonImage, src, dst);
		src.Offset(0, buttonHeight);
		dst.Offset(0, half);
		if (pressedButton == kMouseElsewhere)
		{
			if (hoverButton == kMouseDownButton)
				src.left = imageLeft + buttonWidth * 3;
			else
				src.left = imageLeft + buttonWidth;
		}
		else if (pressedButton == kMouseDownButton)
		{
			if (hoverButton == kMouseDownButton)
				src.left = imageLeft + buttonWidth * 2;
			else
				src.left = imageLeft + buttonWidth;
		}
		else
			src.left = imageLeft + buttonWidth;
		src.right = src.left + buttonWidth;
	}
	else
	{
		src.left = imageLeft;
		src.right = imageLeft + buttonWidth;
		member6C->Blt(buttonImage, src, dst);
		src.Offset(0, buttonHeight);
		dst.Offset(0, half);
	}
	member6C->Blt(buttonImage, src, dst);
}
#pragma code_seg()
