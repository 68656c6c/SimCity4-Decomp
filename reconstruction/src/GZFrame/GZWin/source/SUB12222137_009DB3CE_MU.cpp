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
#include "cWinHashW.h"
#include "cWinListW.h"
#include "cGZWinMgrBase.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).


// (the main window and the cursor manager object, built here)
class cGZMainWinW_009DB3CE
{
public:
	cGZMainWinW_009DB3CE(cIGZWinMgr *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW_009DB3CE
{
public:
	cCursorMgrObjW_009DB3CE();   // 0x00892792
	uint8_t pad[0x44];
};

extern int g_postedCountW_009DB3CE;   // 0x00BAC13C

#pragma code_seg(".text$009DB3CE")
bool cGZWinMgrBase::ProcessMouseMessage(cGZMessage &msg)
{
	bool result = false;
	uint32_t type = msg.type;
	cursorX = msg.data1;
	cursorZ = msg.data2;
	mouseButtons = (uint16_t)(msg.data3 >> 16);
	if (capture)
	{
		cRZAutoRefCount<cIGZWin> window(capture);
		if (type == 13)
		{
			window->ScreenToWindowCoordinates(reinterpret_cast<int32_t &>(msg.data1), reinterpret_cast<int32_t &>(msg.data2));
			SetCurrentMouseWin(window);
			result = window->DoMessage(msg);
		}
		else if (window->IsEnabled())
		{
			window->ScreenToWindowCoordinates(reinterpret_cast<int32_t &>(msg.data1), reinterpret_cast<int32_t &>(msg.data2));
			if (type == 7 || type == 8)
			{
				window->PullToFront();
				GZSetFocus(window);
			}
			SetCurrentMouseWin(window);
			result = window->DoMessage(msg);
		}
		else if (mainWin)
		{
			SetCurrentMouseWin(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
	}
	else if (modalWin)
	{
		if (type == 13)
		{
			if (modalWin->IsPointInWindowScreenCoordinates(msg.data1, msg.data2) && modalWin->IsVisible())
				result = modalWin->ProcessCursorMessage(msg);
			else if (hoverFallback && mainWin)
				SetCurrentMouseWin(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
		else
		{
			if (modalWin->IsPointInWindowScreenCoordinates(msg.data1, msg.data2) && modalWin->IsVisible() && modalWin->IsEnabled())
				result = modalWin->ProcessCursorMessage(msg);
			else if (hoverFallback && mainWin)
				SetCurrentMouseWin(mainWin->GetChildWindowFromPoint(msg.data1, msg.data2));
		}
	}
	else if (mainWin)
	{
		result = mainWin->ProcessCursorMessage(msg);
	}
	return result;
}
#pragma code_seg()
