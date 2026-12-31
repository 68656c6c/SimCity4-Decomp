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
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZVariant.h"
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
#include "cIGZCOM.h"
#include "cCritSecW.h"
#include "cKeyboardW.h"
#include "cMsgListW.h"
#include "cMsgTargetInfoW.h"
#include "cRZSysBaseW.h"
#include "cWinHashW.h"
#include "cWinListW.h"
#include "cWinRefW.h"

// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).

// (the message box window object: the interface sits 0xDC into it)
class cIGZMsgBoxW
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // slot 3
	virtual void Unused04();
	virtual bool Show(const cIGZString &a, const cIGZString &b, uint32_t c);   // slot 5
};
class cMsgBoxBaseW
{
public:
	virtual void Unused0();
	uint8_t pad[0xd8];
};
class cMsgBoxObjW : public cMsgBoxBaseW, public cIGZMsgBoxW
{
public:
	cMsgBoxObjW();   // 0x009CDBA5
	uint8_t pad2[0x118 - 0xe0];
};

class cWinHoldW
{
public:
	cWinHoldW(const cWinRefW &o);   // 0x004E4BB0
	cIGZWin *p;
};

class cIGZWinMgrB : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow() = 0;   // 3
	virtual bool SetMainWindow(cIGZWin *win) = 0;
	virtual bool GetMainWinAs(uint32_t riid, void **ppvObj) = 0;
	virtual void Plot() = 0;
	virtual bool AppendToPlotStrategy(cIGZWin *win) = 0;
	virtual bool ExecutePlotStrategy() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual bool GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags) = 0;
	virtual bool GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;   // 12
	virtual bool SendMessageToTargetMsg(cIGZWin *win, cGZMessage &msg) = 0;
	virtual void PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;
	virtual void PostMessageToTargetMsg(cIGZWin *win, const cGZMessage &msg) = 0;
	virtual void ProcessPostedMessages() = 0;   // 16
	virtual bool ProcessMouseMessage(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue() = 0;
	virtual bool AddWindowToValidList(cIGZWin *win) = 0;   // 20
	virtual bool RemoveWindowFromValidList(cIGZWin *win) = 0;
	virtual void CleanUpWindowReferences(cIGZWin *win) = 0;
	virtual bool DestroyWindow(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z) = 0;
	virtual bool SetCurrentMouseWin(cIGZWin *win) = 0;
	virtual void *GetCanvas() = 0;   // 27
	virtual cIGZWin *GZGetCapture() = 0;
	virtual bool GZSetCapture(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture(cIGZWin *win) = 0;
	virtual uint32_t GZShowCursor(uint32_t show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus() = 0;   // 36
	virtual cIGZWin *GZSetFocus(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool GZRegisterKeyFilter(cIGZWinMessageFilter *filter) = 0;   // 39
	virtual bool GZUnregisterKeyFilter(cIGZWinMessageFilter *filter) = 0;
	virtual int32_t DoModalWin(cIGZWin *win) = 0;
	virtual bool IsModal() = 0;   // 42
	virtual int32_t GetModalNestCount() = 0;
	virtual int32_t GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e) = 0;   // 44
	virtual bool SetGZMsgBoxCMDID(uint32_t a, uint32_t b, bool c) = 0;
	virtual bool GetGZMsgBoxCMDID(uint32_t &a, uint32_t &b, bool &c) = 0;
	virtual bool DebugIsFocusGadgetVisible() = 0;   // 47
	virtual void DebugSetFocusGadgetVisible(bool v) = 0;
	virtual bool DebugIsCaptureGadgetVisible() = 0;
	virtual void DebugSetCaptureGadgetVisible(bool v) = 0;
	virtual bool DebugIsInvalidateGadgetVisible() = 0;
	virtual void DebugSetInvalidateGadgetVisible(bool v) = 0;
	virtual void DebugDumpWindowList() = 0;   // 53
	virtual bool EndModal(cIGZWin *win, uint32_t code) = 0;   // 54
	virtual void Slot55() = 0;
	virtual bool DestroyWindowAbsolute(cIGZWin *win) = 0;   // 56
	virtual bool Slot57() = 0;
	virtual bool Slot58(cIGZWin *win) = 0;
	virtual uint32_t IncrementBusyCount() = 0;   // 59
	virtual uint32_t DecrementBusyCount() = 0;
	virtual bool RunKeyFilters(cGZMessage *msg) = 0;
	virtual void Slot62() = 0;
	virtual void Slot63() = 0;
};

struct cMsgNodeW
{
	cMsgNodeW *next;
	cMsgNodeW *prev;
	cMsgTargetInfoW info;
};

// (the main window and the cursor manager object, built here)
class cGZMainWinW
{
public:
	cGZMainWinW(cIGZWinMgrB *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW
{
public:
	cCursorMgrObjW();   // 0x00892792
	uint8_t pad[0x44];
};

// (a list of windows as the manager keeps them: a circular chain with a sentinel,
// (the set of valid windows: a hash table keyed by the window pointer)
struct cHashNodeW
{
	cHashNodeW *next;
	cIGZWin *win;
};
struct cHashItW
{
	cHashNodeW *cur;
	bool operator==(const cHashItW &o) const { return cur == o.cur; }
	bool operator!=(const cHashItW &o) const { return !(*this == o); }
};

struct cPostW
{
	uint32_t id;
	cGZMessage msg;
	cPostW &operator=(const cPostW &o);   // 0x009DB646
};

#pragma code_seg(".text$009DB646")
cPostW &cPostW::operator=(const cPostW &o)
{
	id = o.id;
	msg = o.msg;
	return *this;
}


#pragma code_seg()
