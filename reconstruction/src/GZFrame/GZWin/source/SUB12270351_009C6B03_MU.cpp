// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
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
#include "cGZWinListBox.h"
#include "cIGZWinLineInput.h"
#include "cGZWinLineInput.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

template <class T>
class cRZAutoRefCountA_009C6B03 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C6B03 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line

// (the string at +0xF4: an STLport string)
struct cLIStr_009C6B03
{
	void erase(uint32_t pos, uint32_t n);        // 0x004425C0
	void resize(uint32_t n, char c);             // 0x00442E90
};

struct cTmpStr_009C6B03
{
	cTmpStr_009C6B03(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr_009C6B03() { vp = (void *)0xA80810; }
};

struct cTmpStr2_009C6B03
{
	cTmpStr2_009C6B03(const char *s, uint32_t n);   // 0x0044ABE0
	void *vp;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg()

#pragma code_seg(".text$009C6B03")

bool cGZWinLineInput::GZPaint()
{
	if (flag138)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	if (!font)
		return false;
	cRZRect r(gutters[0] + rect24.left, gutters[1] + rect24.top, rect24.right - gutters[2], rect24.bottom - gutters[3]);
	int32_t ty = (r.bottom - r.top - fontHeight) / 2 + r.top;
	int32_t tx = r.left;
	int32_t right = r.right;
	int32_t top = r.top;
	int32_t bottom = r.bottom;
	uint32_t cnt;
	if (GetFocus() == this)
	{
		if (selStart != selEnd)
		{
			cnt = font->CalculateCharsToFitInWidth(&text[scroll], text.size() - scroll, right - tx, 0);
			int32_t selA = std::min(selStart, selEnd);
			selA = std::max(selA, 0);
			selA = std::max(selA, (int32_t)scroll);
			int32_t selB = std::max(selStart, selEnd);
			selB = std::min(selB, (int32_t)text.size());
			selB = std::min(selB, (int32_t)(cnt + scroll));
			int32_t wA;
			if (selA != 0)
				wA = font->GetStringWidth(text.begin(), selA);
			else
				wA = 0;
			int32_t wB = font->GetStringWidth(text.begin(), selB);
			if (scroll > 0)
			{
				int32_t w0 = font->GetStringWidth(text.begin(), scroll);
				wA -= w0;
				wB -= w0;
			}
			if (alpha != 0.0)
			{
				cRZRect hl_009C6B03(wA + tx, top, wB + tx, bottom);
				if (alpha == 1.0)
				{
					member6C->SetColor(caretColor);
					member6C->Fill(hl_009C6B03);
				}
			}
			if (cnt > 0)
				draw_text(tx, ty, scroll, cnt, 0);
			if (selB - selA > 0)
				draw_text(wA + tx, ty, selA, selB - selA, 2);
		}
		else
		{
			if (text.size() != 0)
			{
				cnt = font->CalculateCharsToFitInWidth(&text[scroll], text.size() - scroll, right - tx, 0);
				if (GetFlag(2))
					draw_text(tx, ty, scroll, cnt, 0);
				else
					draw_text(tx, ty, scroll, cnt, 1);
			}
			if (flag139 && caret >= scroll)
			{
				int32_t x = tx;
				uint32_t lw = (fontHeight >= 0x18) + 1;
				if (caret > 0)
					x = font->GetStringWidth(text.begin() + scroll, caret - scroll) + (tx - (lw >> 1)) - 1;
				member6C->SetColor(0xff000000);
				member6C->SetLineThickness((float)lw);
				member6C->Line(x, ty + lw, x, ty - lw + fontHeight);
				member6C->SetLineThickness(1.0f);
			}
		}
	}
	else if (text.size() != 0)
	{
		cnt = font->CalculateCharsToFitInWidth(&text[scroll], text.size() - scroll, right - tx, 0);
		if (cnt != 0)
			if (GetFlag(2))
				draw_text(tx, ty, scroll, cnt, 0);
			else
				draw_text(tx, ty, scroll, cnt, 1);
	}
	if (backgroundType)
		paint_outline();
	return true;
}
#pragma code_seg()
#pragma code_seg()
