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
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include "cIGZFontService.h"
#include "cIGZWinText.h"
#include "cGZWinText.h"
#pragma warning(disable: 4716)

// ---- cGZWinText (name from the Mac build symbols and the interface ID
// 0x212CDC1F = cIGZWinText): a window that draws a caption in a font. Second
// base cIGZWinText at +0xD8. The interface methods are numbered by vtable slot
// (overloads would be regrouped by the compiler); names after the Mac build.

cIGZFontService *RZGetFontService();   // 0x00913C72 (the draw service)

#pragma code_seg(".text$009C160F")
bool cGZWinText::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x212CDC1F)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinText *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009C163C")
bool cGZWinText::DoMessage(cGZMessage &msg)
{
	uint32_t type = msg.type;
	if (type == 5 || type == 6)
		return cGZWin::DoMessage(msg);
	if (GetWinTextFlag(1) && parent)
	{
		if (msg.type >= 7 && msg.type <= 0xE)
		{
			msg.data1 += GetL();
			msg.data2 += GetT();
		}
		return parent->DoMessage(msg);
	}
	return false;
}

#pragma code_seg(".text$009C16A9")
void cGZWinText::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C16C3")
bool cGZWinText::SetTextColor(uint32_t color)
{
	return SetTextColor(0, color);
}

#pragma code_seg(".text$009C16D1")
bool cGZWinText::GetTextColor(uint32_t &color)
{
	return GetTextColor(0, color);
}

#pragma code_seg(".text$009C16DF")
bool cGZWinText::ClearTextColor()
{
	return ClearTextColor(0);
}

#pragma code_seg(".text$009C16E7")
bool cGZWinText::SetBackgroundOpaque(bool value)
{
	return SetWinTextFlag(4, value);
}

#pragma code_seg(".text$009C16F5")
bool cGZWinText::IsBackgroundOpaque()
{
	return GetWinTextFlag(4);
}

#pragma code_seg(".text$009C16FD")
bool cGZWinText::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		uint32_t id = fontStyle ? fontStyle : 0x68963C4C;
		cIGZFont *newFont = RZGetFontService()->SystemFont(id);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009C1745")
