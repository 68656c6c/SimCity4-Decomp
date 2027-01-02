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
#include "cIGZCOM.h"
#include "cIGZFramework.h"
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

cIGZCOM *GZCOM();   // 0x0090DDF1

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
	cWinHoldW(const cRZAutoRefCount<cIGZWin> &o);   // 0x004E4BB0
	cIGZWin *p;
};

cIGZFramework *RZGetFramework();   // 0x008793EC

// (the main window and the cursor manager object, built here)
class cGZMainWinW
{
public:
	cGZMainWinW(cIGZWinMgr *mgr, void *keyboard);   // 0x0099DA5A
	uint8_t pad[0xd8];
};
class cCursorMgrObjW
{
public:
	cCursorMgrObjW();   // 0x00892792
	uint8_t pad[0x44];
};

// (the key-message prefilter: offers a message to a window and then its parents)
#pragma code_seg(".text$009DAFA4")
static bool ProcessKeyboardMessagePrefilter(cIGZWin *win, cGZMessage *msg)
{
	if (win)
		return win->DoMessage(*msg) || ProcessKeyboardMessagePrefilter(win->GetParentWin(), msg);
	return false;
}

#pragma code_seg(".text$009DB0FD")
bool cGZWinMgrBase::DestroyWindowAbsolute(cIGZWin *win)
{
	bool valid = IsWindowValid(win);
	cIGZWin *parent = 0;
	CleanUpWindowReferences(win);
	if (valid)
		parent = win->GetParentWin();
	if (IsWindowValid(parent))
		return parent->ChildDeleteAbsolute(win);
	if (valid)
	{
		win->AddRef();
		win->Shutdown();
		win->Release();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DB16E")
uint32_t cGZWinMgrBase::DecrementBusyCount()
{
	if (busyCount <= 0)
	{
		busyCount = 0;
		return 0;
	}
	if (--busyCount == 0)
		DestroyCondemnedWindows();
	return busyCount;
}

#pragma code_seg(".text$009DB37E")
bool cGZWinMgrBase::GetMainWinAs(uint32_t riid, void **ppvObj)
{
	cIGZWin *w = mainWin;
	if (w)
		return w->QueryInterface(riid, ppvObj);
	return false;
}

#pragma code_seg(".text$009DB553")
bool cGZWinMgrBase::ProcessKeyboardMessage(cGZMessage &msg)
{
	if (msg.type == 5)
		keyboard.ProcessKeyDown(msg.data1);
	else if (msg.type == 6)
		keyboard.ProcessKeyUp(msg.data1);
	cIGZWin *w;
	cIGZWin *f = focus;
	if (f && f->IsEnabled())
		w = focus;
	else
	{
		cIGZWin *mw = mainWin;
		if (mw && mw->IsEnabled())
			w = mainWin;
		else
			return false;
	}
	if (w)
	{
		cGZMessage m;
		m.type = 0x1a;
		m.data1 = (uint32_t)w;
		m.data2 = msg.type;
		m.data3 = (uint32_t)&msg;
		if (RunKeyFilters(m) || ProcessKeyboardMessagePrefilter(w, &m) || w->DoMessage(msg))
			return true;
		m.type = 0x1b;
		do
		{
			if (w->DoMessage(m))
				return true;
		} while (w != modalWin && (w = w->GetParentWin()) != 0);
		if (RunKeyFilters(m))
			return true;
	}
	return false;
}

#pragma code_seg(".text$009DB6F3")
bool cGZWinMgrBase::GZReleaseCapture(cIGZWin *win)
{
	if (win != capture)
		return false;
	GZSetCapture(0);
	GZWinMsgPost_Mouse(13, cursorX, cursorZ, mouseButtons);
	return true;
}


#pragma code_seg(".text$009DB72D")
uint32_t cGZWinMgrBase::GZShowCursor(bool show)
{
	cGraphicSystemPtr gs;
	return ((cIGZGraphicSystem *)gs)->ShowCursor(show);
}

#pragma code_seg(".text$009DB756")
bool cGZWinMgrBase::SetCurrentMouseWin(cIGZWin *win)
{
	if (mouseWin.p != win)
	{
		cRZAutoRefCount<cIGZWin> keep(win);
		cGZMessage m;
		m.type = 0;
		m.data1 = 0;
		m.data2 = 0;
		m.data3 = 0;
		if (!IsWindowValid(mouseWin))
			mouseWin = 0;
		if (!IsWindowValid(win))
			win = 0;
		cIGZWin *cur = mouseWin.p;
		if (cur)
		{
			m.type = 0x14;
			m.data1 = (uint32_t)win;
			cur->DoMessage(m);
		}
		if (win)
		{
			m.data1 = (uint32_t)mouseWin.p;
			m.type = 0x13;
			win->DoMessage(m);
		}
		mouseWin = win;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DB804")
cIGZWin *cGZWinMgrBase::GZSetFocus(cIGZWin *win)
{
	if (win != focus.p && IsWindowValid(win))
	{
		cRZAutoRefCount<cIGZWin> keep(win);
		if (!win || win->GetFlag(0x8000))
		{
			cRZAutoRefCount<cIGZWin> old(focus);
			if (old.p)
				SendMessageToTarget(old.p, 0x10, (uint32_t)win, 0, 0);
			focus = win;
			if (focus.p)
				SendMessageToTarget(focus.p, 0x11, (uint32_t)old.p, 0, 0);
		}
	}
	return focus.p;
}

#pragma code_seg(".text$009DB04A")
int32_t cGZWinMgrBase::GZMsgBox(const cIGZString &a, const cIGZString &b, uint32_t c, bool d, uint32_t e)
{
	cIGZMsgBoxW *box = 0;
	int32_t result = -1;
	if (!GZCOM()->GetClassObject(0x593, 0x57c, (void **)&box))
	{
		box = new cMsgBoxObjW;
		box->AddRef();
	}
	if (box->Show(a, b, c))
	{
		cIGZWin *win = box->GetWin();
		if (win)
		{
			win->AddRef();
			result = DoModalWin(win);
			win->Shutdown();
			win->Release();
		}
	}
	box->Release();
	return result;
}

#pragma code_seg(".text$009DB957")
cIGZWin *cGZWinMgrBase::GetWindowFromPoint(int32_t x, int32_t z)
{
	if (mainWin)
		return mainWin->GetChildWindowFromPoint(x, z);
	return 0;
}

#pragma code_seg(".text$009DAF24")
bool cGZWinMgrBase::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid != 0x5A4)
		return cRZSystemService::QueryInterface(riid, ppvObj);
	*ppvObj = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$009DAF46")
bool cGZWinMgrBase::OnTick(uint32_t tick)
{
	ProcessPostedMessages();
	return true;
}

#pragma code_seg(".text$009DB1BC")
bool cGZWinMgrBase::Init()
{
	if (!inited)
	{
		inited = true;
		if (!mainWin.p)
		{
			mainWin = (cIGZWin *)new cGZMainWinW(this, &keyboard);
			mainWin->Init();
		}
		if (!framework)
			framework = RZGetFramework();
		framework->AddToTick(this);
		if (!cursorMgr)
		{
			if (!GZCOM()->GetClassObject(0x4352FEF3, 0xA34C498A, (void **)&cursorMgr))
			{
				cursorMgr = (cIGZCursorManager *)new cCursorMgrObjW;
				cursorMgr->AddRef();
			}
			cursorMgr->Init();
		}
	}
	return true;
}

#pragma code_seg(".text$009DB279")
bool cGZWinMgrBase::Shutdown()
{
	if (inited)
	{
		inited = false;
		cRZAutoRefCount<cIGZWin> keepCapture(capture);
		cRZAutoRefCount<cIGZWin> keepFocus(focus);
		cRZAutoRefCount<cIGZWin> keepModal(modalWin);
		cRZAutoRefCount<cIGZWin> keepMouse(mouseWin);
		cRZAutoRefCount<cIGZWin> keepMain(mainWin);
		capture = 0;
		modalWin = 0;
		mouseWin = 0;
		if (mainWin.p)
		{
			mainWin->Shutdown();
			mainWin = 0;
		}
		if (cursorMgr)
		{
			cursorMgr->Shutdown();
			cursorMgr->Release();
			cursorMgr = 0;
		}
		focus = 0;
		framework->RemoveFromTick(this);
	}
	return true;
}

#pragma code_seg(".text$009DB9E3")
void cGZWinMgrBase::Plot()
{
	if (plotEnabled)
	{
		plotList.Clear();
		plotting = true;
		if (AppendToPlotStrategy(mainWin))
			ExecutePlotStrategy();
		plotting = false;
	}
}

#pragma code_seg(".text$009DBA20")
bool cGZWinMgrBase::RunKeyFilters(cGZMessage &msg)
{
	typedef std::list<cRZAutoRefCount<cIGZWinMessageFilter> > cFilterList;
	cFilterList::iterator end = keyFilters.end();
	for (cFilterList::iterator it = keyFilters.begin(); it != end; ++it)
	{
		if ((*it)->DoMessage(0, msg))
			return true;
	}
	return false;
}

#pragma code_seg(".text$009DBA4F")
extern int g_condemnedGuardW;   // 0x00BAC138
extern int g_postedCountW;   // 0x00BAC13C

bool cGZWinMgrBase::DestroyCondemnedWindows()
{
	if (g_condemnedGuardW <= 0)
	{
		g_condemnedGuardW++;
		if (busyCount <= 0)
		{
			cWinListW::Node **pHead = &condemned.head;
			for (cWinListW::Node *n = (*pHead)->next; n != *pHead; n = n->next)
				DestroyWindowAbsolute(n->win);
			condemned.Clear();
		}
		g_condemnedGuardW--;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DBAA4")
bool cGZWinMgrBase::IsWindowOrParentInCondemnedList(cIGZWin *win)
{
	cWinListW::Node *end = condemned.head;
	for (cWinListW::Node *n = end->next; n != end; n = n->next)
	{
		cIGZWin *c = n->win;
		for (cIGZWin *w = win; w; w = w->GetParentWin())
		{
			if (w == c)
				return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009DBD68")
bool cGZWinMgrBase::ExecutePlotStrategy()
{
	bool r = false;
	if (plotting)
	{
		while (!plotList.Empty())
		{
			cIGZWin *w = plotList.Front();
			plotList.PopFront();
			w->Plot();
		}
		r = true;
	}
	return r;
}

#pragma code_seg(".text$009DC451")
bool cGZWinMgrBase::RemoveWindowFromValidList(cIGZWin *win)
{
	if (validSet.find(win) != validSet.end())
	{
		validSet.erase(win);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009DC47B")
void cGZWinMgrBase::InvalidateAllWindows()
{
	for (std::hash_set<cIGZWin *, cWinPtrHash>::iterator it = validSet.begin(); it != validSet.end(); ++it)
		(*it)->InvalidateSelf();
}

#pragma code_seg(".text$009DC4AC")
bool cGZWinMgrBase::DestroyWindow(cIGZWin *win)
{
	if (busyCount > 0)
	{
		if (!IsWindowOrParentInCondemnedList(win))
			condemned.PushBack(win);
		return true;
	}
	return DestroyWindowAbsolute(win);
}

#pragma code_seg()
