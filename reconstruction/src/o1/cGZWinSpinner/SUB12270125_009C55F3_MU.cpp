// flags: o1
// cGZWinSpinner: paints the number, its outline and the buttons, and counts on while a button is held down.
#include "cGZWinSpinner.h"
#include "cIGZDrawContext.h"

#pragma code_seg(".text$009C55F3")
bool cGZWinSpinner::GZPaint()
{
	cRZRect text;
	cRZRect frame;
	int32_t buttonsX;
	bool drawText;
	bool drawFill;
	bool drawFrame;

	if (spinnerType == kTypeButtonsRight)
	{
		buttonsX = GetW() - buttonWidth;
		frame.left = rect24.left;
		frame.top = rect24.top;
		frame.right = rect24.left - gutterX + buttonsX;
		frame.bottom = rect24.bottom;
		text.left = rect24.left + gutterX;
		text.top = (GetH() - lineHeight) / 2 + rect24.top;
		text.right = frame.right - gutterX;
		text.bottom = text.top + lineHeight;
		drawText = font != 0;
		drawFrame = (spinnerFlags & kFlagOutline) != 0;
		drawFill = (spinnerFlags & kFlagFill) != 0;
	}
	else
	{
		buttonsX = 0;
		if (spinnerType == kTypeButtonsLeft)
		{
			frame.left = buttonWidth + rect24.left + gutterX;
			frame.top = rect24.top;
			frame.right = rect24.right;
			frame.bottom = rect24.bottom;
			text.left = frame.left + gutterX;
			text.top = (GetH() - lineHeight) / 2 + rect24.top;
			text.right = rect24.right - gutterX;
			text.bottom = text.top + lineHeight;
			drawText = font != 0;
			drawFrame = (spinnerFlags & kFlagOutline) != 0;
			drawFill = (spinnerFlags & kFlagFill) != 0;
		}
		else
		{
			drawText = false;
			drawFrame = false;
			drawFill = false;
		}
	}

	if (drawFrame)
	{
		cRZRect line(frame.left, frame.top, frame.right - 1, frame.bottom - 1);
		member6C->SetColor(outlineColors[0].value);
		member6C->Line(line.left, line.top, line.left, line.bottom);
		member6C->SetColor(outlineColors[1].value);
		member6C->Line(line.left, line.top, line.right, line.top);
		member6C->SetColor(outlineColors[2].value);
		member6C->Line(line.right, line.top, line.right, line.bottom);
		member6C->SetColor(outlineColors[3].value);
		member6C->Line(line.left, line.bottom, line.right, line.bottom);
		frame.Inset(1, 1);
	}
	if (drawFill)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(frame);
	}
	if (buttonImage == 0)
		paint_btns_flat(buttonsX);
	else
		paint_btns_image(buttonsX);

	if (drawText)
	{
		uint32_t color;
		if (GetFlag(2))
		{
			if (hoverButton == kMouseElsewhere)
				color = fontColors[kFontColorNormal].value;
			else
				color = fontColors[kFontColorHover].value;
		}
		else
			color = fontColors[kFontColorDisabled].value;
		if (color == kColorNotSet)
		{
			if (font)
				font->DrawTextParagraph(member68, text, caption.c_str(), caption.size(), textAlignment, 0x8000000, 0x8000000, 0, 0);
		}
		else
		{
			if (font)
				font->DrawTextParagraph(member68, text, caption.c_str(), caption.size(), textAlignment, ConvertPackedRGBToNative(color), 0x8000000, 0, 0);
		}
	}

	int32_t dir;
	if (pressedButton == kMouseDownButton && hoverButton == kMouseDownButton)
		dir = -1;
	else if (pressedButton == kMouseUpButton && hoverButton == kMouseUpButton)
		dir = 1;
	else
		return true;
	if (timer.GetElapsedTime() > (uint32_t)repeatDelay && dir != 0)
	{
		if (dir > 0)
			static_cast<cIGZWinSpinner *>(this)->SetValue(value + stepSize);
		else
			static_cast<cIGZWinSpinner *>(this)->SetValue(value - stepSize);
		if ((uint32_t)repeatDelay > 50)
			repeatDelay -= 50;
		timer.Restart();
	}
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
