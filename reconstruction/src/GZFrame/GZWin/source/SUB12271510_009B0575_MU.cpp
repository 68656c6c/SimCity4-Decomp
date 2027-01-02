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

class cIGZBtnImage_009B0575;

void RZDrawNineSlice_009B0575(cIGZDrawContext *draw, cIGZBuffer *image, const cRZRect *corner, const cRZRect *dest, int32_t flag);   // 0x008D8800

// (an image buffer: slot 12 gives its area)
class cIGZBtnImage_009B0575 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual uint32_t GetImageWidth_009B0575() = 0;    // slot 9
	virtual uint32_t GetImageHeight_009B0575() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetImageRect_009B0575() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA_009B0575 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009B0575 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// (the tip request a message points to)
struct cTipRequest_009B0575
{
	cTipRequest_009B0575();   // 0x009B035D
	int32_t kind;
	uint32_t flags;
	cIGZString *text;
	cRZRect area;
	uint32_t colors[3];
	uint32_t handle;
};

typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009B0575;

#pragma code_seg(".text$009B0575")
bool cGZWinBtn::btn_paint_bmp()
{
	cRZRect src;
	int32_t width = imageRect.Width();
	int32_t height = imageRect.Height();
	src.left = drawX;
	src.top = imageRect.top;
	src.right = src.left + width;
	src.bottom = src.top + height;
	if ((!(btnFlags & 0x20) || (btnFlags & 4)) && rect24.Width() != imageRect.Width() && style != 4)
	{
		cRZRect corner(0, 0, src.Width() / 3, src.Height() / 3);
		corner.Offset(src.left, src.top);
		RZDrawNineSlice_009B0575(member6C, image, &corner, &rect24, 1);
	}
	else
	{
		int32_t x = drawY + rect24.left;
		int32_t y = drawZ + rect24.top;
		cRZRect dst(x, y, x + width, y + height);
		member6C->Blt(image, src, dst);
	}
	return true;
}
#pragma code_seg()
