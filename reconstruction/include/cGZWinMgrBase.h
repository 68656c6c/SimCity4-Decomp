#ifndef SC4_CGZWINMGRBASE_H
#define SC4_CGZWINMGRBASE_H
// cGZWinMgrBase (Mac name; constructor 0x009DC5E8, destructor 0x009DC172): the window manager without what belongs to the operating system.
// cIGZWinMgr at +0 (vtable 0x00AE4910), cRZSystemService at +4 (0x00AE48D8, its cRZUnknown at +8 with 0x00AE48C0). Slots 54 to 63 are not in
// cIGZWinMgr; names of 54 to 62: work/gx/classtables/fnslots.tsv. Those of the members are ours.
// cRZAutoRefCount<cIGZWin>: copy 0x004E4BB0, from a pointer 0x004F20C0, assignment 0x005447B0 are functions the program calls.
#include <hash_set>
#include <list>
#include <map>
#include "cGZMessage.h"
#include "cIGZWin.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZWinMgr.h"
#include "cKeyboardW.h"
#include "cMsgTargetInfoW.h"
#include "cRZAutoRefCount.h"
#include "cRZCriticalSection.h"
#include "cRZSystemService.h"
#include "cWinListW.h"

class cIGZCursorManager;
class cIGZFramework;

struct cWinPtrHash
{
	size_t operator()(cIGZWin *win) const { return reinterpret_cast<size_t>(win) >> 2; }   // as in the lookup 0x009DB9B1
};

class cGZWinMgrBase : public cIGZWinMgr, public cRZSystemService
{
public:
	// slots 54 and up: not in cIGZWinMgr
	virtual bool EndModal(cIGZWin *win, uint32_t result);   // 54, 0x009DB038
	virtual void InvalidateAllWindows();   // 0x009DC47B
	virtual bool DestroyWindowAbsolute(cIGZWin *win);   // 56, 0x009DB0FD
	virtual bool DestroyCondemnedWindows();   // 0x009DBA4F
	virtual bool IsWindowOrParentInCondemnedList(cIGZWin *win);   // 58, 0x009DBAA4
	virtual uint32_t IncrementBusyCount();   // 59, 0x009DB163
	virtual uint32_t DecrementBusyCount();   // 0x009DB16E
	virtual bool RunKeyFilters(cGZMessage &msg);   // 61, 0x009DBA20
	virtual void AddDeferredEndModal(cIGZWin *win, uint32_t result);   // 62, 0x009DC56D, not written yet
	virtual void Slot63() = 0;   // pure in the program too

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x009DAF24
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();   // 0x009DB1BC
	virtual bool Shutdown();   // 0x009DB279
	virtual bool OnTick(uint32_t tick);   // 0x009DAF46
	virtual cIGZWin *GetMainWindow();   // 0x009DB37A
	virtual bool GetMainWinAs(uint32_t riid, void **ppvObj);   // 0x009DB37E
	virtual bool GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags);   // 0x009DAF53
	virtual bool GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c);   // 0x009DAF79
	virtual bool SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);   // 0x009DB38E
	virtual bool SendMessageToTarget(cIGZWin *win, cGZMessage &msg);   // 0x009DAF7E
	virtual void PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3);   // 0x009DC286
	virtual void PostMessageToTarget(cIGZWin *win, const cGZMessage &msg);   // 0x009DC24E
	virtual cIGZWin *GZGetCapture();   // 0x009DB663
	virtual void GetCursorScreenPosition(int32_t &x, int32_t &z);   // 0x009DB006
	virtual void GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z);   // 0x009DAFE0
	virtual cIGZWin *GZGetFocus();   // 0x009DB800
	virtual cIGZKeyboard *GetKeyboard();   // 0x009DB021
	virtual bool IsModal();   // 0x009DB025
	virtual int32_t GetModalNestCount();   // 0x009DB031
	virtual void ProcessPostedMessages();   // 0x009DC2D1
	virtual bool AppendToPlotStrategy(cIGZWin *win);   // while plotting, 0x009DC225
	virtual bool IsWindowValid(cIGZWin *win);   // 0x009DC087
	virtual bool AddWindowToValidList(cIGZWin *win);   // 0x009DC586
	virtual bool RemoveWindowFromValidList(cIGZWin *win);   // 0x009DC451
	virtual bool DestroyWindow(cIGZWin *win);   // 0x009DC4AC
	virtual void Plot();   // 0x009DB9E3
	virtual bool ExecutePlotStrategy();   // 0x009DBD68
	virtual bool ProcessMouseMessage(cGZMessage &msg);   // 0x009DB3CE
	virtual bool ProcessKeyboardMessage(cGZMessage &msg);   // 0x009DB553
	virtual bool GZSetCapture(cIGZWin *win);   // 0x009DB667
	virtual bool GZReleaseCapture(cIGZWin *win);   // 0x009DB6F3
	virtual void CleanUpWindowReferences(cIGZWin *win);   // 0x009DB8A4
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t z);   // 0x009DB957
	virtual int32_t GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e);   // 0x009DB04A
	virtual uint32_t GZShowCursor(bool show);   // 0x009DB72D
	virtual bool SetCurrentMouseWin(cIGZWin *win);   // 0x009DB756
	virtual cIGZWin *GZSetFocus(cIGZWin *win);   // 0x009DB804

	virtual void GZRegisterKeyFilter(cIGZWinMessageFilter *filter);   // 0x009DC3E1
	virtual void GZUnregisterKeyFilter(cIGZWinMessageFilter *filter);   // 0x009DBBB9

	std::list<cMsgTargetInfoW> pending;       // +0x20
	cRZCriticalSection criticalSection;   // +0x24
	bool inited;             // +0x2C
	uint8_t pad2d[3];
	cRZAutoRefCount<cIGZWin> capture;        // +0x30
	cRZAutoRefCount<cIGZWin> focus;          // +0x34
	cRZAutoRefCount<cIGZWin> modalWin;       // +0x38
	cRZAutoRefCount<cIGZWin> mouseWin;       // +0x3C
	cRZAutoRefCount<cIGZWin> mainWin;        // +0x40
	std::hash_set<cIGZWin *, cWinPtrHash> validSet;      // +0x44, the valid windows
	cIGZFramework *framework;   // +0x58, 0x008793EC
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
	uint32_t nextWinId;      // +0x194
	std::map<cIGZWin *, uint32_t> deferredEndModal;   // +0x198, the results by window: AddDeferredEndModal
	std::list<cRZAutoRefCount<cIGZWinMessageFilter> > keyFilters;   // +0x1A4
	bool captureAnyway;      // +0x1A8
	bool hoverFallback;      // +0x1A9
};

#endif
