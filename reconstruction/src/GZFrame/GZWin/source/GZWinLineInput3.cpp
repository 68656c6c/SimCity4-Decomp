// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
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
#include "cGZWinListBox.h"
#include "cIGZWinLineInput.h"
#include "cGZWinLineInput.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

template <class T>
class cRZAutoRefCountA : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line

struct cTmpStr
{
	cTmpStr(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr() { vp = (void *)0xA80810; }
};

struct cTmpStr2
{
	cTmpStr2(const char *s, uint32_t n);   // 0x0044ABE0
	void *vp;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$009C5B55")
uint32_t cGZWinLineInput::SetFlag(uint32_t flag, bool value)
{
	if (flag == 2)
	{
		if (value)
		{
			if (flag139)
				SetCursor(GetCursorManager()->GetCursor(3), false);
		}
		else
			AsIGZWin()->SetCursor(0, true);
	}
	return cGZWin::SetFlag(flag, value);
}
#pragma code_seg()
