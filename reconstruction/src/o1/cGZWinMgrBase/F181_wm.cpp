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

// (a reference to a key filter: AddRef on construction (0x004F20C0), Release on destruction)
typedef cRZAutoRefCount<cIGZWinMessageFilter> cFilterRef;
typedef std::list<cFilterRef> cFilterList;

struct cPostW
{
	uint32_t id;
	cGZMessage msg;
	cPostW &operator=(const cPostW &o);   // 0x009DB646
};

#pragma code_seg(".text$009DC3E1")
void cGZWinMgrBase::GZRegisterKeyFilter(cIGZWinMessageFilter *filter)
{
	cFilterList::iterator it = std::find(keyFilters.begin(), keyFilters.end(), cFilterRef(filter));
	if (it == keyFilters.end())
	{
		cFilterRef tmp(filter);
		keyFilters.push_back(tmp);
	}
}

#pragma code_seg(".text$009DBBB9")
void cGZWinMgrBase::GZUnregisterKeyFilter(cIGZWinMessageFilter *filter)
{
	cFilterList::iterator it = std::find(keyFilters.begin(), keyFilters.end(), cFilterRef(filter));
	if (it != keyFilters.end())
		keyFilters.erase(it);
}

#pragma code_seg()
