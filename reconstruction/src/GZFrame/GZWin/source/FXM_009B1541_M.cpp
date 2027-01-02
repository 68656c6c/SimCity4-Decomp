// flags: o1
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
#include <string>
#include "cRZCallbackTimer.h"
#include "cIGZWinBtn.h"
#include "cGZWinBtn.h"
// cGZWin (name inferred): the framework's window base class behind_009B1541 the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).

// (a packed colour, opaque white unless set)
struct cRZColor32_009B1541
{
	cRZColor32_009B1541() : value(0xFFFFFFFF) {}
	operator uint32_t() const { return value; }
	cRZColor32_009B1541 &operator=(uint32_t v) { value = v; return *this; }
	uint32_t value;
};

class cIGZKeyboard_009B1541;


// the children, with a count of walks in progress: a list replaced while it
// is being walked is freed by the last UnlockChildren()
struct cGZWinChildList_009B1541
{
	cGZWinChildList_009B1541();
	cGZWinChildList_009B1541(const cGZWinChildList_009B1541 &other);

	std::list<cIGZWin *> children;
	int32_t lockCount;
};

struct cGZPixelFormat_009B1541
{
	cGZPixelFormat_009B1541(int32_t type);   // 0x0044A490
	cGZPixelFormat_009B1541(const cGZPixelFormat_009B1541 &other);
	int32_t type;
	uint32_t bitsPerPixel;
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinBtn (name from the Mac build symbols, interface ID 0x8810 =
// cIGZWinBtn): a button. Unlike the other cGZWin subclasses the interface is
// the FIRST base: cIGZWinBtn at +0, cGZWin at +4 (its members start at +0xDC).
// Overrides of cGZWin virtuals are compiled with `this` at +4; the interface
// side (methods compiled with `this` at +0) is numbered by vtable slot.

class cIGZBtnImage_009B1541;

// (an image buffer: slot 12 gives its area)
class cIGZBtnImage_009B1541 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual uint32_t GetImageWidth() = 0;    // slot 9
	virtual uint32_t GetImageHeight() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetImageRect() = 0;   // slot 12
};

template <class T_009B1541>
class cRZAutoRefCountA_009B1541 : public cRZAutoRefCount<T_009B1541>
{
public:
	cRZAutoRefCountA_009B1541 &Assign(T_009B1541 *obj);   // 0x005447B0 (shared by all instances)
};

// (the tip request a message points to)
struct cTipRequest_009B1541
{
	cTipRequest_009B1541();   // 0x009B035D
	int32_t kind;
	uint32_t flags;
	cIGZString *text;
	cRZRect area;
	uint32_t colors[3];
	uint32_t handle;
};

typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009B1541;



#pragma code_seg(".text$009B1541")
void cGZWinBtn::btn_paint_label()
{
	if (btnFlags & 4)
	{
		int32_t shift = 0;
		if (font)
		{
			uint32_t foreground, background;
			if (GetFlag(2))
			{
				if (btnFlags & 0x2000)
				{
					foreground = fontColors[2];
					background = fontColors[3];
				}
				else
				{
					foreground = fontColors[0];
					background = fontColors[1];
				}
			}
			else
			{
				foreground = fontColors[4];
				background = fontColors[5];
			}
			if ((btnFlags & 0x80) && (btnFlags & 0x1000))
				shift = 1;
			const std::string &text = CaptionString();
			if (btnFlags & 0x40)
			{
				cRZRect rect;
				rect.left = textX + rect24.left + shift;
				rect.top = textY + rect24.top + shift;
				rect.right = textW + rect.left;
				rect.bottom = textH + rect.top;
				if (rect.top < rect24.top)
					rect.top = rect24.top;
				font->DrawTextParagraph(member68, rect, CaptionString().data(), text.size(), captionAlign, foreground,
					background, &rect24, 0);
			}
			else
			{
				font->DrawTextLine(member68, textX + rect24.left + shift, textY + rect24.top + shift, CaptionString().data(),
					text.size(), foreground, background, &rect24, 0);
			}
		}
	}
}

#pragma code_seg()
