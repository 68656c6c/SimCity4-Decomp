// flags: o1
// NEAR MISSES of f50_wm2.cpp (see the comment before each function)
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
#include "cIGZCOM.h"
#include "cCritSecW.h"
#include "cKeyboardW.h"
#include "cMsgListW.h"
#include "cMsgTargetInfoW.h"
#include "cWinHashW.h"
#include "cWinListW.h"
#include "cGZWinMgrBase.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).

// (the message box window object: the interface sits 0xDC into it)
class cIGZMsgBoxW_009DB8A4
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *GetWin();   // slot 3
	virtual void Unused04();
	virtual bool Show(const cIGZString &a, const cIGZString &b, uint32_t c);   // slot 5
};
class cMsgBoxBaseW_009DB8A4
{
public:
	virtual void Unused0_009DB8A4();
	uint8_t pad[0xd8];
};
class cMsgBoxObjW_009DB8A4 : public cMsgBoxBaseW_009DB8A4, public cIGZMsgBoxW_009DB8A4
{
public:
	cMsgBoxObjW_009DB8A4();   // 0x009CDBA5
	uint8_t pad2[0x118 - 0xe0];
};

class cWinHoldW_009DB8A4
{
public:
	cWinHoldW_009DB8A4(const cRZAutoRefCount<cIGZWin> &o);   // 0x004E4BB0
	cIGZWin *p;
};

// (the main window and the cursor manager object, built here)
class cGZMainWinW_009DB8A4
{
public:
	cGZMainWinW_009DB8A4(cIGZWinMgr *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW_009DB8A4
{
public:
	cCursorMgrObjW_009DB8A4();   // 0x00892792
	uint8_t pad[0x44];
};

extern int g_postedCountW_009DB8A4;   // 0x00BAC13C

#pragma code_seg(".text$009DB8A4")
void cGZWinMgrBase::CleanUpWindowReferences(cIGZWin *win)
{
	if (IsWindowValid(capture) && (win == capture || capture->IsWinInParentChain(win)))
		GZReleaseCapture(capture);
	if (IsWindowValid(focus))
	{
		if (win == focus || focus->IsWinInParentChain(win))
		{
			if (win->GetNotificationTarget())
				GZSetFocus(win->GetNotificationTarget());
			else
				GZSetFocus(mainWin);
		}
	}
	else
		GZSetFocus(mainWin);
	if (!IsWindowValid(mouseWin))
		mouseWin = 0;
	else if (win == mouseWin || mouseWin->IsWinInParentChain(win))
		mouseWin = 0;
}
#pragma code_seg()
