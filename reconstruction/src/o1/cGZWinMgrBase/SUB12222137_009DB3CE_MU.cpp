// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
#include "cCritSecW.h"
#include "cKeyboardW.h"
#include "cMsgListW.h"
#include "cMsgTargetInfoW.h"
#include "cRZSysBaseW.h"
#include "cWinHashW.h"
#include "cWinListW.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

// ---- f45: cGZWinMgrBase_009DB3CE (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).
// auto-reference with out-of-line members (copy 0x4E4BB0, from-pointer 0x4F20C0, assign 0x5447B0)
class cWinRefW_009DB3CE
{
public:
	cWinRefW_009DB3CE() : p(0) {}
	cWinRefW_009DB3CE(cIGZWin *q);   // 0x004F20C0
	// 0x004E4BB0. codegen-only: the body is visible (written from the code there, not byte-verified), plain
	// declaration tested (0.352): cl still calls it but then keeps the copied pointer in a register
	cWinRefW_009DB3CE(const cWinRefW_009DB3CE &o) : p(o.p)
	{
		if (p)
			p->AddRef();
	}
	cWinRefW_009DB3CE &operator=(cIGZWin *q);   // 0x005447B0
	operator cIGZWin *() const { return p; }
	cIGZWin *operator->() const { return p; }
	~cWinRefW_009DB3CE()
	{
		if (p)
			p->Release();
	}
	cIGZWin *p;
};

class cIGZWinMgrB_009DB3CE : public cIGZUnknown
{
public:
	virtual cIGZWin *GetMainWindow() = 0;   // 3
	virtual bool SetMainWindow_009DB3CE(cIGZWin *win) = 0;
	virtual bool GetMainWinAs_009DB3CE(uint32_t riid, void **ppvObj) = 0;
	virtual void Plot() = 0;
	virtual bool AppendToPlotStrategy_009DB3CE(cIGZWin *win) = 0;
	virtual bool ExecutePlotStrategy_009DB3CE() = 0;
	virtual bool GZWinMsgPost(uint32_t a, uint32_t b, uint32_t c) = 0;   // 9
	virtual bool GZWinMsgPost_Mouse_009DB3CE(uint32_t a, int32_t x, int32_t z, uint32_t flags) = 0;
	virtual bool GZWinMsgPost_Keyboard_009DB3CE(uint32_t a, uint32_t b, uint32_t c) = 0;
	virtual bool SendMessageToTarget_009DB3CE(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;   // 12
	virtual bool SendMessageToTargetMsg_009DB3CE(cIGZWin *win, cGZMessage &msg) = 0;
	virtual void PostMessageToTarget_009DB3CE(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3) = 0;
	virtual void PostMessageToTargetMsg_009DB3CE(cIGZWin *win, const cGZMessage &msg) = 0;
	virtual void ProcessPostedMessages_009DB3CE() = 0;   // 16
	virtual bool ProcessMouseMessage(cGZMessage &msg) = 0;
	virtual bool ProcessKeyboardMessage_009DB3CE(cGZMessage &msg) = 0;
	virtual bool FlushInputMessageQueue_009DB3CE() = 0;
	virtual bool AddWindowToValidList_009DB3CE(cIGZWin *win) = 0;   // 20
	virtual bool RemoveWindowFromValidList_009DB3CE(cIGZWin *win) = 0;
	virtual void CleanUpWindowReferences_009DB3CE(cIGZWin *win) = 0;
	virtual bool DestroyWindow_009DB3CE(cIGZWin *win) = 0;
	virtual bool IsWindowValid(cIGZWin *win) = 0;   // 24
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z) = 0;
	virtual bool SetCurrentMouseWin_009DB3CE(cIGZWin *win) = 0;
	virtual void *GetCanvas_009DB3CE() = 0;   // 27
	virtual cIGZWin *GZGetCapture_009DB3CE() = 0;
	virtual bool GZSetCapture_009DB3CE(cIGZWin *win) = 0;
	virtual bool GZReleaseCapture_009DB3CE(cIGZWin *win) = 0;
	virtual uint32_t GZShowCursor_009DB3CE(uint32_t show) = 0;   // 31
	virtual cIGZCursorManager *GetCursorManager() = 0;
	virtual void GetCursorScreenPosition_009DB3CE(int32_t &x, int32_t &z) = 0;
	virtual void GetCursorRelativePosition_009DB3CE(cIGZWin *win, int32_t &x, int32_t &z) = 0;
	virtual bool SetCursorPosition_009DB3CE(int32_t x, int32_t z) = 0;
	virtual cIGZWin *GZGetFocus_009DB3CE() = 0;   // 36
	virtual cIGZWin *GZSetFocus_009DB3CE(cIGZWin *win) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool GZRegisterKeyFilter_009DB3CE(cIGZWinMessageFilter *filter) = 0;   // 39
	virtual bool GZUnregisterKeyFilter_009DB3CE(cIGZWinMessageFilter *filter) = 0;
	virtual int32_t DoModalWin_009DB3CE(cIGZWin *win) = 0;
	virtual bool IsModal_009DB3CE() = 0;   // 42
	virtual int32_t GetModalNestCount_009DB3CE() = 0;
	virtual int32_t GZMsgBox_009DB3CE(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e) = 0;   // 44
	virtual bool SetGZMsgBoxCMDID_009DB3CE(uint32_t a, uint32_t b, bool c) = 0;
	virtual bool GetGZMsgBoxCMDID_009DB3CE(uint32_t &a, uint32_t &b, bool &c) = 0;
	virtual bool DebugIsFocusGadgetVisible_009DB3CE() = 0;   // 47
	virtual void DebugSetFocusGadgetVisible_009DB3CE(bool v) = 0;
	virtual bool DebugIsCaptureGadgetVisible_009DB3CE() = 0;
	virtual void DebugSetCaptureGadgetVisible_009DB3CE(bool v) = 0;
	virtual bool DebugIsInvalidateGadgetVisible_009DB3CE() = 0;
	virtual void DebugSetInvalidateGadgetVisible_009DB3CE(bool v) = 0;
	virtual void DebugDumpWindowList_009DB3CE() = 0;   // 53
	virtual bool EndModal_009DB3CE(cIGZWin *win, uint32_t code) = 0;   // 54
	virtual void Slot55_009DB3CE() = 0;
	virtual bool DestroyWindowAbsolute_009DB3CE(cIGZWin *win) = 0;   // 56
	virtual bool Slot57_009DB3CE() = 0;
	virtual bool Slot58_009DB3CE(cIGZWin *win) = 0;
	virtual uint32_t IncrementBusyCount_009DB3CE() = 0;   // 59
	virtual uint32_t DecrementBusyCount_009DB3CE() = 0;
	virtual bool RunKeyFilters_009DB3CE(cGZMessage *msg) = 0;
	virtual void Slot62() = 0;
	virtual void Slot63() = 0;
};

