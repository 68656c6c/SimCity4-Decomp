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

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include "cIGZFontService.h"
#include "cIGZFont.h"
#include "cGZWinText.h"
#pragma warning(disable: 4716)

// ---- cGZWinText (name from the Mac build symbols and the interface ID
// 0x212CDC1F = cIGZWinText): a window that draws a caption in a font. Second
// base cIGZWinText at +0xD8. The interface methods are numbered by vtable slot
// (overloads would be regrouped by the compiler); names after the Mac build.

void RZDrawRectangleOutline(cIGZDrawContext *draw, const cRZRect *rect, uint32_t color, int32_t width);   // 0x008D9360

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

struct cFontColor
{
	cFontColor() : value(0xFF000000) {}
	uint32_t value;
};

// cGZWinText: 0x009C1BD9
// cGZWinText: 0x009C1E6D
// cGZWinText: +0x108 (0xDEADBEEF: unset)

#pragma code_seg(".text$009C1A9A")
bool cGZWinText::GZPaint()
{
	if (textFlags & 4)
	{
		member6C->SetColor(GetFillColorRGB());
		member6C->Fill(rect24);
	}
	cIGZFont *drawFont = font;
	if (drawFont && CaptionString().size())
	{
		if (textFlags & 0x10000000)
		{
			drawFont->DrawTextParagraph(member68, textPos.OffsetBy(rect24.TopLeft()), CaptionString().data(), CaptionString().size(),
				horizontalAlign, 0x8000000, 0x8000000, 0, 0);
		}
		else
		{
			uint32_t second = colors[1].value;
			uint32_t first = colors[0].value;
			drawFont->DrawTextParagraph(member68, textPos.OffsetBy(rect24.TopLeft()), CaptionString().data(), CaptionString().size(),
				horizontalAlign, ConvertPackedRGBToNative(first), ConvertPackedRGBToNative(second), 0, 0);
		}
	}
	if (textFlags & 8)
		RZDrawRectangleOutline(member6C, &rect24, outlineColor, 1);
	return true;
}

#pragma code_seg()
