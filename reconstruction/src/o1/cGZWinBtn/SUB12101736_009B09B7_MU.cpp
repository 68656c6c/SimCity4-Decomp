// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "cIGZWin.h"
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
#include <algorithm>
#include "cRZCallbackTimer.h"
#include "cIGZWinBtn.h"
#include "cGZWinBtn.h"
#pragma warning(disable: 4716)

// ---- cGZWinBtn (name from the Mac build symbols, interface ID 0x8810 =
// cIGZWinBtn): a button. Unlike the other cGZWin subclasses the interface is
// the FIRST base: cIGZWinBtn at +0, cGZWin at +4 (its members start at +0xDC).
// Overrides of cGZWin virtuals are compiled with `this` at +4; the interface
// side (methods compiled with `this` at +0) is numbered by vtable slot.

class cIGZBtnImage_009B09B7;

// (the draw service at 0x00913C72: slot 5 looks up a font, slot 7 a buffer, slot 29 a sound)
class cIGZBtnService_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZFont *GetFont(uint32_t id) = 0;   // slot 5
	virtual void Unused06() = 0;
	virtual cIGZBtnImage_009B09B7 *GetImage_009B09B7(uint32_t id) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void Unused23() = 0; virtual void Unused24() = 0; virtual void Unused25() = 0;
	virtual void Unused26() = 0; virtual void Unused27() = 0; virtual void Unused28() = 0;
	virtual uint32_t GetSound_009B09B7(int32_t type) = 0;   // slot 29
};

cIGZBtnService_009B09B7 *RZGetBtnService_009B09B7();   // 0x00913C72

// (an image buffer: slot 12 gives its area)
class cIGZBtnImage_009B09B7 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual uint32_t GetImageWidth_009B09B7() = 0;    // slot 9
	virtual uint32_t GetImageHeight_009B09B7() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetImageRect_009B09B7() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA_009B09B7 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009B09B7 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// (the tip request a message points to)
struct cTipRequest_009B09B7
{
	cTipRequest_009B09B7();   // 0x009B035D
	int32_t kind;
	uint32_t flags;
	cIGZString *text;
	cRZRect area;
	uint32_t colors[3];
	uint32_t handle;
};

typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009B09B7;

#pragma code_seg(".text$009B09B7")
void cGZWinBtn::update_text_size()
{
	if (!font)
	{
		cIGZBtnService_009B09B7 *service = RZGetBtnService_009B09B7();
		if (service)
		{
			if (fontStyle)
				font = service->GetFont(fontStyle);
			if (!font)
				font = service->GetFont(0x68963C54);
			if (!font)
				font = service->GetFont(0x68963C4C);
		}
	}
	if (font && (btnFlags & 4))
	{
		if (btnFlags & 0x40)
		{
			int32_t available;
			if (style == 4)
				available = GetW() - gutterR - gutterL - imageRect.Width();
			else
				available = GetW() - gutterR - gutterL;
			int32_t lines = font->CalculateNumberOfLines(caption.Data(), caption.Strlen(), available);
			textH = font->CharHeight(NULL, 0) * lines;
			if (lines == 1)
			{
				cRZRect area;
				font->TextArea(caption.Data(), caption.Strlen(), area);
				textW = area.right - area.left;
			}
			else
				textW = font->CalculateWidthOfLines(caption.Data(), caption.Strlen(), textH);
		}
		else
		{
			cRZRect area;
			font->TextArea(caption.Data(), caption.Strlen(), area);
			textW = area.right - area.left;
			textH = area.bottom - area.top;
		}
	}
	else
	{
		textW = 0;
		textH = 0;
	}
}

#pragma code_seg()