struct cMsgNodeW_009DB3CE
{
	cMsgNodeW_009DB3CE *next;
	cMsgNodeW_009DB3CE *prev;
	cMsgTargetInfoW info;
};

// (the tick service of the framework: slots 9 and 10 register and unregister a service)
class cIGZTickSvcW_009DB3CE
{
public:
	virtual void S0_009DB3CE(); virtual void S1_009DB3CE(); virtual void S2_009DB3CE(); virtual void S3(); virtual void S4();
	virtual void S5_009DB3CE(); virtual void S6_009DB3CE(); virtual void S7_009DB3CE(); virtual void S8();
	virtual void Register_009DB3CE(cRZSysBaseW *svc);
	virtual void Unregister_009DB3CE(cRZSysBaseW *svc);
};
cIGZTickSvcW_009DB3CE *GetTickSvcW_009DB3CE();   // 0x008793EC

// (the main window and the cursor manager object, built here)
class cGZMainWinW_009DB3CE
{
public:
	cGZMainWinW_009DB3CE(cIGZWinMgrB_009DB3CE *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW_009DB3CE
{
public:
	cCursorMgrObjW_009DB3CE();   // 0x00892792
	uint8_t pad[0x44];
};

// (a list of windows as the manager keeps them: a circular chain with a sentinel,
// (the set of valid windows: a hash table keyed by the window pointer)
struct cHashNodeW_009DB3CE
{
	cHashNodeW_009DB3CE *next;
	cIGZWin *win;
};
struct cHashItW_009DB3CE
{
	cHashNodeW_009DB3CE *cur;
	bool operator==(const cHashItW_009DB3CE &o) const { return cur == o.cur; }
	bool operator!=(const cHashItW_009DB3CE &o) const { return !(*this == o); }
};
struct cFilterListW_009DB3CE
{
	struct Node_009DB3CE
	{
		Node_009DB3CE *next;
		Node_009DB3CE *prev;
		cIGZWinMessageFilter *filter;
	};
	Node_009DB3CE *head;
};

class cGZWinMgrBase_009DB3CE : public cIGZWinMgrB_009DB3CE, public cRZSysBaseW
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x009DAF24
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tick);
	virtual cIGZWin *GetMainWindow();
	virtual bool GetMainWinAs_009DB3CE(uint32_t riid, void **ppvObj);
	virtual bool GZWinMsgPost_Mouse_009DB3CE(uint32_t a, int32_t x, int32_t z, uint32_t flags);
	virtual bool GZWinMsgPost_Keyboard_009DB3CE(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SendMessageToTarget_009DB3CE(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual bool SendMessageToTargetMsg_009DB3CE(cIGZWin *win, cGZMessage &msg);
	virtual void PostMessageToTarget_009DB3CE(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);
	virtual void PostMessageToTargetMsg_009DB3CE(cIGZWin *win, const cGZMessage &msg);
	virtual cIGZWin *GZGetCapture_009DB3CE();
	virtual void GetCursorScreenPosition_009DB3CE(int32_t &x, int32_t &z);
	virtual void GetCursorRelativePosition_009DB3CE(cIGZWin *win, int32_t &x, int32_t &z);
	virtual cIGZWin *GZGetFocus_009DB3CE();
	virtual cIGZKeyboard *GetKeyboard();
	virtual bool IsModal_009DB3CE();
	virtual int32_t GetModalNestCount_009DB3CE();
	virtual bool EndModal_009DB3CE(cIGZWin *win, uint32_t code);
	virtual bool DestroyWindowAbsolute_009DB3CE(cIGZWin *win);
	virtual bool Slot57_009DB3CE();
	virtual void ProcessPostedMessages_009DB3CE();
	virtual bool IsWindowValid(cIGZWin *win);
	virtual bool RemoveWindowFromValidList_009DB3CE(cIGZWin *win);
	virtual void Slot55_009DB3CE();
	virtual bool DestroyWindow_009DB3CE(cIGZWin *win);
	virtual bool Slot58_009DB3CE(cIGZWin *win);
	virtual void Plot();
	virtual bool ExecutePlotStrategy_009DB3CE();
	virtual bool RunKeyFilters_009DB3CE(cGZMessage *msg);
	virtual uint32_t IncrementBusyCount_009DB3CE();
	virtual uint32_t DecrementBusyCount_009DB3CE();
	virtual bool ProcessMouseMessage(cGZMessage &msg);
	virtual bool ProcessKeyboardMessage_009DB3CE(cGZMessage &msg);
	virtual bool GZSetCapture_009DB3CE(cIGZWin *win);
	virtual bool GZReleaseCapture_009DB3CE(cIGZWin *win);
	virtual void CleanUpWindowReferences_009DB3CE(cIGZWin *win);
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z);
	virtual int32_t GZMsgBox_009DB3CE(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e);
	virtual uint32_t GZShowCursor_009DB3CE(uint32_t show);
	virtual bool SetCurrentMouseWin_009DB3CE(cIGZWin *win);
	virtual cIGZWin *GZSetFocus_009DB3CE(cIGZWin *win);

	uint8_t pad08[0x18];
	cMsgListW pending;       // +0x20
	cCritSecW crit;          // +0x24 (holds its own vptr)
	uint8_t pad28[4];
	bool inited;             // +0x2C
	uint8_t pad2d[3];
	cWinRefW_009DB3CE capture;        // +0x30
	cWinRefW_009DB3CE focus;          // +0x34
	cWinRefW_009DB3CE modalWin;       // +0x38
	cWinRefW_009DB3CE mouseWin;       // +0x3C
	cWinRefW_009DB3CE mainWin;        // +0x40
	cWinHashW validSet;      // +0x44
	cIGZTickSvcW_009DB3CE *tickSvc;   // +0x58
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
	cFilterListW_009DB3CE keyFilters;   // +0x1A4
	bool captureAnyway;      // +0x1A8
	bool hoverFallback;      // +0x1A9
};

// (the key-message prefilter: offers a message to a window and then its parents)
extern int g_postedCountW_009DB3CE;   // 0x00BAC13C

#pragma code_seg(".text$009DB3CE")
bool cGZWinMgrBase_009DB3CE::ProcessMouseMessage(cGZMessage &msg)
{
	bool result = false;
	uint32_t type = msg.type;
	cursorX = msg.data1;
	cursorZ = msg.data2;
	mouseButtons = (uint16_t)(msg.data3 >> 16);
	if (capture)
	{
		cWinRefW_009DB3CE window(capture);
		if (type == 13)
		{
			window->ScreenToWindowCoordinates(reinterpret_cast<int32_t &>(msg.data1), reinterpret_cast<int32_t &>(msg.data2));
			SetCurrentMouseWin_009DB3CE(window);
			result = window->DoMessage(msg);
		}
		else if (window->IsEnabled())
		{
			window->ScreenToWindowCoordinates(reinterpret_cast<int32_t &>(msg.data1), reinterpret_cast<int32_t &>(msg.data2));
			if (type == 7 || type == 8)
			{
				window->PullToFront();
				GZSetFocus_009DB3CE(window);
			}
			SetCurrentMouseWin_009DB3CE(window);
			result = window->DoMessage(msg);
		}
		else if (mainWin)
		{
			SetCurrentMouseWin_009DB3CE(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
	}
	else if (modalWin)
	{
		if (type == 13)
		{
			if (modalWin->IsPointInWindowScreenCoordinates(msg.data1, msg.data2) && modalWin->IsVisible())
				result = modalWin->ProcessCursorMessage(msg);
			else if (hoverFallback && mainWin)
				SetCurrentMouseWin_009DB3CE(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
		else
		{
			if (modalWin->IsPointInWindowScreenCoordinates(msg.data1, msg.data2) && modalWin->IsVisible() && modalWin->IsEnabled())
				result = modalWin->ProcessCursorMessage(msg);
			else if (hoverFallback && mainWin)
				SetCurrentMouseWin_009DB3CE(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
	}
	else if (mainWin)
	{
		result = mainWin->ProcessCursorMessage(msg);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
