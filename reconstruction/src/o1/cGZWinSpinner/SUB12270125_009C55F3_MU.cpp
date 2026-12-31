// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"
#include "cIGZWinSpinner.h"
#include "cIGZFontService.h"
#include "cGZWinSpinner.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C55F3
{
	cFontColor_009C55F3() : value(0xFF000000) {}
	uint32_t value;
};

template <class T>
class cRZAutoRefCountA_009C55F3 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C55F3 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

#pragma code_seg(".text$009C55F3")
bool cGZWinSpinner::GZPaint()
{
	cRZRect text;
	cRZRect frame;
	int32_t buttonsX;
	bool drawText;
	bool drawFill;
	bool drawFrame;

	if (spinnerType == 1)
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
		drawFrame = (spinnerFlags & 1) != 0;
		drawFill = (spinnerFlags & 2) != 0;
	}
	else
	{
		buttonsX = 0;
		if (spinnerType == 2)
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
			drawFrame = (spinnerFlags & 1) != 0;
			drawFill = (spinnerFlags & 2) != 0;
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
			if (hoverButton == 0)
				color = fontColors[0].value;
			else
				color = fontColors[1].value;
		}
		else
			color = fontColors[2].value;
		if (color == 0xDEADBEEF)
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
	if (pressedButton == 2 && hoverButton == 2)
		dir = -1;
	else if (pressedButton == 1 && hoverButton == 1)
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
