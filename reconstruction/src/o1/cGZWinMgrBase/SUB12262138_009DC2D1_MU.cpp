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
#include "cRZSysBaseW.h"
#include "cWinListW.h"
#include "cWinRefW.h"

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

// the children, with a count of walks in progress: a list replaced while it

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

// (the graphics system and draw buffers make colours: slots 34 and 30)

class cIGZWinSurfaceFactory : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual bool CreateSurface(cIGZWinSurface **surface, int32_t width, int32_t height, uint32_t flags) = 0;   // slot 5
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZWinSurfaceFactory, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase_009DC2D1 (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).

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
	cWinHoldW_009DC2D1(const cWinRefW &o);   // 0x004E4BB0
	cIGZWin *p;
};

class cIGZWinMgrB_009DC2D1 : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow() = 0;   // 3
	virtual bool SetMainWindow_009DC2D1(cIGZWin *win) = 0;
	virtual bool GetMainWinAs_009DC2D1(uint32_t riid, void **ppvObj) = 0;
	virtual void Plot() = 0;
	virtual bool AppendToPlotStrategy_009DC2D1(cIGZWin *win) = 0;
	virtual bool ExecutePlotStrategy_009DC2D1() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual bool GZWinMsgPost_Mouse_009DC2D1(uint32_t a, int32_t x, int32_t z, uint32_t flags) = 0;
	virtual bool GZWinMsgPost_Keyboard_009DC2D1(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool SendMessageToTarget_009DC2D1(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;   // 12
	virtual bool SendMessageToTargetMsg_009DC2D1(cIGZWin *win, cGZMessage &msg) = 0;
	virtual void PostMessageToTarget_009DC2D1(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;
	virtual void PostMessageToTargetMsg_009DC2D1(cIGZWin *win, const cGZMessage &msg) = 0;
	virtual void ProcessPostedMessages() = 0;   // 16
	virtual bool ProcessMouseMessage_009DC2D1(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage_009DC2D1(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue_009DC2D1() = 0;
	virtual bool AddWindowToValidList_009DC2D1(cIGZWin *win) = 0;   // 20
	virtual bool RemoveWindowFromValidList_009DC2D1(cIGZWin *win) = 0;
	virtual void CleanUpWindowReferences_009DC2D1(cIGZWin *win) = 0;
	virtual bool DestroyWindow_009DC2D1(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z) = 0;
	virtual bool SetCurrentMouseWin_009DC2D1(cIGZWin *win) = 0;
	virtual void *GetCanvas_009DC2D1() = 0;   // 27
	virtual cIGZWin *GZGetCapture_009DC2D1() = 0;
	virtual bool GZSetCapture_009DC2D1(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture_009DC2D1(cIGZWin *win) = 0;
	virtual uint32_t GZShowCursor_009DC2D1(uint32_t show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition_009DC2D1(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition_009DC2D1(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition_009DC2D1(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus_009DC2D1() = 0;   // 36
	virtual cIGZWin *GZSetFocus_009DC2D1(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool GZRegisterKeyFilter_009DC2D1(cIGZWinMessageFilter *filter) = 0;   // 39
	virtual bool GZUnregisterKeyFilter_009DC2D1(cIGZWinMessageFilter *filter) = 0;
	virtual int32_t DoModalWin_009DC2D1(cIGZWin *win) = 0;
	virtual bool IsModal_009DC2D1() = 0;   // 42
	virtual int32_t GetModalNestCount_009DC2D1() = 0;
	virtual int32_t GZMsgBox_009DC2D1(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e) = 0;   // 44
	virtual bool SetGZMsgBoxCMDID_009DC2D1(uint32_t a, uint32_t b, bool c) = 0;
	virtual bool GetGZMsgBoxCMDID_009DC2D1(uint32_t &a, uint32_t &b, bool &c) = 0;
	virtual bool DebugIsFocusGadgetVisible_009DC2D1() = 0;   // 47
	virtual void DebugSetFocusGadgetVisible_009DC2D1(bool v) = 0;
	virtual bool DebugIsCaptureGadgetVisible_009DC2D1() = 0;
	virtual void DebugSetCaptureGadgetVisible_009DC2D1(bool v) = 0;
	virtual bool DebugIsInvalidateGadgetVisible_009DC2D1() = 0;
	virtual void DebugSetInvalidateGadgetVisible_009DC2D1(bool v) = 0;
	virtual void DebugDumpWindowList_009DC2D1() = 0;   // 53
	virtual bool EndModal_009DC2D1(cIGZWin *win, uint32_t code) = 0;   // 54
	virtual void Slot55_009DC2D1() = 0;
	virtual bool DestroyWindowAbsolute_009DC2D1(cIGZWin *win) = 0;   // 56
	virtual bool Slot57_009DC2D1() = 0;
	virtual bool Slot58_009DC2D1(cIGZWin *win) = 0;
	virtual uint32_t IncrementBusyCount_009DC2D1() = 0;   // 59
	virtual uint32_t DecrementBusyCount_009DC2D1() = 0;
	virtual bool RunKeyFilters_009DC2D1(cGZMessage *msg) = 0;
	virtual void Slot62() = 0;
	virtual void Slot63() = 0;
};

// (the tick service of the framework: slots 9 and 10 register and unregister a service)
class cIGZTickSvcW_009DC2D1
{
public:
	virtual void S0_009DC2D1(); virtual void S1_009DC2D1(); virtual void S2_009DC2D1(); virtual void S3(); virtual void S4();
	virtual void S5_009DC2D1(); virtual void S6_009DC2D1(); virtual void S7_009DC2D1(); virtual void S8();
	virtual void Register_009DC2D1(cRZSysBaseW *svc);
	virtual void Unregister_009DC2D1(cRZSysBaseW *svc);
};

// (the main window and the cursor manager object, built here)
class cGZMainWinW_009DC2D1
{
public:
	cGZMainWinW_009DC2D1(cIGZWinMgrB_009DC2D1 *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW_009DC2D1
{
public:
	cCursorMgrObjW_009DC2D1();   // 0x00892792
	uint8_t pad[0x44];
};

// (a list of windows as the manager keeps them: a circular chain with a sentinel,
// (the set of valid windows: a hash table keyed by the window pointer)
struct cWinPtrHash_009DC2D1
{
	size_t operator()(cIGZWin *win) const { return reinterpret_cast<size_t>(win) >> 2; }   // as in the lookup 0x009DB9B1
};
struct cFilterListW_009DC2D1
{
	struct Node_009DC2D1
	{
		Node_009DC2D1 *next;
		Node_009DC2D1 *prev;
		cIGZWinMessageFilter *filter;
	};
	Node_009DC2D1 *head;
};

class cGZWinMgrBase_009DC2D1 : public cIGZWinMgrB_009DC2D1, public cRZSysBaseW
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x009DAF24
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tick);
	virtual cIGZWin *GetMainWindow();
	virtual bool GetMainWinAs_009DC2D1(uint32_t riid, void **ppvObj);
	virtual bool GZWinMsgPost_Mouse_009DC2D1(uint32_t a, int32_t x, int32_t z, uint32_t flags);
	virtual bool GZWinMsgPost_Keyboard_009DC2D1(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SendMessageToTarget_009DC2D1(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual bool SendMessageToTargetMsg_009DC2D1(cIGZWin *win, cGZMessage &msg);
	virtual void PostMessageToTarget_009DC2D1(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual void PostMessageToTargetMsg_009DC2D1(cIGZWin *win, const cGZMessage &msg);
	virtual cIGZWin *GZGetCapture_009DC2D1();
	virtual void GetCursorScreenPosition_009DC2D1(int32_t &x, int32_t &z);
	virtual void GetCursorRelativePosition_009DC2D1(cIGZWin *win, int32_t &x, int32_t &z);
	virtual cIGZWin *GZGetFocus_009DC2D1();
	virtual cIGZKeyboard *GetKeyboard();
	virtual bool IsModal_009DC2D1();
	virtual int32_t GetModalNestCount_009DC2D1();
	virtual bool EndModal_009DC2D1(cIGZWin *win, uint32_t code);
	virtual bool DestroyWindowAbsolute_009DC2D1(cIGZWin *win);
	virtual bool Slot57_009DC2D1();
	virtual void ProcessPostedMessages();
	virtual bool IsWindowValid(cIGZWin *win);
	virtual bool RemoveWindowFromValidList_009DC2D1(cIGZWin *win);
	virtual void Slot55_009DC2D1();
	virtual bool DestroyWindow_009DC2D1(cIGZWin *win);
	virtual bool Slot58_009DC2D1(cIGZWin *win);
	virtual void Plot();
	virtual bool ExecutePlotStrategy_009DC2D1();
	virtual bool RunKeyFilters_009DC2D1(cGZMessage *msg);
	virtual uint32_t IncrementBusyCount_009DC2D1();
	virtual uint32_t DecrementBusyCount_009DC2D1();
	virtual bool ProcessMouseMessage_009DC2D1(cGZMessage &msg);
	virtual bool ProcessKeyboardMessage_009DC2D1(cGZMessage &msg);
	virtual bool GZSetCapture_009DC2D1(cIGZWin *win);
	virtual bool GZReleaseCapture_009DC2D1(cIGZWin *win);
	virtual void CleanUpWindowReferences_009DC2D1(cIGZWin *win);
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z);
	virtual int32_t GZMsgBox_009DC2D1(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e);
	virtual uint32_t GZShowCursor_009DC2D1(uint32_t show);
	virtual bool SetCurrentMouseWin_009DC2D1(cIGZWin *win);
	virtual cIGZWin *GZSetFocus_009DC2D1(cIGZWin *win);

	uint8_t pad08[0x18];
	std::list<cMsgTargetInfoW> pending;   // +0x20
	cRZCriticalSection criticalSection;   // +0x24
	bool inited;             // +0x2C
	uint8_t pad2d[3];
	cWinRefW capture;        // +0x30
	cWinRefW focus;          // +0x34
	cWinRefW modalWin;       // +0x38
	cWinRefW mouseWin;       // +0x3C
	cWinRefW mainWin;        // +0x40
	std::hash_set<cIGZWin *, cWinPtrHash_009DC2D1> validSet;   // +0x44
	cIGZTickSvcW_009DC2D1 *tickSvc;   // +0x58
	cKeyboardW keyboard;     // +0x5C
	uint8_t pad60[0x164 - 0x60];
	cIGZCursorManager *cursorMgr;   // +0x164
	int32_t cursorX, cursorZ;   // +0x168
	uint8_t pad170[0x178 - 0x170];
	uint32_t mouseButtons;   // +0x178
	uint32_t modalDepth;     // +0x17C
	bool plotEnabled;        // +0x180
	uint8_t pad181[3];
	cWinListW plotList;      // +0x184
	bool plotting;           // +0x188
	uint8_t pad189[3];
	int32_t busyCount;       // +0x18C
	cWinListW condemned;     // +0x190
	uint8_t pad194[0x1a4 - 0x194];
	cFilterListW_009DC2D1 keyFilters;   // +0x1A4
	bool captureAnyway;      // +0x1A8
	bool hoverFallback;      // +0x1A9
};

// Messages still to deliver in this round (0x00BAC13C). Only this function refers to that address in the whole
// executable, so it is a static of this file.
static int sPostedMessageCount = 0;

#pragma code_seg(".text$009DC2D1")
void cGZWinMgrBase_009DC2D1::ProcessPostedMessages()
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
			IncrementBusyCount_009DC2D1();
			for (std::hash_set<cIGZWin *, cWinPtrHash_009DC2D1>::iterator it = validSet.begin(); it != validSet.end(); ++it)
				(*it)->DoMessage(info.msg);
			DecrementBusyCount_009DC2D1();
		}
	}
}
#pragma code_seg()
// @place 009DBC2D ??E?$_Ht_iterator@PAVcIGZWin@@U?$_Const_traits@PAVcIGZWin@@@_STL@@PAV1@UcWinPtrHash_009DC2D1@@U?$_Identity@PAVcIGZWin@@@3@U?$equal_to@PAVcIGZWin@@@3@V?$allocator@PAVcIGZWin@@@3@@_STL@@QAEAAU01@XZ
