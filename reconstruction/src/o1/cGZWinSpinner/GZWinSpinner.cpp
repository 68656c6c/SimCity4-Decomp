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
#include "cIGZBuffer.h"
#include "cIGZWinSpinner.h"
#include "cGZWinSpinner.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

// (the draw service: slot 5 looks up a font by ID)
class cIGZFontService : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
};

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)

#pragma code_seg(".text$009C4745")
bool cGZWinSpinner::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x612CE0C3)
	{
		*outPtr = static_cast<cIGZWinSpinner *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C4772")
bool cGZWinSpinner::GetButtonImageArea(cRZRect &area)
{
	area = buttonImageArea;
	return true;
}

#pragma code_seg(".text$009C47B8")
bool cGZWinSpinner::GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture)
{
	if (newCapture != this)
	{
		pressedButton = 0;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C48C0")
bool cGZWinSpinner::GetSpinnerType(int32_t &type) const
{
	type = spinnerType;
	return true;
}

#pragma code_seg(".text$009C48CE")
int32_t cGZWinSpinner::GetValue()
{
	return value;
}

#pragma code_seg(".text$009C48D2")
bool cGZWinSpinner::SetMinMax(int32_t min, int32_t max)
{
	minValue = min;
	maxValue = max;
	return true;
}

#pragma code_seg(".text$009C48E5")
bool cGZWinSpinner::GetMinMax(int32_t &min, int32_t &max)
{
	min = minValue;
	max = maxValue;
	return true;
}

#pragma code_seg(".text$009C48FC")
bool cGZWinSpinner::SetStepSize(int32_t newStep)
{
	stepSize = newStep;
	return true;
}

#pragma code_seg(".text$009C4908")
bool cGZWinSpinner::GetStepSize(int32_t &outStep)
{
	outStep = stepSize;
	return true;
}

#pragma code_seg(".text$009C4950")
bool cGZWinSpinner::GetFontStyle(uint32_t &style)
{
	style = fontStyle;
	return true;
}

#pragma code_seg(".text$009C49C2")
bool cGZWinSpinner::GetFontColor(int32_t index, cRZColor &color)
{
	uint32_t packed = fontColors[index].value;
	if (packed != 0xDEADBEEF)
	{
		color = packed;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C4995")
bool cGZWinSpinner::GetFontColor(int32_t index, uint32_t &color)
{
	uint32_t packed = fontColors[index].value;
	if (packed != 0xDEADBEEF)
	{
		color = ConvertPackedRGBToNative(packed);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C49E0")
bool cGZWinSpinner::ClearFontColor(int32_t index)
{
	SetFontColor(index, 0xDEADBEEF);
	return true;
}

#pragma code_seg(".text$009C4A5F")
bool cGZWinSpinner::GetGutters(uint8_t &x, uint8_t &y) const
{
	x = gutterX;
	y = gutterY;
	return true;
}

#pragma code_seg(".text$009C4B03")
bool cGZWinSpinner::GetOutlineColor(int32_t index, cRZColor &color)
{
	color = outlineColors[index].value;
	return true;
}

#pragma code_seg(".text$009C4E28")
bool cGZWinSpinner::GetButtonImage(cIGZBuffer *&image)
{
	image = buttonImage;
	return true;
}

#pragma code_seg(".text$009C521A")
bool cGZWinSpinner::SetGutters(uint8_t x, uint8_t y)
{
	gutterX = x;
	gutterY = y;
	requery_area();
	return true;
}

#pragma code_seg(".text$009C594E")
bool cGZWinSpinner::SetFontColor(int32_t index, cRZColor color)
{
	if (fontColors[index].value != color)
	{
		fontColors[index].value = color;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C495E")
bool cGZWinSpinner::SetFontColor(int32_t index, uint32_t color)
{
	uint32_t packed = ConvertNativeToPackedRGB(color);
	if (fontColors[index].value != packed)
	{
		fontColors[index].value = packed;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C4ADF")
bool cGZWinSpinner::SetOutlineColor(int32_t index, const cRZColor &color)
{
	outlineColors[index].value = color;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4BBC")
void cGZWinSpinner::requery_area()
{
	cRZRect area = *GetArea();
	SetArea(area.left, area.top, area.right, area.bottom);
}

#pragma code_seg(".text$009C4CD5")
bool cGZWinSpinner::Shutdown()
{
	HideWindow();
	buttonImage = NULL;
	font = NULL;
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C4786")
bool cGZWinSpinner::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	repeatDelay = 0x190;
	if (hoverButton == 0)
		ReleaseMouse();
	pressedButton = 0;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C47D2")
bool cGZWinSpinner::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0x23:
		SetValue(maxValue);
		break;
	case 0x24:
		SetValue(minValue);
		break;
	case 0x26:
		SetValue(stepSize + value);
		break;
	case 0x28:
		SetValue(value - stepSize);
		break;
	default:
		return SendMsg(notificationTarget, 5, key, modifiers, 0);
	}
	return true;
}

#pragma code_seg(".text$009C5141")
bool cGZWinSpinner::SetSpinnerType(int32_t type)
{
	if (type != 0)
	{
		if (type <= 0 || type > 2)
			return false;
		if (!font)
			SetFontStyle(fontStyle);
	}
	spinnerType = type;
	requery_area();
	return true;
}

#pragma code_seg(".text$009C517B")
bool cGZWinSpinner::SetValue(int32_t newValue)
{
	if (newValue < minValue)
		newValue = minValue;
	if (newValue > maxValue)
		newValue = maxValue;
	bool changed = value != newValue;
	value = newValue;
	if (changed)
	{
		set_caption_from_value();
		SendMsg(notificationTarget, 0x682876C9, GetID(), value, 0);
	}
	return true;
}

#pragma code_seg(".text$009C51DB")
bool cGZWinSpinner::SetFont(cIGZFont *newFont)
{
	if (newFont != font)
	{
		font = newFont;
		if (font)
			lineHeight = (int16_t)font->CharHeight(0, 0);
		requery_area();
	}
	return true;
}

#pragma code_seg(".text$009C4916")
bool cGZWinSpinner::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		cIGZFont *newFont = RZGetFontService()->GetFont(fontStyle);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009C49F3")
bool cGZWinSpinner::SetTextAlignment(int32_t newValue)
{
	switch (newValue)
	{
	case 2:
		textAlignment = 2;
		break;
	case 1:
		textAlignment = 1;
		break;
	case 0:
		textAlignment = 0;
		break;
	default:
		return false;
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4A76")
bool cGZWinSpinner::GetOutlineColors(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d)
{
	a = ConvertPackedRGBToNative(outlineColors[0].value);
	b = ConvertPackedRGBToNative(outlineColors[1].value);
	c = ConvertPackedRGBToNative(outlineColors[2].value);
	d = ConvertPackedRGBToNative(outlineColors[3].value);
	return true;
}

#pragma code_seg(".text$009C5238")
bool cGZWinSpinner::SetOutlineColors(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	outlineColors[0].value = ConvertNativeToPackedRGB(a);
	outlineColors[1].value = ConvertNativeToPackedRGB(b);
	outlineColors[2].value = ConvertNativeToPackedRGB(c);
	outlineColors[3].value = ConvertNativeToPackedRGB(d);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4DD7")
bool cGZWinSpinner::SetButtonImage(cIGZBuffer *image)
{
	buttonImage = image;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C4E00")
bool cGZWinSpinner::SetButtonImageArea(const cRZRect &area)
{
	buttonImageArea = area;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C4D72")
bool cGZWinSpinner::SetImage(cIGZBuffer *image, cRZRect *area)
{
	buttonImage = image;
	if (area)
	{
		spinnerFlags |= 0x8000;
		cRZRect copy(area->left, area->top, area->right, area->bottom);
		buttonImageArea = copy;
	}
	else
		spinnerFlags &= ~0x8000;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C5073")
bool cGZWinSpinner::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	calc_mouse_pos(&pressedButton, x, z);
	repeatDelay = 0x190;
	timer.Restart();
	int32_t button = pressedButton;
	if (button == 1)
		SetValue(stepSize + value);
	else if (button == 2)
		SetValue(value - stepSize);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C50E3")
bool cGZWinSpinner::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	int32_t old = hoverButton;
	calc_mouse_pos(&hoverButton, x, z);
	if (pressedButton)
	{
		if (old != hoverButton)
		{
			repeatDelay = 0x190;
			InvalidateSelfAndParents();
		}
	}
	else if (old != hoverButton)
	{
		if (hoverButton == 0)
			ReleaseMouse();
		else
			CaptureMouse();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C5459")
cGZWinSpinner::~cGZWinSpinner()
{
	cGZWinSpinner::Shutdown();
}

#pragma code_seg(".text$009C5327")
cGZWinSpinner::cGZWinSpinner()
	: spinnerType(0), timer(4), repeatDelay(0x190), pressedButton(0), hoverButton(0), minValue(0),
	  maxValue(0), value(0), stepSize(1), fontStyle(0x68963C4C), lineHeight(0), textAlignment(2),
	  buttonImageArea(0, 0, 0, 0), imageLeft(0), imageTop(0), buttonWidth(0), buttonHeight(0),
	  gutterX(4), gutterY(1)
{
	outlineColors[0].value = 0;
	outlineColors[1].value = 0;
	outlineColors[2].value = 0;
	outlineColors[3].value = 0;
	maxButtonWidth = 0x10;
	minButtonWidth = 8;
	spinnerFlags = 0x1000;
	for (int i = 0; i < 3; i++)
		fontColors[i].value = 0xDEADBEEF;
}

#pragma code_seg()
