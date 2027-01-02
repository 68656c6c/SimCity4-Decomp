// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <hash_set>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZCriticalSection.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZVariant.h"
#include "cGZMessage.h"
#include "models/RZSysServPtr.h"
#include "cIGZBuffer.h"
#include "cIGZCOM.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZCursor.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZWinMgr.h"
#include "cKeyboardW.h"
#include "cMsgTargetInfoW.h"
#include "cWinListW.h"
#include "cGZWinMgrBase.h"

// (a packed colour, opaque white unless set)
struct cRZColor32
{
	cRZColor32() : value(0xFFFFFFFF) {}
	operator uint32_t() const { return value; }
	cRZColor32 &operator=(uint32_t v) { value = v; return *this; }
	uint32_t value;
};

class cIGZKeyboard;

typedef bool (*EnumChildrenCallback)(cIGZWin *parent, uint32_t id, void *object, void *context);
typedef bool (*SortChildrenCallback)(cIGZWin *a, cIGZWin *b, void *context);
typedef bool (*EnumParamsCallback)(cIGZWin *win, uint32_t key, cIGZVariant *value, void *context);

struct cGZPixelFormat
{
	cGZPixelFormat(int32_t type);   // 0x0044A490
	cGZPixelFormat(const cGZPixelFormat &other);
	int32_t type;
	uint32_t bitsPerPixel;
};

// (a drawing target at +0x64)
class cIGZWinSurface : public cIGZUnknown
{
public:
	virtual bool Create(int32_t width, int32_t height, cGZPixelFormat format) = 0;   // slot 3
	virtual void Reset() = 0;                      // slot 4
	virtual void Unused05() = 0;
	virtual bool Lock(uint32_t flags) = 0;     // slot 6
	virtual void Unlock(uint32_t flags) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void SetEffect(void *effect) = 0;     // slot 23
	virtual bool IsValid() = 0;                    // slot 24
	virtual bool Plot(int32_t a, int32_t b) = 0;   // slot 25
	virtual void Unused26() = 0;
	virtual void ClearEffect() = 0;                // slot 27
};

class cIGZWinSurfaceFactory : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual bool CreateSurface(cIGZWinSurface **surface, int32_t width, int32_t height, uint32_t flags) = 0;   // slot 5
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZWinSurfaceFactory, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).

// (the message box window object: the interface sits 0xDC into it)
class cIGZMsgBoxW_009DC2D1
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // slot 3
	virtual void Unused04();
	virtual bool Show(const cIGZString &a, const cIGZString &b, uint32_t c);   // slot 5
};
class cMsgBoxBaseW_009DC2D1
{
public:
	virtual void Unused0_009DC2D1();
	uint8_t pad[0xd8];
};
class cMsgBoxObjW_009DC2D1 : public cMsgBoxBaseW_009DC2D1, public cIGZMsgBoxW_009DC2D1
{
public:
	cMsgBoxObjW_009DC2D1();   // 0x009CDBA5
	uint8_t pad2[0x118 - 0xe0];
};

class cWinHoldW_009DC2D1
{
public:
	cWinHoldW_009DC2D1(const cRZAutoRefCount<cIGZWin> &o);   // 0x004E4BB0
	cIGZWin *p;
};

// (the main window and the cursor manager object, built here)
class cGZMainWinW_009DC2D1
{
public:
	cGZMainWinW_009DC2D1(cIGZWinMgr *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW_009DC2D1
{
public:
	cCursorMgrObjW_009DC2D1();   // 0x00892792
	uint8_t pad[0x44];
};

// Messages still to deliver in this round (0x00BAC13C). Only this function refers to that address in the whole
// executable, so it is a static of this file.
static int sPostedMessageCount = 0;

#pragma code_seg(".text$009DC2D1")
void cGZWinMgrBase::ProcessPostedMessages()
{
	cMsgTargetInfoW info;
	if (sPostedMessageCount <= 0)
	{
		criticalSection.Lock();
		if (pending.empty())
			sPostedMessageCount = 0;
		else
			sPostedMessageCount = pending.size();
		criticalSection.Unlock();
	}
	while (sPostedMessageCount-- > 0)
	{
		criticalSection.Lock();
		info = pending.front();
		pending.pop_front();
		criticalSection.Unlock();
		if (IsWindowValid(info.win))
		{
			info.win->DoMessage(info.msg);
		}
		else if (info.win == 0)
		{
			IncrementBusyCount();
			for (std::hash_set<cIGZWin *, cWinPtrHash>::iterator it = validSet.begin(); it != validSet.end(); ++it)
				(*it)->DoMessage(info.msg);
			DecrementBusyCount();
		}
	}
}
#pragma code_seg()
// @place 009DBC2D ??E?$_Ht_iterator@PAVcIGZWin@@U?$_Const_traits@PAVcIGZWin@@@_STL@@PAV1@UcWinPtrHash@@U?$_Identity@PAVcIGZWin@@@3@U?$equal_to@PAVcIGZWin@@@3@V?$allocator@PAVcIGZWin@@@3@@_STL@@QAEAAU01@XZ
