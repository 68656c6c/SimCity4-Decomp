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
#include "cGZWinMgrBase.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// ---- f45: cGZWinMgrBase (Mac symbol name): the window manager base class, cIGZWinMgr at +0 (vtable 0xAE4910).
#pragma code_seg(".text$009DAF53")
bool cGZWinMgrBase::GZWinMsgPost_Mouse(uint32_t a, int32_t x, int32_t z, uint32_t flags)
{
	return GZWinMsgPost(a, flags, (z << 16) | (x & 0xFFFF));
}

#pragma code_seg(".text$009DAF79")
bool cGZWinMgrBase::GZWinMsgPost_Keyboard(uint32_t a, uint32_t b, uint32_t c)
{
	return GZWinMsgPost(a, b, c);
}

#pragma code_seg(".text$009DAF7E")
bool cGZWinMgrBase::SendMessageToTarget(cIGZWin *win, cGZMessage &msg)
{
	if (win && IsWindowValid(win))
		return win->DoMessage(msg);
	return false;
}

#pragma code_seg(".text$009DAFE0")
void cGZWinMgrBase::GetCursorRelativePosition(cIGZWin *win, int32_t &x, int32_t &z)
{
	GetCursorScreenPosition(x, z);
	win->ScreenToWindowCoordinates(x, z);
}

#pragma code_seg(".text$009DB006")
void cGZWinMgrBase::GetCursorScreenPosition(int32_t &x, int32_t &z)
{
	x = cursorX;
	z = cursorZ;
}

#pragma code_seg(".text$009DB021")
cIGZKeyboard *cGZWinMgrBase::GetKeyboard()
{
	return reinterpret_cast<cIGZKeyboard *>(&keyboard);
}

#pragma code_seg(".text$009DB025")
bool cGZWinMgrBase::IsModal()
{
	return modalDepth != 0;
}

#pragma code_seg(".text$009DB031")
int32_t cGZWinMgrBase::GetModalNestCount()
{
	return modalDepth;
}

#pragma code_seg(".text$009DB038")
bool cGZWinMgrBase::EndModal(cIGZWin *win, uint32_t result)
{
	return GZWinMsgPost(15, (uint32_t)win, result);
}

#pragma code_seg(".text$009DB163")
uint32_t cGZWinMgrBase::IncrementBusyCount()
{
	return ++busyCount;
}

#pragma code_seg(".text$009DB37A")
cIGZWin *cGZWinMgrBase::GetMainWindow()
{
	return mainWin.p;
}

#pragma code_seg(".text$009DB38E")
bool cGZWinMgrBase::SendMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3)
{
	if (IsWindowValid(win))
	{
		cGZMessage m;
		m.type = type;
		m.data1 = d1;
		m.data2 = d2;
		m.data3 = d3;
		return win->DoMessage(m);
	}
	return false;
}

#pragma code_seg(".text$009DB663")
cIGZWin *cGZWinMgrBase::GZGetCapture()
{
	return capture.p;
}

#pragma code_seg(".text$009DB800")
cIGZWin *cGZWinMgrBase::GZGetFocus()
{
	return focus.p;
}

#pragma code_seg(".text$009DC24E")
void cGZWinMgrBase::PostMessageToTarget(cIGZWin *win, const cGZMessage &msg)
{
	criticalSection.Lock();
	pending.push_back(cMsgTargetInfoW(win, msg));
	criticalSection.Unlock();
}

#pragma code_seg(".text$009DC286")
void cGZWinMgrBase::PostMessageToTarget(cIGZWin *win, uint32_t type, uint32_t d1, uint32_t d2, uint32_t d3)
{
	criticalSection.Lock();
	cMsgTargetInfoW info;
	info.win = win;
	info.msg.type = type;
	info.msg.data1 = d1;
	info.msg.data2 = d2;
	info.msg.data3 = d3;
	pending.push_back(info);
	criticalSection.Unlock();
}

#pragma code_seg()