bool cGZWinText::GetFontStyle(uint32_t &style)
{
	if (fontStyle)
	{
		style = fontStyle;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C175B")
bool cGZWinText::GetGutters(int8_t &x, int8_t &y)
{
	x = gutterX;
	y = gutterY;
	return true;
}

#pragma code_seg(".text$009C1772")
bool cGZWinText::SetTextOffsets(int8_t x, int8_t y)
{
	offsetX = x;
	offsetY = y;
	return true;
}

#pragma code_seg(".text$009C1785")
bool cGZWinText::GetTextOffsets(int8_t &x, int8_t &y)
{
	x = offsetX;
	y = offsetY;
	return true;
}

#pragma code_seg(".text$009C179C")
void cGZWinText::SetOutlineUse(bool use, uint32_t color)
{
	if (use)
		textFlags |= 8;
	else
		textFlags &= ~8;
	outlineColor = color;
}

#pragma code_seg(".text$009C17B7")
void cGZWinText::GetOutlineUse(bool &use, uint32_t &color)
{
	use = (textFlags & 8) != 0;
	color = outlineColor;
}

#pragma code_seg(".text$009C17D1")
bool cGZWinText::GetAlignment(uint32_t &outAlignment)
{
	outAlignment = alignment;
	return true;
}

#pragma code_seg(".text$009C17DF")
bool cGZWinText::Init()
{
	if (!IsInitialized())
	{
		cGZWin::Init();
		if (!font)
		{
			cIGZFontService *service = RZGetFontService();
			if (service)
			{
				uint32_t id = fontStyle;
				if (!id)
					id = 0x68963C4C;
				cIGZFont *newFont = service->SystemFont(id);
				if (!newFont)
					newFont = service->SystemFont(0x68963C4C);
				SetFont(newFont);
			}
		}
	}
	return true;
}

#pragma code_seg(".text$009C183F")
bool cGZWinText::Shutdown()
{
	if (IsInitialized())
	{
		font = NULL;
		return cGZWin::Shutdown();
	}
	return true;
}

#pragma code_seg(".text$009C1864")
bool cGZWinText::SetTextColor(int32_t index, uint32_t color)
{
	uint32_t packed = ConvertNativeToPackedRGB(color);
	return SetTextColor(index, cRZColor(packed));
}

#pragma code_seg(".text$009C1931")
bool cGZWinText::GetTextColor(int32_t index, uint32_t &color)
{
	if (index >= 0 && index <= 1)
	{
		uint32_t packed = colors[index].value;
		if (packed != 0xDEADBEEF)
		{
			color = ConvertPackedRGBToNative(packed);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C1967")
bool cGZWinText::GetTextColor(int32_t index, cRZColor &color)
{
	if (index >= 0 && index <= 1)
	{
		uint32_t packed = colors[index].value;
		if (packed != 0xDEADBEEF)
		{
			color = packed;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009C198E")
bool cGZWinText::ClearTextColor(uint32_t index)
{
	switch (index)
	{
	case 0:
		return SetTextColor(0, font->GetFontColor());
	case 1:
		return SetTextColor(1, font->GetFontBackgroundColor());
	}
	return false;
}

#pragma code_seg(".text$009C2094")
bool cGZWinText::SetGutters(int8_t x, int8_t y)
{
	gutterX = x;
	gutterY = y;
	calc_text_pos();
	return true;
}

#pragma code_seg(".text$009C20B2")
cIGZString &cGZWinText::SetCaption(const cIGZString &text)
{
	cGZWin::SetCaption(text);
	calc_text_pos();
	InvalidateSelfAndParents();
}

#pragma code_seg(".text$009C19C8")
cGZWinText::cGZWinText()
	: fontStyle(0), gutterX(2), gutterY(2), offsetX(0), offsetY(0), textPos(0, 0, 8, 8),
	  textFlags(6), outlineColor(0), alignment(0)
{
	flags &= ~0x8000;
	horizontalAlign = 0;
	for (int i = 0; i < 2; i++)
		colors[i].value = 0xDEADBEEF;
}

#pragma code_seg(".text$009C1A6B")
cGZWinText::~cGZWinText()
{
	cGZWinText::Shutdown();
}

#pragma code_seg(".text$009C1E18")
bool cGZWinText::FitWindowToText(bool a, bool b)
{
	cRZRect area;
	get_min_text_area(area, a, b);
	area.right += gutterX * 2;
	area.bottom += gutterY * 2;
	SetSize(area.right - area.left, area.bottom - area.top);
	return true;
}

#pragma code_seg(".text$009C1F89")
bool cGZWinText::SetWinTextFlag(int32_t flag, bool value)
{
	if (value)
		textFlags |= flag;
	else
		textFlags &= ~flag;
	switch (flag)
	{
	case 4:
		SetFlag(0x20000, !value);
		SetFlag(0x40000, GetFlag(0x20000));
		InvalidateSelfAndParents();
		break;
	case 2:
		calc_text_pos();
		InvalidateSelfAndParents();
		break;
	}
	return true;
}

#pragma code_seg(".text$009C200E")
bool cGZWinText::SetFont(cIGZFont *newFont)
{
	if (newFont != font)
	{
		font = newFont;
		if (font)
		{
			if (colors[0].value == 0xDEADBEEF)
				SetTextColor(0, font->GetFontColor());
			if (colors[1].value == 0xDEADBEEF)
				SetTextColor(1, font->GetFontBackgroundColor());
		}
		SetTextColor(0, colors[0]);
		SetTextColor(1, colors[1]);
		calc_text_pos();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C20D3")
void cGZWinText::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (width < 0)
		width = 0;
	if (height < 0)
		height = 0;
	bool widthChanged = width != GetW();
	bool heightChanged = height != GetH();
	cGZWin::SetArea(left, top, right, bottom);
	if (widthChanged || heightChanged)
		calc_text_pos();
}

#pragma code_seg()
