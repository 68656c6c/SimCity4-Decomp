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

class cIGZBtnImage_009B14E4;

// (an image buffer: slot 12 gives its area)
class cIGZBtnImage_009B14E4 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual uint32_t GetImageWidth_009B14E4() = 0;    // slot 9
	virtual uint32_t GetImageHeight_009B14E4() = 0;   // slot 10
	virtual void Unused11() = 0;
	virtual const cRZRect *GetImageRect_009B14E4() = 0;   // slot 12
};

template <class T>
class cRZAutoRefCountA_009B14E4 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009B14E4 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// (the tip request a message points to)
struct cTipRequest_009B14E4
{
	cTipRequest_009B14E4();   // 0x009B035D
	int32_t kind;
	uint32_t flags;
	cIGZString *text;
	cRZRect area;
	uint32_t colors[3];
	uint32_t handle;
};

typedef void (__cdecl *TimerFunc)(void *arg);
class cIGZScheduler_009B14E4;

#pragma code_seg(".text$009B14E4")
cIGZString &cGZWinBtn::SetCaption(const cIGZString &text)
{
	cGZWin::SetCaption(text);
	if (text.Strlen())
	{
		SetBtnFlag(4, true);
		update_text_size();
		on_layout(GetW(), GetH());
	}
	else
	{
		SetBtnFlag(4, false);
		on_layout(GetW(), GetH());
	}
}


#pragma code_seg()
