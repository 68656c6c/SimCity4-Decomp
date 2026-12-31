// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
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
#include "cIGZFont.h"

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

#include <string>
#include <algorithm>
#include "cFileBrowserField.h"
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

// ---- cGZWinFileBrowser (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (a cRZString seen from outside: vptr, then the std::string's start/finish)
struct cRZStringView
{
	void *vptr;
	const char *start;
	const char *finish;
};


// (the window manager's slot 9: posts a message by type; used by EndDialog)
class cIGZWinMgrPost : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void PostTyped(uint32_t type, cIGZWin *win, uint32_t data) = 0;   // slot 9
};

// (controls: AsIGZWin sits at slot 3 for most, at slot 5 for the list controls)
class cIGZCtlA : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};
class cIGZCtlB : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual cIGZWin *AsIGZWin() = 0;   // slot 5
};
class cIGZCtlBtn : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual bool SetBuffer(cIGZBuffer *image) = 0;   // slot 17
};
class cIGZStringN : public cIGZUnknown
{
public:
	virtual void FromCharN(const char *text, uint32_t length) = 0;   // slot 3
};

__forceinline void ReleaseSlot171(cIGZUnknown **pp)
{
	if (*pp)
	{
		(*pp)->Release();
		*pp = NULL;
	}
}

#pragma code_seg(".text$0099EC98")
bool cGZWinFileBrowser::Shutdown()
{
	Slot104();
	Slot105();
	LayoutControls();
	ReleaseSlot171(&controlE8[0]);
	ReleaseSlot171(&controlE8[1]);
	ReleaseSlot171(&controlE8[2]);
	ReleaseSlot171(&controlE8[3]);
	ReleaseSlot171(&controlE8[4]);
	ReleaseSlot171(&controlE8[5]);
	ReleaseSlot171(&controlE8[6]);
	ReleaseSlot171(&controlE8[7]);
	ReleaseSlot171(&controlE8[8]);
	ReleaseSlot171(&controlE8[9]);
	ReleaseSlot171(&controlE8[10]);
	ReleaseSlot171(&controlE8[11]);
	ReleaseSlot171(&controlE8[12]);
	ReleaseSlot171((cIGZUnknown **)&defaultFont);
	for (int i = 0; i < 7; i++)
		ReleaseSlot171((cIGZUnknown **)&iconBuffers[i]);
	for (int i = 0; i < 4; i++)
		ReleaseSlot171((cIGZUnknown **)&buttonBuffers[i]);
	ReleaseSlot171((cIGZUnknown **)&bgImage);
	ReleaseSlot171((cIGZUnknown **)&fields[0].font);
	ReleaseSlot171((cIGZUnknown **)&fields[1].font);
	ReleaseSlot171((cIGZUnknown **)&fields[3].font);
	return cGZWin::Shutdown();
}
#pragma code_seg()

#pragma code_seg(".text$0099FDE6")
void cGZWinFileBrowser::EnableChildControl(uint32_t id, bool enable)
{
	id -= 0xBAA55D50;
	if (id < 13 && controlEnabled[id] != enable)
	{
		controlEnabled[id] = enable;
		if (!enable)
		{
			switch (id)
			{
			case 0:
				if (controlE8[0])
				{
					ChildRemove(static_cast<cIGZCtlB *>(controlE8[0])->AsIGZWin());
					controlE8[0]->Release();
					controlE8[0] = NULL;
				}
				break;
			case 2:
				if (controlE8[2])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[2])->AsIGZWin());
					controlE8[2]->Release();
					controlE8[2] = NULL;
				}
				break;
			case 3:
				if (controlE8[3])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[3])->AsIGZWin());
					controlE8[3]->Release();
					controlE8[3] = NULL;
				}
				break;
			case 4:
				if (controlE8[4])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[4])->AsIGZWin());
					controlE8[4]->Release();
					controlE8[4] = NULL;
				}
				break;
			case 6:
				if (controlE8[6])
				{
					ChildRemove(static_cast<cIGZCtlB *>(controlE8[6])->AsIGZWin());
					controlE8[6]->Release();
					controlE8[6] = NULL;
				}
				break;
			case 7:
				if (controlE8[7])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[7])->AsIGZWin());
					controlE8[7]->Release();
					controlE8[7] = NULL;
				}
				break;
			case 8:
				if (controlE8[8])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[8])->AsIGZWin());
					controlE8[8]->Release();
					controlE8[8] = NULL;
				}
				break;
			case 9:
				if (controlE8[9])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[9])->AsIGZWin());
					controlE8[9]->Release();
					controlE8[9] = NULL;
				}
				break;
			case 10:
				if (controlE8[10])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[10])->AsIGZWin());
					controlE8[10]->Release();
					controlE8[10] = NULL;
				}
				break;
			case 11:
				if (controlE8[11])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[11])->AsIGZWin());
					controlE8[11]->Release();
					controlE8[11] = NULL;
				}
				break;
			case 12:
				if (controlE8[12])
				{
					ChildRemove(static_cast<cIGZCtlA *>(controlE8[12])->AsIGZWin());
					controlE8[12]->Release();
					controlE8[12] = NULL;
				}
				break;
			}
		}
	}
}
#pragma code_seg()
